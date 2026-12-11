// C_cluster_4A76D0 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "ui/Path_496480.hpp"

extern void sub_4A7710();

// 0x4A76D0 — call 0x4A76E0 and tail-jump to 0x4A7700.
extern void sub_4A76E0();
extern void __cdecl sub_4A7700();
MATCH_FUNC(0x4A76D0)
void __cdecl sub_4A76D0()
{
    sub_4A76E0();
    sub_4A7700();
}

// 0x4A7700 — register the thunk at 0x4A7710 with the CRT callback helper.
extern void __cdecl sub_5FD62D(void* fn);
extern void sub_4A7710();
MATCH_FUNC(0x4A7700)
void __cdecl sub_4A7700()
{
    sub_5FD62D((void*)&sub_4A7710);
}

// 0x4A7710 — forward through the global object at 0x66FA50.
extern char g_66FA50;
class T4A8310 {
public:
    void Other_4A8310();
};
MATCH_FUNC(0x4A7710)
void __cdecl sub_4A7710()
{
    ((T4A8310*)&g_66FA50)->Other_4A8310();
}

#ifndef MATCHED_NATIVE
// 0x4A7720 — cdecl path request through the obstruction map's path finder
// (g_66db74+0x1B8): 0 when the target object is already within range of
// `from` (clearing the path), 4 on bad arguments or off-map points; else
// stamps the world time into the path, sets the ignore list for the terrain
// mask of `weights` and returns Find_496480's verdict. Points use +0/+8 as
// the planar pair. Matched once the world came through an inline accessor.
extern float g_61c584;
struct PUnit_4A7720 { float Dist_52B510(float x, float y, float z); };
struct PMap_4A7720 { char pad[8]; int w; int h; };
struct PQuads_4A8010;
struct PWorld_4A7720 {
    char pad[0x10]; int time_10; char pad14[0x34 - 0x14]; PMap_4A7720* map_34;
    char pad38[0x74 - 0x38]; PQuads_4A8010* quads_74;
    PUnit_4A7720* GetObject_5EA420(int id);
};
struct PGame_4A7720 { char pad[0x41c]; PWorld_4A7720* world_41c; };
extern PGame_4A7720* g_6645c4;
static inline PWorld_4A7720* World_4A7720() { return g_6645c4->world_41c; }
struct PObs_4A7720 {
    char pad[0x1b8]; Path_496480_Sys* sys_1b8;
    int Mask_49C070(float* w);
};
extern PObs_4A7720* g_66db74;
struct PList_4A7720 { char pad[0xc]; int count; char pad10[0xc]; int field_1c; };

MATCH_FUNC(0x4A7720)
int __cdecl sub_4A7720(Pt3_496480* from, Pt3_496480* to, float radius, float range, int targetId,
                       int* ids, int nids, int a7, int a8, PList_4A7720* path, float* weights,
                       char keepBounds, int a12)
{
    PUnit_4A7720* t;
    if (targetId != -1 && (t = World_4A7720()->GetObject_5EA420(targetId)) != 0
        && t->Dist_52B510(from->x, from->z, from->y) - radius <= range)
    {
        if (path)
            path->count = 0;
        return 0;
    }
    if (!path)
        return 4;
    path->count = 0;
    if (nids > 0 && !ids)
        return 4;
    if (a8 > 0 && !a7)
        return 4;
    PWorld_4A7720* world = g_6645c4->world_41c;
    PMap_4A7720* map = world->map_34;
    if (!map)
        return 4;
    if (from->x < 0.0f || from->z < 0.0f)
        return 4;
    float w = (float)map->w;
    if (!(from->x < w))
        return 4;
    float h = (float)map->h;
    if (!(from->z < h))
        return 4;
    if (to->x < 0.0f || to->z < 0.0f)
        return 4;
    if (!(to->x < w))
        return 4;
    if (!(to->z < h))
        return 4;
    path->field_1c = world->time_10;
    int mask = g_66db74->Mask_49C070(weights);
    g_66db74->sys_1b8->Ignore_494A80(1, ids, nids, mask);
    return g_66db74->sys_1b8->Find_496480(from->x, from->z, radius, to->x, to->z, targetId, range,
        mask, (Path_496480*)path, keepBounds, a12, a7, a8, 0);
}

// 0x4A8010 — cdecl path test between two map points for unit u: 0 when off
// the map; with quick == 1 and a terrain quadtree, run 0x483F00 into a local
// point list (1 unless it fails with 2/3), optionally returning the length;
// otherwise the 0x66FA50 tile search (0x4A83B0) on the truncated points.
// WIP: only the length copy differs: the original moves list+0x18 to *len with
// fld/fstp, ours with mov (same as 48D8D0); the A83B0 arg register rotation
// follows from it. Tried: inline float/double getter (with the 4A70C0 call
// inside), raw cast, *1.0f, +0.0f, local float/double, pragma sweep.
struct PProto_4A8010 { char pad[0x34]; float radius_34; };
struct PUnit_4A8010 { char pad[8]; PProto_4A8010* proto_08; };
class PList_4A8010 {
public:
    char pad[0x18];
    float len_18;
    char pad1c[0x34 - 0x1c];
    PList_4A8010(int a1);
    ~PList_4A8010();
    void M_4A70C0();
    float Len() { M_4A70C0(); return len_18; }
};
struct PQuad_4A8010 {
    unsigned char FindPath_483F00(PList_4A8010* path, float sx, float sy, float gx, float gy,
                         float r1, float r2, int unused, int nblk, int* blk);
};
struct PQuads_4A8010 { PQuad_4A8010* Get_487370(PProto_4A8010* p); };
class PFinder_4A8010 {
public:
    unsigned char Find_4A83B0(int x0, int y0, int x1, int y1, PUnit_4A8010* u, float r, int a7,
                              float* a8, int a9, int a10, int a11, int a12);
};

WIP_FUNC(0x4A8010)
int __cdecl sub_4A8010(PUnit_4A8010* u, float x0, float y0, float x1, float y1, float r,
                       float* len, int a7, int a8, char quick)
{
    PMap_4A7720* map = World_4A7720()->map_34;
    if (x0 < 0.0f || y0 < 0.0f)
        return 0;
    float w = (float)map->w;
    if (!(x0 < w))
        return 0;
    float h = (float)map->h;
    if (!(y0 < h))
        return 0;
    if (x1 < 0.0f || y1 < 0.0f)
        return 0;
    if (!(x1 < w))
        return 0;
    if (!(y1 < h))
        return 0;
    PList_4A8010 list(-1);
    PQuad_4A8010* q = World_4A7720()->quads_74->Get_487370(u->proto_08);
    if (quick == 1 && q)
    {
        int res = q->FindPath_483F00(&list, x0, y0, x1, y1, u->proto_08->radius_34, r, 0, 0, 0);
        if (res != 1 && res != 0)
            return 0;
        if (len)
        {
            *len = list.Len();
        }
        return 1;
    }
    return ((PFinder_4A8010*)0x66fa50)->Find_4A83B0((int)x0, (int)y0, (int)x1, (int)y1, u, r, -1,
        len, a7, a8, 0, 1);
}
#endif
