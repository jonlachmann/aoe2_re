// S589AF0 — the 0x4C-byte action record held in the C_vt62AA3C record table
// (+0x04 array, +0x08 short count). No vtable: ctor 0x589AF0 (built through
// table slot 0 = 0x58A350), load 0x589B70, text load 0x589D90, save 0x589F20
// (bodies in sim/C_vt62A0C0.cpp), destroyed with the empty dtor 0x4378C0.
// The table's lookup 0x58A3C0 / filter 0x58A5E0 (sim/C_vt62AA3C.cpp) read
// +0x06..+0x11.
#pragma once

#include "Function.hpp"

class C_cluster_525610;       // world sprite table entry (+0x72 id); engine-late/C_vt62D238.cpp
class C_cluster_51FB60;   // sound (+0x0C id); ui/C_cluster_51FB60.hpp

// engine: RGE_Task (DAT unit task record)
class S589AF0 {
public:
    short kind_00;                // +0x00 record kind (1)
    short taskId_02;               // +0x02 index in the table
    char isDefault_04;                // +0x04
    char pad_05;
    short id_06;                  // +0x06 action id (0x58A3C0 filter; 3 / 0x6A never apply)
    short class_08;               // +0x08 target object class
    short type_0a;                // +0x0A target object type
    unsigned char weak_0c;        // +0x0C weak-unit record (> 0: tried first)
    char combatLevel_0d;                // +0x0D
    short terrain_0e;             // +0x0E target terrain (-1 none)
    unsigned char kind_10;        // +0x10 target relation (0x58A5E0 switch 1..6)
    unsigned char live_11;        // +0x11 1 = needs a live +0x4C target
    char pickForBuild_12;                // +0x12
    char pad_13;
    short resIn_14;               // +0x14
    short resMult_16;               // +0x16
    short resOut_18;               // +0x18
    short resUnused_1a;               // +0x1A
    float workValue1_1c;                 // +0x1C
    float workValue2_20;                 // +0x20
    float workRange_24;                 // +0x24
    char autoSearch_28;                // +0x28
    char pad_29[3];
    float searchWait_2c;                 // +0x2C
    short gatherType_30;               // +0x30
    short workFlag2_32;               // +0x32
    C_cluster_525610* moveGfx_34;         // +0x34 world sprites (tab_a; saved as their +0x72 ids)
    C_cluster_525610* procGfx_38;                 // +0x38
    C_cluster_525610* workGfx_3c;                 // +0x3C
    C_cluster_525610* carryGfx_40;                 // +0x40
    C_cluster_51FB60* gatherSnd_44;   // +0x44 sounds (tab_b; saved as their +0x0C ids)
    C_cluster_51FB60* depositSnd_48;                 // +0x48
    // sizeof == 0x4C (0x58A350 news it)

    ~S589AF0();                                                   // 0x4378C0 (empty)
    S589AF0* Init_589AF0(short id);                               // 0x589AF0 ctor body
    void Load_589B70(int fd, void** tab_a, void** tab_b);         // 0x589B70
    void LoadText_589D90(void* f, void** tab_a, void** tab_b);    // 0x589D90
    void Save_589F20(int fd);                                     // 0x589F20
};
