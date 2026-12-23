// TShape — the 0x1C-byte SLP shape object (RGE "TShape"): ctor body
// 0x51E7F0, in-memory ctor 0x51E9E0, release 0x51EAE0, hit test 0x51EC30 with
// the SLP pixel classifier 0x51ECE0, and draw 0x51EFF0. Moved out of
// sim/free_sim.cpp; the 0x51EB90 frame rect moved in from ui/free_ui.cpp.
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x51EAE0 — dispose a 0x51Exx state object: conditional release of +0x0C,
// a possible 0x4BE6D0 transfer, then per-index 0x51FA10 resets over +0x18 and
// the +0x08 buffer release.
extern void __cdecl sub_4BE6D0(PTRINT a1, int a2);
#include "ui/tshape_tshape_51E7F0_shared.hpp"   // TShpRow51E, TShapeComment51E, TSpan51F
// The draw-area object 0x51EFF0 clips against (+0xC0 surface, +0xCC/+0xD0
// clip descriptors).
#include "gfx/TDrawArea.hpp"
#include "sim/C_cluster_522EB0.hpp"   // TClipSpan
#include "ui/T51E7F0Entry.hpp"

// 0x51E7F0 — shape constructor: clear the slots, then for a negative id load
// the named file (first through the 0x655AC8 prefix when the +0x68 config
// byte +0x3D is 1 and the file exists, with the extension replaced by
// 0x655AC4) into a malloc'd buffer; otherwise (or if that failed) fetch the
// 'slp ' resource id. A loaded buffer sets +0x10 = data + 0x20, +0x18 = frame
// count from data + 4 and the +0x14 flag.
extern char s_655AC8[];
extern char s_655AC4[];
extern char __cdecl sub_4BEF00(char* path);
extern int __cdecl sub_5FDCD4(char* path, int flags);     // _open
extern PTRINT __cdecl sub_4BE490(int type, int id, int* owned, int* size);

// 0x51E9E0 — shape constructor from an in-memory single-frame image: one
// malloc'd SLP (file header from 0x655AD0/0x655AD8, one frame row with the
// image size/hotspot, then the two per-row offset tables) owned as mode 1.
struct TShapeSrc51E9E0 {
    int width_00;                 // +0x00
    int height_04;                // +0x04 rows (entries of each table)
    int hotspot_x_08;             // +0x08
    int hotspot_y_0c;             // +0x0C
    int data_size_10;             // +0x10 pixel data bytes
    int* outline_14;              // +0x14 per-row outline offsets
    int* cmd_18;                  // +0x18 per-row command offsets
};
extern int g_slp_version_655ad0;
extern TShapeComment51E g_slp_comment_655ad8;
MATCH_FUNC(0x51E9E0)
TShape* TShape::Build_51E9E0(TShapeSrc51E9E0* src)
{
    int hdr = src->height_04 * 8 + 0x40;
    char* buf = (char*)malloc_5F8F80(src->data_size_10 + hdr);
    rows_10 = (TShapeRow*)(buf + 0x20);
    slp_0c = buf;
    valid_14 = 1;
    count_18 = 1;
    frame_buf_08 = 0;
    malloced_00 = 1;
    size_04 = src->data_size_10 + hdr;
    ((int*)buf)[1] = 1;
    *(int*)slp_0c = g_slp_version_655ad0;
    *(TShapeComment51E*)(slp_0c + 8) = g_slp_comment_655ad8;
    rows_10->malloced_00 = src->height_04 * 4 + 0x40;
    rows_10->size_04 = 0x40;
    rows_10->frame_buf_08 = 0;
    rows_10->slp_0c = 0;
    rows_10->width_10 = src->width_00;
    rows_10->height_14 = src->height_04;
    rows_10->hotspot_x_18 = src->hotspot_x_08;
    rows_10->hotspot_y_1c = src->hotspot_y_0c;
    int* dst = (int*)(slp_0c + 0x40);
    int* p = src->outline_14;
    for (int i = 0; i < src->height_04; i++)
        *dst++ = *p++;
    p = src->cmd_18;
    for (int j = 0; j < src->height_04; j++)
        *dst++ = *p++;
    return this;
}

MATCH_FUNC(0x51EAE0)
void TShape::Dtor_51EAE0()
{
    if (slp_0c)
    {
        if (malloced_00 == 1)
            free_5F90B0(slp_0c);
        if (malloced_00 == 0)
            sub_4BE6D0((PTRINT)slp_0c, size_04);
    }
    if (frame_buf_08)
    {
        for (int i = 0; i < count_18; i++)
            FreeCache_51FA10(i);
        free_5F90B0(frame_buf_08);
    }
}

// 0x51EB40 — width/height of frame (0, 0 and false when not loaded).
MATCH_FUNC(0x51EB40)
bool TShape::Size_51EB40(int frame, int* w, int* h)
{
    if (valid_14) {
        *w = rows_10[frame].width_10;
        *h = rows_10[frame].height_14;
        return 1;
    }
    *w = 0;
    *h = 0;
    return 0;
}

// 0x51EB90 — four-output accessor over the 0x20-byte entry array at +0x10:
// gate on the +0x14 flag and an inclusive 0..+0x18 index range, then fill the
// four caller outputs from entry +0x10/+0x14/+0x18/+0x1C with the negated and
// span-minus-one values; every miss zero-fills the outputs and returns false.
MATCH_FUNC(0x51EB90)
bool TShape::FrameRect_51EB90(int* a1, int* a2, int* a3, int* a4, int index)
{
    if (valid_14 != 0 && index >= 0 && index <= count_18)
    {
        *a1 = -rows_10[index].hotspot_x_18;
        *a2 = -rows_10[index].hotspot_y_1c;
        *a3 = rows_10[index].width_10 - rows_10[index].hotspot_x_18 - 1;
        *a4 = rows_10[index].height_14 - rows_10[index].hotspot_y_1c - 1;
        return true;
    }
    *a1 = 0;
    *a2 = 0;
    *a3 = 0;
    *a4 = 0;
    return false;
}

// 0x51EC30 — hit test: is (x, y) on an opaque pixel of frame `frame`? With
// `rel` the point is relative to the hotspot (mirrored when `flip`), else
// only mirrored. 0x51ECE0 returns 3 for a drawn colour pixel.
// One outline entry of an SLP frame (left/right transparent padding).
struct TShpOutline51E { unsigned short l, r; };
int __cdecl ShapeHit_51ECE0(unsigned char* data, TShpRow51E* row, int px, int y, char flip, char a6);
MATCH_FUNC(0x51EC30)
char TShape::Hit_51EC30(int x, int y, int frame, char flip, char a5, char rel)
{
    int dx, dy;
    if (!valid_14 || frame < 0 || frame >= count_18)
        return 0;
    if (rel)
    {
        if (!flip)
            dx = ((TShpRow51E*)((char*)rows_10 + frame * 0x20))->hx18 + x;
        else
            dx = ((TShpRow51E*)((char*)rows_10 + frame * 0x20))->hx18 - x;
        dy = ((TShpRow51E*)((char*)rows_10 + frame * 0x20))->hy1c + y;
    }
    else
    {
        if (flip)
            dx = -x;
        else
            dx = x;
        dy = y;
    }
    return ShapeHit_51ECE0((unsigned char*)slp_0c, ((TShpRow51E*)((char*)rows_10 + frame * 0x20)), dx, dy, flip, a5) == 3;
}

// 0x51ECE0 — classify pixel (px, y) of an SLP frame: 0 outside / run past,
// 1 outline padding or row end, 2 skip (transparent), 3 colour, 4 shadow;
// the 0x0E/0x1E/0x4E/0x5E/0x6E/0x7E extended commands demote the next run
// to 2 depending on `flip`/`a6`.
MATCH_FUNC(0x51ECE0)
int __cdecl ShapeHit_51ECE0(unsigned char* data, TShpRow51E* row, int px, int y, char a5, char a6)
{
    if (!row || !data)
        return 0;
    int w = row->w10;
    if (px < 0 || y < 0 || px >= w || y >= row->h14)
        return 0;
    TShpOutline51E* ol = (TShpOutline51E*)(data + row->f04);
    int left = ol[y].l;
    if (left < 0)
        return 1;
    if (px < left)
        return 1;
    int right = ol[y].r;
    if (px >= w - right)
        return 1;
    unsigned char* p = data + *(int*)(data + row->f00 + y * 4);
    int res = 3;
    int x = left;
    while (x < w)
    {
        if (px < x)
            return 0;
        unsigned char cmd = *p++;
        unsigned int c = cmd;
        unsigned int n;
        switch (c & 0xf)
        {
        case 0: case 4: case 8: case 12:
            n = c >> 2;
            x += n;
            if (px < x)
                return res & 3;
            p += n;
            break;
        case 2:
            n = ((c & 0xf0) << 4) | *p;
            x += n;
            if (px < x)
                return res & 3;
            p += n + 1;
            break;
        case 1: case 5: case 9: case 13:
            n = c >> 2;
            x += n;
            if (px < x)
                return 2;
            break;
        case 3:
            n = ((c & 0xf0) << 4) | *p++;
            x += n;
            if (px < x)
                return 2;
            break;
        case 6:
            n = c >> 4;
            if (!n)
                n = *p++;
            x += n;
            if (px < x)
                return res & 3;
            p += n;
            break;
        case 7: case 10:
            n = c >> 4;
            if (!n)
                n = *p++;
            x += n;
            if (px < x)
                return res & 3;
            p++;
            break;
        case 11:
            n = c >> 4;
            if (!n)
                n = *p++;
            x += n;
            if (px < x)
                return 4;
            break;
        case 14:
            switch (c)
            {
            case 0x0e:
                if (!a5)
                    break;
                res = 2;
                continue;
            case 0x1e:
                if (a5)
                    break;
                res = 2;
                continue;
            case 0x2e: case 0x3e:
                break;
            case 0x4e: case 0x6e:
                if (!a6)
                    res = 2;
                if (px == x)
                    return res & 3;
                x++;
                break;
            case 0x5e: case 0x7e:
                n = *p++;
                if (!a6)
                    res = 2;
                x += n;
                if (px < x)
                    return res & 3;
                break;
            case 0x8e:
                n = *p;
                x += n * 2 - 1;
                if (px < x)
                    return res & 3;
                p += n + 1;
                break;
            default:
                return 0;
            }
            break;
        case 15:
            return 1;
        default:
            return 0;
        }
        res = 3;
    }
    return 0;
}

#include "ui/tshape_tshape_51E7F0_shared2.hpp"   // TDrawSys51E
extern TDrawSys51E* g_draw_list_7407B0;
extern int __cdecl sub_6198E0();
extern void __cdecl sub_619780(int a1, int a2, int a3, int a4);
extern void __cdecl sub_619820(PTRINT a1, PTRINT a2, PTRINT a3, int a4, int a5, int a6, int a7);
extern void __cdecl sub_6199C0(PTRINT a1);
extern void __cdecl sub_619BC0(void* data, int x, PTRINT y, int w, int h, int a6, int a7, int a8);
MATCH_FUNC(0x51EFF0)
char TShape::Draw_51EFF0(TDrawArea* draw_area, int x, PTRINT y, int frame, PTRINT color)
{
    TDrawArea* area = draw_area;
    char restore = 0;
    if (frame < 0 || frame >= count_18 || !valid_14)
        return 0;
    TShpRow51E* row = (TShpRow51E*)(slp_0c + (frame + 1) * 0x20);
    if (g_drawing_terrain_7407ac)
    {
        g_draw_list_7407B0->Add_5DC6D0(slp_0c, row, g_shape_draw_key_7407a0, x - row->hx18, y - row->hy1c, g_shape_draw_flags_74079c, color,
                           sub_6198E0(), g_shape_draw_arg_7407a4, g_shape_draw_id_7407a8, this, frame);
        return 1;
    }
    if ((g_shape_draw_flags_74079c & 4) == 4)
    {
        sub_619780(0xffffff, 0, 0xffff00ff, 0);
        restore = 1;
    }
    if ((g_shape_draw_flags_74079c & 8) == 8)
    {
        int c = (g_shape_draw_flags_74079c >> 4) & 0xff;
        int v = c << 16 | c;
        sub_619780(0xff00ff00, v, 0xff00ff, v << 8);
        restore = 1;
    }
    TClipSpan* s = area->CurClipSpans_D0;
    int d = s->height_50;
    sub_619820((PTRINT)area->CurRowPtrs_C0, (PTRINT)s->row_heads_3c, (PTRINT)s->row_tails_40, 0, 0, s->clip_x1_5c,
               area->ClipSpans_CC->height_50 < d ? area->ClipSpans_CC->height_50 - 1 : d - 1);
    if (color)
        sub_6199C0(color);
    row = (TShpRow51E*)(slp_0c + (frame + 1) * 0x20);
    sub_619BC0(slp_0c, x - row->hx18, y - row->hy1c, row->w10, row->h14, row->f00, row->f04, g_shape_draw_flags_74079c & 3);
    if (restore)
        sub_619780(0xff00ff, 0, 0xff00ff00, 0);
    return 1;
}

// 0x51F1A0 — 0x51EFF0 drawn horizontally mirrored (x anchored at the right
// edge, flags | 2).
MATCH_FUNC(0x51F1A0)
char TShape::Draw_51F1A0(TDrawArea* draw_area, int x, int y, int frame, PTRINT color)
{
    TDrawArea* area = draw_area;
    char restore = 0;
    if (frame < 0 || frame >= count_18 || !valid_14)
        return 0;
    TShpRow51E* row = (TShpRow51E*)(slp_0c + (frame + 1) * 0x20);
    if (g_drawing_terrain_7407ac)
    {
        g_draw_list_7407B0->Add_5DC6D0(slp_0c, row, g_shape_draw_key_7407a0, row->hx18 - row->w10 + x, y - row->hy1c, g_shape_draw_flags_74079c | 2,
                           color, sub_6198E0(), g_shape_draw_arg_7407a4, g_shape_draw_id_7407a8, this, frame);
        return 1;
    }
    if ((g_shape_draw_flags_74079c & 4) == 4)
    {
        sub_619780(0xffffff, 0, 0xffff00ff, 0);
        restore = 1;
    }
    if ((g_shape_draw_flags_74079c & 8) == 8)
    {
        int c = (g_shape_draw_flags_74079c >> 4) & 0xff;
        int v = c << 16 | c;
        sub_619780(0xff00ff00, v, 0xff00ff, v << 8);
        restore = 1;
    }
    TClipSpan* s = area->CurClipSpans_D0;
    int d = s->height_50;
    sub_619820((PTRINT)area->CurRowPtrs_C0, (PTRINT)s->row_heads_3c, (PTRINT)s->row_tails_40, 0, 0, s->clip_x1_5c,
               area->ClipSpans_CC->height_50 < d ? area->ClipSpans_CC->height_50 - 1 : d - 1);
    if (color)
        sub_6199C0(color);
    row = (TShpRow51E*)(slp_0c + (frame + 1) * 0x20);
    sub_619BC0(slp_0c, row->hx18 - row->w10 + x, y - row->hy1c, row->w10, row->h14, row->f00, row->f04,
               (g_shape_draw_flags_74079c & 1) | 2);
    if (restore)
        sub_619780(0xff00ff, 0, 0xff00ff00, 0);
    return 1;
}

// 0x51F360 — frame index's span cache record (+0x08 table, allocated and
// cleared on first use; built by 0x51F3D0); 0 when out of range.
MATCH_FUNC(0x51F360)
void* TShape::Cache_51F360(int index)
{
    if (index < 0 || index >= count_18)
        return 0;
    if (!frame_buf_08) {
        frame_buf_08 = (TFrameCache51FA10**)new_5F8F60(count_18 * (int)sizeof(void*));
        for (int i = 0; i < count_18; i++)
            ((void**)frame_buf_08)[i] = 0;
    }
    if (!((void**)frame_buf_08)[index])
        BuildCache_51F3D0(index);
    return ((void**)frame_buf_08)[index];
}

extern unsigned char g_span_open_7407b4;        // run open
extern int g_span_start_7407b8;                  // run start
extern int g_span_length_7407bc;                  // run length
extern TSpan51F* g_span_pairs_7407c0;            // pair list
extern int g_span_pair_count_7407c4;                  // pair count
extern int g_span_pair_cap_7407c8;                  // pair capacity
// The recorder entry points are TShape thiscall members that never use
// `this` (0x51F3D0 passes its ecx through, which shapes the register choice).

// 0x51F3D0 — build frame index's span cache: decode each SLP row's commands
// into opaque runs (0x51F850/0x51F8B0) between its outline edges, recording
// each row's first pair; the record keeps the per-row pair pointers (+0x0C),
// the pair list (+0x10) and its count (+0x08).
struct TCache51F {
    int width_00;
    int rows_04;
    int count_08;
    PTRINT* rows_0c;
    TSpan51F* spans_10;
};
struct TEdge51F {
    unsigned short left;
    unsigned short right;
};
MATCH_FUNC(0x51F3D0)
char TShape::BuildCache_51F3D0(int index)
{
    if (((void**)frame_buf_08)[index])
        return 1;
    unsigned char* shp = (unsigned char*)slp_0c;
    TCache51F* rec = (TCache51F*)new_5F8F60(sizeof(TCache51F));
    int width = rows_10[index].width_10;
    int rows = rows_10[index].height_14;
    ((void**)frame_buf_08)[index] = rec;
    rec->width_00 = width;
    rec->rows_04 = rows;
    rec->count_08 = 0;
    int n = rows + 1;
    PTRINT* rowbuf = (PTRINT*)new_5F8F60(n * (int)sizeof(void*));
    rec->rows_0c = rowbuf;
    g_span_pair_cap_7407c8 = (width / 100 + 1) * rows * 4;
    g_span_pairs_7407c0 = (TSpan51F*)new_5F8F60(g_span_pair_cap_7407c8 * sizeof(TSpan51F));
    g_span_pair_count_7407c4 = 0;
    g_span_open_7407b4 = 0;
    g_span_start_7407b8 = 0;
    g_span_length_7407bc = 0;
    TEdge51F* edge = (TEdge51F*)(shp + rows_10[index].size_04);
    int* cmds = (int*)(shp + rows_10[index].malloced_00);
    int y;
    int pos;
    for (y = 0; y < rows; y++) {
        int end = width - edge[y].right - 1;
        pos = edge[y].left;
        unsigned char* p = shp + cmds[y];
        rowbuf[y] = g_span_pair_count_7407c4;
        AddSpan_51F910(-1, -1);
        char opaque = 1;
        char cont = 1;
        while (pos <= end && cont) {
            unsigned char b = *p++;
            int c;
            switch (b & 0xf) {
            case 0:
            case 4:
            case 8:
            case 12:
                c = b >> 2;
                Span_51F850(opaque, &pos, c);
                p += c;
                break;
            case 2:
                c = (b & 0xf0) << 4 | *p;
                Span_51F850(opaque, &pos, c);
                p += c + 1;
                break;
            case 1:
            case 5:
            case 9:
            case 13:
                FlushSpan_51F8B0(&pos, b >> 2);
                break;
            case 3:
                c = (b & 0xf0) << 4 | *p;
                p++;
                FlushSpan_51F8B0(&pos, c);
                break;
            case 6:
                c = b >> 4;
                if (!c)
                    c = *p++;
                Span_51F850(opaque, &pos, c);
                p += c;
                break;
            case 7:
            case 10:
                c = b >> 4;
                if (!c)
                    c = *p++;
                Span_51F850(opaque, &pos, c);
                p++;
                break;
            case 11:
                c = b >> 4;
                if (!c)
                    c = *p++;
                Span_51F850(opaque, &pos, c);
                break;
            case 14:
                switch (b) {
                case 0x0e:
                case 0x2e:
                case 0x3e:
                    break;
                case 0x1e:
                    opaque = 0;
                    continue;
                case 0x4e:
                case 0x6e:
                    FlushSpan_51F8B0(&pos, 1);
                    break;
                case 0x5e:
                case 0x7e:
                    FlushSpan_51F8B0(&pos, *p++);
                    break;
                case 0x8e:
                    c = *p;
                    Span_51F850(opaque, &pos, c * 2 - 1);
                    p += c + 1;
                    break;
                default:
                    cont = 0;
                    break;
                }
                break;
            case 15:
                FlushSpan_51F8B0(&pos, 0);
            default:
                cont = 0;
                break;
            }
            opaque = 1;
        }
        if (g_span_open_7407b4) {
            AddSpan_51F910(g_span_start_7407b8, g_span_start_7407b8 + g_span_length_7407bc - 1);
            g_span_open_7407b4 = 0;
            g_span_start_7407b8 = 0;
            g_span_length_7407bc = 0;
        }
    }
    rowbuf[rows] = g_span_pair_count_7407c4;
    AddSpan_51F910(-1, -1);
    TrimSpans_51F9B0();
    for (y = 0; y <= rows; y++)
        rowbuf[y] = (PTRINT)&g_span_pairs_7407c0[rowbuf[y]];
    rec->spans_10 = g_span_pairs_7407c0;
    rec->count_08 = g_span_pair_count_7407c4;
    g_span_pairs_7407c0 = 0;
    return 1;
}

// 0x51F850 — advance *pos by n; opaque pixels extend (or open) the run,
// transparent ones close it (0x51F8B0).
MATCH_FUNC(0x51F850)
void TShape::Span_51F850(char opaque, int* pos, int n)
{
    if (opaque) {
        if (!g_span_open_7407b4) {
            g_span_open_7407b4 = 1;
            g_span_start_7407b8 = *pos;
            g_span_length_7407bc = 0;
        }
        g_span_length_7407bc += n;
        *pos += n;
        return;
    }
    FlushSpan_51F8B0(pos, n);
}

// 0x51F8B0 — close an open run into the pair list, then advance *pos by n.
MATCH_FUNC(0x51F8B0)
void TShape::FlushSpan_51F8B0(int* pos, int n)
{
    if (g_span_open_7407b4) {
        AddSpan_51F910(g_span_start_7407b8, g_span_start_7407b8 + g_span_length_7407bc - 1);
        g_span_open_7407b4 = 0;
        g_span_start_7407b8 = 0;
        g_span_length_7407bc = 0;
        *pos += n;
        return;
    }
    *pos += n;
}

// 0x51F910 — append {start, end}, doubling the list when full.
#pragma intrinsic(memcpy)
MATCH_FUNC(0x51F910)
void TShape::AddSpan_51F910(int start, int end)
{
    if (g_span_pair_count_7407c4 >= g_span_pair_cap_7407c8) {
        int cap = g_span_pair_cap_7407c8 * 2;
        TSpan51F* p = (TSpan51F*)new_5F8F60(cap * sizeof(TSpan51F));
        memcpy(p, g_span_pairs_7407c0, g_span_pair_count_7407c4 * 8);
        free_5F90B0(g_span_pairs_7407c0);
        g_span_pairs_7407c0 = p;
        g_span_pair_cap_7407c8 = cap;
    }
    g_span_pairs_7407c0[g_span_pair_count_7407c4].start = start;
    g_span_pairs_7407c0[g_span_pair_count_7407c4].end = end;
    g_span_pair_count_7407c4++;
}

// 0x51F9B0 — shrink the pair list to its count.
MATCH_FUNC(0x51F9B0)
void TShape::TrimSpans_51F9B0()
{
    if (g_span_pair_count_7407c4 < g_span_pair_cap_7407c8) {
        TSpan51F* p = (TSpan51F*)new_5F8F60(g_span_pair_count_7407c4 * sizeof(TSpan51F));
        memcpy(p, g_span_pairs_7407c0, g_span_pair_count_7407c4 * 8);
        free_5F90B0(g_span_pairs_7407c0);
        g_span_pairs_7407c0 = p;
        g_span_pair_cap_7407c8 = g_span_pair_count_7407c4;
    }
}
#pragma function(memcpy)

// 0x51FA10 — free frame index's cached record (+0x08 table): its +0x0C and
// +0x10 buffers, then the record; false when there is none.
struct TFrameCache51FA10 {
    char pad_00[0x0c];
    void* buf_0c;
    void* buf_10;
};
MATCH_FUNC(0x51FA10)
char TShape::FreeCache_51FA10(int index)
{
    if (!frame_buf_08[index])
        return 0;
    if (frame_buf_08[index]->buf_0c)
        free_5F90B0(frame_buf_08[index]->buf_0c);
    if (frame_buf_08[index]->buf_10)
        free_5F90B0(frame_buf_08[index]->buf_10);
    free_5F90B0(frame_buf_08[index]);
    return 1;
}
