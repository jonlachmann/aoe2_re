// C_vt61D604 — vtable class 0x61D604 (skeleton: Source/skeleton/app/
// C_vt61D604_61D604.h holds all slots and lifted methods).
// This TU carries the single byte-verified vtable-pointer store (0x411420).
#pragma once

#include "Function.hpp"

// Named-object subobject (vtable 0x61D604): +0x04 id, +0x08 name[64].
class C_vt61D604 {
public:
    void* vtbl_00;                // +0x00
    int field_04;                 // +0x04
    char name_08[0x40];           // +0x08

    void SetVt_411420();
    C_vt61D604* Init_4113A0(char* name, int id);
    C_vt61D604* D_411400(int flags);   // 0x411400 scalar deleting dtor
};

// AI module base (vtable 0x61D608, "Diplomacy AI" etc. derive from it): the
// named subobject sits at +0x04; +0x4C player id, +0x50 log name.
// vtable 0x61D608 (was C_vt61D608)
class AIModule {
public:
    void* vtbl_00;                // +0x00
    C_vt61D604 named_04;          // +0x04
    int player_4c;                 // +0x4C
    char name_50[0x40];           // +0x50
    int field_90;                 // +0x90
    int field_94;                 // +0x94
    int field_98;                 // +0x98
    int field_9c;                 // +0x9C
    int field_a0;                 // +0xA0
    unsigned char field_a4;       // +0xA4
    char pad_a5[0xe4 - 0xa5];
    int field_e4;                 // +0xE4
    int field_e8;                 // +0xE8
    int field_ec;                 // +0xEC

    AIModule* Init_411450(char* name, int id, int player, int a4);
    int M_4111C0(int a1);
    void Dtor_4114F0();
    void SetName_411540(int player, char* name);
    void SetLog_4115A0(int a1);
    static void __cdecl Log_411630(AIModule* m, char* fmt, ...);
    AIModule* D_411430(int flags);   // 0x411430 scalar deleting dtor (slot 0)
};
