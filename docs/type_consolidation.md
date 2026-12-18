# Type consolidation pass

Goal: one canonical layout per real class in shared headers, and TUs that use it instead of
their local partial "views" (`SGPly_4E7840`, `Res55D4E0`, ...), view-to-view casts and
`*(T*)((char*)p + N)` byte-offset accesses, with every MATCH_FUNC still byte-identical.

Two scripts in `Scripts/types/` (shared clang front end: `clangast.py`):

| Script | Does | Writes |
|---|---|---|
| `collect.py` | parses every TU (read-only), maps views to classes, merges layouts, finds conflicts | `data/types/layouts.json`, `docs/type_layouts.md`, candidate headers in `build/types/include/types/<module>/<Class>.h` |
| `migrate.py` | rewrites one TU (or all, `--all`) onto the canonical layouts, gated by match.py | the TU, headers only it includes, `Source/types/<module>/<Class>.h` |

## collect.py

    ./venv/bin/python Scripts/types/collect.py            # ~5 s with 14 workers
    ./venv/bin/python Scripts/types/collect.py --check-headers   # compile every generated header (clang + VC6)

- Front end: Homebrew/Apple clang with the guest ABI (`-target i386-pc-windows-msvc
  -fms-compatibility`, VC98 headers, no `MATCHED_NATIVE`), so offsets are the VC6 ones.
  Two dumps per TU: `-fdump-record-layouts-complete` (offsets, sizes) and `-ast-dump`
  (locations, fields, methods, bases, casts). A TU with clang errors is still parsed (records
  are fine; some bodies are missing); `docs/type_layouts.md` lists them.
- A view is every struct/class definition in Source/ (not lifted/, host/), keyed
  `file:line:qualified name`; header views count once with the list of TUs that see them.
- Mapping view -> class (`data/class_map.json` names), strongest evidence wins:
  `name` 1.0 (view is named like the class), `methods` 0.9-0.95 (member functions whose
  address is a vtable slot of one class in `data/function_map.json`), `method group` 0.8-0.85
  (views sharing a method address that function_map leaves classless become one class,
  named after the view that holds the bodies), `name prefix` 0.8 (`C_vt621F6C_4A0270`; a word suffix like
  `C_cluster_40F0C0_Sym`, `C_x_Player`, `C_x_Base` is a record the class uses: 0.5),
  `shares` 0.7, `methods (cluster/inherited only)` 0.6 (class_map this-edge clusters chain
  the ctors of a whole hierarchy, so weak), `pointee` 0.6 (pointer field at the same offset of
  the same class as a mapped pointee), `cast` 0.5 (a body reinterpret-casts between the two),
  `synthetic` 0.5 (unmapped pointees of one class+offset agree: one new class), `base` 0.4.
- Merge per class: every non-pad field of every mapped view, plus harvested byte-offset
  casts, as offset -> candidates (name, type, size, views, TUs, file:line). Canonical field =
  the dominant size, the most common non-placeholder name (`f_1a4`, `field_10`, `x_38`, `f10`
  are placeholders), else `f_<off>`; the other names stay as `aliases` (used by migrate.py
  for renames). Pointer/embedded types are rewritten to canonical class names.
- Conflicts (per class, in layouts.json and the report): `size` (two sizes at one offset),
  `float/int`, `ptr/int`, `pointee` (pointers to two different classes), `overlap`
  (partial overlap; `low` when one field is inside an array/record), `total-size` (views
  with an explicit trailing pad disagree). Each carries `min_conf`, the weakest mapping
  behind it: high-severity conflicts with `min_conf >= 0.8` are listed first in
  docs/type_layouts.md as likely real bugs; the rest may be wrong mappings.
- Classes that already have a definition named like the class in a header are
  "authoritative": their generated header is only a proposal (`<Class>.proposed.h`, the
  merged fields to add there). The others get `types/<module>/<Class>.h`.

## migrate.py

    # always on a copy while other agents work in Source/
    mkdir -p build/types_work/build && rsync -a --exclude lifted Source/ build/types_work/Source/
    ln -sfn $PWD/Source/lifted build/types_work/Source/lifted
    rsync -a --exclude __pycache__ Scripts/ build/types_work/Scripts/
    for d in data refs reference venv game; do ln -sfn $PWD/$d build/types_work/$d; done
    cd build/types_work
    ../../venv/bin/python ../../Scripts/types/migrate.py Source/ui/C_scr_game.cpp --root . --dry   # diff only
    ../../venv/bin/python ../../Scripts/types/migrate.py Source/ui/C_scr_game.cpp --root .         # rewrite + gate
    ../../venv/bin/python ../../Scripts/types/migrate.py --all --root . --json ../types/all.json   # whole pass

match.py derives its root from its own path, so the copy's `Scripts/` makes it compile and
diff the copy (objects in the copy's `build/vc6`). migrate.py refuses `--root` = the shared
tree unless `TYPES_ALLOW_REPO=1` (set it only once the other agents are paused).

What it changes (a TU's "files" = the .cpp plus headers no other TU or host file includes):

- A view V mapped to class C (confidence >= `--min-conf`, default 0.6) is replaced when it is a
  top-level struct/class with no bases, no virtuals, no ctor/dtor, no method bodies, no nested
  types, V is not in any function signature or C++ global's type in the TU (mangled names),
  V's name occurs in no shared header the TU includes, and every member the TU uses exists in
  C at the same offset with the same type (pointee/embedded types compared after the renames,
  as a fixpoint over the TU's views); declared-only methods the TU calls must exist in C with
  the same address suffix, signature and non-virtual. If sizeof differs, V must be used only
  through pointers (no by-value, arrays, sizeof, pointer arithmetic, new, aggregate init).
  C is the authoritative header if there is one (it must already have the fields), else the
  generated header (installed into `Source/types/`; its whole include closure must not clash
  with a class the TU defines locally). Edits: V's definition -> `#include`, token `V` -> `C`
  (code and macro bodies, not comments/strings), member and method names -> canonical names,
  `(V*)x` casts dropped where x already is a C*.
- `*(T*)((char*)p + N)` -> `p->field` when p's class (after the renames) has a field of exactly
  type T at N (not when the expression sits in a macro body).

Gate per TU (built in; `--no-gate` skips it): match.py on the TU (every MATCH still OK, no
WIP's instruction or block distance worse, no new compile error), the native compile check
from docs/agent_brief.md with the set of defined symbols unchanged (mangled names), and
check_calls.py (no new MATCH mismatches). On a failure the edits inside the failing functions
(or on the error lines, or the view whose name is in a changed symbol) are dropped, with
everything depending on them, and the gate re-runs (`--rounds`, default 4); if it still fails
the TU is restored. The per-TU JSON report (`--json`) lists for every view why it was or
wasn't replaced, cast skips by reason, the rounds, and how many native undefined symbols moved
(calls through a canonical class now bind to the real definitions instead of stubs).

`--all` runs the TUs smallest/least-coupled first, full match.py before and after (prints
`FULL MATCH REGRESSED` if [N/N] drops), and build_matched.sh at the end (`--no-build-matched`
to skip; it regenerates Scripts/matched_*.cpp). `--commit` (only with `--root` = a git worktree
root) commits each passing TU with `git commit -- <its paths>` (TU, private headers, new
headers) so nothing else staged goes in.

Cost (measured 2026-12-18, full `--all` on a copy): 385 TUs in ~8 min wall (316 s of per-TU
work: 0.1 s when there is nothing to do, 2-10 s with the VC6 gate; plus two full match.py runs
and build_matched.sh). Result: 122 TUs rewritten, 5 restored by the gate, 258 nothing to do;
188 views replaced, 433 byte-offset casts rewritten; [6723/6723] before and after, check_calls
0 MATCH mismatches, build_matched 389/389 TUs, function stubs 2759 -> 2699.

## Needs judgement (not done by the scripts)

- Authoritative headers missing fields: `fill_headers.py` (below) adds what fits without a layout
  change. What is left: fields beyond the header's sizeof (the header class is shorter than the
  views; extending it changes sizeof), fields inside existing named fields/arrays, offsets the
  strongly mapped views disagree on, and the headers backed off for C1 symbol-number sensitive TUs.
- Views with method bodies / in signatures: renaming them changes mangled names of MATCH
  functions and their cross-TU callers (Source/host/matched_pe_aliases.cpp names some views).
  Needs a coordinated rename (class + all declarers + aliases + matched_stubs regeneration).
- Polymorphic views and views with bases/ctors: need the canonical vtable slot list
  (`vslots` in layouts.json, merged by slot index) and the hierarchy; not migrated.
- Conflicts (docs/type_layouts.md): decide which view is right; many `size` conflicts are a
  byte/short access to part of an int field and are fine.
- Mappings at 0.5-0.6 (cast edges, synthetic groups, class_map clusters) can be wrong even when
  the gate passes (the gate proves codegen, not that `T41C330Comm` really is C_global_66451C).

## fill_headers.py (pass 2, 2026-12-18)

    ./venv/bin/python Scripts/types/fill_headers.py --root . --plan --json build/types/fill_plan.json
    TYPES_ALLOW_REPO=1 ./venv/bin/python Scripts/types/fill_headers.py --root . --gate --json build/types/fill.json

Fills the authoritative headers with merged fields where the header has room: alignment gaps,
and pad arrays / `char f_xxx[N]` placeholders that no code uses (a probe renames every candidate
pad and compiles every including TU, guest and native, `-fsyntax-only`; errors name the pads in
use). Pads are split around the new fields; existing named fields are never touched. A field is
taken from the views mapped with confidence >= 0.6 only (casts when no view has a field there)
and skipped when those disagree (size, kind, pointee) or a layouts.json conflict with
min_conf >= 0.6 sits there, when its type isn't visible in the header (canonical class pointers
get a forward declaration with the tag every including TU uses), when it would raise the class
alignment, or when its name clashes with a member of the chain or a global/macro/function name
(fallback `f_<off>`). Verify: clang record layouts of the header's classes before/after (same
offsets, same sizeof). Gate: native compile of every including TU (defined symbols unchanged),
full match.py vs the baseline (no MATCH broken, no WIP worse), check_calls; a failing TU backs
off one of its edited headers (fewest names first, else all of them) and the gate re-runs.

Pitfall: 18 TUs have bodies that depend on the C1 symbol number (docs/matching.md, "0x556D50 and
the C1 symbol counter"); every name added to a header they include shifts them. The gate backed
off 9 headers for that alone (0x556D50 and 0x501120 MATCH, WIP 0x51A2E0 4 instructions worse):
C_vt61DF78.hpp, C_vt62C1E0.hpp, C_vt622368.hpp, C_cluster_4CED80.hpp, C_pnl_btn.hpp,
C_pnl_lst.hpp, C_scr_sed.hpp, C_vt622060.hpp, C_vt6258F8.hpp. Re-tuning the `SymPad_*` enums
of those TUs by the number of added names would let them in (not done: TU edits).

Result: 424 authoritative classes in 388 headers; plan 41 headers / 290 fields; 32 headers
filled with 226 fields (one commit each). Not addable: 255 fields beyond the header's sizeof
(C_vt61CE24 36, C_vt61C62C 35, C_global_6645C4 25, C_cluster_498F00 25, C_vt621F6C 17, ...),
239 inside existing named fields/arrays, 113 supported only by weakly mapped views, a handful of
strong-view conflicts and invisible types (fill_plan.json lists every one).

Migrate pass 2 (collect re-run on the filled headers, `migrate.py --all --root . --commit`):
21/385 TUs rewritten, 7 restored by the gate; 19 views replaced, 46 byte-offset casts rewritten
(pass 1: 122 TUs, 188 views, 433 casts). [6723/6723] before and after, check_calls 0 MATCH
mismatches, build_matched 389/389 TUs, function stubs 2699 -> 2696. Views still not replaced:
2469 unmapped, 554 below confidence 0.6, 324 with a base, 176 polymorphic, 131 with ctor/dtor,
78 in signatures, 49 with method bodies, 44 calling undeclared methods, 35 "no field".
