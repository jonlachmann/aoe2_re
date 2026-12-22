// TradeAIModule — vtable class 0x61D7C0 (skeleton: Source/skeleton/app/
// C_vt61D7C0_61D7C0.h holds all slots and lifted methods).
// This TU carries the single byte-verified constant getter (0x411C20).
#pragma once

#include "Function.hpp"
#include "C_vt61D604.hpp"

// "Trade AI" module (id 0x3F2), derived from the AI module base.
// vtable 0x61D7C0 (was C_vt61D7C0)
class TradeAIModule : public AIModule {
public:
    int field_f0;                 // +0xF0

    TradeAIModule* Init_411B70(int a1, int a2);
    TradeAIModule* Init_411BD0(int player, int unused);
    void Dtor_411C00();
    int M_411C20(int unused);
    static int __cdecl Classify_411C30(int id, int kind);
    TradeAIModule* D_411BB0(int flags);   // 0x411BB0 scalar deleting dtor
};
