// C_vt6213C0 — vtable class 0x6213C0 (skeleton: Source/skeleton/ui/
// C_vt6213C0_6213C0.h holds all slots and lifted methods).
// The game map: slots 0x47ECA0/0x47F030 use the 0x1C-byte tile rows at
// +0x8E8C, and the view keeps it at view+0x110 (callers of 0x482BB0).
#pragma once

#include "Function.hpp"

struct M6213Tile {              // 0x1C bytes
    char pad_00[5];
    unsigned char terrain;      // +0x05
    char pad_06[5];
    unsigned char flags;        // +0x0B bit0 = borders a higher terrain
    char pad_0c[4];
    int f10;                    // +0x10
    char pad_14[8];
};

struct M6213Terrain {           // 0x1A0 bytes, array at map+0xB4
    int height;                 // +0x00 (map+0xB4)
    char pad_04[0x94];
    short alias;                // +0x98 (map+0x14C), -1 = none
    char pad_9a[0x1a0 - 0x9a];
};

// Draw-list types for 0x482BB0.
struct M6213Surf { void Prep_5DC550(int a, int b); };
struct M6213PlayerInfo {
    char pad_00[0x4c];
    char** arr;                 // +0x4C
    char pad_50[0x44];
    short idx;                  // +0x94
};
struct M6213Player {
    char pad_00[0x8c];
    M6213PlayerInfo* info;      // +0x8C
    char pad_90[0xc];
    int f9c;                    // +0x9C
    char pad_a0[0xb8];
    int f158;                   // +0x158
};
struct M6213Type {
    char pad_00[4];
    unsigned char cls;          // +0x04
    char pad_05[0x11];
    short id;                   // +0x16
    char pad_18[0x55];
    unsigned char kind;         // +0x6D
};
class M6213Unit {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Draw(int a, int b, int c, int d);  // +0x0C
    int f4;
    M6213Type* type;            // +0x08
    M6213Player* owner;         // +0x0C
    char pad_10[0x26];
    char f36;                   // +0x36
    char pad_37[0x75];
    int fac;                    // +0xAC
    char pad_b0[0xac];
    int mask;                   // +0x15C
    char f160;                  // +0x160
    void DrawShadow_527AE0(int a, int b, int c);
};
struct M6213List {
    char pad_00[0xd];
    unsigned char count;        // +0x0D
    char pad_0e[6];
    M6213Unit** items;          // +0x14
};

// One size class of the object-list block pool (0x44 bytes, map+0x8F24).
// Blocks hold `size_30`-dword cells; freed cells go on the +0x18 list.
struct M6213Pool {
    int** blocks;               // +0x00 block pointers
    int pad_04;
    int* counts;                // +0x08 cells per block
    int pad_0c;
    int nblocks;                // +0x10
    int cap;                    // +0x14 capacity of blocks/counts
    void** free_18;             // +0x18 free-cell list
    int cur;                    // +0x1C block being carved (-1 none)
    int idx;                    // +0x20 next cell in it
    int total;                  // +0x24
    int avail;                  // +0x28
    int grow;                   // +0x2C cells per new block
    int size_30;                // +0x30 cell size in dwords
    int f34, f38, allocs_3c, f40;  // +0x34..+0x40 (cleared by 0x4829D0)
};

class C_vt6213C0 {
public:
    char pad_00[8];
    int width;                  // +0x08
    int height;                 // +0x0C
    char pad_10[0xb4 - 0x10];
    M6213Terrain terr[42];      // +0xB4
    char pad_44f4[0x8e8c - 0xb4 - 42 * 0x1a0];
    M6213Tile** rows;           // +0x8E8C
    char pad_8e90[0x8f00 - 0x8e90];
    unsigned char* cls_8f00;    // +0x8F00 list length -> pool size class
    char pad_8f04[0x8f24 - 0x8f04];
    M6213Pool pools[1];         // +0x8F24 (count unknown)

    bool M_47EED0(int a, int b, int c, int d);
    void Edge_482080(int x, int y);
    void Grow_4824B0(M6213Pool* p, int n);
    void AddBlock_482570(M6213Pool* p, int n);
    void Remove_482760(M6213List* list, M6213Unit* u);
    void Add_482860(M6213List* list, M6213Unit* u);
    void** Alloc_482920(int cls);
    void Free_4829B0(M6213Pool* p, void** cell);   // matched as stdcall sub_4829B0 (free_ui)
    void DrawList_482BB0(M6213List* list, int a2, int a3, int a4, M6213Surf* surf, unsigned char mode);
    void Touch_483470(M6213Tile* t);
};
