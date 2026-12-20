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
#include "ui/C_vt6222D4.hpp"
MATCH_FUNC(0x4A7710)
void __cdecl sub_4A7710()
{
    ((C_vt6222D4*)&g_66FA50)->SetVt_4A8310();
}

#ifndef MATCHED_NATIVE
// 0x4A7720 — cdecl path request through the obstruction map's path finder
// (g_66db74+0x1B8): 0 when the target object is already within range of
// `from` (clearing the path), 4 on bad arguments or off-map points; else
// stamps the world time into the path, sets the ignore list for the terrain
// mask of `weights` and returns Find_496480's verdict. Points use +0/+8 as
// the planar pair. Matched once the world came through an inline accessor.
extern float g_61c584;
#include "sim/C_vt627094.hpp"   // folded: PUnit_4A7720
struct PMap_4A7720 { char pad[8]; int w; int h; };
struct PQuads_4A8010;
#include "engine-late/C_vt62D238.hpp"   // folded: DmWorld, PWorld_4A7720, S481AA0World, S574CA0World, World52F510, World5677B0, World569DD0, World_9710, T580BF0World, World_55CD10
struct PGame_4A7720 { char pad[0x41c]; C_vt62D238* world_41c; };
extern PGame_4A7720* g_6645c4;
static inline C_vt62D238* World_4A7720() { return g_6645c4->world_41c; }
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
    C_vt627094* t;
    if (targetId != -1 && (t = ((C_vt627094*)World_4A7720()->GetObject_5EA420(targetId))) != 0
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
    C_vt62D238* world = g_6645c4->world_41c;
    PMap_4A7720* map = ((PMap_4A7720*)world->map_34);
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
    path->field_1c = world->world_time_10;
    int mask = g_66db74->Mask_49C070(weights);
    g_66db74->sys_1b8->Ignore_494A80(1, ids, nids, mask);
    return g_66db74->sys_1b8->Find_496480(from->x, from->z, radius, to->x, to->z, targetId, range,
        mask, (Path_496480*)path, keepBounds, a12, a7, a8, 0);
}

// 0x4A7900 — cdecl path from `from` to `to` for unit u toward object id:
// 0 when either point is off the map. With quick == 1 and a terrain
// quadtree for u's proto, a coarse 0x483F00 pass first (range +3 for a
// type-0x2D / class-0x21 target; 0 unless it ends 0/1). Within 10 tiles try
// the fine obstruction path (0x4A7720, ignoring u and the target) and return
// 1 with the length on success. Otherwise give up when already within 1 of
// the target (or point), else return the 0x66FA50 tile search (0x4A83B0).
// The coarse failure jumps to the shared `fail` exit placed after the
// distance test, where the original keeps its destroy-and-return-0 block.
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
struct PTab_4A7900 { char pad[0x60]; float** tab_60; };
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
struct PUnit_4A7900 {
    char pad[4]; int id_04; C_vt621200* proto_08; C_vt622368* owner_0c;
    float Dist_52B460(PUnit_4A7900* o);
    float Dist_52B510(float x, float y, float z);
};
class PList_4A7900 {
public:
    char pad[0xc];
    int count_0c;
    char pad10[0x18 - 0x10];
    float len_18;
    char pad1c[0x34 - 0x1c];
    PList_4A7900(int a1);
    ~PList_4A7900();
    void ComputeLength_4A70C0();
};
static inline float LenP4A7900(PList_4A7900* p) { return p->len_18; }
struct PQuad_4A7900 {
    unsigned char FindPath_483F00(PList_4A7900* path, float sx, float sy, float gx, float gy,
                         float r1, float r2, int unused, int nblk, int* blk);
};
struct PQuads_4A7900 { PQuad_4A7900* GetQuadtree_487370(C_vt621200* p); };
class PFinder_4A7900 {
public:
    unsigned char Find_4A83B0(int x0, int y0, int x1, int y1, PUnit_4A7900* u, float r, int a7,
                              float* a8, int a9, int a10, int a11, int a12);
};
extern int g_66F640[2];
extern "C" double __cdecl sqrt(double);
MATCH_FUNC(0x4A7900)
int __cdecl sub_4A7900(PUnit_4A7900* u, int id, Pt3_496480 from, Pt3_496480 to, float range,
                       float* len, int a7, int a8, char quick, int a9, char keepBounds)
{
    PMap_4A7720* map = ((PMap_4A7720*)World_4A7720()->map_34);
    if (from.x < 0.0f || from.z < 0.0)
        return 0;
    float w = (float)map->w;
    if (!(from.x < w))
        return 0;
    float h = (float)map->h;
    if (!(from.z < h))
        return 0;
    if (to.x < 0.0f || to.z < 0.0)
        return 0;
    if (!(to.x < w))
        return 0;
    if (!(to.z < h))
        return 0;
    float dz, dx, d;
    PUnit_4A7900* t = 0;
    if (id != -1)
        t = (PUnit_4A7900*)World_4A7720()->GetObject_5EA420(id);
    PList_4A7900 pts(-1);
    int big = 0;
    if (t && (t->proto_08->id_10 == 0x2d || t->proto_08->cls_16 == 0x21))
        big = 1;
    PQuad_4A7900* q = ((PQuads_4A7900*)World_4A7720()->obj_74)->GetQuadtree_487370(u->proto_08);
    if (quick == 1 && q)
    {
        float r = 0.0f;
        if (t)
            r = t->proto_08->radius_x_34;
        int res;
        if (big == 1)
            res = q->FindPath_483F00(&pts, from.x, from.z, to.x, to.z,
                                     r + u->proto_08->radius_x_34, range + 3.0f, 0, 0, 0);
        else
            res = q->FindPath_483F00(&pts, from.x, from.z, to.x, to.z,
                                     r + u->proto_08->radius_x_34, range, 0, 0, 0);
        if (res != 1 && res != 0)
            goto fail;
    }
    dz = to.z - from.z;
    dx = to.x - from.x;
    if ((float)sqrt(dx * dx + dz * dz) <= 10.0f)
    {
        pts.count_0c = 0;
        g_66F640[0] = u->id_04;
        int n = 1;
        if (id != -1)
        {
            g_66F640[1] = id;
            n = 2;
        }
        int res = sub_4A7720(&from, &to, u->proto_08->radius_x_34, range, id, g_66F640, n, 0, 0,
                             (PList_4A7720*)&pts,
                             ((PTab_4A7900*)u->owner_0c->world_8c)->tab_60[u->proto_08->terrain_table_6E], keepBounds,
                             u->owner_0c->player_id);
        if (res == 0 || res == 1)
        {
            if (len)
            {
                pts.ComputeLength_4A70C0();
                *len = LenP4A7900(&pts);
            }
            return 1;
        }
    }
    if (t)
        d = u->Dist_52B460(t);
    else
        d = u->Dist_52B510(to.x, to.z, to.y);
    if (d < 1.0f)
    {
fail:
        return 0;
    }
    return ((PFinder_4A7900*)0x66fa50)->Find_4A83B0((int)from.x, (int)from.z, (int)to.x, (int)to.z,
        u, range, id, len, a7, a8, 0, a9);
}

// 0x4A7CC0 — cdecl reachability test from (x0,y0) to (x1,y1) for unit u
// toward target t: 0 when either point is off the map; a class-0x21 target
// zeroes the range. With a terrain quadtree for u's proto, run 0x483F00 into
// `path` (or a local point list), optionally returning the length; 1 unless
// it fails with 2/3. Otherwise the 0x66FA50 tile search (0x4A83B0).
struct PProto_4A7CC0 { char pad[0x16]; short class_16; char pad18[0x34 - 0x18]; float radius_34; };
struct PUnit_4A7CC0 { char pad[4]; int id_04; PProto_4A7CC0* proto_08; };
class PList_4A7CC0 {
public:
    char pad[0x18];
    float len_18;
    char pad1c[0x34 - 0x1c];
    PList_4A7CC0(int a1);
    ~PList_4A7CC0();
    void ComputeLength_4A70C0();
};
struct PQuad_4A7CC0 {
    unsigned char FindPath_483F00(PList_4A7CC0* path, float sx, float sy, float gx, float gy,
                         float r1, float r2, int unused, int nblk, int* blk);
};
struct PQuads_4A7CC0 { PQuad_4A7CC0* GetQuadtree_487370(PProto_4A7CC0* p); };
class PFinder_4A7CC0 {
public:
    unsigned char Find_4A83B0(int x0, int y0, int x1, int y1, PUnit_4A7CC0* u, float r, int a7,
                              float* a8, int a9, int a10, int a11, int a12);
};
// The length goes through a pointer getter: VC6 copies it with fld/fstp like
// the original (a direct `*len = p->len_18` becomes a mov pair).
static inline float LenP4A7CC0(PList_4A7CC0* p) { return p->len_18; }
MATCH_FUNC(0x4A7CC0)
int __cdecl sub_4A7CC0(PUnit_4A7CC0* u, PUnit_4A7CC0* t, float x0, float z0, float y0,
                       float x1, float z1, float y1, float range, float* len, int a11, int a12,
                       int nblk, int* blk, PList_4A7CC0* path)
{
    PMap_4A7720* map = ((PMap_4A7720*)World_4A7720()->map_34);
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
    if (!path)
        PList_4A7CC0(-1);
    if (t && t->proto_08->class_16 == 0x21)
        range = 0.0f;
    PQuad_4A7CC0* q = ((PQuads_4A7CC0*)World_4A7720()->obj_74)->GetQuadtree_487370(u->proto_08);
    if (q)
    {
        float r = 0.0f;
        if (t)
            r = t->proto_08->radius_34;
        int res;
        if (path)
        {
            res = q->FindPath_483F00(path, x0, y0, x1, y1, r + u->proto_08->radius_34, range, 0,
                                     nblk, blk);
            if (len)
            {
                path->ComputeLength_4A70C0();
                *len = LenP4A7CC0(path);
            }
        }
        else
        {
            PList_4A7CC0 tmp(-1);
            res = q->FindPath_483F00(&tmp, x0, y0, x1, y1, r + u->proto_08->radius_34, range, 0,
                                     nblk, blk);
            if (len)
            {
                tmp.ComputeLength_4A70C0();
                *len = LenP4A7CC0(&tmp);
            }
        }
        if (res == 1 || res == 0)
            return 1;
        return 0;
    }
    return ((PFinder_4A7CC0*)0x66fa50)->Find_4A83B0((int)x0, (int)y0, (int)x1, (int)y1, u, range,
        t->id_04, len, a11, a12, 0, 0);
}

// 0x4A8010 — cdecl path test between two map points for unit u: 0 when off
// the map; with quick == 1 and a terrain quadtree, run 0x483F00 into a local
// point list (1 unless it fails with 2/3), optionally returning the length;
// otherwise the 0x66FA50 tile search (0x4A83B0) on the truncated points.
// The original copies list+0x18 to *len with fld/fstp: reading it through a
// static inline pointer getter gives that (a member/direct read gives a mov
// pair), as in 0x4A7CC0.
struct PProto_4A8010 { char pad[0x34]; float radius_34; };
struct PUnit_4A8010 { char pad[8]; PProto_4A8010* proto_08; };
class PList_4A8010 {
public:
    char pad[0x18];
    float len_18;
    char pad1c[0x34 - 0x1c];
    PList_4A8010(int a1);
    ~PList_4A8010();
    void ComputeLength_4A70C0();
};
static inline float LenP4A8010(PList_4A8010* p) { return p->len_18; }
struct PQuad_4A8010 {
    unsigned char FindPath_483F00(PList_4A8010* path, float sx, float sy, float gx, float gy,
                         float r1, float r2, int unused, int nblk, int* blk);
};
struct PQuads_4A8010 { PQuad_4A8010* GetQuadtree_487370(PProto_4A8010* p); };
class PFinder_4A8010 {
public:
    unsigned char Find_4A83B0(int x0, int y0, int x1, int y1, PUnit_4A8010* u, float r, int a7,
                              float* a8, int a9, int a10, int a11, int a12);
};

MATCH_FUNC(0x4A8010)
int __cdecl sub_4A8010(PUnit_4A8010* u, float x0, float y0, float x1, float y1, float r,
                       float* len, int a7, int a8, char quick)
{
    PMap_4A7720* map = ((PMap_4A7720*)World_4A7720()->map_34);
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
    PQuad_4A8010* q = ((PQuads_4A8010*)World_4A7720()->obj_74)->GetQuadtree_487370(u->proto_08);
    if (quick == 1 && q)
    {
        int res = q->FindPath_483F00(&list, x0, y0, x1, y1, u->proto_08->radius_34, r, 0, 0, 0);
        if (res != 1 && res != 0)
            return 0;
        if (len)
        {
            list.ComputeLength_4A70C0();
            *len = LenP4A8010(&list);
        }
        return 1;
    }
    return ((PFinder_4A8010*)0x66fa50)->Find_4A83B0((int)x0, (int)y0, (int)x1, (int)y1, u, r, -1,
        len, a7, a8, 0, 1);
}
#endif
