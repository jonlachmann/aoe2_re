// RGE_Task_List — vtable class 0x62AA3C (skeleton: Source/skeleton/sim/
// C_vt62AA3C_62AA3C.h holds all slots and lifted methods).
// This TU carries the single byte-verified word comparison. The original is a
// plain __stdcall entry point, so it stays static.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

// 0x58A130 — the base init (vptr 0x62AA3C, clear +4 / +8) as a view; also run
// by the 0x62B214 factory 0x598360 (sim/C_vt62B214.cpp). Guest layout (int vptr).
class S58A130 {
public:
    PTRINT vtbl_0;
    PTRINT field_4;
    unsigned short field_8;
    S58A130* Init_58A130();
};

class RGE_Task;    // the 0x4C action record (sim/S589AF0.hpp)
class RGE_Action_Object;   // sim/S62AExpert.hpp
// The record table: vtable 0x62AA3C (slot 0 = 0x58A350 make a record, slot 1 =
// 0x58A3C0 lookup, slot 3 = 0x58A5E0 filter), +0x04 record array, +0x08 count.
// vtable 0x62AA3C (was C_vt62AA3C)
class RGE_Task_List {
public:
    virtual RGE_Task* Make_00(short kind, short i);   // +0x00 (0x58A350, body MakeTask_58A350)
    virtual void Find_04();                           // +0x04 (0x58A3C0, called direct)
    virtual void Check_08();      // +0x08 (0x58A5C0)
    virtual int Accepts_58A5E0(RGE_Task* r, RGE_Action_Object* who, RGE_Action_Object* obj);   // +0x0C
    RGE_Task** recs_04;            // +0x04
    short count_08;               // +0x08

    static bool __stdcall M_58A5C0(char* p);
    void* MakeTask_58A350(short mode, int arg);
    void Dtor_58A150();                                // 0x58A150 base dtor body
    void Load_58A160(int fd, void** a, void** b);   // 0x58A160
    void LoadText_58A200(void* f, void** a, void** b);   // 0x58A200
    void Save_58A2B0(int fd);                       // 0x58A2B0
    void Free_58A2F0();                             // 0x58A2F0
    RGE_Task* Find_58A3C0(RGE_Action_Object* who, PTRINT a2, RGE_Action_Object* obj, float x, float y, float a6,
                         short id, int mode);       // 0x58A3C0
};
