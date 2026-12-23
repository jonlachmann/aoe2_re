// C_cluster_4A76D0 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"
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
extern void sub_4A7710();
MATCH_FUNC(0x4A7700)
void __cdecl sub_4A7700()
{
    atexit_5FD62D((void*)&sub_4A7710);
}

// 0x4A7710 — forward through the global object at 0x66FA50.
#include "ui/C_vt6222D4.hpp"
extern RGE_Path_Finder g_path_finder_66FA50;
MATCH_FUNC(0x4A7710)
void __cdecl sub_4A7710()
{
    g_path_finder_66FA50.SetVt_4A8310();
}

// 0x4A7720 — cdecl path request through the obstruction map's path finder
// (g_object_manager_66db74+0x1B8): 0 when the target object is already within range of
// `from` (clearing the path), 4 on bad arguments or off-map points; else
// stamps the world time into the path, sets the ignore list for the terrain
// mask of `weights` and returns Find_496480's verdict. Points use +0/+8 as
// the planar pair. Matched once the world came through an inline accessor.
#include "sim/C_vt627094.hpp"   // folded: PUnit_4A7720
#include "ui/C_vt6213C0.hpp"   // folded: PMap_4A7720
struct PQuads_4A8010;
#include "engine-late/C_vt62D238.hpp"   // folded: DmWorld, PWorld_4A7720, S481AA0World, S574CA0World, World52F510, World5677B0, World569DD0, World_9710, T580BF0World, World_55CD10
#include "sim/C_vt62C1E0.hpp"   // folded: G402EC0, PGame_4A7720, C_tpnl_inv_App, T5AB8B0Game, TApp6299, G403490, O5AADG, T498700App
static inline RGE_Game_World* World_4A7720() { return g_game_6645c4->world_41C; }
#include "ui/C_cluster_49B030.hpp"   // folded: S483D70Vis, T49B660, PObs_4A7720
struct PList_4A7720 { char pad[PAD(0xc, 20)]; int count; char pad10[PAD(0xc, 20)]; int field_1c; };

MATCH_FUNC(0x4A7720)
int __cdecl sub_4A7720(Vector3* from, Vector3* to, float radius, float range, PTRINT targetId,
                       int* ids, int nids, PTRINT a7, int a8, PList_4A7720* path, float* weights,
                       char keepBounds, int a12)
{
    RGE_Static_Object* t;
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
    RGE_Game_World* world = g_game_6645c4->world_41C;
    RGE_Map* map = world->map_34;
    if (!map)
        return 4;
    if (from->x < 0.0f || from->z < 0.0f)
        return 4;
    float w = (float)map->width;
    if (!(from->x < w))
        return 4;
    float h = (float)map->height;
    if (!(from->z < h))
        return 4;
    if (to->x < 0.0f || to->z < 0.0f)
        return 4;
    if (!(to->x < w))
        return 4;
    if (!(to->z < h))
        return 4;
    path->field_1c = world->world_time_10;
    int mask = g_object_manager_66db74->Mask_49C070(weights);
    ((Path_496480_Sys*)g_object_manager_66db74->helper_1B8)->Ignore_494A80(1, ids, nids, mask);
    return ((Path_496480_Sys*)g_object_manager_66db74->helper_1B8)->Find_496480(from->x, from->z, radius, to->x, to->z, targetId, range,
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
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
class PPath_4A7900 {
public:
    char pad[PAD(0xc, 20)];
    int count_0c;
    char pad10[PAD(0x18 - 0x10, 16)];
    float len_18;
    char pad1c[PAD(0x34 - 0x1c, 28)];
    PPath_4A7900(int a1);
    ~PPath_4A7900();
    void ComputeLength_4A70C0();
};
static inline float LenP4A7900(PPath_4A7900* p) { return p->len_18; }
struct PQuad_4A7900 {
    unsigned char FindPath_483F00(PPath_4A7900* path, float sx, float sy, float gx, float gy,
                         float r1, float r2, PTRINT unused, int nblk, int* blk);
};
struct PQuads_4A7900 { PQuad_4A7900* GetQuadtree_487370(RGE_Master_Static_Object* p); };
class PFinder_4A7900 {
public:
    unsigned char Find_4A83B0(int x0, int y0, int x1, int y1, RGE_Static_Object* u, float r, PTRINT a7,
                              float* a8, int a9, int a10, PTRINT a11, int a12);
};
extern int g_path_pair_ids_66F640[2];
extern "C" double __cdecl sqrt(double);
MATCH_FUNC(0x4A7900)
int __cdecl sub_4A7900(RGE_Static_Object* u, PTRINT id, Vector3 from, Vector3 to, float range,
                       float* len, int a7, int a8, char quick, int a9, char keepBounds)
{
    RGE_Map* map = World_4A7720()->map_34;
    if (from.x < 0.0f || from.z < 0.0)
        return 0;
    float w = (float)map->width;
    if (!(from.x < w))
        return 0;
    float h = (float)map->height;
    if (!(from.z < h))
        return 0;
    if (to.x < 0.0f || to.z < 0.0)
        return 0;
    if (!(to.x < w))
        return 0;
    if (!(to.z < h))
        return 0;
    float dz, dx, d;
    RGE_Static_Object* t = 0;
    if (id != -1)
        t = World_4A7720()->GetObject_5EA420(id);
    PPath_4A7900 pts(-1);
    int big = 0;
    if (t && (t->master_08->id_10 == 0x2d || t->master_08->cls_16 == 0x21))
        big = 1;
    PQuad_4A7900* q = ((PQuads_4A7900*)World_4A7720()->obj_74)->GetQuadtree_487370(u->master_08);
    if (quick == 1 && q)
    {
        float r = 0.0f;
        if (t)
            r = t->master_08->radius_x_34;
        int res;
        if (big == 1)
            res = q->FindPath_483F00(&pts, from.x, from.z, to.x, to.z,
                                     r + u->master_08->radius_x_34, range + 3.0f, 0, 0, 0);
        else
            res = q->FindPath_483F00(&pts, from.x, from.z, to.x, to.z,
                                     r + u->master_08->radius_x_34, range, 0, 0, 0);
        if (res != 1 && res != 0)
            goto fail;
    }
    dz = to.z - from.z;
    dx = to.x - from.x;
    if ((float)sqrt(dx * dx + dz * dz) <= 10.0f)
    {
        pts.count_0c = 0;
        g_path_pair_ids_66F640[0] = u->id_04;
        int n = 1;
        if (id != -1)
        {
            g_path_pair_ids_66F640[1] = id;
            n = 2;
        }
        int res = sub_4A7720(&from, &to, u->master_08->radius_x_34, range, id, g_path_pair_ids_66F640, n, 0, 0,
                             (PList_4A7720*)&pts,
                             ((float**)u->owner_0c->world_8c->tbl_60)[u->master_08->terrain_table_6E], keepBounds,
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
    return ((PFinder_4A7900*)&g_path_finder_66FA50)->Find_4A83B0((int)from.x, (int)from.z, (int)to.x, (int)to.z,
        u, range, id, len, a7, a8, 0, a9);
}

// 0x4A7CC0 — cdecl reachability test from (x0,y0) to (x1,y1) for unit u
// toward target t: 0 when either point is off the map; a class-0x21 target
// zeroes the range. With a terrain quadtree for u's proto, run 0x483F00 into
// `path` (or a local point list), optionally returning the length; 1 unless
// it fails with 2/3. Otherwise the 0x66FA50 tile search (0x4A83B0).
struct PUnit_4A7CC0 { char pad[PAD(4, 8)]; int id_04; RGE_Master_Static_Object* proto_08; };
class PList_4A7CC0 {
public:
    char pad[PAD(0x18, 40)];
    float len_18;
    char pad1c[0x34 - 0x1c];
    PList_4A7CC0(int a1);
    ~PList_4A7CC0();
    void ComputeLength_4A70C0();
};
struct PQuad_4A7CC0 {
    unsigned char FindPath_483F00(PList_4A7CC0* path, float sx, float sy, float gx, float gy,
                         float r1, float r2, PTRINT unused, int nblk, int* blk);
};
struct PQuads_4A7CC0 { PQuad_4A7CC0* GetQuadtree_487370(RGE_Master_Static_Object* p); };
class PFinder_4A7CC0 {
public:
    unsigned char Find_4A83B0(int x0, int y0, int x1, int y1, PUnit_4A7CC0* u, float r, PTRINT a7,
                              float* a8, int a9, int a10, PTRINT a11, int a12);
};
// The length goes through a pointer getter: VC6 copies it with fld/fstp like
// the original (a direct `*len = p->len_18` becomes a mov pair).
static inline float LenP4A7CC0(PList_4A7CC0* p) { return p->len_18; }
MATCH_FUNC(0x4A7CC0)
int __cdecl sub_4A7CC0(PUnit_4A7CC0* u, PUnit_4A7CC0* t, float x0, float z0, float y0,
                       float x1, float z1, float y1, float range, float* len, int a11, int a12,
                       int nblk, int* blk, PList_4A7CC0* path)
{
    RGE_Map* map = World_4A7720()->map_34;
    if (x0 < 0.0f || y0 < 0.0f)
        return 0;
    float w = (float)map->width;
    if (!(x0 < w))
        return 0;
    float h = (float)map->height;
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
    if (t && t->proto_08->cls_16 == 0x21)
        range = 0.0f;
    PQuad_4A7CC0* q = ((PQuads_4A7CC0*)World_4A7720()->obj_74)->GetQuadtree_487370(u->proto_08);
    if (q)
    {
        float r = 0.0f;
        if (t)
            r = t->proto_08->radius_x_34;
        int res;
        if (path)
        {
            res = q->FindPath_483F00(path, x0, y0, x1, y1, r + u->proto_08->radius_x_34, range, 0,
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
            res = q->FindPath_483F00(&tmp, x0, y0, x1, y1, r + u->proto_08->radius_x_34, range, 0,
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
    return ((PFinder_4A7CC0*)&g_path_finder_66FA50)->Find_4A83B0((int)x0, (int)y0, (int)x1, (int)y1, u, range,
        t->id_04, len, a11, a12, 0, 0);
}

// 0x4A8010 — cdecl path test between two map points for unit u: 0 when off
// the map; with quick == 1 and a terrain quadtree, run 0x483F00 into a local
// point list (1 unless it fails with 2/3), optionally returning the length;
// otherwise the 0x66FA50 tile search (0x4A83B0) on the truncated points.
// The original copies list+0x18 to *len with fld/fstp: reading it through a
// static inline pointer getter gives that (a member/direct read gives a mov
// pair), as in 0x4A7CC0.
struct PUnit_4A8010 { char pad[PAD(8, 16)]; RGE_Master_Static_Object* proto_08; };
class PList_4A8010 {
public:
    char pad[PAD(0x18, 40)];
    float len_18;
    char pad1c[0x34 - 0x1c];
    PList_4A8010(int a1);
    ~PList_4A8010();
    void ComputeLength_4A70C0();
};
static inline float LenP4A8010(PList_4A8010* p) { return p->len_18; }
struct PQuad_4A8010 {
    unsigned char FindPath_483F00(PList_4A8010* path, float sx, float sy, float gx, float gy,
                         float r1, float r2, PTRINT unused, int nblk, int* blk);
};
struct PQuads_4A8010 { PQuad_4A8010* GetQuadtree_487370(RGE_Master_Static_Object* p); };
class PFinder_4A8010 {
public:
    unsigned char Find_4A83B0(int x0, int y0, int x1, int y1, PUnit_4A8010* u, float r, PTRINT a7,
                              float* a8, int a9, int a10, PTRINT a11, int a12);
};

MATCH_FUNC(0x4A8010)
int __cdecl sub_4A8010(PUnit_4A8010* u, float x0, float y0, float x1, float y1, float r,
                       float* len, int a7, int a8, char quick)
{
    RGE_Map* map = World_4A7720()->map_34;
    if (x0 < 0.0f || y0 < 0.0f)
        return 0;
    float w = (float)map->width;
    if (!(x0 < w))
        return 0;
    float h = (float)map->height;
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
        int res = q->FindPath_483F00(&list, x0, y0, x1, y1, u->proto_08->radius_x_34, r, 0, 0, 0);
        if (res != 1 && res != 0)
            return 0;
        if (len)
        {
            list.ComputeLength_4A70C0();
            *len = LenP4A8010(&list);
        }
        return 1;
    }
    return ((PFinder_4A8010*)&g_path_finder_66FA50)->Find_4A83B0((int)x0, (int)y0, (int)x1, (int)y1, u, r, -1,
        len, a7, a8, 0, 1);
}
