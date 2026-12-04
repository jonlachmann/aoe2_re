#include "game/S438120.hpp"

// The +0x100/+0x104 objects are the 0x2BC UI-state panels (0x4BEF50); the
// +0x2A4 field at that offset is refreshed by 0x4BF110.
class S4BEF50 {
public:
    int M_4BF020();
    void M_4BF040();
    void M_4BF110();
};

// The +0x108 field points at the comm object (C_global_66451C); 0x42AAF0 is its
// pending-entry check.
class C66451CComm {
public:
    int M_42AAF0();
};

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
WIP_FUNC(0x438730)
int S438120::M_438730(unsigned int a1)
{
    if (field_23c)
        field_104->M_4BF040();
    else
        field_104->M_4BF110();
    unsigned int rem = field_124;
    field_23c = 0;
    if (rem <= 0) {
        field_23c = 0;
        return 0;
    }
    field_228 = field_100->M_4BF020();
    if (((C66451CComm*)field_108)->M_42AAF0())
        field_220 += field_124;
    int budget = field_124;
    int span = field_11c;
    span -= budget;
    span *= field_12c;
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
    field_124 = budget - 1;
}

// 0x438820 — refresh the +0x104 panel's +0x2A4 clock and clear the +0x23C flag.
MATCH_FUNC(0x438820)
void S438120::M_438820()
{
    field_104->M_4BF110();
    field_23c = 0;
}

// 0x438840 — store a2 at arr_244[a1][field_240], then advance the row cursor and
// wrap it at 20.
MATCH_FUNC(0x438840)
void S438120::M_438840(int a1, int a2)
{
    arr_244[a1][field_240] = a2;
    unsigned n = ++field_240;
    if (n >= 20)
        field_240 = 0;
}
