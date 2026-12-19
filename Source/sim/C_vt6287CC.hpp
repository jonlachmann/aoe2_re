// C_vt6287CC — 24-slot unit action (vtable 0x6287CC, code 0x69) on the unit
// action base (0x409600, sim/TActionView.hpp): +0x30 type, +0x20..+0x28 goal.
#pragma once

#include "Function.hpp"
#include "sim/TActionView.hpp"

class C_vt6287CC : public C_vt61D2C0 {
public:
    C_vt6287CC* Init_542A50(int a1, int a2);
    C_vt6287CC* Init_542B00(int a1, int a2, float x, float y, float z);
    void Activate_542B40(char a);                       // slot +0x1C
    void SetState_542B80(unsigned char s);       // slot +0x5C
    char Update_542E00();                        // slot +0x28
    int Work_543160(C_vt61CE24* t, float x, float y, float z);   // slot +0x34
};
