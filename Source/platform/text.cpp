// The GDI part the game uses to put text and lines on its 8-bit surfaces: device contexts, fonts,
// pens, clip rectangles, TextOut and DrawText. Fonts are rasterised by FreeType, one bit per pixel
// with full hinting as Windows did in 256 colours, and heights come from the font's OS/2 table the
// way GDI computes them, because the panels lay themselves out from these measurements.
//
// Handles are small ints, as the game keeps them in int fields. The screen's DC (1) draws nothing.
#include <ft2build.h>
#include FT_FREETYPE_H
#include FT_TRUETYPE_TABLES_H
#include FT_OUTLINE_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <map>
#include <string>
#include <vector>
#include "platform/window.h"

struct LogFont {
    int height, width, escapement, orientation, weight;
    unsigned char italic, underline, strike, charset, out, clip, quality, pitch;
    char face[32];
};
struct TextMetric {
    int height, ascent, descent, int_leading, ext_leading, ave_width, max_width, weight, overhang, asp_x, asp_y;
    unsigned char first, last, def, brk, italic, underlined, struck, pitch, charset;
};
struct Glyph { int advance, left, top, w, h; std::vector<unsigned char> bits; };   // a byte per pixel
struct Font {
    LogFont lf;
    FT_Face face;
    int em, ascent, descent, ext_leading, ave_width, max_width;
    bool embolden, slant;
    std::map<unsigned, Glyph> glyphs;
};
enum Kind { NONE, FONT, PEN, BRUSH, REGION };
struct Object { Kind kind; Font* font; unsigned colour; int l, t, r, b; };
struct Dc {
    PlatformBits s;
    bool open, clipped;
    int font, pen, brush, x, y, align, bk_mode, l, t, r, b;
    unsigned colour, bk_colour;
};

enum { FIRST_OBJECT = 0x6000, FIRST_STOCK = 0x5f00, FIRST_DC = 0x100 };
static std::vector<Object> g_objects;
static std::vector<Dc> g_dcs;
static FT_Library g_ft;

static Object* Get(int h)
{
    static Object stock[32];
    static bool ready;
    if (!ready) {
        static const unsigned grey[5] = { 0xffffff, 0xc0c0c0, 0x808080, 0x404040, 0 };
        for (int i = 0; i < 5; i++) {
            stock[i].kind = BRUSH;
            stock[i].colour = grey[i];
        }
        stock[6].kind = stock[7].kind = PEN;   // WHITE_PEN, BLACK_PEN
        stock[6].colour = 0xffffff;
        ready = true;
    }
    if (h >= FIRST_STOCK && h < FIRST_STOCK + 32)
        return stock[h - FIRST_STOCK].kind ? &stock[h - FIRST_STOCK] : 0;
    unsigned i = h - FIRST_OBJECT;
    return i < g_objects.size() && g_objects[i].kind ? &g_objects[i] : 0;
}
static int Add(const Object& o)
{
    for (unsigned i = 0; i < g_objects.size(); i++)
        if (!g_objects[i].kind) {
            g_objects[i] = o;
            return FIRST_OBJECT + i;
        }
    g_objects.push_back(o);
    return FIRST_OBJECT + (int)g_objects.size() - 1;
}
static Dc* Find(int h)
{
    unsigned i = h - FIRST_DC;
    return i < g_dcs.size() && g_dcs[i].open ? &g_dcs[i] : 0;
}

// ---- device contexts: a surface's GetDC starts with the defaults each time
int PlatformOpenDC(const PlatformBits& s)
{
    Dc d;
    memset(&d, 0, sizeof d);
    d.s = s;
    d.open = true;
    d.pen = FIRST_STOCK + 7;
    d.brush = FIRST_STOCK;
    d.bk_mode = 2;
    d.bk_colour = 0xffffff;
    d.r = s.w;
    d.b = s.h;
    for (unsigned i = 0; i < g_dcs.size(); i++)
        if (!g_dcs[i].open) {
            g_dcs[i] = d;
            return FIRST_DC + i;
        }
    g_dcs.push_back(d);
    return FIRST_DC + (int)g_dcs.size() - 1;
}
void PlatformCloseDC(int h) { if (Dc* d = Find(h)) d->open = false; }

// A COLORREF to the palette entry GDI would pick: an index, or the nearest colour.
static unsigned char Index(unsigned c)
{
    if ((c >> 24) == 1)
        return (unsigned char)c;
    const unsigned char* p = PlatformPalette();
    int best = 0, diff = 1 << 30;
    for (int i = 0; i < 256 && diff; i++) {
        int r = p[i * 4] - (int)(c & 0xff), g = p[i * 4 + 1] - (int)(c >> 8 & 0xff), b = p[i * 4 + 2] - (int)(c >> 16 & 0xff);
        int d = r * r + g * g + b * b;
        if (d < diff) {
            diff = d;
            best = i;
        }
    }
    return (unsigned char)best;
}
static void Fill(Dc* d, int l, int t, int r, int b, unsigned char c)
{
    if (l < d->l) l = d->l;
    if (t < d->t) t = d->t;
    if (r > d->r) r = d->r;
    if (b > d->b) b = d->b;
    for (int y = t; y < b && l < r; y++)
        memset(d->s.bits + y * d->s.pitch + l, c, r - l);
}

// ---- fonts
// The face's file, by the names Windows, macOS and the Liberation set (metric-compatible with
// Arial, Times New Roman and Courier New) use. AOE_FONTS names a directory to look in first.
static FT_Face Open(const char* face, bool bold, bool italic, bool* got_bold, bool* got_italic)
{
    static const char* const dirs[] = { "", "fonts", "/System/Library/Fonts/Supplemental", "/Library/Fonts", "/System/Library/Fonts",
        "C:/Windows/Fonts", "/usr/share/fonts/truetype/msttcorefonts", "/usr/share/fonts/truetype/liberation",
        "/usr/share/fonts/truetype/liberation2", "/usr/share/fonts/liberation", "/usr/share/fonts/liberation-sans",
        "/usr/share/fonts/liberation-serif", "/usr/share/fonts/TTF" };
    static const char* const alias[][3] = {   // face, Windows file, substitute
        { "Arial", "arial", "LiberationSans" }, { "MS Sans Serif", "micross", "LiberationSans" }, { "Helvetica", "arial", "LiberationSans" },
        { "Times New Roman", "times", "LiberationSerif" }, { "Georgia", "georgia", "LiberationSerif" },
        { "Courier New", "cour", "LiberationMono" }, { "Comic Sans MS", "comic", "LiberationSans" }, { "Verdana", "verdana", "LiberationSans" } };
    static const char* const full[4] = { "", " Bold", " Italic", " Bold Italic" };
    static const char* const brief[4] = { "", "bd", "i", "bi" };
    static const char* const dash[4] = { "-Regular", "-Bold", "-Italic", "-BoldItalic" };
    const char* env = getenv("AOE_FONTS");
    int want = (bold ? 1 : 0) | (italic ? 2 : 0);
    const char* names[3] = { face, "Arial", 0 };
    for (int n = 0; names[n]; n++)
        for (int pass = 0; pass < 2; pass++) {   // the style asked for, else the plain face made bold or slanted
            int style = pass ? 0 : want;
            std::vector<std::string> files;
            files.push_back(std::string(names[n]) + full[style]);
            for (unsigned a = 0; a < sizeof alias / sizeof *alias; a++)
                if (!SDL_strcasecmp(alias[a][0], names[n])) {
                    files.push_back(std::string(alias[a][0]) + full[style]);
                    files.push_back(std::string(alias[a][1]) + brief[style]);
                    files.push_back(std::string(alias[a][2]) + dash[style]);
                }
            for (unsigned f = 0; f < files.size(); f++)
                for (unsigned d = 0; d < sizeof dirs / sizeof *dirs; d++) {
                    const char* dir = d ? dirs[d] : env;
                    FT_Face out;
                    if (dir && !FT_New_Face(g_ft, (std::string(dir) + "/" + files[f] + ".ttf").c_str(), 0, &out)) {
                        *got_bold = (style & 1) != 0;
                        *got_italic = (style & 2) != 0;
                        return out;
                    }
                }
        }
    return 0;
}
static int Scale(const Font* f, int units) { return (int)((long long)units * f->em * 2 + f->face->units_per_EM) / (2 * f->face->units_per_EM); }

extern "C" int CreateFontIndirectA(const LogFont* lf)
{
    if (!g_ft && FT_Init_FreeType(&g_ft))
        return 0;
    Font* f = new Font;
    f->lf = *lf;
    bool bold = false, italic = false;
    f->face = Open(lf->face, lf->weight >= 600, lf->italic != 0, &bold, &italic);
    if (getenv("AOE_TEXT"))
        fprintf(stderr, "font: %s %d weight %d%s -> %s %s\n", lf->face, lf->height, lf->weight, lf->italic ? " italic" : "",
                f->face ? f->face->family_name : "none", f->face ? f->face->style_name : "");
    if (!f->face) {
        fprintf(stderr, "no font file for \"%s\" and no Arial or Liberation Sans: set AOE_FONTS to a folder with one\n", lf->face);
        delete f;
        return 0;
    }
    f->embolden = lf->weight >= 600 && !bold;
    f->slant = lf->italic && !italic;
    const TT_OS2* os2 = (const TT_OS2*)FT_Get_Sfnt_Table(f->face, FT_SFNT_OS2);
    int asc = f->face->ascender, desc = -f->face->descender, gap = f->face->height - asc - desc, ave = f->face->max_advance_width / 2;
    if (os2) {   // GDI's rule: the Windows ascent and descent, and of the line gap what they do not cover
        gap -= os2->usWinAscent + os2->usWinDescent - asc - desc;
        asc = os2->usWinAscent;
        desc = os2->usWinDescent;
        ave = os2->xAvgCharWidth;
    }
    int units = f->face->units_per_EM;
    // a negative height is the em square; a positive one the whole cell
    f->em = lf->height < 0 ? -lf->height : lf->height ? (lf->height * units + (asc + desc) / 2) / (asc + desc) : 12;
    if (f->em < 1)
        f->em = 1;
    FT_Set_Pixel_Sizes(f->face, 0, f->em);
    f->ascent = Scale(f, asc);
    f->descent = Scale(f, desc);
    f->ext_leading = gap > 0 ? Scale(f, gap) : 0;
    f->ave_width = Scale(f, ave);
    f->max_width = Scale(f, f->face->max_advance_width);
    Object o = { FONT, f };
    return Add(o);
}

static unsigned Unicode(unsigned char c)   // code page 1252
{
    static const unsigned short hi[32] = { 0x20ac, 0x81, 0x201a, 0x192, 0x201e, 0x2026, 0x2020, 0x2021, 0x2c6, 0x2030, 0x160, 0x2039, 0x152,
        0x8d, 0x17d, 0x8f, 0x90, 0x2018, 0x2019, 0x201c, 0x201d, 0x2022, 0x2013, 0x2014, 0x2dc, 0x2122, 0x161, 0x203a, 0x153, 0x9d, 0x17e, 0x178 };
    return c >= 0x80 && c < 0xa0 ? hi[c - 0x80] : c;
}
static const Glyph& GetGlyph(Font* f, unsigned char c)
{
    std::map<unsigned, Glyph>::iterator it = f->glyphs.find(c);
    if (it != f->glyphs.end())
        return it->second;
    Glyph& g = f->glyphs[c];
    g.advance = g.left = g.top = g.w = g.h = 0;
    if (FT_Load_Char(f->face, Unicode(c), FT_LOAD_TARGET_MONO))
        return g;
    FT_GlyphSlot s = f->face->glyph;
    g.advance = (int)(s->advance.x + 32) >> 6;
    if (f->slant) {
        FT_Matrix m = { 0x10000, 0x5700, 0, 0x10000 };
        FT_Outline_Transform(&s->outline, &m);
    }
    if (FT_Render_Glyph(s, FT_RENDER_MODE_MONO))
        return g;
    int bold = f->embolden ? 1 : 0;   // GDI prints an emboldened glyph twice, a pixel apart
    g.advance += bold;
    g.left = s->bitmap_left;
    g.top = s->bitmap_top;
    g.w = s->bitmap.width + bold;
    g.h = s->bitmap.rows;
    g.bits.assign(g.w * g.h, 0);
    for (int y = 0; y < g.h; y++)
        for (int x = 0; x < (int)s->bitmap.width; x++)
            if (s->bitmap.buffer[y * s->bitmap.pitch + (x >> 3)] & 0x80 >> (x & 7))
                g.bits[y * g.w + x] = g.bits[y * g.w + x + bold] = 1;
    return g;
}
static Font* Current(const Dc* d)
{
    if (Object* o = Get(d->font))
        return o->font;
    static int fallback;   // the DC's own SYSTEM_FONT
    if (!fallback) {
        LogFont lf;
        memset(&lf, 0, sizeof lf);
        lf.height = 16;
        lf.weight = 700;
        strcpy(lf.face, "Arial");
        fallback = CreateFontIndirectA(&lf);
    }
    Object* o = Get(fallback);
    return o ? o->font : 0;
}
static int Width(Font* f, const char* s, int n)
{
    int w = 0;
    for (int i = 0; i < n; i++)
        w += GetGlyph(f, s[i]).advance;
    return w;
}
// One run with its top left corner at (x, y).
static void Run(Dc* d, Font* f, int x, int y, const char* s, int n)
{
    int w = Width(f, s, n);
    if (d->bk_mode == 2)
        Fill(d, x, y, x + w, y + f->ascent + f->descent, Index(d->bk_colour));
    unsigned char c = Index(d->colour);
    int x0 = x;
    for (int i = 0; i < n; i++) {
        const Glyph& g = GetGlyph(f, s[i]);
        for (int gy = 0; gy < g.h; gy++) {
            int py = y + f->ascent - g.top + gy;
            if (py < d->t || py >= d->b)
                continue;
            unsigned char* row = d->s.bits + py * d->s.pitch;
            for (int gx = 0; gx < g.w; gx++) {
                int px = x + g.left + gx;
                if (g.bits[gy * g.w + gx] && px >= d->l && px < d->r)
                    row[px] = c;
            }
        }
        x += g.advance;
    }
    int line = f->em / 14 + 1;
    if (f->lf.underline)
        Fill(d, x0, y + f->ascent + 1, x, y + f->ascent + 1 + line, c);
    if (f->lf.strike)
        Fill(d, x0, y + f->ascent - f->em * 26 / 100, x, y + f->ascent - f->em * 26 / 100 + line, c);
}

extern "C" int GetTextMetricsA(int dc, TextMetric* m)
{
    Dc* d = Find(dc);
    Font* f = d ? Current(d) : 0;
    memset(m, 0, 0x38);
    if (!f)
        return 0;
    m->height = f->ascent + f->descent;
    m->ascent = f->ascent;
    m->descent = f->descent;
    m->int_leading = m->height - f->em;
    m->ext_leading = f->ext_leading;
    m->ave_width = f->ave_width;
    m->max_width = f->max_width;
    m->weight = f->lf.weight;
    m->overhang = f->embolden ? 1 : 0;
    m->asp_x = m->asp_y = 96;
    m->first = 0x1e;
    m->last = 0xff;
    m->def = 0x1f;
    m->brk = 0x20;
    m->italic = f->lf.italic;
    m->underlined = f->lf.underline;
    m->struck = f->lf.strike;
    m->pitch = 0x27;
    m->charset = f->lf.charset;
    return 1;
}
extern "C" int GetTextExtentPoint32A(int dc, const char* s, int n, int* size)
{
    Dc* d = Find(dc);
    Font* f = d ? Current(d) : 0;
    size[0] = f ? Width(f, s, n) : 0;
    size[1] = f ? f->ascent + f->descent : 0;
    return f != 0;
}
extern "C" int TextOutA(int dc, int x, int y, const char* s, int n)
{
    Dc* d = Find(dc);
    Font* f = d ? Current(d) : 0;
    if (!f)
        return 0;
    if (d->align & 1) {   // TA_UPDATECP
        x = d->x;
        y = d->y;
    }
    int w = Width(f, s, n);
    int left = (d->align & 6) == 6 ? x - w / 2 : d->align & 2 ? x - w : x;
    int top = (d->align & 24) == 24 ? y - f->ascent : d->align & 8 ? y - f->ascent - f->descent : y;
    Run(d, f, left, top, s, n);
    if (d->align & 1)
        d->x += w;
    return 1;
}
extern "C" int DrawTextA(int dc, const char* s, int n, int* rc, unsigned fmt)
{
    enum { CENTER = 1, RIGHT = 2, VCENTER = 4, BOTTOM = 8, WORDBREAK = 0x10, SINGLELINE = 0x20, NOCLIP = 0x100, CALCRECT = 0x400, NOPREFIX = 0x800 };
    Dc* d = Find(dc);
    Font* f = d && s ? Current(d) : 0;
    if (!f)
        return 0;
    if (n < 0)
        n = (int)strlen(s);
    std::string t;
    for (int i = 0; i < n; i++) {
        if (s[i] == '&' && !(fmt & NOPREFIX) && ++i >= n)   // the key underline is not drawn
            break;
        t += s[i];
    }
    int high = f->ascent + f->descent, room = rc[2] - rc[0], widest = 0;
    std::vector<std::pair<int, int> > lines;
    for (int at = 0, len = (int)t.size(); at < len || lines.empty();) {
        int end = at, next = len;
        if (fmt & SINGLELINE)
            end = len;
        else {
            while (end < len && t[end] != '\r' && t[end] != '\n')
                end++;
            next = end;
            if (next < len)
                next += t[next] == '\r' && next + 1 < len && t[next + 1] == '\n' ? 2 : 1;
            if ((fmt & WORDBREAK) && Width(f, t.data() + at, end - at) > room) {
                int fit = at, x = 0;
                for (int i = at; i < end; i++) {
                    if (t[i] == ' ')
                        fit = i;
                    x += GetGlyph(f, t[i]).advance;
                    if (x > room && fit > at)
                        break;
                }
                if (fit > at) {
                    end = fit;
                    next = fit + 1;
                }
            }
        }
        lines.push_back(std::make_pair(at, end - at));
        int w = Width(f, t.data() + at, end - at);
        if (w > widest)
            widest = w;
        at = next;
        if (fmt & SINGLELINE)
            break;
    }
    int total = high * (int)lines.size();
    if (fmt & CALCRECT) {
        rc[2] = rc[0] + widest;
        rc[3] = rc[1] + total;
        return total;
    }
    Dc saved = *d;
    if (!(fmt & NOCLIP)) {
        if (rc[0] > d->l) d->l = rc[0];
        if (rc[1] > d->t) d->t = rc[1];
        if (rc[2] < d->r) d->r = rc[2];
        if (rc[3] < d->b) d->b = rc[3];
    }
    int y = rc[1];
    if (fmt & SINGLELINE)
        y = fmt & VCENTER ? rc[1] + (rc[3] - rc[1] - high) / 2 : fmt & BOTTOM ? rc[3] - high : y;
    for (unsigned i = 0; i < lines.size(); i++, y += high) {
        const char* p = t.data() + lines[i].first;
        int w = Width(f, p, lines[i].second);
        Run(d, f, fmt & CENTER ? rc[0] + (room - w) / 2 : fmt & RIGHT ? rc[2] - w : rc[0], y, p, lines[i].second);
    }
    *d = saved;
    return total;
}

extern "C" int DrawTextExA(int dc, const char* s, int n, int* rc, unsigned fmt, void*) { return DrawTextA(dc, s, n, rc, fmt); }
extern "C" unsigned GetNearestPaletteIndex(int, unsigned c) { return Index(c); }

// ---- state
extern "C" int SelectObject(int dc, int h)
{
    Dc* d = Find(dc);
    Object* o = Get(h);
    if (!d || (!o && h))
        return 0;
    if (!o) {   // selecting back the font a fresh DC had, which is 0 here
        int old = d->font;
        d->font = 0;
        return old;
    }
    int* slot = o->kind == FONT ? &d->font : o->kind == PEN ? &d->pen : &d->brush, old = *slot;
    *slot = h;
    return old;
}
extern "C" int GetStockObject(int i) { return FIRST_STOCK + i; }
extern "C" int CreatePen(int, int, unsigned colour)
{
    Object o = { PEN, 0, colour };
    return Add(o);
}
extern "C" int CreateRectRgn(int l, int t, int r, int b)
{
    Object o = { REGION, 0, 0, l, t, r, b };
    return Add(o);
}
bool PlatformDeleteObject(int h)
{
    unsigned i = h - FIRST_OBJECT;
    if (i >= g_objects.size() || !g_objects[i].kind)
        return false;
    if (Font* f = g_objects[i].font) {
        FT_Done_Face(f->face);
        delete f;
    }
    g_objects[i].kind = NONE;
    g_objects[i].font = 0;
    return true;
}
extern "C" int SelectClipRgn(int dc, int rgn)
{
    Dc* d = Find(dc);
    if (!d)
        return 0;
    d->l = d->t = 0;
    d->r = d->s.w;
    d->b = d->s.h;
    if (Object* o = Get(rgn)) {
        if (o->l > d->l) d->l = o->l;
        if (o->t > d->t) d->t = o->t;
        if (o->r < d->r) d->r = o->r;
        if (o->b < d->b) d->b = o->b;
    }
    return d->l < d->r && d->t < d->b ? 2 : 1;   // SIMPLEREGION, NULLREGION
}
template <class T> static T Swap(T* slot, T v) { T old = *slot; *slot = v; return old; }
extern "C" unsigned SetTextColor(int dc, unsigned c) { Dc* d = Find(dc); return d ? Swap(&d->colour, c) : 0; }
extern "C" unsigned SetBkColor(int dc, unsigned c) { Dc* d = Find(dc); return d ? Swap(&d->bk_colour, c) : 0; }
extern "C" int SetBkMode(int dc, int m) { Dc* d = Find(dc); return d ? Swap(&d->bk_mode, m) : 0; }
extern "C" int SetTextAlign(int dc, int a) { Dc* d = Find(dc); return d ? Swap(&d->align, a) : 0; }

// ---- lines and fills
extern "C" int MoveToEx(int dc, int x, int y, int* old)
{
    Dc* d = Find(dc);
    if (!d)
        return 0;
    if (old) {
        old[0] = d->x;
        old[1] = d->y;
    }
    d->x = x;
    d->y = y;
    return 1;
}
extern "C" int LineTo(int dc, int x, int y)   // up to, not including, the end point
{
    Dc* d = Find(dc);
    Object* pen = d ? Get(d->pen) : 0;
    if (!pen)
        return 0;
    unsigned char c = Index(pen->colour);
    int dx = abs(x - d->x), dy = -abs(y - d->y), sx = d->x < x ? 1 : -1, sy = d->y < y ? 1 : -1, e = dx + dy;
    while (d->x != x || d->y != y) {
        Fill(d, d->x, d->y, d->x + 1, d->y + 1, c);
        int e2 = 2 * e;
        if (e2 >= dy) { e += dy; d->x += sx; }
        if (e2 <= dx) { e += dx; d->y += sy; }
    }
    return 1;
}
extern "C" int FillRect(int dc, const int* r, int brush)
{
    Dc* d = Find(dc);
    Object* o = Get(brush);
    if (!d || !o)
        return 0;
    Fill(d, r[0], r[1], r[2], r[3], Index(o->colour));
    return 1;
}
