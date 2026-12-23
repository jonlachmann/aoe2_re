// Obs_496480 — authoritative header for the path finder's obstacle polygon.
// Bodies live in ui/C_cluster_493710.cpp (ctor/dtor 4929C0/492A30, the
// ray/box/polygon helpers, 493780/4937A0); ui/Path_496480.cpp uses it too. Points +0x00/+0x04 (cap +0x08, per-point values +0x0C), bounds
// lo +0x10 / hi +0x18, and an axis-box list +0x20/+0x28 (0x14-byte records).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

struct Pt2_496480 { float x; float y; };
// blocker rectangle + id (0x14 bytes)
struct Box_4954F0 { float x0; float y0; float x1; float y1; int id; };

class Obs_496480 {
public:
    int count;          // +0x00
    Pt2_496480* pts;    // +0x04
    PTRINT cap;            // +0x08 point capacity (16 at construction)
    int* vals;          // +0x0C per-point values
    Pt2_496480 lo;      // +0x10 bounding low corner
    Pt2_496480 hi;      // +0x18 bounding high corner
    int nBoxes;         // +0x20
    int capBoxes;       // +0x24 (8 at construction)
    Box_4954F0* boxes;  // +0x28

    Obs_496480* Init_4929C0();
    void Dtor_492A30();
    void Reserve_4937C0(int n);
    void Reset_493780();
    int Find_4937A0(int v);
    void Insert_493710(Pt2_496480* p, int at, int v);
    char AddBox_492EC0(Box_4954F0* b, char f);
    char SetBox_492AA0(Pt2_496480* a, Pt2_496480* b);
    int Classify_492B30(Pt2_496480* plo, Pt2_496480* phi, unsigned char* in);
    bool Overlaps_492DC0(Obs_496480* o);
    void AddPts_492F80(Pt2_496480* p, PTRINT n);
    char Merge_493460(Obs_496480* o);
    bool Contains_4934B0(float x, float y);
    bool Cross_493580(char ends, Pt2_496480* a, Pt2_496480* b, Pt2_496480* out, int* edge);
    char Ray_493860(Pt2_496480* p, int dir, int skip, Pt2_496480* out, int* hit, int* side);
    char RayDown_493910(Pt2_496480* p, int skip, Pt2_496480* out, int* hit, int* side);
    char RayUp_4939E0(Pt2_496480* p, int skip, Pt2_496480* out, int* hit, int* side);
    char RayLeft_493AB0(Pt2_496480* p, int skip, Pt2_496480* out, int* hit, int* side);
    char RayRight_493B80(Pt2_496480* p, int skip, Pt2_496480* out, int* hit, int* side);
    char PolyRay_493C50(Pt2_496480* p, int dir, Pt2_496480* out, int* edge);
    char PolyDown_493CD0(Pt2_496480* p, Pt2_496480* out, int* edge);
    char PolyUp_493E60(Pt2_496480* p, Pt2_496480* out, int* edge);
    char PolyLeft_493FE0(Pt2_496480* p, Pt2_496480* out, int* edge);
    char PolyRight_494150(Pt2_496480* p, Pt2_496480* out, int* edge);
    char InBox_4942C0(Pt2_496480* p);
};
