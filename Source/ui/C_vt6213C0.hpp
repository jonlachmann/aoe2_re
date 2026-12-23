// RGE_Map — vtable class 0x6213C0 (skeleton: Source/skeleton/ui/
// C_vt6213C0_6213C0.h holds all slots and lifted methods).
// The game map: slots 0x47ECA0/0x47F030 use the 0x1C-byte tile rows at
// +0x8E8C, and the view keeps it at view+0x110 (callers of 0x482BB0).
#pragma once
#include "vtable.h"
#include "ptrint.h"

#include "Function.hpp"

struct M6213Tile {              // 0x1C bytes
    short f00;                  // +0x00 projected x+y (0x47C870)
    short f02;                  // +0x02 elevation-adjusted coordinate
    unsigned char shade;          // +0x04 shade
    unsigned char terrain;      // +0x05
    unsigned char elev;         // +0x06 elevation (0x47DA10)
    unsigned char f07;          // +0x07 (0xCC = dirty, set by 0x47C740)
    unsigned char f08;          // +0x08 (0xFF after 0x47C800)
    unsigned char f09;          // +0x09
    unsigned char f0a;          // +0x0A
    unsigned char flags;        // +0x0B bit0 = borders a higher terrain; 0x60 = link kind
    unsigned char link_0c;      // +0x0C (dy index << 4) | dx index into 0x6530C0
    unsigned char objCount;     // +0x0D objects on the tile
    unsigned char f0e;          // +0x0E (0xFF after 0x47C800)
    unsigned char f0f;          // +0x0F
    PTRINT f10;                    // +0x10
    class RGE_Static_Object** objs;    // +0x14
    void* list_18;                // +0x18 sprites on the tile (T524Node*)
};

struct M6213Terrain {           // 0x1A0 bytes, array at map+0xB4
    int blend_priority;                 // +0x00 (map+0xB4)
    char pad_04[0x94];
    short replacement;                // +0x98 (map+0x14C), -1 = none
    char pad_9a[PAD(0x1a0 - 0x9a, 270)];
};

// Draw-list types for 0x482BB0.
struct M6213Surf { void Prep_5DC550(int a, int b); };
#include "engine-late/C_vt62D238.hpp"   // folded: M6213PlayerInfo, PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750, TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
#include "ui/C_vt621200.hpp"   // folded: M403250, ViewPlayerInfo, DiamMapMaster, T5836B0Type, T5A02F0Proto, S62AType, M6213Type, S622368Rec
class M6213Unit {
public:
    VDTOR(M6213Unit);       // slot 0: scalar deleting dtor
    virtual void v1();
    virtual void v2();
    virtual void Draw(PTRINT a, int b, int c, PTRINT d);  // +0x0C
    int f4;
    RGE_Master_Static_Object* type;            // +0x08
    RGE_Player* owner;         // +0x0C
    char pad_10[PAD(0x26, 62)];
    char f36;                   // +0x36
    char pad_37;
    float x_38;                 // +0x38
    float y_3c;                 // +0x3C
    char pad_40[8];
    char f48;                   // +0x48
    char pad_49[PAD(0x63, 127)];
    int fac;                    // +0xAC
    char pad_b0[PAD(0xac, 244)];
    int mask;                   // +0x15C
    char f160;                  // +0x160
    void DrawShadow_527AE0(PTRINT a, int b, int c);
};
struct M6213Sub8eec { void Save_5EC470(int fd); };
struct M6213Sub8ef0 { void Save_5DE760(int fd); };
// Zone map queried by 0x4829F0 (zone id of a tile).
struct M6213Zone { unsigned char Sound_52BDB0(int x, int y); };
struct M6213List {
    char pad_00[0xd];
    unsigned char count;        // +0x0D
    char pad_0e;
    char busy_0f;               // +0x0F set while deleting items
    char pad_10[4];
    M6213Unit** items;          // +0x14
};

// One size class of the object-list block pool (0x44 bytes, map+0x8F24).
// Blocks hold `size_30`-dword cells; freed cells go on the +0x18 list.
struct M6213Pool {
    void*** blocks;             // +0x00 block pointers (cells of object pointers)
    int pad_04;
    int* counts;                // +0x08 cells per block
    int index_0c;               // +0x0C size class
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

// Pair set used by 0x47CDF0: element 0 holds {count, capacity}, pairs are
// 1-based.
// Object footprint extent around its root tile (signed tile deltas).
struct M6213Ext {
    signed char x0, y0, x1, y1;
};

struct M6213Pair {
    int a;
    int b;
};

class TShape;
struct M6213ShapeHdr {
    unsigned char enabled;      // +0x00
    char pad_01;
    char name1_02[13];          // +0x02 (text table name, 0x480430)
    char name[13];              // +0x0F
    int slp_1c;                  // +0x1C resource id
    TShape* shape_20;     // +0x20
    PTRINT sound_24;                 // +0x24 sound, remapped through the caller's table
};
// Shape frame run: count a x b, ofs = running frame offset (0x480430).
struct M6213Frames {
    short a;
    short b;
    short ofs;
};
struct M6213TerrRec {
    M6213ShapeHdr h;
    int blend_priority_28;              // +0x28 (M6213Terrain::blend_priority)
    int blend_type_2c;                    // +0x2C
    unsigned char color_hi_30, color_med_31, color_low_32, cliff_lt_33, cliff_rt_34, passable_35, impassable_36, animated_37; // +0x30..+0x37
    short anim_frames_38;                  // +0x38
    short pause_frames_3a;                  // +0x3A pause_time_40 / interval_3c (0 when interval_3c == 0)
    float interval_3c;                  // +0x3C
    float pause_time_40;                  // +0x40
    short frame_44;                  // +0x44
    short draw_frame_46;                  // +0x46
    int anim_last_48;                    // +0x48
    char frame_changed_4c;                   // +0x4C
    char drawn_4d;                   // +0x4D
    M6213Frames elev_graphics_4e[19];      // +0x4E
    short replacement_c0;             // +0xC0 (M6213Terrain::replacement; terrain to draw)
    short dim_rows_c2;                  // +0xC2
    short dim_cols_c4;                  // +0xC4
    short borders_c6[32];              // +0xC6
    short objId_106[30];        // +0x106 terrain objects (0x480AD0)
    short objDens_142[30];      // +0x142 density
    char objPlace_17e[30];      // +0x17E placement flag
    short nObj_19c;             // +0x19C
    char pad_19e[2];
};
struct M6213BordRec {
    M6213ShapeHdr h;
    unsigned char color_hi_28, color_med_29, color_low_2a, animated_2b; // +0x28..+0x2B
    short anim_frames_2c;                  // +0x2C
    short pause_frames_2e;                  // +0x2E pause_time_34 / interval_30 (0 when interval_30 == 0)
    float interval_30;                  // +0x30
    float pause_time_34;                  // +0x34
    short frame_38;                  // +0x38
    short draw_frame_3a;                  // +0x3A
    int anim_last_3c;                    // +0x3C
    char frame_changed_40;                   // +0x40
    char drawn_41;                   // +0x41
    M6213Frames frames_42[19][12];  // +0x42
    char draw_tile_59a;                  // +0x59A
    char pad_59b;
    short underlay_59c;                 // +0x59C
    short style_59e;                 // +0x59E
};

// Copied map block at map+0x8EF8 (paste 0x47F030, rotate 0x47F7A0, flip 0x47F9F0).
struct M6213CopyObj {           // 0x14 bytes
    short id;                   // +0x00 object type
    short pad_02;
    int owner;                  // +0x04 player index
    float angle;                // +0x08
    float x;                    // +0x0C relative to the block
    float y;                    // +0x10
};
struct M6213Copy {
    int nObj;                   // +0x00
    int w;                      // +0x04
    int h;                      // +0x08
    M6213CopyObj* objs;         // +0x0C
    unsigned char* terrain;     // +0x10 w*h
    unsigned char* elev;        // +0x14 w*h
};

// engine: RGE_Map (terrain/border records follow the DAT terrain/border layout)
class TGenVt47FD50;
struct M6213CNode;
// vtable 0x6213C0 (was C_vt6213C0)
class RGE_Map {
public:
    // vtable 0x6213C0 (15 slots; the bodies are the non-virtual _ADDR methods below, the tribe
    // map TRIBE_Map overrides +0x00..+0x10, +0x18..+0x20, +0x28, +0x2C, +0x38 and adds +0x3C..+0x44)
    virtual RGE_Map* Delete_000(int flags);                          // +0x00 0x47B820
    virtual void Load_004(int fd);                                      // +0x04 0x47C120
    virtual void Make_008(PTRINT a1, PTRINT a2, PTRINT a3, PTRINT a4);              // +0x08 0x47C180
    virtual bool Brush_00c(int x, int y, int w, int v);                 // +0x0C 0x47EAC0
    virtual bool Line_010(int x0, int y0, int x1, int y1, int w, int v); // +0x10 0x47EB50
    virtual bool Elev_014(int x, int y, int w, unsigned char v);        // +0x14 0x47ECA0
    virtual bool ElevLine_018(int x0, int y0, int x1, int y1, int w, unsigned char v); // +0x18 0x47ED40
    virtual bool Plot_01c(int x, int y, int w, int v);                  // +0x1C 0x47EED0
    virtual bool Line_020(int x0, int y0, int x1, int y1, int w, int v); // +0x20 0x47EEE0
    virtual char Paste_024(int x, int y, int* minx, int* miny, int* maxx, int* maxy); // +0x24 0x47F030
    virtual bool BrushLine_028(int x0, int y0, int x1, int y1);         // +0x28 0x47F260
    virtual void Generate_02c(int w, int h, char* info, int seed);      // +0x2C 0x47FC30 (tribe 0x5995D0)
    virtual void RandomMap_030(void* world, int w, int h, int a4, int a5); // +0x30 0x47FD50
    virtual void Save_034(int fd);                                      // +0x34 0x4802A0
    virtual void InitOffsets_038();                                     // +0x38 0x47BED0
    M6213Tile* tiles_04;        // +0x04 tile block (rows point into it)
    int width;                  // +0x08
    int height;                 // +0x0C
    int f_10;  // +0x10
    int f_14;  // +0x14
    short off_18[19][3];        // +0x18 per-direction offset triples (0x4813D0, set by the ctor)
    char pad_8a[0x8c - 0x8a];
    union {
        struct {
            M6213TerrRec trec[32];  // +0x8C terrain records
            M6213BordRec brec[16];  // +0x348C border records
        };
        struct {
            char pad_8c[PAD(0x28, 48)];
            M6213Terrain terr[42];  // +0xB4 (terrain record +0x28 view)
        };
    };
    M6213Tile** rows;           // +0x8E8C
    int f_8e90;  // +0x8E90
    int f_8e94;  // +0x8E94
    float mapW_8e98;            // +0x8E98 width as float (0x47D410)
    float mapH_8e9c;            // +0x8E9C height as float
    float mapW1_8ea0;           // +0x8EA0 (x87 in 0x47B840; fw1 of the 0x47C270 view)
    float mapH1_8ea4;           // +0x8EA4 (fh1)
    short nTerr_8ea8;           // +0x8EA8 terrain table rows (0x480430)
    short nBord_8eaa;           // +0x8EAA border table rows (0x480820)
    short f_8eac;  // +0x8EAC
    short tileW_8eae;  // +0x8EAE
    short tileH_8eb0;  // +0x8EB0
    short halfTileY_8eb2;           // +0x8EB2 (0x482270)
    short halfTileX_8eb4;           // +0x8EB4
    short elevScale_8eb6;  // +0x8EB6
    short f_8eb8;  // +0x8EB8
    short f_8eba;  // +0x8EBA
    short f_8ebc;  // +0x8EBC
    short f_8ebe;  // +0x8EBE
    short f_8ec0;  // +0x8EC0
    short f_8ec2;  // +0x8EC2
    unsigned char* shade_8ec4;  // +0x8EC4 shade map
    void *shadeRows;  // +0x8EC8
    char pad_8ECC[0x1];
    unsigned char all_visible_8ecd; // +0x8ECD reveal map
    unsigned char no_fog_8ece;  // +0x8ECE
    char pad_8ecf;
    int nExt_8ed0;              // +0x8ED0 extents in use
    int capExt_8ed4;            // +0x8ED4 capacity of ext_8ed8 / pairs_8edc
    struct M6213Ext* ext_8ed8;  // +0x8ED8 1-based by tile +0x0C (kind 0x40)
    struct M6213Pair** pairs_8edc; // +0x8EDC per extent: edge-tile pair set (0x47CDF0)
    void* obst_8ee0;            // +0x8EE0 obstruction map (0x49AFB0)
    TGenVt47FD50* zone_8ee4;            // +0x8EE4 0x5720-byte zone map (RGE_RMM_Database_Module, 0x47C120)
    RGE_Game_World* world_8ee8;     // +0x8EE8 game world (g_game_6645c4 +0x41C, 0x47B730)
    struct M6213Sub8eec* sub_8eec; // +0x8EEC
    struct M6213Sub8ef0* sub_8ef0; // +0x8EF0
    void* occ_8ef4;             // +0x8EF4 OccGrid (0x5DCC40)
    M6213Copy* field_9150;        // +0x9150 saved copy
    int poolsInit_8efc;         // +0x8EFC pools built (0x4822E0)
    unsigned char* cls_8f00;    // +0x8F00 list length -> pool size class
    int thr_8f04[4];            // +0x8F04 largest list length per size class
    int grow_8f14[4];           // +0x8F14 cells per new block per class
    M6213Pool pools[4];         // +0x8F24
    int* res_9034;              // +0x9034 shape resource ids (+0x39C: 17 ids)
    int preload_9038;           // +0x9038 low memory: preload the 17 shapes
    M6213CNode* cache_903c;           // +0x903C shape cache (cap_9040 x 8 bytes)
    int cap_9040;               // +0x9040
    int n_9044;                 // +0x9044
    PTRINT tab_9048[17];           // +0x9048
    PTRINT tab_908c[17];           // +0x908C
    PTRINT tab_90d0[17];           // +0x90D0
    TShape* shapes_9114[17]; // +0x9114 (block ends at 0x9158)

    RGE_Map* Load_47B730(int fd, PTRINT* remap, char loadTiles);
    RGE_Map* Ctor_47B840(char* bordName, char* terrName, PTRINT unused, short w, short h,
                            short elev, PTRINT* remap);   // 0x47B840 ctor body
    void SetOff_4813D0(unsigned char i, short a, short b, short c);
    bool Brush_47EAC0(int x, int y, int w, int v);   // slot +0x0C
    bool Elev_47ECA0(int x, int y, int w, unsigned char v);    // slot +0x14
    void SaveBlock_4802A0(int fd);
    void SaveTiles_47D7E0(int fd);
    void LoadTiles_47D8B0(int fd, int unused);
    void RandomMap_47FC30(int w, int h, PTRINT a3, int a4);
    void RandomMap_47FD50(void* world, int w, int h, int a4, int a5);
    bool ElevLine_47ED40(int x0, int y0, int x1, int y1, int w, unsigned char v);  // slot +0x18
    char Paste_47F030(int x, int y, int* minx, int* miny, int* maxx, int* maxy);  // slot +0x24
    char Copy_47F3F0(int x0, int y0, int x1, int y1);
    bool BrushLine_47F260(int x0, int y0, int x1, int y1);  // slot +0x28
    char Project_47D410(float x, float y, int* sx, int* sy, char rel);
    void Fill_47C740(PTRINT x0, PTRINT y0, PTRINT x1, PTRINT y1, unsigned char v);
    bool Place_47CB80(int x0, int y0, int x1, int y1);
    bool Place_47C990(int x, int y, int x0, int y0, int x1, int y1);
    bool Root_47CC40(int x, int y, int* ox, int* oy);
    bool Extent_47CCF0(int x, int y, int* ox0, int* oy0, int* ox1, int* oy1);
    int AddExtent_47CDF0(int x, int y, int x0, int y0, int x1, int y1);
    void AddPair_47D1C0(struct M6213Pair* list, int a, int b);
    void Load_47D2C0(int fd);
    char Smooth_47DA10(int x0, int y0, int x1, int y1, unsigned char h);
    void Pinch_47DD60(int x0, int y0, int x1, int y1, unsigned char h);
    void Settle_47E0D0(int x0, int y0, int x1, int y1, unsigned char h);
    void GrowTerrain_47E630(int x0, int y0, int x1, int y1, unsigned char ter);
    void SetTerrain_481AA0(RGE_Game_World* src, short x, short y, unsigned char terr, int a5, int a6);
    void Elevate_4817A0(short x0, short y0, short x1, short y1, unsigned char h, short delta,
                        char apply);
    // 0x47C210..0x481DA0 (bodies: ui/C_cluster_480C20.cpp)
    int F_480F50(RGE_Game_World* src, short y, short x, short only, int remove, int keepMin,
                 int keepMax);
    void F_481100(PTRINT v, RGE_Game_World* src, short y, short x, int r, int mode);
    char Slope_481DA0(short x, short y);
    void New_47C210(class S480C20Player* pl, RGE_Game_World* world, unsigned char terr, int w, int h);
    void Resize_47C270(int w, int h);
    void RefreshAll_47C850();
    void Paint_481BA0(class S480C20Player* pl, PTRINT a2, short x0, short y0, short x1, short y1,
                      unsigned char terr, char replace, int remove);
    unsigned char TerrainAt_481740(short x, short y);
    void PlaceUnits_480C20(class S480C20Player* pl, PTRINT unused, short y, short x, short only,
                           int remove, int keepMin, int keepMax);
    void Project_481410(short px, short py, struct S481410Tile* tile, float* outX, float* outY);
    void Load_47C120(int fd);
    void Make_47C180(PTRINT a1, PTRINT a2, PTRINT a3, PTRINT a4);
    void Reset_47C800();
    void Init_47C6B0(unsigned char terrain, unsigned char elev);
    void Refresh_47C870(int x0, int y0, int x1, int y1);   // 0x47C870 (ui/C_cluster_480C20.cpp)
    void Save_47D220(int fd);
    bool Line_47EB50(int x0, int y0, int x1, int y1, int w, int v);   // slot +0x10
    bool M_47EED0(int a, int b, int c, int d);
    bool Line_47EEE0(int x0, int y0, int x1, int y1, int w, int v);   // slot +0x20
    void LoadTerrainShapes_480360(PTRINT* remap);
    void LoadBorderShapes_480750(PTRINT* remap);
    void Save_480180(int fd);
    void LoadTerrains_480430(char* name, PTRINT* remap);
    void LoadBorders_480820(char* name, PTRINT* remap);
    void LoadTerrainObjects_480AD0(char* name);
    void Edge_482080(int x, int y);
    void ToScreen_482270(short* sx, short* sy, float x, float y, float z, int ox, int oy);
    void Clear_4825F0(M6213List* list);
    void RemoveAt_482670(M6213List* list, int i);
    M6213Unit* Nearest_4829F0(M6213List* list, int id, float x, float y, char checkOwner, char owner, struct M6213Zone* zone);
    M6213Unit* Find_482B60(M6213List* list, int id);
    void InitPools_4822E0();
    void FreePools_482410();
    void InitShapes_482D90(int* res);
    void Reset_4829D0(M6213Pool* p);
    void Grow_4824B0(M6213Pool* p, int n);
    void AddBlock_482570(M6213Pool* p, int n);
    void Remove_482760(M6213List* list, M6213Unit* u);
    void Add_482860(M6213List* list, M6213Unit* u);
    void** Alloc_482920(int cls);
    void Free_4829B0(M6213Pool* p, void** cell);   // matched as stdcall sub_4829B0 (C_vt6213C0.cpp)
    void DrawList_482BB0(M6213List* list, PTRINT a2, int a3, int a4, M6213Surf* surf, unsigned char mode);
    void Flush_482F10();          // 0x482F10 flush the shape cache
    void FreeShapes_483010();     // 0x483010 flush + free cache / preloads
    void CacheShape_483080(struct M6213CObj* o);
    void Touch_483470(M6213Tile* t);
    RGE_Map* D_47B820(int flags);   // 0x47B820 scalar deleting dtor
    void Dtor_47BC70();                // 0x47BC70 destructor body
    void InitOffsets_47BED0();
    void SetByte_47C1F0(unsigned char v);
    void SetByte_47C200(unsigned char v);
    char Get_47F770(int* a2, int* a3);
    char Rotate_47F7A0(char cw);
    char Flip_47F9F0(char horiz);
    void Load_47FE40(int fd);
};
