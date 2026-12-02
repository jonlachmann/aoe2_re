#include "C_vt62B198.hpp"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td598350 {
public:
    void Other_598350();
};
class Sd597A20 {
public:
    Sd597A20* D_597A20(int flags);
};
MATCH_FUNC(0x597A20)
Sd597A20* Sd597A20::D_597A20(int flags)
{
    ((Td598350*)this)->Other_598350();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x598350)
void C_vt62B198::Init_598350()
{
    *(int*)((char*)this) = 0x62b198;
    ((T475980*)this)->Init_475980();
}

#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4

// 0x598B10 — creatable-type placement check at (x, y): run the base check
// 0x47A080, then (when a10) scan the map tiles within 8 of the point for an
// overlapping object; returns 6 (blocked; *out = its id) or 9 (blocked by an
// object 0x537330 accepts for the app's current player), 0 for a type with
// no footprint, else the base result.
MATCH_FUNC(0x598B10)
char C_vt62B198::Check_598B10(SPlayer98* player, float x, float y, int* out, int a5, int a6, int a7,
                              char a8, char a9, char a10, SObj98* skip, char mode)
{
    SMap98* map = player->world_8c->map_34;
    char res = ((T47A080*)this)->Check_47A080(player, x, y, out, a5, a6, a7, a8, a9, 0, skip, 0);
    if (a10) {
        float w, h;
        if (a8) {
            w = cx_64;
            h = cy_68;
        } else {
            w = rx_34;
            h = ry_38;
        }
        if (w <= 0.0f && h <= 0.0f)
            return 0;
        short x0 = (short)(x - 8.0f);
        short y0 = (short)(y - 8.0f);
        short x1 = (short)(x + 8.0f);
        short y1 = (short)(y + 8.0f);
        if (x0 < 0)
            x0 = 0;
        if (x1 >= map->w_8)
            x1 = map->w_8 - 1;
        if (y0 < 0)
            y0 = 0;
        if (y1 >= map->h_c)
            y1 = map->h_c - 1;
        if (id_10 == 0x3b)
            rz_3c = 1.0f;
        if (a9 || rz_3c > 0.0f) {
            for (short ty = y0; ty <= y1; ty++) {
                STile98* tile = &map->rows_8e8c[ty][x0];
                for (short tx = x0; tx <= x1; tile++, tx++) {
                    for (int i = 0; i < tile->count_d; i++) {
                        SObj98* obj = tile->objs_14[i];
                        if (obj == skip)
                            continue;
                        if (obj->state_48 >= 7)
                            continue;
                        SObjType98* t = obj->type_8;
                        if (t->f53 == 1)
                            continue;
                        unsigned char kind = t->kind_4;
                        if (kind == 0x50 && t->class_16 != 0x33 && t->class_16 != 0x36 && obj->f21d)
                            continue;
                        if (mode == 1) {
                            if (kind == 0x46)
                                continue;
                        } else if (mode == 2) {
                            if (kind == 0x46 && obj->fa4 > 0.0f)
                                continue;
                        }
                        float orx = t->rx_34;
                        float ory = t->ry_38;
                        float orz = t->rz_3c;
                        if (t->id_10 == 0x3b || (orz == 0.0f && kind == 0x50 && t->id_10 != 0x32))
                            orz = 1.0f;
                        if (orx > 0.0f && ory > 0.0f && orz > 0.0f && rz_3c > 0.0f) {
                            float dx = obj->x_38 - x;
                            float dy = obj->y_3c - y;
                            if (dy < 0.0f)
                                dy = -dy;
                            if (dx < 0.0f)
                                dx = -dx;
                            if (dx < orx + w && ory + h > dy) {
                                if (out)
                                    *out = obj->id_4;
                                if (g_6645c4->field_1D8 == 7) {
                                    SObjB98* o = ((SObjList98*)g_6645c4->field_41c)->Find_5EA420(obj->id_4);
                                    int idx = g_6645c4->field_424;
                                    if (idx != -1 && o->type_8->kind_4 >= 0x46
                                        && o->M_537330(g_6645c4->M_41F840(), idx, 0) == 1)
                                        return 9;
                                }
                                return 6;
                            }
                        }
                    }
                }
            }
        }
    }
    return res;
}
