// C_cluster_411D20 — base of the AI build/research "expert" family
// (C_vt629E10 .. C_vt62A8D8, shared slot 0x587A00); ctor 0x411D20(a, b).
// The derived constructors (0x584870, 0x584C90, 0x5888D0, 0x589520) fill the
// +0x160 type table (count +0x164). VC6-only view with a real vptr so the
// derived ctors get the EH frame and vtable store; guarded out natively.
#pragma once

#include "Function.hpp"

// Memory record (0x34 bytes) of the AI's +0x60 ring (sentinel + count).
struct S4199Vec { int x, y, z; S4199Vec() { x = 0; y = 0; z = 0; } };
struct S4199Rec {
    int f_0, f_4, time_8;
    S4199Vec pos_c;
    int target_18, class_1c;
    S4199Vec pos_20;
    S4199Rec* prev_2c;
    S4199Rec* next_30;
    S4199Rec() {
        f_0 = -1; f_4 = -1; time_8 = 0;
        pos_c.x = 0; pos_c.y = 0; pos_c.z = 0;
        target_18 = -1; class_1c = -1;
        pos_20.x = 0; pos_20.y = 0; pos_20.z = 0;
        next_30 = this; prev_2c = this;
    }
};

#ifndef MATCHED_NATIVE

extern void __cdecl sub_5F90B0(void* p);

// Embedded vector at +0x9C (ptr/count/pad/cap, 0x10 bytes) with the
// 0x40B4C0 destructor; its declaration is what gives the ctor its EH frame.
// No constructor: the ctor body spells the init stores at their original slot.
class S411List {
public:
    int* p_0;
    int n_4;
    int pad_8;
    int cap_c;
    ~S411List() {
        if (p_0) {
            sub_5F90B0(p_0);
            p_0 = 0;
        }
        n_4 = 0;
        pad_8 = 0;
        cap_c = 0;
    }
};

// vtable 0x61D890 base: the first 0x60 bytes the ctor fills from (a, b).
// The vptr slot stays a raw pad so the literal store lands on the original slot
// order; derived classes with real virtuals still put their vptr at +0.
class C_cluster_411D20Base {
public:
    virtual void vslot_00();
    int field_04;                 // +0x04 unit
    int field_08;                 // +0x08 master
    int field_0c;                 // +0x0C class
    int field_10;                 // +0x10
    int field_14;                 // +0x14 a count
    int* field_18;                // +0x18 a array
    int field_1c;                 // +0x1C
    int field_20;                 // +0x20 b count
    int* field_24;                // +0x24 b array
    int field_28;                 // +0x28
    int field_2c;                 // +0x2C
    int field_30;                 // +0x30
    int field_34;                 // +0x34
    int field_38;                 // +0x38
    float field_3c, field_40, field_44;   // +0x3C
    float field_48;               // +0x48
    int field_4c;                 // +0x4C
    int field_50;                 // +0x50
    int field_54;                 // +0x54
    int field_58;                 // +0x58
    int field_5c;                 // +0x5C
    C_cluster_411D20Base(int a, int b) {
        field_04 = a;
        field_08 = -1;
        field_0c = -1;
        field_10 = 0;
        field_14 = b;
        field_1c = 0;
        field_20 = b;
        field_28 = -1;
        field_2c = -1;
        field_30 = -1;
        field_34 = -1;
        field_38 = -1;
        field_3c = -1.0f;
        field_40 = -1.0f;
        field_44 = -1.0f;
        field_48 = 2.0f;
        field_4c = -1;
        field_50 = -1;
        field_54 = -1;
        field_58 = -1;
        field_5c = -1;
    }
};

class C_cluster_411D20 : public C_cluster_411D20Base {
public:
    C_cluster_411D20(int a, int b);   // 0x411D20
    ~C_cluster_411D20();
    void ResetTimer_416E60();         // 0x416E60: +0x138 from +0x13C
    void F_416E90_416E90(unsigned int t);   // 0x416E90
    S4199Rec ring_60;             // +0x60
    int field_94;                 // +0x94 ring count
    int field_98;                 // +0x98 seed
    S411List list_9c;             // +0x9C
    char pad_ac[0x12c - 0xac];
    int field_12c;                // +0x12C
    int field_130;                // +0x130
    int field_134;                // +0x134
    int field_138;                // +0x138
    int period_13c;               // +0x13C
    int field_140;                // +0x140
    int field_144;                // +0x144
    int field_148;                // +0x148
    float field_14c, field_150, field_154;   // +0x14C
    int field_158;                // +0x158
    float field_15c;              // +0x15C
    int* types_160;               // +0x160
    int count_164;                // +0x164
    char f168;
    char f169;                    // +0x169
    char pad_16a[2];
    float field_16c, field_170;   // +0x16C
    float field_174;              // +0x174
    char f178;                    // +0x178
    char pad_179[3];
    int field_17c;                // +0x17C
    int field_180;                // +0x180
    int field_184;                // +0x184
    int field_188;                // +0x188
    int field_18c;                // +0x18C
    char f190;                    // +0x190
    char pad_191[3];
    int field_194;                // +0x194
    int field_198;                // +0x198
    int field_19c;                // +0x19C
    int f1a0;                     // +0x1A0
};
#endif
