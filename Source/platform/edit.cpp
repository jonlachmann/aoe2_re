// The Windows "edit" control: the only child window class the game uses (ui/pnl_edit.cpp puts one
// in each text box, subclasses it and gives its colours through WM_CTLCOLOREDIT).
//
// On Windows the control paints itself over the game's picture. Here the picture is one texture,
// so the boxes are drawn on a copy of each frame just before it is shown (PlatformDrawEdits).
// Text is Windows-1252, one byte a character, with \r\n line ends, as the game reads it.
#include <string.h>
#include <map>
#include <string>
#include <vector>
#include "platform/window.h"

extern "C" int GetTextExtentPoint32A(int dc, const char* s, int n, int* size);
extern "C" int TextOutA(int dc, int x, int y, const char* s, int n);
extern "C" int FillRect(int dc, const int* r, int brush);
extern "C" int SelectObject(int dc, int h);
extern "C" int GetStockObject(int i);
extern "C" int CreateRectRgn(int l, int t, int r, int b);
extern "C" int SelectClipRgn(int dc, int rgn);
extern "C" unsigned SetTextColor(int dc, unsigned c);
extern "C" unsigned SetBkColor(int dc, unsigned c);
extern "C" int SetBkMode(int dc, int m);
extern "C" void* SetFocus(int h);
extern "C" void* SetCapture(int h);
extern "C" void* GetCapture();
extern "C" int ReleaseCapture();
extern "C" int InvalidateRect(int h, const int*, int);
extern "C" int ValidateRect(int h, const int*);
extern "C" int SendMessageA(int h, unsigned m, long wp, long lp);
extern "C" short GetKeyState(int vk);

enum { ES_MULTILINE = 4, BLINK = 530 };
struct Edit {
    int parent, id, font, brush, caret, anchor, top, left;   // top: first line shown; left: pixels scrolled
    bool multi;
    unsigned colour, back;
    std::string text, undo;
};
struct Line { int at, len; };
static std::map<int, Edit> g_edits;
static Uint64 g_blink;     // the caret's blinking starts over at each key

static Edit* Get(int h)
{
    std::map<int, Edit>::iterator i = g_edits.find(h);
    return i == g_edits.end() ? 0 : &i->second;
}
static int Lo(const Edit& e) { return e.caret < e.anchor ? e.caret : e.anchor; }
static int Hi(const Edit& e) { return e.caret < e.anchor ? e.anchor : e.caret; }

// ---- measuring, on a device context with nothing behind it
static int Scratch()
{
    static unsigned char bit[4];
    static int dc;
    if (!dc) {
        PlatformBits b = { bit, 1, 1, 1 };
        dc = PlatformOpenDC(b);
    }
    return dc;
}
static int Measure(const Edit& e, int at, int n, int* high)
{
    int size[2];
    SelectObject(Scratch(), e.font);
    GetTextExtentPoint32A(Scratch(), e.text.data() + at, n, size);
    if (high)
        *high = size[1] > 0 ? size[1] : 1;
    return size[0];
}
static std::vector<Line> Lines(const Edit& e, int width)
{
    std::vector<Line> out;
    int len = (int)e.text.size();
    for (int at = 0;;) {
        int end = at;
        if (!e.multi)
            end = len;
        while (end < len && e.text[end] != '\r' && e.text[end] != '\n')
            end++;
        int next = end;
        if (next < len)
            next += e.text[next] == '\r' && next + 1 < len && e.text[next + 1] == '\n' ? 2 : 1;
        if (e.multi && Measure(e, at, end - at, 0) > width) {   // wrap after the last space that fits
            int fit = at + 1;
            while (fit < end && Measure(e, at, fit + 1 - at, 0) <= width)
                fit++;
            int cut = fit;
            while (cut > at && e.text[cut - 1] != ' ')
                cut--;
            end = next = cut > at ? cut : fit;
        }
        Line l = { at, end - at };
        out.push_back(l);
        if (next >= len && (next == end || !e.multi))
            return out;
        at = next;
    }
}
static int LineOf(const std::vector<Line>& lines, int pos)
{
    int i = (int)lines.size() - 1;
    while (i > 0 && lines[i].at > pos)
        i--;
    return i;
}
static int Nearest(const Edit& e, const Line& l, int x)   // the character boundary closest to x
{
    int before = 0;
    for (int i = 0; i < l.len; i++) {
        int after = Measure(e, l.at, i + 1, 0);
        if (x < (before + after) / 2)
            return l.at + i;
        before = after;
    }
    return l.at + l.len;
}
static int At(const Edit& e, const int* r, int x, int y)
{
    int high;
    Measure(e, 0, 0, &high);
    std::vector<Line> lines = Lines(e, r[2] - r[0]);
    int i = e.multi ? e.top + (y < 0 ? -1 : y / high) : 0;
    i = i < 0 ? 0 : i >= (int)lines.size() ? (int)lines.size() - 1 : i;
    return Nearest(e, lines[i], x + e.left);
}

// ---- changing
static void Moved(int h, Edit& e)
{
    int r[4], high;
    g_blink = SDL_GetTicks();
    InvalidateRect(h, 0, 1);
    if (!PlatformWindowRect(h, r))
        return;
    Measure(e, 0, 0, &high);
    if (e.multi) {
        int row = LineOf(Lines(e, r[2] - r[0]), e.caret), rows = (r[3] - r[1]) / high;
        rows = rows < 1 ? 1 : rows;
        e.top = row < e.top ? row : row >= e.top + rows ? row - rows + 1 : e.top;
    } else {
        int x = Measure(e, 0, e.caret, 0), room = r[2] - r[0] - 2;
        e.left = x < e.left ? x : x > e.left + room ? x - room : e.left;
    }
}
static void Changed(int h)
{
    Edit* e = Get(h);
    int parent = e->parent, id = e->id;
    Moved(h, *e);
    SendMessageA(parent, 0x111, id | 0x400 << 16, h);   // EN_UPDATE
    SendMessageA(parent, 0x111, id | 0x300 << 16, h);   // EN_CHANGE
}
static void Replace(int h, const std::string& s)
{
    Edit& e = *Get(h);
    int lo = Lo(e), hi = Hi(e);
    if (lo == hi && s.empty())
        return;
    e.undo = e.text;
    e.text.replace(lo, hi - lo, s);
    e.caret = e.anchor = lo + (int)s.size();
    Changed(h);
}
static int Step(const Edit& e, int pos, int by)   // \r\n counts as one
{
    int to = pos + by, len = (int)e.text.size();
    to = to < 0 ? 0 : to > len ? len : to;
    if (to > 0 && to < len && e.text[to - 1] == '\r' && e.text[to] == '\n')
        to += by;
    return to;
}
static void Copy(const Edit& e)
{
    std::string out;
    for (int i = Lo(e); i < Hi(e); i++) {
        unsigned char c = e.text[i];
        if (c < 0x80)
            out += (char)c;
        else {
            char utf8[8];
            out.append(utf8, SDL_UCS4ToUTF8(c == 0x80 ? 0x20ac : c, utf8) - utf8);
        }
    }
    if (!out.empty())
        SDL_SetClipboardText(out.c_str());
}
// the clipboard's text in Windows-1252; only its first line unless multi
static std::string ClipText(bool multi)
{
    char* clip = SDL_GetClipboardText();
    std::string in;
    const char* p = clip;
    while (Uint32 c = p ? SDL_StepUTF8(&p, 0) : 0) {
        if (c == '\r')
            continue;
        if (c == '\n') {
            if (!multi)
                break;
            in += "\r\n";
        } else if (c == 0x20ac)
            in += '\x80';
        else if (c < 0x100)
            in += (char)c;
    }
    SDL_free(clip);
    return in;
}
static void Paste(int h)
{
    std::string in = ClipText(Get(h)->multi);
    if (!in.empty())
        Replace(h, in);
}

// the clipboard as the game's own input panel reads it (format 1 = text)
extern "C" int IsClipboardFormatAvailable(unsigned format) { return format == 1 && SDL_HasClipboardText(); }
extern "C" int OpenClipboard(void*) { return 1; }
extern "C" int CloseClipboard() { return 1; }
extern "C" void* GetClipboardData(unsigned)
{
    static std::string text;   // stays valid until the next call; GlobalLock returns its argument
    text = ClipText(true);
    return (void*)text.c_str();
}

static void Key(int h, Edit& e, int vk)
{
    bool shift = GetKeyState(0x10) < 0, ctrl = GetKeyState(0x11) < 0;
    int r[4], to = e.caret, len = (int)e.text.size();
    if (!PlatformWindowRect(h, r))
        return;
    if (vk == 0x2e) {   // Delete
        if (e.caret == e.anchor)
            e.anchor = Step(e, e.caret, 1);
        Replace(h, "");
        return;
    }
    if (vk == 0x25)
        to = Lo(e) != Hi(e) && !shift ? Lo(e) : Step(e, to, -1);
    else if (vk == 0x27)
        to = Lo(e) != Hi(e) && !shift ? Hi(e) : Step(e, to, 1);
    else if ((vk == 0x24 || vk == 0x23) && (ctrl || !e.multi))
        to = vk == 0x24 ? 0 : len;
    else if (e.multi && (vk == 0x24 || vk == 0x23 || vk == 0x26 || vk == 0x28)) {
        std::vector<Line> lines = Lines(e, r[2] - r[0]);
        int i = LineOf(lines, to), j = i + (vk == 0x26 ? -1 : vk == 0x28 ? 1 : 0);
        if (vk == 0x24)
            to = lines[i].at;
        else if (vk == 0x23)
            to = lines[i].at + lines[i].len;
        else if (j >= 0 && j < (int)lines.size())
            to = Nearest(e, lines[j], Measure(e, lines[i].at, to - lines[i].at, 0));
    } else
        return;
    e.caret = to;
    if (!shift)
        e.anchor = to;
    Moved(h, e);
}

static void Char(int h, Edit& e, int c)
{
    switch (c) {
    case 1:   // Ctrl+A
        e.anchor = 0;
        e.caret = (int)e.text.size();
        Moved(h, e);
        break;
    case 3: Copy(e); break;
    case 24:
        Copy(e);
        Replace(h, "");
        break;
    case 22: SendMessageA(h, 0x302, 0, 0); break;   // through the game's window procedure
    case 26: SendMessageA(h, 0xc7, 0, 0); break;
    case 8:
        if (e.caret == e.anchor)
            e.anchor = Step(e, e.caret, -1);
        Replace(h, "");
        break;
    case 13:
        if (e.multi)
            Replace(h, "\r\n");
        break;
    default:
        if (c >= 32)
            Replace(h, std::string(1, (char)c));
    }
}

// ---- what window.cpp calls
void EditCreate(int h, int parent, int id, unsigned long style)
{
    Edit e;
    e.parent = parent;
    e.id = id;
    e.font = e.brush = e.caret = e.anchor = e.top = e.left = 0;
    e.multi = (style & ES_MULTILINE) != 0;
    e.colour = 0;
    e.back = 0xffffff;
    g_edits[h] = e;
}
void EditDestroy(int h) { g_edits.erase(h); }
bool EditIs(int h) { return Get(h) != 0; }
void EditSetText(int h, const char* s)
{
    if (Edit* e = Get(h)) {
        e->text = s ? s : "";
        e->caret = e->anchor = e->top = e->left = 0;
        e->undo = e->text;
        InvalidateRect(h, 0, 1);
    }
}
const char* EditText(int h) { Edit* e = Get(h); return e ? e->text.c_str() : ""; }

long EditProc(int h, unsigned m, long wp, long lp)
{
    Edit* e = Get(h);
    int r[4], x = (short)(lp & 0xffff), y = (short)(lp >> 16 & 0xffff), len = e ? (int)e->text.size() : 0;
    if (!e)
        return 0;
    switch (m) {
    case 0x0f: {   // WM_PAINT: ask the parent for the colours; the drawing itself waits for the frame
        int dc = Scratch();
        ValidateRect(h, 0);
        SetTextColor(dc, 0);
        SetBkColor(dc, 0xffffff);
        int brush = (int)SendMessageA(e->parent, 0x133, dc, h);   // WM_CTLCOLOREDIT
        if (!(e = Get(h)))
            return 0;
        e->brush = brush;
        e->colour = SetTextColor(dc, 0);
        e->back = SetBkColor(dc, 0);
        PlatformRepaint();
        return 0;
    }
    case 0x30:   // WM_SETFONT
        e->font = (int)wp;
        InvalidateRect(h, 0, 1);
        return 0;
    case 0xb0:   // EM_GETSEL
        if (wp)
            *(int*)wp = Lo(*e);
        if (lp)
            *(int*)lp = Hi(*e);
        return (Lo(*e) & 0xffff) | (Hi(*e) & 0xffff) << 16;
    case 0xb1: {   // EM_SETSEL; -1 as the end is the end of the text, as the start no selection
        int from = (int)wp, to = (int)lp;
        if (from < 0)
            e->anchor = e->caret;
        else {
            e->anchor = from > len ? len : from;
            e->caret = to < 0 || to > len ? len : to;
        }
        Moved(h, *e);
        return 0;
    }
    case 0xc7:   // EM_UNDO
        if (e->undo != e->text) {
            e->undo.swap(e->text);
            e->caret = e->anchor = (int)e->text.size();
            Changed(h);
        }
        return 1;
    case 0x100: Key(h, *e, (int)wp); return 0;
    case 0x102: Char(h, *e, (int)(wp & 0xff)); return 0;
    case 0x301: Copy(*e); return 0;
    case 0x302: Paste(h); return 0;
    case 0x201:   // button down, double click, move with the button held, up
    case 0x203:
    case 0x200:
        if (!PlatformWindowRect(h, r) || (m == 0x200 && GetCapture() != (void*)(long)h))
            return 0;
        e->caret = At(*e, r, x, y);
        if (m != 0x200) {
            if (m == 0x203) {   // the word under the pointer
                e->anchor = e->caret;
                while (e->anchor > 0 && (unsigned char)e->text[e->anchor - 1] > ' ')
                    e->anchor--;
                while (e->caret < len && (unsigned char)e->text[e->caret] > ' ')
                    e->caret++;
            } else if (GetKeyState(0x10) >= 0)
                e->anchor = e->caret;
            if (m == 0x201)
                SetCapture(h);
            SetFocus(h);
        }
        Moved(h, *e);
        return 0;
    case 0x202:
        if (GetCapture() == (void*)(long)h)
            ReleaseCapture();
        return 0;
    }
    return 0;
}

// ---- drawing
static bool CaretOn() { return (SDL_GetTicks() - g_blink) / BLINK % 2 == 0; }

// Is there a box to draw, and did the caret blink since the last frame?
bool PlatformEditsShown()
{
    int r[4];
    for (std::map<int, Edit>::iterator i = g_edits.begin(); i != g_edits.end(); ++i)
        if (PlatformWindowRect(i->first, r))
            return true;
    return false;
}
static bool g_drawn_on;
bool PlatformEditsBlinked() { return !g_edits.empty() && Get(PlatformFocus()) && CaretOn() != g_drawn_on; }

void PlatformDrawEdits(const PlatformBits& frame)
{
    g_drawn_on = CaretOn();
    for (std::map<int, Edit>::iterator i = g_edits.begin(); i != g_edits.end(); ++i) {
        Edit& e = i->second;
        int r[4], high;
        if (!PlatformWindowRect(i->first, r))
            continue;
        int dc = PlatformOpenDC(frame), rgn = CreateRectRgn(r[0], r[1], r[2], r[3]);
        SelectClipRgn(dc, rgn);
        FillRect(dc, r, e.brush ? e.brush : GetStockObject(0));
        SelectObject(dc, e.font);
        SetBkMode(dc, 2);
        Measure(e, 0, 0, &high);
        bool focus = PlatformFocus() == i->first;
        std::vector<Line> lines = Lines(e, r[2] - r[0]);
        int y = r[1];
        for (int n = e.top < 0 ? 0 : e.top; n < (int)lines.size() && y < r[3]; n++, y += high) {
            int at = lines[n].at, end = at + lines[n].len, x = r[0] - e.left;
            int lo = focus ? Lo(e) : 0, hi = focus ? Hi(e) : 0;
            lo = lo < at ? at : lo > end ? end : lo;
            hi = hi < at ? at : hi > end ? end : hi;
            const int cut[4] = { at, lo, hi, end };
            for (int k = 0; k < 3; k++) {   // before, inside and after the selection
                SetTextColor(dc, k == 1 ? 0xffffff : e.colour);
                SetBkColor(dc, k == 1 ? 0x800000 : e.back);
                if (cut[k + 1] > cut[k])
                    TextOutA(dc, x, y, e.text.data() + cut[k], cut[k + 1] - cut[k]);
                x += Measure(e, cut[k], cut[k + 1] - cut[k], 0);
            }
            if (focus && g_drawn_on && n == LineOf(lines, e.caret)) {
                int cx = r[0] - e.left + Measure(e, at, e.caret - at, 0);
                SetTextColor(dc, e.colour);
                int bar[4] = { cx, y, cx + 1, y + high };
                FillRect(dc, bar, GetStockObject((e.colour & 0xff) > 0x7f ? 0 : 4));
            }
        }
        SelectClipRgn(dc, 0);
        PlatformDeleteObject(rgn);
        PlatformCloseDC(dc);
    }
}
