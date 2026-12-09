// C_cluster_55FA40 — sim cluster anchored at 0x55FA40 (this-edge component, no
// vtable). Holds three int id lists at +0x2060/+0x2070/+0x2080 and the owning
// player at +0x100.
#pragma once

#include "Function.hpp"
#include "guest_ptr.hpp"

void* __cdecl sub_5F8F60(int);
extern void __cdecl sub_5F90B0(void* p);

struct List55FA40 {
    int* data;   // +0
    int count;   // +4
    int limit;   // +8
    int cap;     // +C
    int Resize_440A20(int n);
    void Clear() { count = 0; }
    int Contains_567FC0(const int& v);
    int AddUnique_568000(int v);
    int* At_56F940(int i);
    // Inlined form of 0x56F940.
    int& Ref(int i)
    {
        if (i > cap - 1)
            Grow(i + 1);
        return data[i];
    }
    void Remove(int v)
    {
        int i = 0;
        for (; i < cap; i++)
            if (data[i] == v) break;
        if (i < cap) {
            for (; i < cap - 1; i++)
                data[i] = data[i + 1];
            if (--count < 0)
                count = 0;
        }
    }
    int Contains(int v)
    {
        for (int k = 0; k < count && k < cap; k++)
            if (data[k] == v) return 1;
        return 0;
    }
    void Grow(int n)
    {
        int nc;
        if (n < cap)
            nc = n;
        else
            nc = (cap + 32 > n) ? cap + 32 : n;
        int* p = (int*)sub_5F8F60(nc * 4);
        if (!p) return;
        for (int j = 0; j < cap && j < nc; j++) p[j] = data[j];
        sub_5F90B0(data);
        data = p;
        cap = nc;
    }
    void AddInline(int v)
    {
        if (Contains(v)) return;
        if (count > cap - 1) Grow(count + 1);
        data[count] = v;
        count++;
    }
    void Add(int v)
    {
        if (Contains(v)) return;
        if (count > cap - 1) Resize_440A20(count + 1);
        data[count] = v;
        count++;
    }
    // Append v unless 0x567FC0 finds it (the inlined form of 0x568000; the
    // original inlines 13 in a row in 0x56F470, so __forceinline).
    __forceinline void AddNew(int v)
    {
        if (Contains_567FC0(v) != 1) {
            if (count > cap - 1) Resize_440A20(count + 1);
            data[count] = v;
            count++;
        }
    }
};

struct Type55FA40 { char pad[0x10]; short f10; char pad_12[0x16 - 0x12]; short f16; char pad_18[0x2c - 0x18]; float f2c; char pad_30[4]; float f34; char pad_38[0x180 - 0x38]; short f180; };
struct Info55FA40 { char pad[0x9c]; int f9c; };
struct Obj55FA40;
class Vt55FA40;
class World55FA40 {
public:
    Obj55FA40* Find_5EA420(int id);
    char pad_00[0x48];
    short count_48;             // +48 player count
    char pad_4a[2];
    Vt55FA40** players_4c;      // +4C
};
struct Ctx55FA40 {
    char pad_00[0x8c];
    GPTR(World55FA40) world_8c; // +8C
};
// 0x2C-byte record of the +0x2BC table.
struct Rec55FA40 {
    int id_0;              // +0
    short cls_4;           // +4 unit class (0x563200)
    short f6;              // +6 (0x5671F0 wants 0x2A)
    unsigned char x_8;     // +8 tile x
    unsigned char y_9;     // +9 tile y
    unsigned char z_a;     // +A tile z
    unsigned char b_b;     // +B owning player
    char pad_0c[0x24 - 0xc];
    unsigned int time_24;  // +24 (0x567A50)
    int f28;               // +28 (0x5685F0 tests == 1)
};
// 8-byte record of the +0xF18 table (0x565390).
struct Rec8_55FA40 {
    int id_0;              // +0
    char kind_4;           // +4
    char b_5;              // +5
    char b_6;              // +6
    char pad_7;
};
// 12-byte map-sector counter cell of the +0x1084 grid (0x5654B0).
struct Cell55FA40 {
    int f0;                   // +0
    int own_4;                // +4 records of our kind
    int own_8;                // +8 records of our player
};
// 0x18-byte record of the +0xF7C table (0x5663C0).
struct RecF7C_55FA40 {
    int id_0;                 // +0
    unsigned char b_4;        // +4
    unsigned char x0_5, y0_6; // +5
    unsigned char x1_7, y1_8; // +7
    unsigned char player_9;   // +9
    unsigned char kind_a;     // +A
    char pad_0b;
    short f_c;                // +C
    unsigned char f_e;        // +E
    char pad_0f;
    unsigned int time_10;     // +10
    int f14;                  // +14
};
// 0x18-byte record of the +0x114C arrays.
struct Rec18_55FA40 {
    int id_0;              // +0
    unsigned char x_4;     // +4 tile x
    unsigned char y_5;     // +5 tile y
    char b_6;              // +6
    char pad_7;
    int f8;                // +8 distance*2 (0x566E60)
    char b_c;              // +C
    char b_d;              // +D
    unsigned char f_e;     // +E truncated distance (0x566E60)
    unsigned char kind_f;  // +F record class (0x566500)
    int id_10;             // +10 (0x566E60)
    int f14;               // +14
};
// 0x2C-byte slot of the +0xF20 table.
// 0x28-byte path entry of a slot (0x562620/0x562790).
struct Entry55FA40 {
    int flag_0;            // +0
    int f4;                // +4
    int count_8;           // +8
    int len_c;             // +C
    int last_10;           // +10 last 0x550B60 out[0]
    int last_14;           // +14 last 0x550B60 out[1]
    int x0_18, y0_1c;      // +18
    int x1_20, y1_24;      // +20
};
// Path list handed to 0x562620: node chain consumed (freed) into a slot.
struct PathNode55FA40 {
    int len_0;             // +0
    char open_4;           // +4
    char pad_05[3];
    int x0_8, y0_c;        // +8
    int x1_10, y1_14;      // +10
    GPTR(PathNode55FA40) next_18; // +18
};
struct PathList55FA40 {
    int count_0;           // +0
    GPTR(PathNode55FA40) first_4; // +4
};
struct Slot55FA40 {
    int flag_0;            // +0
    int count_4;           // +4
    int value_8;           // +8
    int f_c;               // +C
    int pct_10;            // +10
    int total_14;          // +14
    int sum_18;            // +18
    int sum_1c;            // +1C
    int cur_20;            // +20
    int f24;               // +24
    GPTR(Entry55FA40) entries_28; // +28
};
// The grid at +0x300 (byte cells, 0xFF = empty).
class Map55E640 {
public:
    char Get_5DDB50(int x, int y);
};
class Grid55FA40 {
public:
    int Get_473690(int x, int y);
    int Set_4736C0(int x, int y, int v);
};
struct Obj55FA40 {
    int f0;
    int id_4;              // +4
    Type55FA40* type_8;    // +8
    Info55FA40* info_c;    // +C
    char pad_10[0x38 - 0x10];
    float x_38;            // +38
    float y_3c;            // +3C
    char pad_40[0x4c - 0x40];
    short f4c;             // +4C (0x566C80 switch)
    unsigned char kind_4e; // +4E (0x50: has a carrier at +0x1C4)
    char pad_4f[0x1c4 - 0x4f];
    Obj55FA40* f1c4;       // +1C4
    char pad_1c8[0x21d - 0x1c8];
    char b_21d;            // +21D
    char pad_21e[0x24c - 0x21e];
    int f24c;              // +24C (0x562D50)

    char Zone_52BEA0();                 // map zone of the object's tile
    char ZoneAt_52BDB0(int x, int y);   // map zone of tile (x, y)
};
class Vt55FA40 {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14();
    virtual int Check_18(int);
    virtual int Check_1c(int);
    int M_4AB180(int id);   // 0x4AB180 (player object, C_vt622368)
    int Active_48F970();
    char pad_04[0x88 - 4];
    class Map55E640* map_88; // +88 terrain map (0x5DDB50)
    World55FA40* world_8c;  // +8C
    char pad_90[0x9c - 0x90];
    int id_9c;              // +9C
    char pad_a0[0x1068 - 0xa0];
    char* ai_1068;          // +1068 AI player (its +0x1658 is a C_cluster_55FA40)
};
class Unit55FA40 {
public:
    float Dist_52B460(Obj55FA40* o);
};
class Attr55FA40 {
public:
    int Get_579640(int i);
};
class Player55FA40 {
public:
    Unit55FA40* Find_410F40(int, int, int, int, int, int, int, int, int, int);
    char pad_00[0xf0];
    Vt55FA40* f0f0;        // +F0
    char pad_f4[0x40e4 - 0xf4];
    Attr55FA40 attrs;      // +40E4
    char pad_40e5[0x5278 - 0x40e5];
    GPTR(Ctx55FA40) ctx_5278;   // +5278
};

class C_cluster_55FA40 {
public:
    char pad_00[0x100];
    Player55FA40* player_100;   // +100
    char pad_104[0x2ac - 0x104];
    int width_2ac;              // +2AC (lazily cached, 0x55F910)
    int height_2b0;             // +2B0 (lazily cached, 0x55F940)
    char pad_2b4[4];
    int count_2b8;              // +2B8
    GPTR(Rec55FA40) recs_2bc;   // +2BC
    List55FA40 list_2c0;        // +2C0
    List55FA40 list_2d0;        // +2D0
    List55FA40 list_2e0;        // +2E0
    List55FA40 list_2f0;        // +2F0
    Grid55FA40 grid_300;        // +300
    char pad_301[0x328 - 0x301];
    List55FA40 list_328;        // +328
    List55FA40 list_338;        // +338
    int counts_348[750];        // +348 per unit class (+0x10) counts
    int count_f00;              // +F00
    char pad_f04[0xf14 - 0xf04];
    int count_f14;              // +F14 entries in recs_f18
    Rec8_55FA40* recs_f18;      // +F18
    int cur_f1c;                // +F1C slot being stepped (0x562790)
    Slot55FA40 slots_f20[2];    // +F20 0x2C-byte slots (0x562520/0x562550; count unknown)
    int count_f78;              // +F78 entries in recs_f7c
    GPTR(RecF7C_55FA40) recs_f7c; // +F7C
    char pad_f80[0x1084 - 0xf80];
    Cell55FA40 cells_1084[4][4]; // +1084 4x4 map-sector counters (0x5654B0)
    int** lists_1144;           // +1144 per-index id arrays (0x566470)
    int* counts_1148;           // +1148 their lengths
    Rec18_55FA40* recs_114c[4]; // +114C 0x18-byte record arrays (0x567C90)
    int counts_115c[4];         // +115C their lengths
    int caps_116c[4];           // +116C their capacities
    char pad_117c[0x11bc - 0x117c];
    int best_11bc[4];           // +11BC best truncated distance per class
    int ids_11cc[4];            // +11CC matching record id per class
    char pad_11dc[0x120c - 0x11dc];
    char name_120c[0x104];      // +120C AI file name (0x55D4E0)
    char pad_1310[0x1324 - 0x1310];
    int flag_1324;              // +1324 set by 0x567C90 (records 0)
    int flag_1328;              // +1328 (records 3)
    int flag_132c;              // +132C (records 2)
    char pad_1330[0x1338 - 0x1330];
    int table_1338[8][0x66];    // +1338 per-player rows, indexed [player-1] (0x567B50)
    int arr_1ff8[8];            // +1FF8 (cleared by 0x567A50)
    int arr_2018[8];            // +2018
    int arr_2038[8];            // +2038
    char pad_2058[0x2060 - 0x2058];
    List55FA40 list_2060;       // +2060
    List55FA40 list_2070;       // +2070
    List55FA40 list_2080;       // +2080
    int next_2090;              // +2090 next refresh time (0x56A3B0 adds 15000)
    struct Track55FA40 {
        int id_0;               // +0
        float pos_4[3];         // +4
        int f10, f14, f18;      // +10
        float pos_1c[3];        // +1C
        int time_28;            // +28
        GPTR(Track55FA40) next_2c; // +2C
        GPTR(Track55FA40) prev_30; // +30
    } tracks_2094;              // +2094 sentinel of the 0x569DD0 ring

    int Init_55D4E0();
    int IsSet_55EAD0(int x, int y);
    void Mark_55E640(int x0, int y0, int x1, int y1);
    void Clear_55EB20(int x, int y);
    int Count_55F0E0(int b, int type);
    int Find_55F170(int id);
    int Find_55F1B0(int id);
    int Count_55F5E0(int v, class Grid55F5E0* grid);
    int Nearest_55F700(int x, int y);
    int Near_55F850(int x, int y, int v);
    int Add_55F9B0(void* obj);
    int Add_55FA40(int id, short type, short cls, int x, int y, int z, char player, int hp,
                   int a9, int a10, float a11, float a12, float a13);
    int M_55FF90(Obj55FA40* o, int flag);
    int M_5603C0(int id);
    int IsType_5603F0(int type);
    int IsType_560430(int type);
    int IsType_560520(int type);
    int M_5605B0(Obj55FA40* o);
    int M_560660(Obj55FA40* o);   // bodies: free_sim.cpp sub_560660/680/6A0 (stdcall views)
    int M_560680(Obj55FA40* o);
    int M_5606A0(Obj55FA40* o);
    int IsType_560620(Obj55FA40* o);
    int Class_5606C0(int id);
    int Map_560E10(int id);
    int Upgrade_5612F0(int id);
    void SetSlot_562520(int i);
    int Pct_562580(int i);
    int Ratio_5625B0(int i);
    int Sum_5625F0(int i);
    void Init_562620(int k, PathList55FA40* h);
    void Step_562790();
    Entry55FA40* Open_5628D0(int k);
    int Pick_562920(int k, int* idx, float* x, float* y, int take);
    Rec55FA40* Nearest_563200(int id);
    void Add_562AD0(Obj55FA40* o);
    void Remove_562D50(int id);
    int Note_562F20(Obj55FA40* o);
    Rec55FA40* Find_55F970(int id);
    void M_566E60(int k);
    void Nop_408650(int v);      // 0x408650: COMDAT-folded empty `ret 4`
    int Clamp_564E20(int* pt);
    int Near_564EA0(int* a, int* b, int mode);
    int Dir_564EF0(int* a, int* b);
    int Category_564F60(int cls);
    int M_562F20(Obj55FA40* o);
    int M_566500(Obj55FA40* o);
    void Set_565100(int id, char b5, char b6, char kind);
    void Update_5652C0(int id, char b5, char b6, char kind);
    Rec8_55FA40* Find_565350(int id);
    int Has_565390(int id, char b5, char b6);
    int Within_5653E0(int id, unsigned char x, unsigned char y, int r);
    int AddTile_565470(unsigned char b4, unsigned char x, unsigned char y, unsigned char player,
                       unsigned char kind, short fc, unsigned char fe, unsigned int time, int f14);
    int Add_5654B0(unsigned char b4, unsigned char x0, unsigned char y0, unsigned char x1,
                   unsigned char y1, unsigned char player, unsigned char kind, short fc,
                   unsigned char fe, unsigned int time, int f14);
    int Target_565B80(int id, int* out);
    int CountNear_565D70(int player, int x, int y, int r);
    int Paint_5662B0(int player, int x0, int y0);
    int Paint_5663C0(int kind, int x0, int y0);
    Obj55FA40* Nearest_566C80(Obj55FA40* u);
    void Best_566F80(int k);
    int Mark_567020(int k, int id, char v);
    void Collect_567070(float x, float z, float y, List55FA40* out);
    Rec55FA40* Pick_5671F0(int id);
    int Pick_5673D0();
    int Group_5675E0(Obj55FA40* o);
    void MarkZone_567EB0(int id);
    void Append_566470(int k, int v);
    float Nearest_566A50(Obj55FA40* o, int walls, int* id);
    void Bounds_5676C0(Obj55FA40* o, int a2, int a3, int* lo, int* hi);
    void Rebuild_567A50(int player, unsigned int since);
    void Add_567980(int id);
    void Bump_567AE0(int player, int col, char inc);
    int Get_567B50(int a, int b);
    int Get_567B90(int a, int b);
    float Explored_567BF0();
    void Check_567C90();
    void Track_569DD0(int id, int targetId);
    void Refresh_56A3B0();
    void M_56A470(Obj55FA40* o);
    int Get_562EE0(int index);
    void Set_562F00(int index, int value);
    int Scale_564E80(int n);
    void SetInt_565B70(int v);
    void Set_567770(int index, unsigned char value);
    void Set_567790(int index, unsigned char value);
    int Get_567BE0(int index);
    int Get_55F910();
    int Get_55F940();
};

