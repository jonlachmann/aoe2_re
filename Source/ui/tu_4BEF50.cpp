// C_cluster_4BEF50 — 0x2BC-byte timing/state object owned by game/S438120.cpp
// (0x438120 news it and runs the ctor 0x4BEF50, 0x4382B0 runs 0x4BEFB0 on
// teardown, 0x438730/0x438820 use 0x4BF020/0x4BF110). +0x2A4 is the
// timeGetTime baseline (0x4BF110 restamps it, 0x4BF020 returns the elapsed ms).
#include "Function.hpp"

// 0x4BEF50 — reset a large UI-state object: sentinel/flag fields, the current
// clock copied to three +0x2A4/+0x2A8/+0x2AC slots, a 0x65-dword zeroed
// +0x10C table, and three trailing zero slots; returns this.
extern int (__stdcall *g_61C3C8)();   // timeGetTime
#include "ui/S4BEF50.hpp"

MATCH_FUNC(0x4BEF50)
S4BEF50* S4BEF50::Init_4BEF50()
{
    min_100 = 0x1869f;
    max_104 = 0;
    ring_pos_2a0 = 0;
    int v = g_61C3C8();
    field_2a8 = v;
    field_2ac = v;
    baseline_2a4 = v;
    for (int i = 0; i < 0x65; i++)
        table_10c[i] = 0;
    field_2b4 = 0;
    average_2b8 = 0;
    log_file_2b0 = 0;
    return this;
}

// 0x4BEFB0 — call the helper on the nonzero field at +0x2b0.
extern void __cdecl sub_5FCD00v(int a1);
MATCH_FUNC(0x4BEFB0)
void S4BEF50::Dtor_4BEFB0()
{
    if (this->log_file_2b0)
        sub_5FCD00v(this->log_file_2b0);
}

// 0x4BEFD0 — the mean of the last n (1..100) frame times in the +0x10C ring
// (cursor +0x2A0), kept at +0x2B8.
MATCH_FUNC(0x4BEFD0)
int S4BEF50::Avg_4BEFD0(int n)
{
    unsigned int sum = 0;
    if (n < 1 || n > 100)
        return 0;
    int k = ring_pos_2a0;
    for (int i = 0; i < n; i++)
    {
        k--;
        if (k <= 0)
            k = 100;
        sum += table_10c[k];
    }
    return average_2b8 = sum / n;
}

// 0x4BF040 — frame tick: the ms since the last tick into +0x108 and the
// ring, min/max at +0x100/+0x104, logged to the +0x2B0 file when open.
// Matched by reading +0x2A4 directly (no `prev` local) and storing +0x108
// before +0x2A4.
extern int (__stdcall *g_61C3C8)();   // timeGetTime
extern int __cdecl sub_5FD58E_fprintf(void* f, const char* fmt, ...);   // fprintf
typedef int (__cdecl *Fprintf3_4BF040)(void* f, const char* fmt, int a, int b, int c);
class T4BF040Game {
public:
    int Summary_4382F0();
};
class T4BF040Comm {
public:
    char pad_00[0x15f8];
    T4BF040Game* field_15f8;      // +0x15F8
};
extern T4BF040Comm* g_comm_handler_664520;
MATCH_FUNC(0x4BF040)
int S4BEF50::Tick_4BF040()
{
    int now = g_61C3C8();
    if (baseline_2a4 == now)
        return 0;
    last_frame_108 = now - baseline_2a4;
    baseline_2a4 = now;
    if (++ring_pos_2a0 > 100)
        ring_pos_2a0 = 0;
    table_10c[ring_pos_2a0] = last_frame_108;
    min_100 = (unsigned)last_frame_108 < (unsigned)min_100 ? last_frame_108 : min_100;
    max_104 = (unsigned)last_frame_108 > (unsigned)max_104 ? last_frame_108 : max_104;
    if (log_file_2b0)
        ((Fprintf3_4BF040)sub_5FD58E_fprintf)((void*)log_file_2b0, "%d\t%d\t%d\n", last_frame_108,
                                              average_2b8, g_comm_handler_664520->field_15f8->Summary_4382F0());
    return last_frame_108;
}

// 0x4BF130 — format "min avg max n" of the last n frame times into this
// object's text buffer (+0x00) and return it.
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);
typedef int (__cdecl *Sprintf4_4BF130)(char* dst, const char* fmt, int a, int b, int c, int d);
MATCH_FUNC(0x4BF130)
int S4BEF50::Stats_4BF130(int n)
{
    unsigned int lo = 0;
    unsigned int hi = 0;
    unsigned int avg = 0;
    unsigned int sum = 0;
    unsigned int mn;
    unsigned int mx = 0;
    mn = 999999;
    if (n >= 1 && n <= 100)
    {
        int k = ring_pos_2a0;
        for (int i = 0; i < n; i++)
        {
            k--;
            if (k <= 0)
                k = 100;
            unsigned int v = table_10c[k];
            sum += v;
            if (v < mn)
                mn = v;
            if (v > mx)
                mx = v;
        }
        hi = mx;
        avg = sum / n;
        lo = mn;
    }
    ((Sprintf4_4BF130)sub_5FCE14)((char*)this, "%d %d %d %d", lo, avg, hi, n);
    return (int)this;
}

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

// 0x4BF020 — ms elapsed since the +0x2A4 baseline.
MATCH_FUNC(0x4BF020)
int S4BEF50::Elapsed_4BF020()
{
    return timeGetTime() - baseline_2a4;
}

// sub_4BF110 (VA 0x4BF110, 0x15 bytes) - member: field_2a4 <- global function
// pointer 0x61C3C8's result.
extern int (__stdcall *g_61C3C8)();   // timeGetTime

MATCH_FUNC(0x4BF110)
void S4BEF50::Restamp_4BF110()
{
    baseline_2a4 = g_61C3C8();
}
