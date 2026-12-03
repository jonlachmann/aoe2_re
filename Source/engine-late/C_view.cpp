#include "C_view.hpp"
#include "ui/C_pnl_edit.hpp"
#include "ui/T51E7F0Entry.hpp"
#include "gfx/TDrawArea.hpp"
#include "sim/C_cluster_522EB0.hpp"   // TClipSpan
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4

extern "C" __declspec(dllimport) void* __stdcall GetStockObject(int i);
extern "C" __declspec(dllimport) void* __stdcall CreatePen(int style, int width, unsigned long color);
extern int __cdecl sprintf_5FCE14(char* dst, const char* fmt, char* s);
extern void* __cdecl calloc_5F8FF0(int n, int size);
extern struct ViewMousePtr* g_66db7c;

// 0x5D2410 — view setup: base panel setup (0x4A0460), clear the cursor/origin,
// GDI objects, the water shape, tile spans (0x5D25C0), the per-level hit pools
// and the rest (0x5D28D0). The "%s.shp" name is formatted but unused.
MATCH_FUNC(0x5D2410)
int C_view::Setup_5D2410(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8,
                         char* name)
{
    char path[260];
    int i;

    ((C_vt621F6C*)this)->M_4A0460(a1, a2, a3, a4, a5, a6, a7);
    this->cursor = 0;
    this->f104 = a8;
    this->start_x = 0;
    this->start_y = 0;
    this->start_tx = 0;
    this->start_ty = 0;
    this->last_x = -9999.0f;
    this->last_y = -9999.0f;
    this->mode = 0;
    this->f15c = GetStockObject(6);
    this->f160 = CreatePen(0, 1, 0xff);
    this->f164 = GetStockObject(5);
    sprintf_5FCE14(path, "%s.shp", name);
    this->f168 = new T51E7F0Entry("g_wtr.slp", 0x3a9a);
    this->Sub_5D25C0();
    for (i = 0; i < 5; i++) {
        this->hit_pool[i] = (ViewHit*)calloc_5F8FF0(0x40, 0x14);
        this->hit_used[i] = 0;
    }
    this->Sub_5D28D0();
    return 1;
}

// 0x5D2590 — slot +0xD0 (focus): base body, then tell the mouse pointer.
MATCH_FUNC(0x5D2590)
void C_view::Focus_5D2590(int on)
{
    ((C_vt621F6C*)this)->Focus_4A1E20(on);
    if (g_66db7c)
        g_66db7c->M_48A850(this->f78);
}

// 0x5D2DA0 — build the 256-entry edge tables: bits 0..3 of i are the side
// neighbours, bits 4..7 the corners (a corner clears its two sides). The
// sides give shapes 0x13/0x12/0x10/0x11, the corner nibble one more shape;
// +0x8A4[i] is the bit mask of the shapes, +0x8A8[i*4..] the list.
// WIP: logic and frame match; register allocation differs: the original keeps
// b0 in memory ([esp+0x13]) and uses ebx as a zero register for the corner
// clears (cmp al,bl / mov [..],bl, list fill via bl=0xFF); ours enregisters b0
// in bl. Tried: char/bool/int flags, ~100 declaration orders, ternary/chained/
// ==1 clear forms, list declared first/last (scratch brute force).
WIP_FUNC(0x5D2DA0)
void C_view::BuildEdges_5D2DA0()
{
    edge_mask_8a4 = (int*)operator new(0x400);
    edge_list_8a8 = (unsigned char*)operator new(0x400);
    for (int i = 0; i < 256; i++)
    {
        unsigned char b0 = i & 1;
        unsigned char b1 = ((unsigned)i >> 1) & 1;
        unsigned char b2 = ((unsigned)i >> 2) & 1;
        unsigned char b3 = ((unsigned)i >> 3) & 1;
        unsigned char b4 = ((unsigned)i >> 4) & 1;
        unsigned char b5 = ((unsigned)i >> 5) & 1;
        unsigned char b6 = ((unsigned)i >> 6) & 1;
        unsigned char b7 = ((unsigned)i >> 7) & 1;
        if (b4) { b0 = 0; b1 = 0; }
        if (b5) { b1 = 0; b2 = 0; }
        if (b6) { b2 = 0; b3 = 0; }
        if (b7) { b3 = 0; b0 = 0; }
        unsigned char list[4];
        list[0] = 0xff;
        list[1] = 0xff;
        list[2] = 0xff;
        list[3] = 0xff;
        int n = 0;
        if (b0) list[n++] = 0x13;
        if (b1) list[n++] = 0x12;
        if (b2) list[n++] = 0x10;
        if (b3) list[n++] = 0x11;
        switch ((i >> 4) & 0xf)
        {
        case 1: list[n++] = 0xc; break;
        case 2: list[n++] = 4; break;
        case 3: list[n++] = 0x17; break;
        case 4: list[n++] = 0; break;
        case 5: list[n++] = 0x15; break;
        case 6: list[n++] = 0x19; break;
        case 7: list[n++] = 0x1d; break;
        case 8: list[n++] = 8; break;
        case 9: list[n++] = 0x16; break;
        case 10: list[n++] = 0x14; break;
        case 11: list[n++] = 0x1c; break;
        case 12: list[n++] = 0x18; break;
        case 13: list[n++] = 0x1b; break;
        case 14: list[n++] = 0x1a; break;
        case 15: list[n++] = 0x1e; break;
        }
        int mask = 0;
        for (int j = 0; j < n; j++)
            mask |= 1 << list[j];
        edge_mask_8a4[i] = mask;
        for (int k = 0; k < 4; k++)
            edge_list_8a8[i * 4 + k] = list[k];
    }
}

// 0x5D3B30 — slot +0x0C (set position/size): base body, recompute the tile
// grid and the back buffer, rebuild the three clip spans, clip the pointer.
MATCH_FUNC(0x5D3B30)
void C_view::SetPos_5D3B30(int x, int y, int w, int h)
{
    ((C_vt621F6C*)this)->M_4A0630(x, y, w, h);
    this->Sub_5D3F00();
    this->Sub_5D3CF0();
    this->last_x = -9999.0f;
    this->last_y = -9999.0f;
    delete (TClipSpan*)this->f18c;
    delete (TClipSpan*)this->f190;
    delete (TClipSpan*)this->f194;
    this->f18c = (int)new TClipSpan(w, h);
    this->f190 = (int)new TClipSpan(w, h);
    this->f194 = (int)new TClipSpan(w, h);
    if (g_66db7c && w > 0 && h > 0) {
        g_66db7c->M_48A890(x, y, x + w, y + h);
        g_66db7c->M_48A840(1);
    }
    ((ViewVt*)this)->SetRedraw_20(2);
}

// 0x5D3CF0 — (re)create the "Terrain Buffer" back buffer at the panel size
// and the two 0x7C draw lists. Returns whether the buffer exists.
MATCH_FUNC(0x5D3CF0)
int C_view::Sub_5D3CF0()
{
    if (this->pnl_wid == 0 && this->pnl_hgt == 0)
        return 1;
    if (this->back == 0) {
        this->back = (ViewDrawArea*)new TDrawArea("Terrain Buffer", 0);
        if (this->back)
            ((TDrawArea*)this->back)->M_45FB60((int)this->render_area->sys, this->pnl_wid,
                                               this->pnl_hgt, 1, 0);
    }
    if (this->back && this->pnl_hgt > 0) {
        ((TDrawArea*)this->back)->SetSize_45FED0(this->pnl_wid, this->pnl_hgt, 1);
        this->buf_x = 0;
        this->buf_y = 0;
        this->back->SetOrigin_460570(0, 0);
        delete this->f348;
        delete this->f34c;
        int h = this->pnl_hgt + 0x1c2;
        this->f348 = new ViewOverlay(h * 2, h, 0x50, -200, this->pnl_hgt + 0xf9, 0x28);
        this->f34c = new ViewOverlay(h * 2, h, 0x50, -200, this->pnl_hgt + 0xf9, 0x28);
        this->f348->SetClip_5DC6A0(0, 0, this->pnl_wid - 1, this->pnl_hgt - 1);
        this->f34c->SetClip_5DC6A0(0, 0, this->pnl_wid - 1, this->pnl_hgt - 1);
    }
    return this->back != 0;
}

// 0x5D3F00 — tile grid: columns/rows that fit the panel and the screen origin
// of the centre tile; all zero while hidden or without tile sizes. The
// centre clears follow the divisions so the zero lands in ebx.
MATCH_FUNC(0x5D3F00)
void C_view::Sub_5D3F00()
{
    if (this->f70 == 0 || this->tile_w == 0 || this->tile_h == 0) {
        this->rows = 0;
        this->cols = 0;
        this->org_x = 0;
        this->org_y = 0;
        this->centre_tx = 0;
        this->centre_ty = 0;
        this->centre_sx = 0;
        this->centre_sy = 0;
        return;
    }
    this->cols = this->pnl_wid / this->tile_w;
    this->rows = this->pnl_hgt / this->tile_h;
    this->centre_sx = 0;
    this->centre_sy = 0;
    this->org_x = this->pnl_wid / 2 - this->half_w + this->clip_left;
    this->org_y = this->pnl_hgt / 2 - this->half_h + this->clip_top;
}

MATCH_FUNC(0x5D3FE0)
void C_view::slot08_5D3FE0(int a)
{
    ((C_pnl_edit*)this)->Hook_4A08C0(a);
    if (a == 2)
        f146 = 0;
}

// 0x5D4000 — attach the object table: take its map, register with it and copy
// the tile metrics, then recompute the grid.
MATCH_FUNC(0x5D4000)
void C_view::SetTable_5D4000(ViewObjTable* t)
{
    this->f108 = t;
    if (t) {
        this->map = t->map;
        this->map->M_47C850();
        this->map->M_482D90(this);
        this->tile_w = this->map->f8eae;
        this->tile_h = this->map->f8eb0;
        this->half_w = this->map->f8eb4;
        this->half_h = this->map->f8eb2;
        this->elev_h = this->map->f8eb6;
        this->Sub_5D3F00();
    } else {
        this->map = 0;
        this->tile_w = 0;
        this->tile_h = 0;
        this->half_w = 0;
        this->half_h = 0;
        this->elev_h = 0;
        this->Sub_5D3F00();
    }
}

// 0x5D40C0 — set the world, force a re-centre and a full redraw.
MATCH_FUNC(0x5D40C0)
void C_view::SetWorld_5D40C0(ViewWorld* w)
{
    this->world = w;
    this->last_x = -9999.0f;
    this->last_y = -9999.0f;
    ((ViewVt*)this)->SetRedraw_20(2);
}

// 0x5D40F0 — move the highlighted map rect: clear the old one, mark the new
// one (flag 0x10) unless in game state 0x15, redraw.
MATCH_FUNC(0x5D40F0)
void C_view::SetRect_5D40F0(int x0, int y0, int x1, int y1)
{
    if (this->map && g_6645c4->field_1DC != 0x15)
        this->map->M_47C740(this->f148, this->f14c, this->f150, this->f154, 0);
    this->f148 = x0;
    this->f14c = y0;
    this->f150 = x1;
    this->f154 = y1;
    if (this->map && g_6645c4->field_1DC != 0x15)
        this->map->M_47C740(x0, y0, x1, y1, 0x10);
    ((ViewVt*)this)->SetRedraw_20(1);
}

// 0x5D4190 — the +0x148 map rect clamped into the map (0 when unset, all -1);
// sort orders the corners.
MATCH_FUNC(0x5D4190)
int C_view::GetRect_5D4190(int* x0, int* y0, int* x1, int* y1, int sort)
{
    *x0 = this->f148;
    *y0 = this->f14c;
    *x1 = this->f150;
    *y1 = this->f154;
    if (*x0 == -1 && *y0 == -1 && *x1 == -1 && *y1 == -1)
        return 0;
    if (*x0 < 0)
        *x0 = 0;
    else if (*x0 >= this->map->width)
        *x0 = this->map->width - 1;
    if (*y0 < 0)
        *y0 = 0;
    else if (*y0 >= this->map->height)
        *y0 = this->map->height - 1;
    if (*x1 < 0)
        *x1 = 0;
    else if (*x1 >= this->map->width)
        *x1 = this->map->width - 1;
    if (*y1 < 0)
        *y1 = 0;
    else if (*y1 >= this->map->height)
        *y1 = this->map->height - 1;
    if (sort) {
        int a = *x0;
        int b = *y0;
        int c = *x1;
        int d = *y1;
        *x0 = a < c ? a : c;
        *y0 = b < d ? b : d;
        *x1 = a > c ? a : c;
        *y1 = b > d ? b : d;
    }
    return 1;
}

extern int g_74079c;

extern int g_77222c;
extern int g_772228;
extern ViewMousePtr* g_66db7c;
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4

// 0x5D46C0 — view::draw: redraw the map view. With nothing cached (+0x108 == 0)
// just clears the panel. Otherwise re-centres (0x5D4DC0) and, when the cached
// back buffer (+0x338) is still valid and the origin moved, scrolls it by the
// 8-aligned pixel delta, advances the ring-buffer origin (+0x2E4/+0x2E8) and
// records the up-to-two exposed strips as dirty rects (+0x2B4..+0x2DC).
// Catalog size 1247 is short: the body runs to 0x5D4DA6 (+ switch tables).
// WIP: register allocation in the delta/align block — original dy in bx, dx in cx,
// zero in edi (ours dx/dy in ax/dx), old_tx/old_sx in bx/esi (ours si/ebx), dst at
// [esp+0x40] (ours 0x50). The scroll stores go through int* so pnl_wid/pnl_hgt are
// re-read in the branches as in the original. Tail from the 460D40 call on matches.
WIP_FUNC(0x5D46C0)
void C_view::Draw_5D46C0()
{
    ViewRect r2;
    ViewRect src;
    ViewRect r1;
    ViewRect dst;

    g_77222c = 0;
    if (this->f108 == 0) {
        ((ViewVt*)this)->BeginDraw_28(0);
        this->render_area->Fill_460180(&this->render_rect, this->bg_color);
        ((ViewVt*)this)->EndDraw_2c();
        return;
    }

    short old_ty = this->start_ty;
    short old_x = this->start_x;
    short old_y = this->start_y;
    short old_tx = this->start_tx;
    ((ViewList*)this->f18c)->Sub_523060();
    ((ViewList*)this->f190)->Sub_523060();
    ((ViewList*)this->f194)->Sub_523060();
    int old_sx = this->scroll_x;
    int old_sy = this->scroll_y;
    this->dirty2 = 0;
    this->dirty1 = 0;
    this->Sub_5D4DC0();
    ((ViewVt*)this)->BeginDraw_28(0);

    if (this->f146 == 1 &&
        (this->start_tx != old_tx || this->start_ty != old_ty ||
         this->start_x != old_x || this->start_y != old_y)) {
        short dx = this->scroll_x - old_sx;
        short dy = this->scroll_y - old_sy;
        if (dx != 0 || dy != 0) {
            dst.left = 0;
            dst.right = this->pnl_wid - 1;
            dst.top = 0;
            dst.bottom = this->pnl_hgt - 1;
            src.right = dst.right + dx;
            src.left = dst.left + dx;
            src.top = dst.top + dy;
            src.bottom = dst.bottom + dy;
            if (src.bottom < dst.top || src.right < dst.left ||
                dst.bottom < src.top || dst.right < src.left) {
                this->f146 = 0;
            } else {
                int adj;
                int* psx = &this->scroll_x;
                int* psy = &this->scroll_y;
                int w;
                int h;
                if (dx & 7) {
                    adj = src.left;
                    if (dx <= 0)
                        adj = src.left + 7;
                    adj = (adj & ~7) - src.left;
                    dx += adj;
                    *psx += adj;
                }
                if (dy & 7) {
                    adj = src.top;
                    if (dy <= 0)
                        adj = src.top + 7;
                    adj = (adj & ~7) - src.top;
                    dy += adj;
                    *psy += adj;
                }
                if (dx >= 0) {
                    src.left = 0;
                    dst.left = dx;
                    w = this->pnl_wid - dx;
                    dst.right = dst.left + w - 1;
                    src.right = src.left + w - 1;
                } else {
                    dst.left = 0;
                    src.left = -dx;
                    w = this->pnl_wid + dx;
                    dst.right = dst.left + w - 1;
                    src.right = src.left + w - 1;
                }
                if (dy >= 0) {
                    src.top = 0;
                    dst.top = dy;
                    h = this->pnl_hgt - dy;
                    dst.bottom = dst.top + h - 1;
                    src.bottom = src.top + h - 1;
                } else {
                    dst.top = 0;
                    src.top = -dy;
                    h = this->pnl_hgt + dy;
                    dst.bottom = dst.top + h - 1;
                    src.bottom = src.top + h - 1;
                }

                if (this->render_area->sys->f3c != 1 && this->render_area->fe8 != 0) {
                    this->Sub_5D42B0(&dst, &src, dx, dy);
                    if (g_66db7c != 0)
                        g_66db7c->Sub_48B5B0();
                    if (this->f2ec != 0)
                        this->Sub_5D45E0(0);
                } else {
                    this->render_area->Scroll_460D40(&dst, &src, dx, dy,
                                                     this->clip_left, this->clip_top);
                    this->f2ec = 0;
                }
                this->f348->Scroll_5DCA40(dx, dy);

                this->buf_x += dx;
                if (this->buf_x >= this->back->width) {
                    if (this->back->Lock_45FD90("view::draw", 1)) {
                        memcpy(this->back->rows[0],
                               this->back->rows[this->back->height - 1] + this->back->width,
                               this->buf_x - dx);
                        this->buf_x -= this->back->width;
                        this->buf_y++;
                        if (this->buf_y >= this->back->height)
                            this->buf_y = 0;
                        this->back->Unlock_45FE10("view::draw");
                    }
                } else if (this->buf_x < 0) {
                    if (this->back->Lock_45FD90("view::draw2", 1)) {
                        this->buf_x += this->back->width;
                        this->buf_y--;
                        if (this->buf_y < 0)
                            this->buf_y = this->back->height - 1;
                        memcpy(this->back->rows[this->back->height - 1] + this->back->width,
                               this->back->rows[0], this->buf_x);
                        this->back->Unlock_45FE10("view::draw3");
                    }
                }
                this->buf_y += dy;
                if (this->buf_y < 0)
                    this->buf_y += this->back->height;
                if (this->buf_y >= this->back->height)
                    this->buf_y -= this->back->height;
                this->back->SetOrigin_460570(this->buf_x, this->buf_y);

                if (src.left == 0) {
                    if (src.right == this->pnl_wid - 1) {
                        r1.left = -1;
                        if (src.top == 0) {
                            if (src.bottom == this->pnl_hgt - 1) {
                                r2.left = -1;
                            } else {
                                r2.left = 0;
                                r2.top = src.bottom + 1;
                                r2.right = this->pnl_wid - 1;
                                r2.bottom = this->pnl_hgt - 1;
                            }
                        } else {
                            r2.left = 0;
                            r2.top = 0;
                            r2.right = this->pnl_wid - 1;
                            r2.bottom = src.top - 1;
                        }
                    } else {
                        r1.left = src.right + 1;
                        r1.top = 0;
                        r1.right = this->pnl_wid - 1;
                        r1.bottom = this->pnl_hgt - 1;
                        if (src.top == 0) {
                            if (src.bottom == this->pnl_hgt - 1) {
                                r2.left = -1;
                            } else {
                                r2.left = 0;
                                r2.top = src.bottom + 1;
                                r2.right = src.right;
                                r2.bottom = this->pnl_hgt - 1;
                            }
                        } else {
                            r2.left = 0;
                            r2.top = 0;
                            r2.right = src.right;
                            r2.bottom = src.top - 1;
                        }
                    }
                } else {
                    r1.left = 0;
                    r1.top = 0;
                    r1.right = src.left - 1;
                    r1.bottom = this->pnl_hgt - 1;
                    if (src.top == 0) {
                        if (src.bottom == this->pnl_hgt - 1) {
                            r2.left = -1;
                        } else {
                            r2.left = src.left;
                            r2.top = src.bottom + 1;
                            r2.right = this->pnl_wid - 1;
                            r2.bottom = this->pnl_hgt - 1;
                        }
                    } else {
                        r2.left = src.left;
                        r2.top = 0;
                        r2.right = this->pnl_wid - 1;
                        r2.bottom = src.top - 1;
                    }
                }
                if (r1.left != -1) {
                    this->back->Fill_460360(&r1, 0);
                    this->dirty1 = 1;
                    this->dirty1_rect = r1;
                }
                if (r2.left != -1) {
                    this->back->Fill_460360(&r2, 0);
                    if (r1.left != -1) {
                        this->dirty2 = 1;
                        this->dirty2_rect = r2;
                    } else {
                        this->dirty1 = 1;
                        this->dirty1_rect = r2;
                    }
                }
            }
        }
    }

    if (g_66db7c != 0)
        g_66db7c->Sub_48B5B0();
    if (this->f2ec != 0)
        this->Sub_5D45E0(0);
    switch (g_6645c4->field_1DC) {
    case 9:
    case 10:
    case 19:
    case 22:
        this->Sub_5D5AB0();
        break;
    }
    if (this->f146 == 0) {
        this->buf_x = 0;
        this->buf_y = 0;
        this->back->SetOrigin_460570(this->buf_x, this->buf_y);
        this->back->Fill_460360(&this->back->rect_28, 0);
    }
    this->Sub_5D5050(10, this->back);
    this->f146 = 1;
    ((ViewVt*)this)->EndDraw_2c();
    g_772228++;
}

extern int g_77221c;
extern int g_772220;

// 0x5D4DC0 — re-centre the view when the world view centre (world+0x168/0x16C)
// moved: centre tile (+0x12E/+0x130), its screen origin (+0x126..+0x12C),
// scroll offset (+0xF8/+0xFC, mirrored to g_77221c/g_772220) and the top-left
// tile/pixel the diamond walk starts from (+0x132..+0x138).
// WIP: register allocation. The original keeps half_w/half_h in edi/ebx (ours
// bx/bp) and applies the start_ty -= a, -= b updates as separate memory RMWs.
// VC6 here folds a and b together. The FP part matches once the two products
// are separate locals (a1/a2); the `neg eax` and row-load scheduling differ by one slot.
// Original tail order: start_ty = centre_ty stored before centre_sy, then
// start_ty -= a (memory RMW), start_tx = centre_tx - a (in cx), start_tx += b /
// start_ty -= b (memory RMWs). Tried, all still fold a+b: that statement order,
// start_x before b, int a/b, half_w/half_h locals. Writing start_tx/ty through
// a short* stops the fold but VC6 then uses imul-from-memory (worse).
WIP_FUNC(0x5D4DC0)
void C_view::Sub_5D4DC0()
{
    ViewWorld* w = this->world;
    if (w == 0)
        return;
    if (w->view_x == this->last_x && w->view_y == this->last_y)
        return;
    this->centre_tx = (short)w->view_x;
    this->centre_ty = (short)w->view_y;
    float fx = w->view_x - this->centre_tx;
    float fy = w->view_y - this->centre_ty;
    this->last_x = w->view_x;
    this->last_y = w->view_y;
    fx *= 0.5f;
    fy *= 0.5f;
    this->org_x = this->pnl_wid / 2 + this->clip_left - this->half_w;
    this->org_y = this->pnl_hgt / 2 + this->clip_top - this->half_h;
    float a1 = this->tile_w * fy;
    float a2 = this->tile_w * fx;
    short ox = -(short)(a1 + a2);
    short oy = -(short)((short)(this->tile_h * fy - this->tile_h * fx) + this->half_h);
    this->org_x += ox;
    this->org_y += oy;
    ViewTile* t = &this->map->rows[this->centre_ty][this->centre_tx];
    this->scroll_x = t->sx - this->org_x;
    this->scroll_y = this->elev_h * t->elevation + t->sy - this->org_y;
    g_77221c = this->scroll_x;
    g_772220 = this->scroll_y;
    this->centre_sx = (this->centre_ty + this->centre_tx) * this->half_w + ox;
    this->centre_sy = (this->centre_ty - this->centre_tx) * this->half_h + oy;
    this->start_tx = this->centre_tx;
    this->start_ty = this->centre_ty;
    short a = this->cols / 2 + 2;
    this->start_tx -= a;
    this->start_ty -= a;
    short b = this->rows / 2 + 1;
    this->start_tx += b;
    this->start_ty -= b;
    this->start_x = this->org_x - this->half_w * a * 2;
    this->start_y = this->org_y - this->half_h * b * 2;
}

// 0x5D5BD0 — tile/object pick at screen (x, y) through the diamond walk
// 0x5D6140: zero the result (inline memset), run the walk with the result's
// fields as outs, then store the found object (0x34) or tile data (0x33).
#pragma intrinsic(memset)
MATCH_FUNC(0x5D5BD0)
char C_view::Pick_5D5BD0(unsigned char mode, unsigned char level, int x, int y, ViewPick* out,
                         ViewObject* sel)
{
    int pa[2];
    int pb[2];
    ViewObject* obj = (mode != 0x28) ? sel : 0;
    pb[0] = x;
    pb[1] = y;
    pa[0] = x;
    pa[1] = y;
    memset(out, 0, sizeof(ViewPick));
    char r = (char)this->Pick_5D6140(mode, level, (ViewPoint*)pb, (int)pa, (void**)&obj,
                                     &out->x, &out->y, &out->sx, &out->sy);
    if (r == 0x34)
        out->obj = obj;
    else if (r == 0x33)
        out->f10 = (int)obj;
    return r;
}
#pragma function(memset)

// 0x5D6140 — walk the visible diamond (rows x cols of tiles from the view
// origin at +0x132..+0x138) for pick/paint mode `mode` (+0x144): clears or
// counts terrain flags (modes 0xA/0xB/0xE), runs the cursor hooks (0x15/0x1E..
// 0x20), picks an object (0x29..0x2C via 0x5DA460), or hit-tests a tile
// (0x28/0x2A via 0x5DA370, 0x3C by tile coords). Returns 0x32 nothing,
// 0x33 tile, 0x34 object.
// WIP: one block-layout miss — the out-of-map block (mode 0x28/0x2A) is placed
// after the visible-A call in the original (and its 0x28 edge reuses the shared
// `vis = 0` block); VC6 here places it before the `vis != 0` test, 0x17 bytes
// longer. Everything else (registers, frame, switches) is identical.
WIP_FUNC(0x5D6140)
int C_view::Pick_5D6140(unsigned char mode_, unsigned char mode2_, ViewPoint* pt, int a4,
                        void** out_obj, float* out_x, float* out_y,
                        short* out_sx, short* out_sy)
{
    int tgt_x = 0;
    int tgt_y = 0;
    int min_x = 0;
    int min_y = 0;
    int max_x = 0;
    int max_y = 0;
    ViewObject* prev = 0;
    ViewObject* best = 0;
    int ra, rb;
    unsigned char result;
    short i;

    this->mode = mode_;
    this->mode2 = mode2_;
    if (mode_ == 10 && this->f104 != 0) {
        for (i = 0; i < this->map->num_terrains; i++)
            this->map->terrains[i].fd9 = 0;
    }
    this->world->rect_ac.Get_4AF0B0(&rb, &ra);

    result = 0x32;
    if (this->mode == 0x28 || this->mode == 0x3c || this->mode == 0x29 || this->mode == 0x2a ||
        this->mode == 0x2b || this->mode == 0x2c) {
        if (this->mode == 0x3c) {
            tgt_x = (int)*out_x;
            tgt_y = (int)*out_y;
        }
        *out_x = 0.0f;
        *out_y = 0.0f;
        *out_sx = 0;
        *out_sy = 0;
        if (this->mode == 0x29 || this->mode == 0x2a || this->mode == 0x2b || this->mode == 0x2c)
            prev = (ViewObject*)*out_obj;
        best = 0;
        *out_obj = 0;
    }

    if (this->mode == 0xe) {
        if (!Rect_5D4190(&min_x, &min_y, &max_x, &max_y, 1))
            return 0;
    }

    short row_x = this->start_x;
    short sy = this->start_y;
    short row_tx = this->start_tx;
    short row_ty = this->start_ty;
    short cols = this->cols + 4;
    short rows = (short)((this->rows + 6) * 2);
    short lim = cols;
    unsigned char state = 4;
    short row;
    for (row = 0; row < rows; row++) {
        short sx = row_x;
        short tx = row_tx;
        short ty = row_ty;
        short col;
        for (col = 0; col < lim; sx += this->tile_w, tx++, ty++, col++) {
            int inmap;
            unsigned char vis;
            ViewTile* tile;
            unsigned char terr;
            unsigned char elev;
            if (tx >= 0 && tx < this->map->width && ty >= 0 && ty < this->map->height) {
                inmap = 1;
                if (this->world->vis != 0 && this->map->f8ecd == 0) {
                    vis = this->world->vis->Get_5DDB50(tx, ty);
                    if (this->mode == 0x1e || this->mode == 0x1f)
                        vis = 0xf;
                } else {
                    vis = this->world->vis->Get_5DDB50(tx, ty);
                    if (vis == 0)
                        vis = 0x80;
                }
                if ((this->mode == 0xb &&
                     this->map->rows[ty][tx].f9 == this->map->rows[ty][tx].f7) ||
                    (vis != 0xf && vis != 0x80))
                    vis = 0;
            } else {
                inmap = 0;
                if (this->mode != 0x28 && this->mode != 0x2a)
                    continue;
                vis = 0;
            }
            if (vis == 0) {
                if (this->mode != 0xe && this->mode != 0x28 && this->mode != 0x3c && this->mode != 0x2a)
                    continue;
                if (!inmap) {
                    tile = 0;
                    terr = 0;
                    elev = 0;
                    goto have_tile;
                }
            }
            tile = &this->map->rows[ty][tx];
            terr = tile->terrain;
            elev = tile->elevation;
        have_tile:
            short tsy = (short)(sy - elev * this->elev_h);
            switch (terr) {
            case 2: case 6: case 8: case 10: case 14: case 15: case 16:
                tsy -= this->elev_h;
                break;
            }
            int clipped;
            if (sx > this->clip_right || tsy > this->clip_bottom ||
                sx + this->map->tile_sizes[terr].w <= this->clip_left ||
                tsy + this->map->tile_sizes[terr].h <= this->clip_top ||
                (this->mode == 0xe && (tx < min_x || tx > max_x || ty < min_y || ty > max_y)))
                clipped = 1;
            else
                clipped = 0;

            if (this->mode == 0xa || this->mode == 0x1e || this->mode == 0x1f || this->mode == 0x20 ||
                this->mode == 0x15 || this->mode == 0xb || this->mode == 0xe) {
                if (!clipped && (this->mode == 0xa || this->mode == 0xb || this->mode == 0xe)) {
                    ViewMap* map = this->map;
                    unsigned char t = tile->f5;
                    short r = map->terrains[t].f14c;
                    if (r != -1)
                        t = (unsigned char)r;
                    if (this->mode == 0xa && this->f104 != 0 && t < map->num_terrains)
                        map->terrains[t].fd9++;
                    if (this->mode == 0xb)
                        tile->f7 = tile->f9;
                }
                if (vis == 0xf || vis == 0x80) {
                    if (this->mode == 0x1e || this->mode == 0x1f || this->mode == 0x20 || this->mode == 0x15) {
                        if (this->mode == 0x1e) {
                            this->cursor->fd0 = this->f190;
                            g_74079c = 1;
                            this->cursor->fd0 = this->f18c;
                            g_74079c = 0;
                            this->cursor->fd0 = this->cursor->fcc;
                        }
                        if (this->mode == 0x1f) {
                            this->cursor->fd0 = this->f190;
                            g_74079c = 1;
                            this->cursor->fd0 = this->f18c;
                            g_74079c = 0;
                            this->cursor->fd0 = this->cursor->fcc;
                        }
                        if (this->mode == 0x20 || this->mode == 0x15)
                            g_74079c = 0;
                    }
                }
                continue;
            }

            if (vis == 0xf || vis == 0x80) {
                if (this->mode == 0x29 || this->mode == 0x2a || this->mode == 0x2b || this->mode == 0x2c) {
                    char flag;
                    if (vis == 0xf || (vis == 0x80 && this->map->f8ece == 0))
                        flag = 0;
                    else
                        flag = 1;
                    ViewObject* obj = Find_5DA460(tile, sx, sy, tx, ty, pt, a4, out_sx, out_sy, prev, flag);
                    if (obj != 0) {
                        if (this->mode == 0x2c) {
                            result = 0x34;
                        } else {
                            if (prev != 0 && obj == prev && result == 0x34) {
                                *out_obj = best;
                                return 0x34;
                            }
                            if (best == 0 || obj->f8->f95 >= best->f8->f95 ||
                                (best == prev && obj != prev)) {
                                best = obj;
                                *out_x = obj->f38;
                                *out_y = obj->f3c;
                                result = 0x34;
                            }
                        }
                    }
                }
            }
            if (this->mode == 0x28 || (this->mode == 0x2a && result == 0x32)) {
                if (Hit_5DA370(tile, sx, tsy, tx, ty, pt)) {
                    if (tile != 0) {
                        this->map->Sub_481410((short)(pt->x - sx), (short)(pt->y - tsy), tile, out_x, out_y);
                        *out_x += (float)tx;
                        *out_y += (float)ty;
                    } else {
                        *out_x = (float)tx;
                        *out_y = (float)ty;
                    }
                    *out_sx = sx;
                    *out_sy = tsy;
                    result = 0x33;
                    *out_obj = tile;
                }
            } else if (this->mode == 0x3c) {
                if (tx == (short)tgt_x && ty == (short)tgt_y) {
                    *out_x = (float)tx;
                    *out_y = (float)ty;
                    *out_sx = sx;
                    *out_sy = tsy;
                    *out_obj = tile;
                    return 0x33;
                }
            }
        }
        if (state == 1 && lim == cols)
            state = 2;
        switch (state) {
        case 1:
            lim++;
            row_x -= this->half_w;
            row_tx--;
            break;
        case 2:
            lim--;
            row_x += this->half_w;
            row_ty++;
            break;
        case 3:
            row_x -= this->half_w;
            state = 4;
            row_tx--;
            break;
        case 4:
            row_x += this->half_w;
            row_ty++;
            state = 3;
            break;
        }
        sy += this->half_h;
    }

    if (this->mode == 0xa) {
        for (i = 0; i < this->map->num_terrains; i++)
            this->map->terrains[i].fd8 = 0;
    }
    if ((this->mode == 0x29 || this->mode == 0x2a || this->mode == 0x2b) && result == 0x34)
        *out_obj = best;
    return result;
}

// 0x5D8990 — fog/explored edge shape of tile (c, r): one bit per 8-neighbour
// whose g_77227c[row][col] lacks `mask` (0x80 N/up row, 0x40 right, 0x20 down
// row, 0x10 left, 8/4/2/1 diagonals); off-map neighbours count when `edge`.
// Interior tiles take a straight-line fast path. Returns the shape index from
// the byte table at +0x1B4.
extern int* g_77227c[];
MATCH_FUNC(0x5D8990)
int C_view::Shape_5D8990(int x, int y, int w, int h, int mask, unsigned char edge)
{
#ifndef MATCHED_NATIVE
    int r = 0;
    if (x > 0 && y > 0 && x < w - 1 && y < h - 1) {
        r = (g_77227c[y - 1][x] & mask) ? r : 0x80;
        if (!(g_77227c[y][x + 1] & mask)) r |= 0x40;
        if (!(g_77227c[y + 1][x] & mask)) r |= 0x20;
        if (!(g_77227c[y][x - 1] & mask)) r |= 0x10;
        if (!(g_77227c[y - 1][x + 1] & mask)) r |= 8;
        if (!(g_77227c[y + 1][x + 1] & mask)) r |= 4;
        if (!(g_77227c[y + 1][x - 1] & mask)) r |= 2;
        if (!(g_77227c[y - 1][x - 1] & mask)) r |= 1;
        return (&span_set)[r];
    }
    if (x > 0) { if (!(g_77227c[y][x - 1] & mask)) r = 0x10; }
    else if (edge) r = 0x10;
    if (x < w - 1) { if (!(g_77227c[y][x + 1] & mask)) r |= 0x40; }
    else if (edge) r |= 0x40;
    if (y > 0) { if (!(g_77227c[y - 1][x] & mask)) r |= 0x80; }
    else if (edge) r |= 0x80;
    if (y < h - 1) { if (!(g_77227c[y + 1][x] & mask)) r |= 0x20; }
    else if (edge) r |= 0x20;
    if (x > 0 && y > 0 && !(g_77227c[y - 1][x - 1] & mask)) r |= 1;
    if (x > 0 && y < h - 1 && !(g_77227c[y + 1][x - 1] & mask)) r |= 2;
    if (x < w - 1 && y > 0 && !(g_77227c[y - 1][x + 1] & mask)) r |= 8;
    if (x < w - 1 && y < h - 1 && !(g_77227c[y + 1][x + 1] & mask)) r |= 4;
    return (&span_set)[r];
#else
    return 0;
#endif
}

// 0x5D95E0 — cursor position (client coords when windowed, 16-bit wrapped),
// offset by (dx, dy); 1 when it lies inside the clip rect +0x90..+0x9C.
struct ViewMousePt { int x; int y; };
extern "C" __declspec(dllimport) int __stdcall GetCursorPos(ViewMousePt* pt);
extern "C" __declspec(dllimport) int __stdcall ScreenToClient(void* hwnd, ViewMousePt* pt);
MATCH_FUNC(0x5D95E0)
int C_view::MouseIn_5D95E0(ViewMousePt* pt, int dx, int dy)
{
    GetCursorPos(pt);
    if (render_area->sys->windowed_3d == 1) {
        ScreenToClient(render_area->hwnd_04, pt);
        if (pt->x > 0x7fff)
            pt->x -= 0x10000;
        if (pt->y > 0x7fff)
            pt->y -= 0x10000;
    }
    pt->x += dx;
    pt->y += dy;
    if (pt->x >= clip_left && pt->x <= clip_right && pt->y >= clip_top && pt->y <= clip_bottom)
        return 1;
    return 0;
}

// 0x5D9680 — screen point (x, y) -> map tile (c, r) on the diamond grid.
// Estimate the tile from the pixel row/column, clamp it into the map, then
// walk along the diagonal against each candidate's screen box (0x5D9990)
// until the point lies inside a tile's per-row span ({?, lo, hi} rows at
// spans[idx][span_set]); if not, try the right/left neighbour (by which half
// of the tile column the point is in) and the one below/above. -1/-1 and 0
// when nothing contains it. The two bare int3s are `__asm int 3` asserts.
MATCH_FUNC(0x5D9680)
int C_view::Tile_5D9680(int x, int y, int* out_c, int* out_r)
{
#ifndef MATCHED_NATIVE
    int w = map->width;
    int h = map->height;
    int x0 = 0;
    *out_c = -1;
    *out_r = -1;
    int px = scroll_x - clip_left + x;
    int y0 = 0;
    int idx = 0;
    int py = scroll_y - half_h - clip_top + y;
    int x1, y1, off;
    if (px < 0 || px >= tile_w * w)
        return 0;
    int c = px / tile_w;
    int r = c;
    int right = px - tile_w * c >= tile_w >> 1;
    int d = py / tile_h;
    c -= d;
    r += d;
    while (r < 0 || c >= w)
    {
        c--;
        r++;
    }
    while (r >= h || c < 0)
    {
        c++;
        r--;
    }
    for (;;)
    {
        if (!Bounds_5D9990(c, r, &idx, &x0, &y0, &x1, &y1))
            __asm int 3
        if (px < x0 || px > x1)
            __asm int 3
        if (py < y0)
        {
            if (r == 0 || c == w - 1)
                break;
            c++;
            r--;
        }
        else if (py > y1)
        {
            if (r == h - 1 || c == 0)
                break;
            c--;
            r++;
        }
        else
        {
            off = py - y0;
            unsigned char* p = (unsigned char*)spans[idx][span_set].rows;
            if (px >= x0 + p[off * 3 + 1] && px <= x0 + p[off * 3 + 2])
            {
                *out_c = c;
                *out_r = r;
                return 1;
            }
            break;
        }
    }
    int c2, r2;
    if (right)
    {
        c2 = c + 1;
        r2 = r + 1;
    }
    else
    {
        c2 = c - 1;
        r2 = r - 1;
    }
    if (Bounds_5D9990(c2, r, &idx, &x0, &y0, &x1, &y1) == 1 && px >= x0 && px <= x1 &&
        py >= y0 && py <= y1)
    {
        off = py - y0;
        unsigned char* p = (unsigned char*)spans[idx][span_set].rows;
        if (px >= x0 + p[off * 3 + 1] && px <= x0 + p[off * 3 + 2])
        {
            *out_c = c2;
            *out_r = r;
            return 1;
        }
    }
    if (Bounds_5D9990(c, r2, &idx, &x0, &y0, &x1, &y1) == 1 && px >= x0 && px <= x1 &&
        py >= y0 && py <= y1)
    {
        off = py - y0;
        unsigned char* p = (unsigned char*)spans[idx][span_set].rows;
        if (px >= x0 + p[off * 3 + 1] && px <= x0 + p[off * 3 + 2])
        {
            *out_c = c;
            *out_r = r2;
            return 1;
        }
    }
    return 0;
#else
    return 0;
#endif
}

extern int __cdecl ShapeHit_51ECE0(unsigned char* data, TShpRow51E* row, int px, int y, char flip,
                                   char a6);
struct ViewHitOut {
    int id;
    short level;
    short prio;
    short s8;
    short sa;
};
extern ViewHitOut g_771f08[64];

// 0x5D9B00 — collect the queued shapes under screen point (x, y) on draw
// layers lo..hi (clamped to 0..40), within `slop` pixels. Each hit gets a
// level: 4 = only in the slop margin, 3 = in the box, 2/1 = on a shadow/colour
// pixel (0x51ECE0). Levels above max_level are dropped; per object id only
// the best level (then highest prio) is kept. Hits go into four prio-sorted
// lists (nodes from the +0x310 pools, 64 per level), then are flattened into
// 0x771F08[64]; returns the count (64 when full).
// Remaining diff: the 16 list/pool-clear stores use one zero register (edx)
// that VC6 keeps live into the object loop (`cmp esi,edx` instead of
// `test esi,esi`); the original clears with two zero registers (ecx for
// head/spare, edx for tail/hit_used) and no zero across the loop. Moving
// `x -= clip_left` above the clears fixes the loop but not the split.
// Also tried (no change): chained `spare[k] = tail[k] = 0`, a `ViewHit* nil`
// local for the pointer clears; a k-loop clear stays a loop (worse).
WIP_FUNC(0x5D9B00)
int C_view::Hits_5D9B00(int x, int y, int lo, int hi, int slop, int max_level, int need_id)
{
#ifndef MATCHED_NATIVE
    int found_level = 0;
    int count = 0;
    ViewHit* head[5];
    ViewHit* tail[5];
    ViewHit* spare[5];
    int k;
    if (slop < 0 || hi < lo)
        return 0;
    if (x < clip_left || x > clip_right || y < clip_top || y > clip_bottom)
        return 0;
    if (lo > 40 || hi < 0)
        return 0;
    if (lo < 0)
        lo = 0;
    if (hi > 40)
        hi = 40;
    y -= clip_top;
    spare[1] = 0;
    tail[1] = 0;
    spare[2] = 0;
    tail[2] = 0;
    spare[3] = 0;
    tail[3] = 0;
    spare[4] = 0;
    tail[4] = 0;
    head[1] = 0;
    hit_used[1] = 0;
    head[2] = 0;
    hit_used[2] = 0;
    head[3] = 0;
    hit_used[3] = 0;
    head[4] = 0;
    hit_used[4] = 0;
    x -= clip_left;
    for (int i = hi; i >= lo; i--)
    {
        for (ViewHitObj* o = f348->layers[i]; o; o = o->next)
        {
            if (o->hidden)
                continue;
            if (need_id && o->id < 0)
                continue;
            int l = o->l;
            int t = o->t;
            int r = o->r;
            int b = o->b;
            if (x < l - slop || y < t - slop || x > slop + r || y > slop + b)
                continue;
            int level = 4;
            if (x >= l && y >= t && x <= r && y <= b)
            {
                char flip;
                int dx;
                level = 3;
                if (o->flags & 2)
                {
                    dx = r - x;
                    flip = 1;
                }
                else
                {
                    dx = x - l;
                    flip = 0;
                }
                switch (ShapeHit_51ECE0(o->data, o->row, dx, y - t, flip, 0))
                {
                case 2:
                    level = 2;
                    break;
                case 3:
                    level = 1;
                    break;
                }
            }
            if (level > max_level)
                continue;
            int id = o->id;
            int prio = o->prio;
            ViewHit* f = 0;
            for (k = 1; k < 5; k++)
            {
                if (f)
                    break;
                for (ViewHit* e = head[k]; e; e = e->next)
                {
                    if (e->id == id)
                    {
                        found_level = k;
                        f = e;
                        break;
                    }
                }
            }
            if (f)
            {
                if (found_level < level)
                    continue;
                if (found_level == level && prio < f->prio)
                    continue;
                if (head[found_level] == f)
                    head[found_level] = f->next;
                if (tail[found_level] == f)
                    tail[found_level] = f->prev;
                if (f->next)
                    f->next->prev = f->prev;
                if (f->prev)
                    f->prev->next = f->next;
                f->next = spare[found_level];
                f->prev = 0;
                spare[found_level] = f;
            }
            ViewHit* n = spare[level];
            if (n)
                spare[level] = n->next;
            else
            {
                int used = hit_used[level];
                if (used == 64)
                    continue;
                n = &hit_pool[level][used];
                hit_used[level] = used + 1;
            }
            n->id = id;
            n->level = (short)level;
            n->prio = (short)prio;
            n->s8 = o->w14;
            n->sa = o->w18;
            n->next = 0;
            n->prev = 0;
            ViewHit** p = &head[level];
            ViewHit* cur = *p;
            if (cur == 0)
            {
                *p = n;
                tail[level] = n;
            }
            else
            {
                while (cur)
                {
                    if (prio >= cur->prio)
                    {
                        n->next = cur;
                        n->prev = cur->prev;
                        if (n->prev == 0)
                        {
                            *p = n;
                            cur->prev = n;
                        }
                        else
                        {
                            n->prev->next = n;
                            cur->prev = n;
                        }
                        break;
                    }
                    if (cur->next == 0)
                    {
                        cur->next = n;
                        n->prev = cur;
                        tail[level] = n;
                        break;
                    }
                    cur = cur->next;
                }
            }
        }
    }
    for (k = 1; k <= 4; k++)
    {
        for (ViewHit* e = head[k]; e; e = e->next)
        {
            g_771f08[count].id = e->id;
            g_771f08[count].level = e->level;
            g_771f08[count].prio = e->prio;
            g_771f08[count].s8 = e->s8;
            g_771f08[count].sa = e->sa;
            count++;
            if (count >= 64)
                return 64;
        }
    }
    return count;
#else
    return 0;
#endif
}

// 0x5DA140 — is screen point (x, y) on a solid pixel of a queued shape on
// draw layers hi..lo (clamped to 0..40)? Walks draw list `l` top layer first;
// a shape counts when 0x51ECE0 returns 3. Stores the last hit id of the first
// layer with a hit in *out and returns 1, else 0. `t` is read before the
// mirror test as in the original.
MATCH_FUNC(0x5DA140)
int C_view::Find_5DA140(ViewOverlay* l, int x, int y, int lo, int hi, int* out)
{
#ifndef MATCHED_NATIVE
    *out = 0;
    if (hi < lo)
        return 0;
    if (x < clip_left || x > clip_right || y < clip_top || y > clip_bottom)
        return 0;
    if (lo > 40 || hi < 0)
        return 0;
    if (lo < 0)
        lo = 0;
    if (hi > 40)
        hi = 40;
    int found = 0;
    for (int i = hi; i >= lo; i--)
    {
        for (ViewHitObj* o = l->layers[i]; o; o = o->next)
        {
            if (o->hidden || o->id == -1)
                continue;
            unsigned char flip;
            int dx;
            int t = o->t;
            if (o->flags & 2)
            {
                dx = o->r - x;
                flip = 1;
            }
            else
            {
                dx = x - o->l;
                flip = 0;
            }
            if (ShapeHit_51ECE0(o->data, o->row, dx, y - t, flip, 0) == 3)
            {
                *out = o->id;
                found = 1;
            }
        }
        if (found == 1)
            return 1;
    }
    return 0;
#else
    return 0;
#endif
}

// 0x5DB170 — slot +0xF0 hit query: nothing outside the panel (slot +0xCC);
// otherwise report the hovered id pair (+0x354/+0x360) or none (0, 0, -1).
MATCH_FUNC(0x5DB170)
int C_view::Hit_5DB170(int x, int y, int* a3, int* a4, int a5, int* a6, char* a7, int a8)
{
    if (!((ViewVt*)this)->Contains_cc(x, y))
        return 0;
    if (this->f360) {
        *a3 = this->f354;
        *a4 = this->f360;
        *a6 = this->f360;
    } else {
        *a3 = 0;
        *a4 = 0;
        *a6 = -1;
    }
    if (a7)
        *a7 = 0;
    return 1;
}

// 0x5E1A50 — object pick at screen (x, y) for modes 0x29/0x2A. 0x29: collect
// candidates through view slot 0x114 into the 0x771F08 hit list (0x5D9B00), map buildings to
// their owner id, move class-15 entries to the front, then pick: with no `sel`
// the best-scoring (slot 0xF8) selectable object, otherwise the object after
// `sel` (cycling) or the first one. 0x2A tries 0x29 with `any`, then falls back
// to the tile pick 0x5D5BD0(0x28). Returns 0x34 object, 0x32 nothing.
// The partition copies 20 bytes per 12-byte entry (sizeof(ViewPick)), as the original.
MATCH_FUNC(0x5E1A50)
char C_view::Pick_5E1A50(unsigned char mode, unsigned char level, int x, int y, ViewPick* out,
                         ViewObject* sel, int any)
{
    ViewObject* best;
    int count;
    int i;
    int j;
    int k;
    short bx;
    short by;
    ViewHitOut list[64];
    int scores[64];
    ViewObject* obj;

    bx = 0;
    by = 0;
    if (mode == 0x29) {
    out->x = 0;
    out->y = 0;
    out->sx = 0;
    out->sy = 0;
    out->obj = 0;
    out->f10 = 0;
    if (level == 0)
        count = ((ViewVt*)this)->Collect_114(x, y, 0, 0x28, 0xf, 4, 1);
    else
        count = ((ViewVt*)this)->Collect_114(x, y, 10, 0x1e, 0xf, 4, 1);
    if (count == 0)
        return 0x32;

    for (i = 0; i < count; i++) {
        if (g_771f08[i].id >= 0) {
            obj = this->f108->objs[g_771f08[i].id];
            if (obj != 0 && obj->f8->f4 == 0x50 && obj->f1c4 != 0)
                g_771f08[i].id = obj->f1c4->f4;
        }
    }

    j = 0;
    k = count - 1;
    for (i = count - 1; i >= 0; i--) {
        if (g_771f08[i].id >= 0 &&
            (obj = this->f108->objs[g_771f08[j].id]) != 0 &&
            obj->f8->f16 == 0xf) {
            memcpy(&list[j], &g_771f08[i], sizeof(ViewPick));
            j++;
        } else {
            memcpy(&list[k], &g_771f08[i], sizeof(ViewPick));
            k--;
        }
    }

    if (sel == 0) {
        int best_score;
        best = 0;
        by = 0;
        best_score = 0;
        bx = 0;
        for (i = 0; i < count; i++) {
            scores[i] = 0;
            if (list[i].id >= 0 && (obj = this->f108->objs[list[i].id]) != 0 &&
                obj->f48 < 7 && obj->f8->f95 >= level) {
                if (any != 0 || this->map->f8ecd != 0 ||
                    ((ViewVt*)this)->IsLocal_f4(obj) != 0 ||
                    ((ViewObjVt*)obj)->Kind_fc(this->world) == 0xf) {
                    int s = ((ViewVt*)this)->Score_f8(obj, list[i].level);
                    scores[i] = s;
                    if (s > best_score) {
                        bx = list[i].s8 + this->clip_left;
                        by = list[i].sa + this->clip_top;
                        best = obj;
                        best_score = s;
                    }
                }
            }
        }
        if (best != 0) {
            out->obj = best;
            out->sx = bx;
            out->sy = by;
            out->x = best->f38;
            out->y = best->f3c;
            return 0x34;
        }
    } else {
        int found = 0;
        best = 0;
        for (i = 0; i < count; i++) {
            if (list[i].id >= 0 && (obj = this->f108->objs[list[i].id]) != 0 &&
                obj->f48 < 7 && obj->f8->f95 >= level &&
                ((ViewVt*)this)->Score_f8(obj, list[i].level) > 0) {
                if (any != 0 || this->map->f8ecd != 0 ||
                    ((ViewVt*)this)->IsLocal_f4(obj) != 0 ||
                    ((ViewObjVt*)obj)->Kind_fc(this->world) == 0xf) {
                    if (obj == sel) {
                        found = 1;
                    } else if (found) {
                        best = obj;
                        bx = list[i].s8 + this->clip_left;
                        by = list[i].sa + this->clip_top;
                        break;
                    } else if (best == 0) {
                        best = obj;
                        bx = list[i].s8 + this->clip_left;
                        by = list[i].sa + this->clip_top;
                    }
                }
            }
        }
        if (found && best == 0) {
            best = sel;
            bx = list[i].s8 + this->clip_left;
            by = list[i].sa + this->clip_top;
        }
        if (best != 0) {
            out->obj = best;
            out->sx = bx;
            out->sy = by;
            out->x = best->f38;
            out->y = best->f3c;
            return 0x34;
        }
    }
    return 0x32;
    }
    if (mode == 0x2a &&
        this->Pick_5E1A50(0x29, level, x, y, out, sel, 1) == 0x34)
        return 0x34;
    return this->Pick_5D5BD0(0x28, level, x, y, out, sel);
}

// 0x5EA3A0 — +0x194 cached on first use (-1 = unset) from the game object's
// +0x9BE (0x4219E0). Called through player->+0x8C.
MATCH_FUNC(0x5EA3A0)
int C_view::Get194_5EA3A0()
{
    if (f194 == -1)
        f194 = g_6645c4->Get9BE_4219E0();
    return f194;
}

MATCH_FUNC(0x5EA410)
int C_view::M_5EA410(int unused)
{
    (void)unused;
    return 0;
}

// 0x5EA420 — object registered under `id` (negs[-id] for negative ids,
// objs[id] otherwise), or 0 when out of range.
MATCH_FUNC(0x5EA420)
ViewSlotObj* C_view::Get_5EA420(int id)
{
    if (id < 0) {
        int n = -id;
        if (n < max_negs)
            return negs[n];
    }
    if (id > -1 && id < max_objs && objs)
        return objs[id];
    return 0;
}

// 0x5EA470 — hand out the next free non-negative id (skipping used slots),
// or the fixed id while +0x8C is set.
MATCH_FUNC(0x5EA470)
int C_view::NextId_5EA470()
{
    if (!f8c) {
        while (max_objs - 1 >= next_id && objs[next_id])
            next_id++;
        return next_id++;
    }
    return fixed_id;
}

// 0x5EA4D0 — hand out the next negative id (counting down), or the fixed id
// while +0x8C is set (keeping the counter below it).
MATCH_FUNC(0x5EA4D0)
int C_view::NextNegId_5EA4D0()
{
    if (f8c) {
        if (fixed_id >= next_neg_id)
            return fixed_id;
        return next_neg_id = fixed_id - 1, fixed_id;
    }
    return next_neg_id--;
}

// 0x5EA510 — vtable slot +0x114: register object `o` under its id (+0x04).
// Ids >= 0 go to objs[id] (+0xAC, mirrored to g_772274), negative ids to
// negs[-id] (+0xB8); each table grows to max(2*cap, 1.1*id) via new/copy/
// zero-fill/delete. Replacing an existing id-slot with +0x8C set clears it and
// calls the old object's 0x527430. Returns 0 only when the allocation fails.
struct ViewSlotObj {
    char pad_00[4];
    int index;                    // +0x04
    void Sub_527430();
};
extern void* __cdecl sub_5F8F60(int n);
extern void __cdecl sub_5F90B0(void* p);
extern ViewSlotObj** g_772274;
MATCH_FUNC(0x5EA510)
int C_view::Add_5EA510(ViewSlotObj* o)
{
#ifndef MATCHED_NATIVE
    int idx = o->index;
    if (idx >= 0) {
        if (max_objs - 1 < idx) {
            int n = max_objs * 2;
            if (n < idx)
                n = (int)(idx * 1.1f);
            ViewSlotObj** p = (ViewSlotObj**)sub_5F8F60(n * 4);
            if (!p)
                return 0;
            int i;
            for (i = 0; i < max_objs; i++)
                p[i] = objs[i];
            for (; i < n; i++)
                p[i] = 0;
            sub_5F90B0(objs);
            objs = p;
            g_772274 = p;
            max_objs = n;
        }
        ViewSlotObj* old = objs[o->index];
        objs[o->index] = o;
        num_objs++;
        if (old && f8c) {
            f8c = 0;
            old->Sub_527430();
        }
    } else {
        idx = -idx;
        if (max_negs - 1 < idx) {
            int n = max_negs * 2;
            if (n < idx)
                n = (int)(idx * 1.1f);
            ViewSlotObj** p = (ViewSlotObj**)sub_5F8F60(n * 4);
            if (!p)
                return 0;
            int i;
            for (i = 0; i < max_negs; i++)
                p[i] = negs[i];
            for (; i < n; i++)
                p[i] = 0;
            sub_5F90B0(negs);
            negs = p;
            max_negs = n;
        }
        negs[idx] = o;
        num_negs++;
    }
    return 1;
#else
    return 0;
#endif
}
