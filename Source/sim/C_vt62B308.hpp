// TRIBE_Map — vtable class 0x62B308 (skeleton: Source/skeleton/sim/
// C_vt62B308_62B308.h). This TU carries two thunks: the 5-byte tail-jump into
// 0x47BED0 (0x5995C0), and the 11-byte vtable store plus tail-jump into
// 0x47BC70 (0x5995B0). Targets are placeholders until their class TUs carry
// the bodies.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

struct S599FD0Item;
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_

#include "ui/C_vt6213C0.hpp"

// One of the 256 +0x9180 transition entries (0x28 bytes).
struct T599220Entry {
    int tile[4];                  // +0x00
    int dir[4];                   // +0x10
    float f20;                    // +0x20
    float f24;                    // +0x24
};

// engine: TRIBE_Map
// vtable 0x62B308 (was C_vt62B308)
class TRIBE_Map : public RGE_Map {
public:
    char pad_9158[0x916C - 0x9158];
    int cellX_916c;               // +0x916C cell record (0x59AB70 refreshes it)
    int cellY_9170;               // +0x9170
    int cellQx_9174;              // +0x9174 x / 3
    int cellQy_9178;              // +0x9178 y / 3
    int cellT_917c;               // +0x917C
    T599220Entry tab_9180[0x100]; // +0x9180 transition entries

    void InitOffsets_5995C0();
    void Init_5995B0();
    void Vt_599820(int a1);
    void Vt_599880(PTRINT p1, PTRINT p2, PTRINT p3, PTRINT p4);
    bool Line_5999F0(int a1, int a2, int a3, int a4, int a5, int a6);
    bool M_5998F0(int a1, int a2, int a3, int a4);
    bool ElevLine_599A80(int a1, int a2, int a3, int a4, int a5, unsigned char a6);
    bool Road_599B40(int x0, int y0, int x1, int y1);
    bool Free_59AF30(int x, int y);
    void Dry_59B020(int x0, int y0, int x1, int y1);
    void Paint_59B0E0(int x0, int y0, int x1, int y1, int a5, int terrain);
    bool M_59B730(int x0, int y0, int x1, int y1, int a5);
    bool KillType_59B780(int x0, int y0, int x1, int y1, char kind);
    bool M_59A080(TRect r);
    PTRINT M_59A0C0(int x, int y, TRect r);
    void SetEntry_599DD0(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                  int a8, float a9, int a10);
    TRect ItemRect_599FD0(S599FD0Item* item);
    S599FD0Item* FindTileObj_599E60(int a1, int a2);
    void Step_59A240(int x, int y, int dir);
    int Opposite_59A3B0(int dir);
    void RemoveItem_59A8C0(int x, int y);
    char M_59A9B0(int a1, int a2, int a3, int a4);
    int M_59A3D0(int a1, int a2, int a3, int a4, int a5);
    bool Line_59AB70(int a1, int a2, int a3, int a4, int a5, int a6);
    void Generate_5995D0(int w, int h, char* name, int players);
    void Shore_59AC20(int x0, int y0, int x1, int y1, int terrain);
    TRIBE_Map* D_599550(int flags);   // 0x599550 scalar deleting dtor
};
