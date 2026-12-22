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

## Field-type conflicts resolved (2026-12-18)

Worked the high-severity list in docs/type_layouts.md (strong-view section first). Method: an
index of every `[reg+disp]` operand in the 19,138 catalog functions, filtered by the class's
functions in data/function_map.json; a field is float when some function does fld/fst/fadd/fcomp
on it (a plain `mov` copy proves nothing). Every fix kept [6723/6723], check_calls 0, build_matched.

- Real bugs fixed (18 commits, 41 fields): C_tpnl_obj +0x874..+0x960 (8), C_vt61C524 +0x4C/+0x50,
  C_global_66451C +0x10F0/+0x10F4, C_TRIBE_Screen_Options +0x834 (byte), C_vt61D320 +0x5C..+0x64,
  C_vt628368 +0x2C, C_vt629C38 +0x194..+0x19C, C_vt62B5A0 +0x1064, C_vt629294 +0x48,
  C_vt620A64 +0x360/+0x364/+0x39C, master type (M401930) +0x134, C_vt61DF78 +0x9CC/+0x108C,
  C_cluster_525610 +0x64..+0x6C, C_vt62D238 +0x98/+0x9C, unit +0x30 (hp) and +0x38..+0x40 (U61C524),
  Three46 (float vector), C_vt621A28 +0xB8. High conflicts 157 -> 131.
- Mapping errors (no code change): C_tpnl_inv +0xC/+0x10 (C_tpnl_inv_Res is the player's resource
  array), C_cluster_40E1C0 (_Set/_Result records), B_571760 (unrelated embedded records),
  C_vt61C62C +0x20..+0x58 (subclass fields merged into the action base), C_global_6645C4 +0xC,
  C_pnl_inp +0x150/+0x1A8 and C_pnl_lst +0x158..+0x162 (see below).
- Bit idioms / partial reads / unions, header already right: C_vt61C800 +0x20 (0x403A20 compares the
  bits with 0xBF800000), C_cluster_469570 +0x3C/+0x40 and C_vt6213C0 +0x8E98 (zero stores through a
  shared int register), C_vt61DF78 +0x924 and C_vt620A64 +0xB0 (int-param setters), C_vt6288B8 /
  C_vt628E24 +0x2C (int zero stores), C_vt61FD48 +0x89C (byte read of an int), C_vt620A64 +0x10C..+0x12C,
  C_vt627094 +0x44, C_vt627844 +0x1A8, C_cluster_4A6990 +0x20/+0x28 (declared unions); pointer fields
  zeroed as int in ctor views (C_vt62C064 +0x100..+0x1E8, C_scr_game +0x1108..+0x1228).
- Left: C_cluster_437740 +0x8 (byte stores in 0x4371D0/0x4373F0, dword in 0x437100/0x437210: maybe
  two classes), C_vt627428 +0x200/+0x204 (zeroed in WIP ctors only), C_vt61CE24 +0xB8 (TU busy).

Lessons. When a setter or callee takes the value as `int` (Init_409FD0, Set9CC_421CD0, N4073F0,
V_17C, M_424A60), fixing the field type needs `*(int*)&field` at that call/store, or VC6 converts
(fild/_ftol); changing the signature would rename a MATCH symbol. Float-to-float copies stay `mov`.
0x4B3760 (`C_pnl_lst::SetDisplay_4B3760`) is really C_pnl_edit's (called on the 0x174-byte edit
panel from 0x4A4CE0; matches C_pnl_edit array_158[6]/border_160): its byte fields leaked into
C_pnl_lst.hpp, whose real +0x158 is an int (0x4B5DD0, 0x4B6330), +0x15C a shape pointer and
+0x160/+0x162 shorts (0x4BBAE0, pnl_txt). Fixing it means moving the body to C_pnl_edit (a rename).

Evidence tool: `./venv/bin/python Scripts/types/fieldaccess.py <0xOFF,..> <class-or-file,..> [--float]` lists every
`[reg+disp]` access at those offsets in the class's functions (index of the whole catalog, cached in
build/types/field_idx.pkl, ~12 s to build). Float = an x87 instruction on the field; a plain mov is no evidence.

## infer.py: layouts from the binary (2026-12-18)

    ./venv/bin/python Scripts/types/infer.py                      # ~5 s; caches build/types/infer_*.pkl
    ./venv/bin/python Scripts/types/infer.py --class C_vt61C524 --off 0x4C,0x50   # one class (local only)

Ground truth instead of the TU views: every real function of the catalog (`entry_kind` start) is decoded
by recursive descent (jump tables followed, also when the table sits past the catalog's end), split into
basic blocks, and run through a forward must-dataflow over registers and esp-relative stack slots
(callee pops from the callee's `ret N`, or the pushes since the last call for indirect calls; prologue
saves excluded). Tracked values: `this`+k (ecx at entry), a field loaded from `this`, the vtable word of
a loaded field, stack addresses, immediates, incoming stack args, and objects fresh from operator new /
malloc / calloc with their constant size (tail-merged allocation sites keep every size). Events per
function: every `[this+k+disp]` access with a kind (x87 float / x87 int / movsx / movzx / lea / load /
store of zero, a constant, a vtable, a global or code address, a this-like pointer or an argument / alu /
compare with 0 / indexed / call-through), accesses through a loaded field (pointee shape), accesses
through incoming args, calls (what ecx and the first 32 stack slots hold) and vtable stores.

Per class (class_map classes plus source classes whose methods collect.py found): members = class_map
methods + extra_methods (weight 1.0 for vtable slots, 0.6 for this-edge clusters), ctors/dtors (store the
class's vtable at this+0), the source's own method placement (0.7, unambiguous claims or the class the
body's TU is named after, never against a vtable-slot assignment), unassigned functions called on this+0
(0.7), and static helpers called with this as a stack argument (0.6). sizeof = a constant
`new`/`malloc`/`calloc` size whose result reaches a ctor of the class as ecx. Bases = a ctor calling
another class's ctor on this+0 before its own vtable store; derived classes' accesses below the base's
sizeof (or at offsets the base itself touches) are base fields, and every class sees its bases' fields.
Field kind by majority of distinct instructions (x87 vs deref vs integer ops); copies and zero stores
don't type a field (`u32?`). Pointer targets: a field loaded and used as `this` for a method of class D;
its pointee accesses are pushed into D (below D's sizeof). printf/scanf format strings type the fields
passed to them (`%f` into this+k = float). Names: collect.py's views mapped >= 0.8.

Outputs: `data/types/inferred.json` (git-ignored), `docs/inferred_layouts.md` (summary + top classes),
`docs/inferred_vs_source.md` (diff against the authoritative headers, flattened through bases, records
and array elements, and against collect.py's merged views; ranked high/medium/low/info). Validation is
built in: the 41 fields fixed by the conflict pass above (38 agree; M401930 is not a class_map class,
C_vt62D238 +0x98/+0x9C are only read through a pointer whose target class is unknown) and the "header
already right" fields (none flagged high). Re-run collect.py first when the headers changed.

Blind spots: see the end of docs/inferred_layouts.md (this only through ecx, one-level pointer typing,
array extents, copies don't type, membership errors propagate, no array-new / in-place sizes, no DAT
names).

## Inference-driven fixes (2026-12-18)

Worked docs/inferred_vs_source.md: the 47 high-severity header type disagreements, then the 29 sizeof
mismatches. Every commit kept [6723/6723], check_calls 0 MATCH mismatches, build_matched OK, no WIP worse.

- Types fixed (int -> float unless noted): C_vt61C524 +0x2C (timer, also C_vt61C9D4), C_vt61CB58 +0x2C/+0x40,
  C_vt61CE24 +0xAC..+0xB4 (also C_vt627428/C_vt627844), C_vt621A28 +0xA8..+0xB4/+0xBC/+0xE4..+0xEC,
  C_vt61DA40 +0xA4 (and +0x0 float -> vptr), C_vt61E328 +0x40, C_vt627844 +0x198, C_vt627428 +0x244,
  C_vt62A544 +0x3C..+0x48, C_vt62B198 +0x18C, C_vt62B0A8 +0x204/+0x208 (plus +0x1D8/+0x1E8, the same
  fscanf's other '%f' targets).
- Header already right (no change): unit +0x44 (C_vt627094 union attribute_amount_held_44 / _bits_44) and
  C_vt627844 +0x1A8 (union regenCarry_1A8 / regenCarryI_1A8): infer.py compares against the int member of
  the union. C_vt61D890-family +0x48 (range_48, 9 classes + C_vt62A1AC now): false positive. The base ctor
  0x411D20 stores 2.0f there and nothing dereferences it; the "thisarg" hit at 0x418C11 is the `__ftol`
  call (ecx still holds a stale +0x48 load).
- sizeof grown (trailing pad, strong tail fields named after the base that declares them): C_vt61C62C,
  C_vt61C800, C_vt61D1D8, C_vt6280B4, C_vt628FE4 0x38 -> 0x40 (+0x38 base-action pointer); C_vt62A0C0,
  C_vt62A1AC, C_vt62A544, C_vt62A628 -> 0x1A0 and C_vt629E10/C_vt629EF4 -> 0x1AC (the 0x535EE0 factory
  allocates a distinct size per class; 0x1A0 = the C_vt61D890 base); C_vt622F54 0x214 -> 0x7E4,
  C_vt62694C -> 0x840, C_vt61F5B8 -> 0x830, C_cluster_5200F0 -> 0x7B0, C_vt62AAE0 0x8 -> 0x25C4,
  C_vt62B450 0x20 -> 0x30. C_vt61D324 0xB0 -> 0xB4: its +0xB0 field_b0 lived in three derived TU views
  and, for the sentinel embedded at C_vt61D328+0xF0, as C_vt61D328's field_1a0 (moved into the class).
- sizeof shrunk (unused tail pads): C_pnl_lst 0x204 -> 0x1CC, C_vt623B20 0x177C -> 0x1778.
- Left, with reasons: C_scr_sed 0xEC8 (real 0xED4): any member added to C_scr_sed.hpp (named pad or
  unnamed bit-fields) makes WIP 0x51A2E0 4 instructions worse (C1 symbol counter), backed off.
  C_pnl_inp 0x204 (real 0x1D8): mixed view, MATCH 0x4B0BA0 (really pnl_btn's) reads +0x202. C_scr_cred
  (real 0x1C4): its ctor 0x4D6930 calls the pnl_txt ctor, so its C_pnl_lst base is wrong. C_vt61C9D4
  (real 0x40): derives from C_vt61C524, which merges the action base (0x40) with the move-to fields.
  C_vt61E328 (0x170), C_vt622368 (0x102C), C_vt62D238 (0x1F4): merged views, MATCH code reads
  derived-class fields through them (field_178/field_1c4, list_102c/stance_16c4/f1bfc, +0x1F4..+0x2A0).
  C_vt62C9CC 0x38: old standalone partial view; the real class C_TribeWorld is already 0x2A8.
  C_cluster_5CFC50 (0xC vector): false positive, 0x469870 calls Sub_5CFC50 on a 0x38-byte node whose
  first member is the vector.
- Counts after (headers): high 47 -> 16 (6 union, 10 range_48 false positives), sizeof 29 -> 9,
  beyond-sizeof 252 -> 178.

Lessons. Int-taking callees still need `*(int*)&field` after a float fix (Move_34, V_10, T4039E0Task,
T408F00Task, Set_08, the int* AddRate/SubRate views); VC6 warning C4244 in the match.py output points at
missed ones. A tail pad dropped from a symbol-counter-sensitive header can be replaced by an enumerator
(`enum { kSizeof = 0x1CC };`) to keep the C1 name count; adding a member can't be hidden that way (unnamed
bit-fields still shift 0x51A2E0). Before growing a class embedded by value, check the embedder's next field:
C_vt61D328's field_1a0 was the embedded C_vt61D324's last field.

## Renames: rename.py (2026-12-18)

    # in a worktree (the main checkout is refused unless TYPES_ALLOW_REPO=1)
    git worktree add -b types-rename build/types_rename main
    for d in refs reference venv game; do ln -sfn $PWD/$d build/types_rename/$d; done
    cd build/types_rename
    PY=../../venv/bin/python; R=Scripts/types/rename.py
    $PY $R --dry member C_pnl_txt bgMode_164 bgMode2_164            # diff only
    $PY $R --commit "msg" move-method C_pnl_inp::HitTest_4B0BA0_4B0BA0 C_pnl_btn \
        --name HitTest_4B0BA0 --tu Source/ui/C_pnl_btn.cpp --add-fields
    $PY $R param 0x421CD0 1 float                                    # int -> float setter
    $PY $R param 0x409FD0 8,9,10 float --then 0x40A220:8,9,10        # and a caller that forwards them
    $PY $R check [--save]                                            # gate a hand edit

Operations (each atomic: every file or none; `--dry` prints the diff):

| op | does |
|---|---|
| `class OLD NEW [--files]` | identifier-token rename in Source/ and the host alias TU (code and macro bodies, not comments/strings; type names have no locations in the AST dump). `--files` also git-mv's `OLD.hpp/.cpp/_views.hpp` and fixes the `#include`s |
| `member CLASS OLD NEW` | field/method: in-class decl, out-of-line definition, redeclarations, overrides in subclasses (`Overrides:` edges), every MemberExpr/DeclRefExpr bound to it (any expression of CLASS or a subclass) |
| `move-method CLASS::Name_ADDR NEWCLASS [--name N] [--tu FILE] [--add-fields] [--keep-count auto]` | drops CLASS's declaration, declares it in NEWCLASS (or reuses NEWCLASS's declaration with the same `_ADDR` suffix), requalifies the definition, rewrites the body's `this` members to NEWCLASS's members at the same offset and type (array members as `arr[i]`; `--add-fields` carves missing ones out of unused pads), and every caller (`(CLASS*)x` -> `(NEWCLASS*)x`, other objects wrapped). `--tu` moves the body (marker + comment block) into FILE after the highest marked address below it, updates `data/function_map.json` `file`; a gate failure there retries with the body in place. Virtual methods are refused (slot layout) |
| `param 0xADDR\|CLASS::M IDX[,IDX] TYPE [--then T:IDX ...] [--force]` | every declaration of the function (name suffix `_ADDR`, or the body under its marker, for ctors; or a class method and its overrides) gets TYPE; in the body `*(OLD*)&f = p` -> `f = p` and `*(TYPE*)&p` -> `p`; at call sites `*(OLD*)&x` -> `x`, `(OLD*)&x` -> `&x` for pointer params, int literals holding float bits -> float literals (`0x3fc00000` -> `1.5f`), other OLD lvalues -> `*(TYPE*)&x`. A TYPE value that used to be converted, or another use of the param in the body, stops it (semantics change) unless `--force`. `--then` applies further targets on top (one gate) |
| `base CLASS NEWBASE` | single inheritance only: CLASS's own fields below sizeof(NEWBASE) must exist in NEWBASE (same offset/type), old-base members used through CLASS or its subclasses must exist in NEWBASE or lie past its sizeof (then they become CLASS fields); uses are renamed to NEWBASE's names |
| `check [--save]` | gate the uncommitted Source/ edits against the saved baseline (for hand edits) |
| `uncast --all [--remap] [--tus A,B] [--exclude X,FILE:LINE,@FILE]` | (batch 9) every pointer cast the expression does not need, any target type; `--remap` also rewrites `((View*)x)->m` onto x's own class (see "Cleanup batch 9") |
| `bofix [--tus] [--exclude]` | (batch 9) `*(T*)((char*)X + N)` -> `X->f` where X's class declares f at +N |

`fold`, `split-base` and `uncast CLASS...` are described under batches 2, 3 and 7. The fold planner is
`Scripts/types/foldplan.py CLASS V1,V2,... [--noop REGEX] [--down ...]` (dry `fold` per view, net pointer casts).

References come from clang's AST (`Scripts/types/clangast.py`), parsed twice per TU (guest flags, and
`-DMATCHED_NATIVE` with host flags, so both sides of `#ifdef MATCHED_NATIVE` are seen) plus the host
alias TU (`Source/host/matched_pe_aliases.cpp`). TUs are pre-filtered by an include-closure index of
files mentioning the name. Every edit is checked against the spelling at its location; a reference
that is not at its spelling (token pasting, a macro argument) stops the op. `data/function_map.json`
and `data/class_map.json` hold binary-derived labels (`C_vt...`, RTTI names), not source names, so a
`class` rename leaves them alone (collect.py then maps the renamed class by its methods, not by name);
only `move-method --tu` touches function_map (`file`).

Gate (built in, `--no-gate` skips; `--no-build-matched` drops the last step): full match.py before
and after, keyed by address (every MATCH still OK, no WIP's flat/blk distance worse, nothing lost: the
renamed symbols are found by their `_ADDR` suffix), check_calls.py (MATCH mismatches not above the
baseline), the native compile of every TU whose include closure has a changed file, and
build_matched.sh (matched TUs, PE alias TU, all-objects link; it regenerates Scripts/matched_*.cpp,
which are not committed). A failure restores every file (and git mv). The after-state is saved in
build/types/rename_baseline.json keyed by a content hash of Source/ + function_map, so the next op on
an unchanged tree skips the baseline run. Cost: ~3 min per op with a baseline, ~2 min without.

Symbol-counter TUs: removing a declaration shifts every C1 number below it (docs/matching.md, 0x556D50).
`--keep-count auto` replaces the dropped declaration with an anonymous enum of (names - 1) enumerators:
names = the method + its named parameters, and the anonymous enum costs one number itself (measured:
WIP 0x51A2E0 91 -> 95 instructions without it, 91 with `auto`, 95 with one enumerator more).

Applied on branch `types-rename` (17 commits on top of main, each gated: [6723/6723], check_calls 0 MATCH
mismatches, build_matched 389/389 TUs, PE alias TU and all-objects link OK, function stubs 2696 -> 2696,
no WIP worse):

- 0x4B0BA0 -> `C_pnl_btn::HitTest_4B0BA0` (move-method --tu --add-fields; +0x19C int carved from a pad),
  then C_pnl_inp sizeof 0x204 -> 0x1D8 (its +0x202 field was pnl_btn's).
- 0x4B3760 -> `C_pnl_edit::SetDisplay_4B3760` (move-method --tu --keep-count auto: the dropped
  declaration made WIP 0x51A2E0 4 instructions worse), then C_pnl_lst +0x158 int, +0x15C
  `T51E7F0Entry* bgShape_15c`, +0x160/+0x162 short (pnl_txt's names; 0x4BBAE0 uses them instead of raw
  offsets; an enum keeps the name count).
- int -> float parameters (param, `--then` for forwarding callers): Set9CC_421CD0, Set108C_421CE0
  (bit-pattern ints became 1.0f/1.5f/2.0f), Init_409FD0 8..10 + Init_40A220 / Init_40B540, Init_4039E0,
  Init_408F00 + the C_vt61E328 task views (T4039E0Task, T408F00Task, Move_34) + M_436900 / M_4369F0,
  Init_4073F0 + N4073F0 / T4073F0Task + AttackPoint_436370, T_407460 + N407460, T_401170 a7 + the
  T401170 view a6, T6288B8Attack (0x401170 view in WIP 0x543560), the AddRate/SubRate views (float*),
  C_vt61DA40_UpdTgt::Set_08 (slot +0x08 is 0x41A890 `Update(float dt, float speed)`), U61C524::V_17C,
  C_vt62A544::V_10. All MATCH bytes unchanged: VC6 passes a float lvalue with the same push.
- C_scr_cred : C_pnl_txt (was C_pnl_lst); sizeof 0x1C4. Needed C_pnl_txt's GetLineText_11C and
  MeasureRow_4BCBC0 declarations fixed to the real signatures first (`base` now refuses a method whose
  signature differs between the old and the new base).
- Left: M_424A60 stays int (its body writes the raw 4 bytes to the record file, no x87); the T401170
  view's param 7 (the argument spells through a `#define G` macro, which the AST tool does not rewrite);
  C_vt61C9D4's base (needs C_vt61C524 split into the 0x40-byte action base C_vt61D2C0, which has no
  layout yet, and the move-to class: case-5 work); the merged headers C_vt61E328 / C_vt622368 /
  C_vt62D238 (not attempted); `T4A4CE0Edit` (the 0x4A4CE0 view of C_pnl_edit, in a MATCH signature, still
  binds SetDisplay_4B3760 to a stub). Source/app/C_vt61CE24.cpp was not touched (uncommitted edits in
  the main checkout).

infer.py fix (same day): a call to a C-linkage CRT function (crt_ident symbol without '?') no longer
counts a field load still in ecx as `this` (`fld [f]; call __ftol` after `mov ecx,[this+0x48]`): the 10
range_48 ptr-vs-float false positives are gone, ptr-vs-int 738 -> 678.

## Cleanup batches (2026-12-18, branch types-clean1)

    ./venv/bin/python Scripts/types/measure.py [--top 30] [--json F]        # metrics below
    ./venv/bin/python Scripts/types/gen_headers.py --rank --top 40          # WIP ranking
    TYPES_ALLOW_REPO=1 ./venv/bin/python Scripts/types/gen_headers.py --top 30 --gate --json build/types/gen.json

`measure.py`: views / unmapped views / byte-offset casts (collect.py), pointer casts and `*(int*)&`
(token scan of Source/ minus lifted/ and host/), header disagreements by severity (infer.py), and per
WIP-touched class the bytes the binary accesses (infer.py fields, any confidence) that the class's
definition declares with a non-pad field. WIP-touched = function_map state wip; a class counts a WIP
when the WIP is its method or the WIP body names the class or a view mapped to it (>= 0.6).

`gen_headers.py`: turns every infer.py field with confidence >= 0.8 and a C type (float/double;
char/short/int, unsigned when movzx; a pointer to the inferred target class when that class has an
authoritative header, else `void*`; vptr / code addresses / untyped copies left out) into a candidate
"view" with confidence 1.0 in a copy of layouts.json, then runs fill_headers.py on the ranked classes'
headers with it (pads nothing uses, alignment gaps; clang layout verify; native + full match.py +
check_calls gate with per-header back-off). Names: the views' name at that offset when one has the
same kind, else `f_<off>`. It does not grow headers, retype existing fields or generate new headers.

Hierarchy work (hand edits gated with `rename.py check`, which adds build_matched):

- C_vt61C524 split: the action base C_vt61D2C0 (vtable 0x61D2C0, 0x40 bytes) now holds the slot
  declarations, +0x04..+0x3D and the 0x409560..0x409E40 bodies; C_vt61C524 (move-to, 0x68) derives from
  it and redeclares the four slots it overrides (+0x1C/+0x28/+0x54/+0x5C); C_vt61C9D4 : C_vt61D2C0.
  Virtual slots of the base keep the names of the bodies the source has (Update_401930 is the +0x28
  slot name). Native stubs 2696 -> 2713: the new polymorphic base's unnamed slots in its native vtable.
- C_vt62D238 (base world) ends at +0x1F4 (allocation 0x41F590); its +0x1F4..+0x2A0 fields moved to
  C_TribeWorld. g_6645c4->world_41C stays typed as the RGE base world; the 25 reads of tribe fields
  through it (9 TUs) cast to C_TribeWorld*.
- The old standalone 0x38-byte `C_vt62C9CC` view is gone: its base-world bodies (0x5E68D0, 0x5E4380,
  0x5E3BE0) are C_vt62D238 methods, 0x5C8770/0x5CF950/0x5CF980 C_TribeWorld methods. collect.py then
  maps 0x62C9CC to no authoritative header (the definition is named C_TribeWorld) and migrate.py
  generated a duplicate `types/sim/C_vt62C9CC.h`; reverted, and migrate.py now refuses a generated
  header for a class with a >= 0.9 shared-header definition under another name. measure.py reports
  C_vt62C9CC as 0 declared for the same reason (C_TribeWorld declares 479/479 accessed bytes).
- C_scr_sed.cpp: the C1 symbol counter of WIP 0x51A2E0 (91 instructions) moved with both world edits;
  an anonymous enum right above it restores it (`kSymPad51A2E0_0..5`; 6 enumerators after the second
  edit, 1 after the first; other counts give 95).

Batches (fill + migrate --all, each gated; [6723/6723], check_calls 0, build_matched 389/389):

| batch | classes (WIP rank) | headers filled / fields | migrate | backed off |
|---|---|---|---|---|
| 1 | top 30 with a header | 8 / 64: C_vt62C1E0 21, C_vt62B5A0 16, C_scr_game 11, C_view 8, C_scr_sed 4, C_pnl_btn 2, C_TribeTechHelpScreen 1, C_vt629C5C 1 | 3 TUs, 25 byte-offset casts (23 in C_vt62C1E0.cpp) | - |
| 2 | top 80 with a header | 9 / 60: C_vt62D080 18, C_vt6258F8 13, C_tpnl_btn 9, C_vt622368 6, C_TribePopUpHelp 5, C_pnl_lst 5, C_vt6256F8 2, C_vt61F084 1, C_vt6288B8 1 | 1 view (reverted, above) | C_vt622060.hpp (MATCH 0x501120 breaks: symbol counter), C_TRIBE_Screen_Options.hpp (WIP 0x4F1440 116 -> 120) |

Stopped after batch 2: the planner's remaining candidates are mostly "bytes taken by an existing field"
(164 in batch 1: an existing field the binary uses with another size/kind, or an array), "beyond sizeof"
(derived-class fields merged into a base by infer.py membership, e.g. C_vt61CE24 36, C_vt621F6C 17) and
offsets only weak views support; migrate found 1 view and 0 casts in batch 2.

Numbers (before -> after the branch):

| | before | after |
|---|---|---|
| views / unmapped | 5680 / 3009 | 5678 / 3016 |
| byte-offset casts (collect.py) | 1592 | 1567 |
| pointer casts (token scan) | 17297 | 17268 |
| `*(int*)&` | 114 | 114 |
| header disagreements high / medium / low / info | 6 / 215 / 803 / 1765 | 6 / 155 / 806 / 1650 |
| of these: beyond-sizeof / sizeof | 175 / 7 | 117 / 4 |
| typed bytes of the top-30 WIP classes (declared / accessed) | 10443 / 12951 | 10629 / 12951 |

Per class (declared / accessed bytes): C_vt62B5A0 377 -> 437 / 606, C_scr_game 760 -> 804 / 1162,
C_vt62C1E0 569 -> 602 / 801, C_view 503 -> 535 / 735, C_scr_sed 1795 -> 1811 / 1864, C_vt62D238 305/305
with the header now 0x1F4 (was 0x2A4).

Needs a decision / left:

- The unit class: collect.py maps 67 unit views (U61C524, T402AF0Unit, Unit55FA40, ... in every action
  TU) to the class_map cluster C_cluster_436BE0 (0.5-0.6, cluster/cast evidence), not to C_vt61CE24.
  They are polymorphic views with their own slot lists; folding them into C_vt61CE24 needs the unit's
  canonical vtable (slot names merged over 290 members) and is the biggest remaining readability lever.
- The 31 other action classes (C_vt61C62C, C_vt6288B8, ...) still declare the base-action slots and
  fields themselves (with their own unit-pointer view types) instead of deriving from C_vt61D2C0:
  rebasing them needs one slot naming and the unit type above.
- C_vt61E328 (real 0x170): its +0x178 / +0x1C4 are read in 0x4355E0 / 0x435AD0 for objects of master
  type 60 (projectile, C_vt621518 `target_178`) and 80 (building, C_vt627428 +0x1C4). C_vt627428 declares
  +0x1C4 as `int field_1c4` but the binary dereferences it (infer.py polymorphic*, 0x435AD0 reads x/y
  through it): retype it, then cast in the two bodies. Also C_vt621518 / C_vt627844 don't derive from
  C_vt61E328 in the source.
- C_vt622368 (player, real 0x102C, header 0x1C00): MATCH code reads list_102c / stance_16c4 / f1bfc
  through it; needs the tribe player class (not attempted).
- C_scr_sed 0xEC8 (real 0xED4), C_vt622060.hpp and C_TRIBE_Screen_Options.hpp fills: symbol-counter TUs
  (0x51A2E0, 0x501120, 0x4F1440); an enum pad per affected body would let them in.

## Cleanup batch 2: the unit class and the action hierarchy (2026-12-18, branch types-clean2)

### Mapping: unit views belong to the unit hierarchy

collect.py used to file the unit views (`U61C524`, `T402AF0Unit`, `Unit55FA40`, ... in every action TU)
under the this-edge cluster C_cluster_436BE0 (0.5-0.6): class_map put `C_vt627094::Dist_52B460` there. New
evidence, `unit_family_evidence()` in collect.py:

- vtable: clang's own vftable of the view (`clangast.vtables`, `-fdump-vtable-layouts`; exact slot
  indices also for slots declared through macros, which the AST method list missed) is longer than any
  vtable outside the hierarchy (101 slots, C_vt62B750/C_vt62B5A0): 0.85;
- methods: the view declares a non-virtual `_ADDR` method a hierarchy class declares (the 0x52xxxx
  static-object helpers): 0.8, and the level is at least that class;
- shape: pointers at +0x08 (named master/type/proto/...) and +0x0C (owner/player), floats at two of
  +0x38/+0x3C/+0x40: 0.7.

Level: C_vt627094 when the view fits in the static object (<= 186 slots, fields < 0xA4), else C_vt61CE24 (the
unit class: every actor and most targets of an action are action objects); deeper only when the view declares
a deeper class's own method. Slots or fields past the level are a derived class's (the move-to actor view
reads a building's +0x1C4 annex host): `fold` reaches them through a downcast. Two guards: no pointee
propagation from a unit's +0x08/+0x0C to a unit class (a master/owner is no unit), and the shape rule needs
the names (TObNode, a node holding `unit_8`, had the shape). A header view keeps the longest clang vftable seen
over its includers (C_scr_game.hpp's VS4 macros). C_cluster_436BE0 has no views left.

### The slot table: docs/unit_vtable.md (Scripts/types/vslots.py)

`vslots.py` reads the binary vtables of the ten hierarchy classes, the views' clang vftables (layouts.json) and
the symbol of every MATCH/WIP body (a full match.py log), and writes per slot index: the entry of every class,
the introducing class, the implementations' names, the header's declaration, the names the views use, and the
canonical name (the brief's rule: the introducing implementation's MATCH/WIP name unless it is a shared stub or
generic, else the shallowest descriptive override, else the header's descriptive name, else `Slot_<OFF>`). A
second table lists the slots whose canonical declaration and the views' declarations disagree in kind (arity,
int vs float, int vs pointer, return): those are the decisions folds need.

`vslots.py --apply` declares what no source class declared and gives signatures to the signature-less
dispatch slots, from the implementation's own declaration (record pointers a header can't see become
`void*`, hierarchy pointers the class itself): slots 0x330..0x378 in C_vt627844 (combat 0x61E328 and creatable
0x627844 levels), 0x37C..0x384 in C_vt627428, the `slot_NNN` placeholders of C_vt627094 (named by the rule, or
`Slot_<OFF>` where the canonical name is a non-virtual override body in the chain: an override with the slot's
name would turn that body virtual), and `void ()` dispatch names (Draw_0C, SetHp_50, Damage_78 ...) that now
carry the base implementation's parameters. Names the rule would change on already declared slots (115 slots,
mostly named after the unit-level override, e.g. `Reinit_407E50` for 0x526B00 `Reinit_526B00`) are listed,
not renamed: renaming one turns the derived override declaration into a new virtual unless the override is
split into a non-virtual `_ADDR` body first (see "Left").

### rename.py fold: polymorphic views onto the canonical class

    $PY Scripts/types/rename.py [--dry] fold CLASS VIEW [VIEW...] [--down D1,D2]

Every member of VIEW that some TU uses maps to CLASS's member: fields by offset with the same type (a pointer
whose pointee is another view keeps the view type through a cast at the use; a derived-class pointer is read
as the view's pointee type without one), virtual slots by vftable index (clang dumps of the TU and of a probe
TU deriving from CLASS and its chain) with a compatible signature (same arity; float/int/pointer kinds agree;
same-size or narrowing integers; derived-to-base pointers; `void*` parameters), non-virtual methods by the
`_ADDR` suffix (a pointer return of another view type keeps it through a cast of the call). Members past CLASS
resolve in the derived chain (C_vt627844, C_vt627428): `((C_vt627428*)u)->field_1c4`, or the view's own
`(VIEW*)x` cast becomes `(C_vt627428*)x`. The definition becomes `#include` of CLASS's header, every token
VIEW -> CLASS (signatures too: the mangled names change, match.py keys functions by `_ADDR`; `struct VIEW`
-> `class CLASS`), and a file that needs a downcast includes the derived header. Refused: views with bases,
ctors/dtors, bodies, static members, uses through macros, values/sizeof/arithmetic when sizeof differs, a
written field that would need a cast. Gate: the rename.py gate.

migrate.py was not extended: the unit views are nearly all in signatures and in headers shared by many TUs
(C_vt61C524.hpp: 25), which migrate's per-TU model refuses by design; fold is the global variant.

### Results (branch types-clean2, 38 commits on 788cd63d; every Source commit gated)

- Folds: 49 views in 33 gated `fold` ops (one view or one defining file per op): 33 onto C_vt627094, 9 onto
  C_vt61CE24 (T6288B8Unit, T543ED0Unit's neighbours SObj98, U403740/U_402110, V52D2E0/Vt52F210, T585C50Unit,
  C_vt61D5A8_Obj), 5 helper "call" views onto C_vt627844, 2 onto C_vt627428. 963 member uses now name the
  canonical members/slots; 172 pointee casts (views of the master/owner/AI records, which keep their own types)
  and 9 downcasts (+0x1C4 annex host through C_vt627428) were added; `uncast` then dropped 7 no-op casts.
  Driver: `foldplan` (dry run of every unit-family view) then folds whose pointee casts are at most a third of
  their member uses (26 views skipped by that rule, e.g. T628B7CUnit 32 casts / 86 uses).
- Gate refusals (restored, not folded): M6213Zone (MATCH 0x4829F0), TArrUnitRef/TArrZoneRef (0x49A6F0,
  0x49A920, 0x49AAD0), U4093F0 (0x4093F0), TWorldSlotObj (WIP 0x51A2E0 91 -> 95, C1 counter). Including the
  canonical header changes codegen of neighbours there (per-TU VC6 state); each needs a look, not a tool fix.
- Slot declarations (`vslots.py --apply`, one gate with `uncast`): 22 slots declared (0x330..0x384), 29
  `slot_NNN` placeholders named/typed, 15 signature-less dispatch slots typed. C_scr_sed.cpp's SymPad enum for
  WIP 0x51A2E0 went 6 -> 11 enumerators (0 or 11 give 91; 1..10 give 95).
- Not done: the 31 action classes are not rebased (see Left); no unit-view retype outside the folded views.

Numbers (before = 788cd63d measured with this branch's collect/measure; the old collect.py mapping had 3014
unmapped views and filed the unit views under C_cluster_436BE0):

| | before | after |
|---|---|---|
| views / unmapped | 5678 / 2859 | 5630 / 2768 |
| unit-hierarchy views left (polymorphic) | 237 (138) | 189 (117) |
| byte-offset casts (collect.py) | 1567 | 1572 |
| pointer casts (token scan) | 17269 | 17423 |
| `*(int*)&` | 114 | 114 |
| header disagreements high / medium / low / info | 6 / 155 / 805 / 1650 | 6 / 155 / 805 / 1650 |
| unit slots declared under the canonical name / missing | 89 / 22 | 118 / 0 |
| action classes deriving from C_vt61D2C0 | 2 / 33 | 2 / 33 |
| typed bytes C_vt61CE24 / C_vt627094 / C_vt627428 | 267/272, 122/131, 463/490 | unchanged |

### Left, and what needs a decision

- 189 unit views. `rename.py --dry fold` names the blocker per view; by kind: (1) slot signatures that the
  canonical declaration and the views disagree on (32 slots, second table of docs/unit_vtable.md: int vs float
  in Path_48D820/OrderTask_408060/SetLocation_48CF00 arguments, int vs pointer in ChangeOwner_408960/
  SetType_408010/ActionTarget_408A90's return, Turn_48CC70 (C_vt61CE24*, float, float) vs views'
  (X*, int, int) ...): decide from the binary which side is right, fix the declaration (with `rename.py param`
  for the int<->float ones), then fold; (2) pointee-heavy views (the master record hierarchy S4781E0 ->
  C_vt620D6C -> C_vt621110 -> C_vt620C7C, the player class and the AI record are still views: folding them
  first removes most of the 172 casts and unlocks the 26 skipped views); (3) the actor view U61C524
  (C_vt61C524.hpp, 25 TUs): V_17C (float vs M_407C30's ints: batch 1 proved float), V_CC/V_D0 (pointer vs
  AddWorker_CC/Dec_41A410 ints), Zone_52BDB0 (int vs Sound_52BDB0's char), field_20 (int vs inside_obj_20
  pointer), M_435830 (a C_vt61E328 method no chain class declares), and U401000 derives from it.
- Canonical slot names (108 "rename" rows): the rule names most slots after the introducing implementation
  (`Reinit_526B00`, `Draw_5276E0`), while the headers use the unit-level override's name or a dispatch name.
  Renaming needs the override split first: today C_vt61CE24 redeclares `virtual Reinit_407E50` with the body's
  name; after a base rename that declaration would become a new slot. The split = make the override
  declaration non-virtual (its `_ADDR` name stays), rename virtual-dispatch uses to the base name, keep
  qualified calls. Where the base body is a non-virtual method of the same class with the slot's signature the
  two declarations merge, and unqualified direct calls of the body become virtual (they must be qualified).
- Part 2 (actions onto C_vt61D2C0): blocked on the base's own field types. 30 action definitions disagree
  with C_vt61D2C0 at the same offsets: +0x04 short (28) vs unsigned short, +0x10 object pointer (24; infer.py
  ptr 0.89) vs `int target_10`, +0x30 pointer (9; infer.py ptr) vs int, +0x38 pointer (6) vs int, +0x34 view
  lists vs C_vt61CAB4*, +0x08 the actor views vs U61C524*; slot +0x54 takes an object pointer in the views,
  `int` in the base (SetTarget_402960), +0x5C int vs unsigned char. Order: retype the base fields (+0x10/+0x14
  C_vt627094*, +0x30/+0x38 pointers, +0x54/+0x58 params) with casts in the base bodies, fold U61C524 (actor)
  into C_vt61CE24, then fold the TActView base view (15 classes derive from it) into C_vt61D2C0 and rebase the
  16 standalone classes with `rename.py base` (needs an extension for a class that has no base yet: its own
  slot list must map onto the base's by index).
- C_vt61E328's split (combat level 0x170 vs the derived +0x178/+0x1C4 reads): not attempted; the combat
  level still lives in C_vt627844 in the source chain (0x138..0x16F), C_vt61E328.hpp stays a standalone view.
- collect.py still maps 58 player/owner views to C_vt61CE24 through `methods (cluster/inherited only)` (a
  tiny getter shared by both classes, e.g. 0x48F970); they are excluded from the unit counts above.

## Cleanup batch 3: action base types, unit slot signatures, action rebase (2026-12-19, branch types-clean3)

Every Source commit gated (rename.py check: full match.py [6723/6723], no WIP worse, check_calls 0 MATCH
mismatches, native compile of the changed TUs and their includers, build_matched 389/389).

### C_vt61D2C0 (action base) fields and slots, from the binary

- +0x04 `short` (0x4060B0 compares slot +0x18 0x409A00's result with `movsx`); GetActionType_409A00 returns short.
- +0x10 `C_vt627094* target_10`: saved as its +0x04 id (0x4098D0), relinked through 0x529B40; any object can
  be a target (trees and mines are static objects). +0x14 follows the actor view (C_vt61CE24*, below).
- +0x30 `TMasterActEntry* task_30`: 0x409660 loads `actor->master_08->actions_F8->items[idx]`; saved as its +0x02 id.
- +0x34 stays `C_vt61CAB4*` (0x409810 news it, ctor 0x405790 stores vtable 0x61CAB4: RGE_Action_List).
- +0x38 `TWorldSprite* sprite_38` (was `int field_38`): 0x529B60 indexes the world's +0x44 sprite table; saved
  as its +0x72 id; C_vt61CD2C stores the master's +0x18/+0xC8 sprites there.
- slot +0x54 takes `C_vt627094*` (the base body 0x409AD0 reads +0x04 and calls slots +0xCC/+0xD0 on it);
  +0x5C stays `unsigned char` (base body 0x54ADD0 stores the byte, 0x4015F0 masks it with 0xFF); +0x30/+0x34
  are `int (C_vt627094*, float, float, float)` (base 0x5C6880: `xor eax,eax; ret 0x10`).

### Unit slot signatures (docs/unit_vtable.md, 32 -> 22 disagreements)

Decided from the bodies: +0x1BC Path_48D820 a2 / +0x1C0 Path_48D790 a4 float (forwarded as the pathfinder
0x4A7900's `float range`); +0x2F0 Turn_48CC70 x/y float (0x48CBC0 flds them); +0xD8 ActionTarget_408A90 returns
`C_vt627094*` (the current action's slot +0x4C); +0x4C ChangeOwner_408960 `T627094Owner*` (0x52A460 reads +0x74);
+0x5C SetType_408010 `T627094Unit*`; +0xCC/+0xD0 take the worker object (0x435A10 dereferences it); +0x17C
`(float, float, float, float, int, int)` (AttackPoint_436370); +0x228 four floats (0x531F60); +0x88 Set_52B330 b
float (attribute_amount_held_44); +0x334/+0x338 take object pointers (0x402850 passes the actor and target,
0x434FB0 dereferences). The views' side (int for float/pointer) was fixed with `rename.py param` on the view
slots: +0xA0/+0x308 a4, +0x38 z, +0x2F0 x/y, +0x88 b. The 22 left are mostly views typing a slot their own
way (Vector3 by value vs three floats, point records by value, unrelated record pointers) or one view each.

### Folds and the action rebase

- U61C524 (the action actor view, C_vt61C524.hpp) -> C_vt61CE24 after its disagreements: V_17C float, V_334/
  V_338 pointers, Zone_52BDB0 returns char (`(unsigned char)` instead of `& 0xff`), field_20 the inside_obj_20
  pointer, M_435830 declared in C_vt627844 like M_435AD0 (combat level), U401000 no longer derives from it.
- TActUnit (sim/TActionView.hpp) and U628280 -> C_vt61CE24; TActView -> C_vt61D2C0: the 15 classes deriving from
  it (and C_vt6286E8's 0x5426A0 view) now derive from the action base.
- The 16 standalone action classes: `rename.py split-base CLASS` moves their slots 0..23 and fields below
  +0x40 into `CLASS_Base`, then `fold C_vt61D2C0 CLASS_Base` rebases them. 8 needed `--slot-bodies` (the
  override split: a slot the class defines itself, e.g. C_vt61C71C::SetState_402F50 at +0x5C, stays a plain
  `_ADDR` method; its virtual calls name the base slot). Field fixes on the way: +0x30 `TMasterActEntry*` in
  TActView/C_vt628368/C_vt628528 (ctor stores cast their int argument), C_vt61CB58 +0x0C and C_vt61CD2C
  +0x3C/+0x3D unsigned char, C_vt61CD2C +0x38 sprite. Action classes on C_vt61D2C0: 2/33 -> 33/33.
- 26 more unit views folded (8 after the slot fixes, 18 after the rebase made their casts no-ops). Backed off:
  T53ECA0Obj (WIP 0x53ECA0 47/1 -> 50/3), C_vt621A28_VT (member the class lacks); skipped by the batch-2 rule
  (pointee casts > 1/3 of the uses): U403FC0, T628B7CUnit, TlUnit62B214, T53FE60Obj, T54B2B0Obj, ...

### Tooling (Scripts/types/rename.py, collect.py)

- `fold` rebases classes deriving from the folded view (same sizeof; a derived slot overriding a view slot
  by name is refused), knows the authoritative classes' bases outside its probe (derived-to-base params),
  skips the pointee cast for `field->m` when m is declared by the canonical pointee class or its bases,
  accepts null stores and reinterpreted `&field`, casts the right-hand side of a store into a cast field, and
  casts the arguments of slots the view types as another view's pointer (or int).
- `split-base CLASS [--bytes 0x40 --slots 24] [--slot-bodies] [--name N]`: whole definition lines move (a line
  mixing both parts fails; macro-declared slots are placed at their expansion lines); the class layout and
  vftable signatures are verified unchanged. `--slot-bodies` renames the class's unqualified calls of the
  moved bodies through the AST (a regex version renamed an unrelated view method once).
- collect.py: an inherited accessor slot (call-free, <= 8 bytes, several classes' vtables: 0x48F970
  `mov eax,[ecx+4]; ret`, folded by the linker) is no class evidence: the player/owner views mapped to
  C_vt61CE24 at 0.6 through it 63 -> 7 (no header-disagreement change).

### Numbers (before = main 829ed8bf, same scripts)

| | before | after |
|---|---|---|
| views / unmapped | 5630 / 2768 | 5600 / 2770 |
| unit-hierarchy views left (polymorphic) | 189 (117) | 161 (93) |
| action classes deriving from C_vt61D2C0 | 2 / 33 | 33 / 33 |
| unit slot signature disagreements (unit_vtable.md) | 32 | 22 |
| byte-offset casts (collect.py) | 1572 | 1572 |
| pointer casts (token scan) | 17423 | 18227 |
| `*(int*)&` | 114 | 114 |
| header disagreements high / medium / low / info | 6 / 155 / 805 / 1650 | 6 / 155 / 757 / 1564 |
| native function stubs (build_matched) | 2690 | 2674 |

Pointer casts went up by ~800: the rebased action bodies keep their TU-local unit views
(`((T546CC0Obj*)actor_08)->...`) and the master/owner/task views through pointee casts where the canonical
member has the canonical type (`((C_vt61CE24*)target_10)` where the base's target is a C_vt627094). They mark
exactly the views still to fold; folding the master record hierarchy and the player class removes most.

### Left, and what needs a decision

- The 22 slot disagreements left (docs/unit_vtable.md); several are now one view typing the slot the old way
  (+0x5C int, +0x1BC int, +0xD8 int return): `rename.py param` on the view, then fold.
- Unit views left 161: by blocker, the pointee-heavy ones (master record S4781E0 -> C_vt620D6C -> C_vt621110 ->
  C_vt620C7C, the player C_vt622368, the AI record) dominate; fold those classes' views first, then U403FC0,
  T628B7CUnit, TlUnit62B214, T53FE60Obj, T54B2B0Obj, CC40Obj fall under the 1/3 rule.
- The task record: TMasterActEntry (ui/C_vt620C7C.hpp) is a 8-byte partial; the action TUs read it through
  T53DAC0Type / T548870Type / T542B80Type ... views (range_24, task_34/38, ping_44, rate_1c). One RGE task
  layout (genie Task: type +0, id +2, is_default +4, action type +6, ...) would fold them.
- Target type: C_vt61D2C0 +0x10 is `C_vt627094*` (binary: any object), +0x14 and Target_409E20/
  Target2_409E40 return `C_vt61CE24*` (the actor view's fold): decide whether +0x14 (the "work target",
  relinked like +0x10) is also any object.
- Override names: the 8 `--slot-bodies` classes keep their slot bodies as plain methods; the canonical slot
  renames (108 rows in unit_vtable.md) need the same split on the unit hierarchy.
- C_vt61E328 split (combat level 0x170) and the player/owner views' real class (now unmapped or synthetic
  `Ow403250`): not attempted.

## Cleanup batch 4: task record, master chain, player class, action target +0x14 (2026-12-19, branch types-clean4)

Every Source commit gated (rename.py check / fold gate: full match.py [6723/6723], no WIP worse, check_calls 0
MATCH mismatches, native compile of the changed TUs and their includers, build_matched 389/389).

### The task record: S589AF0 (RGE task, 0x4C)

- Canonical class: `sim/S589AF0.hpp` (ctor 0x589AF0, loaders 0x589B70/0x589D90, save 0x589F20; 0x58A350 news
  0x4C). +0x34..+0x40 are `TWorldSprite*` and +0x44/+0x48 `C_cluster_51FB60*` (was `void*`): 0x589B70 resolves
  them through the sprite and sound tables, 0x589F20 saves them as their +0x72 / +0x0C ids.
- `TMasterActEntry` (the 8-byte partial of the master's +0xF8 list entry) is gone: the list items and
  C_vt61D2C0::task_30 are `S589AF0*`.
- Folded 27 task views (T6288B8Type, T628FE4Task, T5415A0Type, T53DAC0Type, T541250Type, T548870Type, T542B80Type,
  T53FB30Type, T54B2B0Type, T543ED0Type, D403FC0, D61C71C, T402AF0Target, T6280B4Owner, T61C800Target, V406300Obj,
  T548BC0Type, T542E00Type, T53E1C0Type, T4093F0, T406330Node, O408F90, Id02_4098D0, T4053A0Node, D403250,
  E407A00, T628D40Target). Before the fold, from the binary: +0x24 is the float work range (D403FC0 read it with
  4 `*(float*)&`; the 0x4073F0 ctor view T402AF0Move takes `float range` like N4073F0), +0x28 char, +0x14 short.
- 11 sound views that only declared Play_51FF10 folded onto C_cluster_51FB60 first, so the task's sound fields
  need no casts. Left: `E_409BD0` (inline `Match` body), `T51FF10` in sim/C_vt627094.hpp (folding it breaks
  MATCH 0x556D50 and WIP 0x51A2E0 through the include; the master's GPTR(void) sounds go through it).
- Sprite reads the views typed as int keep `((int)task->moveGfx_34)`: SetGraphic_52A380, the move-action ctors and
  SetTask_40 take an int sprite. Retyping that API (and unifying `TWorldSprite` with the real sprite class
  `C_cluster_525610`, 0x78 bytes, +0x72 id) is the next step for those casts.

### The master record chain

- One type-10 class: `S4781E0` renamed to `C_vt621200` (`ui/C_vt621200.hpp`, the class_map name, like the rest of
  the chain) and the generated pad/vslot duplicate `types/ui/C_vt621200.h` deleted (its 3 users include the real
  header). The chain C_vt621200 (10, 0xC4) -> C_vt620D6C (20) -> C_vt621110 (30) -> C_vt620C7C (40, 0x11C) ->
  C_vt620E50 (50, 0x16C) -> C_vt62B198 (70, 0x1B8) -> C_vt62B0A8 (80, 0x214) already had headers; the masters are
  not polymorphic in the source (explicit `vtbl` field), so `fold` maps the views by offset only.
- Level per view = the deepest field it reads (the views are the pointees of the unit views' +0x08). Folded 78:
  51 onto C_vt621200 (incl. `T627094Unit`, so C_vt627094::master_08 is now a `C_vt621200*`, and TObType), 12 onto
  C_vt620C7C, 3 onto C_vt620E50, 2 onto C_vt62B198, 10 onto C_vt62B0A8. Action code that reads deeper
  levels does it through `((C_vt620C7C*)u->master_08)` etc.: these are real downcasts.
- Byte signedness from the binary: the unit code reads C_vt621200 +0x30/+0x6D/+0x70/+0x90[3]/+0x94..+0x98/+0xA0/
  +0xA1/+0xA2/+0xB1..+0xB3/+0xB5, C_vt620E50 +0x13C and C_vt62B0A8 +0x200/+0x20E[6] with movzx; they are
  `unsigned char` now (every MATCH unchanged; the raw byte load/save calls cast to `char*`).
- Left (12): Kind52F480, T53DAC0Master, SGSelMaster, T621518Master (polymorphic views of a non-polymorphic class),
  M401930 (defined twice), TCfg405B70 (+0x158 int vs float min_range: the view's body passes it on as int),
  T435AD0Type (use through a macro), CC40Master (+0x16C byte vs the Ent6[3] cost table), E5E2Kind (calls 0x40A430,
  which no master class declares), T62AAE0XType (+0x200 char vs the movzx evidence elsewhere), TB5Proto (inline
  body), SObjType98 (+0x53 char vs unsigned).

### The player class

- C_vt622368 (RGE_Player, header 0x1C00 incl. the tribe fields) is the fold target; C_vt62B5A0 (TRIBE_Player)
  stays a separate, standalone class (no base) for now.
- Folded 44 data-only owner views (the unit views' +0x0C: P405710, T407650Player, ..., S412C30Player, T53F670Player,
  Info62A1AC). C_vt622368 declares the linker-folded `+0x04` getter `Get_48F970` (the views' F_/IsHuman_/Active_
  48F970). +0xA2 stays `char`: MATCH 0x4AACE0 needs the signed load (Owner568DA0's unsigned view only compares).
- collect.py no longer maps any player/owner view to the unit class (the batch-3 accessor rule plus these folds).
- Left: 33 polymorphic player views (P401930, Ow403250, T627094Owner, T628B7CPlayer, ...): C_vt622368 has no
  virtual slots in the source (`int vt_00`), so `fold` cannot map their slot calls. Needs the player slot table
  (vtable 0x622368, as docs/unit_vtable.md does for units) and the vptr field replaced by declared virtuals. Data
  views left: ViewWorld (layouts.json out of date for one member), T6205D0Player (+0x158 civ pointer vs
  `int field_158`: one record, two views), O5AADPlr (Select_4AD860 param type), T52CF70Own (+0x94 pointer in a
  pad), T53Plr / T62A544Owner (tribe fields past 0x102C: +0x1068, +0x16C5), S622368Owner (inside the header).

### Action target +0x14

C_vt61D2C0::target2_14 is `C_vt627094*` (any object), like +0x10: the base code 0x409B50 reads only its +0x04 id
and calls slots +0xCC (AddWorker_52B400) / +0xD0 (Tick_52B420), both introduced by C_vt627094 (static object);
it is relinked like +0x10 (0x529B40), and the callers store drop sites / resources from the generic object
search 0x49A6F0. Target_409E20 / Target2_409E40 (world lookup by id) return `C_vt627094*`; SetTarget2_409B50 takes
one; the 0x407460 move-to-object views (T547980Move, T5415A0Move, T53E9B0Move, T6288B8MoveObj) take a
`C_vt627094*` target. C_vt628FE4.cpp includes app/C_vt61CE24.hpp natively too (derived-to-base conversion).

### Unit views (batch 3's cast-heavy list)

T628B7CUnit, T54B2B0Obj, T53FE60Obj folded onto C_vt61CE24, then `uncast C_vt61CE24 C_vt627094` (160 no-op casts;
the folds' `((C_vt61CE24*)actor_08)` are mostly the old view casts renamed). Backed off: U403FC0 (WIP 0x404850
190 -> 192, a real codegen change, not the C1 counter: a 0..56 enum scan does not move it), TlUnit62B214 (its
casts are the polymorphic player view TlPlayer62B214, 48 of 101 uses), CC40Obj (calls 0x487E90, a missile method
C_vt61CE24 does not declare). They pass the 1/3 rule once the player class is polymorphic.

### Symbol-counter pads moved

SymPad_556D50 (sim/C_cluster_456360.cpp) 20 -> 2 -> 20 -> 12 enumerators (each header change; local `a` kept at
34 mod 64 with docs/matching.md's ralog recipe), C_scr_sed's 0x51A2E0 pad 11 -> 28 (9/10 or 26..29 give 91).

### Tooling (Scripts/types/rename.py)

- `fold`: a view field typed int where the canonical class has a pointer is read through `((int)x->f)` (writes
  refused); a GPTR(T) field is cast through T* (`((int)(T*)x->f)`, `((V*)(T*)x->f)`): natively GuestPtr32<T>
  converts only to T*.
- `fold`: a dropped definition gets its own `#include` when the file's include sits in a `#if` region that does
  not enclose it (native code after a guest-only `#ifndef MATCHED_NATIVE` block).
- `check --commit`: renamed paths (`git status` "a -> b") are gated and committed.

### Numbers (before = main 35702561, same scripts)

| | before | after |
|---|---|---|
| views / unmapped | 5600 / 2770 | 5435 / 2689 |
| unit-hierarchy views left (polymorphic) | 161 (93) | 158 (90) |
| task views left | 28 (+ TMasterActEntry) | 1 (E_409BD0) |
| master views (unit +0x08 pointees) left | 91 | 12 (4 polymorphic) |
| player views (unit +0x0C pointees) left | 88 (35 polymorphic) | 40 (33 polymorphic) |
| byte-offset casts (collect.py) | 1572 | 1572 |
| pointer casts (token scan) | 18227 | 18303 |
| `*(int*)&` | 114 | 114 |
| header disagreements high / medium / low / info | 6 / 155 / 757 / 1564 | 6 / 155 / 757 / 1564 |
| native function stubs (build_matched) | 2674 | 2670 |

Pointer casts +76: the folds turn view-typed fields into canonical ones, so reads of deeper levels now cast
(`((C_vt620C7C*)u->master_08)`, the polymorphic player views `((P403FC0*)u->owner_0c)`), and the task sprites keep
`(int)`; the view-to-view casts they replace were already counted.

### Left, and what needs a decision

- The player class: make C_vt622368 polymorphic (slot table from vtable 0x622368, `vt_00` -> declared virtuals) so
  the 33 polymorphic owner views fold; then split it at 0x102C and rebase C_vt62B5A0 (TRIBE_Player) on it.
- The sprite API: SetGraphic_52A380 / SetTask_40 / the move-action ctors take `int`; they get a sprite pointer.
  Retype them and unify `TWorldSprite` (forward-declared name) with `C_cluster_525610` (the 0x78 sprite class).
- The master GPTR(void) graphics/sounds (+0x18..+0x24 are S4779C8/sprites, +0x40..+0x4C sounds): typing them needs
  the sprite/sound class decision above; `T51FF10` folds once C_vt627094.hpp may include the sound header (0x556D50
  / 0x51A2E0 pads).
- Not attempted: the 22 unit slot disagreements (docs/unit_vtable.md, not regenerated) and the C_vt61E328 split.

## Cleanup batch 5: polymorphic player class, tribe rebase, sprite/sound types (2026-12-19, branch types-clean5)

Every Source commit gated (rename.py check / fold gate: full match.py [6723/6723], no WIP worse, check_calls 0
MATCH mismatches, native compile of the changed TUs and their includers, build_matched 389/389).

### The player slot table: docs/player_vtable.md (`vslots.py --family player`)

- `vslots.py --family player` reads vtables 0x622368 (RGE_Player, 83 slots) and 0x62B5A0 (TRIBE_Player, 101) and
  writes docs/player_vtable.md + data/types/player_vslots.json. Rule (the brief's): a slot whose entry in the
  introducing class's vtable is that class's own MATCH/WIP body is declared under the body's `_ADDR` name (the body
  becomes the virtual, e.g. `virtual int IsAlly_4AAF30(int)`); shared stubs (0x4237A0, 0x407C50, 0x5E2CC0, ...), other
  classes' bodies (0x5EA410, 0x547EE0) and the static `__stdcall` 0x4ADF90 are `Slot_<OFF>`, typed from the tribe
  override where its arity matches the stub. Tribe overrides keep their `_ADDR` names as plain methods.
- C_vt622368's `int vt_00` is gone: the class declares the 83 slots in vtable order; C_vt62B5A0 declares the 18 it adds
  (83..100). Four direct calls of base bodies had to be qualified (`C_vt622368::NewScore_4AEA10`, `::M_4AC440`,
  `::Save_4AC4E0`, and the tribe's base calls below): an unqualified call of a now virtual body is a virtual call.
- Slot signatures decided from the binary: +0x34 Forward_4AB020 a6..a9 float (the unit AI 0x413350 takes a5..a8 as
  float; the views passed floats); +0x5C M_4AB250 and +0xA4 M_4AD4F0 x/y/z float, +0xA4 returns the new object (the
  master's +0x1C 0x479210 forwards them to the unit's Reinit(master, player, float x, y, z); 0x5BE0A0 pushes x87-computed
  x/y); +0x78 AddAttr_4AC310's third parameter is `char` (the tribe passes its char flag; the base ignores it).
  The one disagreement left is real: 0x546900 (and the other C_vt628B7C bodies) call slot +0x78 with two arguments
  while both implementations `ret 0xC`; T628B7CPlayer keeps its 2-argument view.

### Player views

- Folded onto C_vt622368: 26 views (O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner,
  T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner,
  TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524,
  T53E1C0Player, T53FB30Player, T53FE60Player) and **T627094Owner**, the static object's +0x0C view (216 uses):
  `C_vt627094::owner_0c` is a `C_vt622368*` now. For that, C_vt622368.hpp forward-declares C_vt627094 instead of
  including it (C_vt627094.hpp includes the player header), and +0x158 is the player colour record pointer
  (`T627094Color*` = world `tab_7c[i]`, 0x5276E0 reads its +0x10; was `int`).
- Folded onto C_vt62B5A0: 11 (T546CC0Player, T53Plr, T5C2100Player, S593D30Arg, T590AFFPlayer, T59D370Self, T59EF90Vt,
  T59F2A0Vt, T5A0F60Self, T5A13A0Self, T5A19C0Vt) and TB5PlayerVt by hand (it lived in C_vt62B5A0.hpp: +0x78 -> AddAttr_4AC310,
  +0x11C -> M_4AE900, +0x28/+0x34/+0xA4/+0x154).
- C_vt622368 `objs` -> `masters_74` first: fold renames view members to the canonical names and a canonical `objs`
  was captured by the tribe bodies' locals named `objs` (0x59ED30 broke). `fold` does not check for that capture.

### The split at 0x102C and the tribe rebase

- C_vt622368 ends at 0x102C (allocation size of RGE_Player): +0x102C list, +0x16C4..+0x16CE stances and +0x1BFC moved
  out; the MATCH uses through a base pointer downcast to C_vt62B5A0 (0x58BA90 needs `(char)` on the stance compare: the
  binary's byte compare is signed), 0x59FA60 reads +0x102C through its TU view; the base no longer declares the tribe
  bodies Sub_5A3810 / Reveal_5A3F60.
- `split-base C_vt62B5A0 --bytes 0x102C --slots 0`, then `fold C_vt622368 C_vt62B5A0_Base`: C_vt62B5A0 derives from
  C_vt622368 (941 member uses renamed to the base's fields). Before the fold, from the binary / layouts: f_40..f_4c are
  the base's `float field_40[4]`, +0x634 is `type_count_2d0[434]`, +0x1A4/+0x1A8 stay the base's `int` selection
  (ADDR at the 15 tribe uses: the native side stores guest addresses there).
- The tribe class's copies of base bodies are gone (SetState_4AACE0, SetAttr_4AC250 and Added_4AE810 had become
  overrides of the new virtuals and broke 0x59E1F0 / 0x5A2410 / 0x5A0F60); the tribe bodies call the base bodies
  qualified (`C_vt622368::SetState_4AACE0(st)`), which is the binary's direct call. Kept (other signature, no clash):
  Base_408650, LoadGated_4AB660, CmdOrder_4AE130, Base_4AD4F0, Load_4AB2C0.
- Cost: 224 pointee casts, mostly `((TB5World*)world_8c)`: the tribe code reads the world, master table and lists
  through its own views. They mark the world class unification (S622368World / TB5World / T627094Proto / ... ->
  C_vt62D238 / C_cluster_5EA420), the next lever for casts.

### Sprite and sound types

- `TWorldSprite` -> C_cluster_525610 (the 0x78 sprite record, id +0x72) and `TWorldSound` -> C_cluster_51FB60 (the
  0x10 sound record) everywhere: S589AF0's task sprites/sounds, C_vt61D2C0::sprite_38, the world's +0x3C/+0x44 tables,
  TWorldEntry and loader signatures. C_vt62D238.cpp keeps ctor-only views TWorldSoundNew / TWorldSpriteNew for its
  `new` + C++ ctor calls (the real classes have `Init_` methods, not ctors) and calls the records' own methods.
- The S4779C8 sprite view (master +0x18, +0xC8 ...) folded onto C_cluster_525610 (padded to 0x78 first); the master's
  GPTR(void) +0x1C/+0x20/+0x24 are GPTR(C_cluster_525610), +0x40..+0x4C GPTR(C_cluster_51FB60); the master load ctors'
  tables tbl2/tbl3 are typed accordingly.
- Not done: SetGraphic_52A380 / SetTask_40 / the move-action ctors still take `int`. Their body compares the argument
  with `C_vt627094::sprite_10`, whose type is the T627094Target sprite view; that view's Draw_525D20/525E50/525F50
  declarations disagree with C_cluster_525610's (`T627094Color*` vs `T525Pal*`, the colour record): the colour record
  (T627094Color / T525Pal / TWorldColor, 0x38) needs one class first, then sprite_10 and the API can be retyped.

### Symbol-counter pads

SymPad_556D50 12 -> 16 -> 56 -> 3 enumerators; C_scr_sed 0x51A2E0 pad 28 -> 27 -> 25 -> 26 -> 27 (both rescanned after
every header group with the ralog / scan recipe of docs/matching.md).

### Numbers (before = main f45a1e42, same scripts)

| | before | after |
|---|---|---|
| views / unmapped | 5435 / 2689 | 5395 / 2681 |
| player views (mapped to C_vt622368 / C_vt62B5A0; polymorphic) | 79 (40) | 34 (11) |
| unit-hierarchy views left (polymorphic) | 158 (90) | 158 (90) |
| master / task views | unchanged (not attempted) | |
| player slot disagreements (player_vtable.md) | 3 | 1 (the original's 2-argument +0x78 call) |
| unit slot disagreements (unit_vtable.md) | 22 | 22 |
| byte-offset casts (collect.py) | 1572 | 1573 |
| pointer casts (token scan) | 18303 | 18574 |
| `*(int*)&` | 114 | 114 |
| header disagreements high / medium / low / info | 6 / 155 / 757 / 1564 | 6 / 164 / 757 / 1543 |
| native function stubs (build_matched) | 2670 | 2675 |

Medium +9: infer.py merges the tribe's 4-byte reads inside the base's short count arrays into C_vt62B5A0/C_vt62B750
(size-wider) and the tribe fields past 0x102C into C_vt622368 (beyond-sizeof); the old 0x1C00-vs-0x102C sizeof
disagreement is gone. Stubs +5: the 25 unnamed `Slot_<OFF>` player slots in the native vtable, minus the base bodies
the tribe now calls by their real symbols.

### Left, and what needs a decision

- Player views left 34 (11 polymorphic): C_vt622368_VT (in the canonical header; its +0xB8/+0xBC/+0xC8 calls go to unit
  objects from GetSelected and pass ints where the unit slot +0xC8 takes floats; GetSelected_A8's out types differ
  from GetSelected_4ADD70's `int*`/`short*`), T628B7CPlayer (above), T547980Player (Apply_5A56C0 takes a unit view vs
  TB5Obj*), T585060Owner (use through a macro), Cv_5A02F0 (+0x2C slot takes `char*` vs M_4AAFC0's int; it has bodies),
  T5A2800Self (+0xD8 array view), the C_vt622368_4A9FD0/4AA600/4AAB20 and C_vt62B5A0_59BC60/59C600/59CBE0 ctor views
  (ctors + +0x30/+0x94 fields the base has as pads), data views with pointee-heavy uses (world views).
- The world class (S622368World, TB5World, T627094Proto, W61C524, ...): one class would remove most of the 224 + 64
  pointee casts this batch added.
- The tribe methods still declared in C_vt622368 (SetStance_5A47A0, Can_59F7F0/59F980/59FA60, ViewX/ViewY_5A5B10/50):
  move-method them into C_vt62B5A0 (SetStance_5A47A0 downcasts `this` for the stance bytes today).
- The colour record and the sprite API (above); T627094Target -> C_cluster_525610.
- Not attempted: the 22 unit slot disagreements, the C_vt61E328 split, the 12 master / 1 task leftover views.

## Cleanup batch 6: one world class, one colour record, tribe methods (2026-12-20, branch types-clean6)

Three gated groups (rename.py check: full match.py [6723/6723], no WIP worse, check_calls 0 MATCH mismatches,
native compile of the changed TUs and includers, build_matched 389/389), iterated with TU-level match.py.
The folds ran `--no-gate` in batches (one `fold` op with all views of a group, then `uncast`), one gate per group.

### One world class

- `C_TribeWorld` -> `C_vt62C9CC` (`class` op): collect.py names classes after class_map, so the tribe world had no
  authoritative header and `fold --down` refused it. C_vt62C9CC derives from C_vt62D238 (RGE_Game_World, 0x1F4);
  its own fields start at +0x1F4 (0x2A8 total), the base/tribe split the brief asked for already existed.
- Candidates: every top-level view named `*World` or mapped to C_vt62D238 / C_cluster_5EA420 / C_cluster_5EAF70
  (212); a dry `fold C_vt62D238 V --down C_vt62C9CC` per view (4 in parallel, ~12 s total) sorts them. 152 folded
  in one op (T58BF30World skipped: 23 pointee casts for 23 uses), then TB5World + T627094Proto, then 10 more after
  the signedness fixes below: 164 views, `uncast C_vt62D238 C_vt62C9CC` dropped 175 no-op casts (the batch-5
  `((TB5World*)world_8c)` ones; 9 `((C_vt62C9CC*)world_8c)` downcasts stay: the player's +0x8C is the base world).
- Decided from the binary before the folds: C_vt62C9CC +0x216 is `unsigned char` (0x5A0640 `xor edx,edx; mov dl,
  [edi+0x216]`); PushList_5EA770 takes an `unsigned char` list id (the body switched on `(unsigned char)which`; the
  0x527xxx caller passes `master->type_04`, the object as `(int)this`); Make_59E600 / Base_4AD4F0 take float x/y/z
  (`param --force`, like the base slot +0xA4), so the TB5World view's ClearFootprint_5C9E10 gets the canonical
  `(short, short, float, float, char)`; the world time +0x10 is `unsigned`, +0x29 / +0x28A `char`, +0x118 `int`
  in the views that only copy or test them (TU match unchanged).
- Not folded (48 left): S413World (39 pointee casts for 88 uses: Get_5EA420 returns the S413Obj unit view), views
  that are really the map / player / sim (+0x8C pool, +0x58 civ, `Paint_481BA0`, `Scroll_4ACA30` methods), views
  with ctors or bases (C_World5C85D0, T5B5360World), views needing a downcast and a pointee cast at once
  (T514World, T52CF70World, T58AEC0World, T593D50World, T59C600World, World52D2E0, World629B74), macro uses
  (T5B88C0World, T62AAE0XWorld, TAchWorld, World52DD40), slot signature clashes (C_vt629C5C_World,
  T5B88C0WorldVt, S622368WorldVT +0x114/+0x118 past the tribe vtable).
- Cost: the folded views typed the world's pointees with their own views, so reads of players_4c / sim_68 / map_34
  / GetObject_5EA420 now cast to them (+612 pointee casts, net pointer casts +299). The world's own types are the
  next lever: players_4c is `T5E5CF0Player**` (a polymorphic player view in C_vt62D238.cpp that does not fold:
  ctor/dtor, int-vs-float slot +0x5C, `char*` +0x2C, SetPos int args), sim_68 `T5E5CF0Sim` (TCmdGroup /
  S622368WorldSub views), GetObject_5EA420 returns `C_vt61CE24*` (the unit views cast it).
- Tooling: `fold` misses the pointee cast of a method result assigned inside an expression
  (`(t = w->GetObject_5EA420(id)) != 0`) and of a downcast field initialising a local of the view type; 3 hand
  casts (C_vt62AC80.cpp, Path_496480.cpp, C_cluster_4A76D0.cpp). It also wrote every folded view of the op into
  each `// folded:` include comment; a script trimmed them to the views each file defined.

### One colour record; sprite record sounds

- The colour table is C_vt61E15C (game/C_vt61E15C.hpp, 0x38, vtable 0x61E15C; +0x0C goes to 0x619860, +0x10 is the
  occlusion colour 0x5276E0 reads). T627094Color folded (player +0x158 is a `C_vt61E15C*`); the world's +0x7C is
  `C_vt61E15C**` (TWorldColor stays the ctor-only view for `new`, like TWorldSpriteNew).
- T525Pal was two things: the sprite record's +0x3C and the +0x44 entries' three refs are sounds (0x525880 plays
  them, Init_525080 / 525300 index the world's sound table, `*(short*)&p->color_c` was the sound id +0x0C), its
  +0x18 table and the Draw_525B00 / D20 / E50 / F50 argument are colour tables. Now `C_cluster_51FB60* sound_3c`,
  `sound[3]`, `C_vt61E15C** table_18`; T525Pal is gone.
- T627094Target (C_vt627094::sprite_10 / old_sprite_14) folded onto C_cluster_525610 after its Draw declarations
  took the canonical signatures (3 call sites cast the slot's int area / colour args).
- Not done: the sprite API (SetGraphic_52A380 / SetTask_40 / the move-action ctors taking `C_cluster_525610*`).
  `rename.py param 0x52A380 1 C_cluster_525610*` names 42 call sites passing int: 12 action-class getters returning
  the graphic as int (Value_547F20, Idle_542680, Task_542660, M_544960, M_53F020/53F040/53F060, M_54A430/54A450,
  Get_54BDB0/54BDE0, Value_547EF0; some via `M_409A10()` or byte-offset reads), the task's int-cast gfx fields and
  the move-action ctor views that take the same getters. Needs those getters retyped first (one script: return type
  + `return ((int)X)` -> `return X`), then the param op.

### Tribe methods, T628B7CPlayer

- move-method C_vt622368 -> C_vt62B5A0: SetStance_5A47A0 (its this-downcasts dropped), Can_59F980, Can_59FA60,
  ViewX_5A5B10, ViewY_5A5B50 (bodies stay in their TUs). Can_59F7F0 was an unused base declaration of the tribe's
  CanAfford_59F7F0 (Can_59F980 now calls that). The per-op `--keep-count auto` enums became one enum of 20
  enumerators (21 names removed; auto leaves 0-parameter methods uncompensated). sim/C_cluster_456360.cpp includes
  the tribe header at the top; 0x556D50 kept matching.
- T628B7CPlayer stays a view, with a comment (2-argument slot +0x78 call).

### Symbol-counter pads

SymPad_556D50 3 -> 46 enumerators after the world group (`_a$` 55 mod 64 -> 34); unchanged by the later groups.
C_scr_sed 0x51A2E0 not touched (gate: no WIP worse).

### Numbers (before = main 6517a3e0, same scripts)

| | before | after |
|---|---|---|
| views / unmapped | 5395 / 2681 | 5228 / 2601 |
| views mapped to the world classes (C_vt62D238 / C_vt62C9CC / C_cluster_5EA420 / 5EAF70) | 130 | 50 |
| `*World`-named or world-mapped candidates left | 212 | 48 |
| colour views (T627094Color, T525Pal, TWorldColor, T4233E0) | 4 | 2 (ctor-only views) |
| player views (mapped to C_vt622368 / C_vt62B5A0) | 34 | 33 |
| unit-hierarchy views left (polymorphic) | 158 (90) | 158 (90) |
| player / unit slot disagreements | 1 / 22 | 1 / 22 |
| byte-offset casts (collect.py) | 1573 | 1577 |
| pointer casts (token scan) | 18574 | 18873 |
| `*(int*)&` | 114 | 114 |
| header disagreements high / medium / low / info | 6 / 164 / 757 / 1543 | 7 / 163 / 758 / 1536 |
| native function stubs (build_matched) | 2675 | 2629 |

### Left, and what needs a decision

- The world's pointee types (above): fold the player-array views (TB5Player, T54D820Player, TCmdPlayer,
  ScorePlayer5C30C0, Fg5CCPlayer, ...: ~120 `((XPlayer**)w->players_4c)` casts) onto C_vt622368 / C_vt62B5A0, then
  decide T5E5CF0Player (the world TU's own player view, 175 uses) so players_4c can be `C_vt622368**`.
- The sprite API (above).
- High disagreements 6 -> 7: C_vt62C9CC +0x210 (`int field_210`) is read by x87 in 0x5C8B90/0x5C8C0D; visible now
  that the tribe world has an authoritative header (the rename). Retype to float with the gate.
- Not attempted: the 22 unit slot disagreements, the C_vt61E328 split, the master/task leftover views, U403FC0,
  TlUnit62B214.

## Cleanup batch 7: typed player arrays, global uncast (2026-12-20, branch types-clean7)

Goal: pointer casts down. Two gated Source groups (rename.py check: full match.py [6723/6723], no WIP worse,
check_calls 0 MATCH mismatches, native compile of the changed TUs and includers (179), build_matched 389/389),
iterated with TU-level match.py; folds and uncasts ran `--no-gate`, one gate per group (4 gate runs in all, ~30 s
each for match + native; the failures are below). Fold candidates were ordered by a dry-run planner
(scratch script: `rename.py --dry fold` per view, pointer casts added minus removed in the diff, minus the
casts that become no-ops once `players_4c` is typed); only views with net <= 0 were folded.

### The player arrays: C_vt62D238::players_4c is `C_vt622368**`

- S4ACC60 (the player view with the 0x4ACB80..0x4AD440 bodies, ui/rge_player.cpp) is gone: SetOne_4ACB80,
  SetTwo_4ACBA0, M_4ACBC0, Check_4ACC60, M_4ACC80, Stance_4AD440 and S4AGetBulk::Get_4AD430 /
  S4ASetBulk::SetByte_4AD420 (now `Valid_4AD430` / the existing `ResetStance_4AD420`) are C_vt622368 methods
  (3 by move-method, the rest by hand: the view's slot `V1` is +0x04 SetState_4AACE0, which move-method does
  not map). The bodies stay in ui/rge_player.cpp. Views calling 0x4AD440 / 0x4ACB80 could fold after that.
- T5E5CF0Player (the world TU's polymorphic player view, 175 uses) folded after these decisions from the binary:
  the virtual dtor is slot 0 `D_4AA5E0(1)` (same `push 1; call [eax]`); slot +0x5C's x/y/z and the record-file
  x/y of SetPos_4ACA30 / the comm view's M_424A60 / M_424AF0 are float (the loaders read the raw 4 bytes into
  locals that only forward them: the locals are float now, same push); slot +0x2C M_4AAFC0 takes the three AI
  file names as `char*` (the tribe InitAI_5A13A0 ignores its first one; the base body ignores all); +0xA0 is
  `unsigned char` (0x5EA1F0 compares it with an int id); +0x94 is `C_global_772278* obj_94`; the +0xAC
  subobject stays `char member_ac[0x28]` (two 0x14-byte S4AF060Vec: typing it would put C_cluster_4ACA10.hpp
  into every player includer; 2 casts instead). `players_4c` became `C_vt622368**` with the fold.
- 37 player-array views folded onto C_vt622368 (`--down C_vt62B5A0`), T5AF080Player onto C_vt62B5A0: TB5Player,
  T54D820Player, T5CC840Player, T5B7D90Player, T47C270Player, RmsPlayer6239A8, T627094Player, T580BF0Player,
  TrkPlayer45DB, Fg5CCPlayer, the generated C_cluster_4AD450 / 4ACB80 / 4AC180 player headers and 24 small
  ones. Byte flags only tested for ==/!= were aligned to the canonical signedness first (ScorePlayer5C30C0 /
  T5B7D90Player +0xA2 char, P45C4E0 / Fg5CCPlayer +0x154 unsigned char).
- Hand fixes after the fold: T5AED70Player's anonymous +0x158 record became `field_158->type_04` (the colour
  record), T5AEE00Player's +0x1674 is the tribe's S538660 (one cast to the S5398D0 view for Find_5398D0).
- C_vt62C9CC +0x210 is `float` (x87 in 0x5CC990 / 0x5C8B90); the `*(float*)&field_210` uses are plain now.
- SymPad_556D50 46 -> 5 enumerators (a 62..12 window; scan of the enum size with TU match).

### World views, uncast everywhere

- 19 more world views folded onto C_vt62D238 (`--down C_vt62C9CC`, net <= 0 by the planner): M6213PlayerInfo,
  PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750,
  TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630. The gate caught
  MATCH 0x43A750 (TWorld43A750's slot +0xF0 returned `unsigned char`): the world's `Save_0f0` returns
  `unsigned char` now (the other callers wrote `(unsigned char)` on its result).
- `uncast` over all 2436 class names that appear as pointer-cast targets: 277 no-op casts in the first run.
- 0x51A2E0 pad 27 -> 24 enumerators (20, 24, 25 or 32 give 91 instructions; 22, 23, 26, 27, 30, 36, 40 give 95).

### Tooling (Scripts/types/rename.py uncast)

- `((C**)x)` pointer-array casts are dropped too (they were skipped: 124 left after the first player uncast).
- A bare `(C*)x` (initializers, assignments, returns, arguments) is dropped too, not only `((C*)x)`: x is a
  postfix expression, so removing the cast cannot change the parse.
- Veto: an edit is dropped when another parse of the TU keeps that cast (natively a `GPTR(T)` field is
  `GuestPtr32<T>`, and `(T*)p->gptr` is an operator conversion, while the guest parse sees a no-op). Without it
  the first global run broke 10 native TUs (`((int)(C_cluster_525610*)m->standing_graphic_18)` and the like);
  guest-only regions (`#ifndef MATCHED_NATIVE`) are still uncast.

### Numbers (before = main 01276b00, same scripts)

| | before | after |
|---|---|---|
| views / unmapped | 5228 / 2601 | 5168 / 2555 |
| player views (mapped to the player classes or named *Player/*Plr/*Owner) | 244 | 217 |
| of these mapped to C_vt622368 / C_vt62B5A0 (collect maps more now that players_4c is typed) | 33 | 50 |
| world views (mapped to the world classes or named *World) | 70 | 53 |
| casts on a `players_4c` (`(X*)w->players_4c[i]`, `((X**)w->players_4c)`) | 403 | 224 (44 to the player classes: through world views whose `players_4c` is `void*`, or downcasts to C_vt62B5A0) |
| unit-hierarchy views left (polymorphic) | 158 (90) | 158 (90) |
| player / unit slot disagreements | 1 / 22 | 1 / 22 |
| byte-offset casts (collect.py) | 1577 | 1575 |
| pointer casts (token scan) | 18873 | 18460 (-413) |
| `*(int*)&` | 114 | 112 |
| header disagreements high / medium / low / info | 7 / 163 / 758 / 1536 | 6 / 163 / 758 / 1530 |
| native function stubs (build_matched) | 2629 | 2608 |

Pointer casts per step: player arrays + T5E5CF0Player fold -37, `uncast C_vt622368 C_vt62B5A0` with `**` -124,
the world folds -24, the global uncast -228 (net of the vetoed ones).

### Left, and what needs a decision

- The sprite API (step 3 of the brief): not done. The 12 getters are not a return-type script: most read the
  graphic through master-record views by byte offset (`((Cc53F020*)((Bb53F020*)actor_08)->field_08)->field_c8`,
  `*(int*)((char*)p + 0x11c)`, `M_409A10()`), so they need the master record's +0x18 / +0xC8 / +0x11C graphic
  fields used through C_vt620C7C first; the move-action ctor views take the same int. Retyping them is
  cast-neutral until SetGraphic_52A380 takes `C_cluster_525610*` (its body drops 2 casts).
- The world's other fields: `sim_68` is the command object (C_vt61E8A0 RGE / C_vt62AAE0 TRIBE, both 0x25C4; the
  tribe class does not derive from the base in the source): T5E5CF0Sim folds onto C_vt61E8A0 (+8 casts), but
  TB5World68 / S622368WorldSub / G7840Cmd disagree on 20+ method signatures (int vs float, view pointer types)
  and the tribe methods (0x58Dxxx) need C_vt62AAE0 : C_vt61E8A0 first. `map_34` (T5E5CF0Map, 171 view casts):
  the map has no class_map name (C_cluster_47C210, cluster 0.6), so `fold` refuses it ("no authoritative
  header"); give it one (`class` rename to the RGE_Map vtable class) and fold T627094Map / TB5Map / ...
  `GetObject_5EA420` (190 casts) returns `C_vt61CE24*`: the casts are the unit views (unit-view work).
- Player views not folded (net > 0 or refused): ScorePlayer5C30C0 (+21: its masters/lists are other views),
  T5E7330Player, T5C9E10Player, T5C9790Player, T6205D0Player, Fg5CFPlayer (+4..+9), TCmdPlayer (inline body,
  AddSel_4AD5A0 vs SelectGroup signature), DmPlayer / DiamMapPlayer (+0x1A4/+0x1A8 typed pointers vs the
  canonical `int` selection the native side stores guest addresses in), S4C4Player / S4C52D0Player /
  S59A0PlayerVT (slot +0xA4 return char/int vs `C_vt627094*`), TSedPlayer, TTechPlayer, T5CA7E0Player,
  T5CD1C0Player, T5B5D00Player (uses through macros / downcast plus pointee cast).
- World views left (53): batch 6's list (ctor views, map views named World with fields past +0x8000, views of
  other objects at +0x8C, slot clashes past the base vtable) plus W403740 / W4D3C60W / W567EB0 (+1..+2).
- Not attempted: the 22 unit slot disagreements, the C_vt61E328 split, the master/task leftover views.

## Cleanup batch 8: the map class, I/O buffers, byte offsets onto fields, this-casts (2026-12-20, branch types-clean8)

Goal: pointer casts down (18460 -> 16410, -2050). Seven gated Source groups (rename.py check: full match.py
[6723/6723], no WIP worse, check_calls 0 MATCH mismatches, native compile of the changed TUs and includers,
build_matched 389/389), iterated with TU-level and full match.py (~25 s) against a saved baseline log. Folds,
uncasts and the scripted edits ran `--no-gate`. Scratch helpers (not committed): a cast histogram by target type,
a dry-run fold planner (pointer casts added minus removed in the `--dry` diff, minus the casts that become no-ops),
an edit/compile/restore loop (drop the casts, compile, put back the lines guest VC6 or the native clang pass
rejects, from the error line numbers; the edits keep line numbers), and a SymPad enum scanner.

### 1. The map class: C_vt6213C0 (RGE_Map, 0x9158), C_vt62B308 (TRIBE_Map) derives from it

- C_vt6213C0 already had a class_map name (vtable 0x6213C0, ctors 0x47B730 / 0x47B840). It declared `int vt_00`;
  it now declares the 15 slots of 0x6213C0 under slot names (`Delete_000` .. `InitOffsets_038`; the bodies stay the
  non-virtual `_ADDR` methods, the tribe overrides are in the comment). The one body that copies the whole object
  (SaveBlock_4802A0, `*c = *this`) copies a raw 0x9158-byte block (a polymorphic `operator=` skips the vptr).
- C_cluster_480C20 (the 0x47C210..0x481DA0 bodies, the same object) is gone: its bodies are C_vt6213C0 methods
  (hand merge; C_cluster_480C20.hpp only includes the map header). Its tile record is the map's M6213Tile
  (`+0x0D objCount`, `+0x14 objs` added from it; S480C20Tile / S480C20Terrain / S481AA0Src gone: terrains are
  `trec[]`, the 0x481AA0 source is the world). `world_8ee8` is `C_vt62D238*`. Decided from the bodies:
  Elevate_4817A0 takes shorts (0x4817A0), SetTerrain_481AA0 `(C_vt62D238*, short, short, unsigned char, int, int)`,
  +0x8ECD/+0x8ECE `unsigned char all_visible_8ecd / no_fog_8ece` (movzx in 0x5CA230), +0x8EA0/+0x8EA4 float
  (x87 in 0x47B840). Placeholders renamed to the cluster's names (tileW_8eae, tileH_8eb0, halfTileY_8eb2,
  halfTileX_8eb4, elevScale_8eb6).
- `class C_vt62B308 : public C_vt6213C0` (no fields of its own declared yet); T5E5CF0Map::FindTileObj_599E60 (WIP) is
  `C_vt62B308::FindTileObj_599E60`. 50 map views folded (net <= 0 by the planner, T5E5CF0Map +3 for the 171
  `map_34` casts it removes); `C_vt62D238::map_34` is `C_vt6213C0*`; uncast. The tribe map calls its own
  SetTerrain / Free / Paint / Dry bodies (three local views gone).
- Not folded (refused, each a decision): ToScreen_482270's ox/oy (the body adds them as int, 4 views declare short;
  `param` would read the raw bits at the callers), Add/Remove_482860/482760 (M6213List / M6213Unit are views of the
  tile and of the unit), S47C270Map (+0x8EC4/+0x8EE0 fields), the tribe-map views in C_vt62B308.cpp (its own fields
  past 0x9158 are undeclared: 24 byte-offset casts), Map531550 (one view used for both the world and the map),
  TTribeMap / TWorldMapNew (ctor views), TSedMap / T5995D0Self (New_47C210 with other player/world views).

### 2. Object lookups, unit / master / player views

GetObject_5EA420 keeps returning `C_vt61CE24*`: the casts on its results go to views that do not fold (slot
disagreements: TCmdObj int-vs-float move slots, TB5Obj, S62AUnit, T629C5CUnit has a base). Planner folds instead,
all net <= 0: 45 unit views (onto C_vt627094 `--down C_vt61CE24,C_vt627844,C_vt627428`), 83 master-record views
(onto C_vt621200 `--down C_vt620D6C,C_vt621110,C_vt620C7C,C_vt620E50`, -150 casts), 18 player views (net < 0;
the 58 cast-neutral ones added 17 casts together and were left). Left out: TSedMaster, T515780Master,
Cc53F020 / Bb53F020 / Bb53F040, T61C800Master, T532C10Proto, Master530460, W409600B, S492100Sub (int graphic or
list fields where the canonical field is typed: the fold produced uncompilable reads), U4093F0, M6213Zone,
TArrUnitRef, TArrZoneRef (MATCH codegen, as in batch 2), EJ_Player552 (macro uses), Master627428 (+0x16C.. is the
building master, past C_vt620E50).

### 3. Sprite API, 4. sim_68, 5. unit slot disagreements: not done

`rename.py --dry param 0x52A380 1 C_cluster_525610*` still names ~30 int arguments (the 12 getters, `(int)p` locals,
task gfx fields) plus 6 views with a 0-parameter slot +0x40 declaration; over the time rule, and worth ~20 casts.
sim_68 and the 22 slot disagreements (docs/unit_vtable.md, second table) are unchanged decisions.

### Casts that were not class casts

- File helpers: sub_4BE980 (read) / sub_4BEBD0 (write) take `void*` and return `void` in every declaration (14
  declarations said `int`; no caller uses a result); their buffer-argument casts dropped (1079).
- Call arguments: every `(T*)x` argument with a unary/postfix operand dropped where it compiles (same type, upcast,
  `void*`; variadic callees, macros and ADDR/GuestPtr arguments left alone): 35 after the restores (most argument
  casts are view-to-view conversions).
- Byte offsets onto declared fields: `*(T*)((char*)X + N)` -> `X->field` where the record X has as its TU sees it
  (collect.py's harvested casts, clang spans) declares a field of type T at +N (bases, embedded records, array
  elements); a pointer field read as another pointer or as int keeps one cast. 278 rewrites in the first pass
  (122 exact, 156 keeping one cast); lvalue casts and GuestPtr32 fields (native) were restored. Byte-offset casts
  1575 -> 1264.
- `((View*)this)->M_ADDR(...)` -> `M_ADDR(...)` where the enclosing class declares the same non-virtual `_ADDR`
  method with the same signature: 182 calls (one restored: WIP 0x4F1440 got worse). The hotkey lookups
  Hotkey_53A960 / 53AE30 / 53B3D0 moved to C_cluster_472E50 (their `this` was cast to the hotkey table 94 times).

### Symbol-counter pads

SymPad_556D50 5 -> 9 enumerators (windows moved with every group: 18, 20, 9), 0x51A2E0 pad 24 -> 31 (91
instructions at 25-26, 28-29, 30-32, 39-40).

### Numbers (before = main 0beb9d31, same scripts)

| | before | after |
|---|---|---|
| views / unmapped | 5168 / 2555 | 4966 / 2467 |
| map views (mapped to C_vt6213C0 / C_vt62B308 / the map clusters or named *Map) | 137 | 91 |
| player views (mapped to C_vt622368 / C_vt62B5A0 or named *Player/*Plr/*Owner) | 207 | 194 |
| master views (mapped to C_vt621200..C_vt620E50 or named Master/Type/Proto) | 167 | 102 |
| world views (mapped to the world classes or named *World) | 66 | 67 |
| unit-hierarchy views left (polymorphic) | 158 (90) | 144 (85) |
| player / unit slot disagreements | 1 / 22 | 1 / 22 |
| byte-offset casts (collect.py) | 1575 | 1264 |
| pointer casts (token scan) | 18460 | 16410 (-2050) |
| `*(int*)&` | 112 | 112 |
| header disagreements high / medium / low / info | 6 / 163 / 758 / 1530 | 6 / 160 / 758 / 1503 |
| native function stubs (build_matched) | 2608 | 2569 |

Pointer casts per group: map class -83, file helpers -1079, call arguments -35, byte offsets -400 (net of the
restores), unit/master folds -147, player folds + this-calls -193, hotkeys + tribe map -111, second byte-offset
pass -2.

### Left, and what needs a decision

- Byte offsets past a record's declared size (213; C_vt6299CC 39, S47C4Screen 24, C_vt62B308 24) and inside pads
  (130; TB5View 33, C_vt61DF78 28, C_vt62C1E0 13): need fields declared (C_vt61DF78 / C_vt62C1E0 are symbol-counter
  headers) or the derived class's own layout (C_vt62B308 past 0x9158).
- `((View*)this)` casts (about 1050 left): classes that do not derive from their real base (C_vt62C7CC,
  C_cluster_4B7720, the screens casting to C_vt621F6C / C_vt622060: `rename.py base` needs the no-base extension),
  bodies declared in the view (249 call sites, `move-method` per method), and signature differences (86).
- `(char*)ADDR(...)` (about 300) and `*(int*)this = vtable` stores are intentional.
- The batch 7 list (sim_68, the sprite API, the remaining player/world views) and the 22 unit slot disagreements.
- High disagreements still open: C_vt627428 / C_vt627844 +0x1A8 (`regenCarryI_1A8` int, x87 in 0x532FB0) and the
  `attribute_amount_bits_44` int view of +0x44 (x87): both look deliberate spellings, not retyped.

## Cleanup batch 9: casts the expressions do not need, views remapped onto the operand's class (2026-12-20, branch types-clean9)

Goal: pointer casts down (16410 -> 14370, -2040). Twelve gated Source groups (`rename.py check` per group: full
match.py [6723/6723], no WIP worse, check_calls 0 MATCH mismatches, native compile of the changed TUs and
includers, build_matched 389/389), iterated with full match.py (~25 s) and a TU-level loop; the scripted ops ran
`--no-gate`. Most of the dent came from two new `rename.py` modes that work per use, without folding a view:
a cast either is not needed by the expression, or the member it reaches has a counterpart in the operand's own
class.

### rename.py uncast --all (any pointer type)

`uncast CLASS...` (batch 7) only dropped `(C*)p` where p already is a `C*`. `uncast --all` walks every C-style
pointer cast of every TU (guest and native parse; a parse that keeps a cast vetoes the edit, so GPTR fields
and `#ifdef MATCHED_NATIVE` spellings stay) and drops it when:

- same type (qualifiers kept: a cast adding `volatile`/dropping `const` stays; `*(T*)&x` of a T becomes `x`);
- an upcast whose value goes into an implicit conversion to the same type: argument (callee not overloaded, not
  variadic), initializer, assignment, `==`/`!=` (not both sides cast), pointer-to-bool;
- `((V*)x)->m` where m is reachable from x's own static type (m's class in x's chain, no class between declares
  the name);
- an object pointer passed or assigned to `void*`.

Nested casts go innermost first (run it until it reports 0). 428 casts in the first group (`same` 55, `deref` 33,
`member` 186, `init` 44, `compare` 33, `assign` 20, `bool` 6, `arg` 29, then 25 in two more rounds).

### uncast --all --remap: `((View*)x)->m` onto x's class

The batch 8 histogram's biggest bucket was `((View*)x)->m` (5544 member accesses through a BitCast). `--remap`
rewrites such an access to `x->n` (the cast goes) when x's class (complete at the use: VC6 rejects a class
defined later in the TU) has:

- a field n at m's offset (clang record layout of the TU, through bases and embedded records) with m's type
  (pads and bitfields excluded, exactly one reachable candidate);
- for a non-virtual method m_ADDR: the method of x's chain with the same `_ADDR` suffix and type, not
  overloaded (TField20Obj overloads HLine_461370 by colour type; overload resolution picked the other one);
- for a slot call: the slot at the same vftable index (clang `-fdump-vtable-layouts`) with the same return and
  parameters;
- (later group) a signature that differs only where the call does not care: pointer parameters the arguments
  convert to, identical arithmetic parameters (a `char` vs `int` parameter changes the push), another return
  type when the result is discarded and neither returns float (x87 pop);
- (later group) one pointer link: `((V*)x)->a->b` -> `x->a'->b'` when a' (same offset in x's class) points to a
  record where b resolves (reachable or remapped).

This covers what batch 8's `thiscall.py` did (`this` is just one operand), so it has no op of its own. Groups:
777 (fields and methods), 128 (slots), 95 (pointer link), 40 (compatible signatures). Lines that moved a MATCH
or a WIP stay listed for `--exclude` (a FILE[:LINE] list): xaudio's XaOutState member (moves 0x5F6D60 through
the C1 symbol count), Draw_503FE0's two HLine calls, two lines each in WIP 0x4F1440 and 0x561340.

### rename.py bofix (was the batch 8 scratch helper)

`*(T*)((char*)X + N)` -> `X->f` where X's class declares f at +N (bases, embedded records, array elements);
exact type: no cast; an int store/read into an int field (signedness kept with a value cast) or a 0 store: no
pointer cast; other same-size accesses keep one reinterpreting cast (`*(T*)&X->f`, which is why `*(int*)&`
went 112 -> 141); `(char*)X + N` passed as `void*`: `&X->f`. Natively GPTR fields are left (no value cast of a
GuestPtr32). 136 byte offsets (203 pointer casts).

### Other groups

- Headers included where the class was only forward-declared (C_vt61CE24 / C_vt627094 in C_vt61CC40.cpp and
  S5BDBD0.cpp, C_vt61CAB4 in 14 action TUs, T49AD80List, C_mouseptr; each TU's MATCH/WIP results unchanged),
  then remap: 60.
- Unit union spellings: `(T*)u->owner_int_0c` / `->owner_0C` / `->ai_int_6c` read through the typed member of
  the same union (owner_0c, unit_ai_6c; the same bits) so remap can follow: 73.
- Screens without bases (item 1): `split-base` (now handles anonymous unions) + `fold`: C_cluster_4B7720 (the
  message panel: own fields from +0xF8) : C_vt621F6C, C_scr_ach : C_vt622060: 17. Not rebased, each a decision:
  C_scr_game (its base-part fields disagree with the panel/screen classes: +0x20/+0x3C/+0x40/+0x58 types, fields
  inside C_vt622060's name buffers at +0x154/+0x390), C_TribePopUpHelp (curr_child_3c is a pointer there, int in
  C_vt621F6C; slot +0x10 parameter `unsigned char` vs `int`), C_vt62C7CC / C_diam_map (need C_view rebased on
  C_vt621F6C first, 136 slots).
- The expert-system context: g_ej_741f6c and the ctx parameter of 0x55A110 / 0x55A1D0 are C_cluster_40F0C0 (all
  72 uses cast it there); its 0x40E2A0 getter declared on the class (body C_cluster_40E1C0::M_40E2A0: the two
  clusters are one object, both with the op table at +0x10; merging them is left): 72.
- Pointer fields every use cast to one type, retyped: TB5Tech::table_00 `char*` (16-byte records read by byte
  offset), XaDecoder::f4 XaInState*, ::f10 XaPos*, C_TRIBE_Screen_Options::keyList_828 C_pnl_lst*: 150.
- Not done: `move-method` of view-hosted bodies into C_vt621F6C (S4A2060::Get_4A2060, 39 call sites, S4A1E50):
  one more declaration in the panel header moves MATCH 0x501120 (C_vt625DA4 ctor) through the C1 symbol count,
  with or without `--keep-count`; S4A1E50's body needs parent_40 typed as the panel (void* in the view).

### Symbol-counter pads

SymPad 0x51A2E0 31 -> 25 enumerators (25, 26, 29, 30, 33, 34, 37..39 give 91 instructions), SymPad_556D50 9 -> 11
(0, 1, 10..13, 17..20 match), new pad before WIP 0x5F8DC0 in xaudio.cpp (8; 6..11 keep 39 instructions).

### Tooling

`Scripts/types/rename.py`: `uncast --all [--remap] [--tus] [--exclude]`, `bofix`, split-base with anonymous
unions. `Scripts/types/foldplan.py` (the batch 8 planner): dry `fold` per view, net pointer casts. Re-rated after
the remap groups, no remaining player / world / panel view folds with net < 0 (player 21 rated, all > 0, 32
refused; world 3 rated, one at 0, 25 refused; panel 1 rated at 0, 60 refused): a fold adds casts on the operands that are
not of the class, and remap already took the accesses the fold would have typed.

### Numbers (before = main 466dfc70, same scripts)

| | before | after |
|---|---|---|
| views / unmapped | 4966 / 2467 | 4965 / 2472 |
| byte-offset casts (collect.py) | 1264 | 1156 |
| pointer casts (token scan) | 16410 | 14370 (-2040) |
| `*(int*)&` | 112 | 141 (bofix's one-cast reinterpretations) |
| `(Class*)this` casts (token scan, class types) | 1099 | 986 |
| header disagreements high / medium / low / info | 6 / 160 / 758 / 1503 | 6 / 160 / 768 / 1461 |
| native function stubs (build_matched) | 2569 | 2537 |

Pointer casts per group: uncast --all -425, remap -777, slots -128, bofix -203, includes -60, pointer link -95,
union spellings -73, screens -17, compatible signatures -40, expert-system context -72, field retypes -140,
keyList -10.

### Left, and what needs a decision

- What remap cannot reach (5438 member casts before the last groups): the method is not declared on x's class
  (1370; the body lives on a view or a derived class: move-method, which needs the C1 count compensated in the
  includers of the panel header), slot signatures that differ (641; the 22 unit slot disagreements and the
  player/panel slots), x typed `void*` / `char*` / `int` (about 1500: fields and globals kept int or void*, e.g.
  C_vt61DF78::field_24 the config record, 159 casts, kept int for the host layout), reads past x's class (326:
  C_vt621200 master_08 read as the building master, needs that class), field types that disagree (ptr vs ptr
  304 left after the link rule, ptr vs scalar 40).
- int -> pointer field retypes (T5BF470 condOrder_1c / effOrder_2c, C_tpnl_tim::draw_area_138,
  C_scr_game::player_1214, S438120::comm_108, ...): the native build keeps these 4 bytes; a GPTR would change
  native reads (ADDR translation), so each needs the native side looked at.
- C_vt61E328::master_08 (`void*`, 37 casts to the T435AD0Type view): C_vt61E328 is the merged unit header;
  needs the unit / master chain decided (C_vt620E50 or the building master).
- C_cluster_40E1C0 / C_cluster_40F0C0 are one object (merge), C_scr_game / C_TribePopUpHelp / C_view bases (see
  above), and the batch 8 list (sim_68, sprite API, unit slot disagreements).

## Cleanup batch 10: pointer fields typed from their casts, the program-information record, modules embedded (2026-12-20, branch types-clean10)

Goal: pointer casts down (14370 -> 13319, -1051). Thirteen gated Source groups (`rename.py check` per group: full
match.py [6723/6723], no WIP worse, check_calls 0 MATCH mismatches, native compile of the changed TUs and
includers, build_matched 389/389), the scripted ops `--no-gate`, ranked with two new report scans (below).

### 1. The program-information record (decision 1)

`C_vt61DF78::field_24` is `progInfo_24`, `GPTR(ProgInfo)` (new `app/ProgInfo.hpp`, 0x1980 bytes): the fields the
bodies read (+0x408..+0x920: hInstance, command line, palette file, build date, the option ints, screen width /
height, the two session GUIDs) and the fifteen 0x105-byte data directories from +0xB3A (saved games, scenarios,
campaigns, sounds, AI scripts, movies, music, ...). From the binary: +0x8D0 float (x87 in 0x5DF040), +0x8D4
unsigned (converted with a zero high dword), +0x8F8 short (movsx). Steps: the int arithmetic on the field was made
`(char*)` first (codegen unchanged), then the retype, bofix, `uncast --all --remap`, and 13 config views folded
(S447E00Cfg, E5DF_Cfg, E5DF_KCfg, T459400Cfg, V62CEE8_Cfg, S421FSub, SGOpts, T4EE340Cfg, T4EF220Cfg, ...; two
views' int +0x8D4 stores retyped unsigned to agree). Left: CfgApp (by-value Rect16 at +0x900), the two GUID reads
(TCommGuid / G433550 types, not ProgInfoGuid). Natively the config object is a host pointer (`cv_config_ptr`);
the bodies that read the field natively were already reading a truncated value, now an ADDR-translated one.

Other int / void* fields retyped by hand (decision 1's list): T5BF470::condOrder_1c / effOrder_2c `GPTR(int)`
(the code-folded +0x2C getter 0x5BFA50 returns `int*`), C_tpnl_tim::draw_area_138 `TDrawArea*`,
S438120::comm_108 `C_global_66451C*` (the C66451CComm view folded; Init_438120 takes it), C_vt61DF78::
playerProfile_1C `T464FD0*`, C_vt62C1E0::field_149c `C_scr_game*`, the drop-down C_vt622744's four children
(C_pnl_txt / C_pnl_btn / C_pnl_lst / C_pnl_scbr), C_pnl_edit::text_100 `char*`, C_scr_ach::sound_C7C
`C_cluster_520720*` (the 0x520A80 sound views S520A80 / T4D2DB0Snd are that class), T462C10::campaign_110,
C_cluster_525610::data_38, C_vt6213C0::field_9150. Not kept: C_pnl_btn::sound_154 (its type moves WIP 0x4F1440
116 -> 120 and no pad brings it back), C_scr_game::player_1214 (the player's +0x1A4 it is compared with is int
too), g_7409EC / g_7409E4 / g_7409F4 / g_664520 / g_664524 and N4061C0::obj_0 (`char*` with pointer arithmetic:
`x + N` would scale), the xaudio fields (WIP 0x5F6DB0 / 0x5F8DC0 move), C_vt6222D4::field_0c (MATCH 0x4A9680).

### 2. Scripted: rename.py castrep + Scripts/types/autoretype.py

`rename.py castrep` (a report op: pointer casts whose operand is a field or a global, with the declaration's
file:line; `locals` also for local variables) ranks the fields by casts. `Scripts/types/autoretype.py` retypes
every int / unsigned / void* / char* / int* declaration whose casts name one pointer type often enough (`--min`,
`--share`), forward-declares the pointee before the enclosing class, compiles every TU naming the field (guest
syntax + native, errors present before the edit ignored), casts the right-hand sides of the stores /
initializers / arguments clang rejects, and keeps a field only when everything compiles; then
`uncast --all --remap` and the gate. Three rounds: 27 fields (228 casts), 21 (47), 5 (18), e.g. pool_2c
`unsigned char**`, C_vt61CE24::path_108 / pendingPath_10C / waypoints_D8, T51E7F0Entry::slp_0c `char*`, the
GDI handle fields `void*`, C_vt621F6C::name_1c `char*`, g_ej_741f5c `C_vt629C5C*`, T5BF470::owner_3c. Some new
field types are TU-local views (T48EAE0Path, SGNameTbl, C_vt61DEB8_Drawer): forward-declared in the header,
complete in their TU; a later fold of the view retypes them.

### 3. Modules and own fields (byte offsets)

`rename.py bofix --report` (BOREP notes) lists the byte offsets bofix cannot place, by record / offset / type and
MATCH/WIP context. Done from it:

- The AI player view TB5View embeds its modules at their offsets: TB5Plan1030 (+0x1030, the city plan: its
  slots and Get_40C520), TB5Dipl1348, TB5Diff1498, the build module's methods on TB5Obj1658, the rules methods
  on TB5View3818, the tactical module TB5View40E4 at +0x40E4 (its selected group at +0xF0 was
  TB5View::group_41d4): `((T*)((char*)view_1068 + N))->m` is `view_1068->module.m` (8 module views gone, 132
  casts with the next item).
- The tribe map C_vt62B308 declares its own fields: the +0x916C cell record and the 256 +0x9180 transition
  entries (T599220Entry moved to the header).
- bofix also maps `(char*)X + N` onto a char array starting at +N (the array decays to the same address; an
  outer `(char*)` goes too: the ProgInfo directories) and `(T*)((char*)X + N)` onto `&X->m` when X embeds a T
  at +N.
- Not done, each a decision: S47C4Screen (135: the comm handler's raw-offset constructor in free_game.cpp, which
  the native host runs on the guest layout), C_vt61DF78 (77) / C_vt62C1E0 (42) / CvApp_5B0EC0 (40) app offsets
  (bring-up bodies built natively, where these classes do not have the guest layout), C_vt6299CC (42: every
  module cast to a different one-use view; needs one AI-module base class).

### 4. Slot views and polymorphic declarations

`rename.py vtrep` (report op) lists `((V*)x)->slot()` casts where V is a fields-free slot view, by x's class.

- C_view derives from ViewVt (the 0x62CC3C slots it was cast to): 36 `((ViewVt*)this)` casts.
- The action list C_vt61CAB4 declares its vtable (+0x00..+0x10, Status_10 returns the current action's
  status; the class had a pad for the vptr and no constructor), Prepend_405F00 / Append_405F50 take `void*`,
  Check_4060A0 declared; 13 action-list views folded (TActList, T628FE4Sub, T6280B4ActionList, T402AF0List,
  V403FC0, T61C800List, L403250, ...): 75.
- uncast --remap: a method whose integral parameter differs is taken where the call passes an integer constant
  both types hold (`push imm` either way): 13.

### 5. Decisions 3 and 4

- C_cluster_40E1C0 merged into C_cluster_40F0C0 (the rule engine): the rule sets / current-run fields
  (+0x06..+0x30) in its pads, the 0x40E1C0..0x40E6E0 bodies its methods (M_40E2A0 is Get_40E2A0), g_7409F0
  `C_cluster_40F0C0*`: 18.
- move-method S4A2060::Get_4A2060 -> C_vt621F6C (the panel name getter, 39 call sites; C_TribeTechHelpScreen::
  f808 is a `C_vt621F6C*`): MATCH 0x501120 kept matching without a pad change at this point: 29.

### Screen / panel rebases (decision 2): not done

- C_view onto C_vt621F6C: its +0x20 draw area is ViewDrawArea, the panel's TField20Obj (18 uses), +0x24 ViewRect
  vs `int[4]`, +0x40..+0x58 pointers vs ints. The draw-area classes need one canonical type first:
  TDrawArea (gfx/TDrawArea.hpp), C_cluster_461130 (the generated header collect.py maps both to), TField20Obj,
  ViewDrawArea, C_cluster_460660 (C_vt62C7CC::area_20 now) are views of the same object.
- C_vt62C7CC / C_diam_map wait for C_view; C_tpnl_btn (C_scr_game's SGPnl casts, 99) keeps the guest layout
  natively (TPNL_BTN_PTR fields) while C_pnl_btn / C_vt621F6C use plain pointers: rebasing it changes the native
  layout. C_scr_game / C_TribePopUpHelp: the batch 9 disagreements stand.

### Symbol-counter pads

Every header that gains or loses a name can move WIP 0x4F1440 (C_vt6251E4.cpp), WIP 0x51A2E0 (C_scr_sed.cpp) and
MATCH 0x556D50 (C_cluster_456360.cpp); `Scripts/types/sympad.py FILE 0xADDR [MAX] [N]` scans the pad right
above the marker and leaves the middle of the longest run of best counts. End state: SymPad_556D50 14,
0x51A2E0 17, a new pad of 20 before WIP 0x4F1440 (116 only at 20, 22 and 33).

### Tooling

`Scripts/types/rename.py`: castrep / vtrep report ops, `bofix --report`, bofix's char-array and embedded-member
cases, `--exclude 0xADDR` (a whole function body; batch 9's WIP 0x4F1440 / 0x561340 lines are excluded this
way), the literal-argument rule in call_compatible. `Scripts/types/autoretype.py`, `Scripts/types/sympad.py`.
`collect.py` names a synthetic pointee class after its single shared-header definition (ProgInfo was named
after a view).

### Numbers (before = main c369fa07, same scripts)

| | before | after |
|---|---|---|
| views / unmapped | 4965 / 2472 | 4932 / 2437 |
| byte-offset casts (collect.py) | 1156 | 1105 |
| pointer casts (token scan) | 14370 | 13319 (-1051) |
| `*(int*)&` | 141 | 141 |
| `(Class*)this` casts (token scan, class types) | 979 | 925 |
| header disagreements high / medium / low / info | 6 / 160 / 768 / 1461 | 6 / 157 / 656 / 1456 |
| native function stubs (build_matched) | 2537 | 2508 |

Pointer casts per group: ProgInfo -185, T5BF470 / tpnl_tim / comm / profile -106, game screen -12, rule engine
merge -18, drop-down / sound / misc fields -152, autoretype -228 / -47 / -18, AI modules + tribe map -132, C_view
slots -36, action list -75, Get_4A2060 move -29, literal arguments -13.

### Left, and what needs a decision

- The big cast owners are now real downcasts or unfolded views: C_vt61D2C0::actor_08 (355: C_vt627094 downcasts,
  U403FC0 / CC40Obj / T628FE4Obj views with slot disagreements), C_vt627094::master_08 (244: Master627428, the
  building master past C_vt620E50), target_10 (180), players_4c (99), world_41C (97: tribe-world downcasts),
  obj_6c / sim_68 (90 each), C_vt61D890::unit_04 (76: S62AUnit, the unit slot disagreements +0x118 double vs
  float, +0x200 Vector3 vs three floats).
- The action base's slots disagree with the action-list calls (slot 0 a dtor `(int)` vs `void()`, +0x2C int vs
  void, +0x30 / +0x34 float parameters vs the list's int ones): the T4061C0 / O405880 views stay.
- The draw-area classes (above), the panel-system global (`(C_cluster_49F630*)ADDR(0x66ea48)`, 74: natively a
  guest-image address, not the host g_66EA48), C_vt61DF78::drawSystem_68 (43: four draw-system clusters,
  C_cluster_45DF20 / 45EE50 / 45F5C0 / 45F8A0, one object).

## Cleanup batch 11: structural unifications, slot disagreements from the binary, WIP-touched classes (2026-12-21, branch types-clean11)

Twenty gated Source groups (`rename.py check` per group: full match.py [6728/6728], no WIP worse, check_calls 0
MATCH mismatches, native compile of the changed TUs and includers, build_matched 389/389). Folds / uncasts / renames
ran `--no-gate`, one gate per group; the symbol-counter pads were re-scanned where a group moved them
(SymPad_501120 43 -> 48 -> 39, SymPad_556D50 9 -> 17, SymPad_51A2E0 17 -> 32). No WIP moved (base vs tip, all 315
identical); none got worse.

### 1. One draw-area class, the screen rebases

- **TDrawArea** (gfx/TDrawArea.hpp) is the draw area: TField20Obj, ViewDrawArea, C_cluster_461130, C_cluster_460660,
  DmArea, T503FE0Area, T460180Call, SGWin and the TU-local draw / effect views folded. From the callers: the colour
  parameters of HLine / VLine / FillRect / FrameRect / SpanLine / Bevel* / SetPixel are `unsigned char` (the
  callers push a byte without movzx; every body still matches), the Lock / Unlock / GetDC / ReleaseDC tag is
  `const char* who` (a debug string) with `int` overloads for the callers that push its guest address; DC_38 /
  Wnd_4 are `void*` (HDC / HWND). collect.py names the class C_cluster_461130 (class_map label), so `rename.py
  fold` / `foldplan.py` take `--header FILE` for a canonical class whose header is named differently.
- **C_view derives from the panel base C_vt621F6C**: vtable 0x62CC3C is 0x621F6C's 61 slots plus the view's own
  from +0xF4 (declared in C_view now; ViewVt gone); its +0x0C..+0xF3 fields are the panel's. Panel slots
  +0x28 / +0x2C are BeginDraw_28 / EndDraw_2C, +0x24 is RedrawOverlaps_24(item, skip, arg) (0x4A0920), +0x10 takes
  `unsigned char` (base body 0x4A0780 stores it to +0xF3), +0x3C curr_child_3c is `C_vt621F6C*` (0x4A1DD0).
- **C_TribePopUpHelp : C_vt621F6C** (split-base + fold; its slot 61 SetStyle_F4 its own), **C_scr_game :
  C_vt622060** (vtable 0x624914, 87 slots; the base-part fields renamed to panel_ez's, the harvested +0x154 /
  +0x390 pointers were other objects', +0x470 modal flag declared in C_vt622060). The rebase made C_scr_game's
  own `M_4A0CD0` an override; the original calls 0x4A0CD0 directly, so the calls are written
  `C_vt621F6C::M_4A0CD0(...)`. FindPanel_49F630 returns `C_vt621F6C*`.
- Not done: C_vt62D080 / C_vt62C7CC / C_diam_map onto C_view. Their +0x108 / +0x10C / +0x110 are the world /
  player / map (C_vt62D238 / C_vt622368 / C_vt6213C0), C_view's are the views ViewObjTable / ViewWorld / ViewMap
  (127 uses, method signature disagreements). Fold those three views first.
- C_tpnl_btn (decision 2 of batch 10): kept as is. Its pointer fields are TPNL_BTN_PTR (guest 32-bit natively),
  C_pnl_btn / C_vt621F6C use host pointers; rebasing it onto C_pnl_btn changes the native layout, so the SGPnl
  casts in C_scr_game (99) stay.

### 2. One draw-system class

C_vt61DF78::drawSystem_68 is `C_cluster_45DF20*`; the palette bodies 0x45F5C0 / 0x45F6F0 are its methods (its
+0x24 palette, +0x3C mode, +0xB8 entries); C_cluster_45F5C0, C_cluster_45EE50, C_cluster_45F8A0, Cfg524F30,
Cfg52C240, T5E5CF0Cfg, S45DDB0 folded. Records unified on the way: **gfx/PaletteEntry.hpp** (PALETTEENTRY;
was T45DFPalEntry; 7 views) and **gfx/TRect.hpp** (RECT layout; 23 rect views: ViewRect, TPanelRect,
TMousePtrRect, T45DFRect, TObRect, V5D_Rect, ...). Left: TDrawArea::DrawSystem_0 is still the TU-local DDObj (the
draw_area.cpp COM calls go through DDObj's vtable names); S45EA60 / T420F20Dev / T45EF10Call / T41D7F0Draw pass
`int*` rects to Present_45EF10(TRect*). Retyping TDrawArea's rect parameters and the panel's clip_rect_24 to
TRect was tried and reverted (78 call sites pass int[4] / int* rects or take the slot's `int*`): a decision.

### 3. Unit / action slot disagreements (unit 23 -> 19, action list 4 -> 0)

Decided from the binary:
- +0x200 PathDist_48E710 takes a `Vector3` by value (the body passed `*(Vector3*)&x` on); +0xC0 SetAngle_48D470
  a float (stored to the float +0xB8); +0x118 views return float (no codegen change); +0x88 views' second
  parameter float (Set_52B330 stores it to the float +0x44; the views pass a literal 0).
- +0x1C0 / +0x1CC take a by-value **Point3i** {int x, y, z} (app/C_vt61CE24.hpp; the callers push a 12-byte struct;
  8 int-triple views folded); +0x1C4's range is float (0x48D8D0 pushes it unconverted into the finder's float);
  +0x1BC's last parameter is `char` (forwarded to the pathfinder 0x4A7900's char); +0x16C is a cdecl
  `Log_16C(char*)` (the shared empty `ret`); +0x184 returns int (0x407C00 `xor eax,eax; ret 8`).
- With those, the unit AI's unit C_vt61D890::unit_04 is `C_vt61CE24*`: S413Obj / S413Player / S413World / S62AUnit
  / S62APlayer / S62AObj folded (0x415ED0 / the +0x1AC view take float x / y; the zone getters are compared as
  unsigned char in that TU, where the original movzx's them; the canonical getters stay `char`: unsigned breaks
  MATCH 0x5671F0 / 0x5815E0 / 0x581F10).
- 13 float-triple views folded into Vector3 (fold now skips the views' implicit copy assignment); the views with
  constructors (S41A0D0Triple, V4400F0, TPt12, ...) stay: Vector3 with constructors stops a `goto` over its
  initialisation in C_vt620A64.cpp.
- The action base (vtable 0x61D2C0): +0x00 scalar deleting dtor (int flags), +0x18 returns the short type
  (0x409A00), +0x20 char, +0x2C int (0x409A10); the action list's forwarders take (C_vt627094*, float x, y, z) and
  the 0x409BD0 owner / task pointers, call the base slots, T4061C0 gone, the node's obj_0 is `C_vt61D2C0*`.
- The unit's +0x44 attribute amount and +0x1A8 regeneration carry are plain floats (the int aliases only stored 0).
- 18 more unit views folded (the net <= 1 set whose MATCH bodies keep matching).
- Left (the remaining 19): +0x23C views returning other structs (S417A40Pt-style signatures that belong to other
  slots), +0xD8 int views, Damage_78 / OrderTask_A0 / MoveTo_A8 pointer-vs-int parameters, Log_168 vs `void*`.

### 4. WIP-touched classes

- 28 fields the binary uses filled into 12 headers (`gen_headers.py --min-conf 0.6`), the 0x51F8B0 cluster typed as
  the shape class T51E7F0Entry (3 pointer fields), 77 TU-local views in WIP TUs folded (a foldplan of every
  mapped view defined in a TU with a WIP_FUNC, net <= 0 per class: VisGrid, the C_vt62C1E0 app views, T59C600Tech,
  ...; the folds that moved MATCH 0x409A80 / 0x4802A0 / 0x52DA70 / 0x5CA230, WIP 0x580290 or the native build
  left out).
- Typed coverage of the top-30 WIP-touched classes (measure.py): 12004 / 13637 -> 12503 / 13637 bytes (C_scr_game
  804 -> 1110, C_view 539 -> 690 from the rebases).

### 5. Scripted passes

uncast --all --remap and bofix after every group; autoretype rounds: C_vt61E328::master_08 T435AD0Type* (36),
TDrawArea::RowPtrs_BC, XaPriv::cb_4e9c, XaOut14::f4 (not kept: XaMemIn::p_c moves WIP 0x5F6DB0,
C_vt6222D4::field_0c MATCH 0x4A9680).

### Numbers (before = main 78e74eb5, same scripts)

| | before | after |
|---|---|---|
| views / unmapped | 4932 / 2437 | 4751 / 2344 |
| byte-offset casts (collect.py) | 1105 | 1098 |
| pointer casts (token scan) | 13287 | 12930 (-357) |
| `*(int*)&` | 141 | 143 |
| `(Class*)this` casts | 918 | 889 |
| unit / player / action-list slot disagreements | 23 / 1 / 4 | 19 / 1 / 0 |
| header disagreements high / medium / low | 6 / 157 / 656 | 0 / 157 / 617 |
| unit views left | 144 | 137 |
| typed coverage, top-30 WIP classes | 88.0% | 91.7% |

### Tooling

`rename.py fold --header FILE` / `foldplan.py --header FILE` (canonical class not named in layouts.json); fold skips
the folded views' implicit special members (copy assignment); `--no-gate` is a global option (before the op).

### Left, and what needs a decision

- The three world / player / map views of C_view (then C_vt62D080 / C_vt62C7CC / C_diam_map onto C_view).
- TRect for TDrawArea's rect parameters and the panel clip rect (a 78-site cascade through the panel slots'
  `int*` rect parameters).
- The cast owners left are downcasts or unfolded views: actor_08 (345: U403FC0 / CC40Obj fold net +59),
  master_08 (246: Master627428 is the building master past the 7 RGE master vtables; which TRIBE vtable is it),
  target_10 (166), world_41C (91), obj_6c (90: S4CGetBulk is mis-mapped to the hotkey table C_global_6645C4),
  sim_68 (88), the panel-system global `(C_cluster_49F630*)ADDR(0x66ea48)` (76, native guest address).

## Structure pass 1: engine class names (2026-12-22, branch struct1)

First of the sequential structure passes (real class names, one typed definition per class, named members and
globals, then the original file layout). Decisions (made by the user's delegate for this pass):

- **Classes get their real engine names**, reversing the earlier "keep address names" choice (docs/class_names.md
  had kept `C_vt61CE24` etc. so includes and mangled names stay stable). Evidence order: binary assert/debug strings
  (`pnl_txt::draw` -> `TTextPanel`, `TRIBE_Screen_Options`, `TribePopUpHelp`, `RGE_Game_Info`,
  `RGE_RANDOM_MAP_MODULE`), the sibling decomp refs/aoe2-decomp (only `TribeAI`, `TribePlayer`, `RGE_App` /
  `TRIBE_App`: none is the same class by evidence as one of ours), the PS2 names noted in the docs (obmanager.cpp,
  com_hand.cpp), then docs/class_names.md's descriptions. Style follows the evidence: `RGE_` / `TRIBE_` for the
  game-object, world, player, master, command and scenario classes, `T...Panel` for the panel family, `TRIBE_Screen_` /
  `TRIBE_Dialog_` for screens and dialogs (from `TRIBE_Screen_Options` and the panel-name strings "... Screen" /
  "... Dialog"), `Tribe...AIModule` / `...AIModule` for the AI modules (from the module-name strings), and `T...` for
  the engine's support objects. Where only a description exists the name is descriptive in the same style and marked
  "(inferred)" in docs/class_names.md.
- **Classes only; files keep their names.** The file layout is researched separately (docs/source_layout.md); files move
  once, later. No `rename.py class --files`.
- **Traceable:** every renamed definition carries `// vtable 0x622368 (was C_vt622368)` (vtable classes) or
  `// was C_cluster_45DF20` above it; `data/types/class_renames.json` is the {old: new} map (196 entries) for carrying
  the rename into other trees (token rename of each key; the keys are all address labels). docs/class_names.md has an
  "applied name" column.
- Views (TU-local or header partial views, address-suffixed helper classes like `C_vt622368_4A9FD0`) are not renamed;
  pass 2 folds them.

### What was done

`rename.py class OLD NEW` (`--no-gate`, identifier tokens in Source/ and the host alias TU) per class, the trace
comment, then the same token rename in the hand-written probe TUs `Scripts/matched_probe*.cpp` (they name classes;
the first gate's probe_all link failed on them), one full gate per group (`rename.py check`: full match.py, check_calls,
native compile of changed TUs and includers, build_matched with alias TU and probe_all link). 196 classes renamed: 152 from docs/class_names.md, 44 from the call graph. Scratch scripts:
scratchpad S1/ (apply.py, callgraph.py, probes.py, mkmap.py, doctable.py).

| group | classes | gate |
|---|---|---|
| A: docs/class_names.md rows | 152 | [6797/6797], 246 WIP none worse, check_calls 0, native 285 TUs, build_matched 389/389, probe_all OK, stubs 2442 -> 2442 |
| B+C: call graph (unit levels, AI modules, dialogs, scenario, sprite, panel system) | 35 + correction | same; native 215 TUs |
| D: call graph (tech, active sprites, path finder, master player) | 7 | same; native 38 TUs |
| E: call graph (address list dialog, screen base) | 2 | same; native 3 TUs |

No MATCH moved, no WIP moved, no symbol-counter pad needed re-tuning: the class names did not change codegen in any TU
(the symbol-counter TUs 0x556D50 / 0x51A2E0 / 0x501120 count names, and a rename keeps the count).

**Correction:** class_names.md recorded 0x61C524 as the move-to action. Its ctors store type 9, it reads the master's
attack graphic (+0x11C) and 0x401930 is its attack update: it is `RGE_Action_Attack`; type 1 (0x61CD2C) is
`RGE_Action_Move_To`.

**Backed off:** `C_cluster_591BC0` (the tech tree; `TRIBE_Tech_Tree` by its four genieutils TechTree arrays): its MATCH
ctor 0x591BC0 is a C++ ctor, and match.py's `find_symbol` finds ctors / dtors only through the address in the class
name (`??0C_cluster_591BC0@@`); renamed, the marker has no symbol ("missing"). The same holds for the other classes
whose matched ctor/dtor is the anchor in the name: C_cluster_411D20, C_cluster_522EB0, C_cluster_4BEC90 (none was
renamed). Decision needed: a ctor-aware find_symbol (marker followed by `X::X(` -> `??0X@@`), or keep the address name.

### Names from the call graph

`callgraph.py` lists, per address-named header class: its header base / derived classes, holders (named classes with
an `X*` / `X` field), the source classes of the functions calling its methods (catalog call edges, owners from the
MATCH/WIP definitions), and the string literals in its method bodies. A name was applied only where that context says
what the class is (a ctor's panel name, a module-name string, a vtable level, a ctor that runs a named base's body);
"used only by X" alone was not enough.

| was | applied name | evidence |
|---|---|---|
| RGE_Action_Move_To | `RGE_Action_Attack` | correction: action type 9 (ctors store type_04 = 9), reads the master's attack graphic +0x11C; 0x401930 is its attack update (class_names.md called it move-to) |
| C_vt61CD2C | `RGE_Action_Move_To` | action type 1 (load ctor: base 0x4095A0(fd, a2, 1)); Genie action numbering 1 = move-to |
| C_vt61CC40 | `RGE_Action_Missile` | action type 8; projectile action: +0x08 is the projectile (RGE_Missile_Object), +0x14 the firing unit |
| C_vt61DA40 | `RGE_Animated_Object` | unit vtable level 20 (vslots.py: 0x61DA40 between static 0x627094 and moving 0x621A28; RGE_Master_Animated_Object makes it) |
| C_vt621A28 | `RGE_Moving_Object` | unit vtable level 30 (vslots.py); calls the animated update 0x41A2C0 directly; master +0xC8/+0xCC moving/standing sprites |
| C_vt6205D0 | `RGE_Doppelganger_Object` | unit side branch type 25 (vslots.py ROLE), made by RGE_Master_Doppelganger_Object |
| C_vt621200 | `RGE_Master_Static_Object` | type-10 master record; header already "engine: RGE_Master_Static_Object" (base of the chain 10..80, DAT load order 0x4781E0) |
| C_cluster_525610 | `RGE_Sprite` | sprite (graphic) record: loads ".shp" frames, text load "%s %s %d %hd ..." = DAT graphic fields; held by RGE_Static_Object / RGE_Action / RGE_Task |
| C_cluster_49F630 | `TPanelSystem` | the panel system (global 0x66EA48): FindPanel / SetCurrentPanel / DestroyPanel by panel name, "%s.pal"; base of every screen lookup |
| C_vt61E15C | `RGE_Color_Table` | colour-remap table (data\shadow.col, 256-entry nearest-colour map), held by RGE_Player |
| C_cluster_49B030 | `RGE_Object_Manager` | "LOGOBMANAGER" log name (PS2 obmanager.cpp, object & zone management); called by RGE_Static_Object / RGE_Action_Object / RGE_Map |
| C_vt620A64 | `RGE_Unit_Group` | unit group: formation path at +0x130, group order records +0x34C; 116 methods driven by RGE_Command (48 call sites) |
| C_vt629C38 | `TacticalAIGroup` | tactical AI unit group (ctor 0x56F9C0), list sentinel inside TribeTacticalAIModule +0xA1C; "Tasking group to attack targetID=%d" |
| C_vt61D608 | `AIModule` | AI module base (ctor 0x411450(name, id, player)); Build/Diplomacy/Emotional/Information/Resource/Strategy/Tactical/Trade AI derive from it |
| C_vt61D328 | `BuildAIModule` | "Build AI" module (id 0x3E9), base of TribeBuildAIModule |
| C_vt61D460 | `DiplomacyAIModule` | "Diplomacy AI" module (id 0x3EB) |
| C_vt61D4A0 | `EmotionalAIModule` | "Emotional AI" module (id 0x3EC), six emotion levels |
| C_vt61D4E8 | `InformationAIModule` | AI module id 0x3ED (ctor 0x4107F0), base of TribeInformationAIModule ("InfAI") |
| C_vt61D6C8 | `StrategyAIModule` | AI module id 0x3F0 (ctor 0x411980), base of TribeStrategyAIModule |
| C_vt61D704 | `TacticalAIModule` | AI module id 0x3F1 (ctor 0x4119E0), base of TribeTacticalAIModule ("TacAI") |
| C_vt61D7C0 | `TradeAIModule` | "Trade AI" module (id 0x3F2) |
| C_vt6225E0 | `TDialogPanel` | dialog base (ctor 0x4B0F30 over panel_ez, frame 0x4B0FA0); every "... Dialog" panel and the Vote / MP dialogs derive from it |
| C_vt61EAD8 | `TRIBE_Dialog_About` | "About Dialog" |
| C_vt61EEA0 | `TRIBE_Dialog_Config` | "Config Dialog" (ctor 0x447E00) |
| C_vt61F084 | `TRIBE_Dialog_Diplomacy` | "Diplomacy Dialog" (ctor 0x449290) |
| C_vt61F268 | `TRIBE_Dialog_Help` | "Help Dialog" (ctor 0x44B400, empires.hlp) |
| C_vt61F5B8 | `TRIBE_Dialog_Menu` | in-game "Menu Dialog" (ctor 0x44BD30) |
| C_vt61F900 | `TRIBE_Dialog_Player_Name` | "PlayerName Dialog" (ctor 0x44CBD0) |
| C_vt61FB64 | `TRIBE_Dialog_Scenario_Menu` | "Scenario Menu Dialog" (ctor 0x44D1B0) |
| C_vt61FD48 | `TRIBE_Dialog_Send_Message` | "Send Message Dialog" (ctor 0x44D7E0) |
| C_vt61FEAC | `TRIBE_Dialog_Send_Quick_Message` | "Send Quick Message Dialog" (ctor 0x44EE00) |
| C_vt62AC80 | `TRIBE_Dialog_Objective` | "Objective Dialog" (ctor 0x58EA60) |
| C_vt623E5C | `RGE_Scenario` | scenario object: sixteen player slots with names, version float +0x18EC, per-player "%s%s.ai" / "%s%s.per" / "%s%s.cty" files and the "%s.bmp" instructions bitmap; ctors 0x4CD4D0 / load 0x4CD5C0 |
| C_vt62C47C | `TRIBE_Scenario` | derives the scenario (ctor 0x5C0AA0 over 0x4CD4D0): per-player limits, 16x16 diplomacy cells; 36 call sites from TRIBE_Screen_Sed |
| C_vt623E50 | `RGE_Scenario_Header` | versioned record (+0x08 version 2, +0x10 string) built from the scenario (ctor 0x4CD260) or the file (0x4CD320); read by RGE_Base_Game before a scenario loads |
| C_vt62C470 | `TRIBE_Scenario_Header` | derives RGE_Scenario_Header (copy ctor 0x5C0950, load 0x5C09E0) with +0x14 / +0x18 |
| C_vt62B450 | `TRIBE_Master_Player` | ctors run the RGE_Master_Player bodies 0x497DA0 / 0x497E90, then vtable 0x62B450; factory overrides 0x59B8A0 / 0x59BA00 make the tribe types 0x46 / 0x50 / 0x0F |
| C_vt62094C | `RGE_Tech` | tech (effect) table: ctor 0x462500 reads the tech count, each tech's name and effect list; text ctor 0x462670; effect applier 0x4629C0 |
| C_vt62AF98 | `TRIBE_Tech` | derives RGE_Tech (0x595A90 runs 0x462500, then vtable 0x62AF98); applies tech-tree effect types 0x66 / 0x67 to a player |
| C_vt61DDB0 | `RGE_Active_Sprite_List` | per-object sprite list (ctor 0x41A420, owner from 0x527500); load 0x41A480 reads sprite records by kind byte through slot +0x30 |
| C_vt61DE70 | `RGE_Active_Sprite` | one drawn graphic (ctor 0x41AC60: graphic + random start frame; save 0x41ADD0 writes kind and graphic id) |
| C_vt61DEB8 | `RGE_Active_Animated_Sprite` | derives the active sprite (ctor 0x41B020 over 0x41AC60, load 0x41B190 over 0x41AD20) and adds the animation state |
| C_vt6222D4 | `RGE_Path_Finder` | A* tile search on the 255-wide tile grid (0x4A83B0), ~0xCE63C-byte state; 6 call sites from RGE_Action_Object |
| C_vt61ECBC | `TRIBE_Dialog_Address_List` | "Address List Dialog" (ctor 0x4477D0 over the dialog base 0x4B0F30; registry "name - addr" lines) |
| C_vt622F54 | `TScreenPanel` | screen base over panel_ez (ctor 0x4B9B30 runs 0x4A2370, 87 slots): the achievements, campaign editor and main error screens build on it |

### Tooling: label -> source name

data/class_map.json / data/function_map.json keep their binary labels (`C_vt622368`). `Scripts/types/classnames.py`
loads them with the labels translated through data/types/class_renames.json (`CN.class_map(root)`,
`CN.function_map(root)`, `CN.R(label)`); collect.py (classes keyed by source names, view-name prefixes matched in both
spellings: `C_vt622368_4A9FD0` still maps to RGE_Player), infer.py, vslots.py (hierarchy tables), measure.py,
gen_headers.py, fieldaccess.py and rename.py's fold chain use it; lookup.py accepts a source name. Without it collect.py
lost the authoritative header of every renamed class (unmapped views 2345 -> 2465, measure.py's unit numbers 0).
Regenerated with the new names: docs/type_layouts.md, docs/inferred_layouts.md, docs/inferred_vs_source.md,
docs/unit_vtable.md, docs/player_vtable.md, data/types/unit_vslots.json, data/types/player_vslots.json (pure renames).

### Numbers (before = main c1874774, same scripts)

| | before | after |
|---|---|---|
| match.py | [6797/6797], 246 WIP | [6797/6797], 246 WIP |
| address-named header classes (C_vt / C_cluster / C_global) | 333 | 172 |
| structure_report: header-class / view / free MATCH bodies | 5722 / 344 / 731 | 5722 / 344 / 731 |
| structure_report: names defined in >1 file, native weak stubs | 13, 2751 | 13, 2751 |
| measure.py: views / unmapped / byte-offset casts / pointer casts | 4752 / 2345 / 1098 / 12887 | 4752 / 2345 / 1098 / 12887 |
| measure.py: unit views left, actions on the action base | 137, 33/33 | 137, 33/33 |
| measure.py: header disagreements info / low / medium | 1369 / 617 / 157 | 1351 / 624 / 161 |

The structure numbers do not move: this pass changes names, not layouts. measure.py's header-disagreement counts move a
little because infer.py's view-to-class resolution by name now sees the source names.

### Left address-named (172 header classes), by module

- app (19): the RGE action types 3 / 4 / 5 / 0xA / 0xC / 0xD / 0x15 (C_vt61C71C, C_vt61C800, C_vt61C8E4, C_vt61C62C,
  C_vt61D1D8, C_vt61C9D4, C_vt61CB58): only the type code is known, and the Genie numbering tables (enter / explore /
  gather / bird / transport / guard / make) were not checked against the bodies; the build-plan item classes
  (C_vt61D320 / 61D324 / 61D380) and the AI helpers C_vt61D384 (ConAI-related, but the ConAI module base is the view
  T_40B6B0), 61D4E0 / 61D4E4 / 61D524 / 61D5A8 / 61D604 / 61D6C4, C_vt62A628, C_global_662C70 (unit-AI target scorer),
  C_cluster_405790 / 41A150: no name-bearing context.
- sim (54): the TRIBE action codes without a verified name (0x6B, 0x6C, 0x79, 0x7A, 0x7B, 0x7C, 0x7D, 0x83, 0x84, 0x85,
  0x86, 0x87, 0x88, 0x95: C_vt6280B4 .. C_vt629374); C_cluster_591BC0 (backed off, above), C_cluster_411D20 /
  C_cluster_522EB0 (ctor found by the class-name suffix); the tech-tree / research helpers (C_cluster_58F260, 5942E0,
  594060, 593D30, 595540 / 595560), the AI players' data (C_cluster_55FA40, 55FF90, 560BE0, C_global_751A28,
  C_vt629B70 strategic-number table), C_vt627D48 / 627D4C ("tribe static" vtable level, no name string), C_vt62B024 /
  62B214 / 62B224 / 62B4E8 / 62C7CC, the sound helpers C_cluster_520170 / 520720 (wave object) / 5207B0, and the
  small math / list clusters.
- ui (40): views of named classes (C_cluster_472AA0 / 472E50 of THotkeyTable, C_cluster_4AF360 / 4AF870 of
  TButtonPanel, C_cluster_4B7720 of TMessagePanel, 4B8B20 of TScrollBarPanel, 4BAE20 / 4BD5A0 of TTextPanel /
  TListPanel: pass 2 folds them); C_vt62694C (the "scr_stms" screen: no class string), C_vt623C5C (editor panel that
  opens the object / terrain list dialogs), the scroll panels C_vt6230B0 / 6231A4, the formation / path / quadtree
  clusters (C_cluster_483790, 4872D0, 489C60, 4A6990), C_cluster_4BEC90 (ctor suffix), generic containers
  (C_vt621EC8 list, C_vt621ECC pointer array, C_vt620BF8 row buffer) and helpers.
- gfx (10): C_vt61F3CC / C_vt61F71C (dialogs whose panel name is a ctor argument), the formation classes
  (C_cluster_465B10 layout, 469570 path, 469D80), C_cluster_4412B0 / 441B40 / 443970 / 45DAB0 / 462B50.
- game (8): the comm helpers C_cluster_42A9F0 / 4328E0 / 436E30 (player tracked-object list) / 437410 / 438ED0 / 439840,
  C_vt61E8C0, C_vt61E9CC.
- engine-late (2): C_cluster_42E3E0 / 42E650.
- types (39): generated headers of small clusters (Source/types/...): no context beyond their callers.

### Left, and what needs a decision

- Ctor-aware symbol lookup in match.py (and the `_ADDR`-keyed tools: rename.py's gate, check_calls), so classes whose
  matched ctor/dtor is found through the class-name address can take their engine names (C_cluster_591BC0 first).
- The RGE action types 3 / 4 / 5 / 0xA / 0xC / 0xD / 0x15 and the 14 unnamed TRIBE action codes: name them from the
  DAT task records (which unit classes carry which action type) or the bodies, not from numbering tables alone.
- Comments: renamed classes are still called by their old names in comments and in the header lead lines
  (`// C_vt61D890 — ...`); the trace line keeps them traceable. A comment pass could rewrite them.
- Files: every renamed class still lives in its address-named file (Source/ui/C_vt622368.hpp declares RGE_Player)
  until the file-layout pass.

## Structure pass 2: names finished, views folded, members / globals / methods named (2026-12-22, branch struct2)

Second structure pass. Decisions given by the user's delegate: a constructor-aware symbol lookup, then the blocked
class names; action names from the DAT task records, not from numbering tables; a comment pass; files keep their
names. Then, in order: fold TU-local views into the named classes, name members from usage, name globals, name
methods. Every group gated (full match.py with no WIP worse, check_calls 0 MATCH mismatches, native clang of the
changed TUs and their includers, build_matched.sh with the PE alias TU and probe links), committed per group.
Scratch scripts: scratchpad S2/ (foldcls.py, memberbatch.py, members.py, mem_copy.py, vslotnames.py, methods.py,
addr2glob.py, gnames.py, dattab.py, tu.py, cmplogs.py).

### 1. Constructor-aware symbol lookup; the blocked class names

- `Scripts/match.py` `find_symbol`: when no symbol carries the marker's address, `xtor_markers()` (a scan of every
  MATCH/WIP marker in Source/ followed by `X::X(` / `X::~X(`) gives the class and kind, and the obj's only
  `??0X@@` / `??1X@@` symbol is the body (with overloads: the one at the marker's position among the class's
  ctors in that file). check_calls, lookup, permute, guided_search, wip_triage and the c2 tools all go through
  find_symbol. `Scripts/check_calls.py`: a call to `??0X@@` / `??1X@@` is now checked when X has exactly one marked
  ctor / dtor (73 more relocations checked, 0 mismatches); before, every ctor/dtor call was skipped.
- Applied: `C_cluster_591BC0` -> `TRIBE_Tech_Tree` (the four genieutils TechTree arrays, pass 1),
  `C_cluster_522EB0` -> `TClipSpan` (the name its typedefs already used; the two typedefs are gone, and 0x51A2E0's
  SymPad went 10 -> 11 enumerators to keep its 4 / 5), `C_cluster_4BEC90` -> `TFileReader` (inferred: a 0x104-byte
  path, open flag, CRT fd and length; open / seek / read / close). Left: `C_cluster_411D20` is the VC6-only ctor
  view of `UnitAIModule` (its 0x411D20 ctor needs the view's own EH layout); it is a fold, not a rename.

### 2. Action classes named from the DAT action types

The task record's +0x06 (`RGE_Task::id_06`) is the DAT task's action type; the factories `RGE_Action_List::Make_405B70`
and `C_vt6289FC::Make_545850` switch on it and build the action classes, whose ctors store the class's own type word
at +0x04. `dattab.py` parses the world's task-list table in game/data/empires2.dat (the per-unit-id table that
0x5E43F0 loads: count, then per id a present byte and a 0x3B-byte record list) and lists which unit ids carry each
action type. Names from the openage / AGE format tables, checked against those units and the bodies:

| was | code | applied name | evidence |
|---|---|---|---|
| C_vt61C71C | 3 | `RGE_Action_Enter` | TRIBE factory 0x545850 case 3 (task +0x06 = DAT action type); DAT: 315 task records, targets class 20 (transport boat) / 3 (building) = garrison ("Enter") |
| C_vt61C800 | 4 | `RGE_Action_Explore` | RGE factory 0x405B70 case 4; no DAT task carries 4 (made by the unit command 0x436690); format tables: explore (inferred) |
| C_vt61C8E4 | 5 | `RGE_Action_Gather` | 0x405B70 case 5; DAT: 21 records (targets fish classes 5 / 31 / 33, resource units) |
| C_vt61C62C | 0xA | `RGE_Action_Bird` | 0x405B70 case 10; DAT: units 96 / 544 only (the hawks) |
| C_vt61D1D8 | 0xC | `RGE_Action_Transport` | 0x545850 case 12; DAT: units 250 / 533 / 545 (boats); made by the unload-at-point command 0x436900 |
| C_vt61C9D4 | 0xD | `RGE_Action_Guard` | 0x405B70 case 13; DAT: 146 records, military units |
| C_vt61CB58 | 0x15 | `RGE_Action_Make` | 0x405B70 case 21; DAT: units 50 / 199 (farm, fish trap) |
| C_vt6280B4 | 0x6B | `TRIBE_Action_Auto_Convert` | 0x545850 case 107; DAT: units 159 / 594 (herdables: "get auto-converted") |
| C_vt628528 | 0x6C | `TRIBE_Action_Discovery` | 0x545850 case 108; no DAT record; format tables only (inferred) |
| C_vt628608 | 0x79 | `TRIBE_Action_Deselect_When_Tasked` | 0x545850 case 121; DAT: units 50 / 199; body 0x541080 deselects the selected unit |
| C_vt6286E8 | 0x7A | `TRIBE_Action_Loot` | 0x545850 case 122; DAT: villagers / scouts on class 3 / 40 / 41 (buildings, piles) |
| C_vt628998 | 0x7B | `TRIBE_Action_Housing` | 0x545850 case 123; no DAT record; format tables only (inferred) |
| C_vt628E24 | 0x7C | `TRIBE_Action_Pack` | not in the factories: 0x537880 makes it for master class 0x36 (unpacked siege) with no target in range |
| C_vt629294 | 0x7D | `TRIBE_Action_Unpack_Attack` | 0x545850 case 125; 0x537880 makes it for class 0x33 (packed unit) with a target; DAT: the packed siege units |
| C_vt628D40 | 0x83 | `TRIBE_Action_Off_Map_Trade` | 0x545850 case 131; DAT: units 128 / 204 / 436 / 733 (trade carts / cogs) |
| C_vt628C60 | 0x84 | `TRIBE_Action_Pickup` | 0x545850 case 132; DAT: monks (125 / 163 / 177) with target unit 285 (relic) |
| C_vt629374 | 0x86 | `TRIBE_Action_Transform` | not in the factories: command 125 (0x58D470 -> 0x537CD0); body hands the owner's master table[+0x40] to the unit's set-type slot +0x5C |
| C_vt628280 | 0x87 | `TRIBE_Action_Kidnap` | 0x545850 case 135; DAT: scouts / light cavalry (448 / 546 / 575 / 577) with target class 4 (civilian) |
| C_vt628A9C | 0x88 | `TRIBE_Action_Deposit` | 0x545850 case 136; DAT: monks with relic (286, 300..309) with target unit 104 (monastery) |
| C_vt628FE4 | 0x95 | `TRIBE_Action_Shear` | 0x545850 case 149; no DAT record; format tables only (inferred) |

Left: C_vt628448 (0x85 = 133): not in a factory, no DAT record; 0x5377F0 makes it for masters with +0x1B0 == 3 and a target; it walks to the target (range 2) and hands it to the unit's slot +0x338. AGE says "Charge Attack", openage "PICKUP_133" (they disagree); the body names neither: left address-named.

### 3. Comment pass

842 mentions of the old address labels (and the other renamed keys of data/types/class_renames.json) in 422 files'
comments became the engine names: lead lines (`// RGE_Player — vtable class 0x622368 ...`), field comments,
"view of ..." notes. Not touched: file names in comments (`ui/C_vt622368.hpp`), the one trace line per class
(219 classes, one each: `// vtable 0x... (was ...)` / `// was ...`).

### 5. Views folded into the named classes

- **Duplicates first** (structure_report.py --dups, 13 -> 2): the generated `Source/types/` headers that repeated a
  hand header were replaced by it (C_cluster_524360, VisBits; TZoneMapData's generated header was the zone *list*,
  now `TZoneMapList` from engine-late/C_zonemap.hpp; C_cluster_498AD0's one declaration agrees on `int`;
  T5836B0Units); the local `M401930` master view was folded into `RGE_Master_Combat_Object` (cls_16,
  fog_visibility_6d, projectile_144); `Ctor_40A480` (the build-AI ctor body run by TribeBuildAIModule's ctor) is a
  `BuildAIModule` method and types/app/T_40A480.h is gone; views that only shared a name were renamed (the 0x34-byte
  path list `PPath_4A7900`, the 0x10-byte player tech `T102CPlayerTech` - its `new` is 0x10 bytes while the
  generated T59C600Tech is a merge of several objects -, the ctor-call views `TMasterLoadCall50/70`). Left: the two
  in the host PE-alias TU (T48B3C0, TInputPanel), which declares the binary's mangled shapes on purpose.
- **Folds** (`foldcls.py CLASS`): the views collect.py maps to a named class, rated by foldplan.py; the foldable
  ones folded in one `rename.py fold`, then `uncast --all --remap` over the TUs that see a changed file; the uncast
  edits are undone in any TU where a WIP got worse; the fold is kept when the touched files' pointer casts do not go
  up and no WIP of a touched TU is worse (else views are tried one at a time and the bad ones backed off). Classes
  whose mapping came only from shared base methods were skipped (RGE_Action_Bird's 20 "views" are base-action
  views, TRIBE_Screen_Options' 46 are dialog-base views).

| class | views folded | views | casts in the touched files |
|---|---|---|---|
| RGE_Player | 19 | P6203EC, S537C90Owner, T4080A0Owner, T435170Owner, T53E9B0Player, T5415A0Player, T542B80Player, T5A9C40Plr, T5CE6E0Player, T5E9D50Player, TAchDrawPl, Own532F10, P54CDE0, T585C50Owner, T5B5CB0Player, T5BEC70Player, T5CA230Player, T408370Owner, P416100 | 2132 -> 2132 |
| RGE_Action_Object | 11 | O416D50, T54C060Unit, T548BC0Obj, T628E24Unit, U54CFB0, U5449D0Obj, U406830, T53F670Obj, T546CC0Obj, T6290C4Unit, G62C7CCObj | 440 -> 433 |
| VisGrid | 7 | Map55E640, S62AMap, ScoreExplore5C30C0, T5DDB50Target, T628FE4Vis, TB5Obj88, ViewVisMap | 856 -> 856 |
| T49AD80List | 7 | AttachList627428, GarList52E420, List537610, S52AE20A, S531B00Node, T53ECA0Group, T583930Units | 823 -> 806 |
| RGE_Sprite | 6 | CC40Sprite, G41A760, S406830, T48F6A0Sub, T48F860Sub, T526430 | 373 -> 370 |
| RGE_Map | 4 | Map531470, Map531960, Map55F850, T48DA30Map | 992 -> 992 |
| TPanel | 3 | T4A1440Field40, T4A1440Obj, T4BBCE0Sub | 136 -> 135 |
| TDrawSystem | 3 | T41C330Map, TDraw4208F0, TDrawFC0 | 804 -> 803 |
| RGE_Static_Object | 2 | U531BF0, T52BDA0 | 780 -> 780 |
| RGE_Master_Static_Object | 2 | T542B80Master, T48CAE0Unit | 274 -> 274 |
| TChatLog | 2 | T41C330G524, T41EB60Obj | 804 -> 804 |
| RGE_Action_List | 2 | L4090D0, B4058E0 | 23 -> 22 |
| TCommunications_Handler | 2 | S4647C0App, S664520App | 646 -> 641 |
| TribePopUpHelp | 2 | T4A1160, T4A1440 | 14 -> 14 |
| TDebugLog | 2 | B410850, T440A90 | 16 -> 16 |
| RGE_Color_Table | 2 | O5AADPal, TTechCiv | 260 -> 259 |
| TRIBE_Building_Object | 1 | Vt627428G | 531 -> 531 |
| RGE_Game_World | 1 | W416100 | 100 -> 100 |
| TRIBE_Game | 1 | W531BC0 | 531 -> 531 |
| RGE_Active_Sprite_List | 1 | T41A820 | 2 -> 2 |
| RGE_Base_Game | 1 | G7E60Game | 78 -> 78 |
| TRIBE_Screen_Game | 1 | T59D370Main | 383 -> 382 |
| RGE_Animated_Object | 1 | C_vt61DA40_InitUnit | 12 -> 12 |
| TRIBE_Player | 1 | T5C1A50Player | 105 -> 99 |
| RGE_Sound | 1 | T5BB_Obj | 3 -> 3 |
| TRIBE_Master_Building_Object | 1 | T6205D0Master | 14 -> 14 |
| TRIBE_Screen_Achievements | 1 | T4D30E0Vt | 31 -> 30 |
| TMessagePanel | 1 | S4B6AAVT | 21 -> 19 |
| T5836B0Units | 1 | G4090D0 | 14 -> 14 |
| RGE_Tech | 1 | Tc462500 | 6 -> 6 |
| S58A780 | 1 | Tr58A810 | 19 -> 19 |
| RGE_RANDOM_MAP_MODULE | 1 | T4BF1C0 | 0 -> 0 |
| S4BEF50 | 1 | T4BEFD0 | 0 -> 0 |
| S4781E0Entry | 1 | Snd533B00 | 519 -> 519 |
| AIModule | 1 | T4114F0 | 0 -> 0 |

95 views in 35 classes (first batch: the 25 most-mapped classes plus RGE_Player, 67; second batch: the other 232 classes, 28). Nothing kept for TribeMainDecisionAIModule, TribeTacticalAIModule, BuildAIModule, RGE_Moving_Object, TAIRuleEngine, TZoneMapData, THotkeyTable, RGE_Combat_Object, TEasy_Panel and most of the small classes.

  Most candidate views are refused by fold itself (members past the class, slot signatures that differ, ctors in
  the view, a field typed differently: `unsigned char` vs `char` at the same offset), or break a body when the
  canonical header enters a TU: the known ones (M6213Zone 0x4829F0, TArrUnitRef / TArrZoneRef 0x49A6F0 / 0x49A920 /
  0x49AAD0, U4093F0, U403490), and the symbol-counter TUs (0x556D50, 0x51A2E0, 0x561340).

### 6. Members named from usage

1758 placeholder fields (`field_xx`, `f_xx`, `fxx`, `bxx`, `wxx`, ...) in 132 named classes. Evidence collected by
script, one name per evidence item, the `_<offset>` suffix kept as the codebase does (members.py, mem_copy.py):
the field is a pointer to a named class (269: `panel_7e4`, `master_868`, `color_table_158`, `command_queue_15ec`,
`screen_game_149c`), it is cast to a named class pointer in the class's own method bodies (18: `TPanel*` fields
used as `TTextPanel*` / `TDropDownPanel*` / `TRIBE_Panel_Button*`, `RGE_View` +0x190 / +0x194 `clip_span_*`), or a
method copies it to / from a named member (29: TRIBE_Panel_Object's cached unit fields `hp_88c`, `owner_920`,
`line_of_sight_910`, `attribute_amount_held_874`, ...; action targets `world_x_5c`). Conflicts skipped (RGE_Path_Finder
+0x10 is typed `RGE_Game_World*` but cast to `RGE_Static_Object*`). Getter / setter names gave nothing usable: the
getters are themselves placeholders (`Get9BF_421740`). 306 applied in one gate by `memberbatch.py` (rename.py's
member scan for all renames on one AST per TU); list in data/types/member_renames_struct2.json. DAT field names
were not needed: the master classes' fields are already in DAT order with names.

### 7. Globals

- **ADDR(0x...)**: 636 of the 639 uses (325 addresses) are named, typed externs (`addr2glob.py`), declared in
  Source/globals.hpp with the evidence as a comment: strings and buffers as `char[]` named from their contents
  (`g_str_status_screen_64D90C`, `g_str_c_fps_txt_64D59C`), scalars typed from their reads (`g_log_fps_66457C`:
  the LOGFPS switches; `g_fps_log_664580`: the fopen'd c:\fps.txt; `g_low_memory_664538`; `g_lang_dll_664510`;
  `g_DPSPGUID_TCPIP_62E3B8`: {36E95EE0-8577-11CF-960C-0080C7534E82}; unknown ones keep `g_<addr>`), the four
  .rdata float constants as `g_flt_*` (literals changed 0x4A8240's code), the panel system / game / comm pointers
  through their existing header externs, the window-setup IAT calls as `dllimport` calls (CreateMutexA,
  GetLastError, ReleaseMutex, IsIconic, SetForegroundWindow, GetLastActivePopup, BringWindowToTop, ShowWindow,
  SendMessageA, CloseHandle, LoadIconA, RegisterClassA). Left: 0x7DF (a resource id), 0x41D670 (the window
  procedure's address), 0x61C2F0 (FindWindowA's IAT slot: its declaration in the TU takes pointers and the call
  passes ints). check_calls found one case where the source order matters: VC6 emits 0x4A8240's two float
  multiplies in the other order once both are symbols; the source is written so the loads match the original.
  0x4F1440's SymPad 20 -> 16 (the TU gained globals.hpp).
- **Native plumbing**: build_matched.sh seeds and syncs any `g_<name>_<addr>` global from the image (it matched
  only `g_<addr>` / `g_pfn_` / `g_vt_`), so the descriptive names keep their image contents natively.
- **Hex-named globals**: the 16 addresses whose declarations type them as one named class got that class's name
  (`g_panel_system_66ea48`, `g_game_6645c4` for g_6645c4 / g_6645C4, `g_comm_handler_664520`,
  `g_object_manager_66db74`, `g_chat_log_664524`, `g_saved_game_list_66450c`, `g_mouse_pointer_66db7c`,
  `g_occ_grid_772278`, `g_sound_mixer_7407e0`, `g_world_7409f4`, `g_player_7409ec`, `g_ai_rule_engine_7409f0` /
  `_741f6c`, ...; data/types/global_renames_struct2.json). Left: 742 addresses with only `g_<addr>` names (no typed
  evidence), and 3 addresses whose spellings meet in one file (g_app_6645c4 & co., g_ej_741f58, g_ej_741f5c).

### 8. Methods

763 placeholder methods with bodies on named classes. 50 named (data/types/method_renames_struct2.json): 42 from
their vtable slot (the class's own vtable; related vtables - same slot functions at >= 40% of the indices - give
that slot exactly one non-generic name: `RGE_Player::Update_4AC440`, `InitAI_4AAFC0`,
`TRIBE_Building_Object::Kill_52DB60`, `SetLocation_5308A0`, `RGE_Combat_Object::Update_435AD0`, ...), 8 forwarders
named after their callee. The 7 RGE_Action_Object slot names (Tick, Ungarrison, GetVisibility, ...) were backed
off: each moves 55+ MATCH bodies.

### Numbers

Before = main 8f63d24a, after = struct2 tip, same scripts (collect.py / infer.py re-run first).

| | before | after |
|---|---|---|
| match.py | [6797/6797], 246 WIP | [6797/6797], 246 WIP (none worse) |
| check_calls | 0 mismatches, 38927 relocations checked | 0 mismatches, 39613 checked (ctor/dtor calls, named globals) |
| measure.py: views / unmapped / byte-offset casts / pointer casts / `*(int*)&` | 4752 / 2345 / 1098 / 12887 / 142 | 4650 / 2341 / 1100 / 12293 / 145 |
| measure.py: unit views left | 137 | 133 |
| measure.py: header disagreements info / low / medium | 1351 / 624 / 161 | 1333 / 624 / 156 |
| structure_report: header-class / view / free MATCH bodies | 5722 / 344 / 731 | 5719 / 347 / 731 |
| structure_report: names defined in >1 file | 13 | 2 |
| structure_report: placeholder fields (field_XX) / methods (M_xxxxxx) / unnamed slots in headers | 812 / 848 / 525 | 660 / 808 / 520 |
| native weak stubs (build_matched) | 2442 | 2426 |
| address-named header classes (C_vt / C_cluster / C_global) | 173 | 150 |
| ADDR(0x...) uses | 639 | 3 |
| `g_<addr>` uses / distinct names | 11461 / 793 | 6446 / 794 (ADDR conversion added ~50 `g_<addr>`; 16 typed ones renamed) |

The view count falls by 102 (95 folded, the rest from the duplicate cleanup). Pointer casts fall by 594: the
folds' uncast step and the ADDR conversion (`(char*)ADDR(...)` became a plain array name).

### Left, and what needs a decision

- **Folds**: 2341 unmapped views are left, and the mapped views the planner refused. The planner refuses most (a member past the
  class, a slot signature that differs, a view ctor, `char` vs `unsigned char` at one offset), and the symbol-counter
  TUs (C_scr_sed.cpp 0x51A2E0, C_cluster_55FA40.cpp 0x561340, 0x556D50) move when a canonical header enters them.
  The next useful step is per-class: give the class the members the refused views need (into pads, from the
  binary's access types), then refold.
- **Members**: 1452 placeholder fields of named classes have no evidence the scripts accept (most are ints read
  and written only inside their own class). Getter names are placeholders too (`Get9BF_421740`); naming those
  getters and fields needs reading the bodies.
- **Globals**: 742 addresses are still only `g_<addr>`; the game object has several per-TU spellings (g_app_6645c4,
  g_app5A2800_6645C4, g_tpnl_inv_6645C4, ...) typed as different views; they can merge into g_game_6645c4 once
  those views fold into TRIBE_Game. 0x61C2F0 (FindWindowA's IAT slot) stays an ADDR: the TU's FindWindowA takes
  pointers, the body passes ints (a cast would be added).
- **Methods**: 713 placeholder methods left. Needs a decision: RGE_Action_Object's slot names (Tick_407B40,
  Ungarrison_52AF30, GetVisibility_407B50, TargetId_407BA0, IsOther_407BE0, AttackPoint_407C30,
  IsVisiblePlayer_407B80) each move 55+ MATCH bodies when applied (not diagnosed: likely another declaration of the
  old name in the unit family that the AST rename does not reach); they are left as M_.
- **Classes**: C_cluster_411D20 (the UnitAIModule ctor view) and C_vt628448 (action type 0x85 = 133, whose name
  the two format tables disagree on and the body does not settle) keep their address names; the two duplicate
  names in the host PE-alias TU stay by design.
- `data/types/*_struct2.json` record every applied member / method / global rename (old -> new, evidence) for
  carrying them into other trees.

## Structure pass 3: original TU layout (2026-12-22, branch struct3)

Third structure pass: the .cpp files become the original translation units of docs/source_layout.md (link
order from data/source_layout.json). Decisions given: move high and medium TUs, low ones after a boundary
check; names from evidence, else a lowercase engine-style guess from the TU's class, else `tu_<addr>.cpp`;
keep the module directories; the /Od object gets per-file flags; Step 0 tooling first. One TU (or the bulk of
pure renames) per commit, each gated by `Scripts/tu_gate.sh` (full match.py with the MATCH count unchanged and
no WIP worse, check_calls 0 MATCH mismatches and no fewer functions checked, native clang of the new and
shrunk files, build_matched.sh with every probe, structure_report). Scratch: scratchpad S3/ (state.py,
names.py, plan_names.py, edges2.py, datarefs.py, split230.py, padscan.py, batch.sh / apply.sh).

### Tooling

- `Scripts/tu_move.py` (Appendix A grown up): chunks keep their #if/#else nesting, macros (per condition),
  optimize and intrinsic state, a per-configuration body (`#ifdef MATCHED_NATIVE` head `#else` head `#endif`)
  and an unmarked caller written right after its marked inline helper; declarations go first in source
  order, deduplicated; repeated prototypes and variadic spellings are folded, a later `extern "C"` of a
  C++-declared callee loses the linkage; same-directory includes are respelled from Source/; a file that keeps
  functions gives only the unmarked functions / prototypes the moved code needs (all types, an `extern`
  for a variable it keeps), and gets prototypes for moved free functions it still calls (and the reverse);
  a sole whole source is a `git mv`; `--keep` leaves edge functions; `--tu` writes `path` / `path_name` /
  `path_left` into data/source_layout.json.
- `Scripts/tu_gate.sh`, `Scripts/tu_paths.py` (Source/link_order.txt, file fields of parked/rematch.json),
  `Scripts/tu_prune.py` (drops TU-local records a file no longer uses that another file also defines).
- `Scripts/match.py`: per-file flags from a `// VC6_FLAGS:` line; compile_tus groups by flags; read_coff (and
  check_calls.py) cut a non-/Gy .text at the next function symbol. c2.py / prioscan / pickwhatif /
  guided_search use the file's flags.
- `Scripts/build_matched.sh`: -O0 for a VC6_FLAGS /Od file; incremental compile (clang -MMD); probes link
  the merged TU holding their class with weak stand-ins (`Scripts/matched_probe_link.py`); guest storage only
  for `g_*` no matched object defines.
- `Source/crt/crt_callees.hpp`: one declaration per CRT callee and parameter list (185). Including it whole in
  a merged TU contradicted `extern "C"` declarations of class headers (C2732), so the mover folds the TUs'
  own prototypes instead; the header is the reference set for a later unification.
- Same-name TU-local views with different layouts in files that merge: the scan found none by record/typedef
  name (one identical inline helper); the one that did surface (S4654A0, TU086) is listed below.

### Result

| | before (bd68698c) | after (struct3 tip) |
|---|---|---|
| TUs | 295 | 296 (TU230 split, TU230b) |
| TUs placed as one file | 0 | 270: 133 `git mv`, 97 merges of 2..8 files, 40 parts of shared files |
| marked .cpp files / all .cpp (game, excl. lifted/host) | 390 / 400 | 384 / 394 |
| files spanning several TUs | 78 | 15 |
| match.py | [6797/6797], 246 WIP | [6797/6797], 246 WIP, none worse |
| check_calls | 6794 functions, 0 mismatches | 6794 functions, 0 mismatches |
| structure_report: class names defined in >1 file | 2 | 508 (1550 before tu_prune.py) |

MATCHes broken and fixed on the way: 0x5876D0 (reverted: TU240/TU247 stay together), 0x51A2E0's SymPad
re-tuned 11 -> 6 when TU180 merged scr_sed.cpp (WIP blk 4 kept), and the tool fixes above (each first seen as
a compile error or a MATCH loss in a gate). 0x556D50 (TU228) and the /Od object needed nothing.

### Left, and what needs a decision

- 26 TUs not moved (docs/source_layout.md "Applied"): 17 need one type per global / callee across the files
  that merge (int vs class-pointer spellings of the game, comm, chat-log, saved-game, object-manager and
  mouse-pointer globals; g_game_6645c4 is pass 4's merge); TU240+TU247 need a way to give the first EH
  function of a file the shared epilogue; TU094 / TU165 hold two definitions of one address; TU101 / TU139 /
  TU129 shift codegen when merged; TU127 and TU117 need a hand fix.
- 110 edge functions in 21 TUs stay in their old file (unsettled boundary windows); those files remain
  under their address names.
- 508 duplicated TU-local class names: the copies the splits needed in both halves; most are views that
  pass 4 can fold into the class headers.
- File-local order: the 133 renamed files keep their internal order (63 files are not in address order).


## Structure pass 4: one type per name, the merges finished, split copies folded (2026-12-22, branch struct4)

### What changed

- **Shared headers for the library surface.** `Source/crt/win32_imports.hpp` declares 156 dllimport
  prototypes once (handles `void*`, records `void*`, strings `const char*`) and the 48 IAT-slot pointer
  globals (`g_61CXXX`) that several files read; `Source/crt/crt_callees.hpp` is one prototype per CRT
  callee (103 addresses, `<crtname>_<ADDR>`: `new_5F8F60`, `free_5F90B0`, `calloc_5F8FF0`, `fopen_5FCE01`,
  `mktime_5FD839` on `struct TTm`, the WSA / gethostbyname thunks `__stdcall` on `THostent` ...). Kept per
  file on purpose: the variadic family (sprintf / fprintf / sscanf / fscanf / _open: a fixed-arity spelling
  changes VC6's pending-pop flush) and six GDI imports whose callers hold the handle as `int`
  (SelectObject, SelectClipRgn, SetBkMode, SetTextColor, GetNearestPaletteIndex, GetTextMetricsA).
  `TDrawArea`'s int overloads of Lock/Unlock/GetDC/ReleaseDC are gone (59 debug tags passed as addresses
  are string literals again); 0x460D40 became a MATCH on the way.
- **One declaration per global** in `globals.hpp` / the class header, typed as the class:
  `g_comm_handler_664520` (TCommunications_Handler*), `g_chat_log_664524` (TChatLog*: views S422D50,
  T4ED280Global folded, methods named), `g_saved_game_list_66450c`, `g_mouse_pointer_66db7c`
  (TMousePointer*, SelectRow / SelectAltRow methods), `g_registry_66451C` (TRegistry: views folded,
  ctor/dtor/Read/Write named), `g_77227c`, `g_66d7e8` (Vector3[0x28]; S4654A0's two layouts gone),
  `g_771f08` (ViewHitOut), `g_64DB20`, `g_6221bc`, `g_61c3c8`, `g_664510/28/44`. Callees: sub_54E420 /
  580 / 750 and their forwarders `void`, GetPaletteEntries / sub_5F8F60 / sub_5F8FF0 through the shared
  headers. RGE_Static_Object +0x50 / +0x54 are `TObNode*` (the obstruction node, now one definition);
  TObUnit is RGE_Static_Object; 0x49BCA0 is `RGE_Object_Manager::Mark_49BCA0`.
- **Merges**: 19 of the 26 TUs pass 3 left (docs/source_layout.md "Applied (structure pass 4)"), 0x4745D0's
  unmarked duplicate removed, TU165's copies folded into TRIBE_Screen_Game, Ccw_49D690 written out.
- **Folds**: tu_prune.py after the merges, then rename.py fold + uncast for the views foldplan.py accepts
  (T57C830Path, T5461F0Unit, U401000 -> RGE_Static_Object; W567EB0 -> RGE_Game_World; E5DF_KWorld,
  EJ_Tbl554, T5B9DF0Set, T5CA7E0Sim, T62AAE0XList into their classes), TChatLog / TRegistry /
  TCommunications_Handler / TMousePointer views by hand.
- **Address order**: 42 files reassembled in address order with tu_move.py's machinery.
- SymPads re-tuned: 0x51A2E0 (ui/scr_sed.cpp; 6 -> 14 over the pass, re-tuned at nearly every group),
  0x501120 (ui/scr_multim.cpp, 29 -> 31), 0x4F1440 (8), new 0x41BC80 (app/basegame.cpp, 21).

### Result

| | before (c51fd9b1) | after (struct4 tip) |
|---|---|---|
| match.py | [6797/6797], 246 WIP | [6797/6797], 245 WIP, none worse (0x460D40 WIP -> MATCH; one duplicate MATCH marker of 0x4DF9A0's copy removed) |
| check_calls | 6794 functions, 0 mismatches | 6794 functions, 0 mismatches |
| build_matched | 383 TUs, 2426 stubs | 349 TUs, 2344 stubs |
| TUs placed | 270 / 296 | 289 / 296 |
| files spanning several TUs | 20 | 13 |
| files out of address order | 63 | 3 (kept: order matches) |
| class names defined in >1 file | 508 | 407 |
| views (collect) / unmapped | 5596 / 2889 | 5536 / 2845 |
| byte-offset casts / `*(int*)&` | 1100 / 145 | 1098 / 143 |
| pointer casts outside `#define` | 12100 | 11969 |
| pointer casts, measure.py token scan | 14294 | 18010 (macro bodies tu_move re-defines around each moved chunk: 2194 -> 6041) |
| unit views left | 170 | 161 |
| header disagreements info / low / medium | 1330 / 624 / 150 | 1307 / 621 / 142 |
| placeholders field_XX / M_ / unnamed slots / pad_ | 660 / 808 / 520 / 691 | 659 / 801 / 521 / 690 |
| void* params in header decls | 406 | 519 (the Win32 / CRT prototypes now in headers) |

Casts: a handful of `(int)` / `(void*)` casts were added where int-holding code meets the unified Win32
prototypes (tribe_panel_inven 7x `(int)DC_38`, tpanel, pnl_edit, tpanelsystem, Com_hand, tribe_screen_mp_setup)
and more were removed with the views; net pointer casts outside macros -131.

### Backed off

- Folds Vt52DA70 (0x52DA70 moves 1 instruction), S57BAC0Obj (0x57FE10 moves 1), U403FC0 (WIP 0x404850 +1).
- `g_object_manager_66db74` as one `RGE_Object_Manager*` (104 errors): the path helper's ctor views
  (TObHelper / TObHelper_494320 / _494390 over Path_496480_Sys) and the scan hit array `g_66e380`
  (S48BHit* / T621518Hit* / THit_488930* / void*) need folding first.

### Left, and what needs a decision

- g_game_6645c4's per-file spellings (g_app_6645c4, g_app5A2800_6645C4, g_O5AAD_6645C4, g_G7E60_6645C4,
  g_tpnl_tim/inv_6645C4, ... and three differently typed g_game_6645c4 declarations: G403490*,
  PGame_4A7720*, S4B69C0Game* (this one folded)) with ~250 view casts; other conflicting globals:
  g_642f88, g_65e3c8, g_665660, g_6670ac, g_66fa50, g_66bda4, g_66c1b0, g_66e380, g_66f630, g_7407b0,
  g_75fc5c, g_771604, g_772260/74, g_occ_grid_772278, g_player_7409ec (char* vs RGE_Player*),
  g_world_7409f4, case-variant aliases (g_6645b4 / g_6645B4); sub_4378C0 has 8 prototype spellings
  (557 uses). These are mechanical but each moves codegen somewhere; next pass.
- 407 duplicated class names: 194 have no class mapping; of the mapped ones foldplan.py refuses most
  (slot signatures that differ from the class, ctor/dtor views, views with a base class, members past the
  class). The biggest pair (sim/C_vt627428.cpp <-> sim/tribe_building_object.cpp) goes with TU192 / TU195.
- tu_move.py re-defines every active macro around each moved chunk; a dedup of identical macro bodies
  would shrink merged files (not done: no codegen gain, risk of changing the preprocessor state).


## Structure pass 5: the game object, the object manager, the last merges, macros once, duplicates (2026-12-22, branch struct5)

Decisions given by the user's delegate (pass 4's open questions): fold the views of the game object so
`g_game_6645c4` has one declaration; then the object manager and the other conflicting globals, one
prototype for sub_4378C0, and the blocked TU192 / TU195 / TU230; tu_move.py states each macro once; accept
the 3 files whose order is not address order; rerun the fold for the duplicated split copies and give
identical unmapped copies a shared header. Every group gated with `Scripts/tu_gate.sh` (full match.py with
no WIP worse, check_calls 0 MATCH mismatches, native clang of the changed TUs and their includers,
build_matched.sh, structure_report.py) and committed. Scratch: scratchpad S5/ (tools/: gunify.py,
gmerge.py, gtrial.sh, mexpand.py, om_edit.py, protomerge.py, filecheck.py, ppcmp.sh, dedupe_batch.sh,
fold_batch.py, dupident.py, dupheader.py, dupheader_batch.py, prune_fix.sh, casts.py, spans.py, gconf.py).

### 1. The game object: one `TRIBE_Game* g_game_6645c4`

- Typed `TRIBE_Game*`, declared once in `sim/C_vt62C1E0.hpp` (the host's `extern "C" void*` in
  host/matched_imports.cpp stays by design). The base (RGE_Base_Game) is not the declared type: 4000+ uses
  already read it as TRIBE_Game, and the RGE code reaches the base members through the derived pointer;
  typing it as the base would add a downcast at every TRIBE use.
- The per-file spellings are gone: g_app_6645c4, g_app5A2800_6645C4, g_O5AAD_6645C4, g_G7E60_6645C4,
  g_5AB8B0_6645C4, g_tpnl_tim / g_tpnl_inv_6645C4, g_app6299_6645C4, g_6645c4_41C330 / _593D50 / _5940C0 /
  _596FC0 and the G403490* / PGame_4A7720* typed g_game_6645c4 declarations; the macros over the object
  (APP4D70, APP, APP6251, APP340, APP480, g_6645c4X) are expanded (`mexpand.py`) and their views folded.
- Views folded into TRIBE_Game: G402EC0, PGame_4A7720, C_tpnl_inv_App, T5AB8B0Game, TApp6299, G403490,
  O5AADG, T498700App, A4D70 (C_scr_game.cpp / scr_sed.cpp), T4EFD70App, T6251App, T4EE340App, T4F0480App
  (the main-menu TUs), T5A2800App, T596FC0Game, T5940C0App, T593D50Game, T62AAE0XGame, T5E48C0Game,
  T4A6570App, G402230, T5E5450Game, T5E7A00Game; App_4954F0 and C_tpnl_tim_App by hand; side folds
  O5AADWs -> RGE_Game_World, O5AADPe / T5A9040Plr -> RGE_Player, T5A2800Opts -> ProgInfo, T62AAE0XMap ->
  TRIBE_Screen_Game.
- Members the views needed, added from their evidence: RGE_Base_Game `TDrawArea* mapSaveArea_10A0` (the
  draw area 0x422340 creates), `seed_44` / `seed_4C` (0x5E5450), `M_41CE60` returns `char*` (the current
  profile's name), `M_421CC0` returns the profile list's fd; TRIBE_Game +0x11C0..+0x11CC are the two
  cursor / help tables (`TCursorHelpEntry`, 0x2C bytes: class id, (cursor, help) per diplomacy stance) and
  their counts, with the four static tables typed in the header; ProgInfo `field_888`; T41F840Player
  `player_id_9c`.
- Left (19 view casts in 12 views): T513EE0Game / T514260Game / T505C60Game / the RGE_Action_Bird cast call
  `M_409A10`, a shared one-instruction body several classes' methods fold onto (no TRIBE_Game method);
  T5DF7Sel / T5E10Sel / TG6645L are inline accessors with no address; T4E3020App passes `char` to 0x421C70 /
  0x421C90 (the base bodies match only with `int`, the callers only with `char`); T5CA230App (`int` vs the
  base's `unsigned char` Set9B1_421B70 moves 0x5CA230); T5E6A70Game (`char*` vs `unsigned char*`);
  T5BD640App (macro uses of slots the fold cannot see).

### 2. The object manager and the other conflicting globals

- `g_object_manager_66db74` is one `RGE_Object_Manager*` in `ui/C_cluster_49B030.hpp` (it had 11 types in
  38 files). Folded: S483D70Vis, T49B660, PObs_4A7720; rewritten by hand onto the class (method names and
  fields of the class): T48D550Map, C_global_66DB74, S4873F0Sink, V5D_Overlay, Obs52F480, T531D80Obs,
  TGlobal66DB74, T5E48C0Obstr, T5E5450Obstr. RGE_Object_Manager +0x28 / +0x48 are `TRect* rects_28[8]` /
  `int* colors_48[8]` (the overlay draw lists engine-late/view.cpp reads); the terrain-weight table passed
  to Mask_49C070 is `float*` (fscanf "%f").
- `g_66e380` (the scan-hit array: void* / THit_488930* / S48BHit* / T621518Hit*) is one `TObNode*
  g_66e380[]`; the hit views H531D80, THit_488930, T621518Hit, T48F990Hit, T4915B0Hit are TObNode.
- Not done: the path helper's ctor views (TObHelper, TObHelper_494320 / _494390 / TObHelperData over
  Path_496480_Sys): rename.py refuses ctor/dtor views and their EH layout is what makes 0x494320 / 0x494390
  match. `helper_1B8` stays `TObHelper*`, so two TUs cast it to their helper view.
- `g_player_7409ec` / `g_world_7409f4` are `RGE_Player*` / `RGE_Game_World*` in globals.hpp; sim/tu_54DE00.cpp
  read them as `char*` + byte offsets, now fields (`player_id`, `str_98`, `b154`, `attrs`,
  `world_8c->sim_68`, `type_count2_974[0x52 / 0x54]`, `class_count2_f50[4]`).
- 26 globals with several spellings of one type are one name and one declaration in globals.hpp (case
  variants, `_ej_`, `_<func>` suffixes; the descriptive pass-2 name where there was one); five with two types
  are one (g_65e3c7, g_65e3c5, g_75ff50, g_66534c, g_664514). Kept two types: g_66bda4 (0x44D7E0 moves),
  g_65e3c8 (0x5D6B70 moves). Address groups with more than one name or type: 59 -> 30.
- `sub_4378C0`: one `extern "C" void __cdecl sub_4378C0(int log, ...)` in globals.hpp for its 8 spellings
  (27 files). 0x4378C0 is a bare `ret`: every debug-log entry point, (log, fmt, ...) and (log, level, fmt,
  ...), folded onto it.
- TU192 -> sim/stat_obj.cpp, TU195 -> sim/tribe_combat_object.cpp, TU230 -> sim/tribeinformationaimodule.cpp
  (docs/source_layout.md "Applied (structure pass 5)"); tu_prune.py afterwards (duplicates 516 -> 288; six
  records a file uses only through a header-declared type are kept: the prune is retried with them kept).

### 3. tu_move.py: each macro and pragma state once

`dedupe()` (run after every move, and `tu_move.py --dedupe FILE...`): every #define / #undef and #pragma
optimize / intrinsic / function at the top level of the function area is dropped and replayed only where the
state a function (or other code) saw in the original differs from the state the new text has reached: a
macro the code names (directly or through another macro; every macro for code that #includes) is (re)defined
or #undef'd before it, optimize flags and each name's intrinsic / function state switch only where they
change. A file with `#pragma optimize("x", on)` is left alone (the state model reads it as a reset;
crt/free_crt.cpp's 0x619820 moved when replayed). Applied to 172 files, each checked: the preprocessed token
stream (guest and -DMATCHED_NATIVE, #pragma lines aside) identical before and after, native compile, match.py
on the file. #define lines 7466 -> 1058; pointer casts inside #define 6041 -> 827.

### 4. Order kept

sim/tribe_action_unpack_attack.cpp, crt/free_crt_s.cpp, lib/xaudio/xaudio.cpp say at the top why they are not
in address order.

### 5. Duplicated class names: 407 -> 19

- fold of the duplicated names collect.py maps to a class (foldplan.py per class, most views first): only
  E5E0Obj -> TRIBE_Building_Object and T5B9DF0Cfg -> TCommunications_Handler are accepted; the planner
  refuses the rest (slot signatures, members past the class, ctor views, field types). Adding members per
  refused view was not done (see Left).
- Identical copies (same text and preprocessor condition) moved into one header, included where each file
  had its first copy: per file group `<dir>/<file>_<file>_shared.hpp` (`<file>_shared.hpp` for three or
  more files), 42 groups of unmapped records and 25 of mapped-but-refused ones (a decision of this pass: one
  definition of a view is a real deduplication, and a later fold edits one place); where a group failed (a
  record names a type defined later in one of the files), one header per record `<dir>/<Record>.hpp`
  (127). Per group: match.py on every file, native compile.
- Left 19: Alias_4F1F50, T4EE340Ctl, T4F0480Net (moving them moves WIP 0x4F1440 109 -> 113), EJ_* / Rec
  (sim/tu_551480.cpp is the 0x556D50 symbol-counter TU), C_pnl_edit_4B2E30 (its record holds an #if pair),
  B / C / TMasterCopy20_474790 / TMasterId72 / S45EA60 / Del535EE0 / U_532EB0 / C_pnl_pic_4B7FF0 /
  C_vt622060_4A2C00 (copies differ), TInputPanel (the host PE-alias TU, by design).

### 6. Deferred (unchanged)

The 7 RGE_Action_Object slot names, C_vt628448, the 110 edge functions.

### Numbers

Before = main f1191b18, after = struct5 tip, same scripts (collect.py / infer.py re-run first).

| | before | after |
|---|---|---|
| match.py | [6797/6797], 245 WIP | [6797/6797], 245 WIP, none worse |
| check_calls | 6794 functions, 39617 relocations, 0 mismatches | 6794 functions, 39624 relocations, 0 mismatches |
| build_matched | 349 TUs, 2344 stubs | 345 TUs, 2302 stubs |
| TUs placed / files spanning several TUs (markers) | 289 / 8 | 292 / 6 |
| files out of address order | 3 | 3 (kept, noted in each file) |
| class names defined in >1 file | 407 | 19 |
| views (collect) / unmapped | 5536 / 2845 | 4780 / 2363 |
| byte-offset casts / `*(int*)&` | 1098 / 143 | 1099 / 143 |
| pointer casts, measure.py token scan | 18010 | 12696 |
| of which inside #define / outside | 6041 / 11969 | 827 / 11869 |
| #define lines | 7466 | 1058 |
| `g_game_6645c4` spellings / declared types | 12 / 3 (+ 9 typed aliases) | 1 / 1 |
| `g_object_manager_66db74` declared types | 11 | 1 |
| global address groups with >1 name or type (gconf.py) | 59 | 30 |
| sub_4378C0 prototype spellings | 8 | 1 |
| unit views left | 161 | 131 |
| header disagreements info / low / medium | 1307 / 621 / 142 | 1307 / 622 / 142 |
| MATCH bodies on header class / view / free | 5721 / 347 / 729 | 5738 / 330 / 729 |
| placeholders field_XX / M_ / unnamed slots / pad_ (headers) | 659 / 801 / 521 / 690 | 694 / 819 / 533 / 726 |
| void* params in header decls | 519 | 581 |

The placeholder and void* rows rise because the deduplicated view records now live in headers, which is
where structure_report.py counts them. Casts added by the unifications (counted per commit): 1 (int) of
mapSaveArea_10A0, 1 (int) of M_41CE60, 6 world-view casts in sim/tu_591BC0.cpp (the game views carried the
world view's type), 3 for g_player_7409ec / g_world_7409f4, about 10 for the object manager (net +3 after its
9 view casts went); removed with the views: several hundred (the parenthesized view casts of the game object alone were
~400, 87 of them no-op `(TRIBE_Game*)`, counting the macros' repeated definitions).

### Backed off

Folds / renames that moved codegen and were undone: uncast --remap in sim/C_cluster_55FA40.cpp and
ui/tribe_screen_main_menu.cpp (WIPs 0x561340, 0x4F1440; that file's Alias_4F1440 remaps), T5CA230App,
T4E3020App, g_66bda4, g_65e3c8, globals.hpp in sim/tu_551480.cpp (0x556D50: kept local declarations, renamed),
dedupe of crt/free_crt.cpp. SymPads re-tuned on the way: 0x51A2E0 (ui/scr_sed.cpp; 6 times, now 14),
0x4F1440 (ui/tribe_screen_main_menu.cpp, 29), 0x501120 (ui/scr_multim.cpp, 5).

### Left, and what needs a decision

- The 12 game-object views above; the path-helper ctor views (need a way to give Path_496480_Sys the EH
  members of the ctor views); the 30 global address groups still with two types or names (g_66fa50 path
  finder object: 5 views; g_7407b0 draw lists: 5 views; g_66f630, g_6670ac, g_665660, g_741f5c..741f9c (the
  expert-system globals), g_642f88 / g_62e378 GUIDs, g_66ea48, g_772260 / g_772274, g_66c1b0, g_75fc5c,
  g_661200, g_66bda4, g_65e3c8, ...).
- Duplicates: 19 left (above). The 194 new shared headers are named after their files or records (no engine
  evidence); a naming pass can rename them when the records fold into classes.
- Refused folds of mapped views: give the classes the members the planner asks for (pass 4's suggestion);
  not attempted here.
- TU129 / TU165 / TU240 / TU247 (docs/source_layout.md).


## Structure pass 6 (N1): naming the simulation classes (2026-12-22, branch name1)

Naming pass over the simulation side (unit hierarchy, actions, players, AI modules, world / map,
commands, masters, sprites); N2 names the interface classes and the address-named globals in
parallel. Every group gated with `Scripts/tu_gate.sh` (full match.py with no WIP worse,
check_calls 0 MATCH mismatches, native compile of the changed TUs and their includers,
build_matched.sh, structure_report) and committed; 14 commits. Renames are applied with the
AST rename (`rename.py member`, batched by scratchpad N1/tools/memberbatch.py), the same name
is given to every view collect.py maps to the class with the same field at the same offset
(fviews.py) or that declares the same `_ADDR` method (viewops.py). Records: every rename with
its evidence in data/types/member_renames_pass6.json (189) and method_renames_pass6.json (458).
Scratch: scratchpad N1/ (tools: memberbatch.py, mcands.py, mauto.py, fieldev.py, fviews.py,
viewops.py, body.py, probefix.py, combat_slots.py, gate.sh).

### The 7 RGE_Action_Object slot names (pass 2's back-off): diagnosed

- Mechanism: the slots are introduced by RGE_Static_Object (sim/C_vt627094.hpp declares all 186
  base slots); RGE_Action_Object redeclares the ones it overrides. Pass 2 renamed the member on
  RGE_Action_Object only (`rename.py member` renames overrides in subclasses, not the base), so
  the renamed declaration stopped overriding and became a new virtual of RGE_Action_Object:
  its vtable gained a slot and every later RGE_Action_Object / TRIBE virtual index moved by 4,
  which is the 55+ MATCH bodies that broke. Not C2 name hashing, not a symbol-counter TU.
- Evidence was also wrong for two: the shared stubs (0x407B40 `return 0`, 0x407B80) fill many
  slots, and pass 2's slot lookup by address picked another slot (+0x21C "Tick", +0x2E0
  "IsVisiblePlayer").
- Applied on the base (the rename reaches the override and all calls; gate unchanged):
  +0x098 CanAffordRepair_407B40 (TRIBE override 0x536CA0), +0x0E4 Ungarrison_52AF30,
  +0x0FC GetVisibility_407B50, +0x138 TargetId_407BA0, +0x15C IsOther_407BE0,
  +0x17C AttackPoint_407C30. +0x100 (M_407B80) has no descriptive override and stays.
  Rule for later passes: rename a virtual on the class that introduces the slot.

### Methods (step 3)

- Unit-hierarchy slots: 107 slot declarations / bodies named from the override bodies (the
  action-kind command handlers: OrderHeal 0x69, OrderHunt 0x6E, OrderConvert 0x68, OrderRepair
  0x6A, OrderBuild 0x65, OrderTrade 0x6F, OrderGather 5, OrderExplore 4, OrderEnter 3,
  OrderTransportTo / OrderUnloadAt 0xC, OrderAttack; range / reload / armour getters from the
  combat master fields; TargetX/Y/Z; LaunchProjectile / HitTarget; UpdateFacet; Copy /
  RestoreMaster; Eject; AddConverter / RemoveConverter / ConverterCount (+0x21C..+0x224,
  TRIBE_Action_Convert Engage / Release); Delete +0x358 (command 106; 0x52F300 was misnamed
  SaveFacing); IsLocked / SetLocked +0x2D8 / +0x2DC (gates)). A slot declaration without a body
  of its own takes the offset suffix (OrderHeal_090); bodies keep their address.
- RGE_Combat_Object (standalone 214-slot class, 0x61E328): its 112 slot_NNN and 10 V_ / Vat_
  declarations take the canonical slot names with the offset suffix (Damage_078, SetAction_318).
- TRIBE_Command: the DoNN / SendNN handlers and senders named after their command, checked
  against each body (Create 4, Train 100, Research 101, Build 102, Game 103, Explore 104, Wall
  105, Delete 106, AttackGround 107, Repair 110, Unload 111, ToggleGate 114, Flare 115, Work
  116, Queue 119, GatherPoint 120, Sell 122, Buy 123, OffMapTrade 124, Transform 125, DropRelic
  126, TownBell 127, BackToWork 128; 103/10 Spies). TRIBE_Player's wrappers follow (Train,
  Research, Build, BuildWall, BuySpies, SetStance, BackToWork, ToggleTownBell).
- UnitAIModule's order wrappers (Gather, Repair, Build, Trade, Hunt, Enter, UnloadAt,
  TransportTo, Explore, Attack, Heal, UseUnit, MoveToObject / MoveToPoint) and target / ring
  helpers; DiplomacyAIModule IsAlly / IsNeutral / IsEnemy (stance 0 / 1 / 3); RGE_Player and
  TribeTacticalAIModule helpers; 13 scripted getters / setters / forwarders (mauto.py).

### Members (step 2)

- DAT read order (genieutils records, in the binary loaders' order): RGE_Sprite = Graphic
  (slp_10, is_loaded_14, layer_29, player_color_2a, box_*, speed_mult_64, frame_duration_68,
  id_72, mirroring_mode_74, editor_flag_75, ...), TRIBE_Master_Combat_Object = Creatable
  (train_time_17e, button_id_182, total_projectiles_194, max_total_projectiles_198, spawn
  area, secondary_projectile_1a8, special_ability_1b0, displayed_pierce_armor_184, ...),
  TRIBE_Master_Building_Object = Building (construction_graphic_1bc, annexes, transform_unit_1fa,
  garrison type / heal / repair rate, pile_unit_20c, looting_table_20e, ...).
- Strategic numbers: TribeTacticalAIModule +0x1A8 is a copy of the 239 strategic numbers
  (sn_1a8 base, indexed in 0x57xxxx); the named slots take the names of the AddConst_40ECA0
  table (sn_group_form_distance_540, sn_maximum_town_size_2d0, ...).
- Ctor parameters / master defaults (RGE_Action_Attack move / attack / idle graphic, range,
  target position), call parameters, header notes confirmed against the bodies (missile
  direction / gravity, active sprite frame / previous frame, tactical group target, gate lock,
  conversion counter, deleted flag). RGE_Combat_Object's fields take the hierarchy's names
  (world_x/y/z, object_state_48, actions_130, angle_B8, ...). RGE_Static_Object's union alias
  byte_35 of facet_35 was dropped. Correction inside the pass: TRIBE_Combat_Object +0x198 is
  total_projectiles (attribute 0x66), not the "work rate" a header note claimed.

### Folds (step 1)

- Master627428 (shared-header master view, 31 placeholders, 582 member uses in four unit TUs)
  folded into TRIBE_Master_Building_Object after aligning the types the planner refused: one
  TResourceCost (new sim/TResourceCost.hpp) for the view's Cost627428 and the creatable's Ent6,
  max_total_projectiles_198 / special_ability_1b0 unsigned char (the view's compares), the view's
  f2c / f6d copies at the class types; R534FB0 folded into TMasterAttack. Casts 89 added / 86
  removed (+2 for TaskList627428 over actions_F8, +1 GPTR conversion in an int argument).
- Master52E420, T62AAE0XTech -> TRIBE_Master_Building_Object; T577890Type ->
  RGE_Master_Static_Object (casts 5 added / 7 removed).
- foldplan on the other 40 shared-header views mapped to N1 classes: refused (slot signatures
  that differ, ctor views, members past the class, by-value use) or net cast increase
  (TaskList627428 +2, S57BAC0Obj +15, U403FC0 +59, T408370Master +16, Master530460 +2,
  T5A9780Wld +3); collect.py maps several master / player / world views to the base class
  while their fields lie past it (Master52DD40, OwnF52DD40, T5A9780Wld): retried against
  the TRIBE class, still refused (Master52DD40: a char read of the short graphics_angle_1c2).

### Backed off / re-tuned

Nothing backed off. SymPads re-tuned: 0x556D50 (sim/tu_551480.cpp) 15 -> 8, 0x51A2E0
(ui/scr_sed.cpp) 4 -> 21 (both after batch 1, where several new names already existed as
identifiers in those TUs). Probe TUs (Scripts/matched_probe*.cpp) follow the renames.

### Numbers

Before = main 09bedbb6, after = name1 tip, collect.py / infer.py re-run.

| | before | after |
|---|---|---|
| match.py | [6806/6806], 236 WIP | [6806/6806], 236 WIP, none worse |
| check_calls | 6803 functions, 39725 relocations, 0 mismatches | same |
| placeholders in headers (distinct): field_XX / M_ / unnamed slots / pad_ | 694 / 819 / 533 / 726 | 683 / 742 / 470 / 720 |
| placeholder-named bodies on N1 classes (mcands.py) | 405 | 275 |
| placeholder fields of N1 classes (fieldev.py) | 613 | 437 |
| views (collect) / unmapped | 4780 / 2363 | 4774 / 2357 |
| pointer casts (measure.py) / byte-offset casts | 12697 / 1099 | 12698 / 1099 |
| class names defined in >1 file | 19 | 19 |

(The distinct-name counts move little for fields: most renamed fields share their placeholder
name with other classes, e.g. field_44.)

### Left, and what needs a decision

- Fields: 437 placeholder fields of N1 classes (views included) have no evidence a script accepts (TRIBE_Player
  per-player int blocks +0x167C / +0x1BDC / +0x1C08, TRIBE_Scenario's disabled tech / unit /
  building tables (sizes 30 / 30 / 20 but no caller fixes which is which), TRIBE_Gaia,
  RGE_Unit_Group's vectors). Next: read the save / load and scenario-editor code paths.
- Methods: 275 placeholder-named bodies left on N1 classes, mostly thin forwarders whose callee
  is a placeholder too (bottom-up naming), the sprite-list iterators and the AI modules' larger
  bodies.
- Folds: the refused views above; the TaskList627428 / TMasterActList and Task627428 / RGE_Task
  pairs would remove the two casts the Master627428 fold added.
- RGE_Combat_Object is still a standalone class duplicating the hierarchy's layout (0x61E328 is
  between RGE_Action_Object and TRIBE_Combat_Object in the binary); making it a real base of
  TRIBE_Combat_Object is a `rename.py base` job.
- Files in N2's area touched by call-site follow-ups (one or two lines each): ui/C_scr_game.cpp,
  ui/scr_sed.cpp (also its SymPad), gfx/tribe_dialog_diplomacy.cpp,
  gfx/tribe_dialog_send_message.cpp, gfx/tribetechhelpscreen.cpp, engine-late/view.cpp,
  sim/C_tpnl_obj.hpp and sim/C_diam_map.hpp (their unit views' slot declarations), sim/tpnl_obj.cpp,
  sim/tpnl_tml.cpp. N2's views of renamed bodies were left with the old names (SGMgr_4E5E40,
  SGPlayer, TSedPlayer, the panel views of Get_48F970).


## Structure pass 6 (N2): globals, panel / screen / comm members and slots named (2026-12-22, branch name2)

Naming pass, interface half (N1 names the simulation classes in parallel). Owned: panels, screens,
dialogs, drawing / view / shape classes, the app / game / registry classes, comms, sound, and the
address-only globals. Every group gated with `Scripts/tu_gate.sh` (full match.py with no WIP
worse, check_calls 0 MATCH mismatches, native compile of the changed TUs and their includers,
build_matched.sh, structure_report) and committed. Records: data/types/global_renames_pass6.json,
member_renames_pass6.json, method_renames_pass6.json (old -> new, evidence). Scratch: scratchpad
N2/ (gcollect.py, gauto.py, gdump.py, gapply.py, grecord.py, gm_*.tsv; mevid.py, phfields.py,
fctx.py, methev.py, vslotmap.py, owner.py, memberbatch.py, mrecord.py).

### 1. Globals: 765 address-only names -> 96

- `gcollect.py` groups every `g_<hex>` spelling by address with its declarations, section and
  image bytes; `gdump.py` prints each one's declarations and uses (function, line) for review.
- From the binary (165): the import-address-table slots are `g_iat_<import>_<addr>` (the PE
  import directory; `g_iat_DPLAYX_ord2_61C020` / `g_iat_DSOUND_ord1_61C02C` for the two ordinal
  imports), the .rdata float / double constants `g_flt_<value>_<addr>` / `g_dbl_<value>_<addr>`
  (pass 2's convention; `g_flt_two_pi_62117c`, `g_flt_flt_max_61dd2c`, `g_flt_sqrt_half_621ddc`).
- From their use (504): strings, version tags ("1.01".."1.18" compared as dwords), GUIDs decoded
  from the image (IID_IDirectPlay4A, CLSID_DirectPlay, DPSPGUID_IPX / TCPIP / MODEM, DPAID_INet,
  IID_IDirectPlayLobby2A / 3A), bit-mask tables, the deflate compressor's cached state
  (`g_comp_state_66A478`, `g_comp_window_66A48C`, `g_comp_bitbuf_66A484`, ...), the compressed
  file I/O (`g_io_*_73fe1c..73fe3c`), the obstruction scans (`g_scan_nodes_66e380`,
  `g_exclude_ids_66dfe4`), the view / draw state (`g_scroll_x_77221c`, `g_draw_list_7407b0`), the
  comm handler (`g_direct_play_665340`, `g_dp_player_id_665348`), the xaudio MPEG tables
  (`g_xa_*`), the AI caches, the zero / up vectors. Each spelling keeps its own name (two case
  variants of one address get two names with the same stem), so no declaration changed type.
- `g_664538` joined `g_low_memory_664538` (both `int`). Left: 96 names (481 uses) whose use gives
  no name (flags set and tested in one or two places: g_64d4ac, g_664544, g_6645b0/b4, ...) and
  `g_62E3B8` (a `TCommGuid` where `g_DPSPGUID_TCPIP_62E3B8` is `char[]`).
- The declarations stay where they are (TU-local externs and class headers); collecting them in
  globals.hpp is a unification, not a rename (the types differ per TU for ~30 addresses).

### 2. Members

- Header-comment evidence (163): fields whose header comment names the role (TClipSpan's row
  lists and clip box, the tech-tree screen's scroll / popup state, TPanelSystem's system colours,
  the scenario editor's control arrays, RGE_Base_Game's speeds / cursor / window state, ...).
- Copy / API evidence (`mevid.py`, 26; two in AIModule / a unit-AI view were reverted as N1-owned): stored from a named member, parameter, global or API call
  (`timeGetTime()` stamps, `GetStockObject()`, `CreateSoundBuffer()`), copied into a named member.
- Use (10, `fctx.py`): the comm handler's turn-timing ring (`turn_times_4768`,
  `turn_time_index_47b8`, `turn_start_47bc`, `max_turn_time_47c0`), resend / tx counters, the
  autosave time, the file-receive flag.
- View records take their class's names (1270): every placeholder field of a view collect.py maps
  to an N2 class gets the class member at the same offset (TRIBE_Screen_Sed's ctor view 269,
  TRIBE_Screen_Game 108, RGE_View 83, the screens, dialogs, panels). This is the step before a
  fold: the views read like the class now. 17 of this pass's own comment names in views were
  replaced by the class names on the way.

### 3. Methods and vtable slots

- TPanel: the input dispatcher 0x4A0CD0 (`HandleMessage`) and the mouse down / move / up / hold
  bodies show which slot gets which button and phase: `Move_90`, `LeftDown_94`, `LeftHold_98`,
  `LeftDrag_9C`, `LeftUp_A0`, `RightDown_A8` .. `RightUp_B4`, `Scroll_6C` (WM_H/VSCROLL),
  `ExtraButton_88` / `OwnExtraButton_8C` (mouse messages 0x20B / 0x20C), `OwnWheel_84`; the
  vtable 0x621F6C gives the base bodies (`Setup_04`, `SetColor_10`, `SetFixedPos_1C`,
  `Idle_4C`, `Paint_54`, `GetRect_C8`, `QueryPoint_F0`); 32 names, overrides follow.
- TEasy_Panel (vtable 0x622060): the design-size and factory slots from their bodies
  (`GetDesignH_F4`, `SetDesignSize_100`, `CreateButton_108`, `CreateShapeButton_10C`,
  `CreateText_11C`, `CreateTextFromId_114`, `CreateInput_12C`, `CreateEdit_130`, ...); 15.
- Views with their own vtable (877): slot i of a view collect.py maps to an N2 class takes the
  class's slot-i name (`vslotmap.py`; 721), and four unmapped panel views whose named slots sit at
  TPanel's indices take TPanel's names for slots 0..60 (156).
- Same address, other name (25): `M_<addr>` in a view where the address has one real name
  elsewhere (bodies are found by the suffix): `Split_4A1C10`, `Setup_4AF2E0`,
  `PlayerState_42D580`, `IsPaused_42D210`, ...
- Backed off: TRIBE_Game `M_5BC350` -> `Title_5BC350` (the class also declares `Title_5BC350()`
  with another signature; merging the two moved 0x556D50, the symbol-counter TU), and
  TRIBE_Screen_Game `M_4E6C30` (a file-static helper is already `TrainShape_4E6C30`).

### Tool notes

- `rename.py member` does not reach `sizeof(member)` operands in member functions (two files fixed
  by hand: engine-late/view.cpp, ui/C_scr_game.cpp) or macro bodies that are never expanded (two
  stale `#define`s in game/Com_hand.cpp fixed by hand); mem-initializers it refuses (17 tech-tree
  record fields and 6 view fields left).
- No rename moved codegen except the 5BC350 merge above: renames keep every TU's symbol count,
  and 0x556D50 / the SymPad TUs only move when a name appears or disappears.

### Numbers

Before = main 09bedbb6, after = name2 tip, same scripts.

| | before | after |
|---|---|---|
| match.py | [6806/6806], 236 WIP | [6806/6806], 236 WIP, none worse |
| check_calls | 6803 functions, 39725 relocations, 0 mismatches | same |
| `g_<addr>` names / uses | 765 / 7447 | 96 / 481 |
| placeholder tokens in Source (field_ / f_ / M_ / slot_ / Vt_) | 14113 / 3539 / 5554 / 1997 / 1503 | 10525 / 2273 / 5347 / 1539 / 1102 |
| structure_report: field_XX / M_ / unnamed slots / pad_ (distinct, headers) | 694 / 819 / 533 / 726 | 617 / 788 / 527 / 726 |
| per-class sums in headers (survey.py): field / M_ / slots | 1889 / 1000 / 1613 | 1667 / 961 / 1309 |
| measure.py views / unmapped / pointer casts | 4780 / 2363 / 12697 | 4780 / 2363 / 12697 |

### Left, and what needs a decision

- Folds (step 1): rated with foldplan.py for the clear mappings (AppView / T41ED90Fields ->
  RGE_Base_Game, C_pnl_btn_4AF0E0 / S4AF400 -> TButtonPanel, C_pnl_txt_4B9F70 -> TTextPanel,
  T41D7F0Draw -> TDrawSystem, the dialog ctor views, S438C00 -> TChatLog, T425750 / S47C4Screen ->
  TCommunications_Handler, S4BCE90 / S4BCEA0 -> TListPanel, T4B88A0 -> TScrollBarPanel): all
  refused (ctor views, views with a base, members the class lacks: AppView's +0x1078 / +0x315 /
  +0x1064 / +0x1B4.. blocks, signature disagreements). Not folded; the views now carry the class's
  member and slot names, so a fold is a member-adding job per class.
- Members: 1667 placeholder fields remain in headers (most are set or cleared in one place only:
  the comm handler's UnlinkLevel_42C2A0 clears ~40 fields nothing else reads).
- Methods: 961 M_ in headers; naming them needs reading the bodies class by class.
- Ownership notes for N1: views in simulation files mapped to RGE_Action_List / the sprite and
  task lists / the path classes (C_cluster_4A6990, C_cluster_494560) were not renamed here.
