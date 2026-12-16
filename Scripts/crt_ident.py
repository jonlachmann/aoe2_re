#!/usr/bin/env python3
"""Identify the exe's CRT band against Microsoft's real VC6 libraries.

    ./venv/bin/python Scripts/crt_ident.py            # -> data/crt_ident.json + summary
    ./venv/bin/python Scripts/crt_ident.py -v         # also list near/unknown entries
    ./venv/bin/python Scripts/crt_ident.py 0x5F9100   # explain one address

Every real function start (data/function_map.json) in match.py's CRT_LO..CRT_HI
is compared with every function symbol of the COFF objects in
refs/gta2_re_compile_tools/VC98/Lib (LIBC.LIB, LIBCMT.LIB, OLDNAMES.LIB, LIBCP.LIB
and the loose *.OBJ: CHKSTK, FP10, ...). Relocated bytes (DIR32/REL32/...) are masked on
the library side; the exe has no relocations, so the same positions are masked in
its bytes.

  exact    the library piece's bytes (and, if needed, its section's following
           pieces) match the whole function at its start (masked relocs)
  near     best piece by instruction-level diff ratio (operand addresses
           normalised) >= NEAR_RATIO, or >= REF_RATIO when an identified caller's
           relocation names the symbol or a neighbouring start is identified in the
           same object (tiny bodies need that plus ratio 1.0); the exe CRT is VC6 RTM (8168) +
           MASM 6.13, our LIBC.LIB a later SP, so some bodies differ
  unknown  no confident candidate (best guess still recorded)
  fragment interior piece of an identified function (catalog split it): "parent"
  thunk    linker import thunk `jmp dword ptr [IAT]` (symbol = the import)
  data     bytes that don't decode as code (padding/tables)
  region   unidentified start inside SmartHeap's band (a different SmartHeap version than
           the 3.31 lib): library by region evidence, symbol is the best 3.31 guess
Library = exact/near/fragment/thunk/region (module_report.py, decomp_dashboard.py).

Cross-check: for every exact/near function, each REL32/DIR32 relocation of the
library piece that lands inside the band must hit a function identified as the
relocation's symbol; "xref" in the output = (confirmed, contradicted) counts.

Output data/crt_ident.json {"0xADDR": {"symbol", "object", "status", "score",
"size", ...}}. Names only: no library or game bytes are written.
"""
import difflib
import json
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "Scripts"))
import match  # noqa: E402  (original(), load_catalog(), CRT_LO/CRT_HI, md)
from capstone import Cs, CS_ARCH_X86, CS_MODE_32  # noqa: E402

LIBDIR = os.path.join(ROOT, "refs", "gta2_re_compile_tools", "VC98", "Lib")
# preference order when several libraries carry an identical piece
LIBS = ["LIBC.LIB", "LIBCMT.LIB", "OLDNAMES.LIB", "LIBCP.LIB"]
# third-party static libs linked into the exe: SmartHeap 3.31 from the distribution disk
# image the LEGO Island decomp ships (3rdparty/smartheap/SmartHeap-3.31.img, extracted into
# git-ignored refs/smartheap/img): single-thread SHLW32M first (the exe links /ML), then MT
EXTRA_LIBS = {"SHLW32M.LIB": os.path.join(ROOT, "refs", "smartheap", "img", "MSVC", "SHLW32M.LIB"),
              "SHLW32MT.LIB": os.path.join(ROOT, "refs", "smartheap", "img", "MSVC", "SHLW32MT.LIB")}
OUT = os.path.join(ROOT, "data", "crt_ident.json")
NEAR_RATIO = 0.80   # instruction-diff ratio for a name-confident near match
REF_RATIO = 0.55    # ... when an identified caller's relocation names the symbol
LO, HI = match.CRT_LO, match.CRT_HI
# MicroQuill SmartHeap's band ("SmartHeap Library", MEM_* strings). Starts here that 3.31
# doesn't identify are a different SmartHeap version of the pool core: status "region"
# (library by region evidence; symbol = best 3.31 candidate). Decided 2026-12-16.
SMARTHEAP = (0x5F8EE0, 0x5FC5F0)

RELOC_LEN = {0x06: 4, 0x07: 4, 0x14: 4, 0x0B: 4, 0x0A: 2, 0x0C: 4}  # i386 COFF types
cs = Cs(CS_ARCH_X86, CS_MODE_32)


# ---------------------------------------------------------------- COFF / ar
def ar_members(path):
    data = open(path, "rb").read()
    assert data[:8] == b"!<arch>\n", path
    pos, longnames, out = 8, b"", []
    while pos + 60 <= len(data):
        hdr = data[pos:pos + 60]
        name = hdr[:16].decode("latin1").rstrip()
        size = int(hdr[48:58].decode().strip())
        body = data[pos + 60:pos + 60 + size]
        pos += 60 + size + (size & 1)
        if name == "/" or name == "/<ECSYMBOLS>/":
            continue
        if name == "//":
            longnames = body
            continue
        if name.startswith("/") and name[1:].isdigit():
            off = int(name[1:])
            name = longnames[off:longnames.index(b"\0", off) if b"\0" in longnames[off:] else None]
            name = name.decode("latin1").rstrip("/\n")
        else:
            name = name.rstrip("/")
        out.append((name, body))
    return out


def coff_pieces(objname, data):
    """Function pieces of one COFF object: dicts with name, bytes, relocs."""
    if len(data) < 20:
        return []
    mach, nsec, _, symptr, nsym, optsz, _ = struct.unpack_from("<HHIIIHH", data, 0)
    if mach != 0x14C or symptr == 0:
        return []  # import object / other machine
    secs = []
    for i in range(nsec):
        o = 20 + optsz + 40 * i
        name = data[o:o + 8].rstrip(b"\0").decode("latin1")
        vsize, vaddr, rawsz, rawptr, relptr, _, nrel, _, ch = struct.unpack_from("<IIIIIIHHI", data, o + 8)
        secs.append(dict(name=name, size=rawsz, raw=data[rawptr:rawptr + rawsz] if rawptr else b"",
                         relptr=relptr, nrel=nrel, ch=ch))
    strtab = symptr + 18 * nsym

    def symname(raw):
        if raw[:4] == b"\0\0\0\0":
            off = struct.unpack_from("<I", raw, 4)[0]
            e = data.index(b"\0", strtab + off)
            return data[strtab + off:e].decode("latin1")
        return raw.rstrip(b"\0").decode("latin1")

    syms, i = [], 0
    while i < nsym:
        o = symptr + 18 * i
        raw = data[o:o + 8]
        val, sec, typ, cls, naux = struct.unpack_from("<IhHBB", data, o + 8)
        syms.append(dict(name=symname(raw), value=val, sec=sec, type=typ, cls=cls, idx=i))
        syms.extend([None] * naux)
        i += 1 + naux
    pieces = []
    for si, s in enumerate(secs, 1):
        if not s["ch"] & 0x20 or not s["raw"]:  # IMAGE_SCN_CNT_CODE
            continue
        relocs = []
        for r in range(s["nrel"]):
            va, symidx, typ = struct.unpack_from("<IIH", data, s["relptr"] + 10 * r)
            tgt = syms[symidx]
            relocs.append((va, typ, tgt["name"] if tgt else "?",
                           (tgt["sec"], tgt["value"]) if tgt else None))
        labels, sub, names = {}, {}, {}
        for sy in syms:
            if not sy or sy["sec"] != si or sy["cls"] not in (2, 3, 6):
                continue
            if sy["cls"] == 3 and sy["value"] == 0 and sy["name"] == s["name"]:
                labels.setdefault(0, None)  # section symbol: start, unnamed
                continue
            if sy["name"].startswith("$") or sy["name"].startswith("??_C@"):
                continue  # $L labels, string literals
            # primary = external or function-typed symbol; MASM's static code
            # labels (LeadUp1, UnwindUpVec, ...) are interior: kept as sublabels
            if sy["cls"] == 2 or sy["type"] == 0x20:
                names.setdefault(sy["value"], set()).add(sy["name"])
                cur = labels.get(sy["value"])
                rank = (sy["cls"] == 2, sy["type"] == 0x20)
                if cur is None or rank > cur[1]:
                    labels[sy["value"]] = (sy["name"], rank)
            else:
                sub.setdefault(sy["value"], sy["name"])
        offs = sorted(labels)
        for k, off in enumerate(offs):
            end = offs[k + 1] if k + 1 < len(offs) else s["size"]
            if labels[off] is None:
                if off in sub:
                    name = sub[off]
                else:
                    name = f"{objname}:{s['name']}"
            else:
                name = labels[off][0]
            body = s["raw"][off:end]
            if not body:
                continue
            rel = [(va - off, typ, tn, tl) for va, typ, tn, tl in relocs if off <= va < end]
            subl = {o - off: n for o, n in sub.items() if off < o < end}
            pieces.append(dict(name=name, obj=objname, sec=si, off=off, bytes=body, relocs=rel, sub=subl,
                               aliases=sorted(names.get(off, {name}))))
    return pieces


def load_pieces():
    pieces = []
    for lib in LIBS + list(EXTRA_LIBS):
        p = EXTRA_LIBS.get(lib) or os.path.join(LIBDIR, lib)
        if os.path.exists(p):
            for name, body in ar_members(p):
                for pc in coff_pieces(os.path.basename(name.replace("\\", "/")), body):
                    pc["lib"] = lib
                    pieces.append(pc)
    for f in sorted(os.listdir(LIBDIR)):
        if f.upper().endswith(".OBJ"):
            for pc in coff_pieces(f, open(os.path.join(LIBDIR, f), "rb").read()):
                pc["lib"] = f
                pieces.append(pc)
    for pc in pieces:
        mask = bytearray(len(pc["bytes"]))
        for va, typ, _, _ in pc["relocs"]:
            for j in range(va, min(va + RELOC_LEN.get(typ, 4), len(mask))):
                mask[j] = 1
        pc["mask"] = bytes(mask)
        pc["solid"] = len(mask) - sum(mask)
        pat = b"".join(b"." if m else re.escape(bytes([b])) for b, m in zip(pc["bytes"], mask))
        pc["re"] = re.compile(pat, re.S)
    return pieces


# ---------------------------------------------------------------- identification
def band_functions():
    fm = json.load(open(os.path.join(ROOT, "data", "function_map.json")))
    ov = json.load(open(os.path.join(ROOT, "data", "size_overrides.json")))
    out = {}
    for f in fm:
        va = int(f["address"], 16)
        if LO <= va < HI:
            out[va] = ov.get(f["address"], f["size"])
    return out


class Image:
    def __init__(self):
        import pefile
        pe = pefile.PE(match.EXE, fast_load=True)
        self.base = pe.OPTIONAL_HEADER.ImageBase
        self.lo = LO
        buf = bytearray(HI - LO)
        for sec in pe.sections:  # the band spans .text and THIS_COD
            a = sec.VirtualAddress + self.base
            lo, hi = max(a, LO), min(a + sec.Misc_VirtualSize, HI)
            if lo < hi:
                buf[lo - LO:hi - LO] = pe.get_data(lo - self.base, hi - lo).ljust(hi - lo, b"\0")
        self.data = bytes(buf)

    def at(self, va, n):
        return self.data[va - self.lo:va - self.lo + n]


def rel_target(img, va, off, typ):
    """Absolute target the exe stores at a relocated field."""
    v = struct.unpack("<I", img.at(va + off, 4))[0] if len(img.at(va + off, 4)) == 4 else None
    if v is None:
        return None
    if typ == 0x14:
        return (va + off + 4 + v) & 0xFFFFFFFF
    if typ == 0x06:
        return v
    return None


def plain(sym):
    """Compare names modulo decoration: leading _, __imp_, @n stdcall suffix."""
    s = sym
    if s.startswith("__imp_"):
        s = s[6:]
    return re.sub(r"@\d+$", "", s.lstrip("_"))


def import_thunks(img):
    """{va: import name} for linker import thunks `jmp dword ptr [IAT]` in the band."""
    import pefile
    pe = pefile.PE(match.EXE)
    iat = {}
    for d in getattr(pe, "DIRECTORY_ENTRY_IMPORT", []):
        for imp in d.imports:
            if imp.name:
                iat[imp.address] = imp.name.decode()
    return iat


def lib_norm(pc):
    """Library piece tokens: relocated fields patched to an out-of-body image
    address, so they normalise to 'A' exactly like the exe's absolute operands."""
    b = bytearray(pc["bytes"])
    for off, typ, _, _ in pc["relocs"]:
        if RELOC_LEN.get(typ, 4) == 4 and off + 4 <= len(b):
            b[off:off + 4] = struct.pack("<I", 0x00700000 - (off + 4 if typ == 0x14 else 0))
    return norm_insns(bytes(b), 0)


IMG_ADDR = re.compile(r"0x(?:[4-7][0-9a-f]{5})\b")


def norm_insns(code, base):
    """Instruction tokens: branch targets inside the body become body-relative,
    anything that looks like an image address (0x400000..0x7FFFFF) becomes 'A'."""
    out, end = [], base + len(code)
    for ins in cs.disasm(code, base):
        op = ins.op_str
        if (ins.mnemonic.startswith("j") or ins.mnemonic in ("call", "loop")) and op.startswith("0x"):
            t = int(op, 16)
            op = f"+{t - base:x}" if base <= t < end else "A"
        else:
            op = IMG_ADDR.sub("A", op)
        out.append(f"{ins.mnemonic} {op}")
    return out


def identify():
    pieces = load_pieces()
    img = Image()
    funcs = band_functions()
    starts = sorted(funcs)
    nxt = {va: (starts[i + 1] if i + 1 < len(starts) else HI) for i, va in enumerate(starts)}
    need = {va: max(1, min(funcs[va], nxt[va] - va)) for va in starts}
    pref = {l: i for i, l in enumerate(LIBS + list(EXTRA_LIBS))}
    secs = {}
    for pc in pieces:
        secs.setdefault((pc["lib"], pc["obj"], pc["sec"]), []).append(pc)
    for lst in secs.values():
        lst.sort(key=lambda p: p["off"])
        for a, b in zip(lst, lst[1:]):
            a["next"] = b
    res = {}

    def cover(pc, va, want):
        """Bytes matched contiguously from va by pc and the section's following pieces."""
        n, q = 0, pc
        while q is not None and n < want and q["re"].match(img.data, va + n - img.lo):
            n += len(q["bytes"])
            q = q.get("next")
        return n

    # 1. exact: masked bytes of a piece (plus its section successors) cover the function
    by_first = {}
    for pc in pieces:
        by_first.setdefault(None if pc["mask"][0] else pc["bytes"][0], []).append(pc)
    def exact_at(va, want):
        """(hits that cover want bytes at va, pieces matching only a prefix)"""
        hits, parts = [], []
        for pc in by_first.get(img.at(va, 1)[0], []) + by_first.get(None, []):
            if pc["solid"] < 4:
                continue
            c = cover(pc, va, want)
            if c >= want:
                hits.append(pc)
            elif c:
                parts.append(pc)
        # the piece closest to the function's own extent, LIBC first
        hits.sort(key=lambda pc: (len(pc["bytes"]) < want, abs(len(pc["bytes"]) - want),
                                  pref.get(pc["lib"], 9)))
        return hits, parts

    def exact_entry(va, hits):
        # every piece that covers the function is a valid name: identical bodies
        # (memcpy/memmove, _ValidateRead/_ValidateWrite, input.c's _inc/fgetc)
        # were folded by the linker (/OPT:ICF) or are exact copies
        return dict(piece=hits[0], status="exact", score=1.0, hits=hits,
                    alts=sorted({plain(n) for h in hits for n in h["aliases"]}),
                    cover=cover(hits[0], va, 1 << 30))

    partial = {}
    for va in starts:
        hits, parts = exact_at(va, need[va])
        if hits:
            res[va] = exact_entry(va, hits)
        elif parts:
            partial[va] = parts

    # 1b. misaligned catalog starts: a start a few bytes past the end of the previous
    # identified body (0x600006: the catalog split asin's thunk at 0x600000 and lost
    # the real start 0x600004). Match at that end; the start becomes a fragment.
    hidden = {}
    for va in starts:
        if va in res:
            continue
        ends = [pva + r["cover"] for pva, r in res.items() if pva < va]
        e = max(ends) if ends else 0
        if 0 < va - e <= 16:
            hits, _ = exact_at(e, nxt[va] - e)
            if hits:
                hidden[e] = exact_entry(e, hits)

    # 2. linker import thunks
    iat = import_thunks(img)
    for va in starts:
        if va not in res and img.at(va, 2) == b"\xff\x25":
            slot = struct.unpack("<I", img.at(va + 2, 4))[0]
            if slot in iat:
                res[va] = dict(piece=None, status="thunk", score=1.0, symbol=iat[slot], obj="import thunk")

    # 3. fragments: a start inside an exact match's extent
    def fragments(kinds):
        for va in starts:
            if va in res:
                continue
            for pva, r in list(res.items()) + list(hidden.items()):
                if r["status"] in kinds and pva < va < pva + r["cover"]:
                    res[va] = dict(piece=None, status="fragment", score=None, parent=pva)
                    break
    fragments(("exact",))

    # 4. near: best piece by instruction diff ratio
    by_obj = {}
    for pc in pieces:
        by_obj.setdefault((pc["lib"], pc["obj"]), []).append(pc)
    cache = {}

    def pnorm(pc):
        if id(pc) not in cache:
            cache[id(pc)] = lib_norm(pc)
        return cache[id(pc)]

    def ratio(a, b):
        return difflib.SequenceMatcher(None, a, b, autojunk=False).ratio()

    def ident_name():
        return {va: (set(r["alts"]) if r.get("piece") else {plain(r["symbol"])})
                for va, r in res.items() if r.get("piece") or r["status"] == "thunk"}

    def callers_name():
        named = {}
        for va, r in list(res.items()):
            if r.get("piece") is None:
                continue
            for off, typ, tn, _ in r["piece"]["relocs"]:
                t = rel_target(img, va, off, typ)
                if t is not None and t in funcs:
                    named.setdefault(t, set()).add(plain(tn))
        return named

    def neighbour_objs(va):
        i = starts.index(va)
        objs = set()
        for j in (i - 1, i + 1, i - 2, i + 2):
            if 0 <= j < len(starts):
                r = res.get(starts[j])
                if r and r.get("piece") and r["status"] in ("exact", "near"):
                    objs.add((r["piece"]["lib"], r["piece"]["obj"]))
        return objs

    def cons(pc, va, names):
        """agreeing minus contradicting in-band relocations of pc placed at va"""
        n = 0
        for off, typ, tn, _ in pc["relocs"]:
            t = rel_target(img, va, off, typ)
            if t in names:
                n += 1 if plain(tn) in names[t] else -1
        return n

    code_pieces = [pc for pc in pieces if len(pc["bytes"]) >= 2]
    for rnd in range(3):
        named = callers_name()
        changed = False
        for va in starts:
            if va in res and res[va]["status"] not in ("unknown",):
                continue
            size = need[va]
            raw = img.at(va, size)
            e = norm_insns(raw, va)
            if not raw or set(raw) <= {0, 0xCC} or sum(len(x) for x in [raw]) and not e:
                res[va] = dict(piece=None, status="data", score=None)
                continue
            refnames = named.get(va, set())
            nobjs = neighbour_objs(va)
            emn = [x.split(" ")[0] for x in e]
            pool = {id(pc): pc for pc in partial.get(va, [])}
            for pc in code_pieces:
                n = len(pc["bytes"])
                if any(plain(a) in refnames for a in pc["aliases"]) or (pc["lib"], pc["obj"]) in nobjs \
                        or 0.6 * size <= n <= 1.6 * size:
                    pool[id(pc)] = pc
            cands = []
            for pc in pool.values():
                isref = any(plain(a) in refnames for a in pc["aliases"])
                isnb = (pc["lib"], pc["obj"]) in nobjs
                pm = [x.split(" ")[0] for x in pnorm(pc)]
                q = difflib.SequenceMatcher(None, emn, pm, autojunk=False).quick_ratio()
                if q >= 0.5 or isref or isnb:
                    cands.append((q, pc, isref, isnb))
            cands.sort(key=lambda c: (-c[0], pref.get(c[1]["lib"], 9)))
            best = None
            names = ident_name()
            for q, pc, isref, isnb in cands[:25] + [c for c in cands[25:] if c[2] or c[3]]:
                r = ratio(e, pnorm(pc))
                key = (round(r, 6), cons(pc, va, names), isref, isnb, -pref.get(pc["lib"], 9))
                if best is None or key > best[0]:
                    best = (key, pc, isref, isnb)
            if best is None:
                res[va] = dict(piece=None, status="unknown", score=0.0)
                continue
            (r, _, _, _, _), pc, isref, isnb = best
            tiny = len(e) <= 3 or pc["solid"] < 6
            if tiny:
                ok = (isref or isnb) and r >= 0.999
            else:
                ok = r >= NEAR_RATIO or ((isref or isnb) and r >= REF_RATIO)
            st = "near" if ok else "unknown"
            if st == "near" and res.get(va, {}).get("status") != "near":
                changed = True
            res[va] = dict(piece=pc if ok else None, guess=pc, status=st, score=round(r, 3),
                           byref=isref, neighbour=isnb, cover=len(pc["bytes"]),
                           alts=sorted({plain(a) for a in pc["aliases"]}))
        if not changed:
            break
    fragments(("exact", "near"))

    # 5. among identical bodies (tiny wrappers `push [esp+4]; call X; pop ecx; ret`
    # fit atoi/unlink/getc/...), prefer the name the callers' relocations use, then
    # the piece whose own relocations land on matching names
    for _ in range(2):
        named, names = callers_name(), ident_name()
        for va, r in res.items():
            if r["status"] == "exact" and len(r["alts"]) > 1:
                key = lambda h: (any(plain(a) in named.get(va, ()) for a in h["aliases"]),
                                 cons(h, va, names), -r["hits"].index(h))
                r["piece"] = max(r["hits"], key=key)

    # 6. cross-check: in-band relocations of identified pieces hit the named symbol
    names = ident_name()
    for va, r in res.items():
        if not r.get("piece"):
            continue
        ok = bad = 0
        for off, typ, tn, _ in r["piece"]["relocs"]:
            t = rel_target(img, va, off, typ)
            if t is None or t not in names:
                continue
            if plain(tn) in names[t]:
                ok += 1
            else:
                bad += 1
        r["xref"] = (ok, bad)
    return res, funcs, img, hidden


def main():
    args = sys.argv[1:]
    verbose = "-v" in args
    one = [int(a, 16) for a in args if a.startswith("0x")]
    res, funcs, img, hidden = identify()
    out = {}
    for va in sorted(funcs):
        r = res.get(va, dict(status="unknown", score=0.0, piece=None))
        pc = r.get("piece") or r.get("guess")
        e = {"symbol": pc["name"] if pc else r.get("symbol"),
             "object": f"{pc['lib']}:{pc['obj']}" if pc else r.get("obj"),
             "status": r["status"], "score": r.get("score"), "size": funcs[va]}
        if e["status"] == "unknown" and SMARTHEAP[0] <= va < SMARTHEAP[1]:
            e["status"] = "region"
            e["note"] = "SmartHeap, not the 3.31 build we have; symbol = best 3.31 candidate"
        if r.get("parent"):
            e["parent"] = f"0x{r['parent']:X}"
            pr = (res.get(r["parent"]) or hidden[r["parent"]])["piece"]
            e["symbol"], e["object"] = pr["name"], f"{pr['lib']}:{pr['obj']}"
        if r.get("alts") and len(r["alts"]) > 1:
            e["alts"] = r["alts"]
        if r.get("byref"):
            e["byref"] = True  # an identified caller's relocation names this symbol
        if r.get("neighbour"):
            e["neighbour"] = True  # a neighbouring start identified in the same object
        if "xref" in r:
            e["xref"] = list(r["xref"])
        if pc and r["status"] in ("exact", "near"):
            e["lib_size"] = len(pc["bytes"])
        out[f"0x{va:X}"] = e
    if one:
        for va in one:
            print(f"0x{va:X}", json.dumps(out.get(f"0x{va:X}"), indent=1))
        return
    with open(OUT, "w") as fh:
        json.dump(out, fh, indent=1)
    from collections import Counter
    c = Counter(e["status"] for e in out.values())
    conf = sum(1 for e in out.values() if e.get("xref") and e["xref"][0] > 0 and e["xref"][1] == 0)
    contra = sum(1 for e in out.values() if e.get("xref") and e["xref"][1] > 0)
    withx = sum(1 for e in out.values() if e.get("xref") and sum(e["xref"]))
    print(f"{len(out)} band functions: " + ", ".join(f"{k} {v}" for k, v in c.most_common()))
    print(f"xref cross-check: {conf} confirmed (all in-band relocs hit the named symbol), "
          f"{contra} with a contradiction, {withx} have checkable relocs")
    if verbose:
        for a, e in out.items():
            if e["status"] not in ("exact",):
                print(a, e)
    print(f"-> {os.path.relpath(OUT, ROOT)}")


if __name__ == "__main__":
    main()
