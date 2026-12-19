// Path_496480 — authoritative header for the path finder system and its
// supporting views. Bodies live in ui/Path_496480.cpp (0x494680..0x497D60 and
// Find_496480); the obstacle polygon has its own ui/Obs_496480.hpp.
// Sys object at +0: map, obstacle list, two open sentinels, closed node
// vectors, ignore list, hit list and search bounds. Node 0x28-byte open-list
// node; NodeVec_4954F0 growable node-pointer array.
#pragma once

#include "Function.hpp"
#include "ui/Obs_496480.hpp"

extern float g_621e08;
extern float g_621dd0;

struct Pt3_496480 { float x; float y; float z; };

class Path_496480 {
public:
    char pad0[0xc];
    int count;          // +0x0c
    int pad10;          // +0x10
    Pt3_496480* pts;    // +0x14
    float cost;         // +0x18 chain cost (0x497620)
    char pad1c[0x34 - 0x1c];
    void Append_4A6FF0(Pt3_496480* p);
    void Append_4A6F50(Pt3_496480* p);
    void Truncate_4A7060(int n);
};
class Node_496480 {
public:
    float x;            // +0x00
    float y;            // +0x04
    Node_496480* next;  // +0x08 (parent link, see Add_495AD0)
    Node_496480* lnext; // +0x0c open-list next
    Node_496480* lprev; // +0x10 open-list prev
    float h_14;          // +0x14 heuristic to goal
    float g_18;          // +0x18 cost from start
    int obstacle_1c;            // +0x1c obstacle
    int vertex_20;            // +0x20 vertex
    int f24;            // +0x24
};

class Obj_496480 {
public:
    float Dist_52B510(float x, float y, int z);
};

class ObjTab_496480 {
public:
    Obj_496480* Get_5EA420(int id);
};


class Hit_496480 {
public:
    char pad0[8];
    Obj_496480* obj;    // +0x08
    char pad0c[0x18 - 0x0c];
    int id;             // +0x18
    unsigned char idx[4];   // +0x1c box corner indices into v
    float v[4];         // +0x20
};

class Map_496480 {
public:
    char pad0[8];
    int w;              // +0x08
    int h;              // +0x0c
    char pad10[0x1c - 0x10];
    int** rows;         // +0x1c per-tile flag rows
    void Set_49C2F0(unsigned char on, float v);
    void Reset_49BCC0();
    void Set_49C270(char a, int* b, int c);
    void Scan_49CF60(float x0, float y0, float x1, float y1, int flags, int* n, Hit_496480** hits, int max, int p10, int p11, int p12);
    void Line_49BF00(float x0, float y0, float x1, float y1, int p7);
    bool Clear_49C310(float x0, float y0, float x1, float y1, int flags, int p10, int p11, int p12);
};

// Growable node-pointer array {data, count, cap} (inlined grow-by-doubling).
class NodeVec_4954F0 {
public:
    Node_496480** data;
    int count;
    int cap;
    void SetCount(int n)
    {
        if (n > cap) {
            if (cap <= 0)
                cap = 1;
            while (n > cap)
                cap *= 2;
            Node_496480** nb = (Node_496480**)operator new(cap * 4);
            if (nb == 0)
                return;
            int m = (n < count) ? n : count;  // ternary: setg/dec/and for n == 0 (0x494680)
            if (data != 0) {
                for (int i = 0; i < m; i++)
                    nb[i] = data[i];
                operator delete(data);
            }
            data = nb;
        }
        count = n;
    }
};

class UnitInfo_4954F0 {
public:
    char pad0[0x34];
    float radius_x_34;           // +0x34
    float radius_y_38;           // +0x38
    float height_3c;          // +0x3c
};

#include "sim/C_vt627094.hpp"   // folded: Unit_4954F0

class Tile_4954F0 {  // 0x1C-byte map tile
public:
    char pad0[0xb];
    unsigned char fb;       // +0x0b
    char pad0c;
    unsigned char count;    // +0x0d unit count
    char pad0e[0x14 - 0x0e];
    C_vt627094** units;    // +0x14
    char pad18[4];
};

class TileMap_4954F0 {
public:
    char pad0[8];
    int w;                  // +0x08
    int h;                  // +0x0c
    char pad10[0x8e8c - 0x10];
    Tile_4954F0** rows;     // +0x8e8c
    bool Link_47CC40(int x, int y, int* ox, int* oy);
};
class World_4954F0 { public: char pad0[0x34]; TileMap_4954F0* map; C_vt627094* Get_5EA420(int id); };
class App_4954F0 { public: char pad0[0x41c]; World_4954F0* world; World_4954F0* World() { return world; } };
extern App_4954F0* g_app_6645c4;  // 0x6645C4
extern float g_61c588;

class Path_496480_Sys {  // owner unknown (pathing object: map at +0, obstacles at +0xc)
public:
    Map_496480* map;        // +0x00
    int nObs;               // +0x04
    int capObs;             // +0x08
    Obs_496480** obs;       // +0x0c
    int maxIter;            // +0x10
    union {
        struct {
            char pad14[0x20 - 0x14];
            Node_496480* head;  // +0x20 (== open[0].lnext)
        };
        Node_496480 open[2];    // +0x14 open-list sentinels (stride 0x28)
    };
    NodeVec_4954F0 closed[2];   // +0x64
    NodeVec_4954F0 pool;        // +0x7c free nodes
    char ignore_on_88;               // +0x88
    char pad89[3];
    int ignore_count_8c;                // +0x8c ignore-list count
    int ignore_cap_90;                // +0x90 ignore-list capacity
    int* ignore_ids_94;               // +0x94 ids already blocked
    char pad98[0xa4 - 0x98];
    int nHits;              // +0xa4
    int maxHits;            // +0xa8
    Hit_496480** hits;      // +0xac
    int b0;                 // +0xb0
    int b4;                 // +0xb4
    int b8;                 // +0xb8
    int bc;                 // +0xbc
    Path_496480* c0;        // +0xc0
    Path_496480* c4;        // +0xc4
    float lo_c8;            // +0xc8 search bounds
    float lo_cc;            // +0xcc
    float hi_d0;            // +0xd0
    float hi_d4;            // +0xd4

    int Radius_494DA0(float r);
    bool Check_494DE0(float x, float y);
    void Clear_494D00(int n);
    bool Direct_496100(Pt2_496480* s, Pt2_496480* g, int p7, int id, float r, Path_496480* path, int p10, int p11, int p12);
    void Clear_494680();
    void Prep_494750(int a);
    void Step_494970(int a);
    void Ignore_494A80(char on, int* ids, int n, int mask);
    void AddIgnore_494BF0(int id);
    void ReserveObs_494C80(int n);
    Obs_496480* NewObs_495A40(int* idx);
    void Prep_494E40(int p7, float r, int p10, int p11, int p12);
    void Ring_495100(float r);
    char Grow_495260(int unused, int mask, float r, int p10, int p11, int p12);
    void Block_4954F0(int x, int y, int x0, int y0, int x1, int y1, float r, int mask, int* idx, int a9, int* list, int cnt);
    void BlockIf_4956A0(int x, int y, float r);
    void BlockTile_495700(Tile_4954F0* t, float r, int* idx, int a9, int* list, int cnt);
    int FindObs_495880(float* lo, float* hi);
    Node_496480* Add_495AD0(int a, char b, Node_496480* parent, Pt2_496480* p, Pt2_496480* g, int obs, int vert, int c, char d);
    int Trace_497620(Obs_496480* o, Pt2_496480* p, Pt2_496480* g, Obj_496480* t, float r, float range, int p7, int flags, int a, int p10, Path_496480* paths, int* arr, int max, int* cnt, int p11, int p12, char* ok);
    void Reset_497D40();
    void Reset_497D60();
    void Remove_495F80(int a, Node_496480* n);
    bool Walk_496040(bool a, Node_496480* n, Pt2_496480* g, Pt2_496480* out, int* obs, int* vert);
    bool Expand_495260(int a, int p7, float r, int p10, int p11, int p12);
    void Build_497C80(Path_496480* path, Node_496480* n, int p7, int p10, int p11, int p12);

    bool Near_(Node_496480* n, Pt2_496480* g, float r)
    {
        float dx = n->x - g->x;
        float dy = n->y - g->y;
        return dx * dx + dy * dy <= r * r + g_621dd0;
    }
    int FindObs(Pt2_496480* p)
    {
        for (int i = 0; i < nObs; i++)
            if (obs[i]->Contains_4934B0(p->x, p->y))
                return i;
        return -1;
    }
    int Find_496480(float sx, float sy, float radius, float gx, float gy, int targetId, float range, int p7,
                    Path_496480* path, char keepBounds, int p10, int p11, int p12, int mode);
};
