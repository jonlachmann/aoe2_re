// T62AAE0XPlayer.hpp: TU-local records the files sim/tribe_command.cpp, sim/tu_58A780.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"

class T62AAE0XPlayer {
public:
    VD10(a) virtual void b0(); virtual void b1(); virtual void b2();
    virtual void V34(int a, PTRINT b, int c, int d, int e, float x, float y, float f, float g, int h, int i, int j);   // +0x34
    VD10(c) VD10(d) virtual void e0(); virtual void e1(); virtual void e2(); virtual void e3(); virtual void e4();
    virtual void e5(); virtual void e6();
    virtual T62AAE0XObj* VA4(int type, float x, float y, float z, int a);   // +0xA4
    void Add_5A3760(int a, int b);
    TRIBE_Master_Building_Object** pad_04[PAD(0x1c, 112)];
    TRIBE_Master_Building_Object** techs_74;      // +0x74
    class T62AAE0XObst* obs_78;   // +0x78
    char pad_7c[PAD(0x9c - 0x7c, 64)];
    int f9c;                      // +0x9C
    char pad_a0[PAD(0x1bec - 0xa0, 7220)];
    int f1bec;                    // +0x1BEC
    float f1bf0;                  // +0x1BF0
    float f1bf4;                  // +0x1BF4
    float f1bf8;                  // +0x1BF8
    void List_59E910(void** buf, short* cnt, short type);
    void DiploMessage_5A4840(short a, char b, char c, char d, char e, char f, char g, short h, void* p);
    void M_5A4A60(short a, char b, char c, short d, void* p);
    void Sell_5A4B70(char a);
    void Buy_5A4C50(char a);
    void M_5A5840(int a, T62AAE0XObj* o);
    void AddCosts_5A3780(PTRINT a, int b);
    void TownBell_5A38C0(int id);
    void AllClear_5A3C10(int id);
    void Unload_5A3E70(T62AAE0XObj* o);
};
