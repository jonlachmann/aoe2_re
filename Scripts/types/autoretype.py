#!/usr/bin/env python3
"""Retype scalar / void* fields and globals to the pointer type most of their casts name
(docs/type_consolidation.md, "Cleanup batch 10").

    ./venv/bin/python Scripts/types/autoretype.py [--min 6] [--share 0.6] [--only K,..] [--skip K,..] [--dry]

Runs rename.py's castrep scan (pointer casts whose operand is a field / global, with the declaration), takes
every declaration of type int / unsigned / void* / char* / int* whose casts name one pointer type at least
--min times and --share of the time, rewrites the declaration (forward-declaring the pointee before the
enclosing class), compiles every TU naming the field (guest syntax + native), casts the right-hand sides of
the stores / initializers / arguments clang rejects (up to 4 rounds), and keeps the field only when every TU
compiles. It does not gate: run `uncast --all --remap`, then `rename.py check` (keys are CLASS::field or
::global). char* fields with pointer arithmetic change meaning (x + N scales): skip them (--skip).
"""
import sys, os, re, json, subprocess, collections, argparse
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))


def castrep(root):
    sys.path.insert(0, HERE)
    import rename as R
    ws = R.Ws(root, max(2, (os.cpu_count() or 4) - 2))
    res = R.run_scans(ws, ws.tus(), {"op": "castrep"}, modes=("guest",))
    seen, by = set(), collections.defaultdict(list)
    for r in res:
        for nt in r["notes"]:
            if nt.startswith("CASTREP"):
                mode, key, xt, to, where = nt.split("	")[1:]
                if (where, key, to) not in seen:
                    seen.add((where, key, to))
                    by[key].append((xt, to, where))
    return by


def main():

    ap = argparse.ArgumentParser()
    ap.add_argument("--root", default=ROOT)
    ap.add_argument("--min", type=int, default=6)
    ap.add_argument("--share", type=float, default=0.6)
    ap.add_argument("--only")
    ap.add_argument("--skip", default="")
    ap.add_argument("--dry", action="store_true")
    ap.add_argument("--log")
    a = ap.parse_args()
    root = os.path.abspath(a.root)
    sys.path.insert(0, HERE)
    import clangast as C

    rep = castrep(root)
    SCALAR = {"int", "unsigned int", "void*", "char*", "unsigned char*", "int*", "unsigned int*", "long", "unsigned long",
              "unsigned"}
    skip = set(x for x in a.skip.split(",") if x)
    log = open(a.log, "a") if a.log else sys.stdout


    BASE = {}


    def compile_errs(tu):
        if tu not in BASE:
            BASE[tu] = None
            BASE[tu] = set((e[0], e[4]) for e in compile_errs(tu))
        out = []
        for m in ("g", "n"):
            cmd = [C.CLANG] + C.guest_flags(root) + [tu] if m == "g" else C.native_cmd(root, tu)
            r = subprocess.run(cmd, cwd=root, capture_output=True, text=True, errors="replace")
            for l in r.stderr.splitlines():
                mm = re.match(r"^(\S+?):(\d+):(\d+): error: (.*)$", l)
                if mm:
                    out.append((m, mm.group(1), int(mm.group(2)), int(mm.group(3)), mm.group(4)))
            if r.returncode and not any(e[0] == m for e in out):
                out.append((m, tu, 0, 0, "failed"))
        if BASE.get(tu):
            out = [e for e in out if (e[0], e[4]) not in BASE[tu]]
        return out


    def tus_mentioning(name):
        r = subprocess.run(["grep", "-rlw", name, "Source"], cwd=root, capture_output=True, text=True)
        fs = [f for f in r.stdout.split() if not f.startswith("Source/lifted")]
        tus = set(f for f in fs if f.endswith((".cpp", ".c")) and not f.startswith("Source/host"))
        hdrs = [f for f in fs if f.endswith((".hpp", ".h"))]
        if hdrs:   # TUs including those headers (one level is enough: the field's users name it)
            pass
        return sorted(tus)


    def ptr_pointee(T):
        return T[:-1].strip() if T.endswith("*") else None


    cands = []
    for key, rows in rep.items():
        if "@" not in key:
            continue
        k, loc = key.split("@", 1)
        if k in skip or (a.only and k not in a.only.split(",")):
            continue
        xt = rows[0][0]
        if xt not in SCALAR:
            continue
        tos = collections.Counter(r[1] for r in rows)
        T, n = tos.most_common(1)[0]
        if n < a.min or n < a.share * len(rows) or T == xt or not T.endswith("*"):
            continue
        if ptr_pointee(T) in ("char", "unsigned char", "int", "void", "short", "float", "unsigned short", "unsigned int"):
            if xt not in ("int", "void*", "unsigned int", "long"):
                continue
        cands.append((n, k, loc, xt, T))
    cands.sort(reverse=True)
    print("%d candidates" % len(cands), file=log)
    for c in cands:
        print("  %d %s %s %s -> %s" % c, file=log)
    if a.dry:
        return

    kept, dropped = [], []
    for n, k, loc, xt, T in cands:
        f, line = loc.rsplit(":", 1)
        line = int(line)
        name = k.split("::")[-1]
        p = os.path.join(root, f)
        orig = {}
        txt = open(p).read()
        L = txt.split("\n")
        s = L[line - 1]
        m = re.match(r"^(\s*(?:extern\s+)?)((?:const\s+|unsigned\s+|struct\s+|class\s+)*[\w:]+(?:\s*\*+)?)(\s*)\b%s\b(\s*;.*)$"
                     % re.escape(name), s)
        if not m or "GPTR" in s or "[" in s.split(name)[1].split(";")[0]:
            dropped.append((k, "decl line not simple")); continue
        newT = T.replace("*", "").strip() + "*" * T.count("*")
        pointee = newT.rstrip("*").strip()
        newline = m.group(1) + newT + (" " if not m.group(3) else m.group(3)) + name + m.group(4)
        orig[p] = txt
        L[line - 1] = newline
        if k.startswith("::"):
            for i, s2 in enumerate(L):
                if i != line - 1 and re.match(r"^\s*extern\s", s2) and re.search(r"\b%s\s*;" % re.escape(name), s2):
                    m2 = re.match(r"^(\s*extern\s+)((?:const\s+|unsigned\s+|struct\s+|class\s+)*[\w:]+(?:\s*\*+)?)(\s*)\b%s\b(\s*;.*)$" % re.escape(name), s2)
                    if m2:
                        L[i] = m2.group(1) + newT + (" " if not m2.group(3) else m2.group(3)) + name + m2.group(4)
        newtxt = "\n".join(L)
        # make the pointee name known at the decl when it is a plain identifier
        bare = re.sub(r"^(struct|class)\s+", "", pointee)
        if re.match(r"^[A-Za-z_]\w*$", bare) and bare not in ("void", "char", "int", "short", "long", "float", "double", "unsigned", "signed") and not re.search(r"\b(class|struct)\s+%s\b" % re.escape(bare),
                                                                 newtxt[:sum(len(x) + 1 for x in L[:line - 1])]):
            kind = "struct"
            r = subprocess.run(["grep", "-rhoE", r"^(class|struct) %s\b" % bare, "Source"], cwd=root,
                               capture_output=True, text=True)
            if r.stdout.startswith("class"):
                kind = "class"
            # insert the forward declaration before the enclosing top-level class/struct (or the line itself)
            j = line - 1
            while j > 0 and not re.match(r"^(class|struct)\s+\w+", L[j]) and not re.match(r"^extern\b", L[j]):
                j -= 1
            if not re.match(r"^(class|struct|extern)\b", L[j]):
                j = line - 1
            L.insert(j, "%s %s;" % (kind, bare))
            newtxt = "\n".join(L)
        tus = tus_mentioning(name)
        with ThreadPoolExecutor(10) as ex:
            list(ex.map(compile_errs, [x for x in tus if x not in BASE]))
        open(p, "w").write(newtxt)
        ok = False
        for rnd in range(4):
            with ThreadPoolExecutor(10) as ex:
                errs = [e for es in ex.map(compile_errs, tus) for e in es]
            if not errs:
                ok = True
                break
            fixed = False
            byfile = collections.defaultdict(list)
            for mode, ef, el, ec, msg in errs:
                byfile[ef].append((el, ec, msg))
            for ef, es in byfile.items():
                ep = os.path.join(root, ef)
                if not os.path.exists(ep):
                    continue
                if ep not in orig:
                    orig[ep] = open(ep).read()
                EL = open(ep).read().split("\n")
                done = set()
                for el, ec, msg in sorted(set(es), key=lambda x: (-x[0], -x[1])):
                    if el in done or el <= 0:
                        continue
                    s = EL[el - 1]
                    mm = re.search(r"(?:assigning to|initialize a (?:variable|member subobject) of type) '([^']+)' (?:from|from incompatible type|with an? (?:l|r)value of type) '([^']+)'", msg) \
                        or re.search(r"incompatible (?:integer to pointer|pointer to integer|pointer types) conversion assigning to '([^']+)' from '([^']+)'", msg)
                    mp = re.search(r"cannot initialize a parameter of type '([^']+)' with an? (?:l|r)value of type '([^']+)'", msg)
                    mret = re.search(r"cannot initialize return object of type '([^']+)' with an? (?:l|r)value of type '([^']+)'", msg)
                    if mm or mret:
                        want = (mm or mret).group(1)
                        # cast the right-hand side: after the last '=' (or 'return') before the field name / at col
                        pos = s.find("=", ec - 1) if mm and s[ec - 1:ec] != "=" else ec - 1
                        if mm and s[ec - 1:ec] == "=":
                            pos = ec - 1
                        if mret:
                            i = s.find("return", 0)
                            if i < 0:
                                continue
                            ins = i + len("return ")
                        else:
                            i = s.rfind("=", 0, max(ec, 1)) if s[ec - 1:ec] != "=" else ec - 1
                            if i < 0 or s[i - 1:i] in "=!<>":
                                # column at the rhs start
                                ins = ec - 1
                            else:
                                ins = i + 1
                                while ins < len(s) and s[ins] == " ":
                                    ins += 1
                        w = want.replace(" *", "*")
                        EL[el - 1] = s[:ins] + "(%s)" % w + s[ins:]
                        done.add(el)
                        fixed = True
                    elif mp:
                        want = mp.group(1).replace(" *", "*")
                        ins = ec - 1
                        EL[el - 1] = s[:ins] + "(%s)" % want + s[ins:]
                        done.add(el)
                        fixed = True
                open(ep, "w").write("\n".join(EL))
            if not fixed:
                break
        if ok:
            kept.append((k, xt, T, n))
            print("KEEP %s %s -> %s (%d)" % (k, xt, T, n), file=log, flush=True)
        else:
            for fp, t0 in orig.items():
                open(fp, "w").write(t0)
            dropped.append((k, "compile: " + "; ".join("%s:%d %s" % (e[1], e[2], e[4][:80]) for e in errs[:2])))
            print("DROP %s: %s" % (k, dropped[-1][1]), file=log, flush=True)
    print("kept %d, dropped %d" % (len(kept), len(dropped)), file=log)


if __name__ == "__main__":
    main()
