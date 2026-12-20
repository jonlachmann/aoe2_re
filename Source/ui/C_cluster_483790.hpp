// C_cluster_483790 — this-edge cluster (ui); a quadtree of "fully covered"
// cells over a w x h grid (4 levels, 8x8-tile cells at the top) plus a sorted
// list of 0x2C-byte search nodes (pathing). Layout from 0x4837C0, 0x4845F0-0x4861C0.
#pragma once

#include "Function.hpp"

struct C_cluster_483790_Cell {
    unsigned char a;     // +0x00
    unsigned char mask;  // +0x01 low nibble: covered quadrants
};

struct C_cluster_483790_Node {               // 0x2C bytes (search node)
    C_cluster_483790_Cell* cell;             // +0x00
    int x;                                   // +0x04
    int y;                                   // +0x08
    int level;                               // +0x0C
    int cx;                                  // +0x10 cell centre (tiles)
    int cy;                                  // +0x14
    float dist;                              // +0x18 sort key (travelled + remain)
    float travelled;                         // +0x1C
    C_cluster_483790_Node* next;             // +0x20
    C_cluster_483790_Node* parent;           // +0x24
    unsigned char dir;                       // +0x28
    unsigned char flag;                      // +0x29
};

struct C_cluster_483790_Tile {               // 0x1C bytes (map tile)
    unsigned char pad_00[5];
    unsigned char terrain;                   // +0x05
    unsigned char pad_06[0xd - 6];
    unsigned char objCount;                  // +0x0D
    unsigned char pad_0E[0x14 - 0xe];
    struct C_cluster_483790_Obj** objs;      // +0x14
    unsigned char pad_18[4];
};

struct C_cluster_483790_Master {
    char pad_00[0x16];
    short type;                              // +0x16
};

struct C_cluster_483790_Obj {
    char pad_00[8];
    C_cluster_483790_Master* master;         // +0x08
};

struct C_cluster_483790_Map {
    char pad_00[8];
    int width;                               // +0x08
    int height;                              // +0x0C
    char pad_10[0x8e8c - 0x10];
    C_cluster_483790_Tile** rows;            // +0x8E8C
};

#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30

struct C_cluster_483790_Res {                // 0x485620 result, one per player
    int a;
    int b;
};

// Output waypoint list (TPtList 0x4A6E60): 12-byte points (x, 0, z).
struct C_cluster_483790_Pt {
    float x, y, z;
};
struct C_cluster_483790_Path {
    char pad_00[0xc];
    int count_0c;                            // +0x0C
    int PushFront_4A6F50(const C_cluster_483790_Pt& p);
};

class C_cluster_483790 {
public:
    C_cluster_483790_Cell*** levels;  // +0x00 levels[level][x][y], 4 levels
    int pad_04;                       // +0x04
    C_cluster_483790_Node open;       // +0x08 sorted list sentinel (open.next = head)
    C_cluster_483790_Node closed;     // +0x34 expanded-node list sentinel
    char pad_60[0x80 - 0x60];
    C_cluster_483790_Node* freeNodes; // +0x80
    char pad_84[0x8c - 0x84];
    C_cluster_483790_Node* best;      // +0x8C node closest to the goal so far
    float bestDist;                   // +0x90
    class C_vt62D238* world; // +0x94
    C_cluster_483790_Tile** rows;     // +0x98 map rows[y][x]
    float* terrainCost;               // +0x9C
    int terrainCount;                 // +0xA0
    int levelW[4];                    // +0xA4 per-level cell grid width
    int levelH[4];                    // +0xB4
    int levelMaxX[4];                 // +0xC4
    int levelMaxY[4];                 // +0xD4
    int width;                        // +0xE4
    int height;                       // +0xE8
    int maxX;                         // +0xEC
    int maxY;                         // +0xF0
    int minXb;                        // +0xF4 search box
    int minYb;                        // +0xF8
    int maxXb;                        // +0xFC
    int maxYb;                        // +0x100
    int goalX;                        // +0x104
    int goalY;                        // +0x108
    char pad_10c[0x114 - 0x10c];
    int lastX;                        // +0x114 last emitted waypoint
    int lastY;                        // +0x118
    unsigned char** mark;             // +0x11C scratch map mark[x][y] (0x485620)
    unsigned char** block;            // +0x120 blocker map block[x][y] (0x485C00)
                                      // sizeof 0x124 (new in 0x487420)

    C_cluster_483790(void* world, int a, int b);              // 0x4834F0 (0x124 bytes)
    C_cluster_483790* Ctor_4834F0(C_vt62D238* w, float* costs, int n);
    void Dtor_4836A0();
    unsigned char Same_483740(float* costs, int n);           // 0x483740
    void Rebuild_483790();
    void Update_483970(unsigned char level, int x, int y, unsigned char* outA,
                       unsigned char* outB);
    void Leaf_483D70(int x, int y, C_cluster_483790_Cell* cell);   // level-0 edge bits
    void Update_4838A0(int a, int b, int c, int d);           // 0x4838A0
    unsigned char Build_4837C0(unsigned char level, int x, int y);
    char FindPath_483F00(struct C_cluster_483790_Path* path, float sx, float sy, float gx,
                         float gy, float r1, float r2, int unused, int nblk, int* blk);
    void Block_484290(int x0, int y0, int x1, int y1, char set);
    void BlockCell_484350(int level, int x, int y, char set);
    C_cluster_483790_Node* Search_484430(int level, int x, int y, int cx, int cy);
    C_cluster_483790_Node* Expand_4845F0(int level, int x, int y, float r,
                                         C_cluster_483790_Node* src, unsigned char dir);
    void Mark_484880(float x, float y, float r1, float r2, char set);
    int MarkCell_484A30(int level, int x, int y, float px, float py, float r,
                        float maxd, char set);
    char InRange_484BE0(int level, int x, int y, float px, float py, float r, float maxd);
    void Insert_484D80(C_cluster_483790_Node* list, C_cluster_483790_Node* n, char front);
    C_cluster_483790_Node* NewNode_484DE0(int x, int y, int level, float travelled,
                                          float remain, C_cluster_483790_Node* parent,
                                          unsigned char dir, int cx, int cy);
    char Line_484E70(C_cluster_483790_Node* n, int* px, int* py, int qx, int qy, int lx, int ly);
    char Corner_4851C0(C_cluster_483790_Node* n, int* px, int* py);
    void Closest_4854A0(C_cluster_483790_Node* n, int* px, int* py, int gx, int gy);
    int Dist_4855D0(int x, int y, int level, int cx, int cy);
    C_cluster_483790_Res* Analyze_485620(int r1, int r2, char flag);
    void Collect_4858E0(C_cluster_483790_Res* res);
    void Flood_485C00(int x0, int y0, int x1, int y1, int unused, unsigned char dir,
                      unsigned char mask);
    char HasWallOrGate_485ED0(int x, int y);
    void Expand_485F50(int x, int y, C_cluster_483790_Node* parent, unsigned char dir,
                       char diag);
    // +0x60: free-node list sentinel (its next field is freeNodes, +0x80)
    C_cluster_483790_Node* Spare() { return (C_cluster_483790_Node*)((char*)this + 0x60); }
    char Passable_4861C0(int x, int y);
    void Pass_486210(char flag);
    void Pass_4866B0(char flag);
    void Pass_486BC0();
};
