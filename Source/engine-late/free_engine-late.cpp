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
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "engine-late/V5D_Pick.hpp"
#include "engine-late/V5D_Hit.hpp"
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

    if (g_772208 > 0 && !(flags & 0xdf) && g_6645c4->field_1D8 == 7) {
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

// 0x5EB310 / 0x5EB360 — pop / push on a {head, tail} queue of {a, b, next}
// nodes allocated from the element pool at +0x528 (C_pool_487760).
struct T5EB310Node {
    int a;                        // +0x00
    int b;                        // +0x04
    T5EB310Node* next;            // +0x08
};
struct T5EB310Pool {
    void* Alloc_487760();
    void Free_487860(void* p);
};
class S5EB310 {
public:
    char pad_00[0x51c];
    int n_51c;                    // +0x51C table side (0x5EB8B0)
    unsigned char* tab_520;       // +0x520 n x n link table (0x5EB8B0)
    unsigned char* tab_524;       // +0x524 n x n via table (0x5EBD00)
    T5EB310Pool* pool;            // +0x528
    bool Pop_5EB310(T5EB310Node** head, T5EB310Node** tail, int* a, int* b);
    void Push_5EB360(T5EB310Node** head, T5EB310Node** tail, int a, int b);
    char Get_5EB8B0(unsigned char a, unsigned char b);
    void SetVia_5EBD00(unsigned char a, unsigned char b);
};

MATCH_FUNC(0x5EB310)
bool S5EB310::Pop_5EB310(T5EB310Node** head, T5EB310Node** tail, int* a, int* b)
{
    T5EB310Node* n = *head;
    if (!n)
        return false;
    *a = n->a;
    *b = n->b;
    *head = n->next;
    pool->Free_487860(n);
    if (!*head)
        *tail = 0;
    return true;
}

MATCH_FUNC(0x5EB360)
void S5EB310::Push_5EB360(T5EB310Node** head, T5EB310Node** tail, int a, int b)
{
    T5EB310Node* n = (T5EB310Node*)pool->Alloc_487760();
    if (*tail)
        (*tail)->next = n;
    n->a = a;
    n->b = b;
    *tail = n;
    if (!*head)
        *head = n;
}

// 0x5EB8B0 — +0x520[a][b] (n x n bytes), 0 when a or b is past +0x51C.
MATCH_FUNC(0x5EB8B0)
char S5EB310::Get_5EB8B0(unsigned char a, unsigned char b)
{
    if (a > n_51c || b > n_51c)
        return 0;
    return tab_520[n_51c * a + b];
}

// 0x5EBD00 — store in +0x524[a][b] the first i linked to both a and b
// (0x5EB8B0); nothing when there is none or a/b is out of range.
MATCH_FUNC(0x5EBD00)
void S5EB310::SetVia_5EBD00(unsigned char a, unsigned char b)
{
    if (a > n_51c || b > n_51c)
        return;
    for (int i = 0; i < n_51c; i++) {
        if (Get_5EB8B0(a, i) && Get_5EB8B0(b, i)) {
            tab_524[a * n_51c + b] = i;
            return;
        }
    }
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
#include "game/T43A410.hpp"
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

// 0x5DCEF0 — per-layer occupant lists (rows = layers, columns = slots).
struct OccEntry { int id; unsigned char b4, b5, b6, b7; };   // 8 bytes
struct OccCell { OccEntry* items; short cap; short count; };
class OccObj {
public:
    char pad_00[0x138];
    OccEntry* slot_138[16];       // +0x138 per-layer back pointer
};
struct V5DD_Src;
extern V5DD_Src** g_772274;       // 0x772274 object table by id
extern void* __cdecl sub_5F8FF0(unsigned n, unsigned size);   // calloc
class OccGrid {
public:
    OccCell** rows_00;            // +0x00
    void* buckets_04[5];          // +0x04 per-class gather buffers (0x772260)
    int nrows_18;                 // +0x18
    int ncols_1c;                 // +0x1C
    unsigned char* dist_20;       // +0x20 32x32 distance table
    OccGrid* Init_5DCC40(int nrows, int ncols);
    void Free_5DCD10();
    void Reset_5DCDD0();
    void Update_5DCEF0(int id, unsigned char b5, unsigned char b6, unsigned char b7,
                       unsigned char b4, int col, unsigned old_bits, unsigned new_bits,
                       OccEntry** slots);
};

extern int g_77224c[5];
extern void* g_772260[5];
extern OccGrid* g_772278;         // 0x772278 the live grid
struct VisSpan { int dy; int x0; int x1; };   // terminated by dy == 999
extern VisSpan* g_661154[];       // 0x661154 circle spans by radius (0..20)
#include <math.h>

// 0x5DCC40 — allocate nrows x (ncols + 1) cells (32 entries each) and the
// five gather buffers, build the distance table, become the live grid.
MATCH_FUNC(0x5DCC40)
OccGrid* OccGrid::Init_5DCC40(int nrows, int ncols)
{
    nrows_18 = nrows;
    ncols_1c = ncols + 1;
    dist_20 = 0;
    rows_00 = (OccCell**)sub_5F8FF0(nrows, 4);
    for (int r = 0; r < nrows_18; r++) {
        rows_00[r] = (OccCell*)sub_5F8FF0(ncols_1c, 8);
        OccCell* c = rows_00[r];
        for (int j = 0; j < ncols_1c; j++) {
            c[j].cap = 0x20;
            c[j].count = 0;
            c[j].items = (OccEntry*)sub_5F8FF0(0x20, 8);
        }
    }
    for (int k = 0; k < 5; k++) {
        buckets_04[k] = sub_5F8F80(0x800);
        g_772260[k] = buckets_04[k];
        g_77224c[k] = 0;
    }
    Reset_5DCDD0();
    g_772278 = this;
    return this;
}

MATCH_FUNC(0x5DCD10)
void OccGrid::Free_5DCD10()
{
    if (rows_00 != 0) {
        for (int r = 0; r < nrows_18; r++) {
            OccCell* c = rows_00[r];
            if (c) {
                for (int j = 0; j < ncols_1c; j++)
                    if (c[j].items)
                        sub_5F90B0(c[j].items);
                sub_5F90B0(c);
            }
        }
        sub_5F90B0(rows_00);
    }
    for (int k = 0; k < 5; k++) {
        if (buckets_04[k])
            sub_5F90B0(buckets_04[k]);
        g_772260[k] = 0;
        g_77224c[k] = 0;
    }
    if (dist_20)
        sub_5F90B0(dist_20);
    g_772278 = 0;
}

// 0x5DCDD0 — 32x32 distance table: span-table radius where a circle covers
// the cell, else the rounded Euclidean distance.
// WIP: register allocation. The original keeps r in memory ([esp+0x10], also
// the byte stored) and the g_661154 cursor in ebp; ours keeps r in a register.
// Second pass: the original rebuilds the row index (y << 5) per row in edi
// with `this` reloaded into ebx; ours strength-reduces to a 0x400 bound.
// Tried: 2-D table type, index variables, r as int/uchar/char, explicit
// table-pointer loop, block forms.
#pragma intrinsic(memset)
WIP_FUNC(0x5DCDD0)
void OccGrid::Reset_5DCDD0()
{
    if (dist_20)
        sub_5F90B0(dist_20);
    dist_20 = (unsigned char*)sub_5F8F80(0x400);
    memset(dist_20, 0xff, 0x400);
    int r;
    for (r = 0; r <= 20; r++) {
        for (VisSpan* s = g_661154[r]; s->dy != 999; s++) {
            int dy = s->dy;
            int x0 = s->x0;
            int x1 = s->x1;
            if (dy >= 0 && dy <= 31) {
                if (x0 < 0)
                    x0 = 0;
                if (x1 > 31)
                    x1 = 31;
                int i = dy * 32 + x0;
                for (int x = x0; x <= x1; x++, i++)
                    if (dist_20[i] == 0xff)
                        dist_20[i] = r;
            }
        }
    }
    for (int y = 0; y < 32; y++)
        for (int x = 0; x < 32; x++)
            if (dist_20[y * 32 + x] == 0xff)
                dist_20[y * 32 + x] = (unsigned char)(sqrt((double)(x * x + y * y)) + 0.5);
}
#pragma function(memset)

// Remaining diff: register allocation only. The original keeps the changed
// mask in edx and new_bits reloads in eax (ours: ebx/edx), which shifts the
// grow/append/remove blocks. Tried: mask computed into old_bits in place,
// col test first, operand orders, `&& changed` loop condition, break vs return.
WIP_FUNC(0x5DCEF0)
void OccGrid::Update_5DCEF0(int id, unsigned char b5, unsigned char b6, unsigned char b7,
                            unsigned char b4, int col, unsigned old_bits, unsigned new_bits,
                            OccEntry** slots)
{
    unsigned changed = (old_bits ^ new_bits) & 0xffff;
    if (col >= ncols_1c)
        return;
    for (int row = 0; row < nrows_18; row++) {
        if (changed == 0)
            return;
        if ((changed & 1) == 1) {
            OccCell* cell = &rows_00[row][col];
            if ((new_bits & 1) == 1) {
                if (cell->count == cell->cap) {
                    int n = cell->cap;
                    OccEntry* items = (OccEntry*)sub_5F8FF0(n * 2, 8);
                    memcpy(items, cell->items, n * 8);
                    sub_5F90B0(cell->items);
                    cell->items = items;
                    cell->cap = n * 2;
                    for (int i = 0; i < cell->count; i++) {
                        OccObj* o = (OccObj*)g_772274[items[i].id];
                        if (o)
                            o->slot_138[row] = &items[i];
                    }
                }
                OccEntry* e = &cell->items[cell->count];
                e->id = id;
                e->b5 = b5;
                e->b6 = b6;
                e->b7 = b7;
                e->b4 = b4;
                cell->count++;
                slots[row] = e;
            } else {
                OccEntry* last = &cell->items[cell->count - 1];
                OccEntry* cur = slots[row];
                if (last != cur) {
                    *cur = *last;
                    OccObj* o = (OccObj*)g_772274[cur->id];
                    if (o)
                        o->slot_138[row] = cur;
                }
                slots[row] = 0;
                cell->count--;
            }
        }
        new_bits >>= 1;
        changed >>= 1;
    }
}

// 0x5DD0B0 — gather the occupant entries of `n` cells of one layer row that
// lie within `range` (+7) of (x, y) into the five per-class buckets
// 0x772260[k] (counts 0x77224C[k], 256 max); the hot loop is inline asm.
class OccGrid2 {
public:
    OccCell** rows_00;            // +0x00
    char pad_04[0x18 - 4];
    int nrows_18;                 // +0x18
    int ncols_1c;                 // +0x1C
    unsigned char* dist_20;       // +0x20 32x32 distance table
    int Gather_5DD0B0(int x, int y, int range, int row, int* cols, int n, int* kinds);
};

// Remaining diff: the C prologue only (the asm block is identical). The
// original zeroes with edx (count, the five 0x77224C counts) and keeps n/range
// in eax, rows_00 in edi and row in esi; ours swaps eax/edx and esi/edi.
// Tried: n < 1, count assigned late, zero loop, count as the zero source.
WIP_FUNC(0x5DD0B0)
int OccGrid2::Gather_5DD0B0(int x, int y, int range, int row, int* cols, int n, int* kinds)
{
#ifndef MATCHED_NATIVE
    int count = 0;
    int y_lo;
    int y_hi;
    int x_lo;
    int x_hi;
    OccCell* rowp;
    int left;
    if (n <= 0)
        return 0;
    if (row >= nrows_18)
        return 0;
    if (range > 15)
        range = 15;
    OccCell** rows = rows_00;
    rowp = rows[row];
    row = (int)dist_20;
    g_77224c[0] = 0;
    g_77224c[1] = 0;
    g_77224c[2] = 0;
    g_77224c[3] = 0;
    g_77224c[4] = 0;
    x_hi = x + range + 7;
    x_lo = x - range - 7;
    y_lo = y - range - 7;
    y_hi = y + range + 7;
    __asm {
        push ebx
        push esi
        push edi
    next_cell:
        mov ebx, cols
        mov eax, [ebx]
        add ebx, 4
        mov cols, ebx
        mov edx, rowp
        lea ebx, [edx + eax*8]
        mov esi, [ebx]
        mov ecx, [ebx + 6]
        and ecx, 0xffff
        je cell_done
        mov left, ecx
    next_entry:
        mov eax, 0
        mov al, [esi + 6]
        cmp eax, x_hi
        jg skip
        cmp eax, x
        jge x_above
        cmp eax, x_lo
        jl skip
        mov edx, x
        sub edx, eax
        jmp x_done
    x_above:
        sub eax, x
        mov edx, eax
    x_done:
        mov eax, 0
        and edx, 0x1f
        mov al, [esi + 7]
        cmp eax, y_hi
        jg skip
        cmp eax, y
        jge y_above
        cmp eax, y_lo
        jl skip
        mov ecx, y
        sub ecx, eax
        jmp y_done
    y_above:
        sub eax, y
        mov ecx, eax
    y_done:
        and ecx, 0x1f
        mov eax, 0
        shl ecx, 5
        mov ebx, row
        add edx, ecx
        mov al, [ebx + edx]
        cmp eax, range
        jle in_range
        xor edx, edx
        mov dl, [esi + 4]
        sub eax, edx
        jle clamp1
        cmp eax, range
        jg skip
        jmp in_range
    clamp1:
        mov eax, 1
    in_range:
        mov edx, eax
        mov al, [esi + 5]
        mov edi, kinds
        mov eax, [edi + eax*4]
        mov ecx, dword ptr g_77224c[eax*4]
        cmp ecx, 0x100
        jge skip
        mov edi, dword ptr g_772260[eax*4]
        mov ebx, count
        lea edi, [edi + ecx*8]
        inc ecx
        mov dword ptr g_77224c[eax*4], ecx
        mov eax, [esi + 4]
        mov ecx, [esi]
        mov al, dl
        inc ebx
        mov [edi], ecx
        mov [edi + 4], eax
        mov count, ebx
    skip:
        add esi, 8
        dec left
        jne next_entry
    cell_done:
        dec n
        jne next_cell
        pop edi
        pop esi
        pop ebx
    }
    return count;
#else
    return 0;
#endif
}

// 0x5DD520 / 0x5DD5F0 — per-player visible-object lists: walk the tiles of a
// point list and append every flagged object (id + its float position as two
// bytes) to the list of its +0xB3 class.
struct V5DD_Type {
    char pad_00[0xb1];
    char flag_b1;                 // +0xB1
    char pad_b2;
    unsigned char cls_b3;         // +0xB3
};
struct V5DD_Obj {
    int pad_00;
    int id_4;                     // +0x04
    V5DD_Type* type_8;            // +0x08
};
struct V5DD_Tile {                // 0x1C bytes
    char pad_00[0xd];
    unsigned char count_d;        // +0x0D
    char pad_e[0x14 - 0xe];
    V5DD_Obj** objs_14;           // +0x14
    char pad_18[4];
};
struct V5DD_Map {
    char pad_00[0x8e8c];
    V5DD_Tile** rows;             // +0x8E8C
};
struct V5DD_Game {
    char pad_00[0x34];
    V5DD_Map* map;                // +0x34
};
struct V5DD_Player {
    char pad_00[0x8c];
    V5DD_Game* game;              // +0x8C
};
struct V5DD_Pt {
    int x;
    int y;
};
struct V5DD_PtSrc {
    void Get_4AF0B0(V5DD_Pt** pts, int* n);
};
struct V5DD_Src {
    char pad_00[0x38];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
};
struct V5DD_Ent {
    int id;
    char b4, b5, b6, b7;
};
extern V5DD_Src** g_772274;

class V5DD_ObjLists {
public:
    V5DD_Ent** lists_0;           // +0x00 per-class entry arrays
    int* cap_4;                   // +0x04 per-class capacity
    int* count_8;                 // +0x08 per-class count
    V5DD_Player* player_c;        // +0x0C
    int enabled_10;               // +0x10
    V5DD_ObjLists* Init_5DD260(V5DD_Player* player, int n);
    void Scan_5DD520(V5DD_PtSrc* src);
    void Add_5DD5F0(int id, int cls);
    int Remove_5DD6E0(int id, int cls);
};

// 0x5DD260 — n per-class entry lists of 32 entries each.
MATCH_FUNC(0x5DD260)
V5DD_ObjLists* V5DD_ObjLists::Init_5DD260(V5DD_Player* player, int n)
{
    enabled_10 = n;
    if (n > 0) {
        lists_0 = (V5DD_Ent**)sub_5F8FF0(n, 4);
        cap_4 = (int*)sub_5F8FF0(enabled_10, 4);
        count_8 = (int*)sub_5F8FF0(enabled_10, 4);
        for (int i = 0; i < enabled_10; i++) {
            lists_0[i] = (V5DD_Ent*)sub_5F8F80(0x100);
            cap_4[i] = 0x20;
            count_8[i] = 0;
        }
    } else {
        lists_0 = 0;
        cap_4 = 0;
        count_8 = 0;
    }
    player_c = player;
    return this;
}

MATCH_FUNC(0x5DD520)
void V5DD_ObjLists::Scan_5DD520(V5DD_PtSrc* src)
{
    V5DD_Pt* pts;
    int n;
    src->Get_4AF0B0(&pts, &n);
    if (n <= 0 || enabled_10 == 0)
        return;
    V5DD_Tile** rows = player_c->game->map->rows;
    for (int i = 0; i < n; i++, pts++)
    {
        V5DD_Tile* t = &rows[pts->y][pts->x];
        for (int j = 0; j < t->count_d; j++)
        {
            V5DD_Obj* o = t->objs_14[j];
            if (o && o->type_8->flag_b1)
                Add_5DD5F0(o->id_4, o->type_8->cls_b3);
        }
    }
}

MATCH_FUNC(0x5DD5F0)
void V5DD_ObjLists::Add_5DD5F0(int id, int cls)
{
    if (enabled_10 == 0)
        return;
    V5DD_Src* s = g_772274[id];
    if (s == 0)
        return;
    if (count_8[cls] == cap_4[cls])
    {
        int cap = cap_4[cls] * 2;
        V5DD_Ent* p = (V5DD_Ent*)sub_5F8F80(cap * 8);
        memcpy(p, lists_0[cls], cap_4[cls] * 8);
        sub_5F90B0(lists_0[cls]);
        lists_0[cls] = p;
        cap_4[cls] = cap;
    }
    V5DD_Ent* e = &lists_0[cls][count_8[cls]];
    int bx = (int)s->x_38;
    char by = (char)s->y_3c;
    e->id = id;
    e->b4 = 0;
    e->b5 = 0;
    e->b6 = (char)bx;
    e->b7 = by;
    count_8[cls]++;
}

// 0x5DD6E0 — drop id from class list cls (last entry moves into its slot);
// its old index, or -1.
MATCH_FUNC(0x5DD6E0)
int V5DD_ObjLists::Remove_5DD6E0(int id, int cls)
{
    if (enabled_10 == 0)
        return -1;
    int last = count_8[cls];
    if (last == 0)
        return 0;
    last--;
    V5DD_Ent* e = lists_0[cls];
    for (int i = 0; i <= last; i++) {
        if (e[i].id == id) {
            if (i < last)
                e[i] = e[last];
            count_8[cls]--;
            return i;
        }
    }
    return -1;
}

// 0x5DDB50 — visibility of tile (x, y) for the +0x08 player masks: 0x0F
// when the explored-now mask (+0x124) hits, 0x80 for the seen mask (+0x120).
extern int* g_77227c[];
struct V5DD_Masks {
    char pad_00[0x120];
    int seen_120;                 // +0x120
    int visible_124;              // +0x124
};
class V5DD_VisMap {
public:
    int pad_0[2];
    V5DD_Masks* masks_8;          // +0x08
    unsigned char Get_5DDB50(int x, int y);
};
MATCH_FUNC(0x5DDB50)
unsigned char V5DD_VisMap::Get_5DDB50(int x, int y)
{
    int v = g_77227c[y][x];
    V5DD_Masks* m = masks_8;
    if (v & m->visible_124)
        return 0xf;
    unsigned char r = (m->seen_120 & v) ? 0x80 : 0;
    return r;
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

// Visibility map (fog of war) helpers 0x5DDD40..0x5DE320.
extern int* g_77227c[];           // 0x77227C per-row visibility bit words
extern VisSpan* g_6611a8[];       // 0x6611A8 square spans by radius
struct VisTile { char pad_00[9]; unsigned char b9; char pad_0a[0x1c - 0xa]; };  // 28 bytes
class VisExplore {
public:
    char pad_00[0x10];
    void Mark_4AEF90(int x, int y);
};
class VisPlayer {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void TileSeen_50(int x, int y);
    char pad_04[0x4c - 4];
    VisPlayer** players_4c;       // +0x4C
    char pad_50[0x8c - 0x50];
    VisPlayer* world_8c;          // +0x8C
    char pad_90[0x94 - 0x90];
    short ally_94;                // +0x94
    char pad_96[0x9c - 0x96];
    int id_9c;                    // +0x9C
    char pad_a0[0xac - 0xa0];
    VisExplore explore_ac;        // +0xAC
    char pad_ac2[0xfc - 0xac - sizeof(VisExplore)];
    int shared_fc[9];             // +0xFC
    int Get_48F970();
};
class VisMap {
public:
    char pad_00[8];
    int w_8;                      // +0x08
    int h_c;                      // +0x0C
    char pad_10[0x8e8c - 0x10];
    VisTile** rows_8e8c;          // +0x8E8C
    char Sub_47CC40(int x, int y, int* col, int* row);
    char Sub_47CCF0(int x, int y, int* a, int* b, int* c, int* d);
};
class VisGrid {
public:
    unsigned char** rows_00;      // +0x00 per-tile visibility counters
    VisPlayer* player_04;         // +0x04
    VisPlayer* player_08;         // +0x08
    VisMap* map_0c;               // +0x0C
    unsigned char* grid_10;       // +0x10 w*h counters (rows_00 point into it)
    int w_14;                     // +0x14
    int h_18;                     // +0x18
    int explored_1c;              // +0x1C
    int size_20;                  // +0x20
    int or_24;                    // +0x24
    int and_28;                   // +0x28
    int or_2c;                    // +0x2C
    int and_30;                   // +0x30
    VisGrid* Init_5DD890(VisMap* map, VisPlayer* player);
    void Free_5DDA80();
    int Explore_5DDD40(int x, int y, int r, int square, int flag, int a6, int a7);
    int ExploreNew_5DE450(int x0, int y0, int x1, int y1, int flag, int a6);
    void Unsee_5DE000(int x, int y, int r, int square, int flag, int a6, int a7);
    int ExploreRect_5DE120(int x0, int y0, int x1, int y1, int flag, int a6, int a7);
    void UnseeRect_5DE320(int x0, int y0, int x1, int y1, int flag, int a6, int a7);
};

// 0x5DD890 — per-player counter grid (0xFF = never seen) and the player's
// visible / explored bit masks.
#pragma intrinsic(memset)
MATCH_FUNC(0x5DD890)
VisGrid* VisGrid::Init_5DD890(VisMap* map, VisPlayer* player)
{
    player_04 = player->world_8c;
    player_08 = player;
    map_0c = map;
    w_14 = map->w_8;
    h_18 = map->h_c;
    explored_1c = 0;
    size_20 = w_14 * h_18;
    if (w_14 > 0 && h_18 > 0) {
        grid_10 = (unsigned char*)sub_5F8FF0(size_20, 1);
        rows_00 = (unsigned char**)sub_5F8FF0(h_18, 4);
        for (int i = 0; i < h_18; i++)
            rows_00[i] = grid_10 + w_14 * i;
        memset(grid_10, 0xff, h_18 * w_14);
    } else {
        grid_10 = 0;
        rows_00 = 0;
    }
    or_24 = 1 << player->id_9c;
    and_28 = ~or_24;
    or_2c = or_24 << 16;
    and_30 = ~or_2c;
    return this;
}
#pragma function(memset)

MATCH_FUNC(0x5DDA80)
void VisGrid::Free_5DDA80()
{
    if (grid_10) {
        sub_5F90B0(grid_10);
        grid_10 = 0;
    }
    if (rows_00) {
        sub_5F90B0(rows_00);
        rows_00 = 0;
    }
    player_08 = 0;
    map_0c = 0;
}

// 0x5DDD40 — explore/see the tiles of span table r (circle or square) around
// (x, y): first sight counts as explored (player +0xAC, shared ally +0xC0).
// Remaining diff: loop tail only. The original reuses ebx (dead after the
// `*p = c` store) for the v and t pointer bumps; ours loads t into edx before
// the store. Tried: all p/v/t init orders, bump orders, `*p++`, while loop,
// t as unsigned char* (+9), local declaration orders.
WIP_FUNC(0x5DDD40)
int VisGrid::Explore_5DDD40(int x, int y, int r, int square, int flag, int a6, int a7)
{
    int col, row;
    int count = 0;
    if (g_77267c != 0)
        return 0;
    int shared;
    short ally = player_04->ally_94;
    if (ally != -1 && player_04->players_4c[ally] != 0)
        shared = player_04->players_4c[ally]->shared_fc[player_08->id_9c] == 1;
    else
        shared = 0;
    VisPlayer* other = 0;
    int c3, d3;
    if (shared)
        other = player_04->players_4c[ally];
    if (r > 20)
        r = 20;
    VisSpan* sp;
    if (square)
        sp = g_6611a8[r];
    else
        sp = g_661154[r];
    for (; sp->dy != 999; sp++) {
        int ty = sp->dy + y;
        if (ty < 0 || ty >= h_18)
            continue;
        int tx = sp->x0 + x;
        if (tx < 0)
            tx = 0;
        int x1 = sp->x1 + x;
        if (x1 >= w_14)
            x1 = w_14 - 1;
        unsigned char* p = rows_00[ty] + tx;
        int* v = &g_77227c[ty][tx];
        VisTile* t = &map_0c->rows_8e8c[ty][tx];
        for (; tx <= x1; tx++) {
            unsigned char c = *p + 1;
            if (c == 0) {
                count++;
                explored_1c++;
                player_08->explore_ac.Mark_4AEF90(tx, ty);
                if (player_08->Get_48F970())
                    player_08->TileSeen_50(tx, ty);
                if (shared)
                    ((VisExplore*)((char*)other + 0xc0))->Mark_4AEF90(tx, ty);
                if (((unsigned char*)t)[0xb] & 0x60) {
                    if (map_0c->Sub_47CC40(tx, ty, &col, &row) && rows_00[row][col] == 0xff
                        && map_0c->Sub_47CCF0(tx, ty, &col, &row, &c3, &d3)) {
                        *p = 1;
                        ExploreNew_5DE450(col, row, c3, d3, flag, a6);
                    }
                }
                *v |= or_2c;
                c = 1;
                goto seen;
            } else if (c == 1) {
            seen:
                if (flag)
                    t->b9 = 0xf;
                *v |= or_24;
                if (player_08->Get_48F970())
                    player_08->TileSeen_50(tx, ty);
            } else if (c == 0xfa)
                c = 0xf9;
            *p = c;
            p++;
            v++;
            t++;
        }
    }
    return count;
}

// 0x5DE000 — undo 0x5DDD40's sight for span table r: decrement each counter,
// clearing the visible bits (+0x28 mask) and marking the tile 0x80 at zero.
MATCH_FUNC(0x5DE000)
void VisGrid::Unsee_5DE000(int x, int y, int r, int square, int flag, int a6, int a7)
{
    VisTile* t = 0;
    if (g_77267c != 0)
        return;
    if (r > 20)
        r = 20;
    VisSpan* sp;
    if (square)
        sp = g_6611a8[r];
    else
        sp = g_661154[r];
    for (; sp->dy != 999; sp++) {
        int ty = sp->dy + y;
        if (ty < 0 || ty >= h_18)
            continue;
        int tx = sp->x0 + x;
        if (tx < 0)
            tx = 0;
        int x1 = sp->x1 + x;
        if (x1 >= w_14)
            x1 = w_14 - 1;
        unsigned char* p = rows_00[ty] + tx;
        int* v = &g_77227c[ty][tx];
        if (flag)
            t = &map_0c->rows_8e8c[ty][tx];
        for (; tx <= x1; tx++) {
            unsigned char c = *p - 1;
            if (c == 0xff)
                c = 0;
            if (c == 0) {
                if (flag)
                    t->b9 = 0x80;
                *v &= and_28;
            }
            *p = c;
            p++;
            v++;
            t++;
        }
    }
}

// 0x5DE120 — 0x5DDD40 for a clamped tile rectangle (no Get_48F970 / 0x5DE450).
// Remaining diff: register allocation. The original keeps x0 in ecx and the
// row in edx (ours swapped), reloading x0 after the explore calls. Tried:
// loop on y0 directly, function-scope tx/ty, shared/else form, tile/other order.
WIP_FUNC(0x5DE120)
int VisGrid::ExploreRect_5DE120(int x0, int y0, int x1, int y1, int flag, int a6, int a7)
{
    int count = 0;
    if (g_77267c != 0)
        return 0;
    int shared = 0;
    short ally = player_04->ally_94;
    if (ally != -1)
        shared = player_04->players_4c[ally]->shared_fc[player_08->id_9c] == 1;
    VisTile* t = 0;
    VisPlayer* other = 0;
    if (shared)
        other = player_04->players_4c[ally];
    if (x0 >= w_14 || x1 < 0 || y0 >= h_18 || y1 < 0)
        return 0;
    if (x0 < 0)
        x0 = 0;
    if (x1 >= w_14)
        x1 = w_14 - 1;
    if (y0 < 0)
        y0 = 0;
    if (y1 >= h_18)
        y1 = h_18 - 1;
    for (; y0 <= y1; y0++) {
        int ty = y0;
        unsigned char* p = rows_00[ty] + x0;
        int* v = &g_77227c[ty][x0];
        if (flag)
            t = &map_0c->rows_8e8c[ty][x0];
        for (int tx = x0; tx <= x1; tx++) {
            unsigned char c = *p + 1;
            if (c == 0) {
                count++;
                explored_1c++;
                player_08->explore_ac.Mark_4AEF90(tx, ty);
                if (shared)
                    ((VisExplore*)((char*)other + 0xc0))->Mark_4AEF90(tx, ty);
                *v |= or_2c;
                c = 1;
                goto seen;
            } else if (c == 1) {
            seen:
                if (flag)
                    t->b9 = 0xf;
                *v |= or_24;
            } else if (c == 0xfa)
                c = 0xf9;
            *p = c;
            p++;
            v++;
            t++;
        }
    }
    return count;
}

// 0x5DE320 — 0x5DE000 for a clamped tile rectangle.
MATCH_FUNC(0x5DE320)
void VisGrid::UnseeRect_5DE320(int x0, int y0, int x1, int y1, int flag, int a6, int a7)
{
    VisTile* t = 0;
    if (g_77267c != 0)
        return;
    if (x0 >= w_14 || x1 < 0 || y0 >= h_18 || y1 < 0)
        return;
    if (x0 < 0)
        x0 = 0;
    if (x1 >= w_14)
        x1 = w_14 - 1;
    if (y0 < 0)
        y0 = 0;
    if (y1 >= h_18)
        y1 = h_18 - 1;
    for (int ty = y0; ty <= y1; ty++) {
        unsigned char* p = rows_00[ty] + x0;
        int* v = &g_77227c[ty][x0];
        if (flag)
            t = &map_0c->rows_8e8c[ty][x0];
        for (int tx = x0; tx <= x1; tx++) {
            unsigned char c = *p - 1;
            if (c == 0xff)
                c = 0;
            if (c == 0) {
                if (flag)
                    t->b9 = 0x80;
                *v &= and_28;
            }
            *p = c;
            p++;
            v++;
            t++;
        }
    }
}

// 0x5DE450 — explore the never-seen tiles (counter 0xFF) of a clamped tile
// rectangle: counter -> 0, explored marks (player +0xAC, shared ally +0xC0),
// optional fog byte 0x80, explored bit word. Returns the count.
// WIP: register allocation from the prologue on: the original zeroes with
// edi (ours ebx), keeps x1 in ebp / w in edx for the clamps (ours edx/edi)
// and keeps x0 in ecx through the row loop. Tried: looping on y0, count
// declared late, t as a byte pointer to +9, pointer bump order.
WIP_FUNC(0x5DE450)
int VisGrid::ExploreNew_5DE450(int x0, int y0, int x1, int y1, int flag, int a6)
{
    int count = 0;
    if (g_77267c != 0)
        return 0;
    int shared;
    short ally = player_04->ally_94;
    if (ally != -1 && player_04->players_4c[ally]->shared_fc[player_08->id_9c] == 1)
        shared = 1;
    else
        shared = 0;
    VisPlayer* other = 0;
    if (shared)
        other = player_04->players_4c[ally];
    if (x0 >= w_14 || x1 < 0 || y0 >= h_18 || y1 < 0)
        return 0;
    if (x0 < 0)
        x0 = 0;
    if (x1 >= w_14)
        x1 = w_14 - 1;
    if (y0 < 0)
        y0 = 0;
    if (y1 >= h_18)
        y1 = h_18 - 1;
    for (int ty = y0; ty <= y1; ty++) {
        unsigned char* p = rows_00[ty] + x0;
        int* v = &g_77227c[ty][x0];
        VisTile* t = &map_0c->rows_8e8c[ty][x0];
        for (int tx = x0; tx <= x1; tx++) {
            if (*p == 0xff) {
                count++;
                explored_1c++;
                player_08->explore_ac.Mark_4AEF90(tx, ty);
                if (shared)
                    ((VisExplore*)((char*)other + 0xc0))->Mark_4AEF90(tx, ty);
                if (flag)
                    t->b9 = 0x80;
                *v |= or_2c;
                *p = 0;
            }
            p++;
            t++;
            v++;
        }
    }
    return count;
}

// 0x5DE630 — the global w x h visibility bit words (g_77267c cleared).
class VisBits {
public:
    int w_0;                      // +0x00
    int h_4;                      // +0x04
    int* bits_8;                  // +0x08
    VisBits* Init_5DE630(int w, int h);
    void Clear_5DE7B0();
};
MATCH_FUNC(0x5DE630)
VisBits* VisBits::Init_5DE630(int w, int h)
{
    w_0 = w;
    h_4 = h;
    g_77267c = 0;
    if (h_4 > 0 && w_0 > 0) {
        bits_8 = (int*)sub_5F8FF0(w_0 * h_4, 4);
        Clear_5DE7B0();
        return this;
    }
    bits_8 = 0;
    w_0 = 0;
    h_4 = 0;
    Clear_5DE7B0();
    return this;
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

// 0x5DF040 (main game view edge scroll) lives in C_vt62D080.cpp.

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
    int s0 = g_6645c4->M_41C8C0(11);
    if (this->game && this->world)
        Draw_5D46C0();
    else {
        BeginDraw_28(0);
        this->area->Fill_460180(&this->rect, this->bg_color);
        EndDraw_2c();
    }
    int d = g_6645c4->M_41C8C0(11) - s0;
    g_6645c4->Add_41C800(6, timeGetTime() - d - t0);
    g_6645c4->Inc_41C850();
    g_6645c4->Add_41C800(12, d);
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
