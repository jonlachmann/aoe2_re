#!/usr/bin/env python3
"""Self-test for permute.py mutations: each mutation produces a mutant that
parses cleanly with tree-sitter-cpp and compiles under VC6."""
import os
import random
import shutil
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)
import permute as P  # noqa: E402
import match as M  # noqa: E402

HEADER = ("struct Obj { int field; };\n"
          "int g_a; int g_b; Obj* g_obj;\n")
CASES = [
    ("swap_stmts", "{ int a = 0; int b = 0; a = 1; b = 2; return a + b; }", {"field_types": {}, "return_type": "int"}),
    ("reorder_decls", "{ int a; int b; return 0; }", {"field_types": {}, "return_type": "int"}),
    ("inline_temp", "{ int v = g_a; return v + 1; }", {"field_types": {}, "return_type": "int"}),
    ("add_temp", "{ int x; x = g_a + g_b; return x; }", {"field_types": {}, "return_type": "int"}),
    ("comm_swap", "{ return g_a + g_b; }", {"field_types": {}, "return_type": "int"}),
    ("paren_add", "{ if (g_a >= 7) return 1; return 0; }", {"field_types": {}, "return_type": "int"}),
    ("paren_remove", "{ if ((g_a) >= 7) return 1; return 0; }", {"field_types": {}, "return_type": "int"}),
    ("if_negate_swap", "{ if (g_a > 0) g_a = 1; else g_a = 2; return g_a; }", {"field_types": {}, "return_type": "int"}),
    ("ternary_to_if", "{ int x; x = g_a ? 1 : 2; return x; }", {"field_types": {}, "return_type": "int"}),
    ("if_to_ternary", "{ if (g_a) g_a = 1; else g_a = 2; return g_a; }", {"field_types": {}, "return_type": "int"}),
    ("loop_form", "{ for (;;) { if (g_a) break; } return 0; }", {"field_types": {}, "return_type": "int"}),
    ("do_while_flag", "{ while (1) { g_a++; if (g_a > 5) break; } return 0; }", {"field_types": {}, "return_type": "int"}),
    ("break_return", "{ switch (g_a) { case 1: break; default: break; } return 0; }", {"field_types": {}, "return_type": "int"}),
    ("split_reassigned", "{ int s = 0; while (s < g_a) { s = s + 1; } return s; }", {"field_types": {}, "return_type": "int"}),
    ("dup_case", "{ switch (g_a) { case 2: case 3: case 56: g_a = 0x248; break; } return g_a; }", {"field_types": {}, "return_type": "int"}),
    ("pad_local", "{ return g_a; }", {"field_types": {}, "return_type": "int"}),
    ("field_ptr", "{ g_obj->field = g_a; return g_obj->field; }", {"field_types": {"field": "int"}, "return_type": "int"}),
    ("inc_post_pre", "{ int x = 0; x++; return x; }", {"field_types": {}, "return_type": "int"}),
    ("compound_expand", "{ int x = 0; x += g_a; return x; }", {"field_types": {}, "return_type": "int"}),
]
FUNCS = {m[0]: m[2] for m in P.MUTATIONS}

def main():
    base = os.path.join(ROOT, "build", "permute", "selftest")
    shutil.rmtree(base, ignore_errors=True)
    src_dir = os.path.join(base, "src")
    obj_dir = os.path.join(base, "obj")
    os.makedirs(src_dir)
    os.makedirs(obj_dir)
    files, details = [], {}
    ok_all = True
    for i, (name, body, ctx) in enumerate(CASES):
        mutant = None
        detail = None
        for seed in range(1, 200):
            rng = random.Random(seed)
            res = FUNCS[name](body.encode(), rng, ctx)
            if res is not None:
                mutant, detail = res
                break
        if mutant is None:
            print(f"FAIL {name}: no mutant produced")
            ok_all = False
            continue
        tree = P.parse_text(mutant)
        bad = [n for n in P.walk(tree.root_node) if n.type == "ERROR" or n.is_missing]
        if bad:
            print(f"FAIL {name}: mutant does not parse cleanly ({detail})")
            ok_all = False
            continue
        tu = HEADER.encode() + b"int test_mut() " + mutant + b"\n"
        f = os.path.join(src_dir, f"t{i:02d}.cpp")
        open(f, "wb").write(tu)
        files.append(f)
        details[name] = detail
    compiled = M.compile_tus(files, out_dir=obj_dir, tu_dir="Source", quiet=True)
    for i, (name, body, ctx) in enumerate(CASES):
        if name not in details:
            continue
        f = os.path.join(src_dir, f"t{i:02d}.cpp")
        obj = os.path.join(obj_dir, f"t{i:02d}.obj")
        has_obj = os.path.exists(obj)
        syms = M.read_coff(obj) if has_obj else {}
        has_fn = any("test_mut" in s for s in syms)
        status = "OK" if compiled and has_obj and has_fn else "FAIL"
        if status == "FAIL":
            ok_all = False
        print(f"{status} {name}: {details[name]}")
    shutil.rmtree(base, ignore_errors=True)
    print("ALL MUTATIONS PARSE+COMPILE OK" if ok_all else "SOME MUTATIONS FAILED")
    sys.exit(0 if ok_all else 1)

if __name__ == "__main__":
    main()
