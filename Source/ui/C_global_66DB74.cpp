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
    void Scan_49CF60(float x0, float y0, float x1, float y1, int flags, int* n,
                     S48BHit** hits, int max, int p9, int p10, int p11);
};
struct S48BType { char pad[0x34]; float f34; char pad38[0x6e - 0x38]; short s6e; };
struct S48BTab { char pad[0x60]; void** tab; };
struct S48BOwn { char pad[0x8c]; S48BTab* f8c; };
struct S48BObj { int pad0; int f4; S48BType* type; S48BOwn* owner; };
struct S48BMap { char pad[8]; int w; int h; };
struct S48BWorld { char pad[0x34]; S48BMap* map; };
struct S48BApp { char pad[0x41c]; S48BWorld* world; };
extern C_global_66DB74* g_66db74;
extern S48BApp* g_6645c4;
extern int g_66e1e4;
extern int g_66e1f0[];
extern S48BHit* g_66e380[];
extern int g_66e3f4;
extern int g_66e3f8;
extern float g_61c59c;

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
    S48BMap* map = g_6645c4->world->map;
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
