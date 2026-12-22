// tu_5C3170.cpp: TU283 of the original link order (0x5C3170-0x5C5330), medium confidence; name: placeholder.
// Classes: vt:0x62C634
// Assembled by Scripts/tu_move.py from Source/sim/C_diam_map.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_diam_map.cpp
#include "C_diam_map.hpp"
#include "crt/win32_imports.hpp"
#include "engine-late/C_vt62C9CC.hpp"   // downcasts of folded views
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "game/C_vt61E8A0.hpp"
#include "ui/C_vt622368.hpp"
#include "sim/C_vt62AAE0.hpp"
#include "sim/C_vt62C7CC.hpp"
#include "sim/C_cluster_524360.hpp"
#include "game/C_global_66451C.hpp"
#include "gfx/C_diam_map_rge.hpp"
extern int g_game_sound_id_740680;

// 0x5C3260 — add a map ping for an object (attack/flare signal): optionally
// re-target the command issuer, refresh the active ping if it is the same
// object, else write the next slot of the 5-entry ring (+0x18D).

// 0x5C3660 — jump the view to the current ping and step back through the ring.
// The jump block is written once per arm (VC6 cross-jumps the copies into one):
// two edi-using blocks with no common single-exit region keep `push edi` in the
// prologue, where one shared block got it shrink-wrapped.

#ifndef MATCHED_NATIVE
extern unsigned char g_minimap_color_65DD04;    // minimap palette bytes
extern unsigned char g_minimap_color_65DD05;
extern unsigned char g_minimap_color_65DD06;
extern unsigned char g_minimap_color_65DD15;
extern unsigned char g_minimap_color_65DD16;
extern unsigned char g_minimap_color_65DD17;
extern unsigned char g_minimap_color_65DD18;
extern unsigned char g_minimap_color_65DD19;
#endif

#ifndef MATCHED_NATIVE
#include "globals.hpp"
#endif

// 0x5C42D0 — draw one map tile (x, y) into the minimap: pick the terrain colour
// by elevation shape (or the passed colour), let a kind-4 object on any of the
// 3x3 neighbours override it, then plot count_14 x lines_14c pixels. direct != 0
// plots at the screen origin (+0x0C/+0x10) into area_20 with color_15c instead.
// Bucket RA-SPILL (docs/wip_analysis.md). With `tx > -1` the original reloads
// ty (`mov edx,[esp+0x3c]`) at the top of the inner tx loop (entered via jmp)
// and again after it; ours reloads once in the latch. permute.py --types found
// that `tx >= 0` (same test for a short) gives exactly that loop layout and
// spill; the only remaining difference is the test itself: the original has
// `cmp bp,-1 / jle`, `>= 0` gives `test bp,bp / jl`. Changing either the tx or
// the ty test to `>= 0` fixes the layout; every `> -1` spelling tried
// (-1 < tx, !(tx <= -1), (int)/(short) casts, split ifs, continue) does not.
// W8: with `tx > -1`, a SymPad scan (0..64 enumerators before the function)
// gives 98 everywhere: not the C1 symbol counter. Park.
// blk-near 2026-12-17: 4 tries + guided_search, best blk 2 (baseline), no drop.
// Left: tx test `cmp bp,-1 / jle` vs `test bp,bp / jl`; tx >= 0 gives the layout/spill
// but the test; tx > -1 gives the test but reloads ty once in the latch (blk 2 diff).
// close-0: ralog `> -1` vs `>= 0`: the >= 0 form only raises priorities (ty 75 -> 80,
// rows[ty] temp 96 -> 112, py 123 -> 126; more ranges referenced in the test block);
// forcing ty to 78..130 with the what-if tree does not reproduce the layout.
// close-wave 2026-12-18: with tx > -1 the miss is reload placement only (ours reloads ty in the
// inner latch before the back edge; orig splits the edge: reload at the loop top, entry jmps past it,
// plus a second reload on the exit). No change (7) from: rows[ty] + tx, map_100->rows_8e8c[ty][tx]
// (CSE'd), nested ifs, tx/ty declared outside the loops, n = obj_count local, `k = count` for break.
// 0x5C41F0 — draw an X marker (two diagonals) at map tile (x, y).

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

// 0x5C4B20 / 0x5C4B90 — mouse down on the map: in game modes 4..7 try the
// map click (0x5C4C00, 1 = left / 0 = right), else the base handler.

// 0x5C3170 — constructor body of the game minimap (vtable 0x62C634): base
// init 0x5DE810, clear the mode/blink state (+0x1AC = -1) and the 5 pings.
MATCH_FUNC(0x5C3170)
C_diam_map* C_diam_map::Init_5C3170()
{
    Init_5DE810();
#ifndef MATCHED_NATIVE
    *(int*)this = 0x62c634;
#endif
    blink_time_178 = 0;
    blink_17c = 0;
    mode_170 = 0;
    f_180 = 0;
    b_174 = 0;
    f_1ac = -1;
    b_18d = 0;
    b_18e = 0;
    b_18f = 0;
    f_184 = 0;
    f_188 = 0;
    b_18c = 0;
    for (int i = 0; i < 5; i++) {
        ping_on_1b0[i] = 0;
        ping_time_1d8[i] = 0;
        pad_1c4[i] = 0;
        ping_x_1ec[i] = 0;
        ping_y_200[i] = 0;
        ping_214[i] = 0;
    }
    return this;
}

MATCH_FUNC(0x5C3200)
void C_diam_map::Init_5C3200()
{
    ((T443A70*)this)->Init_443A70();
}

// 0x5C3210 — slot 8 (set redraw): the RGE body, then the game screen's
// minimap redraw hook while the game runs (mode 4/5).
MATCH_FUNC(0x5C3210)
void C_diam_map::SetRedraw_5C3210(int v)
{
    SetRedraw_4441E0(v);
    if (v && visible_70 && active_6c) {
        int mode = g_game_6645c4->gameMode_1D8;
        if (mode == 4 || mode == 5)
            parent_40->ShowGroup_4DA590(v);
    }
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5C3260)
void C_diam_map::AddPing_5C3260(DmObj* obj, int notify)
{
    if (!obj)
        return;
    if (notify)
        ((RGE_Command*)world_f8->sim_68)->Target_43E480(obj->id_04, -1, -1.0f, -1.0f);
    if (f_1ac != -1 && ping_on_1b0[f_1ac] == 1 && pad_1c4[f_1ac] == obj->id_04) {
        ping_time_1d8[f_1ac] = timeGetTime();
        ping_x_1ec[f_1ac] = obj->x_38;
        ping_x_194 = ping_x_1ec[f_1ac];
        ping_y_200[f_1ac] = obj->y_3c;
        ping_y_198 = ping_y_200[f_1ac];
        ping_214[f_1ac] = *(int*)&obj->z_40;
        ping_19c = ping_214[f_1ac];
        b_18e = (unsigned char)f_1ac;
        return;
    }
    ping_x_1ec[b_18d] = obj->x_38;
    ping_x_194 = ping_x_1ec[b_18d];
    ping_y_200[b_18d] = obj->y_3c;
    ping_y_198 = ping_y_200[b_18d];
    ping_214[b_18d] = *(int*)&obj->z_40;
    ping_19c = ping_214[b_18d];
    ping_time_1d8[b_18d] = timeGetTime();
    pad_1c4[b_18d] = obj->id_04;
    ping_on_1b0[b_18d] = 1;
    b_18e = b_18d;
    f_1ac = b_18d;
    if (++b_18d >= 5) {
        b_18f = 1;
        b_18d = 0;
    }
}
#endif

// 0x5C3420 — draw the five map pings as shrinking frames (700 ms .. 2.4 s).
MATCH_FUNC(0x5C3420)
void C_diam_map::DrawPings_5C3420()
{
#ifndef MATCHED_NATIVE
    for (int i = 0; i < 5; i++) {
        if (ping_on_1b0[i] == 0)
            continue;
        int x = (int)ping_x_1ec[i];
        int y = (int)ping_y_200[i];
        DmRow* l = &rows_130[width_134 - x + y - 1];
        short m = (x < y) ? x : y;
        short v;
        if (l->step_20 < 1.0f)
            v = (short)(m * l->step_20);
        else
            v = (short)(m * l->scale_18);
        short span = l->line_00;
        short sx = cols_12c[span].x_02 + (short)org_x_0c + v;
        short sy = top_138 + (short)org_y_10 + span;
        unsigned long dt = timeGetTime() - ping_time_1d8[i];
        if (dt < 700) {
            area_20->FrameRect_461130(sx - 16, sy - 16, sx + 16, sy + 16, 0x47);
            area_20->FrameRect_461130(sx - 15, sy - 15, sx + 15, sy + 15, 0x47);
        } else if (dt < 1000) {
            area_20->FrameRect_461130(sx - 11, sy - 11, sx + 11, sy + 11, 0x46);
            area_20->FrameRect_461130(sx - 10, sy - 10, sx + 10, sy + 10, 0x46);
        } else if (dt < 1300) {
            area_20->FrameRect_461130(sx - 8, sy - 8, sx + 8, sy + 8, 0x45);
            area_20->FrameRect_461130(sx - 7, sy - 7, sx + 7, sy + 7, 0x45);
        } else if (dt < 1600) {
            area_20->FrameRect_461130(sx - 6, sy - 6, sx + 6, sy + 6, 0x44);
            area_20->FrameRect_461130(sx - 5, sy - 5, sx + 5, sy + 5, 0x44);
        } else if (dt < 1900) {
            area_20->FrameRect_461130(sx - 4, sy - 4, sx + 4, sy + 4, 0x43);
            area_20->FrameRect_461130(sx - 3, sy - 3, sx + 3, sy + 3, 0x43);
        } else if (dt < 2400) {
            area_20->FrameRect_461130(sx - 2, sy - 2, sx + 2, sy + 2, 0x42);
            area_20->FrameRect_461130(sx - 1, sy - 1, sx + 1, sy + 1, 0x42);
        }
    }
#endif
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5C3660)
void C_diam_map::JumpPing_5C3660()
{
    unsigned int i = b_18e;
    if (ping_on_1b0[i]) {
        ((RGE_Player*)g_game_6645c4->CurrentPlayer_41F840())->SetPos_4ACA30(ping_x_1ec[i], ping_y_200[i], 0);
        i = b_18e;
        ((RGE_Player*)g_game_6645c4->CurrentPlayer_41F840())->SetView_4ACA10((short)ping_x_1ec[i], (short)ping_y_200[i]);
    } else {
        if (f_1ac == -1)
            return;
        b_18e = (unsigned char)f_1ac;
        i = (unsigned char)f_1ac;
        if (ping_on_1b0[i]) {
            ((RGE_Player*)g_game_6645c4->CurrentPlayer_41F840())->SetPos_4ACA30(ping_x_1ec[i], ping_y_200[i], 0);
            i = b_18e;
            ((RGE_Player*)g_game_6645c4->CurrentPlayer_41F840())->SetView_4ACA10((short)ping_x_1ec[i], (short)ping_y_200[i]);
        }
    }
    b_18e--;
    if (b_18e > 0x7f) {
        if (b_18f)
            b_18e = 4;
        else
            b_18e = (unsigned char)f_1ac;
    }
}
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

    DmList* list = ((DmPlayer**)world_f8->players_4c)[0]->objects_78;
    DmObj** items = list->items_04;
    int count = list->count_08;
    pass_160 = 1;
    int i;
    for (i = 0; i < count; i++) {
        DmObj* obj = items[i];
        if (obj) {
            switch (mode_170) {
            case 2:
                switch (obj->master_08->cls_16) {
                case 8:
                    DrawObj_5C4880(obj, g_minimap_color_65DD16, g_minimap_color_65DD16, 1);
                    break;
                case 0x2a:
                    DrawObj_5C4880(obj, g_minimap_color_65DD19, g_minimap_color_65DD19, 1);
                    break;
                case 0x20:
                    DrawObj_5C4880(obj, g_minimap_color_65DD15, g_minimap_color_65DD15, 1);
                    break;
                case 7: case 9: case 0x3a:
                    DrawObj_5C4880(obj, g_minimap_color_65DD18, g_minimap_color_65DD18, 1);
                    break;
                case 5: case 0x1f: case 0x21:
                    DrawObj_5C4880(obj, g_minimap_color_65DD17, g_minimap_color_65DD17, 1);
                    break;
                }
                break;
            case 0:
                switch (obj->master_08->cls_16) {
                case 7: case 9: case 0xa: case 0x3a:
                    DrawObj_5C4880(obj, g_minimap_color_65DD18, g_minimap_color_65DD18, 1);
                    break;
                case 5: case 0x1f: case 0x21:
                    DrawObj_5C4880(obj, g_minimap_color_65DD17, g_minimap_color_65DD17, 1);
                    break;
                case 8:
                    DrawObj_5C4880(obj, g_minimap_color_65DD16, g_minimap_color_65DD16, 1);
                    break;
                case 0x2a:
                    DrawObj_5C4880(obj, g_minimap_color_65DD19, g_minimap_color_65DD19, 1);
                    break;
                case 0x20:
                    DrawObj_5C4880(obj, g_minimap_color_65DD15, g_minimap_color_65DD15, 1);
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

    DrawPings_5C3420();
    pass_160 = 2;
    short p;
    for (p = 1; p <= world_f8->player_count_48; p++) {
        short idx = p;
        short cur = world_f8->curr_player_94;
        if (cur == p)
            continue;
        if (world_f8->player_count_48 == p) {
            if (cur == 0)
                continue;
            player = ((DmPlayer**)world_f8->players_4c)[cur];
            idx = cur;
        } else {
            player = ((DmPlayer**)world_f8->players_4c)[p];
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
            if (!obj || (obj->selected_36 & 1))
                continue;
            short id = obj->master_08->id_10;
            if (id == 0x112 && player != player_fc)
                continue;
            if (mode_170 == 0) {
                DrawObj_5C4880(obj, colorB, colorA, 0);
            } else if (mode_170 == 2) {
                if (((DmPlayer**)world_f8->players_4c)[pidx]->team_9c == player_fc->team_9c) {
                    switch (id) {
                    case 0x80: case 0xcc:
                        if (obj->V164() && blink_17c)
                            DrawObj_5C4880(obj, player->color_158->color_1c, player->color_158->color_1c, 0);
                        break;
                    case 0x2d: case 0x54:
                        DrawObj_5C4880(obj, player->color_158->color_1c, player->color_158->color_1c, 0);
                        break;
                    }
                    switch (obj->master_08->cls_16) {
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
                    DrawGatherer_5C47E0(obj, colorB, colB, colC);
                if (((DmPlayer**)world_f8->players_4c)[pidx]->team_9c == player_fc->team_9c) {
                    if (obj->master_08->id_10 == 0x7d)
                        DrawGatherer_5C47E0(obj, colorB, colB, colC);
                    TRIBE_Master_Building_Object* m = obj->master_08;
                    if (m->cls_16 == 0x14)
                        DrawGatherer_5C47E0(obj, colorB, colB, colC);
                    else if (m->type_04 == 0x50 && (m->garrison_type_200 & 1) && obj->sub_24
                             && obj->sub_24->count_04 > 0
                             && obj->sub_24->Collect_49AEB0(-1, -1, 2, -1, -1, -1, -1, 4, 0) > 0)
                        DrawGatherer_5C47E0(obj, colorB, colB, colC);
                    if (obj->master_08->interface_kind_97 == 4)
                        DrawGatherer_5C47E0(obj, colorB, colB, colC);
                } else if (r1c) {
                    if (obj->master_08->id_10 == 0x7d)
                        DrawGatherer_5C47E0(obj, colorB, colB, colC);
                    if (obj->master_08->interface_kind_97 == 4) {
                        if (obj->V150() == 0xc)
                            DrawObj_5C4880(obj, colorB + 3, colorA + 3, 0);
                        else
                            DrawObj_5C4880(obj, colorB, colorA, 0);
                    }
                } else if (r18 || r20) {
                    if (obj->master_08->interface_kind_97 == 4)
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
                unsigned char c = obj->master_08->interface_kind_97;
                if ((c == 10 || c == 2) && obj->target_1fc)
                    DrawX_5C41F0((int)obj->tx_200, (int)obj->ty_204, 0xff, 2);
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
            DrawObj_5C4880(obj, obj->master_08->minimap_color_98, obj->master_08->minimap_color_98, 0);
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
                c = g_minimap_color_65DD05;
            else
                c = g_minimap_color_65DD06;
            DrawX_5C41F0((int)obj->x_38, (int)obj->y_3c, c, 4);
        }
    }

    area_20->Unlock_45FE10("diam_map::draw_objects");
#endif
}

// 0x5C40B0 — slot 65: object marker. Hidden flare objects (kind 0x50 with
// +0x218 == 0) of non-allied owners are skipped; pass 4/100 picks the blink
// colour; kind 0x114 and loaded 0x68 objects use shape 4.
MATCH_FUNC(0x5C40B0)
void C_diam_map::Mark_5C40B0(short x, short y, unsigned char color, short shape, DmObj* obj)
{
#ifndef MATCHED_NATIVE
    if (obj->object_state_48 == 0 && obj->master_08->type_04 == 0x50 && obj->f218 == 0.0f) {
        if (!obj->owner_0c->V1C(g_game_6645c4->CurrentPlayer_41F840()->player_id_9c))
            return;
        if (!((DmPlayer*)g_game_6645c4->CurrentPlayer_41F840())->V1C(obj->owner_0c->team_9c))
            return;
    }
    if (pass_160 == 4) {
        if (blink_17c)
            color = ((DmPlayer**)world_f8->players_4c)[obj->owner_0c->team_9c]->color_158->color_1c;
        else
            color = g_minimap_color_65DD04;
    } else if (pass_160 == 100) {
        if (blink_17c)
            color = g_minimap_color_65DD05;
        else
            color = g_minimap_color_65DD06;
    }
    short id = obj->master_08->id_10;
    short sh = 4;
    if (id != 0x114)
        sh = shape;
    if (((TRIBE_World*)world_f8)->field_28a && id == 0x68 && obj->garrison_1f0 > 0)
        sh = 4;
    Mark_4450E0(x, y, color, sh, obj);
#endif
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5C41F0)
void C_diam_map::DrawX_5C41F0(short sx16, short sy16, int color, short size)
{
    DmRow* l = &rows_130[width_134 - sx16 + sy16 - 1];
    short m = (sx16 < sy16) ? sx16 : sy16;
    short v;
    if (l->step_20 < 1.0f)
        v = (short)(m * l->step_20);
    else
        v = (short)(m * l->scale_18);
    short span = l->line_00;
    short sx = cols_12c[span].x_02 + (short)org_x_0c + v;
    short sy = top_138 + (short)org_y_10 + span;
    area_20->SpanLine_4611D0((short)(sx - size), (short)(sy - size), (short)(sx + size), (short)(sy + size), color);
    area_20->SpanLine_4611D0((short)(sx + size), (short)(sy - size), (short)(sx - size), (short)(sy + size), color);
}
#endif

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
    if (!map_100->all_visible_8ecd && !(player_fc->vis_mask_120 & g_vis_rows_77227c[y][x]))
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
                    if (tx >= 0 && tx < width_134) {
                        DmTile* t = &rows[ty][tx];
                        for (int k = 0; k < t->obj_count_0d; k++) {
                            DmObj* o = t->objs_14[k];
                            if (o->master_08->minimap_mode_96 == 4) {
                                c = o->master_08->minimap_color_98;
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

// 0x5C47E0 — draw a gatherer-type object: blinking colour (c3) while it works
// action 700, or when its group record is kind 9.
MATCH_FUNC(0x5C47E0)
void C_diam_map::DrawGatherer_5C47E0(DmObj* obj, unsigned char color, int c2, int c3)
{
    DmAct* act = obj->Act_52BDA0();
    if (act) {
        int a = act->Order_412BD0();
        if (a != -1 && a == 700) {
            if (blink_17c)
                DrawObj_5C4880(obj, c3, c3, 0);
            else
                DrawObj_5C4880(obj, color, color, 0);
            return;
        }
    } else if (obj->group_78 != -1) {
        DmGroup* g = ((DmGroup*)obj->owner_0c->world_8c->FindEffect_5EB0F0(obj->group_78));
        if (g) {
            if (g->kind_33c != 9)
                return;
            if (blink_17c)
                DrawObj_5C4880(obj, c3, c3, 0);
            else
                DrawObj_5C4880(obj, color, color, 0);
            return;
        }
    }
    DrawObj_5C4880(obj, color, color, 0);
}

// 0x5C4880 — draw one object on the minimap: fog test against the viewing
// player's masks (+0x120 visible, +0x124 explored), colour by marker/owner, then
// plot through the vtable slot +0x104 (size 1 or 2) depending on the kind.
// History: permute.py --types put pl in ebx (int allvis, no map_100 cache, the
// three Plot_104 cross-jumps); the last miss was the player_fc load order.
// Matched 2026-12-17 (Scripts/guided_search.py, blk 4 -> 0): both coordinate
// conversions before the player_fc load (`py` defined right after `px`).
MATCH_FUNC(0x5C4880)
void C_diam_map::DrawObj_5C4880(DmObj* obj, unsigned char c1, unsigned char c2, int flag)
{
#ifndef MATCHED_NATIVE
    int kind = 0;
    if (!obj->tile_1c)
        return;
    short px = (short)(int)obj->x_38;
    short py = (short)(int)obj->y_3c;
    DmPlayer* pl = player_fc;
    unsigned char vis;
    if (!pl->fog_88) {
        vis = 0xf;
    } else {
        if (map_100->all_visible_8ecd && !map_100->explored_8ece) {
            vis = 0xf;
        } else {
            int bits = g_vis_rows_77227c[py][px];
            vis = 0;
            if (pl->vis_mask_120 & bits)
                vis = 0x80;
            if (pl->explored_mask_124 & bits)
                vis = 0xf;
            if (map_100->all_visible_8ecd && !vis)
                vis = 0x80;
            if (!map_100->explored_8ece && vis == 0x80)
                vis = 0xf;
            else if (vis != 0xf) {
                if (0x80 != vis)
                    return;
                if (!obj->master_08->fog_visibility_6d)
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
        kind = obj->master_08->minimap_mode_96;
        color = kind == 3 && !flag ? ((DmPlayer**)world_f8->players_4c)[obj->owner_0c->team_9c]->color_158->color_1c_i : c1;
    }
    switch (kind) {
    case 1:
        ((DmSelfVt*)this)->Plot_104(px, py, color, 1, obj);
        break;
    case 0:
        if (mode_170 == 2) {
            switch (obj->master_08->id_10) {
            case 0x30: case 0x32: case 0x3b:
                ((DmSelfVt*)this)->Plot_104(px, py, color, 2, obj);
                break; case 0x41:
                ((DmSelfVt*)this)->Plot_104(px, py, color, 2, obj);
                break; case 0x7e:
                ((DmSelfVt*)this)->Plot_104(px, py, color, 2, obj);
                break;
            }
        }
        if (mode_170 == 3 && obj->master_08->id_10 == 0x59)
            ((DmSelfVt*)this)->Plot_104(px, py, color, 2, obj);
        if (mode_170 && obj->master_08->cls_16 == 5)
            ((DmSelfVt*)this)->Plot_104(px, py, color, 2, obj);
        break;
    case 2:
    case 3:
        ((DmSelfVt*)this)->Plot_104(px, py, color, 2, obj);
        break;
    }
#endif
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5C4B20)
int C_diam_map::LeftDown_5C4B20(int a1, int a2, int a3, int a4)
{
    int mode = g_game_6645c4->gameMode_1D8;
    if (mode != 4 && mode != 6 && mode != 7 && mode != 5)
        return 0;
    int r = Click_5C4C00(1, a1, a2, a3, a4);
    if (r)
        return r;
    return Slot40_5DE9E0(a1, a2, a3, a4);
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5C4B90)
int C_diam_map::RightDown_5C4B90(int a1, int a2, int a3, int a4)
{
    int mode = g_game_6645c4->gameMode_1D8;
    if (mode != 4 && mode != 6 && mode != 7 && mode != 5)
        return 0;
    int r = Click_5C4C00(0, a1, a2, a3, a4);
    if (r)
        return r;
    return Slot45_5DEB80(a1, a2, a3, a4);
}
#endif

#ifndef MATCHED_NATIVE
// 0x5C4C00 — minimap click by the game's command mode (+0x1DC), map tile from
// 0x445560: 0 (right button only) and 0x6F send the selection queries' objects
// to the tile (command 0x78); 0x6D adds a view marker (0x5C53E0 while a4 is set
// and fewer than 9 exist, else 0x5C5440); 0x82/0x83 send command 0x6F (0x83
// with flag 1 and game +0x1E0); 0x84..0x87 send the current selection with kind
// 3..6; 0x88 sends command 0x73 for the viewing player. A miss plays sound 3.
MATCH_FUNC(0x5C4C00)
int C_diam_map::Click_5C4C00(int left, int a1, int a2, int a3, int a4)
{
    short col, row;
    DiamMapTile* tile;
    void* objs;
    int n;
    int mode = g_game_6645c4->game_state_1DC;
    switch (mode) {
    case 0: {
        if (left)
            return 0;
        ((RGE_Diamond_Map*)this)->Hook_4A1CD0();
        if (!((RGE_Diamond_Map*)this)->Pick_445560(a1, a2, &col, &row, &tile))
            return 0;
        int r = 0;
        if (((C_vt622368_VT*)g_game_6645c4->CurrentPlayer_41F840())->GetSelected_A8(&objs, &n, 3, 3, -1, -1, 0, 0)) {
            ((C_cluster_524360*)world_f8->obj_70)->Show_5247E0(g_game_sound_id_740680, 0);
            ((TRIBE_Command*)world_f8->sim_68)->SendGatherPoint_58E7D0_alias((T62AAE0XObj**)objs, (short)n, -1,
                (float)col, (float)row);
            g_game_6645c4->PlaySound_4222C0(0x1a, 0, 0);
            r = 1;
        }
        if (((C_vt622368_VT*)g_game_6645c4->CurrentPlayer_41F840())->GetSelected_A8(&objs, &n, 3, 0x34, -1, -1, 0, 0)) {
            ((C_cluster_524360*)world_f8->obj_70)->Show_5247E0(g_game_sound_id_740680, 0);
            ((TRIBE_Command*)world_f8->sim_68)->SendGatherPoint_58E7D0_alias((T62AAE0XObj**)objs, (short)n, -1,
                (float)col, (float)row);
            g_game_6645c4->PlaySound_4222C0(0x1a, 0, 0);
            r = 1;
        }
        return r;
    }
    case 0x6f: {
        ((RGE_Diamond_Map*)this)->Hook_4A1CD0();
        if (!((RGE_Diamond_Map*)this)->Pick_445560(a1, a2, &col, &row, &tile))
            return 0;
        if (((C_vt622368_VT*)g_game_6645c4->CurrentPlayer_41F840())->GetSelected_A8(&objs, &n, 3, -1, -1, -1, 0, 0)) {
            ((C_cluster_524360*)world_f8->obj_70)->Show_5247E0(g_game_sound_id_740680, 0);
            ((TRIBE_Command*)world_f8->sim_68)->SendGatherPoint_58E7D0_alias((T62AAE0XObj**)objs, (short)n, -1,
                (float)col, (float)row);
            g_game_6645c4->PlaySound_4222C0(0x1a, 0, 0);
        }
        g_game_6645c4->slot_004(0, 0);
        return 1;
    }
    case 0x6d: {
        ((RGE_Diamond_Map*)this)->Hook_4A1CD0();
        if (a4 && view_154->count_974 < 9) {
            if (((RGE_Diamond_Map*)this)->Pick_445560(a1, a2, &col, &row, &tile)) {
                view_154->Flare_5C53E0((float)col + 0.5f, (float)row + 0.5f);
                return 1;
            }
            g_game_6645c4->PlaySound_4222C0(3, 0, 0);
            return 1;
        }
        if (((RGE_Diamond_Map*)this)->Pick_445560(a1, a2, &col, &row, &tile)) {
            view_154->Waypoint_5C5440((float)col + 0.5f, (float)row + 0.5f);
            return 1;
        }
        g_game_6645c4->PlaySound_4222C0(3, 0, 0);
        view_154->ClearMarkers_5C5500();
        return 1;
    }
    case 0x82:
    case 0x83: {
        ((RGE_Diamond_Map*)this)->Hook_4A1CD0();
        if (((RGE_Diamond_Map*)this)->Pick_445560(a1, a2, &col, &row, &tile)) {
            void* sel;
            int cnt;
            if (((C_vt622368_VT*)g_game_6645c4->CurrentPlayer_41F840())->GetSelected_A8(&sel, &cnt, -1, -1, -1, -1, mode == 0x83, 0)) {
                if (mode == 0x83)
                    ((TRIBE_Command*)world_f8->sim_68)->SendUnload_58E5E0_alias((T62AAE0XObj**)sel, (short)cnt,
                        (float)col + 0.5f, (float)row + 0.5f, 1, g_game_6645c4->field_1E0);
                else
                    ((TRIBE_Command*)world_f8->sim_68)->SendUnload_58E5E0_alias((T62AAE0XObj**)sel, (short)cnt,
                        (float)col + 0.5f, (float)row + 0.5f, 0, -1);
            } else
                g_game_6645c4->PlaySound_4222C0(3, 0, 0);
        } else
            g_game_6645c4->PlaySound_4222C0(3, 0, 0);
        g_game_6645c4->slot_004(0, 0);
        return 1;
    }
    case 0x84:
    case 0x85:
    case 0x86:
    case 0x87: {
        ((RGE_Diamond_Map*)this)->Hook_4A1CD0();
        if (player_fc->sel_1a4 && ((RGE_Diamond_Map*)this)->Pick_445560(a1, a2, &col, &row, &tile)) {
            char kind = 0;
            switch (mode) {
            case 0x84: kind = 3; break;
            case 0x85: kind = 4; break;
            case 0x86: kind = 5; break;
            case 0x87: kind = 6; break;
            }
            ((TRIBE_Command*)world_f8->sim_68)->SendUnload_58E5E0_alias((T62AAE0XObj**)&player_fc->sel_1a4, 1,
                (float)col + 0.5f, (float)row + 0.5f, kind, g_game_6645c4->field_1E0);
        } else
            g_game_6645c4->PlaySound_4222C0(3, 0, 0);
        g_game_6645c4->slot_004(0, 0);
        return 1;
    }
    case 0x88: {
        ((RGE_Diamond_Map*)this)->Hook_4A1CD0();
        if (((RGE_Diamond_Map*)this)->Pick_445560(a1, a2, &col, &row, &tile))
            ((TRIBE_Command*)world_f8->sim_68)->SendFlare_58E700_alias((short)player_fc->team_9c,
                (unsigned char)g_comm_handler_664520->GetMe_42D470(), -1, (float)col + 0.5f, (float)row + 0.5f);
        else
            g_game_6645c4->PlaySound_4222C0(3, 0, 0);
        break;
    }
    default:
        return 0;
    }
    g_game_6645c4->slot_004(0, 0);
    return 1;
}
#endif
