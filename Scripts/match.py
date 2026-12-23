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
    match.py x.cpp --func 0xADDR --blk  # block-aligned diff: differing blocks only, no switch tables
    match.py --target 0x461370     # original asm, call targets named from the catalog
    match.py --next 20             # open (unparked) WIPs closest first, then unmarked functions

Distances (WIPs): "N instructions differ" is the flat count (diff_count: difflib over
address-free lines). "blk M" is the block distance (blk_distance): switch tables taken out of
the instruction stream on both sides and compared per case value by aligned target block,
both sides split into basic blocks and aligned (identical blocks anchor, gaps aligned by DP,
moved blocks paired out of order at +1), never more than the flat alignment of the table-free
streams. blk is the honest number on big bodies with in-body tables or repeated blocks
(0x4284B0: 105 vs 5); --next, wip_report.py and wip_triage.py rank by it. The MATCH test is
the byte comparison only and does not use either distance.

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
import tempfile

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
# Per-file flags: the original built some objects with other options (the /Od object
# 0x58F260..0x591BC0 has no optimisation and no /Gy: packed, unaligned function starts;
# docs/source_layout.md). Such a TU says so in its first lines:
#     // VC6_FLAGS: /nologo /c /Od /GX /W3
# which replaces CFLAGS up to the include directories (tools add theirs to CFLAGS).
FLAGS_LINE = re.compile(r"^//\s*VC6_FLAGS:\s*(.+?)\s*$", re.M)


def cflags(cpp):
    """VC6 command-line flags for one TU (CFLAGS or the file's own VC6_FLAGS line)."""
    try:
        with open(cpp, errors="replace") as fh:
            head = fh.read(4096)
    except OSError:
        return list(CFLAGS)
    m = FLAGS_LINE.search(head)
    if not m:
        return list(CFLAGS)
    return m.group(1).split() + CFLAGS[CFLAGS.index("/I"):]
# Per-directory toolchains (Source-relative prefix -> (root, bin, include)); everything
# else uses VC6. XAudio is a prebuilt VC5 SP3 lib: no Rich @comp.id, and VC5 reproduces its
# epilogues (return value before the pops, unmerged pops) that VC6 can't. SP3, not RTM: the
# x87 code and the jump-table filler differ (docs/matching.md).
VC5 = os.environ.get("VC5_ROOT", os.path.join(ROOT, "refs", "vc5sp3"))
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
# Hand-written asm in .text that VC6 C source cannot produce. Matched as naked __asm
# transcriptions in Source/engine-late/inflate_asm.cpp (generated by Scripts/asm_band.py):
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


def compile_tus(cpps, listing=False, out_dir=None, tu_dir=None, quiet=False):
    """One cl.exe run per output directory (wine startup dominates). listing: also
    write the /FAs asm listing next to the obj (build/vc6/<dir>/<tu>.asm).

    out_dir (optional): compile every file in cpps into this one directory (one
    cl.exe run), with the toolchain chosen from tu_dir if given. Used by
    Scripts/permute/permute.py to keep its scratch objects out of build/vc6."""
    by_dir = {}                                  # (directory, flags) -> files
    for c in cpps:
        d = None if out_dir is not None else os.path.dirname(os.path.relpath(c, ROOT))
        by_dir.setdefault((d, tuple(cflags(c))), []).append(c)
    ok = True
    for (d, flags), files in by_dir.items():
        cl, path, inc = toolchain(d or tu_dir or os.path.dirname(os.path.relpath(files[0], ROOT)))
        env = dict(os.environ, WINEDEBUG="-all",
                   WINEPATH=";".join(winpath(p) for p in path), INCLUDE=winpath(inc))
        od = out_dir if d is None else os.path.join(OUT, d)
        os.makedirs(od, exist_ok=True)
        for f in files:                          # a failed compile must not leave a stale obj
            obj = os.path.join(od, os.path.splitext(os.path.basename(f))[0] + ".obj")
            if os.path.exists(obj):
                os.remove(obj)
        extra = ["/FAs", "/Fa" + winpath(od) + "\\"] if listing else []
        # Temp files instead of PIPE: a persistent wineserver inherits pipe fds
        # and can keep communicate() waiting after cl.exe has exited.
        # On a loaded machine wine can lose a cl.exe run: no obj and no error line. Those
        # files get one more run; a real compile error is never retried.
        text, todo = "", files
        for retry in (False, True):
            with tempfile.TemporaryFile() as out:
                r = subprocess.run(["wine", cl, *flags, *extra,
                                    "/Fo" + winpath(od) + "\\", *[winpath(f) for f in todo]],
                                   cwd=ROOT, env=env, stdin=subprocess.DEVNULL,
                                   stdout=out, stderr=subprocess.STDOUT)
                out.seek(0)
                text += out.read().decode("utf-8", "replace")
            if r.returncode == 0 or re.search(r"\berror\b", text):
                break
            todo = [f for f in todo if not os.path.exists(
                os.path.join(od, os.path.splitext(os.path.basename(f))[0] + ".obj"))]
            if retry or not todo:
                break
            print("compile run lost, retrying %d file(s) in %s" % (len(todo), d), file=sys.stderr)
        if not quiet:
            for line in text.splitlines():
                if re.search(r"error|warning", line):
                    print(line)
        ok &= r.returncode == 0
    return ok


def read_coff(path):
    """{symbol name: (code bytes, set of masked byte offsets)} for every
    function symbol that starts a /Gy COMDAT section."""
    return {n: (d, m) for n, (d, m, _) in read_coff_full(path).items()}


def read_coff_full(path):
    """read_coff plus each section's relocations as [(offset, target)], target being the
    offset inside the same section a relocation points to (switch tables and their
    entries: VC6 relocates them against label symbols of the function's own section),
    else None. Used by the block distance (blk_distance)."""
    b = open(path, "rb").read()
    _, nsec, _, symoff, nsym, opt, _ = struct.unpack_from("<HHIIIHH", b, 0)
    strtab = symoff + nsym * 18
    syms = {}                                    # symbol index -> (section number, value)
    i = 0
    while i < nsym:
        _, value, secnum, _, _, naux = struct.unpack_from("<8sIhHBB", b, symoff + i * 18)
        syms[i] = (secnum, value)
        i += 1 + naux
    secs = []
    for i in range(nsec):
        s = 20 + opt + i * 40
        size, raw, reloc, _, nreloc = struct.unpack_from("<IIIIH", b, s + 16)
        data = b[raw:raw + size]
        masked = set()
        rels = []
        for r in range(nreloc):
            rva, si, rtype = struct.unpack_from("<IIH", b, reloc + r * 10)
            masked.update(range(rva, rva + 4))   # masks DIR32/REL32 targets; Scripts/check_calls.py checks them
            sec, val = syms.get(si, (0, 0))
            tgt = None
            if sec == i + 1 and rtype == 6 and rva + 4 <= len(data):   # DIR32 into this section
                tgt = val + struct.unpack_from("<I", data, rva)[0]
            rels.append((rva, tgt))
        secs.append((data, masked, rels))
    fsyms = []                                   # (section, value, name) of function symbols
    i = 0
    while i < nsym:
        name, value, secnum, typ, sclass, naux = struct.unpack_from("<8sIhHBB", b, symoff + i * 18)
        if name[:4] == b"\0\0\0\0":
            o = strtab + struct.unpack_from("<I", name, 4)[0]
            name = b[o:b.index(b"\0", o)]
        name = name.rstrip(b"\0").decode()
        if typ == 0x20 and secnum > 0:
            fsyms.append((secnum, value, name))
        i += 1 + naux
    funcs = {}
    starts = {}
    for sec, value, name in fsyms:
        starts.setdefault(sec, set()).add(value)
    for sec, value, name in fsyms:
        data, masked, rels = secs[sec - 1]
        if len(starts[sec]) == 1:                # /Gy: one function per COMDAT section
            if value == 0:
                funcs[name] = secs[sec - 1]
            continue
        # no /Gy (a VC6_FLAGS TU): several functions packed in one .text; cut at the next start
        end = min([v for v in starts[sec] if v > value] + [len(data)])
        funcs[name] = (data[value:end], {o - value for o in masked if value <= o < end},
                       [(o - value, None if t is None else t - value) for o, t in rels if value <= o < end])
    return funcs


def markers(cpp):
    return [(m.group(1), int(m.group(2), 16)) for m in MARKER.finditer(open(cpp, errors="replace").read())]


_XTORS = None
XTOR_DEF = re.compile(r"\b([A-Za-z_]\w*)\s*::\s*(~?)\s*([A-Za-z_]\w*)\s*\(")


def xtor_markers():
    """{va: (class, "0" ctor / "1" dtor, ordinal, count)} for every MATCH/WIP marker in
    Source/ whose body is a constructor or destructor (`X::X(` / `X::~X(` right after the
    marker). ordinal/count: its position among that class's ctors (dtors) in its file.
    A ctor's symbol (`??0X@@...`) carries no address suffix, so find_symbol falls back to
    this when the class name has no address either (structure pass 2)."""
    global _XTORS
    if _XTORS is not None:
        return _XTORS
    _XTORS = {}
    for p in glob.glob(os.path.join(ROOT, "Source", "**", "*.cpp"), recursive=True):
        if "/Source/lifted/" in p or "/Source/host/" in p:
            continue
        s = open(p, errors="replace").read()
        per = {}
        for m in MARKER.finditer(s):
            va = int(m.group(2), 16)
            # the definition head: up to the body's `{` (comments between marker and head allowed)
            head = s[m.end():m.end() + 2000]
            cut = head.find("{")
            head = re.sub(r"//[^\n]*|/\*.*?\*/", " ", head[:cut] if cut >= 0 else head, flags=re.S)
            d = XTOR_DEF.search(head)
            if not d or d.group(1) != d.group(3) or head[:d.start()].count("(") != head[:d.start()].count(")"):
                continue
            if re.search(r"\b(MATCH|WIP)_FUNC\b", head[:d.start()]):
                continue
            key = (d.group(1), "1" if d.group(2) else "0")
            per.setdefault(key, []).append(va)
        for (cls, k), vas in per.items():
            for i, va in enumerate(vas):
                _XTORS.setdefault(va, (cls, k, i, len(vas)))
    return _XTORS


def find_symbol(funcs, va):
    """Match the address suffix in the function-name part only.

    The full mangled name includes the class, and many recovered class names
    embed the address of their anchor function (C_cluster_4CED80). Searching
    the whole symbol then finds every member of that class, not one function.
    A constructor / destructor of a class whose name carries no address
    (`??0TRIBE_Tech_Tree@@...`) is found through its marker in Source/
    (xtor_markers): the class's only `??0X@@` / `??1X@@` symbol in the obj, or,
    with several overloads, the one at the marker's position among them.
    """
    tag = f"_{va:X}"
    hits = []
    for n in funcs:
        bare = n[1:] if n[:1] in ("?", "_") else n
        name = bare.split("@", 1)[0]
        if re.search(tag + r"(?![0-9A-F])", name, re.I):
            hits.append(n)
    if not hits:
        x = xtor_markers().get(va)
        if x:
            cls, k, i, cnt = x
            cands = [n for n in funcs if n.startswith("??%s%s@@" % (k, cls))]
            if len(cands) == 1:
                return cands[0]
            if len(cands) == cnt and cnt > 1:
                return cands[i]
            return None if not cands else cands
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


RELOC_NUM = re.compile(r"(?<![\w(*])(0x[0-9a-f]+|\d+)(?![\w)])")


def asm_lines(code, base, masked=()):
    out = []
    for ins in md.disasm(code, base):
        off = ins.address - base
        reloc = any(o in masked for o in range(off, off + ins.size))
        text = f"{ins.mnemonic} {ins.op_str}".strip()
        if reloc:                                # relocated operand: compare shape only
            # hex and decimal operands alike: an unresolved reloc in our obj encodes as 0
            # (`push 0`, `[0]`), which would otherwise count as a differing instruction
            # (not a SIB scale: `[eax*4]` keeps its 4)
            text = RELOC_NUM.sub("<reloc>", text)
        out.append((off, text))
    return out


IMAGE_ADDR = re.compile(r"\b0x[4-7][0-9a-f]{5}\b")
BRANCH = re.compile(r"^(j\w+|loop\w*|call) (0x[0-9a-f]+|\d+|<reloc>)$")


def _distance_text(text):
    """Address-free spelling for the distance: image addresses (globals, tables) and
    direct branch/call targets become placeholders on both sides."""
    if IMAGE_ADDR.search(text):                  # the original's relocated instruction: every
        text = RELOC_NUM.sub("<reloc>", text)    # number, as asm_lines does for ours
    text = BRANCH.sub(r"\1 L", text)
    # a relocated displacement that is 0 in our obj disassembles without it
    # (`[eax]` vs the original's `[eax + 0x6xxxxx]`)
    # and the SEH chain `fs:[0]` is never relocated, but shares an instruction-level mask
    return text.replace(" + <reloc>]", "]").replace("fs:[<reloc>]", "fs:[0]")


def diff_count(orig, ours, masked):
    """Instructions that differ: the WIP distance. Each side is normalised on its own
    (ours: masked relocations; original, which has no relocations: image addresses;
    both: direct branch targets), so a size shift early in the body doesn't make
    every later relocated operand or jump count as a difference (it once inflated
    large WIPs ~40x; docs/matching.md "Lessons from the three largest WIPs")."""
    a = [_distance_text(t) for _, t in asm_lines(orig, 0)]
    b = [_distance_text(t) for _, t in asm_lines(ours, 0, masked)]
    sm = difflib.SequenceMatcher(a=a, b=b, autojunk=False)
    return sum(max(i2 - i1, j2 - j1) for tag, i1, i2, j1, j2 in sm.get_opcodes() if tag != "equal")


# ---- block distance (blk): jump tables out, blocks aligned -------------------------------
# diff_count misleads on big bodies: switch tables inside the body (the original's, when the
# catalog size covers them; ours, appended past the code) disassemble as junk that a 2-byte
# shift misaligns, and near-identical repeated blocks make difflib pair block 2 with block 3
# (0x4284B0: 105 for one real difference; 0x44F1D0 118 -> 293 when the source got better).
# blk_distance takes the tables out of the instruction stream (compared on their own, entry by
# entry, by the aligned block each entry jumps to), splits both sides into blocks and aligns
# the blocks; blk = sum of the per-block line distances + gaps + differing table entries.
TABLE_JMP = re.compile(r"^jmp dword ptr \[e\w\w\*4(?: \+ 0x[0-9a-f]+)?\]$")      # ours: disp 0 prints as [eax*4]
TABLE_BYTE = re.compile(r"^(?:mov|movzx) \w+, byte ptr \[e\w\w(?: \+ 0x[0-9a-f]+)?\]$")
FILLERS = (b"\x8d\x49\x00", b"\x8b\xff", b"\x90\x8b\xff", b"\x8d\x40\x00", b"\x90", b"\x8d\x64\x24\x00")


def _bound_before(prev):
    """Entry count from the bounds check before a table jump: `cmp r, N; ja` -> N + 1."""
    for t in reversed(prev[-6:]):
        m = re.match(r"^cmp \w+, (0x[0-9a-f]+|\d+)$", t)
        if m:
            return int(m.group(1), 0) + 1
    return None


def code_layout(code, limit, ref, base=0, reloc_target=None):
    """Instructions of a function with its switch tables taken out.

    code: the bytes (may extend past limit so tables just after the body can be read);
    limit: where code ends (the original: its catalog size; ours: the section);
    ref(off, ins_size) -> table offset referenced by the instruction at off, or None (the
    original: an absolute disp inside the function; ours: a relocation to our own section);
    base: the function's VA (the original's table entries are absolute).
    reloc_target: ours only, {offset: target} of the relocations (dword table entries).
    Returns (ins, tables): ins = [(off, size, mnemonic, op_str)], tables = [dict(off, kind,
    n, entries)] in order of first reference (dword entries are offsets in the function)."""
    tables = {}                                  # table offset -> dict
    order = []
    ins_out = []
    prev = []
    pos = 0
    pending_bytes = []                           # byte-table dicts whose dword-table count follows
    while pos < limit:
        t = next((tb for tb in tables.values() if tb["off"] <= pos < tb["end"]), None)
        if t is not None:
            pos = t["end"]
            continue
        nxt = min([tb["off"] for tb in tables.values() if tb["off"] > pos] + [limit])
        # alignment filler right before a table
        if nxt < limit and nxt in tables and code[pos:nxt] in FILLERS:
            pos = nxt
            continue
        got = list(md.disasm(code[pos:min(nxt, pos + 15)], pos, count=1))
        if not got:
            pos += 1                             # undecodable byte (data we did not find): skip
            continue
        ins = got[0]
        text = f"{ins.mnemonic} {ins.op_str}".strip()
        ins_out.append((ins.address, ins.size, ins.mnemonic, ins.op_str))
        for pat, kind in ((TABLE_JMP, "dword"), (TABLE_BYTE, "byte")):
            if pat.match(text):
                toff = ref(ins.address, ins.size)
                if toff is not None and toff >= 0 and toff not in tables:
                    n = _bound_before(prev)
                    tb = dict(off=toff, kind=kind, n=n, end=toff + (4 if kind == "dword" else 1) * (n or 1),
                              ref=ins.address)
                    tables[toff] = tb
                    order.append(tb)
                    if kind == "byte":
                        pending_bytes.append(tb)
                    elif pending_bytes:            # dword table indexed by a byte table
                        bt = pending_bytes.pop()
                        tb["byte"] = bt
                        bt["entries"] = list(code[bt["off"]:bt["off"] + (bt["n"] or 0)])
                        if bt["entries"]:
                            tb["n"] = max(bt["entries"]) + 1
                            tb["end"] = toff + 4 * tb["n"]
        prev.append(text)
        pos += ins.size
    for tb in order:
        if tb["kind"] == "dword":
            n = tb["n"]
            ents = []
            k = 0
            while (n is None and k < 1024) or (n is not None and k < n):
                o = tb["off"] + 4 * k
                if o + 4 > len(code):
                    break
                if reloc_target is not None:
                    v = reloc_target.get(o)
                else:
                    v = struct.unpack_from("<I", code, o)[0] - base
                if v is None or not 0 <= v < limit or (n is None and k and o in tables):
                    break
                ents.append(v)
                k += 1
            tb["entries"] = ents
            tb["end"] = tb["off"] + 4 * len(ents)
        else:
            tb.setdefault("entries", list(code[tb["off"]:tb["off"] + (tb["n"] or 0)]))
    # drop instructions decoded inside a table found later (a table placed before its reference)
    spans = [(tb["off"], tb["end"]) for tb in order]
    ins_out = [i for i in ins_out if not any(a <= i[0] < b for a, b in spans)]
    return ins_out, order


_JCC = re.compile(r"^(j\w+|loop\w*)$")


def _blocks(ins, tables, texts):
    """Split into blocks: leaders = 0, jump/table targets, the instruction after a jump/ret.
    Returns (list of (start offset, [texts], [offsets]), offset -> block index)."""
    if not ins:
        return [], {}
    leaders = {ins[0][0]}
    for k, (off, size, mn, op) in enumerate(ins):
        if _JCC.match(mn) or mn.startswith("ret"):
            if mn != "ret" and re.fullmatch(r"0x[0-9a-f]+|\d+", op):
                leaders.add(int(op, 0))
            if k + 1 < len(ins):
                leaders.add(ins[k + 1][0])
    for tb in tables:
        if tb["kind"] == "dword":
            leaders.update(tb["entries"])
    blocks, idx = [], {}
    for (off, size, mn, op), t in zip(ins, texts):
        if off in leaders or not blocks:
            blocks.append((off, [], []))
        blocks[-1][1].append(t)
        blocks[-1][2].append(off)
        idx[off] = len(blocks) - 1
    return blocks, idx


def _line_dist(a, b):
    if a == b:
        return 0
    sm = difflib.SequenceMatcher(a=a, b=b, autojunk=False)
    return sum(max(i2 - i1, j2 - j1) for tag, i1, i2, j1, j2 in sm.get_opcodes() if tag != "equal")


def _align_gap(A, B, pairs, ia, ib):
    """Optimal order-preserving alignment of block lists A, B (DP; gap = block length,
    pair = line distance). Appends (i, j) pairs (offset by ia, ib) and returns the cost."""
    n, m = len(A), len(B)
    if n == 0 or m == 0:
        return sum(len(x) for x in A) + sum(len(x) for x in B)
    if n * m > 6000:                             # too big: pair by position, rest as gaps
        cost = 0
        for k in range(min(n, m)):
            cost += _line_dist(A[k], B[k])
            pairs.append((ia + k, ib + k))
        return cost + sum(len(x) for x in A[m:]) + sum(len(x) for x in B[n:])
    INF = float("inf")
    D = [[INF] * (m + 1) for _ in range(n + 1)]
    P = [[None] * (m + 1) for _ in range(n + 1)]
    D[0][0] = 0
    for i in range(n + 1):
        for j in range(m + 1):
            d = D[i][j]
            if d == INF:
                continue
            if i < n and d + len(A[i]) < D[i + 1][j]:
                D[i + 1][j], P[i + 1][j] = d + len(A[i]), (i, j, False)
            if j < m and d + len(B[j]) < D[i][j + 1]:
                D[i][j + 1], P[i][j + 1] = d + len(B[j]), (i, j, False)
            if i < n and j < m:
                c = d + _line_dist(A[i], B[j])
                if c < D[i + 1][j + 1]:
                    D[i + 1][j + 1], P[i + 1][j + 1] = c, (i, j, True)
    i, j, out = n, m, []
    while (i, j) != (0, 0):
        pi, pj, pair = P[i][j]
        if pair:
            out.append((ia + pi, ib + pj))
        i, j = pi, pj
    pairs.extend(reversed(out))
    return D[n][m]


def align_blocks(A, B):
    """(cost, [(i, j) block pairs]): identical blocks anchor (difflib over whole blocks),
    the stretches between anchors are aligned optimally."""
    ka, kb = [tuple(x) for x in A], [tuple(x) for x in B]
    sm = difflib.SequenceMatcher(a=ka, b=kb, autojunk=False)
    cost, pairs = 0, []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            pairs.extend((i1 + k, j1 + k) for k in range(i2 - i1))
        else:
            cost += _align_gap(A[i1:i2], B[j1:j2], pairs, i1, j1)
    # moved blocks: a block left unpaired on both sides (placed elsewhere) pairs out of order
    # at its line distance + 1 when that is cheaper than two gaps
    ua = sorted(set(range(len(A))) - {i for i, _ in pairs})
    ub = sorted(set(range(len(B))) - {j for _, j in pairs})
    if ua and ub and len(ua) * len(ub) <= 40000:
        cand = []
        for i in ua:
            for j in ub:
                la, lb = len(A[i]), len(B[j])
                if abs(la - lb) + 1 >= la + lb:   # can't beat two gaps
                    continue
                d = _line_dist(A[i], B[j]) + 1
                if d < la + lb:
                    cand.append((d - la - lb, d, i, j))
        cand.sort()
        used_a, used_b = set(), set()
        for _, d, i, j in cand:
            if i in used_a or j in used_b:
                continue
            used_a.add(i)
            used_b.add(j)
            cost += d - len(A[i]) - len(B[j])
            pairs.append((i, j))
        pairs.sort()
    return cost, pairs


def _switches(tables, bidx):
    """Per switch (a dword jump table, with its byte index table if any): (block of the
    jump instruction, [target block per case value])."""
    out = []
    for tb in tables:
        if tb["kind"] != "dword":
            continue
        dw = tb["entries"]
        if "byte" in tb:
            cases = [dw[b] if b < len(dw) else None for b in tb["byte"]["entries"]]
        else:
            cases = dw
        out.append((bidx.get(tb["ref"]), [bidx.get(t) for t in cases]))
    return out


def _table_distance(tab_o, tab_b, io, ib, pmap):
    """Switch tables compared on their own: switches pair through their jump's aligned block;
    per pair, the case values whose target blocks are not aligned to each other (+ the length
    difference). A switch's cost is capped at its number of distinct targets + 1 (a switch
    with another case layout is that many dispatch differences, not one per table byte);
    an unpaired switch costs its distinct targets."""
    so, sb = _switches(tab_o, io), _switches(tab_b, ib)
    used = set()
    total = 0
    for blk_o, co in so:
        k = next((k for k, (blk_b, _) in enumerate(sb)
                  if k not in used and blk_o is not None and pmap.get(blk_o) == blk_b), None)
        if k is None:
            total += len(set(co))
            continue
        used.add(k)
        cb = sb[k][1]
        d = sum(1 for x, y in zip(co, cb) if x is None or pmap.get(x) != y) + abs(len(co) - len(cb))
        total += min(d, max(len(set(co)), len(set(cb))) + 1)
    total += sum(len(set(cb)) for k, (_, cb) in enumerate(sb) if k not in used)
    return total


def _jump_targets(ins):
    out = {}
    for off, size, mn, op in ins:
        if _JCC.match(mn) and re.fullmatch(r"0x[0-9a-f]+|\d+", op):
            out[off] = int(op, 0)
    return out


def _jump_distance(ins_o, ins_b, Bo, Bb, io, ib, pairs, pmap, sites=None):
    """Direct jumps on equal aligned lines whose targets are not aligned blocks.
    sites: list to append (orig offset, our offset) of each such jump to."""
    to, tb = _jump_targets(ins_o), _jump_targets(ins_b)
    n = 0
    for i, j in pairs:
        a, b = Bo[i], Bb[j]
        sm = difflib.SequenceMatcher(a=a[1], b=b[1], autojunk=False)
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag != "equal":
                continue
            for k in range(i2 - i1):
                oa, ob = a[2][i1 + k], b[2][j1 + k]
                if oa in to and ob in tb:
                    x, y = io.get(to[oa]), ib.get(tb[ob])
                    if x is None or y is None or pmap.get(x) != y:
                        n += 1
                        if sites is not None:
                            sites.append((oa, ob))
    return n


def blk_distance(orig_full, size, va, ours, masked, rels):
    """Block-aligned distance with switch tables compared separately.

    orig_full: the original's bytes from va (at least size; more lets tables just past the
    body be read); ours/masked/rels: our COFF section (read_coff_full).
    Returns dict(blk, lines, tables, nblocks_o, nblocks_b, first): blk = lines + tables;
    first = (orig offset, our offset) of the first differing aligned block, or None."""
    def ref_o(off, sz):
        if sz < 6:
            return None
        v = struct.unpack_from("<I", orig_full, off + sz - 4)[0] - va
        return v if 0 <= v < len(orig_full) else None
    rt = {o: t for o, t in rels if t is not None}

    def ref_b(off, sz):
        if sz < 6:
            return None
        return rt.get(off + sz - 4)
    ins_o, tab_o = code_layout(orig_full, size, ref_o, base=va)
    lim_b = len(ours)
    ins_b, tab_b = code_layout(ours, lim_b, ref_b, reloc_target=rt)
    # trailing padding (ours: /Gy alignment; the original: inter-function nops the catalog
    # size covers): nop/int3 runs after the last real instruction
    for ins in (ins_o, ins_b):
        while len(ins) > 1 and ins[-1][2] in ("nop", "int3"):
            ins.pop()
    # filler between the end of our code and the first table
    if tab_b:
        first_tab = min(tb["off"] for tb in tab_b)
        while ins_b and ins_b[-1][0] >= first_tab - 3 and ours[ins_b[-1][0]:first_tab] in FILLERS:
            ins_b.pop()
    to = [_distance_text(f"{mn} {op}".strip()) for _, _, mn, op in ins_o]
    tb_ = []
    for off, sz, mn, op in ins_b:
        t = f"{mn} {op}".strip()
        if any(o in masked for o in range(off, off + sz)):
            t = RELOC_NUM.sub("<reloc>", t)
        tb_.append(_distance_text(t))
    Bo, io = _blocks(ins_o, tab_o, to)
    Bb, ib = _blocks(ins_b, tab_b, tb_)
    cost, pairs = align_blocks([x[1] for x in Bo], [x[1] for x in Bb])
    first = None
    for i, j in pairs:
        if Bo[i][1] != Bb[j][1]:
            first = (Bo[i][0], Bb[j][0])
            break
    pmap = dict(pairs)
    # first unpaired block counts too
    paired_o = {i for i, _ in pairs}
    for i, (off, lines, _) in enumerate(Bo):
        if i not in paired_o and (first is None or off < first[0]):
            first = (off, None)
            break
    tdiff = _table_distance(tab_o, tab_b, io, ib, pmap)
    # block boundaries that moved (a cross-jumped call now heads the next block) make the
    # block alignment count a moved line twice; the flat alignment of the same table-free
    # streams is another valid alignment: take the cheaper explanation
    cost = min(cost, _line_dist(to, tb_))
    # branch targets are folded to `L` in the line text: a jump that lands in another block
    # (other tail merging / return block sharing) counts once per jump
    sites = []
    jdiff = _jump_distance(ins_o, ins_b, Bo, Bb, io, ib, pairs, pmap, sites)
    cost += jdiff
    # where the differences are, (orig offset, our offset), in the original's order: the first
    # differing line of each differing pair, each mis-targeted jump, unpaired blocks
    last_b = 0
    paired_b = {j for _, j in pairs}
    for i, j in sorted(pairs):
        a, b = Bo[i], Bb[j]
        if a[1] != b[1]:
            k = next((k for k in range(min(len(a[1]), len(b[1]))) if a[1][k] != b[1][k]),
                     min(len(a[1]), len(b[1])))
            sites.append((a[2][min(k, len(a[2]) - 1)], b[2][min(k, len(b[2]) - 1)] if b[2] else b[0]))
    pos_b = {i: j for i, j in pairs}
    for i in range(len(Bo)):
        if i in pos_b:
            last_b = Bb[pos_b[i]][0]
        elif i not in paired_o:
            sites.append((Bo[i][0], last_b))
    for j in range(len(Bb)):
        if j not in paired_b:
            prev_o = max((Bo[i][0] for i, jj in pairs if jj < j), default=0)
            sites.append((prev_o, Bb[j][0]))
    sites.sort()
    blk = cost + tdiff
    return dict(blk=blk, lines=cost, jumps=jdiff, sites=sites, tables=tdiff, nblocks_o=len(Bo), nblocks_b=len(Bb),
                first=first, blocks=(Bo, Bb, pairs))


def show_blk_diff(bk):
    """The block-aligned diff: only the aligned block pairs that differ, and unpaired blocks."""
    Bo, Bb, pairs = bk["blocks"]
    po, pb = {i for i, _ in pairs}, {j for _, j in pairs}
    rows = [(Bo[i][0], i, j) for i, j in pairs if Bo[i][1] != Bb[j][1]]
    rows += [(Bo[i][0], i, None) for i in range(len(Bo)) if i not in po]
    rows += [(Bb[j][0], None, j) for j in range(len(Bb)) if j not in pb]
    for _, i, j in sorted(rows, key=lambda r: r[0]):
        a = Bo[i][1] if i is not None else []
        b = Bb[j][1] if j is not None else []
        print(f"  -- block {'%04x' % Bo[i][0] if i is not None else '----'} / "
              f"{'%04x' % Bb[j][0] if j is not None else '----'}")
        sm = difflib.SequenceMatcher(a=a, b=b, autojunk=False)
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            for k in range(max(i2 - i1, j2 - j1)):
                l = a[i1 + k] if i1 + k < i2 else ""
                r = b[j1 + k] if j1 + k < j2 else ""
                print(f"  {' ' if tag == 'equal' else '!'} {l:<44} {r}")
    print(f"  blk {bk['blk']} = lines {bk['lines']} (of them {bk['jumps']} jumps to another block) "
          f"+ switch-table entries {bk['tables']}")


BLK_DIFF = False


def blk_of(va, size, ours, masked, rels):
    """blk_distance for one compiled function, or None if it fails (never breaks a run)."""
    try:
        orig = original(va, max(size, len(ours)) + 2048)
        r = blk_distance(orig, size, va, ours, masked, rels)
        if r["blk"] == 0:                        # bytes differ (the caller checked): never report 0
            r["blk"] = 1
        return r
    except Exception:                            # noqa: BLE001 - the distance is advisory
        return None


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


def analyze(ours, masked, va, catalog):
    """Score one function's COFF section against the original: (same, nd, size,
    len(ours), body). Trims trailing /Gy padding and appended jump tables exactly
    as check() did; shared by check() and Scripts/permute/permute.py."""
    size = catalog.get(va, {}).get("size", len(ours))
    extra = ours[size:] if len(ours) > size else b""
    orig = original(va, max(size, len(ours)))
    tail_ok = all((size + i) in masked or b in (0x90, 0xcc) or orig[size + i] == b
                  for i, b in enumerate(extra))
    same = len(ours) >= size and tail_ok and all(
        o in masked or orig[o] == ours[o] for o in range(size))
    body = ours                              # drop our trailing /Gy alignment padding for the diff
    while body and body[-1] in (0x90, 0xCC) and (len(body) > size or orig[len(body) - 1] != body[-1]):
        body = body[:-1]
    # and our appended jump tables (whole relocated dwords at the end): data, not code
    while len(body) >= 4 and all(o in masked for o in range(len(body) - 4, len(body))):
        body = body[:-4]
        while body and body[-1] in (0x90, 0xCC) and len(body) > size:
            body = body[:-1]
    nd = 0 if same else diff_count(orig[:size], body, masked)
    return same, nd, size, len(ours), body


def score_obj(obj, va, catalog):
    """(diff, size_diff) for va's symbol in an obj, or None if missing/ambiguous."""
    funcs = read_coff(obj) if os.path.exists(obj) else {}
    sym = find_symbol(funcs, va)
    if not isinstance(sym, str):
        return None
    same, nd, size, n, _ = analyze(funcs[sym][0], funcs[sym][1], va, catalog)
    return nd, abs(n - size), same


def check(cpp, catalog, diff, only=None, status=None):
    """only: set of VAs to report/diff (others are still checked, silently).
    status: dict filled with {"0xVA": instructions differing} for WIPs."""
    obj = os.path.join(OUT, os.path.splitext(os.path.relpath(cpp, ROOT))[0] + ".obj")
    full = read_coff_full(obj) if os.path.exists(obj) else {}
    funcs = {n: (d, m) for n, (d, m, _) in full.items()}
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
        orig = original(va, max(size, len(ours)))
        # A /Gy COMDAT section can carry local jump tables after the function
        # body, which the catalog's size does not count. Accept that tail only
        # when every extra byte is a masked relocation, nop/cc padding, or equal
        # to the original byte there (byte switch-index tables, e.g. 0x5BAD80),
        # so appended real instructions still fail.
        same, nd, _, _, body = analyze(ours, masked, va, catalog)
        # relocations into the function itself (switch tables): a wrong target is a case label on the wrong block
        wrong = [o for o, t in full[sym][2] if t is not None and o + 4 <= len(orig)
                 and struct.unpack_from("<I", orig, o)[0] != (va + t) & 0xffffffff] if same else []
        same = same and not wrong
        bk = None if same else blk_of(va, size, ours, masked, full[sym][2])
        st = "OK" if same else "FAIL!" if kind == "MATCH" else "differs"
        if status is not None and kind == "WIP":
            status[f"0x{va:X}"] = {"diff": nd, "ours": len(ours), "orig": size}
            if bk:
                status[f"0x{va:X}"].update(blk=bk["blk"], blk_tables=bk["tables"])
        if show or (kind == "MATCH" and not same):
            print(f"{kind}_FUNC 0x{va:X} {sym}: {st}"
                  + ("" if same else f"  (ours {len(ours)} bytes, original {size}, {nd} instructions differ"
                     + (f", blk {bk['blk']}" if bk else "") + ")"))
            if wrong:
                print(f"    {len(wrong)} switch-table entries point to another block, first at +0x{wrong[0]:x}")
            if not same and diff and show:
                if BLK_DIFF and bk:
                    show_blk_diff(bk)
                else:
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
    """Open (unparked) WIPs closest first, then unmarked real functions smallest first.
    Every game function outside the library bands is marked, so the WIPs are the queue;
    the unmarked remainder is XAudio's large bodies."""
    marks = [(k, va) for c in all_marked() for k, va in markers(c)]
    done = {va for _, va in marks}
    parked = load_parked()
    ws = json.load(open(WIP_STATUS)) if os.path.exists(WIP_STATUS) else {}
    wip = {va for k, va in marks if k == "WIP"} - {va for k, va in marks if k == "MATCH"}
    open_ = [va for va in wip if f"0x{va:X}" not in parked]
    # closest first: the block distance (blk, honest on big bodies) from the last full run,
    # else the flat count, then the flat count, then size
    def key(va):
        w = ws.get(f"0x{va:X}", {})
        return (w.get("blk", w.get("diff", 10**6)), w.get("diff", 10**6), catalog.get(va, {}).get("size", 0))
    print(f"# {len(open_)} open WIPs ({len(wip) - len(open_)} parked in data/parked.json), closest first (by blk)")
    shown = 0
    for va in sorted(open_, key=key)[:n]:
        w = ws.get(f"0x{va:X}", {})
        d = w.get("diff")
        print(f"0x{va:06X}  {catalog.get(va, {}).get('size', 0):5d} bytes  WIP"
              + (f"  {d} instructions differ" + (f", blk {w['blk']}" if "blk" in w else "")
                 if d is not None else "  (no diff yet: run match.py)"))
        shown += 1
    if shown < n:
        real = real_starts()
        cand = [f for va, f in catalog.items()
                if va in real and not f["is_thunk"] and va not in done and f"0x{va:X}" not in parked
                and not CRT_LO <= va < CRT_HI and not in_asm_band(va)]
        for f in sorted(cand, key=lambda f: (f["size"], len(f["calls_to"])))[:n - shown]:
            print(f"0x{f['address']:06X}  {f['size']:5d} bytes  {len(f['calls_to'])} calls  unmarked")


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
    ap.add_argument("--blk", action="store_true",
                    help="show the block-aligned diff (only differing blocks, switch tables left out)")
    args = ap.parse_args()
    global BLK_DIFF
    BLK_DIFF = args.blk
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
