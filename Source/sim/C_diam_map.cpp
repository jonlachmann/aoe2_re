#include "C_diam_map.hpp"

MATCH_FUNC(0x5C3200)
void C_diam_map::M_5C3200()
{
    ((T443A70*)this)->Init_443A70();
}

#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
extern unsigned char g_65DD05;    // minimap palette bytes
extern unsigned char g_65DD06;
extern unsigned char g_65DD15;
extern unsigned char g_65DD16;
extern unsigned char g_65DD17;
extern unsigned char g_65DD18;
extern unsigned char g_65DD19;
#endif

MATCH_FUNC(0x5C3730)
void C_diam_map::DrawObjects_5C3730()
{
#ifndef MATCHED_NATIVE
    unsigned char colorB = 0;
    unsigned char colorA = 0;
    int tblA[8];
    int tblB[8];
    int tblC[8];
    tblA[0] = 0xf2; tblA[1] = 0x24; tblA[2] = 0xf1; tblA[3] = 0xf3;
    tblA[4] = 0x85; tblA[5] = 0xfc; tblA[6] = 0x54; tblA[7] = 0xfb;
    tblB[0] = 0x17; tblB[1] = 0x23; tblB[2] = 0x33; tblB[3] = 0x43;
    tblB[4] = 0x83; tblB[5] = 0x72; tblB[6] = 0x52; tblB[7] = 0x62;
    tblC[0] = 0x11; tblC[1] = 0x22; tblC[2] = 0x33; tblC[3] = 0x40;
    tblC[4] = 0x80; tblC[5] = 0x71; tblC[6] = 0x50; tblC[7] = 0x61;
    int colB = 0;
    int colC = 0;
    DmPlayer* player;
    unsigned long now = timeGetTime();
    if (now - blink_time_178 >= 0x14d) {
        blink_17c = (blink_17c == 0);
        blink_time_178 = now;
    }
    if (!area_20->Lock_45FD90("diam_map::draw_objects", 1))
        return;

    DmList* list = world_f8->players_4c[0]->objects_78;
    DmObj** items = list->items_04;
    int count = list->count_08;
    pass_160 = 1;
    int i;
    for (i = 0; i < count; i++) {
        DmObj* obj = items[i];
        if (obj) {
            switch (mode_170) {
            case 2:
                switch (obj->master_08->type_16) {
                case 8:
                    DrawObj_5C4880(obj, g_65DD16, g_65DD16, 1);
                    break;
                case 0x2a:
                    DrawObj_5C4880(obj, g_65DD19, g_65DD19, 1);
                    break;
                case 0x20:
                    DrawObj_5C4880(obj, g_65DD15, g_65DD15, 1);
                    break;
                case 7: case 9: case 0x3a:
                    DrawObj_5C4880(obj, g_65DD18, g_65DD18, 1);
                    break;
                case 5: case 0x1f: case 0x21:
                    DrawObj_5C4880(obj, g_65DD17, g_65DD17, 1);
                    break;
                }
                break;
            case 0:
                switch (obj->master_08->type_16) {
                case 7: case 9: case 0xa: case 0x3a:
                    DrawObj_5C4880(obj, g_65DD18, g_65DD18, 1);
                    break;
                case 5: case 0x1f: case 0x21:
                    DrawObj_5C4880(obj, g_65DD17, g_65DD17, 1);
                    break;
                case 8:
                    DrawObj_5C4880(obj, g_65DD16, g_65DD16, 1);
                    break;
                case 0x2a:
                    DrawObj_5C4880(obj, g_65DD19, g_65DD19, 1);
                    break;
                case 0x20:
                    DrawObj_5C4880(obj, g_65DD15, g_65DD15, 1);
                    break;
                default:
                    DrawObj_5C4880(obj, 0xff, 0xff, 0);
                    break;
                }
                break;
            case 1:
                continue;
                break;
            }
        }
    }

    M_5C3420();
    pass_160 = 2;
    short p;
    for (p = 1; p <= world_f8->num_players_48; p++) {
        short idx = p;
        short cur = world_f8->cur_player_94;
        if (cur == p)
            continue;
        if (world_f8->num_players_48 == p) {
            if (cur == 0)
                continue;
            player = world_f8->players_4c[cur];
            idx = cur;
        } else {
            player = world_f8->players_4c[p];
        }
        int pidx = idx;
        int r18 = player_fc->V18(pidx);
        int r1c = player_fc->V1C(pidx);
        int r20 = player_fc->V20(pidx);
        switch (mode_170) {
        case 0:
            colorA = player->color_158->color_1c;
            colorB = colorA;
            break;
        case 1:
            colorA = player->color_158->color_1c;
            colorB = colorA;
            for (int k = 0; k < 8; k++) {
                if (colorA == tblA[k]) {
                    colB = tblB[k];
                    colC = tblC[k];
                }
            }
            break;
        }

        list = player->list_80;
        items = list->items_04;
        count = list->count_08;
        for (i = 0; i < count; i++) {
            DmObj* obj = items[i];
            if (obj) {
                if (mode_170 == 2) {
                    if (obj->master_08->id_10 == 0x32)
                        DrawObj_5C4880(obj, 0x4e, 0x4e, 0);
                } else {
                    DrawObj_5C4880(obj, colorB, colorA, 0);
                }
            }
        }

        if (mode_170 == 0) {
            list = player->list_7c;
            items = list->items_04;
            count = list->count_08;
            for (i = 0; i < count; i++) {
                DmObj* obj = items[i];
                if (obj)
                    DrawObj_5C4880(obj, colorB, colorA, 0);
            }
        }

        list = player->objects_78;
        items = list->items_04;
        count = list->count_08;
        for (i = 0; i < count; i++) {
            DmObj* obj = items[i];
            if (!obj || (obj->flags_36 & 1))
                continue;
            short id = obj->master_08->id_10;
            if (id == 0x112 && player != player_fc)
                continue;
            if (mode_170 == 0) {
                DrawObj_5C4880(obj, colorB, colorA, 0);
            } else if (mode_170 == 2) {
                if (world_f8->players_4c[pidx]->team_9c == player_fc->team_9c) {
                    switch (id) {
                    case 0x80: case 0xcc:
                        if (obj->V164() && blink_17c)
                            DrawObj_5C4880(obj, player->color_158->color_1c, player->color_158->color_1c, 0);
                        break;
                    case 0x2d: case 0x54:
                        DrawObj_5C4880(obj, player->color_158->color_1c, player->color_158->color_1c, 0);
                        break;
                    }
                    switch (obj->master_08->type_16) {
                    case 2: case 4: case 0x15:
                        if (obj->V164() && blink_17c)
                            DrawObj_5C4880(obj, player->color_158->color_1c, player->color_158->color_1c, 0);
                        break;
                    }
                } else {
                    switch (id) {
                    case 0x2d: case 0x54:
                        DrawObj_5C4880(obj, player->color_158->color_1c, player->color_158->color_1c, 0);
                        break;
                    }
                }
            } else if (mode_170 == 1) {
                if (id == 0xfa || id == 0x215)
                    M_5C47E0(obj, colorB, colB, colC);
                if (world_f8->players_4c[pidx]->team_9c == player_fc->team_9c) {
                    if (obj->master_08->id_10 == 0x7d)
                        M_5C47E0(obj, colorB, colB, colC);
                    DmMaster* m = obj->master_08;
                    if (m->type_16 == 0x14)
                        M_5C47E0(obj, colorB, colB, colC);
                    else if (m->kind_04 == 0x50 && (m->flags_200 & 1) && obj->sub_24
                             && obj->sub_24->count_04 > 0
                             && obj->sub_24->M_49AEB0(-1, -1, 2, -1, -1, -1, -1, 4, 0) > 0)
                        M_5C47E0(obj, colorB, colB, colC);
                    if (obj->master_08->class_97 == 4)
                        M_5C47E0(obj, colorB, colB, colC);
                } else if (r1c) {
                    if (obj->master_08->id_10 == 0x7d)
                        M_5C47E0(obj, colorB, colB, colC);
                    if (obj->master_08->class_97 == 4) {
                        if (obj->V150() == 0xc)
                            DrawObj_5C4880(obj, colorB + 3, colorA + 3, 0);
                        else
                            DrawObj_5C4880(obj, colorB, colorA, 0);
                    }
                } else if (r18 || r20) {
                    if (obj->master_08->class_97 == 4)
                        DrawObj_5C4880(obj, colorB, colorA, 0);
                }
            }
        }
    }

    if (player_fc->sel_count_24c > 0) {
        short j = 0;
        pass_160 = 3;
        short n = 0;
        for (; j < 40; j++) {
            if (n >= player_fc->sel_count_24c)
                break;
            DmObj* obj = player_fc->sel_1a8[j];
            if (obj) {
                DrawObj_5C4880(obj, 0xff, 0xff, 0);
                n++;
                unsigned char c = obj->master_08->class_97;
                if ((c == 10 || c == 2) && obj->target_1fc)
                    M_5C41F0((int)obj->tx_200, (int)obj->ty_204, 0xff, 2);
            }
        }
    }

    pass_160 = 4;
    list = player_fc->objects_78;
    items = list->items_04;
    count = list->count_08;
    for (i = 0; i < count; i++) {
        DmObj* obj = items[i];
        if (obj && obj->V104() && mode_170 != 2 && mode_170 != 3)
            DrawObj_5C4880(obj, obj->master_08->color_98, obj->master_08->color_98, 0);
    }

    pass_160 = 100;
    list = player_fc->objects_78;
    items = list->items_04;
    count = list->count_08;
    for (i = 0; i < count; i++) {
        DmObj* obj = items[i];
        if (obj->master_08->id_10 == 0x112) {
            int c;
            if (blink_17c)
                c = g_65DD05;
            else
                c = g_65DD06;
            M_5C41F0((int)obj->x_38, (int)obj->y_3c, c, 4);
        }
    }

    area_20->Unlock_45FE10("diam_map::draw_objects");
#endif
}

#ifndef MATCHED_NATIVE
extern int* g_77227C[];           // per-row visibility bitmasks [y][x]
#endif

// 0x5C42D0 — draw one map tile (x, y) into the minimap: pick the terrain colour
// by elevation shape (or the passed colour), let a kind-4 object on any of the
// 3x3 neighbours override it, then plot count_14 x lines_14c pixels. direct != 0
// plots at the screen origin (+0x0C/+0x10) into area_20 with color_15c instead.
// WIP: all but one spill differs. In the 3x3 loop the original reloads ty
// (`mov edx,[esp+0x3c]`) at the top of the inner tx loop (entered via jmp) and
// again after it; VC6 here reloads it once in the inner latch. Tried: while form,
// continue-guard, split ifs, row-pointer temp, short k, map_100 re-read.
WIP_FUNC(0x5C42D0)
void C_diam_map::DrawTile_5C42D0(short x, short y, int direct, unsigned char color)
{
#ifndef MATCHED_NATIVE
    unsigned char c = 0;
    DmRow* row = &rows_130[width_134 - x + y - 1];
    if (!row->used_02)
        return;
    DmTile** rows = map_100->rows_8e8c;
    DmTile* tile = &rows[y][x];
    if (!map_100->all_visible_8ecd && !(player_fc->vis_mask_120 & g_77227C[y][x]))
        return;
    short n = (x < y) ? x : y;
    short off;
    if (row->step_20 < 1.0f) {
        float v = (float)n * row->step_20;
        off = (short)(int)v;
        if (!(v - (float)off < row->step_20))
            return;
    } else {
        off = (short)(int)((float)n * row->scale_18);
    }
    int px = cols_12c[row->line_00].x_02 + off;
    int py = top_138 + row->line_00;
    unsigned char terrain = tile->terrain_05;
    if (direct == 0) {
        if (color > 0) {
            c = color;
        } else {
            switch (tile->shape_04) {
            case 0:
                c = map_100->terrain_8c[terrain].color_mid_31;
                break;
            case 1: case 4: case 5: case 7: case 8: case 9: case 12: case 13: case 15:
                if (mode_170 >= 0 && mode_170 <= 3)
                    c = map_100->terrain_8c[terrain].color_lo_32;
                break;
            case 2: case 3: case 6: case 10: case 11: case 14: case 16:
                if (mode_170 >= 0 && mode_170 <= 3)
                    c = map_100->terrain_8c[terrain].color_hi_30;
                break;
            }
        }
        for (short ty = y - 1; ty < y + 2; ty++) {
            if (ty > -1 && ty < height_136) {
                for (short tx = x - 1; tx < x + 2; tx++) {
                    if (tx > -1 && tx < width_134) {
                        DmTile* t = &rows[ty][tx];
                        for (int k = 0; k < t->obj_count_0d; k++) {
                            DmObj* o = t->objs_14[k];
                            if (o->master_08->kind_96 == 4) {
                                c = o->master_08->color_98;
                                break;
                            }
                        }
                    }
                }
            }
        }
        short count = row->count_14;
        if (lines_14c == 1) {
            if (count == 1) {
                area_16c->SetPixel_460F20(px, py, c);
                return;
            }
            if (count == 2) {
                area_16c->SetPixel_460F20(px, py, c);
                area_16c->SetPixel_460F20(px + 1, py, c);
                return;
            }
            for (short i = 0; i < count; i++)
                area_16c->SetPixel_460F20(px + i, py, c);
        } else {
            for (short l = 0; l < lines_14c; l++)
                for (short i = 0; i < count; i++)
                    area_16c->SetPixel_460F20(px + i, py + l, c);
        }
    } else {
        px += org_x_0c;
        py += org_y_10;
        short count = row->count_14;
        if (lines_14c == 1) {
            if (count == 1) {
                area_20->SetPixel_460F20(px, py, color_15c);
                return;
            }
            if (count == 2) {
                area_20->SetPixel_460F20(px, py, color_15c);
                area_20->SetPixel_460F20(px + 1, py, color_15c);
                return;
            }
            for (short i = 0; i < count; i++)
                area_20->SetPixel_460F20(px + i, py, color_15c);
        } else {
            for (short l = 0; l < lines_14c; l++)
                for (short i = 0; i < count; i++)
                    area_20->SetPixel_460F20(px + i, py + l, color_15c);
        }
    }
#endif
}

// Vtable view of C_diam_map for the plot slot used by 0x5C4880.
class DmSelfVt {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c();
    virtual void v010(); virtual void v014(); virtual void v018(); virtual void v01c();
    virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c();
    virtual void v040(); virtual void v044(); virtual void v048(); virtual void v04c();
    virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c();
    virtual void v070(); virtual void v074(); virtual void v078(); virtual void v07c();
    virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08c();
    virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09c();
    virtual void v0a0(); virtual void v0a4(); virtual void v0a8(); virtual void v0ac();
    virtual void v0b0(); virtual void v0b4(); virtual void v0b8(); virtual void v0bc();
    virtual void v0c0(); virtual void v0c4(); virtual void v0c8(); virtual void v0cc();
    virtual void v0d0(); virtual void v0d4(); virtual void v0d8(); virtual void v0dc();
    virtual void v0e0(); virtual void v0e4(); virtual void v0e8(); virtual void v0ec();
    virtual void v0f0(); virtual void v0f4(); virtual void v0f8(); virtual void v0fc();
    virtual void v100();
    virtual void Plot_104(short x, short y, int color, int size, DmObj* obj);
};
#include "sim/S5CGetBulk.hpp"
#include "sim/S5CSetBulk.hpp"

MATCH_FUNC(0x5C47C0)
void S5CSetBulk::SetInt_5C47C0(int v)
{
    *(int*)((char*)this + 0x170) = v;
}

MATCH_FUNC(0x5C47D0)
int S5CGetBulk::Get_5C47D0()
{
    return *(int*)((char*)this + 0x170);
}

// 0x5C4880 — draw one object on the minimap: fog test against the viewing
// player's masks (+0x120 visible, +0x124 explored), colour by marker/owner, then
// plot through the vtable slot +0x104 (size 1 or 2) depending on the kind.
// WIP: ~structure complete. The original keeps py in edx (reloaded after each
// call) and the viewing player in ebx, and reloads map_100 for the 2nd 0x8ECE
// test; VC6 here caches map_100 in ebx and keeps py on the stack, so the three
// Plot_104 tails (case 1, case 0 last arm, case 2/3) are not cross-jumped.
WIP_FUNC(0x5C4880)
void C_diam_map::DrawObj_5C4880(DmObj* obj, unsigned char c1, unsigned char c2, int flag)
{
#ifndef MATCHED_NATIVE
    int kind = 0;
    if (!obj->sprite_1c)
        return;
    short px = (short)(int)obj->x_38;
    short py = (short)(int)obj->y_3c;
    DmPlayer* pl = player_fc;
    unsigned char vis;
    if (!pl->fog_88) {
        vis = 0xf;
    } else {
        unsigned char allvis = map_100->all_visible_8ecd;
        if (allvis && !map_100->explored_8ece) {
            vis = 0xf;
        } else {
            int bits = g_77227C[py][px];
            vis = 0;
            if (pl->vis_mask_120 & bits)
                vis = 0x80;
            if (pl->explored_mask_124 & bits)
                vis = 0xf;
            if (allvis && !vis)
                vis = 0x80;
            if (!map_100->explored_8ece && vis == 0x80)
                vis = 0xf;
            else if (vis != 0xf) {
                if (vis != 0x80)
                    return;
                if (!obj->master_08->show_fogged_6d)
                    return;
            }
        }
    }
    int color;
    if (obj->kind_4e == 0x19) {
        if (vis == 0xf)
            return;
        if (pl->diplomacy_fc[obj->owner_0c->team_9c] == 1 && !(mask_164 & obj->vis_mask_c0)) {
            if (!flag) {
                kind = obj->kind_c4;
                color = obj->color_c5;
            } else {
                color = c1;
            }
        } else {
            kind = 0;
            color = 0xff;
        }
    } else {
        kind = obj->master_08->kind_96;
        if (kind == 3 && !flag)
            color = world_f8->players_4c[obj->owner_0c->team_9c]->color_158->color_1c_i;
        else
            color = c1;
    }
    switch (kind) {
    case 1:
        ((DmSelfVt*)this)->Plot_104(px, py, color, 1, obj);
        break;
    case 0:
        if (mode_170 == 2) {
            switch (obj->master_08->id_10) {
            case 0x30: case 0x32: case 0x3b: case 0x41: case 0x7e:
                ((DmSelfVt*)this)->Plot_104(px, py, color, 2, obj);
                break;
            }
        }
        if (mode_170 == 3 && obj->master_08->id_10 == 0x59)
            ((DmSelfVt*)this)->Plot_104(px, py, color, 2, obj);
        if (mode_170 && obj->master_08->type_16 == 5)
            ((DmSelfVt*)this)->Plot_104(px, py, color, 2, obj);
        break;
    case 2:
    case 3:
        ((DmSelfVt*)this)->Plot_104(px, py, color, 2, obj);
        break;
    }
#endif
}
