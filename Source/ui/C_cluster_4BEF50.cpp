// C_cluster_4BEF50 — 0x2BC-byte timing/state object owned by game/S438120.cpp
// (0x438120 news it and runs the ctor 0x4BEF50, 0x4382B0 runs 0x4BEFB0 on
// teardown, 0x438730/0x438820 use 0x4BF020/0x4BF110). +0x2A4 is the
// timeGetTime baseline (0x4BF110 restamps it, 0x4BF020 returns the elapsed ms).
#include "Function.hpp"

// 0x4BEF50 — reset a large UI-state object: sentinel/flag fields, the current
// clock copied to three +0x2A4/+0x2A8/+0x2AC slots, a 0x65-dword zeroed
// +0x10C table, and three trailing zero slots; returns this.
extern int (__cdecl *g_61C3C8)();
#include "ui/S4BEF50.hpp"

MATCH_FUNC(0x4BEF50)
S4BEF50* S4BEF50::M_4BEF50()
{
    field_100 = 0x1869f;
    field_104 = 0;
    field_2a0 = 0;
    int v = g_61C3C8();
    field_2a8 = v;
    field_2ac = v;
    field_2a4 = v;
    for (int i = 0; i < 0x65; i++)
        table_10c[i] = 0;
    field_2b4 = 0;
    field_2b8 = 0;
    field_2b0 = 0;
    return this;
}

// 0x4BEFB0 — call the helper on the nonzero field at +0x2b0.
extern void __cdecl sub_5FCD00v(int a1);
class S4BEFB0 {
public:
    char pad_00[0x2b0];
    int field_2b0;                // +0x2b0
    void M_4BEFB0();
};
MATCH_FUNC(0x4BEFB0)
void S4BEFB0::M_4BEFB0()
{
    if (this->field_2b0)
        sub_5FCD00v(this->field_2b0);
}

// 0x4BEFD0 — the mean of the last n (1..100) frame times in the +0x10C ring
// (cursor +0x2A0), kept at +0x2B8.
MATCH_FUNC(0x4BEFD0)
int S4BEF50::Avg_4BEFD0(int n)
{
    unsigned int sum = 0;
    if (n < 1 || n > 100)
        return 0;
    int k = field_2a0;
    for (int i = 0; i < n; i++)
    {
        k--;
        if (k <= 0)
            k = 100;
        sum += table_10c[k];
    }
    return field_2b8 = sum / n;
}

// 0x4BF040 — frame tick: the ms since the last tick into +0x108 and the
// ring, min/max at +0x100/+0x104, logged to the +0x2B0 file when open.
// WIP: the original keeps `now` in eax (now-prev computed in edx), copies the
// incremented cursor (inc edx; mov eax,edx) and reloads +0x108 for the ring
// store; ours CSEs both. [-1]/pointer table views and a 5-round permute
// climb did not move it.
extern int (__cdecl *g_61C3C8)();
extern int __cdecl sub_5FD58E_fprintf(void* f, const char* fmt, ...);   // fprintf
typedef int (__cdecl *Fprintf3_4BF040)(void* f, const char* fmt, int a, int b, int c);
class T4BF040Game {
public:
    int M_4382F0();
};
class T4BF040Comm {
public:
    char pad_00[0x15f8];
    T4BF040Game* field_15f8;      // +0x15F8
};
extern T4BF040Comm* g_664520;
WIP_FUNC(0x4BF040)
int S4BEF50::M_4BF040()
{
    int now = g_61C3C8();
    int prev = field_2a4;
    if (prev == now)
        return 0;
    field_2a4 = now;
    field_108 = now - prev;
    if (++field_2a0 > 100)
        field_2a0 = 0;
    table_10c[field_2a0] = field_108;
    field_100 = (unsigned)field_108 < (unsigned)field_100 ? field_108 : field_100;
    field_104 = (unsigned)field_108 > (unsigned)field_104 ? field_108 : field_104;
    if (field_2b0)
        ((Fprintf3_4BF040)sub_5FD58E_fprintf)((void*)field_2b0, "%d\t%d\t%d\n", field_108,
                                              field_2b8, g_664520->field_15f8->M_4382F0());
    return field_108;
}

// 0x4BF130 — format "min avg max n" of the last n frame times into this
// object's text buffer (+0x00) and return it.
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);
typedef int (__cdecl *Sprintf4_4BF130)(char* dst, const char* fmt, int a, int b, int c, int d);
MATCH_FUNC(0x4BF130)
int S4BEF50::M_4BF130(int n)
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
        int k = field_2a0;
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

class S4BF020 {
public:
    char pad_00[0x2a4];
    unsigned long field_2a4;
    int Elapsed_4BF020();
};

MATCH_FUNC(0x4BF020)
int S4BF020::Elapsed_4BF020()
{
    return timeGetTime() - field_2a4;
}

// sub_4BF110 (VA 0x4BF110, 0x15 bytes) - member: field_2a4 <- global function
// pointer 0x61C3C8's result.
extern int (__cdecl *g_61C3C8)();
class S4BF110 {
public:
    void M_4BF110();
};

MATCH_FUNC(0x4BF110)
void S4BF110::M_4BF110()
{
    *(int*)((char*)this + 0x2a4) = g_61C3C8();
}
