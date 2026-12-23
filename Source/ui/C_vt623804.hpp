// RGE_RMM_Elevation_Generator — RMS elevation generator (vtable 0x623804, 0xFB8 bytes) deriving
// from the grid RGE_RANDOM_MAP_MODULE. Created by 0x4C56B0 (RGE_RMM_Script_Module) with the
// parser's +0x15C elevation block; bodies in ui/C_vt6236D0.cpp (0x4C25B0..
// 0x4C2B50, the next class's address run after RGE_RMM_Cliff_Generator).
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "C_cluster_4BF6B0.hpp"

struct S4C2610Rec { int v[6]; };   // 0x18-byte placement (hill) record
struct S4C2900Rec {
    int x;                        // +0x00
    int y;                        // +0x04
    int radius;                   // +0x08
    int weight;                   // +0x0C
};

// vtable 0x623804 (was C_vt623804)
class RGE_RMM_Elevation_Generator : public RGE_RANDOM_MAP_MODULE {
public:
    S4C2610Rec hills_38[99];        // +0x38..+0x980
    int hill_count_980;                // +0x980 record count
    S4C2900Rec avoid_984[99];       // +0x984..+0xFB4 (99 0x10-byte records)
    int avoid_count_fb4;                // +0xFB4 record count (object ends at 0xFB8)
    RGE_RMM_Elevation_Generator* Init_4C25B0(PTRINT a1, PTRINT a2, PTRINT a3);   // 0x4C25B0 ctor body
    void GradeGrid_4C2900();
    char Generate_4C2610();
    char PlaceHill_4C2B50(S4C2610Rec r);
    float Score_4C2A00(int t, int x, int y);   // 0x4C2A00 (thiscall at this site)
};
