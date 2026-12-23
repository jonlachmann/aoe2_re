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

A ctor/dtor of a class with exactly one marked body is checked against that body's address.
Targets without an address in the name are checked in the MATCH_FUNCs only (class Unnamed):
  content       string literals, float constants, file statics, EH funclets and unwind tables: every byte
                equals the original's, and what they point to is checked the same way
  import        the original's import slot has the same name
  one address   a symbol (CRT, overloaded ctor, helper, vtable, static) always stands for the same address:
                that of its marked body, else of data/crt_ident.json, else the first one seen
  statics       two of them do not overlap
Not comparable: vtable slots filled by a view's placeholder virtual (counted). KNOWN lists reviewed exceptions.
Uses the objects match.py left in build/vc6, so run match.py first.

  check_calls.py              # all MATCH_FUNCs; exit 1 on a mismatch
  check_calls.py --wip        # WIP_FUNCs too (informational)
  check_calls.py file.cpp     # one TU
  check_calls.py --targets    # also write data/call_targets.json: where the original's calls to
                              # the unnamed symbols go (native_bind.py finds their bodies by it)
"""
import argparse
import collections
import glob
import json
import os
import re
import shutil
import struct
import subprocess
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


def load(path):
    """({symbol index: (name, value, section number, type, class)}, [(section name, flags, data, [(offset, symbol index, type)])])"""
    b = open(path, "rb").read()
    _, nsec, _, symoff, nsym, opt, _ = struct.unpack_from("<HHIIIHH", b, 0)
    strtab = symoff + nsym * 18
    syms = {}
    i = 0
    while i < nsym:
        name, value, secnum, typ, sclass, naux = struct.unpack_from("<8sIhHBB", b, symoff + i * 18)
        if name[:4] == b"\0\0\0\0":
            o = strtab + struct.unpack_from("<I", name, 4)[0]
            name = b[o:b.index(b"\0", o)]
        syms[i] = (name.rstrip(b"\0").decode(errors="replace"), value, secnum, typ, sclass)
        i += 1 + naux
    secs = []
    for s in range(nsec):
        h = 20 + opt + s * 40
        size, raw, reloc, _, nreloc = struct.unpack_from("<IIIIH", b, h + 16)
        rel = [struct.unpack_from("<IIH", b, reloc + r * 10) for r in range(nreloc)]
        secs.append((b[h:h + 8].rstrip(b"\0").decode(), struct.unpack_from("<I", b, h + 36)[0],
                     b[raw:raw + size] if raw else bytes(size), rel))      # .bss has no raw data
    return syms, secs


def coff(path, loaded=None):
    """{func symbol: (code, [(offset, type, target symbol name)])}."""
    syms, secs = loaded or load(path)
    secs = [(d, [(o, t, syms[si][0]) for o, si, t in rel]) for _, _, d, rel in secs]
    fn = [(n, v, sec) for n, v, sec, t, _ in syms.values() if t == 0x20 and sec > 0]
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


class Unnamed:
    """Checks the masked words of the MATCH_FUNCs whose symbol has no address in its name (see the top of the file)."""

    def __init__(self, pe):
        self.base = pe.OPTIONAL_HEADER.ImageBase
        self.img = pe.get_memory_mapped_image()
        self.rdata = next((self.base + s.VirtualAddress, self.base + s.VirtualAddress + s.Misc_VirtualSize)
                          for s in pe.sections if s.Name.startswith(b".rdata"))
        pe.parse_data_directories([1])                                     # imports
        self.iat = {i.address: i.name.decode() for d in pe.DIRECTORY_ENTRY_IMPORT for i in d.imports if i.name}
        crt = json.load(open(os.path.join(M.ROOT, "data", "crt_ident.json")))
        self.addr = {f["symbol"]: int(a, 16) for a, f in crt.items() if f["status"] == "exact"}
        self.seen, self.statics, self.n, self.slots, self.bad = [], {}, 0, 0, []

    def read(self, va, n):
        return self.img[max(va - self.base, 0):max(va - self.base, 0) + n].ljust(n, b"\0")

    def func(self, obj, loaded, va, sym, size):
        """one MATCH_FUNC: its body is a known address of its symbol, its masked words are walked"""
        syms, secs = loaded
        _, v, sec, _, _ = next(x for x in syms.values() if x[0] == sym and x[3] == 0x20 and x[2] > 0)
        self.addr[sym] = va
        self.obj, self.syms, self.secs, self.va, self.sym = obj, syms, secs, va, sym
        self.walk(sec, v, v + size, va, None)

    def walk(self, sec, lo, hi, ova, via):
        """our section bytes lo..hi stand at ova in the original; via: (offset in the function, symbol) that led here"""
        _, _, data, rel = self.secs[sec - 1]
        for off, si, rtype in rel:
            if not lo <= off or off + 4 > hi:
                continue
            tgt, v, s, typ, sclass = self.syms[si]
            at = ova + off - lo
            to = struct.unpack("<I", self.read(at, 4))[0] - struct.unpack_from("<i", data, off)[0]
            if rtype == 0x14:
                to += at + 4
                to = thunk_to(self.read, to & 0xFFFFFFFF) or to
            to &= 0xFFFFFFFF
            top = via or (off - lo, tgt)
            if s == sec and typ != 0x20:                                   # a table in the same section
                ok = to == ova + v - lo
            elif tgt.startswith("__imp_"):
                ok = self.iat.get(to) == tgt[7:].split("@")[0]
            else:
                wants = name_addrs(tgt)
                if wants and self.va not in wants and not via:
                    continue                                               # main() checks it
                wants = [self.va] if tgt == self.sym else [w for w in wants if w != self.va]
                if wants:
                    ok = any(to == w or thunk_to(self.read, w) == to for w in wants)
                elif via and via[1].startswith("??_7"):
                    self.slots += 1
                    continue
                else:
                    ok = self.content(tgt, si, to, top) if s > 0 and (typ != 0x20 or sclass == 3) else True
                    vt = re.search(r"^\?\?_7.*vt(6[0-9A-F]{5})", tgt)       # the class name carries the table's address
                    ok = ok and (not vt or to == int(vt.group(1), 16))
                    if not tgt.startswith(("__real", "??_C")):             # the original has some constants twice
                        self.seen.append((tgt if sclass == 2 else (self.obj, tgt), to, self.where(top, tgt)))
            self.n += 1
            if not ok:
                self.bad.append((self.where(top, tgt), to))

    def where(self, top, tgt):
        return self.va, top[0], tgt if top[1] == tgt else "%s, %s" % (top[1], tgt), self.obj

    def content(self, tgt, si, to, top):
        """the object behind symbol si equals the original's bytes, `to` being the symbol's address there"""
        _, v, s, typ, sclass = self.syms[si]
        name, flags, data, rel = self.secs[s - 1]
        lo, hi = v, min([x[1] for x in self.syms.values() if x[2] == s and x[1] > v] + [len(data)])
        if flags & 0x1000 or "$x" in name:                                 # COMDAT, or all funclets of the function
            lo, hi = 0, len(data)
        elif typ != 0x20:                                                  # up to 7 zeros may be alignment
            hi = min(hi, max(lo + len(data[lo:hi].rstrip(b"\0")) + 1, hi - 7))
        key, ova = (self.obj, s, lo), to - v + lo
        if (key, ova) in self.statics:
            return self.statics[key, ova][1]
        mask = {o + k for o, _, _ in rel for k in range(4)}
        want = self.read(ova, hi - lo)
        ok = all(data[lo + k] == want[k] or lo + k in mask for k in range(hi - lo)) and \
            (name != ".rdata" or self.rdata[0] <= to < self.rdata[1])
        own = sclass == 3 and typ != 0x20 and name in (".data", ".bss")
        self.statics[key, ova] = own and (ova, ova + hi - lo, self.where(top, tgt)), ok
        if ok:
            self.walk(s, lo, hi, ova, top)
        return ok

    def finish(self):
        """all mismatches: [((function, offset, symbol, obj), original address)]"""
        for sym, to, where in self.seen:
            if self.addr.setdefault(sym, to) != to:
                self.bad.append((where, to))
        own = sorted(o for o, _ in self.statics.values() if o)
        self.bad += [(b[2], b[0]) for a, b in zip(own, own[1:]) if b[0] < a[1]]
        return self.bad


def split_args(s):
    """the arguments of a signature, each as p (pointer), f (float) or i"""
    depth, out = 0, [""]
    for c in s:
        depth += (c in "(<") - (c in ")>")
        if c == "," and not depth:
            out.append("")
        else:
            out[-1] += c
    return ["p" if a.rstrip(" const").endswith(("*", "&")) else "f" if a.strip() in ("float", "double") else "i"
            for a in out if a.strip() not in ("", "void")]


def undecorate(syms):
    """{VC6 symbol: ('Class::Name/argument count', argument kinds)}; needs llvm-undname"""
    tool = shutil.which("llvm-undname") or next(iter(sorted(glob.glob("/opt/homebrew/opt/llvm*/bin/llvm-undname"))), None)
    if not tool:
        sys.exit("--targets needs llvm-undname (brew install llvm)")
    out, names = {}, [s for s in sorted(syms) if s.startswith("?")]
    r = subprocess.run([tool] + names, capture_output=True, text=True).stdout.split("\n\n")
    for blk in r:
        l = blk.strip().split("\n")
        m = len(l) == 2 and re.search(r"(?:__thiscall|__cdecl|__stdcall|__fastcall) (.*?)\((.*)\)", l[1])
        if m:
            out[l[0]] = "%s/%d" % (m.group(1), len(split_args(m.group(2)))), split_args(m.group(2))
    out.update({s: (s.lstrip("_").split("@")[0] + "/c", []) for s in syms if not s.startswith("?")})
    return out


def write_targets(seen):
    names, per = undecorate(seen), collections.defaultdict(set)
    for s, vas in seen.items():
        if s in names:
            per[names[s][0]] |= vas
    # overloads with one count are told apart by their argument kinds: 'Class::Name/2:ip'
    for s, vas in seen.items():
        if s in names and len(per[names[s][0]]) > 1:
            per["%s:%s" % (names[s][0], "".join(names[s][1]))] |= vas
    clear = {n: "0x%X" % min(v) for n, v in sorted(per.items()) if len(v) == 1}
    path = os.path.join(M.ROOT, "data", "call_targets.json")
    json.dump(clear, open(path, "w"), indent=0)
    for n, v in sorted(per.items()):
        if len(v) > 1:
            print("  %s: %s" % (n, " ".join("0x%X" % x for x in sorted(v))))
    print(f"{len(clear)} unnamed call targets written, {len(per) - len(clear)} go to several addresses")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=__import__("argparse").RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="*")
    ap.add_argument("--wip", action="store_true", help="check WIP_FUNCs too (never fails the run)")
    ap.add_argument("--targets", action="store_true", help="write data/call_targets.json")
    a = ap.parse_args()
    cat = M.load_catalog()
    import pefile
    pe = pefile.PE(M.EXE, fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    read = lambda va, n: pe.get_data(va - base, n)
    un = Unnamed(pe)
    cpps = [os.path.abspath(f) for f in a.files] or M.all_marked()
    bad = checked = unnamed = funcs_n = 0
    seen, wip_seen = collections.defaultdict(set), collections.defaultdict(set)
    for cpp in cpps:
        obj = os.path.join(M.OUT, os.path.splitext(os.path.relpath(cpp, M.ROOT))[0] + ".obj")
        if not os.path.exists(obj):
            continue
        loaded = load(obj)
        objs = coff(obj, loaded)
        plain = {n: (c, set()) for n, (c, _) in objs.items()}
        for kind, va in M.markers(cpp):
            if kind == "WIP" and not (a.wip or a.targets):
                continue
            sym = M.find_symbol(plain, va)
            if not isinstance(sym, str):
                continue
            code, rels = objs[sym]
            size = cat.get(va, {}).get("size", len(code))
            if kind == "WIP" and len(code) != size:
                continue                          # offsets don't line up; nothing to compare
            orig = read(va, max(size, len(code)))
            funcs_n += 1
            if kind == "MATCH":
                un.func(os.path.relpath(cpp, M.ROOT), loaded, va, sym, len(code))
            for off, rtype, tgt in rels:
                if off + 4 > size:
                    continue                      # COMDAT jump-table tail
                wants = name_addrs(tgt)
                if tgt.startswith(("??0", "??1")) and rtype == 0x06 and kind == "MATCH":
                    # new T[n] / delete[]: the constructor or destructor passed by address
                    seen[tgt].add(struct.unpack_from("<I", orig, off)[0] - struct.unpack_from("<i", code, off)[0])
                if not wants or va in wants:     # no address, or a local helper named after this caller
                    unnamed += 1
                    if not wants or tgt.startswith(("??0", "??1")):
                        got = (va + off + 4 + struct.unpack_from("<i", orig, off)[0]) & 0xFFFFFFFF
                        if rtype == 0x14 and kind == "MATCH":
                            seen[tgt].add(thunk_to(read, got) or got)
                        elif rtype == 0x14 and off and orig[off - 1] == 0xE8:
                            wip_seen[tgt].add(thunk_to(read, got) or got)
                    continue
                if tgt.startswith(("??0", "??1")) and rtype == 0x14 and kind == "MATCH":
                    got = (va + off + 4 + struct.unpack_from("<i", orig, off)[0]) & 0xFFFFFFFF
                    seen[tgt].add(thunk_to(read, got) or got)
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
    for (va, off, tgt, cpp), to in un.finish():
        bad += 1
        print(f"MATCH 0x{va:X} +0x{off:X}: ours -> {tgt}, original -> 0x{to:X} is something else  [{cpp}]")
    print(f"{funcs_n} functions, {checked} named and {un.n} unnamed relocations checked, "
          f"{un.slots} vtable placeholders skipped, {bad} MATCH mismatches")
    if a.targets:
        # a WIP function of the right size tells the target of a name no matched one calls
        seen.update({t: v for t, v in wip_seen.items() if t not in seen and v <= set(cat)})
        write_targets(seen)
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
