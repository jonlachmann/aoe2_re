// C_vt61D890 — vtable class 0x61D890 (skeleton: Source/skeleton/app/
// C_vt61D890_61D890.h holds all slots and lifted methods).
// This TU carries the 3 byte-verified methods; only the +0x04 pointer is used.
#pragma once

#include "Function.hpp"

class C_vt61D890 {
public:
    char pad_00[4];
    int* field_04;                // +0x04

    int Get_412BC0();
    int M_415750(int unused);
    int Notify_417A40(struct S417A40Notify* n, unsigned long time);   // processNotify; body uses S417A40AI (view of this)
    int Order_418930();          // slot +0xDC; body uses S418930AI (view of this)
    int M_5A4790(int unused);
};
