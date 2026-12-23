// TRIBE_Action_Convert — 24-slot unit action (vtable 0x628368, code 0x68; init wrapper
// 0x53F520 and dtor 0x53F450 live in sim/free_sim.cpp): +0x08 unit, +0x0C
// state, +0x10 target, +0x20.. goal, +0x44 range, +0x4C target-engaged flag,
// +0x54/+0x58 last seen target position, +0x5C target id.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "sim/TActionView.hpp"   // TActList

#define T628368_PAD4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();

#include "ui/C_vt621200.hpp"   // folded: T628368Master
class T628368Vis { public: char M_416E20(PTRINT a1, int x, int y); };
class RGE_Static_Object;
#include "engine-late/C_vt62D238.hpp"   // folded: T628368World
#include "ui/C_vt622368.hpp"   // folded: T628368Owner
#include "sim/C_vt627094.hpp"   // folded: T628368Obj

#include "app/C_vt61D2C0.hpp"   // folded: C_vt628368_Base
// vtable 0x628368 (was C_vt628368)
class TRIBE_Action_Convert : public RGE_Action {
public:

    char byte_40;                 // +0x40
    char pad_41[0x3];
    float range_44;               // +0x44
    float field_48;               // +0x48
    unsigned char engaged_4c;     // +0x4C
    char byte_4d;                 // +0x4d
    char pad_4e[0x2];
    int field_50;                 // +0x50
    float seen_x_54, seen_y_58;   // +0x54
    int target_id_5c;             // +0x5C

    void Save_53F5E0(int file);                  // slot +0x14
    void SetState_53FB30(unsigned char s);       // slot +0x5C
    int Target_540510(RGE_Static_Object* o, float x, float y, float z);
    int Update_540580();
    int Engage_540700();
    void Release_540730();
    TRIBE_Action_Convert* D_53F450(int flags);   // 0x53F450 scalar deleting dtor
    TRIBE_Action_Convert* Init_53F520(PTRINT a1, PTRINT a2, int a3, int a4, int a5);
};
