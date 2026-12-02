#include "C_vt627094.hpp"

extern int __cdecl rand_5FCA45();
extern void __cdecl srand_5FCA3B(unsigned seed);

class T627094Grid {
public:
    void Remove_482760(T627094Tile* t, C_vt627094* o);
    void Add_482860(T627094Tile* t, C_vt627094* o);
};
struct T627094World { char pad_00[0x34]; T627094Grid* field_34; };
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
class T49B660 { public: void M_49B660(C_vt627094* o); };
extern T49B660* g_66db74;

extern int g_7407a8;
extern int g_7407a0;
extern char g_772214;
extern char g_772215;
extern int g_772218;
extern char g_664544;


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td526980 {
public:
    void Other_526980();
};
class Sd526900 {
public:
    Sd526900* D_526900(int flags);
};
MATCH_FUNC(0x526900)
Sd526900* Sd526900::D_526900(int flags)
{
    ((Td526980*)this)->Other_526980();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x526E10 — init: bind unit/owner, reset draw state, take a fresh object id,
// pick a random starting frame and place at (x, y, z).
MATCH_FUNC(0x526E10)
int C_vt627094::Init_526E10(T627094Unit* u, T627094Owner* o, float x, float y, float z)
{
    field_4e = 10;
    field_0c = o;
    field_08 = u;
    field_1c = 0;
    field_20 = 0;
    field_24 = 0;
    field_30 = u->field_2a;
    field_49 = field_30 > 0.0f;
    field_4a = u->field_04 == 0x19;
    field_35 = 0;
    field_38 = -999.0f;
    field_3c = -999.0f;
    field_40 = 0;
    field_28 = 0;
    field_2a = 0;
    field_2c = 0;
    field_2e = 0;
    field_36 = 0;
    field_37 = 0;
    field_4F = 0;
    field_48 = 2;
    field_34 = 0;
    field_4b = 0;
    field_68 = 0;
    M_527560();
    M_5275B0();
    if (field_08->field_b0)
        field_04 = field_0c->field_8c->NewId_5EA4D0();
    else
        field_04 = field_0c->field_8c->NewId_5EA470();
    field_18 = 0;
    field_38 = x;
    field_3c = y;
    field_40 = z;
    V40(field_08->field_18);
    field_14 = 0;
    if (field_10 && (field_10->field_70 & 4) && field_10->field_60 > 0) {
        field_35 = rand_5FCA45() * field_10->field_60 / 32767;
        if (field_35 >= field_10->field_60)
            field_35 = field_10->field_60 - 1;
    }
    SetLocation(x, y, z);
    field_58 = field_0c->V110(this, field_49, field_4a);
    if (!g_664544 && field_08->field_44 && field_0c->field_9c == field_0c->field_8c->field_94)
        field_08->field_44->Play_51FF10(1, 0, 0, -1, -1);
    Set_52C120();
    return 1;
}

// 0x527560 — take the last unflagged attribute slot of the unit type as the
// carried attribute (id +0x4C, amount +0x44).
MATCH_FUNC(0x527560)
void C_vt627094::M_527560()
{
    field_4c = -1;
    field_44 = 0;
    for (int i = 0; i < 3; i++) {
        if (field_08->field_90[i] == 0 && field_08->field_72[i] != -1) {
            field_4c = field_08->field_72[i];
            field_44 = field_08->field_78[i];
        }
    }
}

// 0x5275B0 — hand the unit type's flagged (1/2) attribute slots to the owner
// (slot +0x78).
MATCH_FUNC(0x5275B0)
void C_vt627094::M_5275B0()
{
    for (int i = 0; i < 3; i++) {
        unsigned char f = field_08->field_90[i];
        if (f >= 1 && f <= 2) {
            if (field_08->field_72[i] >= 0)
                field_0c->V78(field_08->field_72[i], field_08->field_78[i], 0);
        }
    }
}

// 0x5276E0 — draw: set the selection/player-colour globals, draw the sprite
// (field_18) or the static graphic (field_10) at the screen offsets.
MATCH_FUNC(0x5276E0)
void C_vt627094::Draw_5276E0(int area, short x, short y, int d)
{
    g_7407a8 = field_04;
    if (field_08->field_a0 & 1) {
        g_772214 = 1;
        g_772218 = field_0c->field_158->field_10;
    }
    if ((field_08->field_a0 & 4) && field_48 < 2) {
        g_772214 = 1;
        g_772218 = field_0c->field_158->field_10;
    }
    if (field_08->field_a0 & 2)
        g_772215 = 1;
    if (field_4e == 0x19) {
        if (field_c0 & (1 << field_0c->field_8c->field_94))
            goto done;
        if (field_a8)
            g_7407a8 = field_a8->field_04;
        else
            g_7407a8 = -1;
    }
    if (field_1c && field_48 < 7) {
        if (field_36 || g_6645c4->field_70 == 3 ||
            ((field_08->field_b4 & 1) == 1 && g_6645c4->field_1D8 == 7))
            M_527AE0(area, x, y);
        g_7407a0 = field_2e + y;
        if (field_18)
            field_18->Draw(field_35, field_28 + x, field_2a + y, field_2c + x, field_2e + y, d, area);
        else if (field_10)
            field_10->Draw_525D20(field_35, 0, field_28 + x, field_2a + y, field_2c + x, field_2e + y, d, area, 0);
    }
done:
    g_7407a8 = -1;
    g_772214 = 0;
    g_772215 = 0;
}

// 0x529640 — action update tick (vtable slot +0x24): replay pending owner
// notifications, else advance the state machine in field_48.
MATCH_FUNC(0x529640)
char C_vt627094::Update_529640()
{
    char result = 0;
    if (field_4b) {
        field_4b = 0;
        field_49 = 1;
        field_0c->V114(this, 0, field_4a, field_58);
        field_58 = field_0c->V110(this, 1, field_4a);
        return 0;
    }
    if (field_20 == 0) {
        switch (field_48) {
        case 2:
            V28();
        case 0:
            if (field_30 < 1.0f) {
                SetState(3);
                V40(field_08->field_20);
                if (field_18 == 0 && field_10 && (field_10->field_70 & 4) && field_10->field_60 > 0) {
                    field_35 = rand_5FCA45() * field_10->field_60 / 32767;
                    if (field_35 >= field_10->field_60)
                        field_35 = field_10->field_60 - 1;
                }
                if (field_08->field_48) {
                    int seed = rand_5FCA45();
                    if (field_0c->field_9c == field_0c->field_8c->field_94)
                        field_08->field_48->Play_51FF10(1, 0, 0, -1, -1);
                    srand_5FCA3B(seed);
                }
            }
            break;
        case 3:
        case 5:
            if (field_4c != -1 && field_44 > 0.0f) {
                if (field_08->field_88 > 0.0f) {
                    field_44 -= field_0c->field_8c->field_a8 * field_08->field_88;
                    if (field_44 < 0.0f)
                        field_44 = 0;
                }
                break;
            }
            if (field_08->field_28) {
                SetState(6);
                V40(field_08->field_24);
            } else {
                SetState(7);
                VC4();
            }
            break;
        case 7:
            SetState(8);
            break;
        case 8:
            result = field_08->field_b0 ? 2 : 1;
            break;
        }
    } else {
        C_vt627094* a = field_20;
        if (a->field_48 > 2)
            SetState(a->field_48);
    }
    return result;
}

// 0x529870 — hit-point change: pick the damage graphic for the new damage
// percent and swap overlays (field_18) or the base graphic accordingly.
MATCH_FUNC(0x529870)
void C_vt627094::UpdateDamage_529870()
{
    int newIdx = -1;
    int oldIdx = -1;
    if (field_08->field_2a <= 0 || field_08->field_9b == 0)
        return;
    unsigned char pct = 100 - (unsigned char)(field_30 * 100.0f / field_08->field_2a);
    if (pct != field_34) {
        if (pct < 100) {
                for (unsigned char i = 0; i < field_08->field_9b; i++) {
                    if (field_08->field_9c[i].field_04 < pct)
                        newIdx = i;
                    if (field_08->field_9c[i].field_04 < field_34)
                        oldIdx = i;
                }
                if (newIdx != oldIdx) {
                    if (newIdx > -1) {
                        int g = field_08->field_9c[newIdx].field_00;
                        if (g) {
                            switch (field_08->field_9c[newIdx].field_05) {
                            case 2:
                                V40(g);
                                break;
                            case 1:
                                if (field_18) {
                                    short sx, sy;
                                    float ax = rand_5FCA45() * field_08->field_34 * (2.0f / 32767.0f) - field_08->field_34
                                        + (field_38 - (short)field_38);
                                    float ay = rand_5FCA45() * field_08->field_38 * (2.0f / 32767.0f) - field_08->field_38
                                        + (field_3c - (short)field_3c);
                                    field_0c->field_8c->field_34->M_482270(&sx, &sy, ax, ay, field_40, 0, 0);
                                    field_18->M_41A760(field_08->field_9c[newIdx].field_00, 0x5a, sx, sy, 0);
                                }
                                break;
                            case 0:
                                if (field_18)
                                    field_18->M_41A760(g, 0x5a, 0, 0, 0);
                                break;
                            }
                        }
                    }
                    if (oldIdx > -1) {
                        T627094Unit* w = field_08;
                        int g = w->field_9c[oldIdx].field_00;
                        if (g) {
                            switch (w->field_9c[oldIdx].field_05) {
                            case 2:
                                if (newIdx < 0 || w->field_9c[newIdx].field_05 != 2)
                                    V40(w->field_18);
                                break;
                            case 0:
                            case 1:
                                if (field_18)
                                    field_18->Other_41A820(g);
                                break;
                            }
                        }
                    }
                }
            }
            field_34 = pct;
    }
}

// 0x529E50 — move to (x, y, z): clamp to the map, relink into the tile's
// object list when the tile changes, derive the terrain height from the tile
// shape (field_04) and elevation, and refresh the screen offsets.
MATCH_FUNC(0x529E50)
float C_vt627094::SetLocation_529E50(float x, float y, float z)
{
    float dz = 0.0f;
    T627094Map* map = field_0c->field_8c->field_34;
    if (field_20)
        return 0.0f;
    if (x < 0.0f)
        x = 0;
    if (!(x < map->field_8e98))
        x = map->field_8e98 - 0.001f;
    if (y < 0.0f)
        y = 0;
    if (!(y < map->field_8e9c))
        y = map->field_8e9c - 0.001f;
    int ix = (int)x;
    int iy = (int)y;
    float fx = x - ix;
    float fy = y - iy;
    if (ix >= map->field_08)
        ix = map->field_08 - 1;
    if (ix < 0)
        ix = 0;
    if (iy >= map->field_0c)
        iy = map->field_0c - 1;
    if (iy < 0)
        iy = 0;
    T627094Tile* tile = &map->field_8e8c[iy][ix];
    if (tile != field_1c) {
        if (field_1c)
            ((T627094World*)g_6645c4->field_41c)->field_34->Remove_482760(field_1c, this);
        ((T627094World*)g_6645c4->field_41c)->field_34->Add_482860(tile, this);
        if (field_1c)
            VF4(field_0c, 0, -1, 0);
        field_38 = x;
        field_3c = y;
        field_40 = z;
        field_1c = tile;
        if (field_48 == 2)
            VF0(field_0c, 0, -1, 0);
    } else {
        field_38 = x;
        field_3c = y;
        field_40 = z;
    }
    if (field_08->field_3c > 0.0f)
        g_66db74->M_49B660(this);
    float v = 0;
    switch (tile->field_04) {
    case 0:
        dz = 0;
        break;
    case 1:
        if (fy + fx < 1.0f) dz = fy; else dz = 1.0f - fx;
        break;
    case 2:
        if (fy + fx < 1.0f) dz = fx; else dz = 1.0f - fy;
        v = 1.0f;
        break;
    case 3:
        if (fx > fy) dz = 1.0f - fx; else dz = 1.0f - fy;
        break;
    case 4:
        if (fx > fy) dz = fy; else dz = fx;
        break;
    case 5:
        dz = 1.0f - fx;
        break;
    case 6:
        dz = 1.0f - fy;
        v = 1.0f;
        break;
    case 7:
        dz = fy;
        break;
    case 8:
        dz = fx;
        v = 1.0f;
        break;
    case 9:
        dz = fx - fy;
        if (dz < 0.0f) dz = -dz; else dz = 0;
        break;
    case 10:
        dz = fx - fy;
        if (!(dz > 0.0f)) dz = 0;
        v = 1.0f;
        break;
    case 11:
        dz = fy + fx;
        if (dz < 1.0f) dz = 1.0f - dz; else dz = 0;
        break;
    case 12:
        dz = fy + fx;
        if (dz > 1.0f) dz = dz - 1.0f; else dz = 0;
        break;
    case 13:
        if (fy + fx < 1.0f) dz = 1.0f - fx; else dz = fy;
        break;
    case 14:
        if (fy + fx < 1.0f) dz = 1.0f - fy; else dz = fx;
        v = 1.0f;
        break;
    case 15:
        if (fx > fy) dz = fx; else dz = fy;
        v = 1.0f;
        break;
    case 16:
        if (fx > fy) dz = 1.0f - fy; else dz = 1.0f - fx;
        v = 1.0f;
        break;
    }
    z = field_1c->field_06 + dz;
    V3C(z);
    float a = v + fy + 1.0f - fx;
    field_28 = (short)((fy + fx) * map->field_8eb4);
    field_2a = (short)((a - field_40) * map->field_8eb2);
    field_2c = field_28;
    field_2e = (short)((a - z) * map->field_8eb2);
    return z;
}

// 0x52AFE0 — reveal the map around this object for owner o: a circle of
// radius r (default: the unit's line of sight) or, in area mode, the
// footprint rectangle.
MATCH_FUNC(0x52AFE0)
int C_vt627094::Explore_52AFE0(T627094Owner* o, char area, int r, int d)
{
    if (o) {
        T627094Unit* u = field_08;
        if (u->field_10 == 0x70)
            area = 0;
        if (r == -1)
            r = (int)u->field_2c;
        if (r > 0) {
            T627094Vis* vis = o->field_88;
            int me = o->field_9c == o->field_8c->field_94;
            if (!area)
                return vis->Explore_5DDD40((int)field_38, (int)field_3c, r, d, me, field_04, field_80);
            if (u->field_34 > 0.0f && u->field_38 > 0.0f) {
                int x0 = (int)(field_38 - u->field_34);
                int y0 = (int)(field_3c - u->field_38);
                int x1 = (int)(u->field_34 + field_38 - 0.01f);
                int y1 = (int)(u->field_38 + field_3c - 0.01f);
                return vis->ExploreRect_5DE120(x0, y0, x1, y1, me, field_04, field_80);
            }
        }
    }
    return 0;
}

// 0x52B110 — the inverse of 0x52AFE0: drop this object's visibility.
// WIP: only o/vis swap registers (original o=ebx, vis=ebp); 20 variants tried.
// Batch 12 also tried (no change): the exact 0x52AFE0 shape (x0..y1 temps,
// early return), int return with `return vis->...` (callees int), locals
// declared at top, an o copy, me via if. Note 0x52AFE0 itself uses o=ebp.
WIP_FUNC(0x52B110)
void C_vt627094::Unexplore_52B110(T627094Owner* o, char area, int r, int d)
{
    if (o) {
        T627094Unit* u = field_08;
        if (u->field_10 == 0x70)
            area = 0;
        if (r == -1)
            r = (int)u->field_2c;
        if (r > 0) {
            T627094Vis* vis = o->field_88;
            int me = o->field_9c == o->field_8c->field_94;
            if (!area)
                vis->Unexplore_5DE000((int)field_38, (int)field_3c, r, d, me, field_04, field_80);
            else if (u->field_34 > 0.0f && u->field_38 > 0.0f)
                vis->UnexploreRect_5DE320((int)(field_38 - u->field_34), (int)(field_3c - u->field_38),
                    (int)(u->field_34 + field_38 - 0.01f), (int)(u->field_38 + field_3c - 0.01f), me, field_04, field_80);
        }
    }
}

MATCH_FUNC(0x52B400)
void C_vt627094::M_52B400(int a, int b, int c)
{
    (void)a; (void)b; (void)c;
    if (field_4F < 0xfa)
        field_4F++;
    Other_52C190(0);
}
