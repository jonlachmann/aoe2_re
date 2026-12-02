// free_engine-late — engine-late region free functions migrated from
// Source/simple. Partial struct declarations travel with their bodies.
#include "Function.hpp"

MATCH_FUNC(0x5D0C60)
int __stdcall sub_5D0C60(int a1)
{
    int result = *(int*)(a1 + 40);
    if (result) {
        if (*(unsigned char*)(result + 72) == 7) {
            *(unsigned char*)(a1 + 46) = 2;
            *(int*)(a1 + 40) = 0;
        }
    }
    return result;
}

class S5D17B0Node {
public:
    char pad_00[0x30];
    S5D17B0Node* field_30;
};

class S5D17B0 {
public:
    char pad_00[4];
    S5D17B0Node* field_4;
    S5D17B0Node* Index_5D17B0(int index);
};

MATCH_FUNC(0x5D17B0)
S5D17B0Node* S5D17B0::Index_5D17B0(int index)
{
    int i = 0;
    S5D17B0Node* p = field_4;
    while (p != 0) {
        if (i == index)
            return p;
        p = p->field_30;
        ++i;
    }
    return 0;
}

class S5D17D0 {
public:
    char pad_00[0x10];
    unsigned char field_10;
    bool Check_5D17D0();
};
MATCH_FUNC(0x5D17D0)
bool S5D17D0::Check_5D17D0()
{
    if (this->field_10 == 2)
        return true;
    return false;
}

// 0x5D1F00 — last matching node value in a link chain.
class S5D1F00 {
public:
    char pad_00[5*4];
    int* head;                    // self[5]

    int Find_5D1F00(char a2);
};

MATCH_FUNC(0x5D1F00)
int S5D1F00::Find_5D1F00(char a2)
{
    int* v2 = this->head;
    int result;
    for (result = 0; v2; v2 = *(int**)((char*)v2 + 36)) {
        if (*(unsigned char*)((char*)v2 + 2) == (unsigned char)a2)
            result = *(int*)((char*)v2 + 24);
    }
    return result;
}

class S5D6120 {
public:
    char pad_00[0x122];
    void Get_5D6120(unsigned short* a, unsigned short* b);
};
MATCH_FUNC(0x5D6120)
void S5D6120::Get_5D6120(unsigned short* a, unsigned short* b)
{
    *a = *(unsigned short*)((char*)this + 0x122);
    *b = *(unsigned short*)((char*)this + 0x124);
}

// 0x5D6B70 — view::view_function_terrain (C_cluster_5D3A00 view class; vtable
// slots +0x10c/+0x110/+0x130 on this). Draws the visible terrain diamond row by
// row (fog/explored shapes 0x5D8990, tile blit 0x5D8B30, per-tile objects
// 0x482BB0/0x524810), the animation overlay list (+0x368), the selection/
// overlay rects (g_66db74), mouse picking, then diffs this frame's draw list
// (+0x34c) against the last one (+0x348) for dirty spans and swaps them.
// Struct names are local (V5D_*); layouts are only the fields this body uses.

#define V5D_VT_PAD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); \
    virtual void p##3(); virtual void p##4(); virtual void p##5(); virtual void p##6(); \
    virtual void p##7(); virtual void p##8(); virtual void p##9();

#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
#endif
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
#include "engine-late/V5D_App.hpp"
#include "engine-late/V5D_Pick.hpp"
#include "engine-late/V5D_Hit.hpp"
extern V5D_App* g_6645c4;
extern int g_77221c;
extern int g_772220;
#include "engine-late/V5D_View.hpp"

extern int __cdecl sub_5F90B0(int a1);
extern void __cdecl sub_5F90B0(void* p);   // overload: pointer callers
extern void* __cdecl sub_5F8F80(int size);

// 0x5D5050 — run one view function (10: terrain via 0x5D6B70, else 0x5D6140)
// on `area` (default +0x20) under a draw_view lock. When drawing into the
// cached back buffer (+0x338) the clip rect, start point and origin are shifted
// to the buffer origin for the call and restored afterwards.
MATCH_FUNC(0x5D5050)
void V5D_View::Run_5D5050(unsigned char fn, V5D_DrawArea* area)
{
    V5D_Rect r;
    if (area)
        this->f100 = area;
    else
        this->f100 = this->f20;
    if (this->f100 == (V5D_DrawArea*)this->f338) {
        r.left = this->left;
        r.top = this->top;
        r.right = this->right;
        r.bottom = this->bottom;
        this->start_x -= r.left;
        this->start_y -= r.top;
        this->left -= r.left;
        this->top -= r.top;
        this->bottom -= r.top;
        this->right -= r.left;
        this->origin_x += r.left;
        this->origin_y += r.top;
        g_77221c = this->origin_x;
        g_772220 = this->origin_y;
    }
    if (this->f100->Lock_45FD90("view::draw_view", 1)) {
        if (fn == 10)
            DrawTerrain_5D6B70(10, r);
        else
            Pick_5D6140(fn, 0, 0, 0, 0, 0, 0, 0, 0);
        this->f100->Unlock_45FE10("view::draw_view");
    }
    if (this->f100 == (V5D_DrawArea*)this->f338) {
        this->left += r.left;
        this->top += r.top;
        this->right += r.left;
        this->bottom += r.top;
        this->start_x += r.left;
        this->start_y += r.top;
        this->origin_x -= r.left;
        this->origin_y -= r.top;
        g_77221c = this->origin_x;
        g_772220 = this->origin_y;
    }
    this->f100 = 0;
}

// 0x5D8280 — rebuild the per-row pixel pointer table (+0x340, +0x344 rows)
// for the clip rect of the draw area (+0x20).
MATCH_FUNC(0x5D8280)
void V5D_View::Post_5D8280()
{
#ifndef MATCHED_NATIVE
    if (this->f33c == this->f20->f8 && this->f344 == this->bottom - this->top + 1)
        return;
    int n = this->bottom - this->top + 1;
    if (n <= 0 || !this->f20->f8)
        return;
    if (n != this->f344 || !this->f340) {
        if (this->f340)
            sub_5F90B0(this->f340);
        this->f340 = (int)sub_5F8F80(n * 4);
        this->f344 = n;
    }
    for (int i = 0; i < n; i++)
        ((int*)this->f340)[i] = this->f20->rows[this->top + i] + this->left;
#endif
}

// 0x5D8340 — add a draw-list node's dirty shape to the span/clip object:
// kind (+0x2C) 1 quad outline, 2/3 filled rect (4-pixel aligned), 4 rect
// outline, 5 line, 6 octagon, 7/8 open/closed polyline of +0x2D points.
struct V5D_DirtyShape {           // shape view of a V5D_Node
    char pad_00[0x2c];
    unsigned char kind;           // +0x2c
    unsigned char count;          // +0x2d
    char pad_2e[2];
    short v[16];                  // +0x30 points (x,y pairs; kinds 7/8: x[8] then y[8])
};
MATCH_FUNC(0x5D8340)
void V5D_View::Draw_5D8340(V5D_Node* node, V5D_Clip* clip)
{
    V5D_DirtyShape* s = (V5D_DirtyShape*)node;
    unsigned char k = s->kind;
    if (k == 1) {
        clip->Line_5235A0(s->v[0], s->v[1], s->v[2], s->v[3]);
        clip->Line_5235A0(s->v[2], s->v[3], s->v[4], s->v[5]);
        clip->Line_5235A0(s->v[4], s->v[5], s->v[6], s->v[7]);
        clip->Line_5235A0(s->v[6], s->v[7], s->v[0], s->v[1]);
    } else if (k == 2 || k == 3) {
        int l = s->v[0] & ~3;
        int r = s->v[2] | 3;
        int y0 = s->v[1];
        int y1 = s->v[3];
        if (y0 > y1) {
            int t = y0;
            y0 = y1;
            y1 = t;
        }
        for (int y = y0; y <= y1; y++)
            clip->ClipSpan_5230F0(l, r, y);
    } else if (k == 4) {
        int x0 = s->v[0];
        int x1 = s->v[2];
        if (x0 > x1) {
            int t = x0;
            x0 = x1;
            x1 = t;
        }
        int l0 = x0 & ~3;
        int r0 = x0 | 3;
        int l1 = x1 & ~3;
        int r1 = x1 | 3;
        int y0 = s->v[1];
        int y1 = s->v[3];
        if (y0 > y1) {
            int t = y0;
            y0 = y1;
            y1 = t;
        }
        clip->ClipSpan_5230F0(l0, r1, y0);
        clip->ClipSpan_5230F0(l0, r1, y1);
        for (int y = y0 + 1; y < y1; y++) {
            clip->ClipSpan_5230F0(l0, r0, y);
            clip->ClipSpan_5230F0(l1, r1, y);
        }
    } else if (k == 5) {
        clip->Line_5235A0(s->v[0], s->v[1], s->v[2], s->v[3]);
    } else if (k == 6) {
        clip->Line_5235A0(s->v[0], s->v[1], s->v[2], s->v[3]);
        clip->Line_5235A0(s->v[2], s->v[3], s->v[4], s->v[5]);
        clip->Line_5235A0(s->v[4], s->v[5], s->v[6], s->v[7]);
        clip->Line_5235A0(s->v[6], s->v[7], s->v[8], s->v[9]);
        clip->Line_5235A0(s->v[8], s->v[9], s->v[10], s->v[11]);
        clip->Line_5235A0(s->v[10], s->v[11], s->v[12], s->v[13]);
        clip->Line_5235A0(s->v[12], s->v[13], s->v[14], s->v[15]);
        clip->Line_5235A0(s->v[14], s->v[15], s->v[0], s->v[1]);
    } else if (k == 7 || k == 8) {
        int n = s->count;
        int i;
        for (i = 0; i < n; i++)
            clip->Line_5235A0(s->v[i], s->v[8 + i], s->v[i + 1], s->v[9 + i]);
        if (s->kind == 8)
            clip->Line_5235A0(s->v[n], s->v[8 + n], s->v[0], s->v[8]);
    }
}

// 0x5D8B30 — draw one terrain tile: blends the neighbouring higher-priority
// terrains into a cached tile image (+0x10), builds the elevation shape list
// (switch on tile height, mode g_65e3c0), grid overlay, then blits (0x5D9410).
struct V5D_Nb { int dx, dy, bit; };
extern V5D_Nb g_65e4d8[8];
extern int g_65e474[][5];
extern int g_65e3c0;
struct V5D_HOff { int a, b; };
extern V5D_HOff g_65e3ec[];
extern int g_772208;

// WIP: logic/control flow follow the asm (2320 vs 2176 bytes); the rest is
// register allocation. The original keeps `kind` in ebx across part 2 (spilled
// to [ebp-0x1c] around the heights loop) and puts the heights-loop table pointer
// in edx; VC6 here leaves kind in memory and gives ebx to loop temps, which
// shifts every stack slot and the dedupe loop. Case 0's bare int3 (`__asm int 3`)
// forces the ebp frame; `if (!shp)` (not `!pic`) keeps tile out of ebx. The
// four dead stores to one slot ([ebp-0x2c]) are only reproduced via a volatile.
WIP_FUNC(0x5D8B30)
int V5D_View::DrawTerrain_5D8B30(V5D_Tile* tile, unsigned char terrain, int x, int y, int c, int r,
                                 unsigned char vis, int a8, int a9)
{
#ifndef MATCHED_NATIVE
    int list[10];
    int out[16];
    int heights[8];
    int k;
    unsigned char flags = tile->ba;
    int ret = 0;
    V5D_Pic* shp = 0;
    if ((tile->bb & 1) && !tile->pic) {
        int t = tile->terrain;
        short alt = this->map->terrain[t].f14c;
        if (alt != -1)
            t = alt;
        int prio = this->map->terrain[t].prio;
        if (tile->height)
            shp = this->f8ac;
        else {
            this->map->Update_483080(tile);
            shp = tile->pic;
        }
        int* pl = list;
        int count = 0;
        for (k = 0; k < 8; k++) {
            int nx = g_65e4d8[k].dx + c;
            int ny = g_65e4d8[k].dy + r;
            if (ny >= 0 && nx >= 0 && nx < this->map->width && ny < this->map->height) {
                V5D_Tile* nt = &this->map->rows[ny][nx];
                int nter = nt->terrain;
                heights[k] = nt->height;
                short a = this->map->terrain[nter].f14c;
                if (a != -1)
                    nter = a;
                if (nter != t) {
                    int np = this->map->terrain[nter].prio;
                    if (np >= prio) {
                        int key = (np << 8) + nter;
                        int m;
                        for (m = 0; m < count; m++)
                            if (list[m] == key)
                                goto next;
                        count++;
                        *pl++ = key;
                    }
                }
            } else
                heights[k] = 0;
        next:;
        }
        if (count < 1)
            count = 2 - count;
        int n;
        for (n = 0; n < count; n++) {
            int best = -1;
            int bestv = 0x7fffffff;
            int m;
            for (m = 0; m < count; m++) {
                if (list[m] < bestv) {
                    bestv = list[m];
                    best = m;
                }
            }
            int* pb = &list[best];
            int bits = 0;
            int bt = *pb & 0xff;
            for (k = 0; k < 8; k++) {
                int nx = g_65e4d8[k].dx + c;
                int ny = g_65e4d8[k].dy + r;
                if (ny >= 0 && nx >= 0 && nx < this->map->width && ny < this->map->height) {
                    int nter = this->map->rows[ny][nx].terrain;
                    short a = this->map->terrain[nter].f14c;
                    if (a != -1)
                        nter = a;
                    if (nter == bt)
                        bits |= g_65e4d8[k].bit;
                }
            }
            V5D_Pic* pa;
            int fa;
            if (n == 0) {
                pa = this->map->terrain[t].pic;
                fa = Frame_5DA280(t, 0, c, r);
            } else {
                fa = 0;
                pa = shp;
            }
            V5D_Pic* pbp = this->map->terrain[bt].pic;
            int fb = Frame_5DA280(bt, 0, c, r);
            int bl = g_65e474[this->map->terrain[t].btype][this->map->terrain[bt].btype];
            int found = 0;
            unsigned char* p = this->f8a8[bits];
            for (m = 0; m < 4; m++) {
                if (p[m] == 0xff)
                    break;
                if (this->b5d4[bl][p[m]])
                    found = 1;
            }
            if (found)
                Blend_5D3320(shp, 0, pa, fa, pbp, fb, bits, bl, (c + r) & 3);
            else
                Blend_5D3170(shp, 0, pa, fa, pbp, fb, bits, bl, (c + r) & 3);
            *pb = 0x7fffffff;
        }
    }

    if (tile->height && !tile->pic) {
        int kind = -1;
        V5D_Pic* pic = shp;
        int frame;
        if (!shp) {
            pic = this->map->terrain[terrain].pic;
            frame = Frame_5DA280(terrain, 0, c, r);
        } else
            frame = 0;
        char* data = pic->data + *(int*)(pic->data + pic->frames[frame].off);
        int cnt = 0;
        if (g_65e3c0 >= 2) {
            if (tile->height) {
                volatile int v;
                v = g_65e3ec[tile->height].b + r;
                v = g_65e3ec[tile->height].a + c;
                v = r - g_65e3ec[tile->height].b;
                v = c - g_65e3ec[tile->height].a;
            }
            for (k = 0; k < 8; k++) {
                int nx = g_65e4d8[k].dx + c;
                int ny = g_65e4d8[k].dy + r;
                if (ny >= 0 && nx >= 0 && nx < this->map->width && ny < this->map->height)
                    heights[k] = this->map->rows[ny][nx].height;
                else
                    heights[k] = -1;
            }
            switch (tile->height) {
            case 0:
                __asm int 3
                break;
            case 5: kind = 0; Elev_5DB780(heights, out, &cnt); break;
            case 6: kind = 0; Elev_5DB920(heights, out, &cnt); break;
            case 7: kind = 1; Elev_5DBAD0(heights, out, &cnt); break;
            case 8: kind = 1; Elev_5DBC70(heights, out, &cnt); break;
            case 1: case 9: kind = 2; Elev_5DB280(heights, out, &cnt); break;
            case 2: case 10: kind = 2; Elev_5DB400(heights, out, &cnt); break;
            case 3: case 11: kind = 0; Elev_5DB580(heights, out, &cnt); break;
            case 4: case 12: kind = 1; Elev_5DB680(heights, out, &cnt); break;
            case 13: kind = 3; Elev_5DBDF0(heights, out, &cnt); break;
            case 14: kind = 3; Elev_5DBF90(heights, out, &cnt); break;
            case 15: kind = 1; Elev_5DC0F0(heights, out, &cnt); break;
            case 16: kind = 0; Elev_5DC270(heights, out, &cnt); break;
            }
            int i, j;
            for (i = 0; i < cnt - 1; i++) {
                for (j = i + 1; j < cnt; j++) {
                    if (out[i] == out[j]) {
                        if (j < cnt - 1)
                            out[j] = out[cnt - 1];
                        cnt--;
                        j--;
                    }
                }
            }
        }
        switch (g_65e3c0) {
        case 0: Elev_5D3930(tile, data, 1); break;
        case 1: Elev_5D3930(tile, data, 0); break;
        case 2: Elev_5D37E0(tile, data, this->f4b0[kind], out, cnt); break;
        case 3: Elev_5D3630(tile, data, this->f4b0[kind], out, cnt); break;
        }
    } else if (shp)
        tile->pic = shp;

    if (g_772208 > 0 && !(flags & 0xdf) && g_6645c4->f1d8 == 7) {
        if (c % g_772208 == 0)
            flags |= 0x20;
        if (r % g_772208 == 0)
            flags |= 0x20;
        if (!(flags & 0xa0) && (char)((c + r) & 1) == 1)
            flags |= 0x81;
    }

    V5D_Pic* pic2 = tile->pic;
    int frame2;
    if (!pic2) {
        pic2 = this->map->terrain[terrain].pic;
        frame2 = Frame_5DA280(terrain, tile->height, c, r);
    } else
        frame2 = 0;
    if (pic2 && frame2 != -1) {
        Draw_5D9410(x, y, pic2, frame2, vis, flags, a8, a9);
        ret = 1;
    }
    if (this->map->f9038)
        tile->pic = 0;
    return ret;
#else
    return 0;
#endif
}

// 0x5D9990 — screen box of tile (c, r): its tile-size index, left/top and
// inclusive right/bottom. Outside the map: 0 / 0xFFFF and returns 0.
MATCH_FUNC(0x5D9990)
int V5D_View::Bounds_5D9990(int c, int r, int* idx, int* x0, int* y0, int* x1, int* y1)
{
#ifndef MATCHED_NATIVE
    if (c < 0 || r < 0 || c >= this->map->width || r >= this->map->height) {
        *idx = 0;
        *x0 = 0xffff;
        *y0 = 0xffff;
        *x1 = *x0;
        *y1 = *y0;
        return 0;
    }
    V5D_Tile* t = &this->map->rows[r][c];
    int i = *idx = t->height;
    int x = *x0 = t->sx;
    *x1 = this->map->elev[i].b + x - 1;
    int y = *y0 = t->sy - this->tile_hh;
    switch (i) {
    case 1: case 5: case 7: case 9: case 13:
        *y1 = this->tile_hh + y;
        return 1;
    case 0: case 3: case 4: case 11: case 12: case 15: case 16:
        *y1 = this->tile_h + y;
        return 1;
    case 2: case 6: case 8: case 10: case 14:
        *y1 = this->tile_hh + this->tile_h + y;
        return 1;
    default:
        *y1 = y;
        __asm int 3
        return 1;
    }
#else
    return 0;
#endif
}

// 0x5DA280 — shape frame of terrain `terrain` at tile-size `h` for tile
// (c, r): picks the variant from the terrain's c/r repeat pattern
// (+0xC4/+0xC2). -1 when the terrain has no shape or no frames for `h`.
MATCH_FUNC(0x5DA280)
short V5D_View::Frame_5DA280(unsigned char terrain, unsigned char h, short c, short r)
{
    V5D_Terrain* t = &this->map->terrain[terrain];
    if (!t->pic)
        return -1;
    V5D_FrameSet* fs = &t->frames[h];
    short n = fs->n;
    if (!n)
        return -1;
    short k = 0;
    if (n > 1) {
        unsigned char rr = t->rep_r;
        unsigned char rc = t->rep_c;
        if (rr > 1 || rc > 1) {
            unsigned char a = rr > 0 ? r % rr : 0;
            unsigned char b = rc > 0 ? c % rc : 0;
            k = a * rc + b;
        }
    }
    if (k > n - 1)
        k = 0;
    return fs->mul * k + fs->add;
}

// 0x5DA370 — is screen point pt inside the tile drawn at (sx, sy)? Box test
// against the tile size, then (with terrain 7 loaded) a pixel test on the
// tile's cached image or terrain 7's frame for (tx, ty).
MATCH_FUNC(0x5DA370)
int V5D_View::Hit_5DA370(V5D_Tile* tile, short sx, short sy, short tx, short ty, int* pt)
{
    short h = tile ? tile->height : 0;
    int x0 = sx;
    if (pt[0] < x0 || pt[0] >= this->map->elev[h].b + x0)
        return 0;
    int y0 = sy;
    if (pt[1] < y0 || pt[1] >= this->map->elev[h].c + y0)
        return 0;
    if (this->map->num_terrains > 7 && this->map->terrain[7].loaded) {
        V5D_Pic* pic;
        short frame;
        if (tile && (pic = tile->pic) != 0)
            frame = 0;
        else {
            pic = this->map->terrain[7].pic;
            frame = Frame_5DA280(7, h, tx, ty);
        }
        if (pic && frame != -1) {
            if (!pic->Hit_51EC30(pt[0] - x0, pt[1] - y0, frame, 0, 0, 0))
                return 0;
        }
    }
    return 1;
}

class S5DCC30 {
public:
    char pad_00[0x2c];
    void Init_5DCC30();
};
MATCH_FUNC(0x5DCC30)
void S5DCC30::Init_5DCC30()
{
    int zero = 0;
    *(int*)((char*)this + 0x2c) = zero;
    *(int*)((char*)this + 0x30) = zero;
    *(int*)((char*)this + 0x34) = zero;
    *(int*)((char*)this + 0x38) = zero;
}

extern int g_77267c;
class S5DE800 {
public:
    void Set_5DE800(int v);
};
MATCH_FUNC(0x5DE800)
void S5DE800::Set_5DE800(int v)
{
    g_77267c = v;
}

class S5ESetBulk {
public:
    void SetInt_5E5160(int v);
};

MATCH_FUNC(0x5E5160)
void S5ESetBulk::SetInt_5E5160(int v)
{
    *(int*)((char*)this + 0x24) = v;
}

// sub_5E68A0 (VA 0x5E68A0, 20 bytes) - member: compares the dword at +0xD0
// with the argument and returns int 1/0.
class S5E68A0 {
public:
    char pad_00[0xd0];
    int field_d0;
    int M_5E68A0(int v);
};

MATCH_FUNC(0x5E68A0)
int S5E68A0::M_5E68A0(int v)
{
    return field_d0 == v;
}
class S5E68C0 {
public:
    char pad_00[0xd4];
    int Get_5E68C0(int index);
};

MATCH_FUNC(0x5E68C0)
int S5E68C0::Get_5E68C0(int index)
{
    return *(int*)((char*)this + 0xd4 + index * 4);
}

// 0x5EA290 — saturating subtraction against the count at self[70].
class S5EA290 {
public:
    char pad_00[70*4];
    unsigned count;               // self[70]

    unsigned Sub_5EA290(unsigned a2);
};

MATCH_FUNC(0x5EA290)
unsigned S5EA290::Sub_5EA290(unsigned a2)
{
    unsigned result = this->count;
    if (result < a2) {
        this->count = 0;
        return result;
    }
    result -= a2;
    this->count = result;
    return result;
}

// sub_5EA3D0 (VA 0x5EA3D0, 0x11 bytes) - member: byte at [+0x34]->+0x8ecd, or true when
// the +0x34 pointer is null.
class S5EA3D0 {
public:
    bool M_5EA3D0();
};

MATCH_FUNC(0x5EA3D0)
bool S5EA3D0::M_5EA3D0()
{
    char* p = *(char**)((char*)this + 0x34);
    if (p == 0)
        return true;
    return *(bool*)(p + 0x8ecd);
}

// sub_5EA3F0 (VA 0x5EA3F0, 0x11 bytes) - member: byte at [+0x34]->+0x8ece, or false when
// the +0x34 pointer is null.
class S5EA3F0 {
public:
    bool M_5EA3F0();
};

MATCH_FUNC(0x5EA3F0)
bool S5EA3F0::M_5EA3F0()
{
    char* p = *(char**)((char*)this + 0x34);
    if (p == 0)
        return false;
    return *(bool*)(p + 0x8ece);
}

extern void* g_664534;
extern float g_64d4bc;

class S5EB2F0 {
public:
    char pad_00[0xa8];
    float field_a8;
    float Get_5EB2F0();
};

MATCH_FUNC(0x5EB2F0)
float S5EB2F0::Get_5EB2F0()
{
    if (g_664534 == 0)
        return field_a8;
    return g_64d4bc;
}

class S5EC090 {
public:
    char pad_00[0x408];
    int** array_408;
    unsigned char Get_5EC090(int byte_index, int row_index);
};

MATCH_FUNC(0x5EC090)
unsigned char S5EC090::Get_5EC090(int byte_index, int row_index)
{
    int* row = array_408[row_index];
    return ((unsigned char*)row)[byte_index];
}

class S5EC440 {
public:
    int field_0;
    int field_4;
    int field_8;
    S5EC440* Init_5EC440(int v);
};

MATCH_FUNC(0x5EC440)
S5EC440* S5EC440::Init_5EC440(int v)
{
    field_8 = v;
    field_0 = 0;
    field_4 = 0;
    return this;
}

// 0x5EC6E0 — bounds-checked dword table lookup: zero outside [0, +0x4).
class S5EC6E0 {
public:
    int* array_0;                 // +0x00
    int count_4;                  // +0x04
    int Get_5EC6E0(int index);
};
MATCH_FUNC(0x5EC6E0)
int S5EC6E0::Get_5EC6E0(int index)
{
    if (index < count_4 && index >= 0)
        return array_0[index];
    return 0;
}

MATCH_FUNC(0x5EC8EE)
void M_5EC8EE()
{
}

MATCH_FUNC(0x5ED915)
int M_5ED915()
{
    return 0xad90;
}

extern unsigned char g_62ebf8;
MATCH_FUNC(0x5EDCB0)
bool Check_5EDCB0()
{
    return g_62ebf8 == 0xc;
}

// Tail-jump forwarder (engine-late region).
void sub_5EC700();

MATCH_FUNC(0x5EC460)
void sub_5EC460()
{
    sub_5EC700();
}

// 0x5E4610 — store the argument then call the pointer field at +0x68.
class T43A410 {
public:
    void Other_43A410(int a1);
};
class S5E4610 {
public:
    char pad_00[0xc];
    int field_0c;                 // +0xc
    char pad_10[0x58];
    T43A410* field_68;            // +0x68
    void M_5E4610(int a1);
};
MATCH_FUNC(0x5E4610)
void S5E4610::M_5E4610(int a1)
{
    this->field_0c = a1;
    this->field_68->Other_43A410(a1);
}

// 0x5DDCF0 — integer ratio converted to float.
class S5DDCF0 {
public:
    char pad_00[0x1c];
    int field_1c;                 // +0x1c
    int field_20;                 // +0x20
    float M_5DDCF0();
};
MATCH_FUNC(0x5DDCF0)
float S5DDCF0::M_5DDCF0()
{
    return (float)this->field_1c / this->field_20;
}

// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td5d2230 {
public:
    void Other_5d2230();
};
class Sd5D2210 {
public:
    Sd5D2210* D_5D2210(int flags);
};
MATCH_FUNC(0x5D2210)
Sd5D2210* Sd5D2210::D_5D2210(int flags)
{
    ((Td5d2230*)this)->Other_5d2230();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td5c3200 {
public:
    void Other_5c3200();
};
class Sd5DE830 {
public:
    Sd5DE830* D_5DE830(int flags);
};
MATCH_FUNC(0x5DE830)
Sd5DE830* Sd5DE830::D_5DE830(int flags)
{
    ((Td5c3200*)this)->Other_5c3200();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td5defd0 {
public:
    void Other_5defd0();
};
class Sd5DEFB0 {
public:
    Sd5DEFB0* D_5DEFB0(int flags);
};
MATCH_FUNC(0x5DEFB0)
Sd5DEFB0* Sd5DEFB0::D_5DEFB0(int flags)
{
    ((Td5defd0*)this)->Other_5defd0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x5DF040 — main game view (vtable 0x62D080, called from its slot-19 update
// 0x5DF020): mouse edge-scrolling. In game modes 4..7 with edge scroll enabled
// (cfg+0x8C0), our window foreground and no mouse button held, scrolls the world
// view (+0x10C, 0x4ACA30) by an elapsed-time step clamped to cfg+0x8D0 (double
// for vertical), redraws, and returns the scrolling flag (+0x8B8).
struct tagRECT_ { long left, top, right, bottom; };
struct tagPOINT_ { long x, y; };
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) void* __stdcall GetForegroundWindow(void);
extern "C" __declspec(dllimport) int __stdcall GetWindowRect(void* h, tagRECT_* r);
extern "C" __declspec(dllimport) int __stdcall GetCursorPos(tagPOINT_* p);
extern "C" __declspec(dllimport) short __stdcall GetAsyncKeyState(int k);
#endif

struct E5DF_Cfg {
    char pad_00[0x8c0];
    int scroll_on;                // +0x8C0
    char pad_8c4[4];
    int border;                   // +0x8C8
    char pad_8cc[4];
    float max_step;               // +0x8D0
    unsigned step_div;            // +0x8D4
};
class E5DF_App {
public:
    char pad_00[0x24];
    E5DF_Cfg* cfg;                // +0x24
    char pad_28[0x1d8 - 0x28];
    int f1d8;                     // +0x1D8
    int Hook_41F660(int a);
};
#define E5DF_APP ((E5DF_App*)g_6645c4)   // g_6645c4 is declared above as V5D_App*
class E5DF_Ui {
public:
    int M_47DA00();
    void* M_48F970();
};
struct E5DF_Area { char pad_00[4]; void* hwnd; };
class E5DF_World {
public:
    char pad_00[0x168];
    float x;                      // +0x168
    float y;                      // +0x16C
    void Scroll_4ACA30(float x, float y, int a3);
};
class E5DF_Panel {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void SetRedraw(int a);
};
class E5DF_View : public E5DF_Panel {
public:
    char pad_04[0x20 - 4];
    E5DF_Area* area;              // +0x20
    char pad_24[0x10c - 0x24];
    E5DF_World* world;            // +0x10C
    char pad_110[0x8b0 - 0x110];
    E5DF_Panel* f8b0;             // +0x8B0
    unsigned long last_8b4;       // +0x8B4
    int scrolling_8b8;            // +0x8B8
    char pad_8bc[0x8c8 - 0x8bc];
    int f8c8;                     // +0x8C8
    int EdgeScroll_5DF040();
};

// WIP: one diff. The original computes `elapsed = now - last` (loads +0x8B4,
// then +0x8B8) before the scrolling-flag branch. VC6 sinks it into the else
// arm here (+8 bytes). A dead `(elapsed = 0, 1)` in the condition matched only in a TU with no
// functions before it. 0x5DF370 uses the same idiom, so the source is probably a shared form.
WIP_FUNC(0x5DF040)
int E5DF_View::EdgeScroll_5DF040()
{
#ifndef MATCHED_NATIVE
    int mode = E5DF_APP->f1d8;
    if ((mode == 4 || mode == 6 || mode == 7 || mode == 5)
        && !E5DF_APP->Hook_41F660(0)
        && E5DF_APP->cfg->scroll_on
        && GetForegroundWindow() == this->area->hwnd
        && !((E5DF_Ui*)0x66ea48)->M_47DA00()
        && (!((E5DF_Ui*)0x66ea48)->M_48F970() || ((E5DF_Ui*)0x66ea48)->M_48F970() == this)
        && !this->f8c8) {
        tagRECT_ r;
        tagPOINT_ pt;
        GetWindowRect(this->area->hwnd, &r);
        GetCursorPos(&pt);
        short dx = 0;
        short dy = 0;
        E5DF_Cfg* cfg = E5DF_APP->cfg;
        if (GetAsyncKeyState(1) >= 0 && GetAsyncKeyState(2) >= 0) {
            if (pt.x < r.left + cfg->border)
                dx = -1;
            else if (pt.x > r.right - cfg->border)
                dx = 1;
            if (pt.y < r.top + cfg->border)
                dy = -1;
            else if (pt.y > r.bottom - cfg->border)
                dy = 1;
            if (dx || dy) {
                unsigned long now = timeGetTime();
                unsigned long elapsed = now - this->last_8b4;
                float step;
                if (!this->scrolling_8b8) {
                    step = 1.0f;
                    this->scrolling_8b8 = 1;
                } else {
                    step = (float)elapsed / (float)cfg->step_div;
                    float whole = (float)(int)step;
                    step = whole + ((step - whole < 0.5f) ? 0.0f : 0.5f);
                }
                if (step > cfg->max_step)
                    step = cfg->max_step;
                if (step > 0.0f) {
                    float step2 = step + step;
                    if (step2 > cfg->max_step)
                        step2 = cfg->max_step;
                    if (dx == -1)
                        this->world->Scroll_4ACA30(this->world->x - step, this->world->y - step, 0);
                    else if (dx == 1)
                        this->world->Scroll_4ACA30(step + this->world->x, step + this->world->y, 0);
                    if (dy == -1)
                        this->world->Scroll_4ACA30(step2 + this->world->x, this->world->y - step2, 0);
                    else if (dy == 1)
                        this->world->Scroll_4ACA30(this->world->x - step2, step2 + this->world->y, 0);
                    this->SetRedraw(1);
                    if (this->f8b0)
                        this->f8b0->SetRedraw(1);
                    this->last_8b4 = now;
                }
            }
        }
        if (!dx && !dy)
            this->scrolling_8b8 = 0;
        return this->scrolling_8b8;
    }
    this->scrolling_8b8 = 0;
    return 0;
#else
    return 0;
#endif
}

// 0x5E0FC0 — main game view draw (vtable 0x62D080 slot +0x30): view::draw
// (0x5D46C0) when a game and world are attached, else clear to the
// background colour; records frame/draw timings in app stats 6 and 12.
class E5E0_View {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual void BeginDraw_28(int a);
    virtual void EndDraw_2c();
    char pad_04[0x20 - 4];
    V5D_Surface* area;            // +0x20
    V5D_Rect rect;                // +0x24
    char pad_34[0xf3 - 0x34];
    unsigned char bg_color;       // +0xF3
    char pad_f4[0x108 - 0xf4];
    void* game;                   // +0x108
    void* world;                  // +0x10C
    void Draw_5D46C0();
    void Draw_5E0FC0();
};
MATCH_FUNC(0x5E0FC0)
void E5E0_View::Draw_5E0FC0()
{
#ifndef MATCHED_NATIVE
    unsigned long t0 = timeGetTime();
    int s0 = g_6645c4->Stat_41C8C0(11);
    if (this->game && this->world)
        Draw_5D46C0();
    else {
        BeginDraw_28(0);
        this->area->Fill_460180(&this->rect, this->bg_color);
        EndDraw_2c();
    }
    int d = g_6645c4->Stat_41C8C0(11) - s0;
    g_6645c4->Stat_41C800(6, timeGetTime() - d - t0);
    g_6645c4->Stat_41C850();
    g_6645c4->Stat_41C800(12, d);
#endif
}

// 0x5ECE26.. — function-pointer global thunks.
extern void (__cdecl *g_61C3B0)();
extern void (__cdecl *g_61C3A8)();
extern void (__cdecl *g_61C3AC)();
extern void (__cdecl *g_61C268)();
extern void (__cdecl *g_61C26C)();
extern void (__cdecl *g_61C020)();
extern void (__cdecl *g_61C02C)();
extern void (__cdecl *g_61C0B4)();
extern void (__cdecl *g_61C0AC)();
extern void (__cdecl *g_61C0C0)();
MATCH_FUNC(0x5ECE26)
void __cdecl sub_5ECE26() { g_61C3B0(); }
MATCH_FUNC(0x5ECE2C)
void __cdecl sub_5ECE2C() { g_61C3A8(); }
MATCH_FUNC(0x5ECE32)
void __cdecl sub_5ECE32() { g_61C3AC(); }
MATCH_FUNC(0x5ECE38)
void __cdecl sub_5ECE38() { g_61C268(); }
MATCH_FUNC(0x5ECE3E)
void __cdecl sub_5ECE3E() { g_61C26C(); }
MATCH_FUNC(0x5ECE50)
void __cdecl sub_5ECE50() { g_61C020(); }
MATCH_FUNC(0x5ECE56)
void __cdecl sub_5ECE56() { g_61C02C(); }
MATCH_FUNC(0x5ED9DC)
void __cdecl sub_5ED9DC() { g_61C0B4(); }
MATCH_FUNC(0x5ED9E2)
void __cdecl sub_5ED9E2() { g_61C0AC(); }
MATCH_FUNC(0x5ED9EE)
void __cdecl sub_5ED9EE() { g_61C0C0(); }
