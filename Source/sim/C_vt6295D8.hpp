// TribeBuildAIModule — vtable class 0x6295D8 (skeleton: Source/skeleton/sim/
// C_vt6295D8_6295D8.h). This TU carries the 11-byte vtable store plus thiscall
// tail-jump into 0x40AAA0 (method 0x54FE50). The target is a placeholder until
// its class TU carries the body.
#pragma once

#include "Function.hpp"

class T40AAA0 {
public:
    void Init_40AAA0();
};

#include "app/C_vt61D328.hpp"   // BuildAIModule (base ctor 0x40A480)

// vtable 0x6295D8 (was C_vt6295D8)
class TribeBuildAIModule {
public:
    char pad_0_2[PAD(0x5C0, 1512)];
    PTRINT f_5c0;  // +0x5C0 aka f5c0
    int tbl_5c4[0x258];           // +0x5C4
    int f24;                      // +0xF24
    int f28;                      // +0xF28
    TribeBuildAIModule* Ctor_54FD40(int a1, int a2);
    void Init_54FE50();
    TribeBuildAIModule* D_54FD90(int flags);   // 0x54FD90 scalar deleting dtor
    int Save_40AB40(int file);
    int Save_54FE70(int file);
};
