// T5E2CF0Obj1E4 — the world +0x1E4 formation planner (RGE_Game_World::obj_1e4).
// A 1-byte object with no data: `new` + ctor 0x43FAB0 (the folded "return
// this" body) in the world ctor, empty dtor 0x4378C0 in 0x5E2CF0. Methods:
// slot planning around a target 0x43FAC0 and around another group 0x4400F0
// (bodies in game/free_game.cpp after the ctor), and the fight estimate
// 0x440760 (gfx/free_gfx.cpp, written there as a stdcall; called as a member
// from 0x5815E0). The planned slots go into a 0x28-byte record vector
// (S43F8C0, a group's +0x340) that 0x471F60 hands to the units.
#pragma once

class RGE_Unit_Group;                 // unit group
class RGE_Action_Object;                 // unit
class S43F8C0;                    // record vector (game/S43F8C0.hpp)
class Vector3;

// Group order path (the group's +0xA8 order +0x10): point count +0x0C,
// points +0x14; the planners walk back from the last point.
struct T43FAC0Path {
    char pad_00[PAD(0xc, 20)];
    int count_0c;                 // +0x0C
    int field_10;                 // +0x10
    Vector3* pts_14;              // +0x14
};

class T5E2CF0Obj1E4 {
public:
    void Plan_43FAC0(RGE_Unit_Group* grp, int* ids, int n, RGE_Action_Object* t, S43F8C0* out,
                     T43FAC0Path* path, float range);
    void Plan_4400F0(RGE_Unit_Group* grp, RGE_Unit_Group* tgt, S43F8C0* out, T43FAC0Path* path,
                     float range);
    void Estimate_440760(int* a, int na, int* b, int nb, float* oa, float* ob);
};
