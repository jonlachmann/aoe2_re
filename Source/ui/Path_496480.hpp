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

class Unit_4954F0 {
public:
#define V_4954F0(n) virtual void v##n();
    V_4954F0(00) V_4954F0(01) V_4954F0(02) V_4954F0(03) V_4954F0(04) V_4954F0(05) V_4954F0(06) V_4954F0(07)
    V_4954F0(08) V_4954F0(09) V_4954F0(0a) V_4954F0(0b) V_4954F0(0c) V_4954F0(0d) V_4954F0(0e) V_4954F0(0f)
    V_4954F0(10) V_4954F0(11) V_4954F0(12) V_4954F0(13) V_4954F0(14) V_4954F0(15) V_4954F0(16) V_4954F0(17)
    V_4954F0(18) V_4954F0(19) V_4954F0(1a) V_4954F0(1b) V_4954F0(1c) V_4954F0(1d) V_4954F0(1e) V_4954F0(1f)
    V_4954F0(20) V_4954F0(21) V_4954F0(22) V_4954F0(23) V_4954F0(24) V_4954F0(25) V_4954F0(26) V_4954F0(27)
    V_4954F0(28) V_4954F0(29) V_4954F0(2a) V_4954F0(2b) V_4954F0(2c) V_4954F0(2d) V_4954F0(2e) V_4954F0(2f)
    V_4954F0(30) V_4954F0(31) V_4954F0(32) V_4954F0(33) V_4954F0(34) V_4954F0(35) V_4954F0(36) V_4954F0(37)
    V_4954F0(38) V_4954F0(39) V_4954F0(3a) V_4954F0(3b) V_4954F0(3c) V_4954F0(3d) V_4954F0(3e) V_4954F0(3f)
    V_4954F0(40) V_4954F0(41) V_4954F0(42) V_4954F0(43) V_4954F0(44) V_4954F0(45) V_4954F0(46) V_4954F0(47)
    V_4954F0(48) V_4954F0(49) V_4954F0(4a) V_4954F0(4b) V_4954F0(4c) V_4954F0(4d) V_4954F0(4e) V_4954F0(4f)
    V_4954F0(50) V_4954F0(51) V_4954F0(52) V_4954F0(53) V_4954F0(54) V_4954F0(55) V_4954F0(56) V_4954F0(57)
    V_4954F0(58) V_4954F0(59) V_4954F0(5a) V_4954F0(5b) V_4954F0(5c) V_4954F0(5d) V_4954F0(5e) V_4954F0(5f)
    V_4954F0(60) V_4954F0(61) V_4954F0(62) V_4954F0(63) V_4954F0(64) V_4954F0(65) V_4954F0(66) V_4954F0(67)
    V_4954F0(68) V_4954F0(69) V_4954F0(6a) V_4954F0(6b) V_4954F0(6c) V_4954F0(6d) V_4954F0(6e) V_4954F0(6f)
    V_4954F0(70) V_4954F0(71) V_4954F0(72) V_4954F0(73) V_4954F0(74) V_4954F0(75) V_4954F0(76) V_4954F0(77)
    V_4954F0(78) V_4954F0(79) V_4954F0(7a) V_4954F0(7b) V_4954F0(7c) V_4954F0(7d) V_4954F0(7e) V_4954F0(7f)
    V_4954F0(80) V_4954F0(81) V_4954F0(82) V_4954F0(83) V_4954F0(84) V_4954F0(85) V_4954F0(86) V_4954F0(87)
    V_4954F0(88) V_4954F0(89) V_4954F0(8a) V_4954F0(8b) V_4954F0(8c) V_4954F0(8d) V_4954F0(8e) V_4954F0(8f)
    V_4954F0(90) V_4954F0(91) V_4954F0(92) V_4954F0(93) V_4954F0(94) V_4954F0(95) V_4954F0(96) V_4954F0(97)
    V_4954F0(98) V_4954F0(99) V_4954F0(9a) V_4954F0(9b) V_4954F0(9c) V_4954F0(9d) V_4954F0(9e) V_4954F0(9f)
    V_4954F0(a0) V_4954F0(a1) V_4954F0(a2)
    virtual int Vf28C();                // +0x28c
    V_4954F0(a4) V_4954F0(a5) V_4954F0(a6) V_4954F0(a7)
    V_4954F0(a8) V_4954F0(a9) V_4954F0(aa) V_4954F0(ab) V_4954F0(ac) V_4954F0(ad) V_4954F0(ae) V_4954F0(af)
    V_4954F0(b0) V_4954F0(b1) V_4954F0(b2) V_4954F0(b3) V_4954F0(b4) V_4954F0(b5) V_4954F0(b6) V_4954F0(b7)
    virtual int Vf2E0(int a);           // +0x2e0
#undef V_4954F0
    int id;                 // +0x04
    UnitInfo_4954F0* info;  // +0x08
    char pad0c[0x38 - 0x0c];
    float x;                // +0x38
    float y;                // +0x3c
};

class Tile_4954F0 {  // 0x1C-byte map tile
public:
    char pad0[0xb];
    unsigned char fb;       // +0x0b
    char pad0c;
    unsigned char count;    // +0x0d unit count
    char pad0e[0x14 - 0x0e];
    Unit_4954F0** units;    // +0x14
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
class World_4954F0 { public: char pad0[0x34]; TileMap_4954F0* map; Unit_4954F0* Get_5EA420(int id); };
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
