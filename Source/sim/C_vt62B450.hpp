// TRIBE_Master_Player — vtable class 0x62B450 (skeleton: Source/skeleton/sim/
// C_vt62B450_62B450.h). This TU carries the 11-byte vtable store plus thiscall
// tail-jump into 0x497F40 (method 0x59B890). The target is a placeholder until
// its class TU carries the body.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

#include "ui/C_vt621E20.hpp"

#include "types/ui/C_cluster_497DA0.h"

// Objects built by Make_59B8A0 (type 0x46 / 0x50 / 0x0F).
class TObj59B8A0 { public: char pad_[PAD(4, 8)]; };
class T597A40 : public TObj59B8A0 { public: T597A40(int, PTRINT, PTRINT, int); char p_[PAD(0x1b8 - 4, 556)]; };
class T5961B0 : public TObj59B8A0 { public: T5961B0(int, PTRINT, PTRINT, int); char p_[PAD(0x214 - 4, 668)]; };
class T598FB0 : public TObj59B8A0 { public: T598FB0(int, PTRINT, PTRINT, int); char p_[PAD(0xc4 - 4, 248)]; };

// vtable 0x62B450 (was C_vt62B450)
class TRIBE_Master_Player {
public:
    char pad_00[0x1c];
    TObj59B8A0** objs_1c;         // +0x1C
    char pad_20[4];
    void* f_24;                   // +0x24 (deref)
    char pad_28[0x30 - 0x28];     // sizeof 0x30: new(0x30) before the ctors 0x59B830/0x59B870 in 0x5C8A00/0x5C8D40
    void Init_59B890();
    TRIBE_Master_Player* Init_59B830(PTRINT a1);
    TRIBE_Master_Player* Init_59B870(int a1);
    void Make_59B8A0(int a1, unsigned char type, PTRINT a3, PTRINT a4, short idx);
    void Read_59BA00(PTRINT a1, unsigned char type, PTRINT a3, PTRINT a4, short idx);
    TRIBE_Master_Player* D_59B850(int flags);   // 0x59B850 scalar deleting dtor
    TRIBE_Master_Player* Init_59BB70(int a1, int a2);
};
