// C_cluster_5D3A00 — bodies moved out of free_engine-late.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"


// 0x5D6B70 — view::view_function_terrain (C_cluster_5D3A00 view class; vtable
// slots +0x10c/+0x110/+0x130 on this). Draws the visible terrain diamond row by
// row (fog/explored shapes 0x5D8990, tile blit 0x5D8B30, per-tile objects
// 0x482BB0/0x524810), the animation overlay list (+0x368), the selection/
// overlay rects (g_object_manager_66db74), mouse picking, then diffs this frame's draw list
// (+0x34c) against the last one (+0x348) for dirty spans and swaps them.
// Struct names are local (V5D_*); layouts are only the fields this body uses.

#define V5D_VT_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); \
    virtual void p##3(); virtual void p##4(); virtual void p##5(); virtual void p##6(); \
    virtual void p##7(); virtual void p##8(); virtual void p##9();

#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
#endif

extern "C" void __cdecl sub_6199C0(int a1);
extern "C" void __cdecl sub_619820(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern "C" void __cdecl sub_619860(int a1);
extern "C" void __cdecl sub_619BC0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
extern "C" void __cdecl sub_619940(int a1, int a2);
extern "C" void __cdecl sub_619980(int a1, int a2);
extern "C" void __cdecl sub_619780(int a1, int a2, int a3, int a4);
extern "C" void __cdecl sub_61B1A0(int a1, int a2, int a3);
extern "C" void __cdecl sub_61B1E0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
#include "engine-late/V5D_Rect.hpp"
#include "engine-late/V5D_Clip.hpp"
#include "engine-late/V5D_DrawArea.hpp"
#include "engine-late/V5D_Surface.hpp"
#include "engine-late/V5D_Pair.hpp"
#include "engine-late/V5D_Tile.hpp"
#include "engine-late/V5D_Elev.hpp"
#include "engine-late/V5D_Frame.hpp"
#include "engine-late/V5D_Pic.hpp"
#include "engine-late/V5D_FrameSet.hpp"
#include "engine-late/V5D_Terrain.hpp"
#include "engine-late/V5D_Map.hpp"
#include "engine-late/V5D_Player.hpp"
#include "engine-late/V5D_Node.hpp"
#include "engine-late/V5D_Shape.hpp"
#include "engine-late/V5D_Anim.hpp"
#include "engine-late/V5D_List.hpp"
#include "engine-late/V5D_Gfx.hpp"
#include "engine-late/V5D_AnimNode.hpp"
#include "engine-late/V5D_Objs.hpp"
#include "engine-late/V5D_Game.hpp"
#include "engine-late/V5D_Obj.hpp"
#include "engine-late/V5D_ObjNode.hpp"

class V5D_Timer {
public:
    void Tick_48B5B0();
    int Enabled_48A860();
    void Set_48B420(int a);
};
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/V5D_Pick.hpp"
#include "engine-late/V5D_Hit.hpp"

extern V5D_Timer* g_mouse_pointer_66db7c;
extern int* g_77227c[];
extern int g_77220c;
extern int g_772210;
extern V5D_List* g_7407b0;
extern int g_77222c;
extern int g_7407ac;
extern int g_74079c;
extern int g_7407a8;
extern int g_7407a4;
extern int g_77221c;
extern int g_772220;
extern int g_772248;
extern int g_65e578;
extern unsigned long g_77223c;
extern int g_772240;
extern int g_772244;
extern unsigned char g_65e3c7;
extern int g_65e3c8;
struct V5D_Overlay {
    char pad_00[0x28];
    TRect* rects[8];           // +0x28
    int* colors[8];               // +0x48
    int counts[8];                // +0x68
};
extern V5D_Overlay* g_object_manager_66db74;
#include "engine-late/V5D_View.hpp"
#include "engine-late/C_view.hpp"   // 0x5D8280/0x5D8340 are ported RGE_View methods

MATCH_FUNC(0x5D6B70)
int V5D_View::DrawTerrain_5D6B70(unsigned char flag, int dx, int dy, int a4, int a5)
{
#ifndef MATCHED_NATIVE
    int pt[2];
    int tx, ty;
    TRect rc;
    V5D_Pick out;
    if (this->f370 > 0)
        Tick_5D3A00();

    int col_start = this->f136;
    int rows = this->f124 * 2 + 12;
    int row_start = this->f138;
    int cols = this->f122 + 5;
    int w = this->map->width;
    int h = this->map->height;
    this->b144 = flag;
    int t;
    for (t = 0; t < this->map->num_terrains; t++)
        this->map->terrain[t].used = 0;
    int i;

    int emask = this->player_10c->f120;
    int vmask = this->player_10c->f124;
    g_77220c = emask;
    g_772210 = vmask;
    g_7407b0 = this->f34c;
    this->f34c->Clear_5DCBB0();

    int last_clip = -1;
    cols += 8;
    row_start -= 8;
    rows += 12;
    int all_explored;
    if (this->player_10c->f88 && !this->map->b8ecd)
        all_explored = 0;
    else
        all_explored = 1;

    for (i = 0; i < rows; i++) {
        int c = col_start;
        int r = row_start;
        if ((i & 3) == 3 && g_mouse_pointer_66db7c)
            g_mouse_pointer_66db7c->Tick_48B5B0();
        if ((i & 1) == 1 && this->f2ec)
            Flush_5D45E0(0);
        int j;
        for (j = 0; j < cols; c++, r++, j++) {
            if (r < 0 || c < 0)
                continue;
            if (r >= h || c >= w) {
                j = cols;
                continue;
            }
            V5D_Tile* tile = &this->map->rows[r][c];
            int x = tile->sx - this->origin_x;
            int y = tile->sy - this->origin_y;
            int x2 = this->tile_w + x;
            int y2 = this->map->elev[tile->height].c + y;
            int vbits = g_77227c[r][c];
            unsigned char vis;
            if (vbits & vmask)
                vis = 15;
            else if (!(vbits & emask) && !all_explored) {
                vis = 0;
                tile->last_vis = 0;
                goto objects;
            } else
                vis = this->map->fog ? 0x80 : 15;

            if (x > this->right || y > this->bottom || x2 <= this->left || y2 <= this->top)
                goto objects;
            {
                unsigned char terrain = tile->terrain;
                if (this->f104 && terrain < this->map->num_terrains)
                    this->map->terrain[terrain].used++;
                int shape_a = -1;
                int shape_b = -1;
                int clip = 0;
                int clip2 = 0;
                if (this->b146 && tile->last_vis == vis) {
                    if (vis == 15) {
                        if (!this->map->fog)
                            shape_a = 0;
                        else
                            shape_a = Shape_5D8990(c, r, w, h, vmask, 0);
                        if (tile->b8 != shape_a)
                            goto draw;
                    }
                    if (vis == 15 || vis == 0x80) {
                        if (all_explored)
                            shape_b = 0;
                        else
                            shape_b = Shape_5D8990(c, r, w, h, emask, 1);
                        if (tile->be != shape_b)
                            goto draw;
                    }
                    if (!this->f2b4)
                        goto objects;
                    if (this->f2b8)
                        clip2 = x <= this->f2d4 && x2 >= this->f2cc && y <= this->f2d8 && y2 >= this->f2d0;
                    if (x <= this->f2c4 && x2 >= this->f2bc && y <= this->f2c8 && y2 >= this->f2c0)
                        clip = 1;
                    else {
                        if (!clip2)
                            goto objects;
                        clip2 = 0;
                        clip = 2;
                    }
                }
            draw:
                {
                    V5D_Pair* tblA = this->f198[tile->height];
                    int* tblB = this->f19c[tile->height];
                    if (!this->map->fog)
                        shape_a = 0;
                    if (all_explored)
                        shape_b = 0;
                    if (shape_a == -1) {
                        if (vis == 15)
                            shape_a = Shape_5D8990(c, r, w, h, vmask, 0);
                        else
                            shape_a = 0;
                    }
                    if (shape_b == -1)
                        shape_b = vis ? Shape_5D8990(c, r, w, h, emask, 1) : 0;
                    int a = tblA[shape_a].a;
                    int b = tblA[shape_a].b;
                    int ov = tblB[shape_b];
                    int drawA, drawB;
                    if (vis == 0x80) {
                        drawB = 1;
                        drawA = 0;
                        b = tblA->a;
                    } else {
                        drawA = a != 0;
                        drawB = b != 0;
                    }
                    int drawOv = shape_b > 0 && ov;
                    if (clip != last_clip) {
                        if (clip == 0) {
                            this->f18c->SetRect_522FF0(this->left, this->top, this->right, this->bottom);
                            this->f190->SetRect_522FF0(this->left, this->top, this->right, this->bottom);
                        } else if (clip == 1) {
                            this->f18c->SetRect_522FF0(this->f2bc, this->f2c0, this->f2c4, this->f2c8);
                            this->f190->SetRect_522FF0(this->f2bc, this->f2c0, this->f2c4, this->f2c8);
                        } else if (clip == 2) {
                            this->f18c->SetRect_522FF0(this->f2cc, this->f2d0, this->f2d4, this->f2d8);
                            this->f190->SetRect_522FF0(this->f2cc, this->f2d0, this->f2d4, this->f2d8);
                        }
                        last_clip = clip;
                    }
                    if (drawA)
                        this->f18c->Line_523700(a, x, y);
                    if (drawB)
                        this->f190->Line_523700(b, x, y);
                    if (drawOv) {
                        if (drawA)
                            this->f18c->Over_523750(ov, x, y);
                        if (drawB)
                            this->f190->Over_523750(ov, x, y);
                    }
                    if (clip2) {
                        this->f18c->SetRect_522FF0(this->f2cc, this->f2d0, this->f2d4, this->f2d8);
                        this->f190->SetRect_522FF0(this->f2cc, this->f2d0, this->f2d4, this->f2d8);
                        last_clip = 2;
                        if (drawA)
                            this->f18c->Line_523700(a, x, y);
                        if (drawB)
                            this->f190->Line_523700(b, x, y);
                        if (drawOv) {
                            if (drawA)
                                this->f18c->Over_523750(ov, x, y);
                            if (drawB)
                                this->f190->Over_523750(ov, x, y);
                        }
                    }
                    terrain = tile->terrain;
                    short alt = this->map->terrain[terrain].f14c;
                    if (alt != -1)
                        terrain = (unsigned char)alt;
                    tile->b8 = (unsigned char)shape_a;
                    tile->last_vis = vis;
                    tile->b9 = vis;
                    tile->be = (unsigned char)shape_b;
                    tile->ba &= 0xbf;
                    ((RGE_View*)this)->DrawTerrain_5D8B30((ViewTile*)tile, terrain, x, y, c, r, vis, drawA, drawB);
                    g_77222c++;
                }
            }
        objects:
            if (tile) {
                g_7407ac = 1;
                if (vis == 0)
                    this->f34c->Prep_5DC550(0, 5);
                if (vis != 15)
                    g_74079c = 1;
                this->map->DrawTile_482BB0(tile, this->f338, x, y + tile->b6 * this->tile_hh,
                                           this->f34c, vis);
                this->f34c->Prep_5DC550(0, 0x28);
                g_74079c = 0;
                if (tile->objs)
                    this->table_108->f70->Draw_524810(tile->objs, x, y + tile->b6 * this->tile_hh,
                                                 this->f338, vis);
                g_7407ac = 0;
            }
        }
        if ((i & 1) != 1)
            col_start--;
        else
            row_start++;
    }

    while (this->f2ec)
        Flush_5D45E0(1);
    if (g_mouse_pointer_66db7c)
        g_mouse_pointer_66db7c->Tick_48B5B0();

    this->left += dx;
    this->top += dy;
    this->right += dx;
    this->bottom += dy;
    g_7407ac = 1;
    if (this->b16c == 2)
        this->f34c->Add_5DC8F0(4, 0x14, this->mouse_x_c8 - dx, this->mouse_y_cc - dy, this->f170 - dx,
                               this->f174 - dy, 0, 0, 0, 0, 0x28, 0xff, 0);
    int st = g_game_6645c4->field_1DC;
    if (st == 1 || (st > 6 && st <= 8))
        Hook_110();
    if (g_game_6645c4->field_1DC == 0x15)
        Hook_10C();

    int redraw = 0;
    if (this->f368) {
        unsigned long now = timeGetTime();
        V5D_AnimNode* n;
        for (n = this->f368; n; n = n->next) {
            if (!n->gfx)
                continue;
            if (!n->last)
                n->last = now;
            else if (n->mode == 1 || n->mode == 2) {
                unsigned long el = now - n->last;
                while (el >= n->rate) {
                    n->frame++;
                    if (n->frame >= *(int*)((char*)n->gfx + 0x18)) {
                        n->frame = 0;
                        if (n->mode == 2)
                            redraw = 1;
                    }
                    el -= n->rate;
                    n->last += n->rate;
                }
            }
            g_7407a4 = n->f14;
            g_7407a8 = -1;
            n->gfx->Draw_51EFF0(this->render_area_20, n->x - this->origin_x, n->y - this->origin_y,
                                n->frame, n->f24);
        }
        if (redraw)
            Redraw_5DB200();
    }

    int k;
    for (k = 0; k < 8; k++) {
        int m;
        for (m = 0; m < g_object_manager_66db74->counts[k]; m++) {
            TRect* rc = &g_object_manager_66db74->rects[k][m];
            int color = g_object_manager_66db74->colors[k][m];
            int l = rc->left - g_77221c;
            int t = rc->top - g_772220;
            int rr = rc->right - g_77221c;
            int b = rc->bottom - g_772220;
            g_7407b0->Add_5DC8F0(5, (t + b) >> 1, l, t, rr, b, 0, 0, 0, 0, 0xb, color, -1);
        }
    }

    g_7407ac = 0;
    this->left -= dx;
    this->top -= dy;
    this->right -= dx;
    this->bottom -= dy;

    for (i = 0; i < this->f34c->f68; i++) {
        V5D_Node* n;
        for (n = this->f34c->f58[i]; n; n = n->next) {
            int layer = n->f10;
            V5D_Node* tail = this->f34c->f60[layer];
            if (!tail)
                this->f34c->f5c[layer] = n;
            else
                tail->link = n;
            this->f34c->f60[layer] = n;
        }
    }

    if (last_clip) {
        this->f18c->SetRect_522FF0(this->left, this->top, this->right, this->bottom);
        this->f190->SetRect_522FF0(this->left, this->top, this->right, this->bottom);
    }
    sub_6199C0(this->table_108->f7c->f28->f8);

    for (k = 0; k <= 5; k++) {
        V5D_Node* n;
        for (n = this->f34c->f5c[k]; n; n = n->link) {
            if (n->b2c)
                continue;
            V5D_Clip* cl = this->f18c;
            sub_619820(this->f338->fc0, cl->f3c, cl->f40, cl->f58, cl->f60, cl->f5c, cl->f64);
            sub_619860(n->f28);
            V5D_Shape* s = n->fc;
            sub_619BC0(n->f20, n->f14, n->f18, s->f10, s->f14, s->f0, s->f4, n->f1c & 0xfffe);
            cl = this->f190;
            sub_619820(this->f338->fc0, cl->f3c, cl->f40, cl->f58, cl->f60, cl->f5c, cl->f64);
            sub_619BC0(n->f20, n->f14, n->f18, s->f10, s->f14, s->f0, s->f4, n->f1c | 1);
        }
    }

    if (g_mouse_pointer_66db7c)
        g_mouse_pointer_66db7c->Tick_48B5B0();
    int hit_id = 0;
    int pick_a = 0;
    int pick_b = 0;
    if (g_game_6645c4->gameMode_1D8 == 4 && this->f78 && g_mouse_pointer_66db7c->Enabled_48A860()) {
        unsigned long t0 = timeGetTime();
        if (Mouse_5D95E0(pt, -dx, -dy)) {
            int tile_id = Tile_5D9680(pt[0], pt[1], &tx, &ty);
            int found = 0;
            unsigned long t1 = timeGetTime();
            if (this->player_10c->f24c > 0) {
                int dummy;
                V5D_Hit* hit = Hit_130(pt[0], pt[1], &dummy, -1, found, found, found, 1);
                if (hit) {
                    hit_id = hit->f4;
                    found = 1;
                    g_772248 = found;
                    goto picked;
                }
                if (g_772248) {
                    g_65e578 = this->f354;
                    g_77223c = t0;
                    g_772240 = pt[0] + dx;
                    g_772244 = pt[1] + dy;
                    g_772248 = 0;
                }
            }
            {
                if (Pick_5E1A50(0x29, 2, pt[0], pt[1], &out, 0, 0) == 0x34) {
                    found = 1;
                    hit_id = out.fc->f4;
                }
            }
        picked:
            g_game_6645c4->Add_41C800(0x11, timeGetTime() - t1);
            if (!found)
                found = Find_5DA140(this->f34c, pt[0], pt[1], 10, 0x28, &hit_id);
            this->player_10c->Pick_B0(found, hit_id, tile_id, tx, ty, &pick_a, &pick_b);
            g_mouse_pointer_66db7c->Set_48B420(pick_a);
            this->f350 = found;
            this->f360 = pick_b;
            if (found)
                this->f354 = hit_id;
            else
                this->f354 = 0x80000000;
        }
    }

    V5D_ObjNode* on;
    for (on = this->f58; on; on = on->next) {
        V5D_Obj* o = on->obj;
        if (o->f6c && o->f38) {
            o->GetRect_C8(&rc);
            int l = rc.left - dx;
            int t = rc.top - dy;
            int rr = rc.right - dx;
            int b = rc.bottom - dy;
            if (l < 0)
                l = 0;
            if (t < 0)
                t = 0;
            V5D_Node* nn = this->f34c->Add_5DC8F0(3, b, l, t, rr, b, 0, 0, 0, 0, 0x1e, o->fe4, 0);
            if (nn) {
                V5D_Node* tail = this->f34c->f60[30];
                if (!tail)
                    this->f34c->f5c[30] = nn;
                else
                    tail->link = nn;
                this->f34c->f60[30] = nn;
            }
        }
    }

    if (!this->b146) {
        for (i = 0; i < this->f338->f1c; i++)
            this->f194->ClipSpan_5230F0(0, this->f338->f18 - 1, i);
        this->f348->Clear_5DCBB0();
    } else {
        this->f194->Merge_5239A0(this->f18c, this->f190);
        if (this->f2b4) {
            if (this->f2bc >= 0) {
                for (i = this->f2c0; i <= this->f2c8; i++)
                    this->f194->ClipSpan_5230F0(this->f2bc, this->f2c4, i);
            }
            if (this->f2b8 && this->f2cc >= 0) {
                for (i = this->f2d0; i <= this->f2d8; i++)
                    this->f194->ClipSpan_5230F0(this->f2cc, this->f2d4, i);
            }
        }
        int bi;
        int size;
        for (bi = 0; bi < this->f34c->f68; bi++) {
            V5D_Node* n;
            V5D_Node* m;
            for (n = this->f34c->f58[bi]; n; n = n->next) {
                if (n->f10 < 6)
                    continue;
                m = this->f348->f58[bi];
                size = n->b2c ? 0x44 : 0x24;
                int found = 0;
                for (; m; m = m->next) {
                    if (memcmp(&n->fc, &m->fc, size) == 0) {
                        m->b2c = 0xff;
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    if (!n->b2c)
                        this->f194->Span_5234B0(n->f20, (int)n->fc, n->f14, n->f18, (n->f1c >> 1) & 1);
                    else
                        ((RGE_View*)this)->Dirty_5D8340((ViewOutline*)n, (TClipSpan*)this->f194);
                }
            }
            for (n = this->f348->f58[bi]; n; n = n->next) {
                if (n->f10 < 6)
                    continue;
                if (n->b2c == 0xffffffff)
                    continue;
                m = this->f34c->f58[bi];
                size = n->b2c ? 0x44 : 0x24;
                int found2 = 0;
                for (; m; m = m->next) {
                    if (memcmp(&m->fc, &n->fc, size) == 0) {
                        found2 = 1;
                        break;
                    }
                }
                if (!found2) {
                    if (!n->b2c)
                        this->f194->Span_5234B0(n->f20, (int)n->fc, n->f14, n->f18, (n->f1c >> 1) & 1);
                    else
                        ((RGE_View*)this)->Dirty_5D8340((ViewOutline*)n, (TClipSpan*)this->f194);
                }
            }
        }
    }

    this->left += dx;
    this->top += dy;
    this->right += dx;
    this->bottom += dy;
    this->f338->Blit_460BF0(this->render_area_20, this->left, this->top, &this->f338->f28, this->f194->f3c);
    ((RGE_View*)this)->Post_5D8280();
    this->left -= dx;
    this->top -= dy;
    this->right -= dx;
    this->bottom -= dy;

    V5D_Clip* cl = this->f194;
    sub_619820(this->f340, cl->f3c, cl->f40, cl->f58, cl->f60, cl->f5c, cl->f64);
    this->render_area_20->cur_clip_spans_d0 = this->f194;
    sub_619940(g_65e3c7, (unsigned char)g_65e3c8);
    sub_619980(0, 0);

    for (k = 6; k <= 40; k++) {
        V5D_Node* n;
        for (n = this->f34c->f5c[k]; n; n = n->link) {
            if (!n->b2c) {
            int flags = n->f1c & 0xffc;
            int tint = 0;
            if (flags) {
                if ((flags & 4) == 4)
                    sub_619780(0xffffff, 0, 0xffff00ff, 0);
                if ((flags & 8) == 8) {
                    int v = (flags >> 4) & 0xff;
                    int v2 = (v << 16) | v;
                    sub_619780(0xff00ff00, v2, 0xff00ff, v2 << 8);
                }
                tint = 1;
            }
            sub_619860(n->f28);
            V5D_Shape* s = n->fc;
            sub_619BC0(n->f20, n->f14, n->f18, s->f10, s->f14, s->f0, s->f4, n->f1c & 3);
            if (tint)
                sub_619780(0xff00ff, 0, 0xff00ff00, 0);
            if (n->f40) {
                int limit = s->f1c + n->f18;
                int ny = n->f10;
                int jj;
                for (jj = 0; jj < this->f34c->f74; jj++) {
                    int fr = n->f40->Frame_51F360(n->f44);
                    sub_61B1A0(fr, n->f14, n->f18);
                    V5D_Node* m = this->f34c->f6c[jj];
                    if (m) {
                        V5D_Shape* ms = m->fc;
                        if (ms->f1c + m->f18 <= limit && m->f10 <= ny) {
                            sub_619940(m->f48, m->f48);
                            sub_61B1E0(m->f20, m->f14, m->f18, ms->f10, ms->f14, ms->f0, ms->f4, m->f1c & 3);
                        }
                    }
                }
            }
            } else
                Draw_5D8650(n, this->render_area_20);
        }
    }

    sub_619980(-1, -1);
    this->render_area_20->Unlock_45FE10("view::view_function_terrain");
    this->render_area_20->cur_clip_spans_d0 = this->render_area_20->clip_spans_cc;
    V5D_List* tmp = this->f348;
    this->f348 = this->f34c;
    this->f34c = tmp;
    return 0;
#else
    return 0;
#endif
}
