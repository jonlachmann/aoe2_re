#!/usr/bin/env python3
"""Which instructions in the original access a class field: evidence for a field's type.

    ./venv/bin/python Scripts/types/fieldaccess.py 0x874,0x87C C_tpnl_obj      # class or file substring(s)
    ./venv/bin/python Scripts/types/fieldaccess.py 0x2C C_vt628368 --float     # only x87 accesses

Indexes every [reg+disp] memory operand of the disasm32 catalog functions in the target (AOE_BIN), cached in
build/types/field_idx.pkl, and lists the accesses at the given displacements inside functions that
data/function_map.json assigns to the class or file. A field is float when some function does fld/fst/fadd/fcomp
on it; a plain mov copy is no evidence (field-type conflicts, docs/type_consolidation.md). Output is local
analysis only: don't paste it into commits or web searches.
"""
import argparse
import json
import os
import pickle
import sys

import pefile
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from capstone.x86 import X86_OP_MEM
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import classnames as CN

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
EXE = os.path.abspath(os.environ.get("AOE_BIN") or os.path.join(ROOT, "reference", "AOE2.EXE"))
IDX = os.path.join(ROOT, "build", "types", "field_idx.pkl")


def build_index():
    cat = json.load(open(os.path.join(ROOT, "data", "disasm32_catalog.json")))
    pe = pefile.PE(EXE)
    base = pe.OPTIONAL_HEADER.ImageBase
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    out = []
    for f in cat["functions"]:
        a, s = f["address"], f["size"]
        for ins in md.disasm(pe.get_data(a - base, s), a):
            for op in ins.operands:
                if op.type == X86_OP_MEM and op.mem.base != 0 and op.mem.disp > 0:
                    out.append((ins.address, a, ins.mnemonic, ins.op_str, op.mem.disp, op.size))
    os.makedirs(os.path.dirname(IDX), exist_ok=True)
    pickle.dump(out, open(IDX, "wb"))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("offsets", help="comma-separated displacements, e.g. 0x874,0x87C")
    ap.add_argument("keys", help="comma-separated class or file substrings (data/function_map.json)")
    ap.add_argument("--float", action="store_true", help="only x87 instructions")
    ap.add_argument("--rebuild", action="store_true", help="rebuild the index")
    args = ap.parse_args()
    idx = build_index() if args.rebuild or not os.path.exists(IDX) else pickle.load(open(IDX, "rb"))
    fm = CN.function_map(ROOT)
    keys = args.keys.split(",")
    funcs = {}
    for f in fm:
        tag = (f.get("class") or "") + " " + (f.get("file") or "")
        if any(k in tag for k in keys):
            funcs[int(f["address"], 16)] = f.get("state")
    for o in [int(x, 16) for x in args.offsets.split(",")]:
        print("== +0x%X" % o)
        for a, fa, mn, ops, d, sz in idx:
            if d == o and fa in funcs and (not args.float or mn.startswith("f")):
                print("  %08x f=%06x %-6s %-40s %s" % (a, fa, mn, ops, funcs[fa]))


if __name__ == "__main__":
    sys.exit(main())
