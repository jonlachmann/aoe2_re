// C_vt629B70 — vtable class 0x629B70 (skeleton: Source/skeleton/sim/
// C_vt629B70_629B70.h holds all slots and lifted methods).
// This TU carries the single byte-verified vtable-pointer store (0x56CB50).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

struct Player629B74;

// AI strategic-number table (0xEF ints after the vtable), embedded at +0x368
// of the TribeStrategyAIModule AI module.
class C_vt629B70 {
public:
    void* vtbl_00;                // +0x00
    int sn_04[0xef];              // +0x04

    C_vt629B70* Init_56C630();
    void SetVt_56CB50();
    int Check_56CB60(Player629B74* player, PTRINT code);
    int Apply_56CBD0(Player629B74* player, int level, PTRINT code);
    int M_4364F0(Player629B74* player, PTRINT code);   // linker-folded `return 0`
    C_vt629B70* D_56CB30(int flags);   // 0x56CB30 scalar deleting dtor
};
