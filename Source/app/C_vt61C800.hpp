// RGE_Action_Explore — vtable class 0x61C800 (skeleton: Source/skeleton/app/
// C_vt61C800_61C800.h). This TU carries the 29-byte guard 0x403A20. It compares
// the raw int at +0x20 with the bit pattern of -1.0f and dispatches slot +0x5C.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

#define T61C800_PAD4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();
#define T61C800_PAD16(p) T61C800_PAD4(p##0) T61C800_PAD4(p##1) T61C800_PAD4(p##2) T61C800_PAD4(p##3)

class T61C800Master {             // unit +0x08
public:
    char pad_00[PAD(0x18, 40)];
    PTRINT f18;                      // +0x18
    char pad_1c[PAD(0xc8 - 0x1c, 216)];
    PTRINT fc8;                      // +0xC8
};
class T61C800Sub;
#include "sim/C_vt627094.hpp"   // folded: T61C800Unit
class T61C800Sub {
public:
    int Get_5BF820();
};
#include "sim/S589AF0.hpp"   // folded: D403FC0, T6288B8Type, T628FE4Task, T5415A0Type, T53DAC0Type, T541250Type, T548870Type, T542B80Type, T53FB30Type, D61C71C, T54B2B0Type, T402AF0Target, T6280B4Owner, T61C800Target, V406300Obj, T548BC0Type, T542E00Type, T53E1C0Type, T4093F0, T406330Node, O408F90, Id02_4098D0, T4053A0Node, D403250, E407A00, T543ED0Type
class T61C800Move {               // 0x44-byte move action, ctor 0x4073F0
public:
    T61C800Move(RGE_Static_Object* u, float x, float y, float z, int a5, PTRINT a6);
    void SetByte_409E10(int v);
    char pad_00[PAD(0x44, 104)];
};
#include "app/C_vt61CAB4.hpp"   // folded: TActList, T628FE4Sub, T6280B4ActionList, T402AF0List, L403250, V403FC0, T61C800List, T6288B8List, T548870List, T530A20List, T5377F0Acts, Q4015F0, T621518Queue

#include "app/C_vt61D2C0.hpp"   // folded: C_vt61C800_Base
// vtable 0x61C800 (was C_vt61C800)
class RGE_Action_Explore : public RGE_Action {
public:
    int M_403C90(void* target, float a1, float a2, float a3);  // slot +0x34   // slot body (the slot is the base's)


    RGE_Action_Explore* Init_4039B0(int a1, PTRINT a2);   // 0x4039B0 load-ctor body (type 4)
    RGE_Action_Explore* Init_4039E0(PTRINT a1, PTRINT a2, float a3, float a4, float a5);   // 0x4039E0 ctor body
    void M_403A20(int unused);
    void SetState_403A40(unsigned char s);
    char Update_403BD0();
};
