#!/usr/bin/env python3
"""Check what match.py masks: relocated call/jmp targets and global addresses.

match.py compares bytes with relocations masked, so a MATCH_FUNC that calls the
wrong function (or reads the wrong global) still passes (0x5633D0 called Decay
where the original calls 0x473820). This resolves every relocation in a matched
function whose target symbol carries an address in its name (`M_4BBA20`,
`g_6645c4`, `T_571B70`) and compares it with the original:

  REL32 (call/jmp rel32): original target == the name's address
                          (or a `jmp` thunk at the original target leads there)
  DIR32 (absolute):       original dword == name address + our addend

Targets without an address in the name (CRT, local helpers named after the caller,
ctors/dtors of a class with no or several marked ctors/dtors) are counted, not checked;
a ctor/dtor of a class with exactly one marked body is checked against that body's address. Uses the objects match.py left in build/vc6, so run
match.py first.

  check_calls.py              # all MATCH_FUNCs; exit 1 on a mismatch
  check_calls.py --wip        # WIP_FUNCs too (informational)
  check_calls.py file.cpp     # one TU
"""
import argparse
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match as M

IMG_LO, IMG_HI = 0x400000, 0x800000
# Reviewed mismatches that are not bugs: {function: reason}.
KNOWN = {
    0x44B500: "the two side-effect-free getters 0x5C07A0/0x47DA00 in one sum; VC6 emits them in the "
              "other order and every spelling that forces the original order breaks the bytes",
    0x459400: "same pure getters 0x5C07A0 (width) / 0x47DA00 (x) in `w - edge + x`; a local, a unary "
              "plus or an inline helper restores the order but swaps the cfg/IAT registers",
}
ADDR = re.compile(r"_([0-9A-Fa-f]{6})(?![0-9A-Fa-f])")


def coff(path):
    """{func symbol: (code, [(offset, type, target symbol name)])}."""
    b = open(path, "rb").read()
    _, nsec, _, symoff, nsym, opt, _ = struct.unpack_from("<HHIIIHH", b, 0)
    strtab = symoff + nsym * 18
    names, entries = {}, []
    i = 0
    while i < nsym:
        name, value, secnum, typ, sclass, naux = struct.unpack_from("<8sIhHBB", b, symoff + i * 18)
        if name[:4] == b"\0\0\0\0":
            o = strtab + struct.unpack_from("<I", name, 4)[0]
            name = b[o:b.index(b"\0", o)]
        name = name.rstrip(b"\0").decode(errors="replace")
        names[i] = name
        entries.append((name, value, secnum, typ))
        i += 1 + naux
    secs = []
    for s in range(nsec):
        h = 20 + opt + s * 40
        size, raw, reloc, _, nreloc = struct.unpack_from("<IIIIH", b, h + 16)
        rel = []
        for r in range(nreloc):
            rva, si, rtype = struct.unpack_from("<IIH", b, reloc + r * 10)
            rel.append((rva, rtype, names.get(si, "?")))
        secs.append((b[raw:raw + size], rel))
    fn = [(n, v, sec) for n, v, sec, t in entries if t == 0x20 and sec > 0]
    starts = {}
    for n, v, sec in fn:
        starts.setdefault(sec, set()).add(v)
    out = {}
    for n, v, sec in fn:
        code, rel = secs[sec - 1]
        if len(starts[sec]) == 1:                # /Gy: one function per COMDAT section
            if v == 0:
                out[n] = secs[sec - 1]
            continue
        # no /Gy (a VC6_FLAGS TU, Scripts/match.py): cut the shared .text at the next start
        end = min([x for x in starts[sec] if x > v] + [len(code)])
        out[n] = (code[v:end], [(o - v, t, g) for o, t, g in rel if v <= o < end])
    return out


_XIDX = None


def _xtor_index():
    """{(class, "0"/"1"): [va, ...]} over every marked ctor/dtor body in Source/."""
    global _XIDX
    if _XIDX is None:
        _XIDX = {}
        for va, (cls, k, _, _) in M.xtor_markers().items():
            _XIDX.setdefault((cls, k), []).append(va)
    return _XIDX


def name_addrs(sym):
    """Addresses in the function/variable-name part of a (mangled) symbol.

    Compiler names (??_7 ...) return []. A ctor/dtor (??0 / ??1) returns the address
    of its class's only marked ctor/dtor body (match.xtor_markers), else [] (overloads,
    or not reconstructed). A name can carry two addresses (g_664304_4206A0: the global and
    its user), so callers accept any of them."""
    s = sym
    if s.startswith(("??0", "??1")):
        # a ctor/dtor: the class's only marked ctor (dtor) in Source/ (match.xtor_markers)
        cls = s[3:].split("@", 1)[0]
        vas = _xtor_index().get((cls, s[2]), [])
        return vas if len(vas) == 1 else []
    if s.startswith("??"):
        return []
    if s.startswith("?"):
        s = s[1:].split("@", 1)[0]
    else:
        s = s.lstrip("_").split("@", 1)[0]       # C: _name or _name@12 (stdcall)
    return [h for h in (int(x, 16) for x in ADDR.findall("_" + s)) if IMG_LO <= h < IMG_HI]


def thunk_to(pe_read, va):
    """Destination of a `jmp rel32` at va, else None."""
    try:
        code = pe_read(va, 5)
    except Exception:                            # name address outside the image's sections
        return None
    if code[0] == 0xE9:
        return (va + 5 + struct.unpack_from("<i", code, 1)[0]) & 0xFFFFFFFF
    return None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=__import__("argparse").RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="*")
    ap.add_argument("--wip", action="store_true", help="check WIP_FUNCs too (never fails the run)")
    a = ap.parse_args()
    cat = M.load_catalog()
    import pefile
    pe = pefile.PE(M.EXE, fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    read = lambda va, n: pe.get_data(va - base, n)
    cpps = [os.path.abspath(f) for f in a.files] or M.all_marked()
    bad = checked = unnamed = funcs_n = 0
    for cpp in cpps:
        obj = os.path.join(M.OUT, os.path.splitext(os.path.relpath(cpp, M.ROOT))[0] + ".obj")
        if not os.path.exists(obj):
            continue
        objs = coff(obj)
        plain = {n: (c, set()) for n, (c, _) in objs.items()}
        for kind, va in M.markers(cpp):
            if kind == "WIP" and not a.wip:
                continue
            sym = M.find_symbol(plain, va)
            if not isinstance(sym, str) or va not in cat:
                continue
            code, rels = objs[sym]
            size = cat[va]["size"]
            if kind == "WIP" and len(code) != size:
                continue                          # offsets don't line up; nothing to compare
            orig = read(va, max(size, len(code)))
            funcs_n += 1
            for off, rtype, tgt in rels:
                if off + 4 > size:
                    continue                      # COMDAT jump-table tail
                wants = name_addrs(tgt)
                if not wants or va in wants:     # no address, or a local helper named after this caller
                    unnamed += 1
                    continue
                if off == 0 or orig[off - 1] != code[off - 1]:
                    continue                      # WIP drift: this offset isn't the same instruction there
                ov = struct.unpack_from("<I", orig, off)[0]
                ours = struct.unpack_from("<i", code, off)[0]
                if rtype == 0x14:                 # REL32
                    got = (va + off + 4 + struct.unpack_from("<i", orig, off)[0]) & 0xFFFFFFFF
                    ok = any(got == w or thunk_to(read, got) == w or thunk_to(read, w) == got for w in wants)
                    exp = f"0x{got:X}"
                elif rtype == 0x06:               # DIR32
                    ok = any(ov == (w + ours) & 0xFFFFFFFF for w in wants)
                    exp = f"0x{ov:X} (addend {ours:+#x})"
                else:
                    continue
                checked += 1
                if not ok and va in KNOWN:
                    continue
                if not ok:
                    if kind == "MATCH":
                        bad += 1
                    print(f"{kind} 0x{va:X} +0x{off:X}: ours -> {tgt}, original -> {exp}"
                          f"  [{os.path.relpath(cpp, M.ROOT)}]")
    print(f"{funcs_n} functions, {checked} named relocations checked, {unnamed} unnamed skipped, "
          f"{bad} MATCH mismatches")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
