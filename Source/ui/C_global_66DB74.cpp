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
struct S48BType { char pad[0x34]; float f34; char pad38[0x6e - 0x38]; short s6e; };
struct S48BTab { char pad[0x60]; void** tab; };
struct S48BOwn { char pad[0x8c]; S48BTab* f8c; };
struct S48BObj { int pad0; int f4; S48BType* type; S48BOwn* owner; };
struct S48BMap { char pad[8]; int w; int h; };
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
extern C_global_66DB74* g_66db74;
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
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
    g_66db74->Set_49C2C0(g_66e1f0, &g_66e3f8, 0x19);
    if (list && count > 0) {
        g_66db74->Set_49C270(1, list, count);
    } else {
        g_66e1e4 = obj->f4;
        g_66db74->Set_49C270(1, &g_66e1e4, 1);
    }
    g_66db74->Set_49C2F0(1, scale * obj->type->f34);
    S48BMap* map = ((S48BMap*)g_6645c4->world_41C->map_34);
    float x0, y0, x1, y1;
    if (p0[0] < 0.0f)
        x0 = 0.0f;
    else if (map->w <= p0[0])
        x0 = map->w - g_61c59c;
    else
        x0 = p0[0];
    if (p0[2] < 0.0f)
        y0 = 0.0f;
    else if (map->h <= p0[2])
        y0 = map->h - g_61c59c;
    else
        y0 = p0[2];
    if (p1[0] < 0.0f)
        x1 = 0.0f;
    else if (map->w <= p1[0])
        x1 = map->w - g_61c59c;
    else
        x1 = p1[0];
    if (p1[2] < 0.0f)
        y1 = 0.0f;
    else if (map->h <= p1[2])
        y1 = map->h - g_61c59c;
    else
        y1 = p1[2];
    int color = g_66db74->Color_49C070(obj->owner->f8c->tab[obj->type->s6e]);
    if (draw == 1)
        g_66db74->Line_49BF00(x0, y0, x1, y1, color);
    g_66db74->Scan_49CF60(x0, y0, x1, y1, 0x10, &g_66e3f4, g_66e380, 0x19, -2, 0, 0);
    g_66db74->Set_49C2F0(0, 0);
    if (draw == 1)
        g_66db74->Reset_49BCC0();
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
struct S48BPt { float x, y, z; };
class S48BPath {
public:
    char pad_00[0xc];
    int count_0c;                 // +0x0C
    S48BPt GetAt_4A6EE0(int i);
    void RemoveAt_4A7060(int i);
};
extern int g_66dfdc;
MATCH_FUNC(0x48BD90)
void Smooth_48BD90(S48BObj* obj, S48BPath* path)
{
    if (!obj || !path || path->count_0c <= 2)
        return;
    g_66dfdc = obj->f4;
    g_66db74->Set_49C270(1, &g_66dfdc, 1);
    g_66db74->Set_49C2F0(1, obj->type->f34);
    int color = g_66db74->Color_49C070(obj->owner->f8c->tab[obj->type->s6e]);
    int i = 1;
    while (i + 1 < path->count_0c) {
        g_66db74->Line_49BF00(path->GetAt_4A6EE0(i - 1).x, path->GetAt_4A6EE0(i - 1).z,
                              path->GetAt_4A6EE0(i + 1).x, path->GetAt_4A6EE0(i + 1).z, color);
        if (g_66db74->Blocked_49C310(path->GetAt_4A6EE0(i - 1).x, path->GetAt_4A6EE0(i - 1).z,
                                     path->GetAt_4A6EE0(i + 1).x, path->GetAt_4A6EE0(i + 1).z,
                                     0x40, -2, 0, 0) == 1)
            i++;
        else
            path->RemoveAt_4A7060(i);
    }
    g_66db74->Set_49C2F0(0, 0);
    g_66db74->Reset_49BCC0();
}
