// tu_440720.cpp: TU060 of the original link order (0x440720-0x440A90), low confidence; name: placeholder.
// Classes: none
// Assembled by Scripts/tu_move.py from Source/gfx/free_gfx.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/gfx/free_gfx.cpp
// free_gfx — gfx-region free functions migrated from Source/simple.
// Sections keep per-file order; preambles are carried only when the file's
// first marker lives in another module.
#include "app/C_vt61DA40.hpp"
#include "ui/C_TribePopUpHelp.hpp"
#include "Function.hpp"
#include "matched_mem.h"

extern int g_66d4b0;
extern int g_66d4b4;
extern int g_66d4b8;

// 0x4654A0 — clear 0x28 records of three dwords (stride 12) at 0x66d7e8.
struct S4654A0 {
public:
    int field_00;                 // +0
    int field_04;                 // +4
    int field_08;                 // +8
};
extern S4654A0 g_66d7e8[0x28];

#include "sim/C_vt627094.hpp"   // folded: S4654F0Unit

// 0x4655B0 — clamp a world point (x at +0, y at +8) into the game map
// (y is clamped against the map width too, as in the original).
#include "ui/C_vt6213C0.hpp"   // folded: S4655B0Map
#include "engine-late/C_vt62D238.hpp"   // folded: S4655B0World, T440760World
#include "sim/C_vt62C1E0.hpp"   // folded: S4655B0Game, SGApp_4E3960, T509F70Game, T5CD1C0App, TSedGame
class TRIBE_Game;
extern TRIBE_Game* g_game_6645c4;

struct TPalFix446D50 {
    int index;
    unsigned char r, g, b, pad;
};
extern TPalFix446D50 g_6521d8_446D50[];   // = g_6521d8 (typed TPalFix44 further down)

// 0x445850..0x446090: 8-bit DIB blit helpers (bitmap header: +4 width,
// +8 height, negative = top-down; 0x446050 gives stride/height/direction).
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_

#ifndef MATCHED_NATIVE
extern int g_66a9a4[];            // per-column source x of a scaled blit

#endif

#include "gfx/PaletteEntry.hpp"   // folded: T45F5C0Entry, TPalEntry446840, DAPalEntry, PalEntry422FF0, T4B9BB0Rgb, TPalEntry44, TPalEntry49
struct TPalFix44 {
    int index;
    unsigned char r, g, b, pad;
};
extern TPalFix44 g_6521d8[];
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

class S44GetBulk {
public:
    int Get_440730();
    int GetDesignH_4474F0();
    int GetDesignW_447500();
    int Get_44B9E0();
};

#include "gfx/S45SetBulk.hpp"

class S440720 {
public:
    char pad_00[0x1c];
    int Get_440720();
};

// Scalar deleting destructor wrappers.

#ifndef MATCHED_NATIVE
// 0x440760 — stdcall combat estimate between two unit-id lists (called from
// the AI at 0x581BA9): for each side, total hit points of the other side over
// the summed damage rate (unit +0x120 attack value / target +0x11C, or 0.1*hp
// when the attacker's AI +0xC0 check passes); FLT_MAX when nothing hits.
// Local views: unit AI object (+0x6C via 0x52BDA0), unit, world lookup.
class T440760AI {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void
    s04(); virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08();
    virtual void s09(); virtual void s0A(); virtual void s0B(); virtual void s0C(); virtual void
    s0D(); virtual void s0E(); virtual void s0F(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void
    s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s1A();
    virtual void s1B(); virtual void s1C(); virtual void s1D(); virtual void s1E(); virtual void
    s1F(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void
    s28(); virtual void s29(); virtual void s2A(); virtual void s2B(); virtual void s2C();
    virtual void s2D(); virtual void s2E(); virtual void s2F();
    virtual int Check_C0(int player, int a2);   // +0xC0
};
class T440760Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void
    s04(); virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08();
    virtual void s09(); virtual void s0A(); virtual void s0B(); virtual void s0C(); virtual void
    s0D(); virtual void s0E(); virtual void s0F(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void
    s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s1A();
    virtual void s1B(); virtual void s1C(); virtual void s1D(); virtual void s1E(); virtual void
    s1F(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void
    s28(); virtual void s29(); virtual void s2A(); virtual void s2B(); virtual void s2C();
    virtual void s2D(); virtual void s2E(); virtual void s2F(); virtual void s30(); virtual void
    s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void
    s3A(); virtual void s3B(); virtual void s3C(); virtual void s3D(); virtual void s3E();
    virtual void s3F(); virtual void s40(); virtual void s41(); virtual void s42(); virtual void
    s43(); virtual void s44(); virtual void s45(); virtual void s46();
    virtual float Get_11C();                    // +0x11C
    virtual float Get_120(T440760Unit* other);  // +0x120
    int field_04;                 // +0x04 owning player
    char pad_08[0x30 - 0x08];
    float field_30;               // +0x30 hit points
    T440760AI* AI_52BDA0();       // 0x52BDA0: returns +0x6C
};

#endif

// 0x440A20 — growable pointer array: reallocate the +0x00 table to hold n
// entries (or 32 more than now when n only just outgrows it), keeping the
// old entries. Returns 0 when the allocation fails.
// WIP: only diff is a register swap (original: count in ebx, new table in edi;
// ours the reverse). Tried ternary/||/&&/nested-if forms, reassigning n, local
// declaration orders, while loop, operator new, delete[], swapped loop tests.
#include "gfx/S440A20.hpp"

MATCH_FUNC(0x440720)
int S440720::Get_440720()
{
    return *(int*)((char*)this + 0x1c);
}

MATCH_FUNC(0x440730)
int S44GetBulk::Get_440730()
{
    return *(int*)((char*)this + 0xf0);
}

MATCH_FUNC(0x440740)
void M_440740()
{
}

MATCH_FUNC(0x440750)
void M_440750()
{
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x440760)
void __stdcall sub_440760(int* idsA, int nA, int* idsB, int nB, float* outA, float* outB)
{
    int i;
    int j;
    if (idsA == 0 || nA <= 0 || idsB == 0 || nB <= 0) {
        *outB = 3.4028235e38f;
        *outA = 3.4028235e38f;
        return;
    }
    float sumA = 0.0f;
    float hpB = 0.0f;
    for (i = 0; i < nB; i++) {
        RGE_Game_World* wi = g_game_6645c4->world_41C;
        T440760Unit* b = ((T440760Unit*)wi->GetObject_5EA420(idsB[i]));
        if (b == 0)
            continue;
        hpB += b->field_30;
        for (j = 0; j < nA; j++) {
            RGE_Game_World* wj = g_game_6645c4->world_41C;
            T440760Unit* a = ((T440760Unit*)wj->GetObject_5EA420(idsA[j]));
            if (a == 0 || a->AI_52BDA0() == 0)
                continue;
            float t = b->Get_120(a);
            if (t <= 1e-7f) {
                if (a->AI_52BDA0()->Check_C0(b->field_04, 0) == 1)
                    sumA += b->field_30 * 0.1f;
            } else
                sumA += t / a->Get_11C();
        }
    }
    if (sumA < 1e-7f)
        *outA = 3.4028235e38f;
    else
        *outA = hpB / sumA;
    float sumB = 0.0f;
    float hpA = 0.0f;
    for (i = 0; i < nA; i++) {
        RGE_Game_World* wi = g_game_6645c4->world_41C;
        T440760Unit* b = ((T440760Unit*)wi->GetObject_5EA420(idsA[i]));
        if (b == 0)
            continue;
        hpA += b->field_30;
        for (j = 0; j < nB; j++) {
            RGE_Game_World* wj = g_game_6645c4->world_41C;
            T440760Unit* a = ((T440760Unit*)wj->GetObject_5EA420(idsB[j]));
            if (a == 0 || a->AI_52BDA0() == 0)
                continue;
            float t = b->Get_120(a);
            if (t <= 1e-7f) {
                if (a->AI_52BDA0()->Check_C0(b->field_04, 0) == 1)
                    sumB += b->field_30 * 0.1f;
            } else
                sumB += t / a->Get_11C();
        }
    }
    if (sumB < 1e-7f)
        *outB = 3.4028235e38f;
    else
        *outB = hpA / sumB;
}
#endif

// Bucket RA-CS (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// w3 sweep (all still c->edi, p->ebx; the store order follows the registers):
// permute safe/--types/--loose, single-def `if (n < cap || (c = cap+32) <= n)
// c = n;`, dead `p = 0`/`c = 0` initialisers, `p != 0` return, operator new.
// W8 (ralog: c prio 31 w16 > p prio 23 w10): n reused as c, `c = n` init,
// while loop, `return (int)p`: still c->edi. Recommend park.
// prio scan 2026-12-17: c prio 31 -> 23 (tie behind p) matched; lever: no
// read-modify of c (compare cap+32 itself, c = n written in both arms).
MATCH_FUNC(0x440A20)
int S440A20::Grow_440A20(int n)
{
    int c;
    if (n >= cap_0c) {
        if (cap_0c + 32 > n)
            c = cap_0c + 32;
        else
            c = n;
    } else
        c = n;
    void** p = new void*[c];
    if (p == 0)
        return 0;
    for (int i = 0; i < cap_0c && i < c; i++)
        p[i] = data_00[i];
    delete data_00;
    data_00 = p;
    cap_0c = c;
    return 1;
}
