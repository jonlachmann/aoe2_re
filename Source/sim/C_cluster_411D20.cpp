#include "C_cluster_411D20.hpp"

extern int __cdecl sub_5FCA45();

class S411MasterUnit {
public:
    char pad_00[0x16];
    short class_16;               // +0x16
    char pad_18[0x2c - 0x18];
    float f_2c;                   // +0x2C
};

class S411CtorUnit {
public:
    char pad_00[8];
    S411MasterUnit* master_08;    // +0x08
    char pad_0c[0x38 - 0x0c];
    float x_38, y_3c;             // +0x38
};

struct T411Rec8 { int f_0, f_4; };

#ifndef MATCHED_NATIVE

// 0x411D20 ctor. The stores before the 0x61D890 vptr store are member inits
// (mem-init list; list_9c via S411List's inline ctor).
// WIP: one store left: the EH this-save `mov [esp+0x10], esi` is scheduled
// after the ring_60 ctor stores in the original (0xA6), ours after its two
// S4199Vec ctors (0x86). Window 1 is full (81 nodes, limit 80). Tried
// S4199Rec ctor via an inline Init(), ring_60 in the base part (worse).
// W5: re-checked: window 1 still 81 nodes FULL; no change tried that keeps
// every store (each of the 81 nodes appears in the original too).
WIP_FUNC(0x411D20)
C_cluster_411D20::C_cluster_411D20(int a, int b)
    : C_cluster_411D20Base(a, b),
      field_98((unsigned int)sub_5FCA45() % 500u),
      field_12c(0), field_130(0), field_134(0), period_13c(3000), field_140(0), field_144(0),
      field_148(1000), field_15c(1.0f), types_160(0), count_164(0), f168(0), f169(3),
      field_16c(((S411CtorUnit*)a)->x_38), field_170(((S411CtorUnit*)a)->y_3c), field_174(0), f178(0),
      field_17c(-1), field_180(0), field_184(0), field_18c(-1), f190(0), field_194(0), field_198(0),
      field_19c(0)
{
    S411CtorUnit* u = (S411CtorUnit*)a;
    if (a != 0) {
        field_0c = u->master_08->class_16;
        field_15c = u->master_08->f_2c;
    }

    field_18 = new int[field_14 * 9];
    field_24 = (int*)new T411Rec8[field_20 * 3];
    field_14c = -1.0f;
    field_150 = -1.0f;
    field_154 = -1.0f;
    ring_60.prev_2c = &ring_60;
    ring_60.next_30 = &ring_60;
    field_94 = 0;
    ResetTimer_416E60();
    F_416E90_416E90(1000);
}

#endif
