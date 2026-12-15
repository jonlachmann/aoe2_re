#include "game/S438120.hpp"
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

// The +0x108 field points at the comm object (C_global_66451C); 0x42AAF0 is its
// pending-entry check.
class C66451CComm {
public:
    char pad_00[0x10c8];
    int field_10c8;               // +0x10C8
    char pad_10cc[0x1e70 - 0x10cc];
    unsigned char field_1e70;     // +0x1E70
    int AllReachedTurn_42AAF0();
    int IsHost_42D490();
    int IsHumanPlayer_42D610(int player);
    int M_42F620();
    int M_42A930(int a1, int a2, int a3);
};

// 0x438120 — constructor of the 0x1168 object: seeds the +0x108 parent pointer
// and the +0x118..+0x240 counters, fills the five 10-entry per-slot arrays and
// the 10x20 +0x244 table (0x1E), then `new`s two 0x2BC 0x4BEF50 panels into
// +0x104/+0x100 (EH states 0/1 -> the 0x4BEF50 call is an out-of-line ctor).
MATCH_FUNC(0x438120)
S438120* S438120::Init_438120(int a1)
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

extern "C" void sub_5F90B0(void* p);   // operator delete

// 0x4382B0 — destructor body: destroy and free the two 0x4BEF50 panels.
MATCH_FUNC(0x4382B0)
void S438120::Destroy_4382B0()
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

class T4270D0 {
public:
    int Stats_4270D0();
};

// 0x4382F0 — build the settings summary at +0x564: the per-player
// +0x1BC, +0x144 and +0x1E4 values for accepted players 1..8, then +0x11C,
// +0x12C and the comm object's 0x4270D0 value, each formatted through the
// +0xD64 scratch buffer and appended.
MATCH_FUNC(0x4382F0)
char* S438120::Summary_4382F0()
{
    int i;
    text_564[0] = 0;
    for (i = 1; i < 9; i++)
    {
        if (g_664520->IsHumanPlayer_42D610(i))
        {
            sub_5FCE14_3(tmp_d64, (char*)ADDR(0x650fdc), playerFrame_1bc[i]);
            strcat(text_564, tmp_d64);
        }
    }
    for (i = 1; i < 9; i++)
    {
        if (g_664520->IsHumanPlayer_42D610(i))
        {
            sub_5FCE14_3(tmp_d64, (char*)ADDR(0x650fdc), latency_144[i]);
            strcat(text_564, tmp_d64);
        }
    }
    for (i = 1; i < 9; i++)
    {
        if (g_664520->IsHumanPlayer_42D610(i))
        {
            sub_5FCE14_3(tmp_d64, (char*)ADDR(0x650fdc), playerLatency_1e4[i]);
            strcat(text_564, tmp_d64);
        }
    }
    sub_5FCE14_3(tmp_d64, (char*)ADDR(0x650fdc), buf_11c);
    strcat(text_564, tmp_d64);
    sub_5FCE14_3(tmp_d64, (char*)ADDR(0x650fdc), gran_12c);
    strcat(text_564, tmp_d64);
    sub_5FCE14_3(tmp_d64, (char*)ADDR(0x64d2b8), ((T4270D0*)g_664520)->Stats_4270D0());
    strcat(text_564, tmp_d64);
    return text_564;
}

// 0x438620 — store the +0x118 dword setter.
MATCH_FUNC(0x438620)
void S438120::SetInt_438620(int v)
{
    field_118 = v;
}

// 0x438550 — seed one player's two per-slot tables: +0x1BC masked to a byte,
// +0x1E4 masked and scaled by 10. Players outside 1..9 are ignored.
MATCH_FUNC(0x438550)
void S438120::SetPlayerSpeed_438550(unsigned int player, unsigned char a2, unsigned char a3)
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
void S438120::SetLatency_438590(unsigned int player, unsigned int a2)
{
    if (player < 1 || player > 9)
        return;
    if (((C66451CComm*)comm_108)->M_42F620()) {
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
void S438120::ScheduleSpeed_4385F0(int a1, int a2, int a3)
{
    if (pendingTurn_140)
        return;
    pendingBuf_120 = a1;
    pendingGran_130 = a2;
    pendingTurn_140 = a3;
}

// 0x438630 — getter for +0x238.
MATCH_FUNC(0x438630)
int S438120::GetSpeedAdjusts_438630()
{
    return speedAdjusts_238;
}

// 0x438640 — set the +0x23C flag, then when the comm check passes raise the
// +0x12C limit to at least 30; returns the (possibly raised) limit.
MATCH_FUNC(0x438640)
int S438120::M_438640()
{
    field_23c = 1;
    if (((C66451CComm*)comm_108)->M_42F620()
        && (unsigned int)gran_12c < 0x1e)
        gran_12c = 0x1e;
    return gran_12c;
}

// 0x438680 — getter for +0x124.
MATCH_FUNC(0x438680)
int S438120::GetBufLeft_438680()
{
    return bufLeft_124;
}

// 0x438690 — increment and return +0x210.
MATCH_FUNC(0x438690)
int S438120::M_438690()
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
void S438120::ApplyScheduledSpeed_4386A0()
{
    if (pendingTurn_140 == 0)
        return;
    field_224 = 0;
    unsigned int x = ((C66451CComm*)comm_108)->field_10c8;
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
void S438120::StartTurn_438700()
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
// per-slot counters when a1 <= 6 (return 0); otherwise sets +0x23C and
// decrements +0x124. A zero remaining budget returns 0.
// WIP: 240/240 bytes; logic, block layout and unsigned branches match. Only
// register allocation differs: original budget in edx / c result ecx / total
// ebx+ebp; ours budget ecx / c eax / total edx+ebx. Tried budget/span locals in
// several orders, direct expression, and permute.py (best 20 == current).
// W4-01: five more local orders (mul/base/el named, store before/after the
// total): identical output; the original's transient push/pop ebp around
// `field_134 + field_228` suggests two enregistered named locals there.
// W5-02: an inline Total(this) helper with two locals, (span-budget)*mul with
// a named mul, base/el locals: output unchanged (20 lines).
WIP_FUNC(0x438730)
int S438120::M_438730(unsigned int a1)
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
    if (((C66451CComm*)comm_108)->AllReachedTurn_42AAF0())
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
}

// 0x438820 — refresh the +0x104 panel's +0x2A4 clock and clear the +0x23C flag.
MATCH_FUNC(0x438820)
void S438120::M_438820()
{
    frameTimer_104->Restamp_4BF110();
    field_23c = 0;
}

// 0x438840 — store a2 at arr_244[a1][field_240], then advance the row cursor and
// wrap it at 20.
MATCH_FUNC(0x438840)
void S438120::AddLatencySample_438840(int a1, int a2)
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
int S438120::M_438880()
{
    unsigned int best = 0;
    for (unsigned int i = 1; i <= 9; i++) {
        if (((C66451CComm*)comm_108)->IsHumanPlayer_42D610(i)) {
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
int S438120::GetLatency_4388F0(unsigned int player)
{
    if (player < 1 || player > 9)
        return 0;
    return latency_144[player];
}

// 0x438910 — the per-player latency: -1 when the player is outside 1..9 or the
// comm object rejects it, otherwise arr_144[player].
MATCH_FUNC(0x438910)
int S438120::Latency_438910(unsigned int player)
{
    if (player < 1 || player > 9)
        return -1;
    if (!((C66451CComm*)comm_108)->IsHumanPlayer_42D610(player))
        return -1;
    return latency_144[player];
}

// 0x438A00 — format the +0x214 divisor result and the panel's 0x4BFD0(50)
// clamp into the 0x6655A0 buffer through the 0x650FF8 format string; returns the
// buffer.
MATCH_FUNC(0x438A00)
char* S438120::MeOptimalText_438A00()
{
    int a = OptimalBuf_438B80();
    int b = OptimalGran_438C10();
    int prod = a * b;
    int q = 0x3e8 / b;
    sub_5FCE14_6((char*)ADDR(0x6655a0), (char*)ADDR(0x650ff8),
                 a, b, q, prod);
    return (char*)ADDR(0x6655a0);
}

// 0x438A40 — format the per-player timer text into the 0x6654A0 buffer:
// invalid players return 0; otherwise 0x4BF130(50) supplies one argument and
// +0x11C * +0x12C another, plus +0x124, through the 0x65103C format string.
MATCH_FUNC(0x438A40)
char* S438120::BufText_438A40(int player)
{
    if (player < 0 || player > 9)
        return 0;
    int b = gran_12c;
    int a = buf_11c;
    int elapsed = ((S4BEF50*)frameTimer_104)->Stats_4BF130(0x32);
    int prod = a * b;
    int rem = bufLeft_124;
    sub_5FCE14((char*)ADDR(0x6654a0), (char*)ADDR(0x65103c),
               rem, a, b, prod, elapsed);
    return (char*)ADDR(0x6654a0);
}

// 0x438950 — rebuild the object's leading player summary string: copy the
// 0x650FEC header, then for each accepted player 1..9 format (0x650FE4,
// player, arr_144[player]) into a 24-byte local buffer and append it; returns
// this.
MATCH_FUNC(0x438950)
S438120* S438120::LatencyText_438950()
{
    strcpy((char*)this, (char*)ADDR(0x650fec));
    int* p = &latency_144[1];
    unsigned int i = 1;
    do {
        if (((C66451CComm*)comm_108)->IsHumanPlayer_42D610(i)) {
            char buf[24];
            sub_5FCE14_4(buf, (char*)ADDR(0x650fe4), i, *p);
            strcat((char*)this, buf);
        }
        i++;
        p++;
    } while (i <= 9);
    return this;
}

// 0x438AA0 — rebuild the per-player timer summary in the global 0x6653A0
// buffer: copy the 0x651090 header, then for each accepted player 1..9 format
// either the empty marker (0x651080) or (0x65106C, player, 1000/arr_1BC[i],
// arr_1E4[i]) into the 24-byte local buffer and append it. Returns 0x6653A0.
MATCH_FUNC(0x438AA0)
char* S438120::PlrSpeedText_438AA0()
{
    strcpy((char*)ADDR(0x6653a0), (char*)ADDR(0x651090));
    int i = 1;
    int* p = &playerFrame_1bc[1];
    do {
        if (((C66451CComm*)comm_108)->IsHumanPlayer_42D610(i)) {
            char buf[24];
            if (*p == 0) {
                sub_5FCE14_2(buf, (char*)ADDR(0x651080));
            } else {
                int other = *(int*)((char*)p + 0x28);
                unsigned int q = 0x3e8 / (unsigned int)*p;
                sub_5FCE14_5(buf, (char*)ADDR(0x65106c), i, q, other);
            }
            strcat((char*)ADDR(0x6653a0), buf);
        }
        i++;
        p++;
    } while (i <= 9);
    return (char*)ADDR(0x6653a0);
}

// 0x438B80 — the largest accepted +0x144 value over players 1..9 divided by
// +0x12C, clamped between the 0x7D0 divisor result and 4, then +1 into +0x214.
MATCH_FUNC(0x438B80)
int S438120::OptimalBuf_438B80()
{
    unsigned int best = 0;
    int* p = &latency_144[1];
    for (int i = 1; i <= 9; i++, p++) {
        if (((C66451CComm*)comm_108)->IsHumanPlayer_42D610(i)) {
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

// 0x438C10 — the panel's 0x4BFD0(50) value clamped to 0x1E..0x96 into +0x218;
// returns the clamped value.
MATCH_FUNC(0x438C10)
int S438120::OptimalGran_438C10()
{
    unsigned int v = ((S4BEF50*)frameTimer_104)->M_4BFD0(0x32);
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
// WIP: logic and block layout now match; only register allocation/save order
// differs (598 vs 608 bytes). The original saves ebp at entry (so `this` is
// [esp+0x10], sum [esp+0x1c]); ours pushes ebp late in the maxima block
// ([esp+0xc]/[esp+0x18]) and rotates the post-loop temporaries differently:
// original minv in ebx (old low) and pnew in ebp (old high); ours minv in ebp
// and pnew in ebx. Fixed so far: low/i/high/p declaration order (matches
// ebx=low, edi=i, ebp=high, esi=p) and two separate pold/pnew ifs (matches the
// duplicated compare/jump layout). Tried without effect: else-if form, cached
// operands, permute.py (6 rounds x40, best 74, no exact).
WIP_FUNC(0x438C50)
int S438120::AdjustSpeed_438C50(int* a1, int* a2, int a3)
{
    if (!((C66451CComm*)comm_108)->IsHost_42D490())
        return 0;
    if (pendingTurn_140 != 0)
        return 0;
    C66451CComm* comm = (C66451CComm*)comm_108;
    unsigned int sum = comm->field_1e70 + comm->field_10c8;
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
        if (((C66451CComm*)comm_108)->IsHumanPlayer_42D610(i)) {
            unsigned int vlo = *(p - 10);
            if (low <= vlo)
                low = vlo;
            unsigned int vhi = *p;
            if (high <= vhi)
                high = vhi;
        }
    }
    unsigned int span = ((low + 5) / 10) * 10;
    if (span > 0x96)
        span = 0x96;
    int limit = gran_12c;
    int delta = abs((int)span - limit);
    if ((unsigned int)delta < 0xa)
        span = limit;
    if (span < 0x1e)
        span = 0x1e;
    unsigned int v1 = (high + 0x64) / span;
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
    if ((unsigned int)pold > (unsigned int)pnew) {
        if (delta2 > 0xfa) {
            int k = abs(pold - 0xfa);
            if ((unsigned int)k <= 0xfa)
                k = 0xfa;
            v1 = (unsigned int)k / span;
            if (v1 <= minv)
                v1 = minv;
        }
    }
    if ((unsigned int)pold < (unsigned int)pnew) {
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
    sub_4378C0_8(g_664520->log_160c, 6, (char*)ADDR(0x65109c),
                 pold, (int)span, delta2, v1, (int)span);
    *a1 = span;
    *a2 = v1;
    if (a3 != 0 && field_118 != 0) {
        ScheduleSpeed_4385F0(v1, (int)span, sum);
        ((C66451CComm*)comm_108)->M_42A930(v1, (int)span, 0);
    }
    return 1;
}

#pragma function(strcpy, strcat)
