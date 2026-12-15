// C_vt62B308 — vtable class 0x62B308 (skeleton: Source/skeleton/sim/
// C_vt62B308_62B308.h). This TU carries two thunks: the 5-byte tail-jump into
// 0x47BED0 (0x5995C0), and the 11-byte vtable store plus tail-jump into
// 0x47BC70 (0x5995B0). Targets are placeholders until their class TUs carry
// the bodies.
#pragma once

#include "Function.hpp"

struct S599FD0Item;
struct S59A0Rect {
    int f0;
    int f1;
    int f2;
    int f3;
};

class T47BED0 {
public:
    void Init_47BED0();
};

class T47BC70 {
public:
    void Init_47BC70();
};

// engine: TRIBE_Map
class C_vt62B308 {
public:
    void M_5995C0();
    void Init_5995B0();
    void Vt_599820(int a1);
    void Vt_599880(int p1, int p2, int p3, int p4);
    bool M_5999F0(int a1, int a2, int a3, int a4, int a5, int a6);
    bool M_5998F0(int a1, int a2, int a3, int a4);
    bool M_599A80(int a1, int a2, int a3, int a4, int a5, unsigned char a6);
    bool Road_599B40(int x0, int y0, int x1, int y1);
    bool Free_59AF30(int x, int y);
    void Dry_59B020(int x0, int y0, int x1, int y1);
    void Paint_59B0E0(int x0, int y0, int x1, int y1, int a5, int terrain);
    bool M_59B730(int x0, int y0, int x1, int y1, int a5);
    bool M_59B780(int x0, int y0, int x1, int y1, char kind);
    bool M_59A080(S59A0Rect r);
    int M_59A0C0(int x, int y, S59A0Rect r);
    void SetEntry_599DD0(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                  int a8, float a9, int a10);
    S59A0Rect ItemRect_599FD0(S599FD0Item* item);
    S599FD0Item* FindTileObj_599E60(int a1, int a2);
    void Step_59A240(int x, int y, int dir);
    int Opposite_59A3B0(int dir);
    void RemoveItem_59A8C0(int x, int y);
    char M_59A9B0(int a1, int a2, int a3, int a4);
    int M_59A3D0(int a1, int a2, int a3, int a4, int a5);
    bool Line_59AB70(int a1, int a2, int a3, int a4, int a5, int a6);
    void Generate_5995D0(int w, int h, char* name, int players);
    void Shore_59AC20(int x0, int y0, int x1, int y1, int terrain);
    C_vt62B308* D_599550(int flags);   // 0x599550 scalar deleting dtor
};
