// C_cluster_55FA40 — sim cluster anchored at 0x55FA40 (this-edge component, no
// vtable). Holds three int id lists at +0x2060/+0x2070/+0x2080 and the owning
// player at +0x100.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "guest_ptr.hpp"


struct List55FA40 {
    PTRINT* data;   // +0
    int count;   // +4
    int limit;   // +8
    PTRINT cap;     // +C
    int Resize_440A20(int n);
    void Clear() { count = 0; }
    int Contains_567FC0(const int& v);
    int AddUnique_568000(PTRINT v);
    PTRINT* At_56F940(int i);
    // Inlined form of 0x56F940.
    PTRINT* At(int i)
    {
        if (i > cap - 1)
            Grow(i + 1);
        return &data[i];
    }
    PTRINT& Ref(int i) { return *At(i); }
    void Remove(PTRINT v)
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
    int Contains(const PTRINT& v)   // as 0x567FC0
    {
        for (int k = 0; k < count && k < cap; k++)
            if (data[k] == v) return 1;
        return 0;
    }
    void Resize(int n)
    {
        PTRINT nc;
        if (n < cap)
            nc = n;
        else
            nc = (cap + 32 > n) ? cap + 32 : n;
        PTRINT* p = (PTRINT*)new_5F8F60(nc * 4);
        if (!p) return;
        for (int j = 0; j < cap && j < nc; j++) p[j] = data[j];
        PTRINT* old = data;   // the original: delete [] data
        free_5F90B0(old);
        data = p;
        cap = nc;
    }
    void Grow(int n) { Resize(n); }
    void AddInline(PTRINT v)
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

#include "sim/C_vt62B198.hpp"   // folded: Type55FA40, T62A544Type
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
struct Obj55FA40;
class Vt55FA40;
// Unit type with the placement test slot +0x24 (0x561340).
class Obj55FA40Type {
public:
    virtual void t00(); virtual void t04(); virtual void t08(); virtual void t0c();
    virtual void t10(); virtual void t14(); virtual void t18(); virtual void t1c();
    virtual void t20();
    virtual char Blocked_24(Vt55FA40* player, float x, float y, int* hit, int a5, int a6, int a7,
                            int a8, int a9, int a10, int a11, int a12);
};
// local view kept: T5E5CF0Map's tile struct is TU-private and lacks 0x481740.
struct MapTile55FA40 { char pad_00[6]; unsigned char f6; char pad_07[0x1c - 7]; };
class Map55FA40 {
public:
    unsigned char Terrain_481740(short x, short y);
    char pad_00[0x8e8c];
    MapTile55FA40** rows_8e8c;  // +8E8C
};
class World55FA40 {
public:
    Obj55FA40* Find_5EA420(PTRINT id);
    char pad_00[0x34];
    Map55FA40* map_34;          // +34
    char pad_38[0x48 - 0x38];
    short count_48;             // +48 player count
    char pad_4a[2];
    Vt55FA40** players_4c;      // +4C
    char pad_50[0x118 - 0x50];
    unsigned int budget_118;    // +118 per-tick placement time budget (0x561340)
};
struct Ctx55FA40 {
    char pad_00[0x8c];
    GPTR(World55FA40) world_8c; // +8C
};
// Build-spot search state handed to 0x561340 (resumed across ticks).
struct Place55FA40 {
    int type_0;            // +0
    float rad_4;           // +4
    char name_8[0x100];    // +8
    int a2_108;            // +108
    int state_10c;         // +10C 1 = search in progress
    int bestX_110;         // +110
    int bestY_114;         // +114
    int best_118;          // +118 best score
    int x_11c;             // +11C next column
    int rnd_120;           // +120
    PTRINT u_124;             // +124
    int zone_128;          // +128
    int zone_12c;          // +12C
    int cx_130;            // +130 search centre
    int cy_134;            // +134
    int box_138[4][2];     // +138 outer lo/hi, inner lo/hi
    int step_158;          // +158 0x5633D0 progress (8 = done)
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
    short f_c;             // +C
    char pad_0e[2];
    int f10;               // +10
    char f14;              // +14
    char pad_15[3];
    float f18, f1c, f20;   // +18 (0x55FA40 a11..a13)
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
// An (x, y) int pair copied as one record (0x562620 copies the path ends whole).
#include "sim/XY55FA40.hpp"
struct Entry55FA40 {
    int flag_0;            // +0
    int f4;                // +4
    int count_8;           // +8
    int len_c;             // +C
    int last_10;           // +10 last 0x550B60 out[0]
    int last_14;           // +14 last 0x550B60 out[1]
    union { struct { int x0_18, y0_1c; }; XY55FA40 p0_18; };   // +18
    union { struct { int x1_20, y1_24; }; XY55FA40 p1_20; };   // +20
};
// Path list handed to 0x562620: node chain consumed (freed) into a slot.
struct PathNode55FA40 {
    int len_0;             // +0
    char open_4;           // +4
    char pad_05[3];
    union { struct { int x0_8, y0_c; }; XY55FA40 p0_8; };      // +8
    union { struct { int x1_10, y1_14; }; XY55FA40 p1_10; };   // +10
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
#include "engine-late/C_visgrid.hpp"   // folded: Map55E640, S62AMap, ScoreExplore5C30C0, T5DDB50Target, T628FE4Vis, TB5Obj88, ViewVisMap
class Grid55FA40 {
public:
    int Get_473690(int x, int y);
    void Save_473540(int fd);   // C_vt620BF8::Save_473540
    int Set_4736C0(int x, int y, int v);
    // C_vt620BF8 methods with the byte-wide value params the callers push.
    int Fill_473500(int value);
    void Set_473AA0(unsigned char value);
    int Lower_473930(int x, int y, unsigned char amount);
    int FillRect_473710(int x1, int y1, int x2, int y2, unsigned char value);
    int Raise_4737A0(int x, int y, unsigned char amount);
    int FillRectAt_473820(int x1, int y1, int x2, int y2, unsigned char value);
    int Decay_4739A0(int x1, int y1, int x2, int y2, unsigned char amount);
};
struct Obj55FA40 {
    int f0;
    int id_4;              // +4
    TRIBE_Master_Combat_Object* type_8;    // +8
    RGE_Player* info_c;    // +C
    char pad_10[0x38 - 0x10];
    float x_38;            // +38
    float y_3c;            // +3C
    char pad_40[0x48 - 0x40];
    unsigned char f48;     // +48 (0x5633D0: <= 2)
    char pad_49[0x4c - 0x49];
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
    int M_4AB180(int id);   // 0x4AB180 (player object, RGE_Player)
    int Active_48F970();
    char pad_04[0x74 - 4];
    class Obj55FA40Type** types_74; // +74 unit types
    char pad_78[0x88 - 0x78];
    class VisGrid* map_88; // +88 terrain map (0x5DDB50)
    World55FA40* world_8c;  // +8C
    char pad_90[0x9c - 0x90];
    int id_9c;              // +9C
    char pad_a0[0x9fc - 0xa0];
    short f9fc;             // +9FC (0x5633D0)
    char pad_9fe[0x1068 - 0x9fe];
    char* ai_1068;          // +1068 AI player (its +0x1658 is a C_cluster_55FA40)
};
class Unit55FA40 {
public:
    float Dist_52B460(Obj55FA40* o);
};
class Attr55FA40 {
public:
    char pad_00[0xf8];
    List55FA40 list_f8;    // +F8 (TribeTacticalAIModule)
    int Get_579640(int i);
    int CountNear_581020(void* target);   // TribeTacticalAIModule::CountNear_581020
    void Paint_580290(Grid55FA40* map);   // TribeTacticalAIModule::Paint_580290
};
class Player55FA40 {
public:
    Unit55FA40* Find_410F40(int, int, int, int, int, int, int, int, int, int);
    Obj55FA40* Get_410F20(PTRINT key);
    char pad_00[0xf0];
    Vt55FA40* f0f0;        // +F0
    char pad_f4[0x1348 - 0xf4];
    char rules_1348[0x40e4 - 0x1348]; // +1348 DiplomacyAIModule (0x40CFE0)
    Attr55FA40 attrs;      // +40E4
    char pad_41ec[0x5278 - 0x41ec];
    GPTR(Ctx55FA40) ctx_5278;   // +5278
};

class C_cluster_55FA40 {
public:
    char pad_00[0x100];
    Player55FA40* player_100;   // +100
    int f104;                   // +104
    int a108[40];               // +108
    int f1a8;                   // +1A8
    int a1ac[8][4];             // +1AC
    int a22c[8][4];             // +22C
    int width_2ac;              // +2AC (lazily cached, 0x55F910)
    int height_2b0;             // +2B0 (lazily cached, 0x55F940)
    int f2b4;                   // +2B4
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
    int last_f04[2];            // +F04 last wall spot (0x561340)
    int prev_f0c[2];            // +F0C the one before
    int count_f14;              // +F14 entries in recs_f18
    Rec8_55FA40* recs_f18;      // +F18
    int cur_f1c;                // +F1C slot being stepped (0x562790)
    Slot55FA40 slots_f20[2];    // +F20 0x2C-byte slots (0x562520/0x562550; count unknown)
    int count_f78;              // +F78 entries in recs_f7c
    GPTR(RecF7C_55FA40) recs_f7c; // +F7C
    int f80;                    // +F80
    char name_f84[0x100];       // +F84
    Cell55FA40 cells_1084[4][4]; // +1084 4x4 map-sector counters (0x5654B0)
    int** lists_1144;           // +1144 per-index id arrays (0x566470)
    int* counts_1148;           // +1148 their lengths
    Rec18_55FA40* recs_114c[4]; // +114C 0x18-byte record arrays (0x567C90)
    int counts_115c[4];         // +115C their lengths
    int caps_116c[4];           // +116C their capacities
    int a117c[4];               // +117C
    int a118c[4];               // +118C
    int a119c[4];               // +119C
    int a11ac[4];               // +11AC
    int best_11bc[4];           // +11BC best truncated distance per class
    int ids_11cc[4];            // +11CC matching record id per class
    int f11dc;                  // +11DC
    int a11e0[11];              // +11E0
    char name_120c[0x100];      // +120C AI file name (0x55D4E0)
    char a130c[9];              // +130C
    char a1315[9];              // +1315
    char pad_131e[2];
    int f1320;                  // +1320
    int flag_1324;              // +1324 set by 0x567C90 (records 0)
    int flag_1328;              // +1328 (records 3)
    int flag_132c;              // +132C (records 2)
    int f1330;                  // +1330
    int f1334;                  // +1334
    int table_1338[8][0x66];    // +1338 per-player rows, indexed [player-1] (0x567B50)
    int arr_1ff8[8];            // +1FF8 (cleared by 0x567A50)
    int arr_2018[8];            // +2018
    int arr_2038[8];            // +2038
    int f2058;                  // +2058
    int f205c;                  // +205C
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
    void Learn_565670(char* name);
    int Save_55D920(int fd);
    int IsSet_55EAD0(int x, int y);
    void Mark_55E640(int x0, int y0, int x1, int y1);
    void Clear_55EB20(int x, int y);
    int Pick_55EB60(int k, Obj55FA40* o, float* x, float* y, int* p3, int* skip, int nskip);
    int Count_55F0E0(int b, int type);
    int Find_55F170(int id);
    int Find_55F1B0(int id);
    int Count_55F5E0(int v, class TZoneMapData* grid);
    int Nearest_55F700(int x, int y);
    int Near_55F850(int x, int y, int v);
    PTRINT Add_55F9B0(void* obj);
    PTRINT Add_55FA40(int id, short type, short cls, unsigned char x, unsigned char y,
                   unsigned char z, char player, short hp, int a9, char a10, float a11,
                   float a12, float a13, void* obj);
    int NoteObject_55FF90(Obj55FA40* o, int flag);
    int M_5603C0(PTRINT id);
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
    class Node40B540* Place_561340(class T5502B0Node* u, int a2, int type, float rad, char* name,
                                   int lo, int hi, int cx, int cy, Place55FA40* st, unsigned int start);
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
    int Land_565E30(XY55FA40 at, int* out, int id, int r, int unit, int target);
    void RefreshNearest_566E60(int k);
    void Nop_408650(PTRINT v);      // 0x408650: COMDAT-folded empty `ret 4`
    int Clamp_564E20(int* pt);
    int Near_564EA0(int* a, int* b, int mode);
    int Dir_564EF0(int* a, int* b);
    int Category_564F60(int cls);
    int RecordBuilding_566500(Obj55FA40* o);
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
    int Target_565B80(PTRINT id, int* out);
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
    void MarkZone_567EB0(PTRINT id);
    void Append_566470(int k, int v);
    float Nearest_566A50(Obj55FA40* o, int walls, int* id);
    void Bounds_5676C0(Obj55FA40* o, int a2, int a3, int* lo, int* hi);
    void Rebuild_567A50(PTRINT player, unsigned int since);
    void Add_567980(int id);
    void Bump_567AE0(int player, int col, char inc);
    int Get_567B50(int a, int b);
    int Get_567B90(int a, int b);
    float Explored_567BF0();
    void sub_567C80();
    void Check_567C90();
    void Track_569DD0(int id, PTRINT targetId);
    void Refresh_56A3B0();
    void FilterCandidate_56A470(Obj55FA40* o);
    int Get_562EE0(int index);
    void Set_562F00(int index, int value);
    int Scale_564E80(int n);
    void SetInt_565B70(int v);
    void Set_567770(int index, unsigned char value);
    void Set_567790(int index, unsigned char value);
    int Get_567BE0(int index);
    int Get_55F910();
    int Get_55F940();
    int Paint_5633D0(int mode, int a2, void* a3, int* lo, int* hi, int full,
                     unsigned int start, unsigned int budget, int* st);
    int M_562550(int i);
    void Scan_567440();
    void Hit_5677B0(int id, PTRINT other);
    int Center_569C80(int* ids, int n, int* water, int* zone, struct Vec569C80* sum, int* all12, int* first);
    int Nearest_569F40(float x, float y);
    int Pick_56A0A0(class Obj56A0A0* self);
    char Crowded_56A720(int id);
    Rec55FA40* Find_568DA0(int player, class TacticalAIGroup* g, unsigned int start, int* found,
                           int otherZone, int boat, int* ok);
};

