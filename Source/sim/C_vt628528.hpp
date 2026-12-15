// C_vt628528 — vtable class 0x628528 (skeleton: Source/skeleton/app/
// C_vt628528_628528.h holds all slots and lifted methods).
// This TU carries the 2 byte-verified methods. 0x540DD0 dispatches through
// slot +0x5C; fields begin after the vptr.
#pragma once

#include "Function.hpp"

class C_vt628528 {
public:
    virtual void Destroy_00();
    virtual void Setup_04();
    virtual void Load_08();
    virtual void NewList_0C();
    virtual void Relink_10();
    virtual void Save_14();
    virtual void Type_18();
    virtual void Activate_1C();
    virtual void Validate_20();
    virtual void Validate2_24();
    virtual void Update_28();
    virtual void Stop_2C();
    virtual void MoveTo_30();
    virtual void Work_34();
    virtual void slot_014();
    virtual void slot_015();
    virtual void RemapTask_40();
    virtual void RemapTask2_44();
    virtual void StateName_48();
    virtual void GetTarget_4C();
    virtual void GetTarget2_50();
    virtual void SetTarget_54();
    virtual void SetTarget2_58();
    virtual void SetState_5C(int v);

    short type_04;                // +0x04 action code (0x6C)
    char pad_06[0x08 - 6];
    class T628528Unit* unit_08;   // +0x08
    unsigned char field_0C;       // +0x0C
    char pad_0D[0x10 - 0x0D];
    int field_10;                 // +0x10
    char pad_14[0x20 - 0x14];
    float x_20, y_24, z_28;       // +0x20 goal
    float field_2C;               // +0x2C
    int field_30;                 // +0x30
    char pad_34[0x40 - 0x34];
    char* seen_40;                // +0x40 per-player flags (calloc'd)

    C_vt628528* Init_540D30(int a1, int a2, float x, float y, float z);
    void Activate_540DD0(unsigned char v);
    void SetState_540DF0(unsigned char v);
    char Update_540E10();
    void Reveal_540E70();
    void Save_540D90(int file);
};
