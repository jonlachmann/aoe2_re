// C_vt628C60 — unit action, vtable 0x628C60 (dtor 0x547220), code 0x84.
// +0x30 = target id; shares slot 7 (0x547370) with C_vt628A9C.
#pragma once

#include "Function.hpp"

class T547380List;   // TU-local view in sim/C_vt628C60.cpp
class T547380Obj;   // TU-local view in sim/C_vt628C60.cpp
class C_vt628C60 {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22();
    virtual void SetState_5C(unsigned char s);                  // +0x5C
    char pad_4[0x4];
    T547380Obj* unit_08;          // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_d[0x3];
    T547380Obj* target_10;        // +0x10
    char pad_14[0x1c];
    int* field_30;   // +0x30
    T547380List* actions_34;      // +0x34
    C_vt628C60* D_547220(int flags);   // 0x547220 scalar deleting dtor (slot 0)
    int Get_5477D0();
    void SetState_547380(unsigned char s);
};
