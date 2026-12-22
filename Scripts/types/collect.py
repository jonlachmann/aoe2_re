#!/usr/bin/env python3
"""Merge the per-TU struct/class "views" of the reconstructed source into one layout per
real class (type consolidation pass, docs/type_consolidation.md). Read-only on Source/.

For every TU under Source/ (not lifted/, host/) clang (Scripts/types/clangast.py: guest ABI,
i386-pc-windows-msvc layout) dumps record layouts and the AST. From them:

  views     every struct/class definition in Source/: fields with offsets, sizes, types,
            methods (with _ADDR suffixes), bases, vtable pointer, the TUs that see it
  mapping   view -> real class (data/class_map.json), with evidence and a confidence:
              name      view is named like the class (C_vt61CE24, C_cluster_55FA40)       1.0
              prefix    C_vt621F6C_4A0270 style names                                     0.8
              methods   member functions whose address data/function_map.json puts in X   0.9
              base      only a base-class link to X                                       0.4
              pointer   pointee of a field that the mapped views of Y agree on            0.6
              cast      reinterpret-cast from/to a mapped view in some body               0.5
              unit      unit hierarchy (unit_family_evidence): a vftable longer than any
                        non-unit class's, a C_vt627094/... helper method, or the object
                        shape; level C_vt627094 / C_vt61CE24 / deeper by own methods      0.7-0.85
            view vtables come from clang's -fdump-vtable-layouts (exact slot indices).
            the pointer step also groups unmapped pointee views at one (class, offset) into
            a synthetic class (named after its most common view name).
  harvest   *(T*)((char*)p + N) and (T*)((char*)p + N) where p's view is mapped
  merge     per class: offset -> candidate names/types/sizes/views/TUs; one canonical field
            per offset (most common non-placeholder name, else f_<off>); conflicts

Outputs: data/types/layouts.json, docs/type_layouts.md, candidate headers under
build/types/include/types/<module>/<Class>.h (copied into Source/types/ by migrate.py).

  collect.py                 # all TUs, ~1 min with the default worker count
  collect.py -j 8 --root DIR # another tree (a copy); outputs still go to DIR
"""
import argparse
import collections
import glob
import json
import os
import re
import sys
from concurrent.futures import ProcessPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clangast as C
import classnames as CN

PLACEHOLDER = re.compile(r"^(?:f|fld|field|unk|u|x|m|v|dw|w|b|by|s|i|n|d|val|var|data|off|o|word|byte|dword"
                         r"|flag|ptr|p)_?(?:0x)?[0-9a-fA-F]{1,4}$", re.I)
PAD = re.compile(r"^_*(?:pad|gap|unk|unused|reserved|filler|skip|spare|rsv|_)(?:_|\d|[A-Z]|$)", re.I)
VT_NAME = re.compile(r"^(C_vt[0-9A-F]{6}|C_cluster_[0-9A-F]{6}|C_global_[0-9A-F]{6})(?:_|$)")
INT_KINDS = {"char", "signed char", "unsigned char", "bool", "short", "unsigned short", "int",
             "unsigned int", "long", "unsigned long", "wchar_t", "__int64", "long long",
             "unsigned long long", "unsigned __int64"}


# ------------------------------------------------------------------ per-TU worker

def qualname(n):
    parts = []
    p = n
    scope = "top"
    while p is not None and p.kind != "Root":
        if p.kind == "CXXRecordDecl":
            ri = C.rec_info(p)
            parts.append(ri["name"] if ri and ri["name"] else "<anon>")
        elif p.kind in ("FunctionDecl", "CXXMethodDecl", "CXXConstructorDecl", "CXXDestructorDecl",
                        "CompoundStmt", "DeclStmt"):
            scope = "local"
        p = p.parent
    if scope != "local" and len(parts) > 1:
        scope = "nested"
    return "::".join(reversed(parts)), scope


def under_c_linkage(n):
    p = n.parent
    while p is not None:
        if p.kind == "LinkageSpecDecl" and p.rest.strip().startswith("C") and \
                not p.rest.strip().startswith("C++"):
            return True
        p = p.parent
    return False


def ptr_record(t):
    """'Foo *' -> 'Foo' (single level pointer to a named type), else None."""
    t = C.strip_tag(t or "")
    m = re.match(r"^([A-Za-z_][\w:]*)\s*\*$", t)
    return m.group(1) if m else None


def type_idents(t):
    return set(re.findall(r"[A-Za-z_]\w*", t or ""))


def tu_worker(args):
    root, tu = args
    res = {"tu": tu, "records": [], "casts": [], "edges": [], "sig_idents": [], "deps": [],
           "errors": [], "unmatched_layout": []}
    lay_out, lay_err, deps = C.run(root, os.path.join(root, tu), "layout")
    res["deps"] = sorted(d for d in (deps or []) if d.startswith("Source/"))
    ast_out, ast_err, _ = C.run(root, os.path.join(root, tu), "ast")
    res["errors"] = C.errors(ast_err)[:5]
    layouts = C.parse_layouts(lay_out)
    by_name = collections.defaultdict(list)
    for L in layouts:
        by_name[L["name"]].append(L)
    rec_sizes = {}
    for L in layouts:
        rec_sizes.setdefault(L["name"], L["size"])
        rec_sizes.setdefault(L["name"].split("::")[-1], L["size"])
    rootn = C.parse_ast(ast_out)
    try:
        vtabs = C.vtables(root, os.path.join(root, tu))
    except Exception:
        vtabs = {}
    used_layout = collections.Counter()
    name2key = {}
    recnodes = {}
    sig = set()
    for n in rootn.walk():
        k = n.kind
        if k in ("FunctionDecl", "CXXMethodDecl", "CXXConstructorDecl", "CXXDestructorDecl") and \
                not under_c_linkage(n):
            mi = C.meth_info(n)
            if mi:
                sig |= type_idents(mi["type"])
        elif k == "VarDecl" and n.parent is not None and n.parent.kind in ("Root", "TranslationUnitDecl",
                                                                           "NamespaceDecl") \
                and not under_c_linkage(n):
            fi = C.field_info(n)
            if fi:
                sig |= type_idents(fi["type"])
        if k != "CXXRecordDecl":
            continue
        ri = C.rec_info(n)
        if not ri or not ri["definition"] or "implicit" in ri["flags"] or not ri["name"]:
            continue
        f = C.src_file(n.loc, root)
        if not C.in_scope(f):
            continue
        qn, scope = qualname(n)
        key = f"{f}:{n.loc[1]}:{qn}"
        recnodes[n.addr] = key
        lay_key = qn if scope != "local" else ri["name"]
        cands = by_name.get(lay_key, [])
        idx = used_layout[lay_key]
        used_layout[lay_key] += 1
        L = cands[idx] if idx < len(cands) else (cands[0] if cands else None)
        rec = {"key": key, "name": qn, "bare": ri["name"], "tag": ri["tag"], "file": f,
               "line": n.loc[1], "end_line": n.e[1] if n.e else None, "scope": scope,
               "bases": [], "methods": [], "fields": [], "nested": [], "polymorphic": False,
               "size": L["size"] if L else None, "vslots": None}
        if scope != "local":
            name2key[qn] = key
            name2key.setdefault(ri["name"], key)
        fields_ast = {}
        for c in n.children:
            if c.kind in ("public", "private", "protected"):
                m = re.search(r"'([^']*)'", c.rest)
                if m:
                    rec["bases"].append({"access": c.kind, "type": C.strip_tag(m.group(1)),
                                         "virtual": "virtual" in c.rest})
            elif c.kind == "DefinitionData":
                rec["polymorphic"] = "polymorphic" in c.rest.split()
                rec["pod"] = " pod" in " " + c.rest
            elif c.kind in ("CXXMethodDecl", "CXXConstructorDecl", "CXXDestructorDecl"):
                mi = C.meth_info(c)
                if not mi or "implicit" in mi["flags"]:
                    continue
                am = C.ADDR_SUFFIX.search(mi["name"])
                rec["methods"].append({"name": mi["name"], "kind": c.kind, "type": mi["type"],
                                       "virtual": " virtual" in " " + mi["tail"],
                                       "static": " static" in " " + mi["tail"],
                                       "addr": ("0x" + am.group(1).upper()) if am else None})
            elif c.kind == "FieldDecl":
                fi = C.field_info(c)
                if fi and fi["name"] and "implicit" not in fi["flags"]:
                    fields_ast[fi["name"]] = (fi, c)
            elif c.kind == "IndirectFieldDecl":
                fi = C.field_info(c)
                if fi:
                    fields_ast[fi["name"]] = (fi, c)
            elif c.kind in ("CXXRecordDecl", "EnumDecl", "TypedefDecl", "VarDecl", "FriendDecl",
                            "ClassTemplateDecl", "FunctionTemplateDecl"):
                ci = C.rec_info(c) if c.kind == "CXXRecordDecl" else None
                if c.kind == "CXXRecordDecl" and ci and "implicit" in ci["flags"]:
                    continue
                if c.kind == "CXXRecordDecl" and ci and not ci["name"]:
                    rec["nested"].append("anonymous " + ci["tag"])
                    continue
                rec["nested"].append(c.kind)
        if L is None:
            if fields_ast:
                res["unmatched_layout"].append(key)
        else:
            for m in L["members"]:
                if m["kind"] == "vfptr":
                    rec["vfptr"] = True
                if m["kind"] != "field":
                    if m["kind"] == "base":
                        for b in rec["bases"]:
                            if b["type"] == C.strip_tag(m["type"]):
                                b["off"] = m["off"]
                    continue
                fi, fnode = fields_ast.get(m["name"], (None, None))
                ctype = fi["ctype"] if fi else m["type"]
                size = C.type_size(ctype, rec_sizes)
                if size is None:
                    size = C.type_size(m["type"], rec_sizes)
                fld = {"off": m["off"], "name": m["name"], "type": fi["type"] if fi else m["type"],
                       "ctype": C.strip_tag(ctype), "size": size,
                       "line": fnode.loc[1] if fnode is not None and fnode.loc else None,
                       }
                if m.get("bits"):
                    fld["bits"] = m["bits"]
                if m.get("anon"):
                    fld["anon"] = True
                pr = ptr_record(ctype)
                er = C.strip_tag(re.sub(r"\[\d+\]", "", ctype)).strip()
                fld["_ref"] = pr or er
                fld["ptr"] = bool(pr)
                rec["fields"].append(fld)
        # vtable slots: own virtuals in declaration order after the primary base's slots
        own = [(m["name"], m["type"]) for m in rec["methods"] if m["virtual"]]
        if not rec["bases"]:
            rec["vslots"] = own if own else ([] if not rec["polymorphic"] else None)
        # clang's own vftable (exact slot indices, also for slots declared through macros)
        vt = vtabs.get(qn) if scope != "local" else None
        if vt:
            rec["vslots"] = [(e["name"], e["sig"]) for e in vt]
            rec["vtable_dump"] = True
        res["records"].append(rec)
        rec["_node"] = n.addr
    # second pass: resolve vslots through same-TU bases; resolve field record refs
    by_key = {r["key"]: r for r in res["records"]}
    for _ in range(4):
        for r in res["records"]:
            if r["vslots"] is not None or not r["bases"] or r.get("vtable_dump"):
                continue
            b = r["bases"][0]
            bk = name2key.get(b["type"])
            if not bk or bk not in by_key or by_key[bk]["vslots"] is None or b.get("off", 0) != 0:
                if bk is None or bk not in by_key:
                    r["vslots"] = None
                continue
            slots = list(by_key[bk]["vslots"])
            names = [s[0] for s in slots]
            for nm, ty in [(m["name"], m["type"]) for m in r["methods"] if m["virtual"]]:
                if nm in names:
                    slots[names.index(nm)] = (nm, ty)
                elif nm.startswith("~") and any(x.startswith("~") for x in names):
                    i = [x.startswith("~") for x in names].index(True)
                    slots[i] = (nm, ty)
                else:
                    slots.append((nm, ty))
            r["vslots"] = slots
    for r in res["records"]:
        r.pop("_node", None)
        for fld in r["fields"]:
            ref = fld.pop("_ref")
            fld["rec"] = name2key.get(ref) if ref else None
        r["bases"] = [dict(b, key=name2key.get(b["type"])) for b in r["bases"]]
    # byte-offset casts and view-to-view casts
    for n in rootn.walk():
        if n.kind == "UnaryOperator" and "prefix '*'" in n.rest:
            c = n.children[0].strip() if n.children else None
            h = harvest(c, root)
            if h:
                h["deref"] = True
                res["casts"].append(h)
        elif n.kind == "CStyleCastExpr" and "<BitCast>" in n.rest:
            par = n.parent
            while par is not None and par.kind == "ParenExpr":
                par = par.parent
            if not (par is not None and par.kind == "UnaryOperator" and "prefix '*'" in par.rest):
                h = harvest(n, root)
                if h:
                    h["deref"] = False
                    res["casts"].append(h)
            to = ptr_record(n.type()[0])
            sub = n.children[0].strip() if n.children else None
            if to and sub is not None:
                frm = ptr_record(sub.type()[0])
                if frm and frm != to and frm in name2key and to in name2key:
                    loc = n.b
                    res["edges"].append({"from": name2key[frm], "to": name2key[to],
                                         "file": C.src_file(loc, root), "line": loc[1] if loc else None})
    for h in res["casts"]:
        h["view"] = name2key.get(h.pop("base"))
    res["casts"] = [h for h in res["casts"] if h["view"]]
    res["sig_idents"] = sorted(sig)
    return res


def harvest(c, root):
    """c = CStyleCastExpr 'T *' over ((char*)X + N): {base view name, off, type}."""
    if c is None or c.kind != "CStyleCastExpr" or not c.children:
        return None
    t = c.type()[1]
    if not t or not t.strip().endswith("*"):
        return None
    b = c.children[0].strip()
    if b.kind != "BinaryOperator" or "'+'" not in b.rest or len(b.children) != 2:
        return None
    bt = C.strip_tag(b.type()[1] or "")
    if bt not in ("char *", "unsigned char *"):
        return None
    lhs, rhs = b.children[0].strip(), b.children[1].strip()
    if lhs.kind == "IntegerLiteral":
        lhs, rhs = rhs, lhs
    if rhs.kind != "IntegerLiteral" or lhs.kind != "CStyleCastExpr" or not lhs.children:
        return None
    m = re.search(r"'[^']*' (\d+)$", rhs.rest)
    if not m:
        return None
    x = lhs.children[0].strip(("ParenExpr", "ImplicitCastExpr"))
    base = ptr_record(x.type()[1])
    if not base:
        return None
    loc = c.b
    return {"base": base, "off": int(m.group(1)), "type": C.strip_tag(t[:t.rstrip().rfind("*")]),
            "file": C.src_file(loc, root), "line": loc[1] if loc else None}


# ------------------------------------------------------------------ aggregation

def is_pad(f):
    return bool(PAD.match(f["name"])) and ("[" in f["ctype"] or f["ctype"] in ("char", "unsigned char"))


def kind_of(ct):
    ct = C.strip_tag(ct)
    if "(*" in ct or ct.endswith("*"):
        return "ptr"
    if "[" in ct:
        return "arr"
    if ct in ("float",):
        return "float"
    if ct in ("double", "long double"):
        return "double"
    if ct in INT_KINDS:
        return "int"
    return "rec"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--root", default=C.ROOT)
    ap.add_argument("-j", type=int, default=max(2, (os.cpu_count() or 4) - 2))
    ap.add_argument("--tu", action="append", help="only these TUs (debug)")
    ap.add_argument("--out", default=None, help="layouts.json path (default <root>/data/types/layouts.json)")
    ap.add_argument("--check-headers", action="store_true",
                    help="only compile every generated header (clang guest ABI + VC6) and exit")
    a = ap.parse_args()
    root = os.path.abspath(a.root)
    if a.check_headers:
        sys.exit(check_headers(root))
    tus = a.tu or sorted(os.path.relpath(p, root) for p in glob.glob(os.path.join(root, "Source", "**", "*.cpp"),
                                                                     recursive=True)
                         if C.in_scope(os.path.relpath(p, root)) and "/types/" not in p)
    host = sorted(os.path.relpath(p, root) for p in glob.glob(os.path.join(root, "Source", "host", "*.cpp")))
    results = []
    with ProcessPoolExecutor(a.j) as ex:
        for i, r in enumerate(ex.map(tu_worker, [(root, t) for t in tus], chunksize=1)):
            results.append(r)
            if (i + 1) % 50 == 0:
                print(f"  {i + 1}/{len(tus)} TUs", file=sys.stderr)
    host_deps = {}
    if not a.tu:
        for t in host:
            _, _, d = C.run(root, os.path.join(root, t), "layout")
            host_deps[t] = [x for x in (d or []) if x.startswith("Source/")]
    db = aggregate(root, results, host_deps)
    out = a.out or os.path.join(root, "data", "types", "layouts.json")
    os.makedirs(os.path.dirname(out), exist_ok=True)
    json.dump(db, open(out, "w"), sort_keys=True, separators=(",", ":"))
    write_headers(root, db)
    write_report(root, db)
    s = db["summary"]
    print(f"{s['tus']} TUs, {s['views']} views, {s['mapped_views']} mapped to {s['classes_with_views']} classes "
          f"({s['synthetic']} synthetic), {s['unmapped_views']} unmapped, {s['conflicts']} conflicts, "
          f"{s['harvested']} byte-offset casts harvested -> {out}")


FAMILY_ROOT = CN.R("C_vt627094")     # RGE static object: root of the unit hierarchy (docs/unit_vtable.md)


def family_chain(views, classes):
    """The unit hierarchy as the source declares it: [(class, binary slot count, sizeof, view key)]
    for the root and every class whose definition derives (transitively) from it, ordered by
    slot count (C_vt627094 186 < C_vt61CE24 204 < C_vt627844 223 < C_vt627428 226)."""
    defs = {}
    for k, v in views.items():
        if v["scope"] == "top" and v["name"] in classes and v.get("size") and v["name"] == v["bare"]:
            if v["name"] not in defs or len(v["fields"]) > len(views[defs[v["name"]]]["fields"]):
                defs[v["name"]] = k
    def reaches(n, depth=0):
        if n == FAMILY_ROOT:
            return True
        k = defs.get(n)
        if not k or depth > 10:
            return False
        return any(reaches(b["type"], depth + 1) for b in views[k]["bases"])
    out = [(n, classes[n].get("slots") or 0, views[k]["size"], k) for n, k in defs.items() if reaches(n)]
    return sorted(out, key=lambda x: (x[1], x[2]))


def unit_family_evidence(views, classes, ev):
    """Evidence that a view is an object of the unit hierarchy, and which level of it.

    Family membership (any of):
      vtable   clang's vftable of the view has more slots than any vtable outside the family
               (C_vt62B750/C_vt62B5A0, 101): only unit-family objects have 186+ slots        0.85
      methods  the view declares a non-virtual method (_ADDR) that a family class declares
               (C_vt627094::Dist_52B460, the 0x52xxxx static-object helpers)              0.8
      fields   object shape: pointers at +0x08 (named master/type/proto/...) and +0x0C (owner/
               player), floats at two of +0x38/+0x3C/+0x40 (x/y/z), nothing else there   0.7
    Level: the first class of family_chain() whose binary slot count covers the view's slots
    and whose sizeof covers its fields (a view of the actor that reads a building's +0x1C4
    lands on C_vt627428; the brief's base default is C_vt61CE24 only through the evidence)."""
    chain = family_chain(views, classes)
    if not chain:
        return
    fam = {c[0] for c in chain}
    # the largest vtable outside the hierarchy (the side levels C_vt61DA40, C_vt621A28, C_vt61E328 ...
    # have 186+ slots too, but they are unit classes)
    nonfam_max = max([c.get("slots") or 0 for n, c in classes.items() if c.get("vtable") and n not in fam
                      and (c.get("slots") or 0) < chain[0][1]] + [0])
    order = {c[0]: i for i, c in enumerate(chain)}
    fam_addrs = {}
    for n, _, _, k in reversed(chain):
        for m in views[k]["methods"]:
            if m["addr"] and not m["virtual"]:
                fam_addrs[m["addr"]] = n       # the shallowest class that declares it
    for k, v in views.items():
        if v["name"] in fam or v["scope"] == "local":
            continue
        why, conf = None, 0
        nsl = len(v["vslots"] or []) if v.get("vtable_dump") or v.get("vslots") else 0
        if v.get("vslots") and nsl > nonfam_max:
            why, conf = f"vtable of {nsl} slots (> {nonfam_max}, unit hierarchy)", 0.85
        hit = [m["addr"] for m in v["methods"] if m["addr"] in fam_addrs and not m["virtual"]]
        floor = max([order[fam_addrs[a]] for a in hit] + [0])   # at least the class declaring the method
        if not why and hit:
            why, conf = f"declares {fam_addrs[hit[0]]} method(s) {', '.join(hit[:3])}", 0.8
        fl = {f["off"]: f for f in v["fields"] if not PAD.match(f["name"]) and not f.get("bits")}
        if not why:
            ptr = lambda o: o in fl and fl[o].get("ptr")
            flt = [o for o in (0x38, 0x3C, 0x40) if o in fl and fl[o]["ctype"] == "float"]
            other = [o for o in (0x38, 0x3C, 0x40) if o in fl and fl[o]["ctype"] != "float"]
            nm8 = fl[0x08]["name"].lower() if 0x08 in fl else ""
            nmc = fl[0x0C]["name"].lower() if 0x0C in fl else ""
            if ptr(0x08) and ptr(0x0C) and len(flt) >= 2 and not other \
                    and re.search(r"master|type|proto|kind|info|^m_?0?8$|^f(?:ield)?_?0?8$", nm8) \
                    and re.search(r"own|player|plr|^f(?:ield)?_?0?c$", nmc):
                why, conf = "object shape (+0x08/+0x0C pointers, x/y/z floats at +0x38..+0x40)", 0.7
        if not why:
            continue
        need_size = max([o + (f["size"] or 1) for o, f in fl.items()] + [0])
        # level: the static object when the view fits in it, else the unit class (every actor and
        # most targets of an action are action objects); deeper only when the view declares a
        # deeper class's own method. Slots/fields past the level are a derived class's, reached
        # through a downcast on migration (the move-to actor view reads a building's +0x1C4).
        base = 0 if nsl <= chain[0][1] and need_size <= (chain[0][2] or 0) else min(1, len(chain) - 1)
        lvl = chain[max(floor, base)]
        cover = next((c for c in chain if c[1] >= nsl and (c[2] or 0) >= need_size), None)
        beyond = "" if cover is None or order[cover[0]] <= order[lvl[0]] else \
            f"; slots/fields past it are {cover[0]}'s (downcast)"
        ev[k].append((lvl[0], conf, f"unit family: {why}; level {lvl[0]} ({nsl} slots, 0x{need_size:X} bytes)"
                                    + beyond))


def aggregate(root, results, host_deps):
    cm = CN.class_map(root)          # labels -> source names (data/types/class_renames.json)
    fm = CN.function_map(root)
    classes = {c["class"]: c for c in cm}
    # views keep the binary label as a prefix (C_vt622368_4A9FD0): match both spellings
    prefixes = sorted(set(classes) | {c["label"] for c in cm}, key=len)
    fclass = {int(f["address"], 16): f for f in fm}
    views = {}
    for r in results:
        for rec in r["records"]:
            v = views.get(rec["key"])
            if v is None:
                v = dict(rec, tus=[])
                views[rec["key"]] = v
            elif rec.get("vtable_dump") and len(rec.get("vslots") or []) > len(v.get("vslots") or []):
                # a header view's slots can depend on the includer's macros (VS4 in C_scr_game.hpp):
                # keep the longest clang vftable
                v["vslots"], v["vtable_dump"] = rec["vslots"], True
            v["tus"].append(r["tu"])
    # header users
    users = collections.defaultdict(set)
    for r in results:
        for d in r["deps"]:
            users[d].add(r["tu"])
    for t, ds in host_deps.items():
        for d in ds:
            users[d].add(t)
    sig_by_tu = {r["tu"]: set(r["sig_idents"]) for r in results}

    # ---- mapping
    synthetic_m = {}
    ev = collections.defaultdict(list)          # key -> [(class, conf, why)]
    for k, v in views.items():
        if v["scope"] == "local":
            pass
        if v["name"] in classes:
            ev[k].append((v["name"], 1.0, "name"))
            continue
        pre = [c for c in prefixes if v["name"].startswith(c + "_")]
        if pre:
            c0 = max(pre, key=len)
            p0, c0 = c0, CN.renames(root).get(c0, c0)
            # C_vt621F6C_4A0270 (class + function address) is the class; C_cluster_40F0C0_Sym,
            # C_x_Player, C_x_Base are records the class uses or its bases: weak
            if re.match(r"^[0-9A-Fa-f]{6}(?:_|$)", v["name"][len(p0) + 1:]):
                ev[k].append((c0, 0.8, f"name prefix {c0}"))
            else:
                ev[k].append((c0, 0.5, f"name prefix {c0} (word suffix)"))
        # member functions: a vtable slot of one class is strong; an inherited slot (several
        # slot classes) or a this-edge cluster label is weak (class_map clusters chain ctors
        # of a whole hierarchy together)
        votes = collections.Counter()
        strong = collections.Counter()
        for meth in v["methods"]:
            if meth["addr"]:
                f = fclass.get(int(meth["addr"], 16))
                if f and f.get("class") and (f.get("size") or 99) <= 8 and not f.get("calls") \
                        and len(f.get("slot_classes") or []) > 1:
                    # a call-free accessor of a few bytes (`mov eax,[ecx+4]; ret`, 0x48F970): the
                    # linker folds identical bodies, so the address is shared by unrelated classes
                    # (the player views' id getter landed in the unit's vtables): an inherited
                    # accessor slot is no class evidence
                    continue
                if f and f.get("class"):
                    votes[f["class"]] += 1
                    if f.get("class_evidence") == "vtable slot" and len(f.get("slot_classes") or []) <= 1:
                        strong[f["class"]] += 1
        if votes:
            top, n = votes.most_common(1)[0]
            tot = sum(votes.values())
            if strong.get(top):
                conf = 0.95 if (n == tot and n >= 2) else 0.9 if n == tot else round(0.9 * n / tot, 2)
            else:
                conf = 0.6 if n == tot else round(0.6 * n / tot, 2)
            ev[k].append((top, conf, "methods " + ", ".join(f"{c}x{n}" for c, n in votes.most_common(4))
                          + ("" if strong.get(top) else " (cluster/inherited only)")))
        for b in v["bases"]:
            if b["type"] in classes:
                ev[k].append((b["type"], 0.4, f"derives from {b['type']}"))
    unit_family_evidence(views, classes, ev)
    unit_fam = {c[0] for c in family_chain(views, classes)} | {
        CN.R(x) for x in ("C_vt61DA40", "C_vt621A28", "C_vt61E328", "C_vt621518", "C_vt6205D0", "C_vt627D4C")}
    mapping = {}
    for k, es in ev.items():
        best = max(es, key=lambda e: e[1])
        mapping[k] = {"class": best[0], "confidence": best[1], "evidence": [e[2] for e in es]}

    # ---- views sharing a method address that function_map leaves classless: one class
    parent = {}

    def find(x):
        while parent.get(x, x) != x:
            parent[x] = parent.get(parent[x], parent[x])
            x = parent[x]
        return x
    by_addr = collections.defaultdict(list)
    for k, v in views.items():
        for meth in v["methods"]:
            if meth["addr"]:
                f = fclass.get(int(meth["addr"], 16))
                if f is not None and not f.get("class"):
                    by_addr[meth["addr"]].append(k)
    for ad, ks in by_addr.items():
        for x in ks[1:]:
            parent[find(x)] = find(ks[0])
    groups = collections.defaultdict(set)
    for ks in by_addr.values():
        for x in ks:
            groups[find(x)].add(x)
    for g in groups.values():
        known = collections.Counter(mapping[x]["class"] for x in g if x in mapping and mapping[x]["confidence"] >= 0.8)
        if len(known) > 1:
            continue
        if known:
            tgt = next(iter(known))
            why = f"shares a classless method with a {tgt} view"
            conf = 0.7
        else:
            # name: the view that defines (has a MATCH/WIP body for) most of the group's methods
            def owned(x):
                return sum(1 for m in views[x]["methods"] if m["addr"] and fclass.get(int(m["addr"], 16), {}).get("file")
                           == views[x]["file"])
            best = sorted(g, key=lambda x: (-owned(x), -len(views[x]["methods"]), x))[0]
            tgt = views[best]["bare"]
            if tgt in classes:
                tgt += "_M"
            addrs = sorted({m["addr"] for x in g for m in views[x]["methods"] if m["addr"]})
            synthetic_m[tgt] = {"views": sorted(g)}
            why = f"method group {', '.join(addrs[:3])}" + (" ..." if len(addrs) > 3 else "")
            conf = 0.85 if len(g) > 1 else 0.8
        for x in g:
            if x not in mapping:
                mapping[x] = {"class": tgt, "confidence": conf, "evidence": [why]}

    # ---- propagation: pointer fields of mapped classes, cast edges, synthetic groups
    synthetic = {}
    edges = collections.defaultdict(list)
    for r in results:
        for e in r["edges"]:
            edges[e["from"]].append(e)
            edges[e["to"]].append(dict(e, **{"from": e["to"], "to": e["from"]}))
    for rnd in range(6):
        changed = False
        slot = collections.defaultdict(list)    # (class, off) -> pointee view keys
        for k, v in views.items():
            mp = mapping.get(k)
            if not mp or mp["confidence"] < 0.5:
                continue
            for f in v["fields"]:
                if f.get("ptr") and f.get("rec") and f["rec"] in views:
                    slot[(mp["class"], f["off"])].append(f["rec"])
        for (cls, off), ks in sorted(slot.items()):
            ks = sorted(set(ks))
            known = collections.Counter(mapping[x]["class"] for x in ks if x in mapping
                                        and mapping[x]["confidence"] >= 0.5)
            if len(known) > 1:
                continue                         # disagreeing pointees: reported as a conflict
            if known:
                tgt = next(iter(known))
                if tgt in unit_fam and cls in unit_fam and off in (0x08, 0x0C):
                    continue                     # a unit's master (+0x08) / owner (+0x0C) is no unit
                why = f"pointee of {cls}+0x{off:X}"
                conf = 0.6
            else:
                if len(ks) < 2:
                    continue
                names = collections.Counter(views[x]["bare"] for x in ks)
                tgt = names.most_common(1)[0][0]
                hdr = sorted({views[x]["bare"] for x in ks if not views[x]["file"].endswith(".cpp")
                              and views[x]["scope"] == "top"})
                if len(hdr) == 1:
                    tgt = hdr[0]                 # a shared header's definition names the class
                if tgt in classes or (tgt in synthetic and synthetic[tgt]["slot"] != [cls, off]):
                    tgt = f"{tgt}_{cls}_{off:X}"
                synthetic.setdefault(tgt, {"slot": [cls, off], "region": None})
                why = f"synthetic: pointees of {cls}+0x{off:X} agree"
                conf = 0.5
            for x in ks:
                if x not in mapping:
                    mapping[x] = {"class": tgt, "confidence": conf, "evidence": [why]}
                    changed = True
        for k in list(views):
            if k in mapping:
                continue
            es = edges.get(k, [])
            cls = {mapping[e["to"]]["class"] for e in es if e["to"] in mapping
                   and mapping[e["to"]]["confidence"] >= 0.6}
            if len(cls) == 1:
                c0 = cls.pop()
                e0 = next(e for e in es if e["to"] in mapping and mapping[e["to"]]["class"] == c0)
                mapping[k] = {"class": c0, "confidence": 0.5,
                              "evidence": [f"cast with {views[e0['to']]['name']} at {e0['file']}:{e0['line']}"]}
                changed = True
        if not changed:
            break

    # ---- merge per class
    by_class = collections.defaultdict(list)
    for k, mp in mapping.items():
        by_class[mp["class"]].append(k)
    harvested = collections.defaultdict(list)
    for r in results:
        for h in r["casts"]:
            mp = mapping.get(h["view"])
            if mp:
                harvested[mp["class"]].append(h)

    def mapped_type(f):
        ct = f["ctype"]
        if f.get("rec") and f["rec"] in mapping:
            src = views[f["rec"]]
            ct = re.sub(r"\b%s\b" % re.escape(src["name"].split("::")[-1]), mapping[f["rec"]]["class"], ct)
        return ct

    out_classes = {}
    all_conf = []
    for cls in sorted(by_class):
        ks = sorted(by_class[cls])
        info = classes.get(cls, {})
        auth = [k for k in ks if views[k]["name"] == cls and not views[k]["file"].endswith(".cpp")
                and views[k]["scope"] == "top"]
        auth_key = auth[0] if len(auth) == 1 else (sorted(auth, key=lambda k: -len(views[k]["tus"]))[0]
                                                   if auth else None)
        # base: authoritative def's base, else unanimous mapped base
        base = None
        if auth_key and views[auth_key]["bases"]:
            b = views[auth_key]["bases"][0]
            base = {"class": b["type"], "size": views[b["key"]]["size"] if b.get("key") in views else None}
        else:
            bs = collections.Counter()
            for k in ks:
                for b in views[k]["bases"]:
                    if b.get("off", 0) == 0 and b.get("key") in mapping:
                        bs[(mapping[b["key"]]["class"], views[b["key"]]["size"])] += 1
            if len(bs) == 1:
                (bc, bsz), _ = bs.most_common(1)[0]
                if bc != cls:
                    base = {"class": bc, "size": bsz}
        base_end = base["size"] if base and base["size"] else 0
        cands = collections.defaultdict(lambda: collections.defaultdict(lambda: {"views": [], "tus": set()}))
        pads = collections.defaultdict(int)
        for k in ks:
            v = views[k]
            for f in v["fields"]:
                if is_pad(f):
                    continue
                if f.get("bits"):
                    continue
                key2 = (f["name"], mapped_type(f), f["size"])
                c = cands[f["off"]][key2]
                c["views"].append(k)
                c["tus"].update(v["tus"])
                c.setdefault("lines", []).append(f"{v['file']}:{f['line']}")
        for h in harvested.get(cls, []):
            if h["deref"]:
                sz = C.type_size(h["type"], {})
                c = cands[h["off"]][("<cast>", h["type"], sz)]
                c["views"].append("<cast>")
                c["tus"].add(h["file"])
                c.setdefault("lines", []).append(f"{h['file']}:{h['line']}")
        fields = []
        conflicts = []
        used_names = collections.Counter()
        for off in sorted(cands):
            cs = cands[off]
            real = {k2: c for k2, c in cs.items() if k2[0] != "<cast>"}
            pool = real or cs
            sizes = collections.Counter()
            for (nm, ct, sz), c in pool.items():
                sizes[sz] += len(c["views"])
            dom_size = sizes.most_common(1)[0][0]
            dom = {k2: c for k2, c in pool.items() if k2[2] == dom_size}
            names = collections.Counter()
            types = collections.Counter()
            for (nm, ct, sz), c in dom.items():
                w = len(set(c["views"])) + (100 if auth_key in c["views"] else 0)
                if nm != "<cast>" and not PLACEHOLDER.match(nm):
                    names[nm] += w
                types[ct] += w
            aliases = sorted({nm for (nm, ct, sz) in cs if nm != "<cast>"})
            name = sorted(names.items(), key=lambda x: (-x[1], x[0]))[0][0] if names else f"f_{off:x}"
            ctype = sorted(types.items(), key=lambda x: (-x[1], x[0]))[0][0]
            fields.append({"off": off, "size": dom_size, "name": name, "ctype": ctype,
                           "aliases": [x for x in aliases if x != name],
                           "in_base": off < base_end,
                           "candidates": [{"name": nm, "ctype": ct, "size": sz, "views": sorted(set(c["views"])),
                                           "tus": len(c["tus"]), "at": c["lines"][:3]}
                                          for (nm, ct, sz), c in sorted(cs.items(), key=lambda x: str(x[0]))]})
            # same-offset conflicts
            kinds = {}
            for (nm, ct, sz), c in cs.items():
                kinds.setdefault((kind_of(ct), sz), []).append((nm, ct, c["lines"][0]))
            if len({sz for (_, sz) in kinds if sz is not None}) > 1:
                arrs = [kk for kk in kinds if kk[0] in ("arr", "rec")]
                sev = "low" if arrs else "high"
                conflicts.append({"class": cls, "off": off, "kind": "size", "severity": sev,
                                  "detail": sorted({f"{nm}:{ct}({sz})@{at}" for (k0, sz), lst in kinds.items()
                                                    for nm, ct, at in lst})})
            else:
                ks0 = {k0 for (k0, _) in kinds}
                if {"float", "int"} <= ks0 or {"double", "int"} <= ks0 or {"float", "ptr"} <= ks0:
                    conflicts.append({"class": cls, "off": off, "kind": "float/int", "severity": "high",
                                      "detail": sorted({f"{nm}:{ct}@{at}" for (k0, sz), lst in kinds.items()
                                                        for nm, ct, at in lst})})
                elif {"ptr", "int"} <= ks0:
                    conflicts.append({"class": cls, "off": off, "kind": "ptr/int", "severity": "low",
                                      "detail": sorted({f"{nm}:{ct}@{at}" for (k0, sz), lst in kinds.items()
                                                        for nm, ct, at in lst})})
                ptrs = {ct for (nm, ct, sz) in real if kind_of(ct) == "ptr"}
                tgt_cls = {C.strip_tag(ct[:-1]) for ct in ptrs if ct.endswith("*") and
                           C.strip_tag(ct[:-1]) in classes}
                if len(tgt_cls) > 1:
                    conflicts.append({"class": cls, "off": off, "kind": "pointee", "severity": "medium",
                                      "detail": sorted(tgt_cls)})
        # overlaps between canonical fields
        for i, f in enumerate(fields):
            if f["size"] is None:
                continue
            end = f["off"] + f["size"]
            for g in fields[i + 1:]:
                if g["off"] >= end:
                    break
                k0 = kind_of(f["ctype"])
                contained = g["size"] is not None and g["off"] + g["size"] <= end and k0 in ("arr", "rec")
                conflicts.append({"class": cls, "off": g["off"], "kind": "overlap",
                                  "severity": "low" if contained else "high",
                                  "detail": [f"{f['name']}:{f['ctype']}@+0x{f['off']:X}({f['size']})",
                                             f"{g['name']}:{g['ctype']}@+0x{g['off']:X}({g['size']})",
                                             (f["candidates"][0]["at"] or ["?"])[0],
                                             (g["candidates"][0]["at"] or ["?"])[0]]})
        # how sure are we that the views behind a conflict are this class? (bug vs wrong mapping)
        def offconf(o):
            ks2 = {k for c in cands.get(o, {}).values() for k in c["views"] if k != "<cast>"}
            return min([mapping[k]["confidence"] for k in ks2] or [0])
        for x in conflicts:
            if x["off"] is None:
                continue
            o2 = [x["off"]]
            if x["kind"] == "overlap":
                o2 += [f["off"] for f in fields if f["off"] < x["off"] < f["off"] + (f["size"] or 0)][:1]
            x["min_conf"] = min(offconf(o) for o in o2)
        # name uniqueness
        for f in fields:
            used_names[f["name"]] += 1
        for f in fields:
            if used_names[f["name"]] > 1:
                suf = f"_{f['off']:x}"
                if not f["name"].lower().endswith(suf):
                    f["aliases"] = sorted(set(f["aliases"]) | {f["name"]})
                    f["name"] = f["name"] + suf
        # sizes: views ending in an explicit trailing pad claim a full size
        full = collections.Counter()
        for k in ks:
            v = views[k]
            if v["fields"] and is_pad(v["fields"][-1]) and v["size"]:
                full[v["size"]] += 1
        if len(full) > 1:
            conflicts.append({"class": cls, "off": None, "kind": "total-size", "severity": "medium",
                              "detail": [f"{s}: {n} views" for s, n in sorted(full.items())]})
        poly = any(views[k]["polymorphic"] for k in ks) or info.get("kind") == "vtable"
        # vtable slots
        slot_names = collections.defaultdict(collections.Counter)
        slot_types = {}
        for k in ks:
            vs = views[k]["vslots"]
            if not vs or views[k]["bases"] and mapping.get(views[k]["bases"][0].get("key"), {}).get("class") == cls:
                pass
            for i, (nm, ty) in enumerate(vs or []):
                slot_names[i][nm] += 1 + (100 if k == auth_key else 0)
                slot_types.setdefault((i, nm), ty)
        nslots = max([info.get("slots") or 0] + [i + 1 for i in slot_names])
        vslots = []
        for i in range(nslots):
            if slot_names.get(i):
                good = [(n, c) for n, c in slot_names[i].items() if not re.match(r"^(t|v|vf|vslot|slot)_?[0-9a-f]{1,3}$", n, re.I)]
                nm = sorted(good or slot_names[i].items(), key=lambda x: (-x[1], x[0]))[0][0]
                vslots.append({"slot": i, "name": nm, "type": slot_types[(i, nm)],
                               "aliases": sorted(set(slot_names[i]) - {nm})})
            else:
                vslots.append({"slot": i, "name": None, "type": None, "aliases": []})
        region = info.get("region") or (synthetic.get(cls, {}).get("region"))
        if region is None:
            regs = collections.Counter(views[k]["file"].split("/")[1] for k in ks)
            region = regs.most_common(1)[0][0]
        size_seen = collections.Counter(views[k]["size"] for k in ks)
        out_classes[cls] = {
            "source": "class_map" if cls in classes else "methods" if cls in synthetic_m else "synthetic",
            "kind": info.get("kind", "synthetic"), "vtable": info.get("vtable"), "anchor": info.get("anchor"),
            "region": region, "module": region,
            "header": f"types/{region}/{cls}.h",
            "authoritative": ({"key": auth_key, "file": views[auth_key]["file"],
                               "include": os.path.relpath(views[auth_key]["file"], "Source")}
                              if auth_key else None),
            "base": base, "polymorphic": poly, "vslots": vslots,
            "size_seen": {str(s): n for s, n in size_seen.items()},
            "size": max([f["off"] + (f["size"] or 0) for f in fields] + [s or 0 for s in size_seen]),
            "fields": fields, "conflicts": conflicts, "views": ks,
            "harvested": len(harvested.get(cls, [])),
            "methods": merge_methods(ks, views, fclass),
        }
        all_conf += conflicts
    # synthetic regions
    for cls, c in out_classes.items():
        if c["source"] == "synthetic":
            parent = synthetic.get(cls, {}).get("slot", [None])[0]
            if parent in out_classes:
                c["region"] = c["module"] = out_classes[parent]["region"]
                c["header"] = f"types/{c['region']}/{cls}.h"
    vout = {}
    for k, v in views.items():
        mp = mapping.get(k)
        d = {x: v[x] for x in ("name", "bare", "tag", "file", "line", "end_line", "scope", "size", "polymorphic",
                               "bases", "methods", "fields", "nested", "tus", "vslots")}
        d["private_header"] = (not v["file"].endswith(".cpp")) and len(users.get(v["file"], ())) == 1
        d["header_users"] = len(users.get(v["file"], ())) if not v["file"].endswith(".cpp") else None
        d["class"] = mp["class"] if mp else None
        d["confidence"] = mp["confidence"] if mp else 0
        d["evidence"] = mp["evidence"] if mp else []
        if mp:
            cf = {f["off"]: f for f in out_classes[mp["class"]]["fields"]}
            d["renames"] = {f["name"]: cf[f["off"]]["name"] for f in v["fields"]
                            if f["off"] in cf and not is_pad(f) and cf[f["off"]]["name"] != f["name"]}
        d["in_signature_tus"] = sorted(t for t in v["tus"] if v["bare"] in sig_by_tu.get(t, ()))
        vout[k] = d
    unparsed = [{"tu": r["tu"], "errors": r["errors"]} for r in results if r["errors"]]
    unmatched = sorted({k for r in results for k in r["unmatched_layout"]})
    sev = collections.Counter(c["severity"] for c in all_conf)
    return {
        "generated_by": "Scripts/types/collect.py",
        "summary": {"tus": len(results), "views": len(views), "mapped_views": len(mapping),
                    "unmapped_views": len(views) - len(mapping), "classes_with_views": len(out_classes),
                    "synthetic": sum(1 for c in out_classes.values() if c["source"] == "synthetic"),
                    "method_groups": sum(1 for c in out_classes.values() if c["source"] == "methods"),
                    "class_map_classes": len(classes),
                    "class_map_without_views": sorted(set(classes) - set(out_classes)),
                    "conflicts": len(all_conf), "conflicts_by_severity": dict(sev),
                    "harvested": sum(len(r["casts"]) for r in results),
                    "harvested_mapped": sum(len(x) for x in harvested.values())},
        "views": vout, "classes": out_classes, "unparsed": unparsed, "unmatched_layout": unmatched,
        "header_users": {h: sorted(u) for h, u in users.items() if not h.endswith(".cpp")},
    }


# ------------------------------------------------------------------ headers

BUILTIN_WORDS = {"unsigned", "signed", "const", "volatile", "void", "int", "char", "short", "long", "float",
                 "double", "bool", "wchar_t", "__int64"}
CC_ATTR = re.compile(r"\s*__attribute__\(\((thiscall|stdcall|cdecl|fastcall)\)\)")


def norm_type(t):
    """Comparable spelling of a type string: no tags/cv, one space before '*'."""
    t = C.strip_tag(t or "")
    t = re.sub(r"\s*\*", " *", t)
    t = re.sub(r"\* \*", "**", t).replace("* *", "**")
    t = re.sub(r"\s+", " ", t).strip()
    return t


def c_type_decl(ct, name):
    """Declarator for a canonical type string: ('int[4][2]', n) -> 'int n[4][2]';
    'int (*)(int) __attribute__((stdcall))' -> 'int (__stdcall *n)(int)'."""
    ct = ct.strip()
    cc = CC_ATTR.search(ct)
    ct0 = CC_ATTR.sub("", ct)
    m = re.match(r"^(.*?)\s*\(\s*\*\s*\)\s*(\(.*\))$", ct0)
    if m:
        conv = f"__{cc.group(1)} " if cc else ""
        return f"{m.group(1)} ({conv}*{name}){m.group(2)}"
    m = re.match(r"^(.*?)\s*\(\s*\*\s*\)\s*((?:\[\d+\])+)$", ct0)
    if m:
        return f"{m.group(1)} (*{name}){m.group(2)}"
    dims = "".join(re.findall(r"\[\d+\]", ct0))
    base = re.sub(r"\[\d+\]", "", ct0).strip()
    m = re.match(r"^(.*?)\s*(\*+)$", base)
    if m:
        return f"{m.group(1)} {m.group(2)}{name}{dims}"
    return f"{base} {name}{dims}"


def write_headers(root, db):
    out_root = os.path.join(root, "build", "types", "include")
    import shutil
    shutil.rmtree(out_root, ignore_errors=True)       # drop headers of classes that went away
    classes = db["classes"]
    for cls, c in classes.items():
        path = os.path.join(out_root, c["header"] if not c["authoritative"]
                            else c["header"].replace(".h", ".proposed.h"))
        os.makedirs(os.path.dirname(path), exist_ok=True)
        open(path, "w").write(render_header(cls, c, classes)[0])


def K_CC(t):
    """Type string without the calling-convention attribute (it trails the parameter list)."""
    return CC_ATTR.sub("", t or "").strip()


def known_type(t, classes):
    return all(x in classes or x in BUILTIN_WORDS for x in type_idents(CC_ATTR.sub("", t)))


def render_header(cls, c, classes):
    """(header text, emitted fields {off: {name, ctype}}, forward/included classes)."""
    lines = [f"// {cls}: canonical layout generated by Scripts/types/collect.py from {len(c['views'])} views.",
             "// Regenerate instead of editing; field comments list the other names views used."]
    if c["vtable"]:
        lines.append(f"// vtable {c['vtable']}, anchor {c['anchor']} ({c['kind']})")
    if c["authoritative"]:
        lines.append(f"// PROPOSAL: {cls} already has a definition in {c['authoritative']['file']};"
                     " merge the extra fields there.")
    if c["conflicts"]:
        lines.append(f"// {len(c['conflicts'])} conflicts (docs/type_layouts.md)")
    lines += ["#pragma once", ""]
    incs, fwds = set(), set()
    body, emitted = [], {}
    if c["base"] and c["base"]["class"] in classes:
        b = classes[c["base"]["class"]]
        incs.add(b["authoritative"]["include"] if b["authoritative"] else b["header"])
    cur = c["base"]["size"] if c["base"] and c["base"]["size"] else 0
    if c["polymorphic"] and not c["base"]:
        for s in c["vslots"]:
            ty = s["type"] or ""
            m = re.match(r"^(.*?)\s*\((.*)\)\s*(const)?\s*$", K_CC(ty)) if "__attribute__((thiscall))" in ty or \
                "__attribute__" not in ty else None
            if s["name"] and m and known_type(ty, classes) and "(*" not in ty:
                ret, params = m.group(1), m.group(2)
                for idn in type_idents(ret + " " + params):
                    if idn in classes and idn != cls:
                        fwds.add(idn)
                if s["name"].startswith("~"):
                    body.append(f"    virtual ~{cls}();  // slot {s['slot']}")
                else:
                    body.append(f"    virtual {ret} {s['name']}({params});  // slot {s['slot']}"
                                + (f" aka {', '.join(s['aliases'][:4])}" if s["aliases"] else ""))
            else:
                body.append(f"    virtual void vslot_{s['slot']:02x}();"
                            + (f"  // {s['name']}: {ty}" if s["name"] else ""))
        cur = max(cur, 4)
    for f in c["fields"]:
        if f["in_base"] or f["off"] < cur or f["size"] is None:
            if f["off"] >= cur and f["size"] is None:
                body.append(f"    // +0x{f['off']:X} {f['name']}: {f['ctype']} (unknown size)")
            continue
        if f["off"] > cur:
            body.append(f"    char pad_{cur:x}[0x{f['off'] - cur:X}];")
        ct = f["ctype"]
        k = kind_of(ct)
        note = ""
        if not known_type(ct, classes) or (k != "ptr" and cls in type_idents(ct)):
            if k == "ptr":
                ct2 = "void *"
            else:
                ct2 = f"char[{f['size']}]"
            note = f" ({ct})"
            ct = ct2
        else:
            for idn in type_idents(ct):
                if idn in classes and idn != cls:
                    if k == "ptr":
                        fwds.add(idn)
                    else:
                        o = classes[idn]
                        incs.add(o["authoritative"]["include"] if o["authoritative"] else o["header"])
        al = f" aka {', '.join(f['aliases'][:5])}" if f["aliases"] else ""
        body.append(f"    {c_type_decl(ct, f['name'])};  // +0x{f['off']:X}{note}{al}")
        emitted[f["off"]] = {"name": f["name"], "ctype": norm_type(CC_ATTR.sub("", ct)) if "(*" not in ct
                             else norm_type(ct)}
        cur = f["off"] + f["size"]
    meths = {}
    for m in c.get("methods", []):
        ty = m["type"] or ""
        cc = CC_ATTR.search(ty)
        mm = re.match(r"^(.*?)\s*\((.*)\)\s*()(const)?\s*$", K_CC(ty))
        if not mm or not known_type(ty, classes) or "(*" in ty:
            body.append(f"    // {m['addr']} {m['name']}: {ty} (types not canonical)")
            continue
        for idn in type_idents(mm.group(1) + " " + mm.group(2)):
            if idn in classes and idn != cls:
                fwds.add(idn)
        conv = {"stdcall": "__stdcall ", "cdecl": "__cdecl ", "fastcall": "__fastcall "}.get(
            cc.group(1) if cc else "", "")
        st = "static " if m.get("static") else ""
        body.append(f"    {st}{mm.group(1)} {conv}{m['name']}({mm.group(2)}){' const' if mm.group(4) else ''};"
                    + (f"  // aka {', '.join(m['aliases'][:4])}" if m["aliases"] else ""))
        meths[m["addr"]] = (m["name"], ty)
    for x in sorted(incs):
        lines.append(f'#include "{x}"')
    for x in sorted(fwds):
        lines.append(f"class {x};")
    if incs or fwds:
        lines.append("")
    head = f"class {cls}" + (f" : public {c['base']['class']}" if c["base"] else "") + " {"
    lines += [head, "public:"] + body + ["};", ""]
    return "\n".join(lines), emitted, incs, meths


# ------------------------------------------------------------------ report

def check_headers(root):
    """Compile one TU that includes every generated (non-proposal) header, with clang (guest
    ABI) and with VC6 through Scripts/match.py's compile_tus. 0 = both clean."""
    inc = os.path.join(root, "build", "types", "include")
    hs = sorted(os.path.relpath(p, inc) for p in glob.glob(os.path.join(inc, "types", "*", "*.h"))
                if not p.endswith(".proposed.h"))
    tu = os.path.join(root, "build", "types", "all_headers.cpp")
    open(tu, "w").write("".join(f'#include "{h}"\n' for h in hs))
    import subprocess
    r = subprocess.run([C.CLANG] + C.guest_flags(root) + ["-I", inc, tu], cwd=root, capture_output=True, text=True)
    errs = C.errors(r.stderr)
    print(f"clang: {len(hs)} headers, {len(errs)} errors")
    for e in errs[:20]:
        print("  " + e)
    sys.path.insert(0, os.path.join(root, "Scripts"))
    import match as M
    M.CFLAGS += ["/I", M.winpath(inc)] + [x for d in C.INC_DIRS[3:] for x in ("/I", M.winpath(os.path.join(root, d)))]
    ok = M.compile_tus([tu], out_dir=os.path.join(root, "build", "types", "vc6"), tu_dir="Source/ui")
    print("VC6:", "OK" if ok else "FAILED")
    return 0 if ok and not errs else 1


def merge_methods(ks, views, fclass):
    """Non-virtual member functions with an address, merged over the class's views: the
    name/type of the view in the file that holds the body (function_map), else the most common."""
    by = collections.defaultdict(list)
    for k in ks:
        v = views[k]
        for m in v["methods"]:
            if m["addr"] and not m["virtual"] and m["kind"] == "CXXMethodDecl":
                by[m["addr"]].append((m, v["file"]))
    out = []
    for addr in sorted(by):
        lst = by[addr]
        f = fclass.get(int(addr, 16), {})
        own = [m for m, fl in lst if fl == f.get("file")]
        names = collections.Counter(m["name"] for m, _ in lst)
        types = collections.Counter(m["type"] for m, _ in lst)
        m0 = own[0] if own else None
        name = m0["name"] if m0 else sorted(names.items(), key=lambda x: (-x[1], x[0]))[0][0]
        ty = m0["type"] if m0 else sorted(types.items(), key=lambda x: (-x[1], x[0]))[0][0]
        out.append({"addr": addr, "name": name, "type": ty, "static": any(m.get("static") for m, _ in lst),
                    "aliases": sorted(set(names) - {name}), "types": len(types), "owner": f.get("file")})
    return out


def write_report(root, db):
    s = db["summary"]
    cl = db["classes"]
    L = ["# Type layouts (generated)", "",
         "Generated by `Scripts/types/collect.py` (see docs/type_consolidation.md). Machine-readable:",
         "`data/types/layouts.json`; candidate headers: `build/types/include/types/<module>/<Class>.h`.", "",
         "## Coverage", "",
         f"- {s['tus']} TUs, {s['views']} struct/class definitions (views) in Source/ (not lifted/host).",
         f"- {s['mapped_views']} views mapped to {s['classes_with_views']} classes "
         f"({s['classes_with_views'] - s['synthetic'] - s['method_groups']} of the {s['class_map_classes']} class_map "
         f"classes, {s['method_groups']} classes from classless method groups, {s['synthetic']} synthetic pointee "
         f"groups); {s['unmapped_views']} unmapped.",
         f"- {s['harvested']} byte-offset casts `*(T*)((char*)p + N)` / `(T*)((char*)p + N)` found, "
         f"{s['harvested_mapped']} on a mapped view.",
         f"- {s['conflicts']} conflicts: " + ", ".join(f"{k} {v}" for k, v in sorted(s["conflicts_by_severity"].items())),
         f"- TUs clang could not fully parse: {len(db['unparsed'])}"
         + ("" if not db["unparsed"] else " (" + ", ".join(u["tu"] for u in db["unparsed"]) + ")"),
         f"- views whose layout was not dumped: {len(db['unmatched_layout'])}", ""]
    conf = collections.Counter()
    for v in db["views"].values():
        if v["class"]:
            conf[v["evidence"][0].split()[0] if v["evidence"] else "?"] += 1
    L += ["Mapping evidence (first reason per view): " + ", ".join(f"{k} {n}" for k, n in conf.most_common()), ""]
    L += ["## Classes", "", "| Class | Kind | Views | TUs | Fields | Harvested | Conflicts (high) | Authoritative |",
          "|---|---|---|---|---|---|---|---|"]
    for cls, c in sorted(cl.items(), key=lambda x: -len(x[1]["views"])):
        tus = len({t for k in c["views"] for t in db["views"][k]["tus"]})
        hi = sum(1 for x in c["conflicts"] if x["severity"] == "high")
        L.append(f"| `{cls}` | {c['kind']} | {len(c['views'])} | {tus} | {len(c['fields'])} | {c['harvested']} | "
                 f"{len(c['conflicts'])} ({hi}) | {c['authoritative']['file'] if c['authoritative'] else '-'} |")
    strong = [x for c in cl.values() for x in c["conflicts"] if x["severity"] == "high"
              and x.get("min_conf", 0) >= 0.8]
    L += ["", "## High-severity conflicts between strongly mapped views (likely real bugs)", "",
          "Every view involved is mapped with confidence >= 0.8 (name, vtable-slot methods, method groups),",
          "so a wrong class mapping is unlikely: one of the views probably has a wrong field.", ""]
    for x in sorted(strong, key=lambda x: (x["class"], x["off"] or 0)):
        L.append(f"- `{x['class']}`+0x{x['off']:X} {x['kind']}: " + "; ".join(x["detail"][:6]))
    L += ["", "## All high-severity conflicts (real bugs or wrong mappings)", ""]
    allc = [x for c in cl.values() for x in c["conflicts"] if x["severity"] == "high"]
    for x in sorted(allc, key=lambda x: (x["class"], x["off"] or 0))[:300]:
        off = f"+0x{x['off']:X}" if x["off"] is not None else ""
        L.append(f"- `{x['class']}`{off} {x['kind']}: " + "; ".join(x["detail"][:6]))
    if len(allc) > 300:
        L.append(f"- ... {len(allc) - 300} more in layouts.json")
    L += ["", "## Unmapped views (most used first)", ""]
    um = [(k, v) for k, v in db["views"].items() if not v["class"]]
    um.sort(key=lambda kv: (-len(kv[1]["tus"]), kv[0]))
    for k, v in um[:200]:
        L.append(f"- `{v['name']}` {v['file']}:{v['line']} ({len(v['tus'])} TUs, {len(v['fields'])} fields, "
                 f"{len(v['methods'])} methods)")
    if len(um) > 200:
        L.append(f"- ... {len(um) - 200} more in layouts.json")
    L.append("")
    open(os.path.join(root, "docs", "type_layouts.md"), "w").write("\n".join(L))


if __name__ == "__main__":
    main()
