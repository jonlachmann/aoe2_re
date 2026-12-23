// TRIBE_Action_Shear — unit action, vtable 0x628FE4 (dtor 0x549330), code 0x95.
// +0x30 = target id, +0x20..+0x28 = target position.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

#define T628FE4_P4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();

class T628FE4Obj;
class T628FE4Tile {
public:
    char pad_00[0x0d];
    unsigned char count_0d;       // +0x0D
    char pad_0e[0x14 - 0x0e];
    T628FE4Obj** objs_14;         // +0x14
    char pad_18[4];
};
class T628FE4Map {
public:
    char pad_00[PAD(0x08, 16)];
    int w_08;                     // +0x08
    int h_0c;                     // +0x0C
    char pad_10[PAD(0x8e8c - 0x10, 36864)];
    T628FE4Tile** rows_8e8c;      // +0x8E8C
};
class T628FE4Obj;
#include "engine-late/C_vt62D238.hpp"   // folded: T628FE4World
#include "engine-late/C_visgrid.hpp"   // folded: Map55E640, S62AMap, ScoreExplore5C30C0, T5DDB50Target, T628FE4Vis, TB5Obj88, ViewVisMap
class T628FE4List {
public:
    T628FE4Obj* Find_49A6F0(int a1, int id, float x, float y, int a5, int a6, PTRINT a7);
};
class T628FE4Player {
public:
    T628FE4_P4(p0) T628FE4_P4(p1) T628FE4_P4(p2) T628FE4_P4(p3) T628FE4_P4(p4)
    virtual void p5_0(); virtual void p5_1();
    virtual void Notify_58(int id, int res, int amount);   // +0x58
    virtual void p5_3();
    T628FE4_P4(p6)
    virtual void p7_0(); virtual void p7_1();
    virtual void AddAttr_78(short res, float amount, int flag);  // +0x78
    char pad_04[0x78 - 0x04];
    T628FE4List* objects_78;      // +0x78
    char pad_7c[PAD(0x88 - 0x7c, 24)];
    VisGrid* vis_88;           // +0x88
    RGE_Game_World* world_8c;       // +0x8C
    char pad_90[PAD(0x9c - 0x90, 24)];
    int f9c;                      // +0x9C
    char pad_a0[PAD(0xa8 - 0xa0, 12)];
    float* attrs_a8;              // +0xA8 attribute amounts
    int IsHuman_48F970();
};
#include "ui/C_vt620C7C.hpp"   // folded: TCmdObjType, Type563200, M403FC0, Kind52C930, T543ED0Master, T628B7CMaster, T548BC0Master, T628FE4Master, T6290C4Master, T54B2B0Master, C_vt621A28_Master
class T51FF10;
#include "sim/S589AF0.hpp"   // folded: D403FC0, T6288B8Type, T628FE4Task, T5415A0Type, T53DAC0Type, T541250Type, T548870Type, T542B80Type, T53FB30Type, D61C71C, T54B2B0Type, T402AF0Target, T6280B4Owner, T61C800Target, V406300Obj, T548BC0Type, T542E00Type, T53E1C0Type, T4093F0, T406330Node, O408F90, Id02_4098D0, T4053A0Node, D403250, E407A00, T543ED0Type
#include "app/C_vt61CAB4.hpp"   // folded: TActList, T628FE4Sub, T6280B4ActionList, T402AF0List, L403250, V403FC0, T61C800List, T6288B8List, T548870List, T530A20List, T5377F0Acts, Q4015F0, T621518Queue
// The 0x44-byte move actions queued on +0x34 (0x4073F0 to a point,
// 0x407460 to an object).
class T628FE4Move {
public:
    T628FE4Move(T628FE4Obj* unit, float x, float y, float z, float range, PTRINT a6);  // 0x4073F0
    T628FE4Move(T628FE4Obj* unit, T628FE4Obj* target, float range, PTRINT a4);        // 0x407460
    void SetByte_409E10(unsigned char v);
    char pad_00[PAD(0x44, 104)];
};
class T628FE4Obj {
public:
    T628FE4_P4(a0) T628FE4_P4(a1) T628FE4_P4(a2) T628FE4_P4(a3)
    virtual void ax0(); virtual void ax1(); virtual void ax2();
    virtual void SetOwner_4C(T628FE4Player* p);      // +0x4C
    T628FE4_P4(b0) T628FE4_P4(b1)
    virtual void b2_0();
    virtual void V_74();                              // +0x74
    virtual void b2_2(); virtual void b2_3();
    virtual void b3_0(); virtual void b3_1();
    virtual void Set_88(int a, float b);                // +0x88
    virtual void AddAttr_8C(float amount, int a, int b); // +0x8C
    T628FE4_P4(b4)
    virtual void bx0(); virtual void bx1();
    virtual void Notify_A8(T628FE4Obj* o, float x, float y, float z); // +0xA8
    int id_04;
    RGE_Master_Action_Object* master_08;     // +0x08
    T628FE4Player* owner_0c;      // +0x0C
    char pad_10[PAD(0x20 - 0x10, 32)];
    T628FE4Obj* holder_20;        // +0x20
    char pad_24[PAD(0x38 - 0x24, 24)];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    float f44;                    // +0x44
    unsigned char state_48;       // +0x48
    char pad_49[0x4c - 0x49];
    short res_4c;                 // +0x4C
    char pad_4e[PAD(0x170 - 0x4e, 390)];
    short carry_170[5];           // +0x170 (indexed by 0x536FF0)
    short Group_536FF0(int res);  // 0x536FF0 (TRIBE_Building_Object)
    int DropId() {
        int id = -1;
        switch (res_4c) {
        case 2:
            id = 0x248;
            break;
        case 3:
            id = 0x248;
            break;
        case 56:
            id = 0x248;
            break;
        case 1:
            id = 0x232;
            break;
        case 0:
            id = 0x44;
            break;
        }
        return id;
    }
};
#include "app/C_vt61D2C0.hpp"   // folded: C_vt628FE4_Base
// vtable 0x628FE4 (was C_vt628FE4)
class TRIBE_Action_Shear : public RGE_Action {
public:
    char Update_549B20();         // slot +0x28
    void Scan_54A7B0();           // claim nearby 0x252 objects
    void Take_54A8F0(T628FE4Obj* o);
    void Activate_549480(char ok);
    void SetState_5495B0(unsigned char s);   // slot +0x5C
    int MoveTo_54A470(T628FE4Obj* o, float x, float y, float z);
    int Work_54A5A0(T628FE4Obj* o, float x, float y, float z);
    void Stop_54A720(int force);
    TRIBE_Action_Shear* D_549330(int flags);   // 0x549330 scalar deleting dtor
};
