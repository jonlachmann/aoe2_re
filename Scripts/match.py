#!/usr/bin/env python3
"""Byte-exact matching against a user-supplied local reference executable with
the real MSVC 6 compiler under wine (the gta2_re workflow, object-level).

Every reconstructed function carries a marker on the line(s) above it and the
original address as a name suffix (Source/Function.hpp):

    MATCH_FUNC(0x461370)            // claimed byte-exact; checked, must stay green
    void TDrawArea::HLine_461370(...)

    WIP_FUNC(0x4613F8)              // written, not matching yet; diffed, never fails the run

The TU is compiled with VC6 cl.exe (/O2 /Gy: one COMDAT section per function),
the function's section is found by the `_<addr>` in its symbol name, and its
bytes are compared with the original at that VA. Relocated fields (calls to
other functions, globals, jump tables) are masked.

    match.py                       # all marked TUs; [N/M] MATCH_FUNCs OK; exit 1 on a broken match
    match.py Source/gfx/x.cpp      # one TU, diff every non-matching function
    match.py x.cpp --func 0xADDR   # one TU, report/diff only that function (+ any broken MATCH)
    match.py x.cpp --asm           # also write VC6's listing to build/vc6/<dir>/x.asm
    match.py --target 0x461370     # original asm, call targets named from the catalog
    match.py --next 20             # unmarked functions, then open (unparked) WIPs closest first

Toolchain: VC6_ROOT, else refs/gta2_re_compile_tools
(git clone https://github.com/CriminalRETeam/gta2_re_compile_tools refs/gta2_re_compile_tools).
"""
import argparse
import difflib
import glob
import json
import os
import re
import struct
import subprocess
import sys

try:
    import pefile
except ImportError:                              # run with plain python3: re-exec under the venv
    _venv = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "venv", "bin", "python")
    if os.path.exists(_venv) and os.path.realpath(sys.prefix) != os.path.realpath(os.path.dirname(os.path.dirname(_venv))):
        os.execv(_venv, [_venv] + sys.argv)
    raise
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = os.path.abspath(os.environ.get("AOE_BIN")
                       or os.path.join(ROOT, "reference", "AOE2.EXE"))
CATALOG = os.path.join(ROOT, "data", "disasm32_catalog.json")
OUT = os.path.join(ROOT, "build", "vc6")
PARKED = os.path.join(ROOT, "data", "parked.json")
WIP_STATUS = os.path.join(OUT, "wip_status.json")   # last diff size per WIP (written by every run)
VC6 = os.environ.get("VC6_ROOT", os.path.join(ROOT, "refs", "gta2_re_compile_tools"))
# Measured on sub_461370: /O2 reproduces the original byte for byte. The
# original calls memset rather than inlining it, so intrinsics the original
# didn't use get `#pragma function(...)` in Source/Function.hpp.
# /GX: the original's TDrawArea functions carry EH frames (fs:[0] prologue +
# state var in sub_460740), so its TU was built with exception handling on;
# without it VC6 drops the frame and the new/delete dance loses its unwind
# bookkeeping. The plain-C leaves in obj_misc.cpp are unaffected.
CFLAGS = ["/nologo", "/c", "/O2", "/Gy", "/GX", "/W3", "/I", "Source"]
# Per-directory toolchains (Source-relative prefix -> (root, bin, include)); everything
# else uses VC6. XAudio is a prebuilt VC5 lib: no Rich @comp.id, and VC5 reproduces its
# epilogues (return value before the pops, unmerged pops) that VC6 can't (docs/matching.md).
VC5 = os.environ.get("VC5_ROOT", os.path.join(ROOT, "refs", "vc5"))
TOOLCHAINS = [("Source/lib/xaudio/", VC5, "BIN", "INCLUDE")]


def toolchain(reldir):
    """(cl.exe, wine PATH dirs, INCLUDE dir) for a TU directory relative to ROOT."""
    for prefix, root, bindir, inc in TOOLCHAINS:
        if (reldir + "/").startswith(prefix):
            b = os.path.join(root, bindir)
            return os.path.join(b, "CL.EXE"), [b], os.path.join(root, inc)
    return (os.path.join(VC6, "VC98", "Bin", "CL.EXE"),
            [os.path.join(VC6, "Common", "MSDev98", "Bin"), os.path.join(VC6, "VC98", "Bin")],
            os.path.join(VC6, "VC98", "Include"))
# CRT/runtime band (docs/matching_plan.md): library code, not picked by --next (docs/matching.md).
CRT_LO, CRT_HI = 0x5F8EE0, 0x61C000  # libc + THIS_COD (hand-written Inflate32 asm); XAudio below is matchable (VC5)
# Hand-written asm in .text that VC6 C source cannot produce (catalog "starts" that are not
# source functions; marked addresses inside them still count):
#  - copy-tail entries: jump-table targets `mov al,[esi-N]; mov [edi-N],al; ...; ret` (table 0x5EC760)
#  - Inflate32 coroutine: register-argument asm on the 0xAD90 state block (entry 0x5ED91B,
#    resume 0x5ED30C; HLE'd with miniz, docs/cross_references.md section 4)
ASM_BANDS = [(0x5EC8E8, 0x5ECE60), (0x5ED0C0, 0x5ED9D6)]


def in_asm_band(va):
    return any(lo <= va < hi for lo, hi in ASM_BANDS)
MARKER = re.compile(r"\b(MATCH|WIP)_FUNC\(\s*0x([0-9A-Fa-f]+)\s*\)")

md = Cs(CS_ARCH_X86, CS_MODE_32)


def winpath(p):
    return "Z:" + os.path.abspath(p).replace("/", "\\")


def compile_tus(cpps, listing=False):
    """One cl.exe run per output directory (wine startup dominates). listing: also
    write the /FAs asm listing next to the obj (build/vc6/<dir>/<tu>.asm)."""
    by_dir = {}
    for c in cpps:
        by_dir.setdefault(os.path.dirname(os.path.relpath(c, ROOT)), []).append(c)
    ok = True
    for d, files in by_dir.items():
        cl, path, inc = toolchain(d)
        env = dict(os.environ, WINEDEBUG="-all",
                   WINEPATH=";".join(winpath(p) for p in path), INCLUDE=winpath(inc))
        od = os.path.join(OUT, d)
        os.makedirs(od, exist_ok=True)
        for f in files:                          # a failed compile must not leave a stale obj
            obj = os.path.join(od, os.path.splitext(os.path.basename(f))[0] + ".obj")
            if os.path.exists(obj):
                os.remove(obj)
        extra = ["/FAs", "/Fa" + winpath(od) + "\\"] if listing else []
        r = subprocess.run(["wine", cl, *CFLAGS, *extra,
                            "/Fo" + winpath(od) + "\\", *[winpath(f) for f in files]],
                           cwd=ROOT, env=env, capture_output=True, text=True, errors="replace")
        for line in r.stdout.splitlines():
            if re.search(r"error|warning", line):
                print(line)
        ok &= r.returncode == 0
    return ok


def read_coff(path):
    """{symbol name: (code bytes, set of masked byte offsets)} for every
    function symbol that starts a /Gy COMDAT section."""
    b = open(path, "rb").read()
    _, nsec, _, symoff, nsym, opt, _ = struct.unpack_from("<HHIIIHH", b, 0)
    strtab = symoff + nsym * 18
    secs = []
    for i in range(nsec):
        s = 20 + opt + i * 40
        size, raw, reloc, _, nreloc = struct.unpack_from("<IIIIH", b, s + 16)
        data = b[raw:raw + size]
        masked = set()
        for r in range(nreloc):
            rva, _, rtype = struct.unpack_from("<IIH", b, reloc + r * 10)
            masked.update(range(rva, rva + 4))   # masks DIR32/REL32 targets; Scripts/check_calls.py checks them
        secs.append((data, masked))
    funcs = {}
    i = 0
    while i < nsym:
        name, value, secnum, typ, sclass, naux = struct.unpack_from("<8sIhHBB", b, symoff + i * 18)
        if name[:4] == b"\0\0\0\0":
            o = strtab + struct.unpack_from("<I", name, 4)[0]
            name = b[o:b.index(b"\0", o)]
        name = name.rstrip(b"\0").decode()
        if typ == 0x20 and secnum > 0 and value == 0:
            funcs[name] = secs[secnum - 1]
        i += 1 + naux
    return funcs


def markers(cpp):
    return [(m.group(1), int(m.group(2), 16)) for m in MARKER.finditer(open(cpp, errors="replace").read())]


def find_symbol(funcs, va):
    """Match the address suffix in the function-name part only.

    The full mangled name includes the class, and many recovered class names
    embed the address of their anchor function (C_cluster_4CED80). Searching
    the whole symbol then finds every member of that class, not one function.
    """
    tag = f"_{va:X}"
    hits = []
    for n in funcs:
        bare = n[1:] if n[:1] in ("?", "_") else n
        name = bare.split("@", 1)[0]
        if re.search(tag + r"(?![0-9A-F])", name, re.I):
            hits.append(n)
    if len(hits) > 1:
        # A dtor named after its address (T_4371D0) also tags the
        # compiler-generated deleting dtors (??_E/??_G): prefer the real one.
        real = [n for n in hits if not n.startswith(("??_E", "??_G"))]
        if len(real) == 1:
            return real[0]
    return hits[0] if len(hits) == 1 else (None if not hits else hits)


def original(va, size):
    pe = pefile.PE(EXE, fast_load=True)
    return pe.get_data(va - pe.OPTIONAL_HEADER.ImageBase, size)


def asm_lines(code, base, masked=()):
    out = []
    for ins in md.disasm(code, base):
        off = ins.address - base
        reloc = any(o in masked for o in range(off, off + ins.size))
        text = f"{ins.mnemonic} {ins.op_str}".strip()
        if reloc:                                # relocated operand: compare shape only
            text = re.sub(r"0x[0-9a-f]+", "<reloc>", text)
        out.append((off, text))
    return out


def diff_count(orig, ours, masked):
    """Instructions that differ (masked relocations compared by shape): the WIP distance."""
    a = [t for _, t in asm_lines(orig, 0, masked)]
    b = [t for _, t in asm_lines(ours, 0, masked)]
    sm = difflib.SequenceMatcher(a=a, b=b, autojunk=False)
    return sum(max(i2 - i1, j2 - j1) for tag, i1, i2, j1, j2 in sm.get_opcodes() if tag != "equal")


def show_diff(orig, ours, masked):
    a = asm_lines(orig, 0, masked)
    b = asm_lines(ours, 0, masked)
    sm = difflib.SequenceMatcher(a=[t for _, t in a], b=[t for _, t in b], autojunk=False)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        for k in range(max(i2 - i1, j2 - j1)):
            l = a[i1 + k] if i1 + k < i2 else None
            r = b[j1 + k] if j1 + k < j2 else None
            mark = " " if tag == "equal" else "!"
            ls = f"{l[0]:04x} {l[1]}" if l else ""
            rs = f"{r[0]:04x} {r[1]}" if r else ""
            print(f"  {mark} {ls:<44} {rs}")


def check(cpp, catalog, diff, only=None, status=None):
    """only: set of VAs to report/diff (others are still checked, silently).
    status: dict filled with {"0xVA": instructions differing} for WIPs."""
    obj = os.path.join(OUT, os.path.splitext(os.path.relpath(cpp, ROOT))[0] + ".obj")
    funcs = read_coff(obj) if os.path.exists(obj) else {}
    results = []
    for kind, va in markers(cpp):
        show = only is None or va in only
        sym = find_symbol(funcs, va)
        if not isinstance(sym, str):
            why = "no symbol with suffix _%X in the obj" % va if not sym else f"ambiguous: {sym}"
            if show or kind == "MATCH":
                print(f"{kind}_FUNC 0x{va:X}: {why}")
            results.append((kind, va, False))
            continue
        ours, masked = funcs[sym]
        size = catalog.get(va, {}).get("size", len(ours))
        # A /Gy COMDAT section can carry local jump tables after the function
        # body, which the catalog's size does not count. Accept that tail only
        # when every extra byte is a masked relocation, nop/cc padding, or equal
        # to the original byte there (byte switch-index tables, e.g. 0x5BAD80),
        # so appended real instructions still fail.
        extra = ours[size:] if len(ours) > size else b""
        orig = original(va, max(size, len(ours)))
        tail_ok = all((size + i) in masked or b in (0x90, 0xcc) or orig[size + i] == b
                      for i, b in enumerate(extra))
        same = len(ours) >= size and tail_ok and all(
            o in masked or orig[o] == ours[o] for o in range(size))
        st = "OK" if same else "FAIL!" if kind == "MATCH" else "differs"
        body = ours                              # drop our trailing /Gy alignment padding for the diff
        while body and body[-1] in (0x90, 0xCC) and (len(body) > size or orig[len(body) - 1] != body[-1]):
            body = body[:-1]
        nd = 0 if same else diff_count(orig[:size], body, masked)
        if status is not None and kind == "WIP":
            status[f"0x{va:X}"] = {"diff": nd, "ours": len(ours), "orig": size}
        if show or (kind == "MATCH" and not same):
            print(f"{kind}_FUNC 0x{va:X} {sym}: {st}"
                  + ("" if same else f"  (ours {len(ours)} bytes, original {size}, {nd} instructions differ)"))
            if not same and diff and show:
                show_diff(orig[:size], body, masked)
        results.append((kind, va, same))
    return results


def load_catalog():
    skip = {int(a, 16) for a in json.load(open(os.path.join(ROOT, "data", "not_functions.json")))["fragments"]}
    cat = {f["address"]: f for f in json.load(open(CATALOG))["functions"] if f["address"] not in skip}
    # data/size_overrides.json: {"0xADDR": real_size} for catalog entries that
    # stop short of the real body (measured from the asm, e.g. next real start)
    ov = os.path.join(ROOT, "data", "size_overrides.json")
    if os.path.exists(ov):
        for a, n in json.load(open(ov)).items():
            if int(a, 16) in cat:
                cat[int(a, 16)] = dict(cat[int(a, 16)], size=n)
    return cat


def target(va, catalog):
    f = catalog.get(va)
    if not f:
        sys.exit(f"0x{va:X} is not a function start in the catalog")
    code = original(va, f["size"])
    for ins in md.disasm(code, va):
        note = ""
        if ins.mnemonic == "call" and ins.op_str.startswith("0x"):
            t = int(ins.op_str, 16)
            note = f"   ; {catalog[t]['name'] if t in catalog else '?'} ({catalog.get(t, {}).get('size', '?')} bytes)"
        print(f"0x{ins.address:08x}  {ins.bytes.hex():<20} {ins.mnemonic} {ins.op_str}{note}")


def all_marked():
    return sorted(c for c in glob.glob(os.path.join(ROOT, "Source", "**", "*.cpp"), recursive=True)
                  if "/lifted/" not in c and markers(c))


def real_starts():
    """Real function starts: data/function_map.json (class_map.py; disasm32 'alias' entries,
    i.e. interior blocks, and not_functions.json tails already dropped)."""
    fm = os.path.join(ROOT, "data", "function_map.json")
    return {int(f["address"], 16) for f in json.load(open(fm))}


def next_targets(n, catalog):
    marks = [(k, va) for c in all_marked() for k, va in markers(c)]
    done = {va for _, va in marks}
    real = real_starts()
    cand = [f for va, f in catalog.items()
            if va in real and not f["is_thunk"] and va not in done
            and not CRT_LO <= va < CRT_HI and not in_asm_band(va)]
    for f in sorted(cand, key=lambda f: (f["size"], len(f["calls_to"])))[:n]:
        print(f"0x{f['address']:06X}  {f['size']:5d} bytes  {len(f['calls_to'])} calls  unmarked")
    if len(cand) < n:
        parked = load_parked()
        ws = json.load(open(WIP_STATUS)) if os.path.exists(WIP_STATUS) else {}
        wip = {va for k, va in marks if k == "WIP"} - {va for k, va in marks if k == "MATCH"}
        open_ = [va for va in wip if f"0x{va:X}" not in parked]
        # closest first: fewest differing instructions from the last full run, then size
        key = lambda va: (ws.get(f"0x{va:X}", {}).get("diff", 10**6), catalog.get(va, {}).get("size", 0))
        if not cand:
            print(f"no unmarked functions left outside the library bands; {len(open_)} open WIPs "
                  f"({len(wip) - len(open_)} parked in data/parked.json), closest first:")
        for va in sorted(open_, key=key)[:n - len(cand)]:
            d = ws.get(f"0x{va:X}", {}).get("diff")
            print(f"0x{va:06X}  {catalog.get(va, {}).get('size', 0):5d} bytes  WIP"
                  + (f"  {d} instructions differ" if d is not None else "  (no diff yet: run match.py)"))


def load_parked():
    return json.load(open(PARKED)) if os.path.exists(PARKED) else {}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="*")
    ap.add_argument("--target", help="print the original asm of a function")
    ap.add_argument("--next", type=int, metavar="N", help="list N unmarked candidates")
    ap.add_argument("-v", "--verbose", action="store_true", help="diff non-matching functions in the full run too")
    ap.add_argument("--func", action="append", metavar="0xADDR",
                    help="with a TU: report/diff only this function (repeatable); MATCH breaks still print")
    ap.add_argument("--asm", action="store_true",
                    help="also write the VC6 /FAs listing to build/vc6/<dir>/<tu>.asm")
    args = ap.parse_args()
    catalog = load_catalog()
    if args.target:
        return target(int(args.target, 16), catalog)
    if args.next:
        return next_targets(args.next, catalog)
    if not os.path.isdir(os.path.join(VC6, "VC98")):
        sys.exit(f"VC6 not found at {VC6} (set VC6_ROOT)")
    cpps = [os.path.abspath(f) for f in args.files] or all_marked()
    if not cpps:
        sys.exit("no TU with MATCH_FUNC/WIP_FUNC markers")
    only = {int(a, 16) for a in args.func} if args.func else None
    compiled = compile_tus(cpps, listing=args.asm)
    status = {}
    results = [r for c in cpps for r in check(c, catalog, args.verbose or bool(args.files), only, status)]
    if not args.files:                           # a full run refreshes the WIP distance cache
        os.makedirs(OUT, exist_ok=True)
        json.dump(status, open(WIP_STATUS, "w"), indent=0, sort_keys=True)
    claimed = [r for r in results if r[0] == "MATCH"]
    ok = sum(1 for r in claimed if r[2])
    wip_ok = [f"0x{va:X}" for k, va, s in results if k == "WIP" and s]
    print(f"[{ok}/{len(claimed)}] MATCH_FUNCs OK, {len(results) - len(claimed)} WIP")
    if wip_ok:
        print("WIP now matching (promote to MATCH_FUNC): " + ", ".join(wip_ok))
    sys.exit(0 if compiled and ok == len(claimed) else 1)


if __name__ == "__main__":
    main()
