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

struct C_cluster_483790_World {
    char pad_00[0x34];
    C_cluster_483790_Map* map;               // +0x34
    char pad_38[0x48 - 0x38];
    short nplayers;                          // +0x48
    class C_vt622368** players;              // +0x4C
};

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
    struct C_cluster_483790_World* world; // +0x94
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
    C_cluster_483790* Ctor_4834F0(C_cluster_483790_World* w, float* costs, int n);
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
