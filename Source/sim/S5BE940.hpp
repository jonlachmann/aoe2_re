// S5BE940 — scenario trigger effect (no vtable). +0x00 points at the
// trigger system's effect field table (S5BFCC0 +0x0C: 24 effect types x 23
// "field used" bytes, S5BEItem), +0x04 the effect type, then the int fields
// from +0x0C (+0x40 the target trigger index of types 8/9 activate /
// deactivate trigger, +0x44.. location, +0x4C..+0x58 area). Methods
// 0x5BE8D0..0x5BEC40; 0x5BE8D0 (type setter) is code-folded, and
// ui/C_cluster_49F630.cpp keeps a forwarding view of it.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class RGE_Game_World;
class RGE_Action_Object;
class RGE_Player;

class S5BEItem {
public:
    char pad_00[4];
    unsigned char flag_4;
    char pad_05[0xa - 0x05];
    unsigned char flag_a;
    unsigned char flag_b;
    char pad_0c[0xe - 0xc];
    unsigned char flag_e;
    char pad_0f[0x10 - 0xf];
    unsigned char flag_10;
    unsigned char array_10[0x20];
};

class S5BE940 {
public:
    S5BEItem** array_0;
    PTRINT type_4;
    int field_8;                // +0x08
    int aiGoal_0c;               // +0x0C AI goal (type 10)
    int amount_10;               // +0x10 tribute amount (type 5)
    int resource_14;               // +0x14 resource (type 5)
    int diplomacy_18;               // +0x18 diplomacy stance (type 1)
    int numSelected_1c;
    char pad_20[0x24 - 0x20];
    int unitConst_24;               // +0x24 unit type (area collect)
    char pad_28[0x30 - 0x28];
    int tech_30;               // +0x30 technology (type 2)
    int stringId_34;
    int field_38;
    int displayTime_3c;               // +0x3C display time (type 20)
    int triggerIndex_40;
    int locX_44;
    int locY_48;
    int areaX1_4c;
    int areaY1_50;
    int areaX2_54;
    int areaY2_58;
    int unitGroup_5c;               // +0x5C object class (area collect)
    int unitType_60;               // +0x60 (area collect)
    int panel_64;               // +0x64 instruction line 0..2 (types 20/21)
    void* field_68;
    void* field_6c;
    void* field_70;

    void SetIndex_5BE8D0(PTRINT index);
    bool Set_5BE940(int a, int b);
    bool Read_5BEB10(int index, int* out);
    bool GetBoth_5BEB40(int* a, int* b);
    bool GetFlags_5BEBB0(PTRINT* a, int* b);
    bool GetFlag4_5BEC10(PTRINT* a, int* b);
    bool Set4_5BE970(int a, int b, int c, int d);
    bool Get4_5BEB70(int* a, int* b, int* c, int* d);
    bool Get2_5BEBE0(PTRINT* a, int* b);
    void Adjust_5BEC40(int limit);
    S5BE940* Init_5BDDB0(int** table, int a2);           // ctor
    S5BE940* Load_5BDDF0(int fd, int** table, int a3);   // load ctor
    void Free_5BDF70();                                   // dtor body
    void Save_5BDFB0(int fd);
    char Execute_5BE0A0(RGE_Game_World* world);              // 0x5BE0A0
    char AddUnit_5BEA60(int id);
    void Reset_5BE880();
    bool SetField_5BE8E0(int index, int v);
    bool SetText_5BE9B0(char* s, int v);
    bool SetText2_5BE9F0(char* s, int v);
    void Clear_5BEA30();
    char Valid_5BEC70(RGE_Game_World* world, RGE_Action_Object** units, int* count, RGE_Action_Object** obj,
                      RGE_Player** player1, RGE_Player** player2); // 0x5BEC70
};
