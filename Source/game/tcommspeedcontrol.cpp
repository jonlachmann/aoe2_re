// tcommspeedcontrol.cpp: TU052 of the original link order (0x438120-0x439CB0), low confidence; name: inferred: 26 of 49 functions are TCommSpeedControl.
// Classes: nv:0x438A00 nv:0x438ED0 nv:0x438F10 nv:0x439840
// Assembled by Scripts/tu_move.py from Source/game/C_cluster_438A00.cpp, Source/game/C_cluster_438ED0.cpp, Source/game/C_cluster_438F10.cpp, Source/game/C_cluster_439840.cpp, Source/game/S438120.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/game/S438120.cpp
#include "game/S438120.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "game/C_global_66451C.hpp"
#include "matched_mem.h"

extern int __cdecl sub_5FCE14(char* dst, char* fmt, int, int, int, int, int);
extern int __cdecl sub_5FCE14_4(char* dst, char* fmt, int, int);
extern int __cdecl sub_5FCE14_2(char* dst, char* fmt);
extern int __cdecl sub_5FCE14_3(char* dst, char* fmt, int);
extern int __cdecl sub_5FCE14_5(char* dst, char* fmt, int, int, int);
extern int __cdecl sub_5FCE14_6(char* dst, char* fmt, int, int, int, int);
extern void __cdecl sub_4378C0_8(int, int, char*, int, int, int, int, int);
extern "C" int __cdecl abs(int);

#pragma intrinsic(strcpy, strcat)

// The +0x100/+0x104 objects are the 0x2BC UI-state panels (0x4BEF50); the
// +0x2A4 field at that offset is refreshed by 0x4BF110.
#include "ui/S4BEF50.hpp"

// The +0x108 field points at the comm object (TCommunications_Handler); 0x42AAF0 is its
// pending-entry check.

extern "C" void sub_5F90B0(void* p);   // operator delete

#include "types/game/C_global_665344.h"

#pragma function(strcpy, strcat)

#pragma intrinsic(strcat)
#pragma intrinsic(strcpy)

// ---- from Source/game/C_cluster_438A00.cpp
// C_cluster_438A00 — bodies moved out of free_game.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"

// 0x438C00 — forward 50 through the object at +0x104.
#include "ui/S4BEF50.hpp"   // folded: T4BEFD0
#include "game/S438C00.hpp"

// ---- from Source/game/C_cluster_438ED0.cpp
#include "C_cluster_438ED0.hpp"
#include "globals.hpp"
#include "matched_mem.h"

extern void __cdecl sub_4378C0_3(int, char*, int);

// ---- from Source/game/C_cluster_438F10.cpp
#include "C_cluster_438F10.hpp"
#include "globals.hpp"   // structure pass 2: named guest data

// 0x438F00 — tail-call forwarder (this still in ecx) to the 0x438F10 teardown.
extern void sub_438F10();

#include "matched_mem.h"

extern void __cdecl Free_5F90B0(void* p);

struct WIN32_FIND_DATAA_439030 {
    unsigned long dwFileAttributes;     // +0x00
    unsigned long ftCreationTime[2];    // +0x04
    unsigned long ftLastAccessTime[2];  // +0x0C
    unsigned long ftLastWriteTimeLo;    // +0x14
    unsigned long ftLastWriteTimeHi;    // +0x18
    unsigned long nFileSizeHigh;        // +0x1C
    unsigned long nFileSizeLow;         // +0x20
    unsigned long dwReserved0;          // +0x24
    unsigned long dwReserved1;          // +0x28
    char cFileName[260];                // +0x2C
    char cAlternateFileName[14];
};
extern "C" __declspec(dllimport) void* __stdcall FindFirstFileA(const char*, WIN32_FIND_DATAA_439030*);
extern "C" __declspec(dllimport) int __stdcall FindNextFileA(void*, WIN32_FIND_DATAA_439030*);
extern "C" __declspec(dllimport) int __stdcall FindClose(void*);

extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);          // calloc
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);          // sprintf
extern int __cdecl sub_5FCE14_14(char* dst, char* fmt,
    int, int, int, int, int, int, int, int, int, int, int, int);
extern int __cdecl sub_5FDCD4(char* a1, int a2, int a3);           // _open
extern int __cdecl sub_5FDADE(int fh, void* buf, int n);           // _read
extern int __cdecl sub_5FDA2B(int a1);                             // _close

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// sub_438FA0 (VA 0x438FA0) - stdcall: copies a 16-byte (four dword) struct.
struct P438FA0 {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
};

extern char g_662be0[];

// 0x439410 — default header: version 0x11, clear +0x14/+0x18, the ten
// 0xA0-stride records at +0x5C4 and the name, then the GUID (an inlined
// memset intrinsic with its own zero register). Does not use this.
extern void __cdecl Hook_5FCE14_439410(void* a1, int a2);
struct R439410 {
    int field_0;
    char pad_04[0xa0 - 4];
};
struct T439410 {
    int field_0;                  // +0x00
    int field_4;                  // +0x04
    int field_8;                  // +0x08
    int field_c;                  // +0x0C
    int field_10;                 // +0x10
    int field_14;                 // +0x14
    int field_18;                 // +0x18
    char name_1c[0x5c4 - 0x1c];   // +0x1C
    R439410 recs[10];             // +0x5C4
};

extern "C" int __cdecl sub_5FF460(const char* a, const char* b);   // strcmp

extern "C" int __cdecl sub_5FDFB5(int fh, int off, int whence);    // _lseek
extern "C" int __cdecl sub_5FE04F(int fh, void* buf, int n);       // _write

extern char* __cdecl sub_5FCC80(char* s, char* sub);               // strstr

#pragma pack(push, 4)
struct WIN32_FIND_DATAA_439980 {
    unsigned long dwFileAttributes;     // +0x00
    unsigned long ftCreationTime[2];    // +0x04
    unsigned long ftLastAccessTime[2];  // +0x0C
    unsigned __int64 ftLastWriteTime;   // +0x14
    unsigned long nFileSizeHigh;        // +0x1C
    unsigned long nFileSizeLow;         // +0x20
    unsigned long dwReserved0;          // +0x24
    unsigned long dwReserved1;          // +0x28
    char cFileName[260];                // +0x2C
    char cAlternateFileName[14];
};
#pragma pack(pop)

extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char*);

// ---- from Source/game/C_cluster_439840.cpp
// C_cluster_439840 — bodies moved out of free_game.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "C_cluster_439840.hpp"
#include "matched_mem.h"

// 0x439C90 — free __cdecl forwarding call with two arguments.
class T439840 {
public:
    int Load_439840(void* dst, char* str);
};


// 0x438120 — constructor of the 0x1168 object: seeds the +0x108 parent pointer
// and the +0x118..+0x240 counters, fills the five 10-entry per-slot arrays and
// the 10x20 +0x244 table (0x1E), then `new`s two 0x2BC 0x4BEF50 panels into
// +0x104/+0x100 (EH states 0/1 -> the 0x4BEF50 call is an out-of-line ctor).
MATCH_FUNC(0x438120)
TCommSpeedControl* TCommSpeedControl::Init_438120(TCommunications_Handler* a1)
{
    comm_108 = a1;
    buf_11c = 10;
    optBuf_214 = 10;
    field_118 = 1;
    field_134 = 0;
    field_224 = 0;
    speedAdjusts_238 = 0;
    field_23c = 0;
    bufLeft_124 = 0;
    gran_12c = 0x5a;
    optGran_218 = 0x5a;
    field_138 = 0;
    field_128 = 0x1f4;
    field_228 = 0;
    field_22c = 0;
    field_230 = 0;
    field_234 = 0;
    pendingTurn_140 = 0;
    pendingBuf_120 = 0;
    pendingGran_130 = 0;
    for (int i = 0; i < 10; i++)
    {
        latency_144[i] = 0x1e;
        arr_16c[i] = 0;
        arr_1a8[i] = 0;
        playerFrame_1bc[i] = 0;
        playerLatency_1e4[i] = 0;
        for (int j = 0; j < 20; j++)
            latencyHistory_244[i][j] = 0x1e;
    }
    historyPos_240 = 0;
    maxLatency_20c = 0x1f4;
    frameTimer_104 = new S4BEF50;
    turnTimer_100 = new S4BEF50;
    return this;
}

// 0x4382B0 — destructor body: destroy and free the two 0x4BEF50 panels.
MATCH_FUNC(0x4382B0)
void TCommSpeedControl::Destroy_4382B0()
{
    S4BEF50* p = frameTimer_104;
    if (p)
    {
        p->Dtor_4BEFB0();
        sub_5F90B0(p);
    }
    p = turnTimer_100;
    if (p)
    {
        p->Dtor_4BEFB0();
        sub_5F90B0(p);
    }
}

// 0x4382F0 — build the settings summary at +0x564: the per-player
// +0x1BC, +0x144 and +0x1E4 values for accepted players 1..8, then +0x11C,
// +0x12C and the comm object's 0x4270D0 value, each formatted through the
// +0xD64 scratch buffer and appended.
MATCH_FUNC(0x4382F0)
char* TCommSpeedControl::Summary_4382F0()
{
    int i;
    text_564[0] = 0;
    for (i = 1; i < 9; i++)
    {
        if (g_comm_handler_664520->IsHumanPlayer_42D610(i))
        {
            sub_5FCE14_3(tmp_d64, g_str_d_650FDC, playerFrame_1bc[i]);
            strcat(text_564, tmp_d64);
        }
    }
    for (i = 1; i < 9; i++)
    {
        if (g_comm_handler_664520->IsHumanPlayer_42D610(i))
        {
            sub_5FCE14_3(tmp_d64, g_str_d_650FDC, latency_144[i]);
            strcat(text_564, tmp_d64);
        }
    }
    for (i = 1; i < 9; i++)
    {
        if (g_comm_handler_664520->IsHumanPlayer_42D610(i))
        {
            sub_5FCE14_3(tmp_d64, g_str_d_650FDC, playerLatency_1e4[i]);
            strcat(text_564, tmp_d64);
        }
    }
    sub_5FCE14_3(tmp_d64, g_str_d_650FDC, buf_11c);
    strcat(text_564, tmp_d64);
    sub_5FCE14_3(tmp_d64, g_str_d_650FDC, gran_12c);
    strcat(text_564, tmp_d64);
    sub_5FCE14_3(tmp_d64, g_str_s_64D2B8, ((C_global_665344*)g_comm_handler_664520)->Stats_4270D0());
    strcat(text_564, tmp_d64);
    return text_564;
}

// 0x438550 — seed one player's two per-slot tables: +0x1BC masked to a byte,
// +0x1E4 masked and scaled by 10. Players outside 1..9 are ignored.
MATCH_FUNC(0x438550)
void TCommSpeedControl::SetPlayerSpeed_438550(unsigned int player, unsigned char a2, unsigned char a3)
{
    if (player < 1 || player > 9)
        return;
    playerFrame_1bc[player] = a2;
    playerLatency_1e4[player] = a3 * 10;
}

// 0x438590 — clamp one player's +0x144 value: no work outside 1..9; a passing
// comm check raises values below 30 to 30, then all values cap at 0x1770; store
// the result and advance the +0x244 row cursor through AddLatencySample_438840.
MATCH_FUNC(0x438590)
void TCommSpeedControl::SetLatency_438590(unsigned int player, unsigned int a2)
{
    if (player < 1 || player > 9)
        return;
    if (comm_108->Cmp_42F620()) {
        if (a2 < 0x1e)
            a2 = 0x1e;
    }
    if (a2 > 0x1770)
        a2 = 0x1770;
    latency_144[player] = a2;
    AddLatencySample_438840(player, a2);
}

// 0x4385F0 — seed the next limits into +0x120/+0x130/+0x140, unless a budget
// window is already pending.
MATCH_FUNC(0x4385F0)
void TCommSpeedControl::ScheduleSpeed_4385F0(int a1, int a2, int a3)
{
    if (pendingTurn_140)
        return;
    pendingBuf_120 = a1;
    pendingGran_130 = a2;
    pendingTurn_140 = a3;
}

// 0x438620 — store the +0x118 dword setter.
MATCH_FUNC(0x438620)
void TCommSpeedControl::SetInt_438620(int v)
{
    field_118 = v;
}

// 0x438630 — getter for +0x238.
MATCH_FUNC(0x438630)
int TCommSpeedControl::GetSpeedAdjusts_438630()
{
    return speedAdjusts_238;
}

// 0x438640 — set the +0x23C flag, then when the comm check passes raise the
// +0x12C limit to at least 30; returns the (possibly raised) limit.
MATCH_FUNC(0x438640)
int TCommSpeedControl::M_438640()
{
    field_23c = 1;
    if (comm_108->Cmp_42F620()
        && (unsigned int)gran_12c < 0x1e)
        gran_12c = 0x1e;
    return gran_12c;
}

// 0x438680 — getter for +0x124.
MATCH_FUNC(0x438680)
int TCommSpeedControl::GetBufLeft_438680()
{
    return bufLeft_124;
}

// 0x438690 — increment and return +0x210.
MATCH_FUNC(0x438690)
int TCommSpeedControl::M_438690()
{
    int v = field_210;
    v++;
    field_210 = v;
    return v;
}

// 0x4386A0 — once +0x140 is nonzero, clear +0x224 and only when the comm
// object's +0x10C8 counter has reached it reset the budget, bump +0x238 and
// replace the current limits with the +0x120/+0x130 seeds.
MATCH_FUNC(0x4386A0)
void TCommSpeedControl::ApplyScheduledSpeed_4386A0()
{
    if (pendingTurn_140 == 0)
        return;
    field_224 = 0;
    unsigned int x = comm_108->turn_10c8;
    if (x < (unsigned int)pendingTurn_140)
        return;
    pendingTurn_140 = 0;
    speedAdjusts_238++;
    buf_11c = pendingBuf_120;
    gran_12c = pendingGran_130;
    pendingBuf_120 = 0;
    pendingGran_130 = 0;
}

// 0x438700 — reset the +0x100 panel clock, clear +0x234, run ApplyScheduledSpeed_4386A0 and set
// the +0x124 budget to +0x11C.
MATCH_FUNC(0x438700)
void TCommSpeedControl::StartTurn_438700()
{
    turnTimer_100->Tick_4BF040();
    field_234 = 0;
    ApplyScheduledSpeed_4386A0();
    bufLeft_124 = buf_11c;
}

// 0x438730 — player-slot update. Refresh the timing panel (0x4BF110 when the
// +0x23C flag is clear, 0x4BF040 when set), then on a nonzero +0x124 remaining
// budget measure elapsed (0x4BF020), charge +0x220 while the comm object's
// pending check passes, compute (field_11c - field_124) * field_12c into +0x22C,
// and compare it with +0x134 + elapsed: below clears +0x23C and advances the
// per-slot counters when a1 > 6 (return 0); otherwise sets +0x23C, decrements
// +0x124 and returns +0x12C (the original's eax still holds it; the old body
// fell off the end without a return value). A zero remaining budget returns 0.
MATCH_FUNC(0x438730)
int TCommSpeedControl::M_438730(unsigned int a1)
{
    if (field_23c)
        frameTimer_104->Tick_4BF040();
    else
        frameTimer_104->Restamp_4BF110();
    unsigned int rem = bufLeft_124;
    field_23c = 0;
    if (rem <= 0) {
        field_23c = 0;
        return 0;
    }
    field_228 = turnTimer_100->Elapsed_4BF020();
    if (comm_108->AllReachedTurn_42AAF0())
        field_220 += bufLeft_124;
    int budget = bufLeft_124;
    int span = buf_11c;
    span -= budget;
    span *= gran_12c;
    unsigned int c = span;
    field_22c = c;
    unsigned int total = field_134 + field_228;
    if (total < c) {
        if (a1 > 6) {
            field_230++;
            field_234++;
        }
        field_23c = 0;
        return 0;
    }
    field_23c = 1;
    bufLeft_124 = budget - 1;
    return gran_12c;
}

// 0x438820 — refresh the +0x104 panel's +0x2A4 clock and clear the +0x23C flag.
MATCH_FUNC(0x438820)
void TCommSpeedControl::M_438820()
{
    frameTimer_104->Restamp_4BF110();
    field_23c = 0;
}

// 0x438840 — store a2 at arr_244[a1][field_240], then advance the row cursor and
// wrap it at 20.
MATCH_FUNC(0x438840)
void TCommSpeedControl::AddLatencySample_438840(int a1, int a2)
{
    latencyHistory_244[a1][historyPos_240] = a2;
    unsigned n = ++historyPos_240;
    if (n >= 20)
        historyPos_240 = 0;
}

// 0x438880 — find the largest +0x144 per-slot value over players 1..9 that the
// comm object still accepts, store it at +0x20C, then return (max+5)/10 clamped
// to 1..255.
MATCH_FUNC(0x438880)
int TCommSpeedControl::M_438880()
{
    unsigned int best = 0;
    for (unsigned int i = 1; i <= 9; i++) {
        if (comm_108->IsHumanPlayer_42D610(i)) {
            unsigned int v = latency_144[i];
            if (best <= v)
                best = v;
        }
    }
    maxLatency_20c = best;
    unsigned int r = (best + 5) / 10;
    if (r <= 1)
        return 1;
    if (r >= 0xff)
        return 0xff;
    return r;
}

// 0x4388F0 — the raw per-player value: 0 outside players 1..9, else
// arr_144[player] (no comm-object check).
MATCH_FUNC(0x4388F0)
int TCommSpeedControl::GetLatency_4388F0(unsigned int player)
{
    if (player < 1 || player > 9)
        return 0;
    return latency_144[player];
}

// 0x438910 — the per-player latency: -1 when the player is outside 1..9 or the
// comm object rejects it, otherwise arr_144[player].
MATCH_FUNC(0x438910)
int TCommSpeedControl::Latency_438910(unsigned int player)
{
    if (player < 1 || player > 9)
        return -1;
    if (!comm_108->IsHumanPlayer_42D610(player))
        return -1;
    return latency_144[player];
}

// 0x438950 — rebuild the object's leading player summary string: copy the
// 0x650FEC header, then for each accepted player 1..9 format (0x650FE4,
// player, arr_144[player]) into a 24-byte local buffer and append it; returns
// this.
MATCH_FUNC(0x438950)
TCommSpeedControl* TCommSpeedControl::LatencyText_438950()
{
    strcpy((char*)this, g_str_latency_650FEC);
    int* p = &latency_144[1];
    unsigned int i = 1;
    do {
        if (comm_108->IsHumanPlayer_42D610(i)) {
            char buf[24];
            sub_5FCE14_4(buf, g_str_p_d_d_650FE4, i, *p);
            strcat((char*)this, buf);
        }
        i++;
        p++;
    } while (i <= 9);
    return this;
}

// 0x438A00 — format the +0x214 divisor result and the panel's 0x4BFD0(50)
// clamp into the 0x6655A0 buffer through the 0x650FF8 format string; returns the
// buffer.
MATCH_FUNC(0x438A00)
char* TCommSpeedControl::MeOptimalText_438A00()
{
    int a = OptimalBuf_438B80();
    int b = OptimalGran_438C10();
    int prod = a * b;
    int q = 0x3e8 / b;
    sub_5FCE14_6(g_comm_optimal_text_6655A0, g_str_meoptimal_buf_d_gran_d_targe_650FF8,
                 a, b, q, prod);
    return g_comm_optimal_text_6655A0;
}

// 0x438A40 — format the per-player timer text into the 0x6654A0 buffer:
// invalid players return 0; otherwise 0x4BF130(50) supplies one argument and
// +0x11C * +0x12C another, plus +0x124, through the 0x65103C format string.
MATCH_FUNC(0x438A40)
char* TCommSpeedControl::BufText_438A40(int player)
{
    if (player < 0 || player > 9)
        return 0;
    int b = gran_12c;
    int a = buf_11c;
    int elapsed = frameTimer_104->Stats_4BF130(0x32);
    int prod = a * b;
    int rem = bufLeft_124;
    sub_5FCE14(g_comm_turn_text_6654A0, g_str_buf_d_d_gran_d_ms_turn_d_ms_65103C,
               rem, a, b, prod, elapsed);
    return g_comm_turn_text_6654A0;
}

// 0x438AA0 — rebuild the per-player timer summary in the global 0x6653A0
// buffer: copy the 0x651090 header, then for each accepted player 1..9 format
// either the empty marker (0x651080) or (0x65106C, player, 1000/arr_1BC[i],
// arr_1E4[i]) into the 24-byte local buffer and append it. Returns 0x6653A0.
MATCH_FUNC(0x438AA0)
char* TCommSpeedControl::PlrSpeedText_438AA0()
{
    strcpy(g_plr_speed_text_6653A0, g_str_plrspeed_651090);
    int i = 1;
    int* p = &playerFrame_1bc[1];
    do {
        if (comm_108->IsHumanPlayer_42D610(i)) {
            char buf[24];
            if (*p == 0) {
                sub_5FCE14_2(buf, g_str_out_of_range_651080);
            } else {
                int other = *(int*)((char*)p + 0x28);
                unsigned int q = 0x3e8 / (unsigned int)*p;
                sub_5FCE14_5(buf, g_str_p_d_fr_d_lat_d_65106C, i, q, other);
            }
            strcat(g_plr_speed_text_6653A0, buf);
        }
        i++;
        p++;
    } while (i <= 9);
    return g_plr_speed_text_6653A0;
}

// 0x438B80 — the largest accepted +0x144 value over players 1..9 divided by
// +0x12C, clamped between the 0x7D0 divisor result and 4, then +1 into +0x214.
MATCH_FUNC(0x438B80)
int TCommSpeedControl::OptimalBuf_438B80()
{
    unsigned int best = 0;
    int* p = &latency_144[1];
    for (int i = 1; i <= 9; i++, p++) {
        if (comm_108->IsHumanPlayer_42D610(i)) {
            unsigned int v = *p;
            if (best <= v)
                best = v;
        }
    }
    unsigned int limit = gran_12c;
    unsigned int x = best / limit;
    optBuf_214 = x;
    unsigned int y = 0x7d0 / limit;
    if (x >= y)
        x = y;
    optBuf_214 = x;
    if (x <= 4)
        x = 4;
    optBuf_214 = x;
    int ret = x + 1;
    optBuf_214 = ret;
    return ret;
}

MATCH_FUNC(0x438C00)
int S438C00::M_438C00()
{
    return frameTimer_104->Avg_4BEFD0(50);
}

// 0x438C10 — the panel's 0x4BFD0(50) value clamped to 0x1E..0x96 into +0x218;
// returns the clamped value.
MATCH_FUNC(0x438C10)
int TCommSpeedControl::OptimalGran_438C10()
{
    unsigned int v = frameTimer_104->M_4BFD0(0x32);
    optGran_218 = v;
    if (v > 0x96)
        v = 0x96;
    optGran_218 = v;
    if (v < 0x1e)
        v = 0x1e;
    optGran_218 = v;
    return v;
}

// 0x438C50 — per-turn player latency update. The comm object must pass its
// pending check, no budget window may remain, the counted turn may not be under
// 0x14, and this slot update only fires on the fifth call. It then takes the
// largest +0x144 and +0x1E4 values over accepted players 1..9, derives the
// low/high timing divisors, compares them with +0x11C/+0x12C, writes the two
// results through the out pointers and seeds the next +0x120/+0x130/+0x140
// window on arg3.
//
// The log call's fifth argument is pnew (an earlier WIP passed span: that
// logic bug was the whole "ebp saved late" register diff). The pold/pnew
// arms are one `if (a && b) else if` chain; `v1 = 0` before span gives v1 the
// lower symbol id, so `span * v1` keeps span as the imul destination.
MATCH_FUNC(0x438C50)
int TCommSpeedControl::AdjustSpeed_438C50(int* a1, int* a2, int a3)
{
    if (!comm_108->IsHost_42D490())
        return 0;
    if (pendingTurn_140 != 0)
        return 0;
    TCommunications_Handler* comm = comm_108;
    unsigned int sum = comm->cmdTurnOffset_1e70 + comm->turn_10c8;
    if (sum < 0x14)
        return 0;
    unsigned int c = ++field_224;
    if (c < 5)
        return 0;
    unsigned int low = 0x1e;
    int i = 1;
    unsigned int high = 0x1e;
    int* p = &playerLatency_1e4[1];
    for (; i <= 9; i++, p++) {
        if (comm_108->IsHumanPlayer_42D610(i)) {
            unsigned int vlo = *(p - 10);
            if (low <= vlo)
                low = vlo;
            unsigned int vhi = *p;
            if (high <= vhi)
                high = vhi;
        }
    }
    unsigned int v1 = 0;
    unsigned int span = ((low + 5) / 10) * 10;
    if (span > 0x96)
        span = 0x96;
    int limit = gran_12c;
    int delta = abs((int)span - limit);
    if ((unsigned int)delta < 0xa)
        span = limit;
    if (span < 0x1e)
        span = 0x1e;
    v1 = (high + 0x64) / span;
    unsigned int v2 = 0x7d0 / span;
    unsigned int minv = 0xfa / span + 1;
    if (minv <= 4)
        minv = 4;
    if (v1 >= v2)
        v1 = v2;
    if (v1 <= minv)
        v1 = minv;
    int pnew = (int)span * (int)v1;
    int pold = buf_11c * gran_12c;
    unsigned int delta2 = abs(pnew - pold);
    if ((unsigned int)pold > (unsigned int)pnew && delta2 > 0xfa) {
            int k = abs(pold - 0xfa);
            if ((unsigned int)k <= 0xfa)
                k = 0xfa;
            v1 = (unsigned int)k / span;
            if (v1 <= minv)
                v1 = minv;
    } else if ((unsigned int)pold < (unsigned int)pnew) {
        if (delta2 > 0x2ee) {
            int k = pold + 0x2ee;
            if ((unsigned int)k >= 0x7d0)
                k = 0x7d0;
            v1 = (unsigned int)k / span;
            if (v1 < v2)
                v1 = v1;
            else
                v1 = v2;
        }
    }
    if (span == (unsigned int)gran_12c && v1 == (unsigned int)buf_11c)
        return 0;
    sub_4378C0_8(g_comm_handler_664520->log_160c, 6, g_str_otmsec_d_ntmsec_d_delta_d_sb_65109C,
                 pold, pnew, delta2, v1, (int)span);
    *a1 = span;
    *a2 = v1;
    if (a3 != 0 && field_118 != 0) {
        ScheduleSpeed_4385F0(v1, (int)span, sum);
        comm_108->M_42A930(v1, (int)span, 0);
    }
    return 1;
}

// 0x438EB0 — log one integer through the 0x6510D0 format; the caller enters
// this through the object's member ABI but the body ignores `this`.
MATCH_FUNC(0x438EB0)
void C_cluster_438ED0::M_438EB0(int a1)
{
    sub_4378C0_3(g_669558, g_str_speed_set_v1_d_6510D0, a1);
}

MATCH_FUNC(0x438ED0)
C_cluster_438ED0* C_cluster_438ED0::M_438ED0(T438ED0Obj* owner)
{
    owner_0 = owner;
    field_e54 = 0;
    field_e58 = 0;
    this->M_439950();
    return this;
}

MATCH_FUNC(0x438F00)
void __cdecl sub_438F00()
{
    sub_438F10();
}

// 0x438F10 — free the 0x20-stride records at +0xE54 and then the array
// itself, clearing the +0xE58 count; a null array only clears the count.
MATCH_FUNC(0x438F10)
void TSavedGameList::M_438F10()
{
    if (records_E54 != 0)
    {
        for (int i = 0; i < count_E58; i++)
        {
            int p = (int)records_E54[i].fileName_0;
            if (p != 0)
                Free_5F90B0((void*)p);
            records_E54[i].fileName_0 = 0;
        }
        Free_5F90B0(records_E54);
        records_E54 = 0;
        count_E58 = 0;
    }
    else
    {
        count_E58 = 0;
    }
}

MATCH_FUNC(0x438FA0)
extern "C" void __stdcall sub_438FA0(P438FA0* dst, P438FA0* src)
{
    *dst = *src;
}

// 0x438FD0 — format a 0x14-byte saved-game header into arg1 with the
// 0x6510E0 format: dword +0, words +4/+6, then bytes +8..+0x10.
MATCH_FUNC(0x438FD0)
void TSavedGameList::M_438FD0(char* dst, R438FD0Data* src)
{
    sub_5FCE14_14(dst, g_str_u_u_u_d_d_d_d_d_d_d_d_6510E0, src->field_0,
                  src->field_4, src->field_6, src->field_8, src->field_9,
                  src->field_a, src->field_b, src->field_c, src->field_d,
                  src->field_e, src->field_f, src->field_10);
}

// 0x439030 — rebuild the saved-game list: clear it (0x438F10), count the
// "*.mgs" files in "c:\\" (when the app's +0xB44 flag is set) or the game's
// save directory (0x439610), then read each name, ftLastWriteTime and 16-byte
// header into a scratch array and selection-sort it into the +0xE54 array:
// each pass takes the newest remaining entry (zeroing its time) and stores
// it from the top index down, so the last index is the newest and index 0
// the oldest. Scratch names and array are freed afterwards.
// logic-check 2026-12-17: +0x8 immediate flag is false positive; original
// add eax,8 and ours lea edi,[ecx+8] both address tmp[j].time_8 (+0x8).
//
// WIP: everything matches except the max-search inner loop. The original
// keeps the running unsigned __int64 max in edx:esi and loads each half of
// tmp[j].time_8 lazily into ebp (no CSE with the `t = tmp[j].time_8`
// reload); VC6 here CSEs both halves into ecx/edx, runs out of registers and
// spills t.lo to [esp+0x24] (frame 0x260 vs 0x258). Also field_E54[i]
// addresses come out [field+off] where the original has [off+field].
// Tried without effect: pointer walk vs index (both sides), inline compare
// helper, x temporary, signed/unsigned field/t mixes, FILETIME struct with
// unsigned __int64 casts, split hi/lo compare (fixes the frame, wrong shape),
// for vs do-while (do-while needed), cached count, i[field_E54],
// t < x / !(x <= t) / signed __int64 compare forms.
// Bucket RA-SPILL (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// W9-5: `best = j; t = tmp[best].time_8;` still CSEs (84). Park candidate.
WIP_FUNC(0x439030)
void TSavedGameList::Scan_439030()
{
    int best = 0;
    unsigned __int64 t;
    int j;
    char path[260];
    WIN32_FIND_DATAA_439030 fd;
    int count = 0;

    M_438F10();
    if (((TRIBE_Game*)ADDR(g_game_6645c4))->GetB44_421730())
        sub_5FCE14(path, "%s%s", "c:\\", "*.mgs");
    else
        sub_5FCE14(path, "%s%s", Dir_439610(), "*.mgs");

    void* h = FindFirstFileA(path, &fd);
    if (h != (void*)-1)
    {
        do
            count++;
        while (FindNextFileA(h, &fd));
    }
    FindClose(h);
    count_E58 = count;
    if (count == 0)
        return;

    R438F10* tmp = (R438F10*)sub_5F8FF0(count, 0x20);
    records_E54 = (R438F10*)sub_5F8FF0(count, 0x20);
    h = FindFirstFileA(path, &fd);
    if (h != (void*)-1)
    {
        R438F10* r = tmp;
        do
        {
            sub_5FCE14(path, "%s", fd.cFileName);
            r->fileName_0 = 0;
            r->fileName_0 = (char*)sub_5F8FF0(strlen(path) + 1, 1);
            strcpy(r->fileName_0, path);
            r->fileName_0[strlen(path)] = 0;
            ((unsigned long*)&r->time_8)[1] = fd.ftLastWriteTimeHi;
            ((unsigned long*)&r->time_8)[0] = fd.ftLastWriteTimeLo;
            if (((TRIBE_Game*)ADDR(g_game_6645c4))->GetB44_421730())
                sub_5FCE14(path, "%s%s", "c:\\", fd.cFileName);
            else
                sub_5FCE14(path, "%s%s", Dir_439610(), fd.cFileName);
            int f = sub_5FDCD4(path, 0x8002, 0x180);   // _O_RDONLY | _O_BINARY
            if (f != -1)
                sub_5FDADE(f, &r->data_10, 0x10);
            sub_5FDA2B(f);
            if (!FindNextFileA(h, &fd))
                break;
            r++;
        } while (1);
    }
    FindClose(h);

    int i = count_E58 - 1;
    do
    {
        t = 0;
        for (j = 0; j < count_E58; j++)
        {
            if (tmp[j].time_8 > t)
            {
                t = tmp[j].time_8;
                best = j;
            }
        }
        records_E54[i].fileName_0 = 0;
        records_E54[i].fileName_0 = (char*)sub_5F8FF0(strlen(tmp[best].fileName_0) + 1, 1);
        strcpy(records_E54[i].fileName_0, tmp[best].fileName_0);
        records_E54[i].fileName_0[strlen(tmp[best].fileName_0)] = 0;
        records_E54[i].time_8 = tmp[best].time_8;
        Copy_438FA0(&records_E54[i].data_10, &tmp[best].data_10);
        tmp[best].time_8 = 0;
        i--;
    } while (i >= 0);

    for (j = 0; j < count_E58; j++)
        Free_5F90B0(tmp[j].fileName_0);
    Free_5F90B0(tmp);
}

// 0x4393A0 — copy record i's file name into out ("" when out of range).
MATCH_FUNC(0x4393A0)
void TSavedGameList::GetName_4393A0(int i, char* out)
{
    strcpy(out, g_662be0);
    if (records_E54 != 0 && i < count_E58)
        strcpy(out, records_E54[i].fileName_0);
}

#pragma intrinsic(memset)
MATCH_FUNC(0x439410)
void TSavedGameList::Default_439410(R439840Hdr* h)
{
    T439410* a1 = (T439410*)h;
    a1->field_10 = 0x11;
    a1->field_14 = 0;
    a1->field_18 = 0;
    for (int i = 0; i < 10; i++)
        a1->recs[i].field_0 = 0;
    Hook_5FCE14_439410(a1->name_1c, 0x662be0);
    memset(a1, 0, 16);
}
#pragma function(memset)
#pragma function(memset)

// 0x439460 — find the saved game whose header GUID equals guid; copy its
// name into out and stop early when its +0x58C value equals v.
MATCH_FUNC(0x439460)
int TSavedGameList::FindGuid_439460(G4396F0* guid, int v, char* out)
{
    int found = 0;
    for (int i = 0; i < count_E58; i++)
    {
        R439840Hdr h;
        Load_439C90(&h, records_E54[i].fileName_0);
        if (GuidEq_4396F0(guid, &h.guid_0))
        {
            found = 1;
            strcpy(out, h.name_1c);
            if (h.field_58c == v)
                break;
        }
    }
    return found;
}

// 0x439530 — as 0x439460, but match the GUID formatted by 0x438FD0 as text.
MATCH_FUNC(0x439530)
int TSavedGameList::FindText_439530(char* text, int v, char* out)
{
    int found = 0;
    for (int i = 0; i < count_E58; i++)
    {
        char buf[0x80];
        R439840Hdr h;
        Load_439C90(&h, records_E54[i].fileName_0);
        M_438FD0(buf, (R438FD0Data*)&h);
        if (!sub_5FF460(buf, text))
        {
            found = 1;
            strcpy(out, h.name_1c);
            if (h.field_58c == v)
                break;
        }
    }
    return found;
}

// 0x439610 — the saved-game directory (game options +0xC3F). Does not use
// this.
MATCH_FUNC(0x439610)
char* TSavedGameList::Dir_439610()
{
    return ((char*)*(int**)(((char*)ADDR(g_game_6645c4)) + 0x24) + 0xc3f);
}

// 0x439620 — write the 0xE48-byte header to name (version 0x11) and rescan.
MATCH_FUNC(0x439620)
int TSavedGameList::Save_439620(R439840Hdr* h, char* name)
{
    char path[260];
    h->version_10 = 0x11;
    if (((TRIBE_Game*)ADDR(g_game_6645c4))->GetB44_421730())
        sub_5FCE14(path, "%s%s", "c:\\", name);
    else
        sub_5FCE14(path, "%s%s", Dir_439610(), name);
    int f = sub_5FDCD4(path, 0x8102, 0x180);
    if (f == -1)
        return 0;
    sub_5FDFB5(f, 0, 0);
    sub_5FE04F(f, h, 0xe48);
    sub_5FDA2B(f);
    Scan_439030();
    return 1;
}

// 0x4396F0 — field-by-field GUID equality.
MATCH_FUNC(0x4396F0)
int TSavedGameList::GuidEq_4396F0(G4396F0* a, G4396F0* b)
{
    if (a->d1 == b->d1 && a->d2 == b->d2 && a->d3 == b->d3
        && a->d4[0] == b->d4[0] && a->d4[1] == b->d4[1]
        && a->d4[2] == b->d4[2] && a->d4[3] == b->d4[3]
        && a->d4[4] == b->d4[4] && a->d4[5] == b->d4[5]
        && a->d4[6] == b->d4[6] && a->d4[7] == b->d4[7])
        return 1;
    return 0;
}

// 0x439780 — find a record whose cached GUID equals guid and whose header
// is valid (+0x18); copy its name into out.
MATCH_FUNC(0x439780)
int TSavedGameList::FindValid_439780(G4396F0* guid, char* out)
{
    for (int i = 0; i < count_E58; i++)
    {
        if (GuidEq_4396F0(guid, (G4396F0*)&records_E54[i].data_10))
        {
            R439840Hdr h;
            Default_439410(&h);
            Load_439840(&h, records_E54[i].fileName_0);
            if (!h.valid_18)
            {
                strcpy(out, records_E54[i].fileName_0);
                return 1;
            }
        }
    }
    return 0;
}

// 0x439840 — read the 0xE48-byte header of name (a bare name is looked up
// in the saved-game directory); 1 when it is version 0x11.
MATCH_FUNC(0x439840)
int TSavedGameList::Load_439840(R439840Hdr* h, char* name)
{
    char path[260];
    if (!records_E54)
        return 0;
    Default_439410(h);
    if (!sub_5FCC80(name, "\\")) {
        if (((TRIBE_Game*)ADDR(g_game_6645c4))->GetB44_421730())
            sub_5FCE14(path, "%s%s", "c:\\", name);
        else
            sub_5FCE14(path, "%s%s", Dir_439610(), name);
    } else {
        sub_5FCE14(path, name);
    }
    int f = sub_5FDCD4(path, 0x8002, 0x180);
    if (f == -1)
        return 0;
    sub_5FDFB5(f, 0, 0);
    sub_5FDADE(f, h, 0xe48);
    if (h->version_10 != 0x11)
        return 0;
    sub_5FDA2B(f);
    return 1;
}

MATCH_FUNC(0x439950)
void C_cluster_438ED0::M_439950()
{
    field_4 = owner_0->field_160c;
    this->Scan_439030();
    this->Default_439410(&field_0c);
}

// 0x439980 — pick the save slot name: the first of 30 numbered files that
// does not exist, else the one with the oldest ftLastWriteTime.
MATCH_FUNC(0x439980)
int TSavedGameList::FreeSlot_439980(char* out)
{
    WIN32_FIND_DATAA_439980 fd;
    char path[260];
    int best = 0;
    unsigned __int64 t = 0;
    int i;
    for (i = 0; i < 30; i++)
    {
        if (((TRIBE_Game*)ADDR(g_game_6645c4))->GetB44_421730())
            sub_5FCE14(path, g_str_s_tempsave_d_mgs_651114, "c:\\", i);
        else
            sub_5FCE14(path, g_str_s_tempsave_d_mgs_651114, Dir_439610(), i);
        void* h = FindFirstFileA(path, (WIN32_FIND_DATAA_439030*)&fd);
        if (h == (void*)-1)
            break;
                if (t == 0)
        {
            ((unsigned long*)&t)[1] = ((unsigned long*)&fd.ftLastWriteTime)[1];
            ((unsigned long*)&t)[0] = ((unsigned long*)&fd.ftLastWriteTime)[0];
        }
        else if (t > fd.ftLastWriteTime)
        {
            ((unsigned long*)&t)[1] = ((unsigned long*)&fd.ftLastWriteTime)[1];
            ((unsigned long*)&t)[0] = ((unsigned long*)&fd.ftLastWriteTime)[0];
            best = i;
        }
        FindClose(h);
    }
    if (i < 30)
        sub_5FCE14(out, g_str_tempsave_d_mgs_651104, i);
    else
        sub_5FCE14(out, g_str_tempsave_d_mgs_651104, best);
    return 1;
}

// 0x439A70 — delete saved game name from the save directory and rescan.
MATCH_FUNC(0x439A70)
void TSavedGameList::Delete_439A70(char* name)
{
    char path[260];
    if (((TRIBE_Game*)ADDR(g_game_6645c4))->GetB44_421730())
        sub_5FCE14(path, "%s%s", "c:\\", name);
    else
        sub_5FCE14(path, "%s%s", Dir_439610(), name);
    DeleteFileA(path);
    Scan_439030();
}

// 0x439AE0 — delete every "tempsave" file whose cached GUID equals guid
// and whose header is not flagged valid (+0x18), then rescan.
MATCH_FUNC(0x439AE0)
void TSavedGameList::DeleteTemp_439AE0(G4396F0* guid)
{
    char path[260];
    R439840Hdr h;
    for (int i = 0; i < count_E58; i++)
    {
        if (GuidEq_4396F0((G4396F0*)&records_E54[i].data_10, guid))
        {
            Load_439840(&h, records_E54[i].fileName_0);
            if (((TRIBE_Game*)ADDR(g_game_6645c4))->GetB44_421730())
                sub_5FCE14(path, "%s%s", "c:\\", records_E54[i].fileName_0);
            else
                sub_5FCE14(path, "%s%s", Dir_439610(), records_E54[i].fileName_0);
            if (!h.valid_18 && sub_5FCC80(path, "tempsave"))
                DeleteFileA(path);
        }
    }
    Scan_439030();
}

// 0x439BD0 — save header h: a valid (+0x18) header keeps its own name;
// otherwise reuse the file holding the same GUID (0x439780) or a free slot
// (0x439980) and store that name into the header.
// WIP: the original keeps both strcpy expansions separate (the +0x18 = 0
// store sits between the else-branch strlen and copy) and returns 0/1 from
// two epilogues after `test eax,eax; jne`; ours sinks the store after the
// copy and folds the return into neg/sbb/neg. Tried: store before/after the
// strcpy (before: VC6 cross-jumps both strcpys), memcpy(strlen+1) with the
// store between, return inside each branch, if(r) return 1 / ternary /
// int r flag forms. Remaining: store position + register rotation
// (FindValid edx/FreeSlot eax vs ours ecx/edx) + return shape.
// W4-01: `int r = Save(); if (!r) return r; return 1;` and `if (r) return 1;
// return r;` still fold to setne; store-before-strcpy merges the copies.
// W5-02: one block-scoped `char buf[260]` per arm + `name = buf` keeps the two
// strcpy copies separate with the store between strlen and copy (like the
// original); falling off the end (`if (Save(..)) return 1;`) drops the
// neg/sbb but shares one epilogue (orig has two). Left: lea eax/ecx rotation
// for the Save arg, FindValid push order, the duplicated epilogue.
// W8-7: `goto fail`, a switch on the result, `if (r == 0) return r;` all fold
// to neg/sbb (28-29).
// 2026-12-21 (28 -> 12): the Save call and its return written in both arms (the original
// cross-jumps the valid arm into the other's call after its own `lea ecx,path`), with
// per-arm buffers, and the `valid_18 = 0` store written before the strcpy (VC6 then
// schedules it after the copy, like the original). Left: the `!Save -> 0 / 1` return
// still folds to neg/sbb/neg (orig: test/jne, two epilogues); == 0 / != 0 / int r /
// r = 0 / goto-fail / mixed per-arm shapes: 12..26.
// 2026-12-21 wave 5 (12 -> MATCH): only the `return 0` per arm and one shared `return 1` after
// the if/else: with both returns in each arm C2 folds them to neg/sbb/neg.
MATCH_FUNC(0x439BD0)
int TSavedGameList::SaveAuto_439BD0(R439840Hdr* h)
{
    if (h->valid_18)
    {
        char path[260];
        strcpy(path, h->name_1c);
        if (!Save_439620(h, path))
            return 0;
    }
    else
    {
        char path[260];
        if (!FindValid_439780(&h->guid_0, path))
            FreeSlot_439980(path);
        h->valid_18 = 0;
        strcpy(h->name_1c, path);
        if (!Save_439620(h, path))
            return 0;
    }
    return 1;
}

MATCH_FUNC(0x439C90)
int C_cluster_439840::M_439C90(void* dst, char* str)
{
    return ((T439840*)this)->Load_439840(dst, str);
}
