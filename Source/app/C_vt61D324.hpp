// C_vt61D324 — vtable class 0x61D324 (skeleton: Source/skeleton/app/
// C_vt61D324_61D324.h). This TU carries the 19-byte initializer 0x40A2F0: it
// zeroes +0x6C/+0x70, stores vtable 0x61D324, then tail-jumps into the shared
// 0x40A0C0 vtable store.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "C_vt61D320.hpp"

class N40B3B0;
class C_vt61D324 : public C_vt61D320 {
public:
    N40B3B0* field_6c;                 // +0x6C
    PTRINT field_70;                 // +0x70
    int field_74;                 // +0x74
    int field_78;                 // +0x78
    int field_7c;                 // +0x7C
    int field_80;                 // +0x80
    int field_84;                 // +0x84
    int field_88;                 // +0x88
    int field_8c;                 // +0x8C
    int field_90;                 // +0x90
    int field_94;                 // +0x94
    int field_98;                 // +0x98
    int field_9c;                 // +0x9C
    int field_a0;                 // +0xA0
    int field_a4;                 // +0xA4
    int field_a8;                 // +0xA8
    unsigned char field_ac;       // +0xAC
    int field_b0;                 // +0xB0 (set by 0x40A5E0/0x40B1A0, saved by 0x40AB40); sizeof 0xB4: new(0xB4) before the ctor 0x40A220

    C_vt61D324* Init_40A190();   // 0x40A190 default ctor
    void Init_40A2F0();
    int Get_40A310();               // +0x74
    int Get_40A320();               // +0x80
    int Get_40A330();               // +0x84
    int Get_40A340();               // +0x88
    int Get_40A350();               // +0x8C
    int Get_40A360();               // +0x90
    int Get_40A370(int a1);         // +0x90[a1], a1 = 1..2
    void SetInt_40A3A0(int v);      // +0x80
    void SetInt_40A3B0(int v);      // +0x84
    void SetInt_40A3C0(int v);      // +0x88
    void Inc_40A3D0();              // ++(+0x88)
    int Countdown_40A3E0();         // --(+0x88), clamped at 0
    int Get_40A400();               // +0xA0
    void Inc_40A410();              // ++(+0xA0)
    void SetInt_40A420(int v);      // +0xA0
    int Get_40A430();               // +0xA4
    void SetInt_40A440(int v);      // +0xA4
    void SetInt_40A450(int v);      // +0xA8
    unsigned char Get_40A460();     // +0xAC
    void SetByte_40A470(unsigned char v); // +0xAC
    C_vt61D324* Init_40A220(int a1, int a2, int a3, int a4, int a5, int a6, char* name,
                            float a8, float a9, float a10, int a11, int a12, int a13, int a14);
    C_vt61D324* D_40A200(int flags);   // 0x40A200 scalar deleting dtor
};
