#include "ptrint.h"
#include "sim/C_cluster_522EB0.hpp"

#pragma intrinsic(memset)

#include "sim/S522E10Node.hpp"
#include "sim/S522E10.hpp"
MATCH_FUNC(0x522E10)
void S522E10::Add_522E10(S522E10Node* node)
{
    node->next_0 = head_10;
    node->prev_4 = 0;
    head_10 = node;
    ++count_20;
}

// 0x522E30 — return the span chain first..last (to the end when last is 0)
// to the +0x10 free list; counts the nodes into +0x20 and returns the count.
MATCH_FUNC(0x522E30)
int TClipSpan::FreeSpans_522E30(T5230F0Span* first, T5230F0Span* last)
{
    int n = 0;
    T5230F0Span* p = first;
    if (first == 0)
        return 0;
    if (last == 0)
    {
        do
        {
            last = p;
            field_20++;
            n++;
            p = p->next_0;
        } while (p);
    }
    else
    {
        while (p)
        {
            field_20++;
            n++;
            if (p == last)
                break;
            p = p->next_0;
        }
    }
    last->next_0 = (T5230F0Span*)field_10;
    field_10 = (PTRINT)first;
    return n;
}

MATCH_FUNC(0x522E90)
void C_cluster_522D20::M_522E90()
{
    field_10 = 0;
    field_14 = 0;
    field_18 = 0;
    field_20 = field_1c;
    field_38++;
}


// 0x522FF0 — sort the two coordinate pairs, clamp to +0x50/+0x54 and store.
MATCH_FUNC(0x522FF0)
void TClipSpan::SetRect_522FF0(int a1, PTRINT a2, int a3, PTRINT a4)
{
    if (a1 > a3) {
        int t = a1;
        a1 = a3;
        a3 = t;
    }
    if (a2 > a4) {
        PTRINT t = a2;
        a2 = a4;
        a4 = t;
    }
    if (a2 < 0)
        a2 = 0;
    if (a4 < 0)
        return;
    if (a2 >= height_50)
        return;
    if (a4 >= height_50)
        a4 = height_50 - 1;
    if (a1 < 0)
        a1 = 0;
    if (a3 < 0)
        return;
    if (a1 >= width_54)
        return;
    if (a3 >= width_54)
        a3 = width_54 - 1;
    clip_y0_60 = a2;
    clip_y1_64 = a4;
    clip_x0_58 = a1;
    clip_x1_5c = a3;
}

// 0x523060 — clear the five +0x3C..+0x4C pools through the base reset first.
MATCH_FUNC(0x523060)
void TClipSpan::Begin_523060()
{
    this->M_522E90();
    memset(row_heads_3c, 0, height_50 * (int)sizeof(void*));
    memset(row_tails_40, 0, height_50 * (int)sizeof(void*));
    memset(row_min_44, 0, height_50 * sizeof(*row_min_44));
    memset(row_max_48, 0, height_50 * sizeof(*row_max_48));
    memset(row_counts_4c, 0, height_50 * sizeof(*row_counts_4c));
}
#include "sim/S522E10Node.hpp"
#include "sim/S522E10.hpp"

// 0x5230F0 — add the column run [x0,x1] to row y's sorted span list. Rows
// outside +0x60..+0x64 and runs outside +0x58..+0x5C are dropped; the run is
// ordered and clamped. An empty row gets one span from the 0x522D90 pool.
// Otherwise: a run at/before the row min either becomes a new head (gap
// before it), swallows the whole row (frees the rest through 0x522E30), or
// extends the head forward, merging and freeing spans it reaches; a run at/
// after the row max mirrors that at the tail; an interior run is inserted
// before the first span it cannot touch or extends that span, merging the
// following spans. +0x44/+0x48 track the row min/max, +0x4C the span count.
// The middle case walks with its own cursor (cur/s/tail reuse sets the
// register assignment); store orders follow the original.
MATCH_FUNC(0x5230F0)
void TClipSpan::ClipSpan_5230F0(int x0, int x1, PTRINT y)
{
    if (y < clip_y0_60 || y > clip_y1_64)
        return;
    if (x0 > x1)
    {
        int t = x0;
        x0 = x1;
        x1 = t;
    }
    if (x1 < clip_x0_58 || x0 > clip_x1_5c)
        return;
    if (x0 < clip_x0_58)
        x0 = clip_x0_58;
    if (x1 > clip_x1_5c)
        x1 = clip_x1_5c;

    if (row_heads_3c[y] == 0)
    {
        T5230F0Span* n = (T5230F0Span*)Pop_522D90();
        n->prev_4 = 0;
        n->next_0 = 0;
        n->x0_8 = x0;
        n->x1_c = x1;
        row_heads_3c[y] = n;
        row_tails_40[y] = n;
        row_min_44[y] = x0;
        row_max_48[y] = x1;
        row_counts_4c[y]++;
        return;
    }
    T5230F0Span* head = row_heads_3c[y];
    T5230F0Span* tail = row_tails_40[y];
    T5230F0Span* s;
    if (x0 <= row_min_44[y])
    {
        if (x1 < row_min_44[y] - 1)
        {
            T5230F0Span* n = (T5230F0Span*)Pop_522D90();
            n->prev_4 = 0;
            n->next_0 = head;
            head->prev_4 = n;
            n->x0_8 = x0;
            n->x1_c = x1;
            row_min_44[y] = x0;
            row_heads_3c[y] = n;
            row_counts_4c[y]++;
            return;
        }
        if (x1 >= row_max_48[y])
        {
            row_counts_4c[y] -= FreeSpans_522E30(head->next_0, 0);
            head->prev_4 = 0;
            head->next_0 = 0;
            head->x0_8 = x0;
            head->x1_c = x1;
            row_tails_40[y] = head;
            row_max_48[y] = x1;
            row_min_44[y] = x0;
            return;
        }
        s = head;
        row_min_44[y] = x0;
        while (x1 + 1 >= head->x0_8)
        {
            if (x1 <= head->x1_c)
            {
                s->x0_8 = x0;
                return;
            }
            head = head->next_0;
            if (x1 + 1 < head->x0_8)
            {
                s->x0_8 = x0;
                s->x1_c = x1;
                return;
            }
            row_heads_3c[y] = head;
            head->prev_4 = 0;
            ((S522E10*)this)->Add_522E10((S522E10Node*)s);
            row_counts_4c[y]--;
            s = head;
        }
        return;
    }
    if (x1 >= row_max_48[y])
    {
        if (x0 > row_max_48[y] + 1)
        {
            T5230F0Span* n = (T5230F0Span*)Pop_522D90();
            n->prev_4 = tail;
            n->next_0 = 0;
            tail->next_0 = n;
            n->x0_8 = x0;
            n->x1_c = x1;
            row_max_48[y] = x1;
            row_tails_40[y] = n;
            row_counts_4c[y]++;
            return;
        }
        s = tail;
        row_max_48[y] = x1;
        while (x0 - 1 <= tail->x1_c)
        {
            if (x0 >= tail->x0_8)
            {
                s->x1_c = x1;
                return;
            }
            tail = tail->prev_4;
            if (x0 - 1 > tail->x1_c)
            {
                s->x0_8 = x0;
                s->x1_c = x1;
                return;
            }
            row_tails_40[y] = tail;
            tail->next_0 = 0;
            ((S522E10*)this)->Add_522E10((S522E10Node*)s);
            row_counts_4c[y]--;
            s = tail;
        }
        return;
    }
    T5230F0Span* cur = head;
    while (cur->x1_c < x0 - 1)
        cur = cur->next_0;
    if (cur->x0_8 > x1 + 1)
    {
        s = (T5230F0Span*)Pop_522D90();
        s->prev_4 = cur->prev_4;
        s->next_0 = cur;
        cur->prev_4 = s;
        s->prev_4->next_0 = s;
        s->x0_8 = x0;
        s->x1_c = x1;
        row_counts_4c[y]++;
        return;
    }
    if (x0 < cur->x0_8)
        cur->x0_8 = x0;
    if (cur->x1_c >= x1)
        return;
    tail = cur->next_0;
    while (tail)
    {
        if (x1 + 1 < tail->x0_8)
        {
            cur->x1_c = x1;
            return;
        }
        if (x1 <= tail->x1_c)
        {
            cur->x1_c = tail->x1_c;
            cur->next_0 = tail->next_0;
            ((S522E10*)this)->Add_522E10((S522E10Node*)tail);
            row_counts_4c[y]--;
            if (cur->next_0)
                cur->next_0->prev_4 = cur;
            else
                row_tails_40[y] = cur;
            return;
        }
        if (tail->prev_4)
            tail->prev_4->next_0 = tail->next_0;
        if (tail->next_0)
            tail->next_0->prev_4 = tail->prev_4;
        s = tail;
        tail = tail->next_0;
        ((S522E10*)this)->Add_522E10((S522E10Node*)s);
        row_counts_4c[y]--;
    }
}

// 0x5234B0 — add a shape's outline rows at (dx, dy): each row of the shape's
// {left, right} short pairs (data +0x04 at byte offset off) whose left has
// no 0x8000 flag adds the 4-aligned column run [dx+left, dx+w-1-right]
// (mirrored: [dx+right, dx+w-1-left]); rows outside the y clip are skipped.
struct T5234B0Shape {
    int pad_00;
    int data_04;                  // +0x04 where the row outline table is in the shape data
    char pad_08[0x10 - 8];
    int w_10;                     // +0x10 width
    int h_14;                     // +0x14 height
};
MATCH_FUNC(0x5234B0)
void TClipSpan::AddShape_5234B0(PTRINT data, T5234B0Shape* s, int dx, int dy, int mirror)
{
    if (!s)
        return;
    short* p = (short*)(s->data_04 + data);
    int right = s->w_10 + dx - 1;
    int y;
    if (!mirror) {
        for (y = dy; y < s->h_14 + dy; y++) {
            short l = *p++;
            short r = *p++;
            if (y >= clip_y0_60 && y <= clip_y1_64 && !(l & 0x8000))
                ClipSpan_5230F0((l + dx) & ~3, (right - r) | 3, y);
        }
    } else {
        for (y = dy; y < s->h_14 + dy; y++) {
            short l = *p++;
            short r = *p++;
            if (y >= clip_y0_60 && y <= clip_y1_64 && !(l & 0x8000))
                ClipSpan_5230F0((r + dx) & ~3, (right - l) | 3, y);
        }
    }
}

// 0x5235A0 — add the 4-aligned cells of the line (x0,y0)-(x1,y1): vertical
// and horizontal lines directly, otherwise Bresenham, one run per row
// (x-major) or one cell per row (y-major).
// Matched (W11): the vertical branch swaps and walks the params themselves
// (a top/bot copy gets copy-propagated into y0's home), and the y-major loop
// is `while (1)` with `return` at the end test (a `for (;;) ... break` is
// rotated with a duplicated head call, which raised y's priority over y0).
MATCH_FUNC(0x5235A0)
void TClipSpan::AddLine_5235A0(int x0, int y0, int x1, int y1)
{
    if (x0 == x1) {
        if (y0 > y1) {
            int t = y0;
            y0 = y1;
            y1 = t;
        }
        int l = x0 & ~3;
        int r = x0 | 3;
        for (; y0 <= y1; y0++)
            ClipSpan_5230F0(l, r, y0);
        return;
    }
    if (y0 == y1) {
        ClipSpan_5230F0(x0 & ~3, x1 | 3, y0);
        return;
    }
    if (x1 < x0) {
        int t = y0;
        y0 = y1;
        y1 = t;
        t = x0;
        x0 = x1;
        x1 = t;
    }
    int dx = x1 - x0 + 1;
    int y = y0;
    int step;
    int dy;
    if (y0 < y1) {
        step = 1;
        dy = y1 - y0 + 1;
    } else {
        step = -1;
        dy = y0 - y1 + 1;
    }
    if (dx >= dy) {
        int err = 0;
        int start = x0;
        int x;
        for (x = x0; x < x1; x++) {
            err += dy;
            if (err >= dx) {
                ClipSpan_5230F0(start & ~3, x | 3, y);
                y += step;
                err -= dx;
                start = x + 1;
            }
        }
        ClipSpan_5230F0(start & ~3, x | 3, y);
    } else {
        int x = x0;
        int err = 0;
        while (1) {
            ClipSpan_5230F0(x & ~3, x | 3, y);
            if (y == y1)
                return;
            err += dx;
            if (err >= dy) {
                x++;
                err -= dy;
            }
            y += step;
        }
    }
}

// 0x523700 — add a run list {y, x0, x1} (0xFF-terminated) offset by (dx, dy).
MATCH_FUNC(0x523700)
void TClipSpan::AddRuns_523700(unsigned char* p, int dx, int dy)
{
    for (; p; p += 3) {
        int y = p[0];
        if (y == 0xff)
            return;
        ClipSpan_5230F0(p[1] + dx, p[2] + dx, y + dy);
    }
}

// 0x523750 — erase a run list {y, x0, x1} (0xFF-terminated) offset by (dx, dy).
MATCH_FUNC(0x523750)
void TClipSpan::EraseRuns_523750(unsigned char* p, int dx, int dy)
{
    for (; p; p += 3) {
        int y = p[0];
        if (y == 0xff)
            return;
        EraseRun_5237A0(p[1] + dx, p[2] + dx, y + dy);
    }
}

// 0x5237A0 — erase the column run [x0,x1] from row y's span list: clip like
// 0x5230F0; a run covering the row frees it all (0x522E30); a run inside one
// span splits it (0x522D90); otherwise trim the first span, unlink/free the
// covered ones (0x522E10) and trim the next. The loop needs the explicit
// `if (!s) break;` at its end for the original latch layout.
MATCH_FUNC(0x5237A0)
void TClipSpan::EraseRun_5237A0(int x0, int x1, int y)
{
    if (y < clip_y0_60 || y > clip_y1_64)
        return;
    if (x0 > x1)
    {
        int t = x0;
        x0 = x1;
        x1 = t;
    }
    if (x1 < clip_x0_58 || x0 > clip_x1_5c)
        return;
    if (x0 < clip_x0_58)
        x0 = clip_x0_58;
    if (x1 > clip_x1_5c)
        x1 = clip_x1_5c;

    if (row_heads_3c[y] == 0)
        return;
    if (x1 < row_min_44[y] || x0 > row_max_48[y])
        return;
    if (x0 <= row_min_44[y] && x1 >= row_max_48[y])
    {
        FreeSpans_522E30(row_heads_3c[y], row_tails_40[y]);
        row_heads_3c[y] = 0;
        row_tails_40[y] = 0;
        row_counts_4c[y] = 0;
        row_min_44[y] = 0;
        row_max_48[y] = 0;
        return;
    }
    T5230F0Span* first = row_heads_3c[y];
    T5230F0Span* tail = row_tails_40[y];
    T5230F0Span* s = first;
    while (s->x1_c < x0)
        s = s->next_0;
    if (x0 > s->x0_8 && x1 < s->x1_c)
    {
        T5230F0Span* n = (T5230F0Span*)Pop_522D90();
        n->prev_4 = s;
        n->next_0 = s->next_0;
        s->next_0 = n;
        if (n->next_0)
            n->next_0->prev_4 = n;
        if (s == tail)
            row_tails_40[y] = n;
        n->x0_8 = x1 + 1;
        n->x1_c = s->x1_c;
        s->x1_c = x0 - 1;
        row_counts_4c[y]++;
        return;
    }
    if (x0 > s->x0_8)
    {
        s->x1_c = x0 - 1;
        s = s->next_0;
    }
    while (s)
    {
        if (x0 > s->x0_8 || x1 < s->x1_c)
            break;
            if (s == first)
                first = s->next_0;
            if (s == tail)
                tail = s->prev_4;
            if (s->prev_4)
                s->prev_4->next_0 = s->next_0;
            if (s->next_0)
                s->next_0->prev_4 = s->prev_4;
            T5230F0Span* nx = s->next_0;
            ((S522E10*)this)->Add_522E10((S522E10Node*)s);
            row_counts_4c[y]--;
            s = nx;
        if (!s)
            break;
    }
    if (s && x1 >= s->x0_8)
        s->x0_8 = x1 + 1;
    row_heads_3c[y] = first;
    row_tails_40[y] = tail;
    row_min_44[y] = first->x0_8;
    row_max_48[y] = tail->x1_c;
}

// 0x5239A0 — rebuild from the union of two same-sized span sets: reset, then
// re-add every span of a and b row by row, widened to 4-column alignment.
MATCH_FUNC(0x5239A0)
void TClipSpan::Union_5239A0(TClipSpan* a, TClipSpan* b)
{
    Begin_523060();
    if (height_50 != a->height_50 || height_50 != b->height_50)
        return;
    if (width_54 != a->width_54 || width_54 != b->width_54)
        return;
    for (int i = 0; i < height_50; i++)
    {
        T5230F0Span* s1 = a->row_heads_3c[i];
        T5230F0Span* s2 = b->row_heads_3c[i];
        while (s1 || s2)
        {
            if (s1)
            {
                ClipSpan_5230F0(s1->x0_8 & ~3, s1->x1_c | 3, i);
                s1 = s1->next_0;
            }
            if (s2)
            {
                ClipSpan_5230F0(s2->x0_8 & ~3, s2->x1_c | 3, i);
                s2 = s2->next_0;
            }
        }
    }
}
