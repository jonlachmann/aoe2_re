// C_vt62B450 — vtable class 0x62B450 (skeleton: Source/skeleton/sim/
// C_vt62B450_62B450.h). This TU carries the 11-byte vtable store plus thiscall
// tail-jump into 0x497F40 (method 0x59B890). The target is a placeholder until
// its class TU carries the body.
#pragma once

#include "Function.hpp"

class T497F40 {
public:
    void Init_497F40();
    void Make_498060(int a1, unsigned char type, int a3, int a4, short idx);
};

class T497E90 {
public:
    void Init_497E90(int a1);
    void Init_497DA0(int a1);
};

// Objects built by Make_59B8A0 (type 0x46 / 0x50 / 0x0F).
class TObj59B8A0 { public: char pad_[4]; };
class T597A40 : public TObj59B8A0 { public: T597A40(int, int, int, int); char p_[0x1b8 - 4]; };
class T5961B0 : public TObj59B8A0 { public: T5961B0(int, int, int, int); char p_[0x214 - 4]; };
class T598FB0 : public TObj59B8A0 { public: T598FB0(int, int, int, int); char p_[0xc4 - 4]; };

class C_vt62B450 {
public:
    char pad_00[0x1c];
    TObj59B8A0** objs_1c;         // +0x1C
    void Init_59B890();
    C_vt62B450* Init_59B830(int a1);
    C_vt62B450* Init_59B870(int a1);
    void Make_59B8A0(int a1, unsigned char type, int a3, int a4, short idx);
    void Read_59BA00(int a1, unsigned char type, int a3, int a4, short idx);
    C_vt62B450* D_59B850(int flags);   // 0x59B850 scalar deleting dtor
    C_vt62B450* Init_59BB70(int a1, int a2);
};
