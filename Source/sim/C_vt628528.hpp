// C_vt628528 — vtable class 0x628528 (skeleton: Source/skeleton/app/
// C_vt628528_628528.h holds all slots and lifted methods).
// This TU carries the 2 byte-verified methods. 0x540DD0 dispatches through
// slot +0x5C; fields begin after the vptr.
#pragma once

#include "Function.hpp"

class C_vt628528 {
public:
    virtual void slot_000();
    virtual void slot_001();
    virtual void slot_002();
    virtual void slot_003();
    virtual void slot_004();
    virtual void slot_005();
    virtual void slot_006();
    virtual void slot_007();
    virtual void slot_008();
    virtual void slot_009();
    virtual void slot_010();
    virtual void slot_011();
    virtual void slot_012();
    virtual void slot_013();
    virtual void slot_014();
    virtual void slot_015();
    virtual void slot_016();
    virtual void slot_017();
    virtual void slot_018();
    virtual void slot_019();
    virtual void slot_020();
    virtual void slot_021();
    virtual void slot_022();
    virtual void Vat_5c(int v);

    char pad_04[0x08 - 4];
    class T628528Unit* unit_08;   // +0x08
    unsigned char field_0C;       // +0x0C
    char pad_0D[0x10 - 0x0D];
    int field_10;                 // +0x10
    char pad_14[0x2C - 0x14];
    float field_2C;               // +0x2C
    char pad_30[0x40 - 0x30];
    char* seen_40;                // +0x40 per-player flags (calloc'd)

    void M_540DD0(unsigned char v);
    void M_540DF0(unsigned char v);
    char Update_540E10();
    void Reveal_540E70();
    void Save_540D90(int file);
};
