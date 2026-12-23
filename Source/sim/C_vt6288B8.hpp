// TRIBE_Action_Hunt — 24-slot unit action (vtable 0x6288B8) on the RGE action base
// (0x409xxx slots; +0x08 unit, +0x0C state, +0x10 target, +0x20..+0x28 goal,
// +0x34 sub-action list, slot +0x5C set state).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class T6288B8Master {             // unit +0x08
public:
    char pad_00[PAD(4, 8)];
    unsigned char kind_04;        // +0x04
    char pad_05[PAD(0x10 - 5, 19)];
    short id_10;                  // +0x10
    char pad_12[PAD(0x34 - 0x12, 54)];
    float size_34;                // +0x34 half-width (0x543560)
    float size_38;                // +0x38 half-depth
    char pad_3c[PAD(0x108 - 0x3c, 248)];
    short work_id_108;            // +0x108
    short work_id_10a;            // +0x10A
    char pad_10c[PAD(0x134 - 0x10c, 76)];
    float f134;                   // +0x134 range (passed as bits to 0x543560)
    char pad_138[0x144 - 0x138];
    short w144;                   // +0x144
    char pad_146[0x14a - 0x146];
    short w14a;                   // +0x14A
    char pad_14c[0x158 - 0x14c];
    int f158;                     // +0x158
};
class RGE_Action_Object;
class T6288B8Arr { public: RGE_Action_Object* Find_49A6F0(int type1, int type2, float x, float y, int a5, int a6, RGE_Action_Object* ref); };
struct T6288B8Gfx { char pad_00[PAD(0x35b4, 13956)]; int f35b4; char pad_35b8[4]; int f35bc; };
#include "engine-late/C_vt62D238.hpp"   // folded: T6288B8World
#include "ui/C_vt622368.hpp"   // folded: T6288B8Player
#include "ui/C_cluster_51FB60.hpp"   // folded: X403490, T4355E0Snd, T51FF10Snd541, T5464C0Snd, T6288B8Snd, T51FF10Snd53D, T543ED0Snd, T54B2B0Snd, T548870Ping, T542B80Ping, T53FB30Snd
#include "app/C_vt61CAB4.hpp"   // folded: TActList, T628FE4Sub, T6280B4ActionList, T402AF0List, L403250, V403FC0, T61C800List, T6288B8List, T548870List, T530A20List, T5377F0Acts, Q4015F0, T621518Queue
#define T6288B8_PAD4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();
#include "app/C_vt61CE24.hpp"   // folded: T6288B8Unit
#include "sim/S589AF0.hpp"   // folded: D403FC0, T6288B8Type, T628FE4Task, T5415A0Type, T53DAC0Type, T541250Type, T548870Type, T542B80Type, T53FB30Type, D61C71C, T54B2B0Type, T402AF0Target, T6280B4Owner, T61C800Target, V406300Obj, T548BC0Type, T542E00Type, T53E1C0Type, T4093F0, T406330Node, O408F90, Id02_4098D0, T4053A0Node, D403250, E407A00, T543ED0Type
#include "app/S40SetBulk.hpp"   // 0x409E10 SetByte, shared by the sub-actions (one call target)
// Sub-actions 0x543560 queues on +0x34 (0x407460 move to an object,
// 0x4073F0 move to a point: 0x44 bytes; 0x401170: 0x68 bytes).
class T6288B8MoveObj : public S40SetBulk {
public:
    T6288B8MoveObj(RGE_Action_Object* unit, RGE_Static_Object* target, float range, PTRINT a4);   // 0x407460 move to an object (any object)
    char pad_00[PAD(0x3d, 97)];
    unsigned char f3d;            // +0x3D
    char pad_3e[PAD(0x44 - 0x3e, 6)];
};
class T6288B8MovePt : public S40SetBulk {
public:
    T6288B8MovePt(RGE_Action_Object* unit, float x, float y, float z, float range, PTRINT a6);
    char pad_00[PAD(0x3d, 97)];
    unsigned char f3d;            // +0x3D
    char pad_3e[PAD(0x44 - 0x3e, 6)];
};
class T6288B8Attack : public S40SetBulk {
public:
    T6288B8Attack(RGE_Action_Object* unit, RGE_Action_Object* target, PTRINT a3, PTRINT a4, int a5, float a6, float a7, short a8, short a9);
    char pad_00[PAD(0x3d, 97)];
    unsigned char f3d;            // +0x3D
    char pad_3e[PAD(0x68 - 0x3e, 62)];
};

#include "app/C_vt61D2C0.hpp"   // folded: C_vt6288B8_Base
// vtable 0x6288B8 (was C_vt6288B8)
class TRIBE_Action_Hunt : public RGE_Action {
public:

    int target_class_40;                      // +0x40 target class (10: none)
    int f44;                      // +0x44 group gathered (0x544AE0)
    int id_48;                      // +0x48 drop-site id
    short w4c;                    // +0x4C
    char pad_4e[2];
    float world_x_50;                    // +0x50
    float world_y_54;                    // +0x54

    TRIBE_Action_Hunt* Init_5433C0(PTRINT a1, RGE_Task* a2, float x, float y, float z);
    void Save_543420(int file);                  // slot +0x14
    int Stop_544990();                              // slot +0x2C
    int Work_5449D0(class RGE_Action_Object* o, float x, float y, float z);   // slot +0x30
    void Hook_409AD0(RGE_Action_Object* t);
    void Done_543480(unsigned char ok);
    PTRINT M_544960();
    void SetTarget_544AB0(RGE_Action_Object* t);
    void Collect_544AE0(class T544AE0Unit* u, T544AE0Unit* origin);
    PTRINT Value_547F20();           // 0x547F20 (TRIBE_Action_Off_Map_Trade helper)
    void SetState_543560(unsigned char s);
};
