// this_cod_native.hpp: C bodies of the THIS_COD assembly drawing routines (0x6197C0..0x61B740) for native
// builds. The original unrolls every run length and alignment; this draws the same pixels one at a time.
// Checked against the original machine code by Scripts/blit_test.py.
//
// A sprite row is a list of commands (low nibble of the first byte):
//   0/4/8/c  copy n pixels (n = b >> 2)            2  the same, n = (b & f0) << 4 | next byte
//   1/5/9/d  skip n                                3  the same, long form
//   6  copy n in the player's colours              7  fill n with one colour
//   a  fill n with one player colour               b  shade n pixels already there (shadow)
//   e  extended (high nibble): 1 the next command is not drawn, 2/3 change the player colour, 4/5 one or n
//      pixels of the first outline colour, 6/7 of the second
//   f  end of row
// n of 6/7/a/b is b >> 4, or the next byte when that is 0. Clipping: every screen row has a list of visible
// spans. A mirrored sprite is drawn right to left.
//
// Known difference: at the ends of a run the unrolled loops often take the stipple byte of the column two
// further on. Stipples that repeat every two columns (the default and the tint of draw flag 8) come out
// the same; the four-column one of draw flag 4 can differ in a few edge pixels. And a mirrored player-colour run of 7 that
// starts at column & 3 == 3 repeats pixel 4 as pixel 6 there (0x614784 shifts the wrong register).
#include "ptrint.h"

extern PTRINT g_774000;                  // row table: address of x = 0 of each screen row
extern PTRINT g_774004;                  // first visible span of each row
extern PTRINT g_774008;                  // last visible span of each row
extern PTRINT g_77401C;                  // shade table
extern int g_774040;                     // player colour now, four times
extern int g_774060, g_774064, g_774068, g_77406c;   // stipple: bits kept, per screen row & 3
extern int g_774070, g_774074, g_774078, g_77407c;   // stipple: bits added
extern PTRINT g_774080, g_774084;           // first and last screen row to draw
extern PTRINT g_774088, g_77408c;           // first and last screen column

struct BlitSpan { BlitSpan* next; BlitSpan* prev; int left, right; };
struct BlitMask { int width_00, height_04, count_08; int (**rows_0c)[2]; };   // TShape::Cache_51F360

static unsigned g_player_58, g_player2_5c, g_outline_94, g_outline2_98;
static int g_outline_on_9c;
static const BlitMask* g_mask_a0;
static int g_mask_x_a4, g_mask_y_a8;

static unsigned Four(int c)
{
    return (c & 0xff) * 0x01010101u;
}

struct Blit {
    const unsigned char* p;              // next command byte
    unsigned char* row;                  // x = 0 of the screen row
    int x, dir;                          // next column; 1, or -1 when mirrored
    const BlitSpan* span;
    unsigned keep, add, player;          // of this row
    unsigned colour;                     // player colour the pixels of command 6 get
    int stipple;

    int Count(int b)
    {
        int n = b >> 4;
        return n ? n : *p++;
    }
    int Long(int b)
    {
        return (b & 0xf0) << 4 | *p++;
    }
    static unsigned char Lane(unsigned v, const unsigned char* at)
    {
        return (unsigned char)(v >> (((PTRINT)at & 3) * 8));
    }
    // One run of n pixels, span by span as the original does it. `span` only moves on when a run is cut at the
    // right end of a span, so a run can be drawn twice in one span: seen in shadows, which get darker there.
    // false: no visible span is left, the row is done.
    enum Op { kCopy, kPlayer, kFill, kShade };
    bool Run(Op op, int n, const unsigned char* src, unsigned value)
    {
        int from = x, last = x + dir * (n - 1);
        x += dir * n;
        for (;;) {
            const BlitSpan* s = span;
            while (s && (dir > 0 ? from > s->right : from < s->left))
                s = dir > 0 ? s->next : s->prev;
            if (!s)
                return false;
            if (dir > 0 ? last < s->left : last > s->right)
                return true;
            int near = dir > 0 ? s->left : s->right, far = dir > 0 ? s->right : s->left;
            int a = (near - from) * dir > 0 ? near : from;
            bool cut = (last - far) * dir > 0;
            Pixels(op, a, cut ? far : last, src ? src + (a - from) * dir : 0, value);
            if (!cut)
                return true;
            span = dir > 0 ? span->next : span->prev;
            if (!span)
                return false;
        }
    }
    void Pixels(Op op, int a, int last, const unsigned char* src, unsigned value)
    {
        const unsigned char* table = (const unsigned char*)g_77401C;
        unsigned char* d = row + a;
        for (int n = (last - a) * dir + 1; n > 0; n--, d += dir) {
            unsigned char v;
            switch (op) {
            case kCopy:
                v = *src++;
                *d = stipple ? (v & Lane(keep, d)) | Lane(add, d) : v;
                break;
            case kPlayer:
                v = *src++;
                *d = stipple ? (v & Lane(keep, d)) | Lane(player, d) : v | (unsigned char)colour;
                break;
            case kFill:
                *d = Lane(value, d);
                break;
            case kShade:
                v = table[*d];
                if (stipple)             // the mirrored loops apply the two in the other order
                    v = dir > 0 ? (v | Lane(add, d)) & Lane(keep, d) : (v & Lane(keep, d)) | Lane(add, d);
                *d = v;
                break;
            }
        }
    }
    // 0x61B100: step over one command; its width in pixels
    int Skip()
    {
        int b = *p++, n;
        switch (b & 0xf) {
        case 0: case 4: case 8: case 0xc: p += b >> 2; return b >> 2;
        case 1: case 5: case 9: case 0xd: return b >> 2;
        case 2: n = Long(b); p += n; return n;
        case 3: return Long(b);
        case 6: n = Count(b); p += n; return n;
        case 7: case 0xa: n = Count(b); p++; return n;
        case 0xb: return Count(b);
        case 0xe:
            switch (b >> 4) {
            case 4: case 6: return 1;
            case 5: case 7: return *p++;
            case 8: n = *p++; p += n; return 2 * n - 1;
            }
        }
        return 0;
    }
    void Row()
    {
        for (;;) {
            int b = *p++, n;
            switch (b & 0xf) {
            case 0: case 4: case 8: case 0xc: n = b >> 2; if (!Run(kCopy, n, p, 0)) return; p += n; break;
            case 1: case 5: case 9: case 0xd: x += dir * (b >> 2); break;
            case 2: n = Long(b); if (!Run(kCopy, n, p, 0)) return; p += n; break;
            case 3: x += dir * Long(b); break;
            case 6: n = Count(b); if (!Run(kPlayer, n, p, 0)) return; p += n; break;
            case 7: n = Count(b); if (!Run(kFill, n, 0, (Four(*p++) & keep) | add)) return; break;
            case 0xa: n = Count(b); if (!Run(kFill, n, 0, (Four(*p++) & keep) | player)) return; break;
            case 0xb: if (!Run(kShade, Count(b), 0, 0)) return; break;
            case 0xf: return;
            case 0xe:
                switch (b >> 4) {
                case 1: if (dir > 0) x += Skip(); break;    // the mirrored loops ignore it
                case 2: g_774040 = colour = g_player_58; player = colour & keep; break;
                case 3: g_774040 = colour = g_player2_5c; player = colour & keep; break;
                case 4: if (!Outline(1, 1, g_outline_94)) return; break;
                case 5: n = *p++; if (!Outline(1, n, g_outline_94)) return; break;
                case 6: if (!Outline(2, 1, g_outline2_98)) return; break;
                case 7: n = *p++; if (!Outline(2, n, g_outline2_98)) return; break;
                }
            }
        }
    }
    bool Outline(int which, int n, unsigned value)
    {
        if (g_outline_on_9c & which)
            return Run(kFill, n, 0, (value & keep) | add);
        x += dir * n;
        return true;
    }
};

// 0x6197C0: the eight stipple words, in the order they are kept
void Asm_6197C0(int* a)
{
    g_774060 = a[0]; g_774064 = a[1]; g_774068 = a[2]; g_77406c = a[3];
    g_774070 = a[4]; g_774074 = a[5]; g_774078 = a[6]; g_77407c = a[7];
}

// 0x619860: the player colour
void Asm_619860(int colour)
{
    g_774040 = g_player_58 = g_player2_5c = Four(colour);
}

// 0x6198A0: the two player colours commands 2e and 3e choose from
void Asm_6198A0(int a, int b)
{
    g_player_58 = Four(a);
    g_player2_5c = Four(b);
}

// 0x619940: the two outline colours
void Asm_619940(int a, int b)
{
    g_outline_94 = Four(a);
    g_outline2_98 = Four(b);
}

// 0x619980: which outlines are drawn
void Asm_619980(int a, int b)
{
    g_outline_on_9c = (a ? 1 : 0) | (b ? 2 : 0);
}

// 0x619A00: a horizontal line from x0 to x1, both included
void Asm_619A00(PTRINT x0, PTRINT x1, int y, int colour)
{
    if (y < g_774080 || y > g_774084)
        return;
    if (x0 > x1) {
        PTRINT t = x0;
        x0 = x1;
        x1 = t;
    }
    if (x0 < g_774088)
        x0 = g_774088;
    if (x1 > g_77408c)
        x1 = g_77408c;
    unsigned char* row = ((unsigned char**)g_774000)[y];
    for (const BlitSpan* s = ((BlitSpan**)g_774004)[y]; s; s = s->next)
        for (PTRINT x = x0 > s->left ? x0 : s->left; x <= x1 && x <= s->right; x++)
            row[x] = (unsigned char)colour;
}

// the screen row of sprite row i, or -1 above the clip top. A sprite that starts above it continues at screen
// row 0, not at the clip top: every caller's top is 0.
static PTRINT Row0(PTRINT y, int i)
{
    if (y + i < g_774080)
        return -1;
    return y < g_774080 ? y + i - g_774080 : y + i;
}

// 0x619BC0: a sprite frame. outline: per row the empty columns left and right (8000: empty row).
// flags: 1 stippled, 2 mirrored
void Asm_619BC0(void* data, int x, PTRINT y, int w, int h, int cmds, int outline, int flags)
{
    const unsigned char* base = (const unsigned char*)data;
    const int* start = (const int*)(base + cmds);
    const unsigned short (*edge)[2] = (const unsigned short (*)[2])(base + outline);
    int mirror = (flags & 2) != 0;
    if (x > g_77408c || x + w - 1 < g_774088)
        return;
    Blit b;
    b.dir = mirror ? -1 : 1;
    b.stipple = flags & 1;
    b.keep = 0xffffffff;
    b.add = 0;
    b.player = g_774040;
    for (int i = 0; i < h; i++) {
        PTRINT sy = Row0(y, i);
        if (sy < 0)
            continue;
        if (y + i > g_774084)
            break;
        b.span = ((BlitSpan**)(mirror ? g_774008 : g_774004))[sy];
        if (!b.span)
            continue;
        g_774040 = b.colour = g_player_58;
        if (b.stipple) {
            PTRINT k = sy & 3;
            b.keep = k == 0 ? g_774060 : k == 1 ? g_774064 : k == 2 ? g_774068 : g_77406c;
            b.add = k == 0 ? g_774070 : k == 1 ? g_774074 : k == 2 ? g_774078 : g_77407c;
            b.player = (b.colour & b.keep) | b.add;
        }
        if (edge[i][mirror] & 0x8000)
            continue;
        b.x = mirror ? x + w - 1 - edge[i][0] : x + edge[i][0];
        b.row = ((unsigned char**)g_774000)[sy];
        b.p = base + start[i];
        while (b.span && (mirror ? b.x < b.span->left : b.x > b.span->right))
            b.span = mirror ? b.span->prev : b.span->next;
        if (b.span)
            b.Row();
    }
}

// 0x61B1A0: the sprite whose shape 0x61B1E0 draws inside of, and where it stands
void Asm_61B1A0(void* mask, int x, int y)
{
    g_mask_a0 = (const BlitMask*)mask;
    g_mask_x_a4 = x;
    g_mask_y_a8 = y;
}

// 0x61B1E0: only the outline of a sprite, where the sprite of 0x61B1A0 covers it
void Asm_61B1E0(void* data, int x, int y, int w, int h, int cmds, int outline, int flags)
{
    const unsigned char* base = (const unsigned char*)data;
    const int* start = (const int*)(base + cmds);
    const unsigned short (*edge)[2] = (const unsigned short (*)[2])(base + outline);
    int mirror = (flags & 2) != 0;
    if (x > g_77408c || x + w - 1 < g_774088)
        return;
    if (y > g_mask_y_a8 + g_mask_a0->height_04 - 1 || y + h - 1 < g_mask_y_a8)
        return;
    Blit b;
    b.dir = mirror ? -1 : 1;
    for (int i = 0; i < h; i++) {
        PTRINT sy = Row0(y, i);
        if (sy < 0 || sy < g_mask_y_a8)
            continue;
        if (y + i > g_774084 || sy > g_mask_y_a8 + g_mask_a0->height_04 - 1)
            break;
        if (edge[i][mirror] & 0x8000)
            continue;
        const int (*spans)[2] = g_mask_a0->rows_0c[sy - g_mask_y_a8];
        b.x = mirror ? x + w - 1 - edge[i][0] : x + edge[i][0];
        b.row = ((unsigned char**)g_774000)[sy];
        b.p = base + start[i];
        for (;;) {
            int c = *b.p;
            int n, second = (c >> 4) & 2;
            if ((c & 0xf) == 0xf)
                break;
            if (c == 0x1e) {             // the mirrored loop does not honour this one
                b.p++;
                if (!mirror)
                    b.x += b.Skip();
                continue;
            }
            if ((c & 0xf) != 0xe || (c >> 4) < 4 || (c >> 4) > 7) {
                b.x += b.dir * b.Skip();
                continue;
            }
            b.p++;
            n = (c >> 4) & 1 ? *b.p++ : 1;
            for (; n > 0; n--, b.x += b.dir) {
                if (b.x < g_774088 || b.x > g_77408c)
                    continue;
                for (const int (*s)[2] = spans + 1; (*s)[0] >= 0; s++)
                    if (b.x >= (*s)[0] + g_mask_x_a4 && b.x <= (*s)[1] + g_mask_x_a4) {
                        b.row[b.x] = (unsigned char)(second ? g_outline2_98 : g_outline_94);
                        break;
                    }
            }
        }
    }
}
