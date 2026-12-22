// C_global_669558 — bodies moved out of free_game.cpp by the class map's
// "0x669558" cluster. That attribution is wrong for 0x428460/0x428470: they are
// TCommunications_Handler (comm object) methods (0x4316A0 calls 0x428470 with
// ecx = this; the app calls 0x428460 on its +0x1B0 comm object). 0x669558 is the
// logger handle passed to 0x4378C0.
#include "Function.hpp"
#include "matched_mem.h"
#include "globals.hpp"
#include "game/C_global_66451C.hpp"
#include "game/Sc439CB0.hpp"

extern void __cdecl sub_4378C0(int a1, ...);

// The +0x130C window handle is reported through PostMessageA and the 0x4378C0
// logger by the two wrappers below.
extern int (__stdcall *g_61C32C)(int a1, int a2, int a3, int a4);

MATCH_FUNC(0x428460)
void TCommunications_Handler::PostNotify_428460(int a1)
{
    PostToWindow_428470(a1, 0);
}

// 0x428470 — post a 0x400 (WM_USER) message to the +0x130C window with the
// two arguments, then log the same pair through 0x4378C0.
MATCH_FUNC(0x428470)
void TCommunications_Handler::PostToWindow_428470(int a1, int a2)
{
    int hwnd = hwnd_130c;
    g_61C32C(hwnd, 0x400, a1, a2);
    sub_4378C0(g_669558, 0x64db80, a1, a2);
}

// 0x439CB0 — constructor seeding the 0x37 0x24-stride records.
extern void __cdecl Hook_439CB0_log(int a1, int a2, int a3);
MATCH_FUNC(0x439CB0)
TSyncChecker* TSyncChecker::Init_439CB0(int a1)
{
    comm_0 = (TCommunications_Handler*)a1;
    field_4 = 0x3e8;
    nextCheck_8 = 0xa;
    Hook_439CB0_log(g_669558, 0x651134, 0xa);
    int v = 1;
    field_c = v;
    enabled_24 = v;
    field_1c = v;
    field_18 = 0;
    recIndex_20 = 0;
    field_28 = 0;
    field_2c = 0;
    field_14 = 0;
    field_10 = 0;
    int* rec = &recs_38[0].field_8;
    for (int i = 0; i < 0x37; i++) {
        rec[-1] = 0;
        rec[0] = 0;
        rec[1] = 0;
        rec[2] = 0;
        rec[3] = 0;
        rec[4] = 0;
        rec[5] = 0;
        rec[6] = 0;
        rec[-2] = 0;
        rec += 0x24 / 4;
    }
    interval_34 = 0x28;
    return this;
}

// 0x439D40 — clear the 55 0x24-byte records (+0x38..+0x7F4); returns the end
// pointer (written against raw dword offsets: records at self[14..]).
MATCH_FUNC(0x439D40)
int* TSyncChecker::Clear_439D40()
{
    int* result = ((int*)this) + 16;
    int v2 = 55;
    do {
        *(result - 1) = 0;
        *result = 0;
        result[1] = 0;
        result[2] = 0;
        result[3] = 0;
        result[4] = 0;
        result[5] = 0;
        result[6] = 0;
        *(result - 2) = 0;
        result += 9;
        --v2;
    } while (v2);
    return result;
}

// 0x439D70 — record a sync sample: advance the 0x36-entry ring index (+0x20),
// store the nine values into that record (stored order a1 a2 a3 a5 a6 a7 a8
// a9 a4), raise +0x18 and run the compare 0x439E50.
MATCH_FUNC(0x439D70)
int TSyncChecker::AddRecord_439D70(int a1, unsigned a2, unsigned a3, int a4, unsigned a5,
                       int a6, int a7, int a8, int a9)
{
    if (!enabled_24)
        return 0;
    if ((unsigned)++recIndex_20 >= 0x36)
        recIndex_20 = 0;
    recs_38[recIndex_20].field_4 = a2;
    recs_38[recIndex_20].field_8 = a3;
    recs_38[recIndex_20].field_c = a5;
    recs_38[recIndex_20].field_10 = a6;
    recs_38[recIndex_20].field_14 = a7;
    recs_38[recIndex_20].field_18 = a8;
    recs_38[recIndex_20].field_1c = a9;
    recs_38[recIndex_20].field_20 = a4;
    recs_38[recIndex_20].player_0 = a1;
    field_18 = 1;
    return Compare_439E50(a1, a2, a3, a4, a5, a6, a7, a8, a9);
}

// 0x439E50 — with a pending sample (+0x18), compare it against the stored
// records 1..0x36: a record of the same turn (+0x04) must hold the same
// values, and one at the same time (+0x08) with another turn flags a
// mismatch. On a mismatch report it (0x43A080, message 0x17B9) and keep the
// time in +0x30; +0x1C holds the last result.
MATCH_FUNC(0x439E50)
int TSyncChecker::Compare_439E50(int a1, unsigned a2, unsigned a3, int a4, unsigned a5,
                             int a6, int a7, int a8, int a9)
{
    if (!field_18)
        return field_1c;
    field_18 = 0;
    field_1c = 0;
    int diff = 0;
    R439CB0Rec* r = &recs_38[1];
    unsigned i = 1;
    while (1) {
        if (r->field_8 == (int)a3 && r->field_4 != (int)a2)
            diff = 1;
        if ((r->field_4 == (int)a2
             && (r->field_c != (int)a5 || r->field_10 != a6 || r->field_14 != a7
                 || r->field_18 != a8 || r->field_1c != a9 || r->field_20 != a4))
            || diff) {
            Nop_43A080(a1, a2, a3, a5, a6, a7, a8, a9, a4);
            comm_0->PostToWindow_428470(0x17b9, a3);
            field_30 = a3;
            field_1c = 0;
            return 0;
        }
        i++;
        r++;
        if (i > 0x36)
            return field_1c = 1;
    }
}
