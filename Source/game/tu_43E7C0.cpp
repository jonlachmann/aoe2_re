// tu_43E7C0.cpp: TU057 of the original link order (0x43E7C0-0x43EB30), medium confidence; name: placeholder.
// Classes: none
// Assembled by Scripts/tu_move.py from Source/game/free_game.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/game/free_game.cpp
// free_game — game-region free functions migrated from Source/simple.
// Sections keep per-file order; preambles are carried only when the file's
// first marker lives in another module.
#include "Function.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4 (base RGE_Base_Game)

// 0x43E7D0 — clear 0x200 records of three dwords (stride 12) at 0x667958.
struct S43E7D0 {
public:
    int field_00;                 // +0
    int field_04;                 // +4
    int field_08;                 // +8
};
extern S43E7D0 g_667958[0x200];

void sub_43E7D0();

#ifndef MATCHED_NATIVE
#include <math.h>
#include "sim/C_cluster_5CFC50.hpp"
extern int g_667150;              // points in g_667958 (0x43E7F0 fills them)

// 0x43E7F0 — ring of points around the box a1..a2 (expanded by margin, one
// point per `step`), walked bottom/right/top/left into g_667958 (count
// g_667150); mode 1 rotates them by `rot` and offsets them; with `obj` the
// points its +0x130 test rejects are removed.
#include "app/C_vt61CE24.hpp"   // folded: C_cluster_483790_Pt, P3_9710, Pt3_496480, S413Pt, S48BPt, S4A68C0Vec, TPt48DCD0, Vec532CD0, P43E7F0, T577F10Vec, T582250Pt, Three46, V3_531BF0
class R43E7F0 { public: float m[12]; int Reset_487580(); void Rotation_4875B0(float angle, Vector3* axis); Vector3 Mul_487670(const Vector3& v) const; };
extern Vector3 g_667958_43E7F0[0x200];

#endif

#include "game/S43F8C0.hpp"

// 0x423A70 (C_cluster_423AC0.cpp) — 0x54C log/timer object ctor, called by 0x425750.
#include "game/C_cluster_423AC0.hpp"

#include "game/S43FAB0.hpp"

#ifndef MATCHED_NATIVE
// 0x43FAC0 / 0x4400F0 — the world +0x1E4 formation planner T5E2CF0Obj1E4
// (game/T5E2CF0Obj1E4.hpp; ctor 0x43FAB0 above, a 1-byte object). Both build
// slot records (S43F8C0) on the ring of points 0x43E7F0 lays around a box.
#include "app/C_vt61CE24.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "gfx/C_vt620A64.hpp"
#include "gfx/C_cluster_465B10.hpp"
#include "ui/C_cluster_489C60.hpp"
#include "game/T5E2CF0Obj1E4.hpp"
#include "ui/C_vt621200.hpp"   // folded: T43FAC0Master

#endif

#include "game/S438120.hpp"
#include "game/Sc439CB0.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "app/C_vt61DF78.hpp"   // basegame object (base of TRIBE_Game)

#include "game/C_cluster_422A40.hpp"

#include "game/C_cluster_424BC0.hpp"   // 0x424BC0 error reporter ctor, called by 0x425750

#include "game/C_cluster_422A40.hpp"

#include "game/C_global_66451C.hpp"   // comm object (was S432Accessors)

// ---------------------------------------------------------------------------
// Main-menu screen construction (0x425750/0x438120) — reconstructed owner
// bodies. They stay WIP (byte layout is many hundreds of bytes and several
// sub-allocations are still lifted), but they are hand-written C++ and feed
// the byte-exact 0x425650/425680/426A0 setters fresh, populated subobjects.

#include "game/C_cluster_437740.hpp"
#ifndef MATCHED_NATIVE
#include "gfx/C_vt61E948.hpp"   // folded: C440C40
#endif
#include "game/S47C4Screen.hpp"

// 0x425750 — main-menu screen constructor (2322 bytes). Faithful body (non-
// MATCHED_NATIVE): clears the record arrays, copies the rect arg to +0x12EC and
// the zeroed +0x1318 rect to +0x12FC/+0x12DC, builds the version number from
// the 0x64E258 string (':' -> '0', atoi 0x5FCFDC -> +0x12A4), per-player seeds
// (note the original indexes +0x1C40 with the stale string index), then `new`s
// 0x43E740/+0x160C, two Name80[n+1] tables (+0x12C8/+0x12CC), 0x437100(0x7D0)/
// +0x15E8, two 0x1F6-element vectors (+0x1DD8 elt 0x38 ctor 0x426070 dtor
// 0x426090; +0x1DDC elt 0x18 ctor 0x4260C0 dtor 0x4260E0), 0x424BC0/+0x1604,
// 0x433550/+0x15F0, 0x438120/+0x15F8, 0x439CB0/+0x15FC, 0x423A70/+0x1610
// (EH states 0..8 => all callees are out-of-line constructors).
// Matching needed: the two 0x4378C0 log calls through fixed-arity function
// pointer typedefs (merged `add esp,0x1c`), and the +0x14AC=0 store written
// after the +0x2004 copy (VC6 then hoists the +0x12D8 load above it).
// The +0x1318 zeroing must be an intrinsic memset (xor ecx + 4 stores).
// MATCHED_NATIVE keeps the previous boot-proof body (7-int signature, cv_s47_*
// bookkeeping) because the faithful one needs ctor symbols the boot lacks.
#ifdef MATCHED_NATIVE
#else
#define I32(o) (*(int*)((char*)this + (o)))
#define U16(o) (*(unsigned short*)((char*)this + (o)))
#define U8(o) (*(unsigned char*)((char*)this + (o)))
#define A32(o) ((int*)((char*)this + (o)))
#undef I32
#undef U16
#undef U8
#undef A32
#endif

#undef I32
#undef U16
#undef U8
#undef A32

// 0x43E7C0 — tail-call forwarder to the array clear.
MATCH_FUNC(0x43E7C0)
void sub_43E7C0()
{
    sub_43E7D0();
}

MATCH_FUNC(0x43E7D0)
void sub_43E7D0()
{
    int n = 0x200;
    S43E7D0* p = &g_667958[0];
    do {
        p->field_00 = 0;
        p->field_04 = 0;
        p->field_08 = 0;
        ++p;
    } while (--n);
}

#ifndef MATCHED_NATIVE
// 2026-12-21 MATCH: every loop indexes g_667958_43E7F0 directly. The old `Vector3* pts =
// g_667958_43E7F0;` alias (constant-propagated, but its +8 field offset stays out of the induction
// pointer) anchored edge 2's pointer temps on .x and the remove loop on .x+4; with the global the
// .z offset folds into the symbol like the original (blk 12 -> 0; the `float* pz` stand-in for the
// remove loop went with it). The own counters n/j/k and the `i++` between the two stores of each
// edge are still needed (the earlier wave notes are in git history).
MATCH_FUNC(0x43E7F0)
void __cdecl sub_43E7F0(Vector3* lo, Vector3* hi, float step, float margin, RGE_Action_Object* obj,
                        int a6, int a7, R43E7F0* rot, Vector3 d, int mode)
{
    float half = step * 0.5f;
    g_667150 = 0;
    if (margin < 0.0f)
        margin = 0;
    g_667958_43E7F0[0].x = lo->x - half - margin;
    g_667958_43E7F0[0].z = lo->z - half - margin;
    int i = 1;
    do {
        g_667958_43E7F0[i].x = step + g_667958_43E7F0[i - 1].x;
        i++;
        g_667958_43E7F0[i - 1].z = lo->z - half - margin;
    } while (half + g_667958_43E7F0[i - 1].x <= margin + hi->x && i < 0x200);
    int n = i;
    for (; n < 0x200; ) {
        g_667958_43E7F0[n].x = half + hi->x + margin;
        g_667958_43E7F0[n].z = step + g_667958_43E7F0[n - 1].z;
        n++;
        if (half + g_667958_43E7F0[n - 1].z + margin > margin + hi->z)
            break;
    }
    int j = n;
    for (; j < 0x200; ) {
        g_667958_43E7F0[j].x = g_667958_43E7F0[j - 1].x - step;
        j++;
        g_667958_43E7F0[j - 1].z = half + hi->z + margin;
        if (g_667958_43E7F0[j - 1].x - half < lo->x - margin)
            break;
    }
    int k = j;
    for (; k < 0x200; k++) {
        if (g_667958_43E7F0[k - 1].z - half - step < lo->z - margin)
            break;
        g_667958_43E7F0[k].x = lo->x - half - margin;
        g_667958_43E7F0[k].z = g_667958_43E7F0[k - 1].z - step;
    }
    g_667150 = k;
    if (mode == 1) {
        for (int j = 0; j < g_667150; j++) {
            g_667958_43E7F0[j] = rot->Mul_487670(g_667958_43E7F0[j]);
            g_667958_43E7F0[j].x = d.x + g_667958_43E7F0[j].x;
            g_667958_43E7F0[j].y = d.y + g_667958_43E7F0[j].y;
            g_667958_43E7F0[j].z = d.z + g_667958_43E7F0[j].z;
        }
    }
    if (obj) {
        for (int k = 0; k < g_667150; ) {
            if (!obj->CanStand_48D680(g_667958_43E7F0[k].x, g_667958_43E7F0[k].z, (int*)a6, a7)) {
                for (int m = k + 1; m < g_667150; m++)
                    g_667958_43E7F0[m - 1] = g_667958_43E7F0[m];
                g_667150--;
            } else {
                k++;
            }
        }
    }
}
#endif

#ifndef MATCHED_NATIVE
// 0x43EA90 — index of the g_667958 point nearest to *p (-1 when none).
MATCH_FUNC(0x43EA90)
int __cdecl sub_43EA90(C_cluster_5CFC50* p)
{
    int best = -1;
    float best_d = 3.4028235e38f;
    for (int i = 0; i < g_667150; i++) {
        C_cluster_5CFC50 d;
        d = p->Sub_5CFC50(*(C_cluster_5CFC50*)&g_667958[i]);
        float len = (float)sqrt(d.x * d.x + d.z * d.z + d.y * d.y);
        if (len < best_d) {
            best_d = len;
            best = i;
        }
    }
    return best;
}
#endif
