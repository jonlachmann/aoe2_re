// C_vt61D1D8 — vtable class 0x61D1D8. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the fields (and vtable slots) present are the ones those views used, placed at
// their offsets; the rest of the layout and the base class are not modelled yet.
#pragma once

#include "Function.hpp"

class U4093F0;   // TU-local view in app/C_vt61D1D8.cpp
struct T4093F0;   // TU-local view in app/C_vt61D1D8.cpp
class C_vt61CAB4;  // app/C_vt61CAB4.hpp (+0x34 action list)
class C_vt61D1D8 {
public:
    virtual void Vt_0(); virtual void Vt_1(); virtual void Vt_2(); virtual void Vt_3();
    virtual void Vt_4(); virtual void Vt_5(); virtual void Vt_6();
    virtual void Start_408F40(char a1);                                 // +0x1C
    virtual void Vt_8(); virtual void Vt_9();
    virtual char Update_4090D0();                                       // +0x28
    virtual void Vt_11();
    virtual int SetPoint_4092B0(int a1, float x, float y, float z);     // +0x30
    virtual int MoveTo_4092E0(void* unit, float x, float y, float z);   // +0x34
    virtual void Vt_14(); virtual void Vt_15(); virtual void Vt_16(); virtual void Vt_17();
    virtual void Vt_18(); virtual void Vt_19(); virtual void Vt_20(); virtual void Vt_21();
    virtual void Vt_22();
    virtual void SetState_408F90(unsigned char st);                     // +0x5C
    virtual int Reached_4093F0();                                       // +0x60

    short type_04;                // +4
    char pad_6[0x2];
    U4093F0* unit_08;             // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[0x1c - 0xd];
    int field_1c;                 // +0x1C 1 = moving to an explicit point
    float x_20;                   // +0x20
    float y_24;                   // +0x24
    float z_28;                   // +0x28
    char pad_2c[0x4];
    T4093F0* obj_30;              // +0x30
    C_vt61CAB4* list_34;          // +0x34
    void* field_38;               // +0x38 base-action field (deref in 0x4098D0)
    char pad_3c[0x40 - 0x3c];     // +0x3C: sizeof 0x40 (new(0x40) before the ctor in the 0x4058E0 / 0x405B70 / 0x545850 action factories)
    C_vt61D1D8* Init_408ED0(int a1, int a2);
    C_vt61D1D8* Init_408F00(int a1, int a2, float a3, float a4, float a5);
    int M_409560();
};
