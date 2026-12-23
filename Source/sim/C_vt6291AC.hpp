// TRIBE_Action_Trade — vtable class 0x6291AC (skeleton: Source/skeleton/sim/
// C_vt6291AC_6291AC.h). This TU carries the 30-byte initializer 0x54B1F0: it
// zeroes +0x44 and writes -1 to +0x4C of the subobject at +0x08, stores the
// vtable, then tail-jumps into 0x409630. That target is a placeholder until its
// own class TU carries the body.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "sim/T409630.hpp"

#include "sim/TActionView.hpp"

class RGE_Static_Object;   // TU-local object view in sim/C_vt6291AC.cpp

// Unit action 0x6291AC (code 0x6F, gather/carry): the generic action layout
// (TActView) plus its own +0x40..+0x50.
// vtable 0x6291AC (was C_vt6291AC)
class TRIBE_Action_Trade : public RGE_Action {
public:
    float world_x_40;               // +0x40 pickup point (saves >= 10.07)
    float field_44;               // +0x44
    unsigned char b48;            // +0x48 (saves >= 10.04)
    char pad_49[3];
    int f4c;                      // +0x4C
    float trade_amount_50;                    // +0x50 last delivered amount (0x54B2B0)
    void Init_54B1F0();
    void Save_54B210(int file);   // 0x54B210 slot +0x14 save
    void Activate_54B270(char a);        // 0x54B270 slot +0x1C
    void SetState_54B2B0(unsigned char s);   // 0x54B2B0 slot +0x5C set state
    int MoveTo_54BE20(RGE_Static_Object* o, float x, float y, float z);   // 0x54BE20 slot +0x30
    int Work_54BEB0(RGE_Static_Object* o, float x, float y, float z);   // 0x54BEB0 slot +0x34
    TRIBE_Action_Trade* D_54B0D0(int flags);   // 0x54B0D0 scalar deleting dtor
    TRIBE_Action_Trade* Init_54B1A0(PTRINT a1, PTRINT a2, float a3, float a4, float a5);
    PTRINT Get_54BDB0();
    PTRINT Get_54BDE0();
};
