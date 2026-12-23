// TRIBE_Action_Discovery — vtable class 0x628528 (skeleton: Source/skeleton/app/
// C_vt628528_628528.h holds all slots and lifted methods).
// This TU carries the 2 byte-verified methods. 0x540DD0 dispatches through
// slot +0x5C; fields begin after the vptr.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
class RGE_Task;   // sim/S589AF0.hpp (RGE task)

#include "app/C_vt61D2C0.hpp"   // folded: C_vt628528_Base
// vtable 0x628528 (was C_vt628528)
class TRIBE_Action_Discovery : public RGE_Action {
public:

    char* seen_40;                // +0x40 per-player flags (calloc'd)

    TRIBE_Action_Discovery* Init_540D30(PTRINT a1, PTRINT a2, float x, float y, float z);
    void Activate_540DD0(unsigned char v);
    void SetState_540DF0(unsigned char v);
    char Update_540E10();
    void Reveal_540E70();
    void Save_540D90(int file);
};
