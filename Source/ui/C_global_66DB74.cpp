// C_global_66DB74 — the obstruction/line-of-sight map held in the global
// 0x66DB74 (every call site passes it as `this`). This TU carries the free
// cdecl helper 0x48BAF0 that drives it; the map's own methods are declared
// here as externs only.
#include "Function.hpp"
struct S48BHit;
class C_global_66DB74 {
public:
    int Color_49C070(void* p);
    void Line_49BF00(float x0, float y0, float x1, float y1, int color);
    void Reset_49BCC0();
    void Set_49C270(unsigned char a, int* b, int c);
    void Set_49C2C0(int* a, int* b, int c);
    void Set_49C2F0(unsigned char on, float v);
    char Blocked_49C310(float x0, float y0, float x1, float y1, unsigned int flags,
                        int filter, int* ids, int nids);
    void Scan_49CF60(float x0, float y0, float x1, float y1, int flags, int* n,
                     S48BHit** hits, int max, int p9, int p10, int p11);
};
#include "ui/C_vt621200.hpp"   // folded: S48BType
struct S48BTab { char pad[0x60]; void** tab; };
struct S48BOwn { char pad[0x8c]; S48BTab* f8c; };
struct S48BObj { int pad0; int f4; RGE_Master_Static_Object* type; S48BOwn* owner; };
#include "ui/C_vt6213C0.hpp"   // folded: S48BMap
#include "engine-late/C_vt62D238.hpp"   // folded: S48BWorld
extern C_global_66DB74* g_object_manager_66db74;
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
extern int g_66e1e4;
extern int g_66e1f0[];
extern S48BHit* g_66e380[];
extern int g_66e3f4;
extern int g_66e3f8;
extern float g_61c59c;

// 0x48BAC0/0x48BAD0 — this TU's static initializer: the (0, 1, 0) float
// triple at 0x66E3E8 next to the scan globals.
extern int g_66e3e8;
extern int g_66e3ec;
extern int g_66e3f0;
void sub_48BAD0();

// 0x48BAC0 — tail-call forwarder to the three-global init.
MATCH_FUNC(0x48BAC0)
void sub_48BAC0()
{
    sub_48BAD0();
}

MATCH_FUNC(0x48BAD0)
void Init_48BAD0()
{
    *(volatile float*)&g_66e3e8 = 0.0f;
    *(volatile float*)&g_66e3ec = 1.0f;
    *(volatile float*)&g_66e3f0 = 0.0f;
}

// 0x48BAF0 — scan the map along p0->p1 for obj: reset the 25-slot hit list,
// select either the caller's id list or obj's own id, set the radius from
// scale * type+0x34, clamp both endpoints (x/+0, y/+8) to [0, size - eps),
// optionally draw the line in the owner's colour, run the scan into
// g_66e380/g_66e3f4, and clear the radius again. Clamps are written as
// `size <= v ? size - eps : v` (the other order inverts the branches).
MATCH_FUNC(0x48BAF0)
void Scan_48BAF0(S48BObj* obj, float* p0, float* p1, int* list, int count, char draw, float scale)
{
    if (!obj)
        return;
    g_66e3f4 = 0;
    g_66e3f8 = 0;
    g_object_manager_66db74->Set_49C2C0(g_66e1f0, &g_66e3f8, 0x19);
    if (list && count > 0) {
        g_object_manager_66db74->Set_49C270(1, list, count);
    } else {
        g_66e1e4 = obj->f4;
        g_object_manager_66db74->Set_49C270(1, &g_66e1e4, 1);
    }
    g_object_manager_66db74->Set_49C2F0(1, scale * obj->type->radius_x_34);
    RGE_Map* map = g_game_6645c4->world_41C->map_34;
    float x0, y0, x1, y1;
    if (p0[0] < 0.0f)
        x0 = 0.0f;
    else if (map->width <= p0[0])
        x0 = map->width - g_61c59c;
    else
        x0 = p0[0];
    if (p0[2] < 0.0f)
        y0 = 0.0f;
    else if (map->height <= p0[2])
        y0 = map->height - g_61c59c;
    else
        y0 = p0[2];
    if (p1[0] < 0.0f)
        x1 = 0.0f;
    else if (map->width <= p1[0])
        x1 = map->width - g_61c59c;
    else
        x1 = p1[0];
    if (p1[2] < 0.0f)
        y1 = 0.0f;
    else if (map->height <= p1[2])
        y1 = map->height - g_61c59c;
    else
        y1 = p1[2];
    int color = g_object_manager_66db74->Color_49C070(obj->owner->f8c->tab[obj->type->terrain_table_6E]);
    if (draw == 1)
        g_object_manager_66db74->Line_49BF00(x0, y0, x1, y1, color);
    g_object_manager_66db74->Scan_49CF60(x0, y0, x1, y1, 0x10, &g_66e3f4, g_66e380, 0x19, -2, 0, 0);
    g_object_manager_66db74->Set_49C2F0(0, 0);
    if (draw == 1)
        g_object_manager_66db74->Reset_49BCC0();
}

extern int g_66e3fc;
MATCH_FUNC(0x48BD10)
void Clear_48BD10()
{
    g_66e3fc = 0;
}

// 0x48BD20 — append the unit id (+0x04) to the 128-entry exclusion list
// 0x66DFE4 (count 0x66E3FC); a type-0x50 unit also appends its four
// +0x1C8 slot occupants. 0 when the list is (or becomes) full.
struct S48BD20Unit {
    char pad_00[4];
    int id_4;                     // +0x04
    char pad_08[0x4e - 8];
    unsigned char type_4e;        // +0x4E
    char pad_4f[0x1c8 - 0x4f];
    S48BD20Unit* slots_1c8[4];    // +0x1C8
};
extern int g_66dfe4[128];
MATCH_FUNC(0x48BD20)
unsigned char __cdecl AddExclude_48BD20(S48BD20Unit* u)
{
    if (g_66e3fc >= 0x80 || !u)
        return 0;
    g_66dfe4[g_66e3fc++] = u->id_4;
    if (u->type_4e != 0x50)
        return 1;
    for (int i = 0; i < 4; i++) {
        S48BD20Unit* c = u->slots_1c8[i];
        if (c) {
            g_66dfe4[g_66e3fc++] = c->id_4;
            if (g_66e3fc >= 0x80)
                return 0;
        }
    }
    return 1;
}

// 0x48BD90 — string-pull obj's path: for each middle point i draw and test
// the segment (i-1) -> (i+1) against the obstruction map (obj's own id
// skipped, radius type+0x34); a clear segment drops point i (0x4A7060), a
// blocked one advances i.
#include "app/C_vt61CE24.hpp"   // folded: C_cluster_483790_Pt, P3_9710, Pt3_496480, S413Pt, S48BPt, S4A68C0Vec, TPt48DCD0, Vec532CD0, P43E7F0, T577F10Vec, T582250Pt, Three46, V3_531BF0
class S48BPath {
public:
    char pad_00[0xc];
    int count_0c;                 // +0x0C
    Vector3 GetAt_4A6EE0(int i);
    void RemoveAt_4A7060(int i);
};
extern int g_66dfdc;
MATCH_FUNC(0x48BD90)
void Smooth_48BD90(S48BObj* obj, S48BPath* path)
{
    if (!obj || !path || path->count_0c <= 2)
        return;
    g_66dfdc = obj->f4;
    g_object_manager_66db74->Set_49C270(1, &g_66dfdc, 1);
    g_object_manager_66db74->Set_49C2F0(1, obj->type->radius_x_34);
    int color = g_object_manager_66db74->Color_49C070(obj->owner->f8c->tab[obj->type->terrain_table_6E]);
    int i = 1;
    while (i + 1 < path->count_0c) {
        g_object_manager_66db74->Line_49BF00(path->GetAt_4A6EE0(i - 1).x, path->GetAt_4A6EE0(i - 1).z,
                              path->GetAt_4A6EE0(i + 1).x, path->GetAt_4A6EE0(i + 1).z, color);
        if (g_object_manager_66db74->Blocked_49C310(path->GetAt_4A6EE0(i - 1).x, path->GetAt_4A6EE0(i - 1).z,
                                     path->GetAt_4A6EE0(i + 1).x, path->GetAt_4A6EE0(i + 1).z,
                                     0x40, -2, 0, 0) == 1)
            i++;
        else
            path->RemoveAt_4A7060(i);
    }
    g_object_manager_66db74->Set_49C2F0(0, 0);
    g_object_manager_66db74->Reset_49BCC0();
}
