#include "C_cluster_4B7720.hpp"
#include "ui/C_vt621F6C.hpp"

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

#include "sim/C_cluster_520CE0.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4

extern "C" int __cdecl Strncmp_5FF7F0(const char* a, const char* b, unsigned int n);
extern "C" char* __cdecl Hook_5FCB40(char* dst, char* src, int n);

// 0x4B6C60 — show (or queue) a message. Unless the same state/text/font is
// already shown: when no sound is pending here or on the +0x390/+0x394
// sibling panels, take the font triple (when font is given), state and text,
// mark it shown, restart the timer (+0x304 period when a8 > 0), take the
// colours, redraw, activate and redraw self and parent (as 0x4B6F80); then
// run a10 through 0x4222C0 and start the scenario\a9.mp3 (else .wav) sound
// (0x521090/0x5215F0). Otherwise append a 0x244-byte copy to the +0x38C queue.
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);
extern void* __cdecl sub_5F8FF0(unsigned int n, unsigned int size);
#pragma intrinsic(memset)
MATCH_FUNC(0x4B6C60)
void C_cluster_4B7720::M_4B6C60(int state, char* text, unsigned char color, unsigned char shadow,
                                int font, int a6, int a7, int a8, char* a9, int a10)
{
    char buf[100];
    if (field_2fc && field_f8 == state && !Strncmp_5FF7F0(text, text_fc, 0x1ff) &&
        (!font || font == field_308))
        return;
    if (field_384 == -1 && (!field_390 || field_390->field_384 == -1) &&
        (!field_394 || field_394->field_384 == -1))
    {
        if (font)
        {
            field_308 = font;
            field_30c = a6;
            field_310 = a7;
        }
        field_f8 = state;
        memset(text_fc, 0, sizeof(text_fc));
        Hook_5FCB40(text_fc, text, 0x1ff);
        ((C_vt621F6C*)this)->field_e4++;
        field_2fc = 1;
        field_300 = timeGetTime();
        if (a8 > 0)
            field_304 = a8;
        field_318 = 1;
        color_314 = color;
        shadow_315 = shadow;
        if (field_334)
            Draw_4B7850();
        ((C_vt621F6C*)this)->slot_05(1);
        ((C_vt621F6C*)this)->slot_08(1);
        if (((C_vt621F6C*)this)->field_40)
            ((C_vt621F6C*)this)->field_40->slot_08(1);
        if (a10 > -1)
            g_6645c4->M_4222C0(a10, 0, 0);
        if (!a9)
            return;
        C_cluster_520CE0* snd = g_6645c4->field_90;
        if (!snd)
            return;
        sub_5FCE14(buf, "scenario\\%s.mp3", a9);
        field_384 = snd->M_521090((int)buf, 0, 0, 6);
        if (field_384 == -1)
        {
            sub_5FCE14(buf, "scenario\\%s.wav", a9);
            field_384 = snd->M_521090((int)buf, 0, 0, 6);
        }
        if (field_384 > -1)
        {
            snd->M_5215F0(field_384);
            field_388 = timeGetTime();
        }
        return;
    }
    T4B77B0Msg* m = (T4B77B0Msg*)sub_5F8FF0(1, sizeof(T4B77B0Msg));
    if (!m)
        return;
    m->time_00 = timeGetTime();
    m->state_04 = state;
    Hook_5FCB40(m->text_08, text, 0x1ff);
    Hook_5FCB40(m->text_208, a9, 0x20);
    m->field_228 = a10;
    m->field_22c = a8;
    m->field_234 = a6;
    m->font_230 = font;
    m->field_238 = a7;
    m->color_23c = color;
    m->shadow_23d = shadow;
    m->next_240 = 0;
    if (queue_38c)
    {
        T4B77B0Msg* p = queue_38c;
        while (p->next_240)
            p = p->next_240;
        p->next_240 = m;
    }
    else
        queue_38c = m;
}
#pragma function(memset)

// 0x4B6F80 — show a message: unless the same text/state/font/a8..a11 are
// already shown, record the font triple (when a5 is given), the state and
// a8..a11, copy the text (0x1FF bytes into the zeroed +0xFC buffer), mark it
// shown, bump the +0xE4 counter, restart the timer, take the colours, redraw
// through 0x4B7850 when a draw area is attached, then activate (slot +0x14)
// and request a redraw of this panel and its parent (slot +0x20).
#pragma intrinsic(memset)
MATCH_FUNC(0x4B6F80)
void C_cluster_4B7720::Set_4B6F80(int state, char* text, int color, int shadow, int font,
                                  int a6, int a7, int a8, int a9, int a10, int a11)
{
    if (field_2fc && field_f8 == state && !Strncmp_5FF7F0(text, text_fc, 0x1ff) &&
        (!font || font == field_308) && field_374 == a8 && field_378 == a10 &&
        field_37c == a9 && field_380 == a11)
        return;
    if (font)
    {
        field_308 = font;
        field_30c = a6;
        field_310 = a7;
    }
    field_f8 = state;
    field_374 = a8;
    field_37c = a9;
    field_380 = a11;
    field_378 = a10;
    memset(text_fc, 0, sizeof(text_fc));
    Hook_5FCB40(text_fc, text, 0x1ff);
    field_2fc = 1;
    ((C_vt621F6C*)this)->field_e4++;
    field_300 = timeGetTime();
    field_318 = 0;
    field_31c = color;
    field_320 = shadow;
    if (field_334)
        Draw_4B7850();
    ((C_vt621F6C*)this)->slot_05(1);
    ((C_vt621F6C*)this)->slot_08(1);
    if (((C_vt621F6C*)this)->field_40)
        ((C_vt621F6C*)this)->field_40->slot_08(1);
}
#pragma function(memset)

// 0x4B70F0 — hide the message: when shown, clear the shown flag and timer,
// deactivate (slot +0x14) and redraw this panel and its parent (slot +0x20);
// clear +0x370 and release a pending sound id through 0x521470 (then 0x4B7730).
MATCH_FUNC(0x4B70F0)
void C_cluster_4B7720::M_4B70F0()
{
    if (field_2fc)
    {
        field_2fc = 0;
        field_300 = 0;
        ((C_vt621F6C*)this)->slot_05(0);
        ((C_vt621F6C*)this)->slot_08(1);
        if (((C_vt621F6C*)this)->field_40)
            ((C_vt621F6C*)this)->field_40->slot_08(1);
    }
    field_370 = 0;
    if (field_384 != -1)
    {
        C_cluster_520CE0* o = g_6645c4->field_90;
        if (o != 0)
            o->M_521470(field_384);
        field_384 = -1;
        M_4B7730();
    }
}

// 0x4B7170 — pnl_msg::draw. Skip (clear the +0x38 redraw state) unless the
// panel has a draw area and is visible, active and shown. With a cached image
// (+0x370, +0x334 area): re-render it through 0x4B7850 when dirty (+0xF7),
// else blit it into the panel area. Otherwise GDI-draw the text: the shadow
// four times at +-1 and the colour once (DrawTextA, format from state +0xF8
// and the +0x324/+0x328 alignment), colours from the palette (+0x318) or
// +0x31C/+0x320. Matched with x+w / y+h written inline (no right/bottom
// locals) and one shared exit through slot +0x2C (VC6 pushes ebp up front).
#include "gfx/TDrawArea.hpp"
#include <string.h>
extern "C" __declspec(dllimport) int __stdcall SelectClipRgn(void* dc, int rgn);
extern "C" __declspec(dllimport) int __stdcall SelectObject(void* dc, int obj);
extern "C" __declspec(dllimport) unsigned int __stdcall GetPaletteEntries(void* pal, unsigned int start,
                                                                          unsigned int n, unsigned char* out);
extern "C" __declspec(dllimport) unsigned long __stdcall SetBkColor(void* dc, unsigned long c);
extern "C" __declspec(dllimport) int __stdcall SetBkMode(void* dc, int mode);
extern "C" __declspec(dllimport) int __stdcall GetTextExtentPoint32A(void* dc, const char* s, int n, int* size);
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(void* dc, unsigned long c);
extern "C" __declspec(dllimport) int __stdcall SetRect(int* rc, int l, int t, int r, int b);
extern "C" __declspec(dllimport) int __stdcall DrawTextA(void* dc, const char* s, int n, int* rc, unsigned int fmt);
#define P4B7170 ((C_vt621F6C*)this)
#define RGB_4B7170(r, g, b) ((unsigned long)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) \
                                             | (((unsigned long)(unsigned char)(b)) << 16)))
MATCH_FUNC(0x4B7170)
void C_cluster_4B7720::Draw_4B7170()
{
    if (!P4B7170->field_20 || !P4B7170->field_70 || !P4B7170->field_6c || !field_2fc)
    {
        P4B7170->field_38 = 0;
        return;
    }
    P4B7170->slot_10(0);
    if (field_370 && field_334)
    {
        if (P4B7170->field_f7)
        {
            Draw_4B7850();
            P4B7170->field_f7 = 0;
        }
        else
        {
            ((TDrawArea*)field_334)->SetMode_460EC0(1, 1);
            ((TDrawArea*)field_334)->Blt_460880((TDrawArea*)P4B7170->field_20, field_358, field_35c,
                                                 field_348, 1);
            ((TDrawArea*)field_334)->SetMode_460EC0(0, 1);
        }
    }
    else
    {
        unsigned char pe[4];
        int size[2];
        int rc[4];
        char* text = text_fc;
        if (*text && P4B7170->field_20->GetDC_45FE50("pnl_msg::draw"))
        {
            SelectClipRgn(P4B7170->field_20->field_38, P4B7170->field_8c);
            int oldFont = SelectObject(P4B7170->field_20->field_38, field_308);
            unsigned long color;
            unsigned long shadow;
            if (field_318)
            {
                GetPaletteEntries(*(void**)((char*)g_6645c4->field_68 + 8), color_314, 1, pe);
                color = RGB_4B7170(pe[0], pe[1], pe[2]);
                GetPaletteEntries(*(void**)((char*)g_6645c4->field_68 + 8), shadow_315, 1, pe);
                shadow = RGB_4B7170(pe[0], pe[1], pe[2]);
            }
            else
            {
                color = field_31c;
                shadow = field_320;
            }
            if (field_f8 == 2)
            {
                SetBkColor(P4B7170->field_20->field_38, 0);
                SetBkMode(P4B7170->field_20->field_38, 2);
            }
            else
                SetBkMode(P4B7170->field_20->field_38, 1);
            int x = P4B7170->field_90 + 1;
            int y = P4B7170->field_94 + 1;
            int w = P4B7170->field_14 - 2;
            int h = P4B7170->field_18 - 2;
            GetTextExtentPoint32A(P4B7170->field_20->field_38, text, strlen(text), size);
            unsigned int fmt;
            if (field_f8 == 1)
                fmt = 0x21;
            else if (field_f8 == 5)
                fmt = 0x22;
            else
            {
                GetTextExtentPoint32A(P4B7170->field_20->field_38, text, strlen(text), size);
                if (field_32c && size[0] > w)
                    fmt = 0x10;
                else
                    fmt = 0x20;
                if (field_324 == 4)
                    fmt |= 1;
                else if (field_324 == 3)
                    fmt |= 2;
                if (field_328 == 4)
                    fmt |= 4;
                else if (field_328 == 1)
                    fmt |= 8;
            }
            SetTextColor(P4B7170->field_20->field_38, shadow);
            SetRect(rc, x - 1, y - 1, (x + w) - 2, (y + h) - 2);
            DrawTextA(P4B7170->field_20->field_38, text, -1, rc, fmt);
            SetRect(rc, x - 1, y + 1, (x + w) - 2, (y + h));
            DrawTextA(P4B7170->field_20->field_38, text, -1, rc, fmt);
            SetRect(rc, x + 1, y - 1, (x + w), (y + h) - 2);
            DrawTextA(P4B7170->field_20->field_38, text, -1, rc, fmt);
            SetRect(rc, x + 1, y + 1, (x + w), (y + h));
            DrawTextA(P4B7170->field_20->field_38, text, -1, rc, fmt);
            SetTextColor(P4B7170->field_20->field_38, color);
            SetRect(rc, x, y, (x + w) - 1, (y + h) - 1);
            DrawTextA(P4B7170->field_20->field_38, text, -1, rc, fmt);
            SelectObject(P4B7170->field_20->field_38, oldFont);
            SelectClipRgn(P4B7170->field_20->field_38, 0);
            P4B7170->field_20->ReleaseDC_45FEA0("pnl_msg::draw");
        }
    }
    P4B7170->slot_11();
}

// 0x4B7650 — pnl_msg vtable slot +0x4C (idle tick). While the panel is
// active (+0x6C, +0x2FC) with no pending id and in state 1/3/4, fire 0x4B70F0
// once the +0x300/+0x304 timer expires. With a pending id at +0x384, poll the
// g_6645C4+0x90 object once per second: if 0x5217F0 rejects the id, release
// it through 0x521470 and clear it; a cleared id runs 0x4B7730.
MATCH_FUNC(0x4B7650)
int C_cluster_4B7720::M_4B7650()
{
    if (field_6c != 0 && field_2fc != 0 && field_384 == -1)
    {
        int s = field_f8;
        if (s == 1 || s == 3 || s == 4)
        {
            if ((int)(timeGetTime() - field_300) >= field_304)
                M_4B70F0();
        }
    }
    if (field_384 != -1)
    {
        unsigned long t = timeGetTime();
        if (t - field_388 >= 1000)
        {
            field_388 = t;
            C_cluster_520CE0* o = g_6645c4->field_90;
            if (o != 0)
            {
                if (o->M_5217F0(field_384) != 0)
                    goto check;
                o->M_521470(field_384);
            }
            field_384 = -1;
        check:
            if (field_384 == -1)
                M_4B7730();
        }
    }
    return 0;
}

MATCH_FUNC(0x4B7720)
int C_cluster_4B7720::M_4B7720()
{
    char* p = *(char**)((char*)this + 0x38c);
    if (p != 0)
        return *(int*)p;
    return 0;
}

// 0x4B7730 — of this panel and its two siblings (+0x390/+0x394), show the
// queued message that is due first (smallest non-zero due time) via 0x4B77B0.
MATCH_FUNC(0x4B7730)
void C_cluster_4B7720::M_4B7730()
{
    unsigned int best = 0;
    C_cluster_4B7720* who = 0;
    unsigned int t;
    if (queue_38c) {
        t = M_4B7720();
        if (t > 0) {
            best = t;
            who = this;
        }
    }
    if (field_390) {
        t = field_390->M_4B7720();
        if (t > 0 && (best == 0 || t < best)) {
            who = field_390;
            best = t;
        }
    }
    if (field_394) {
        t = field_394->M_4B7720();
        if (t > 0 && (best == 0 || t < best))
            who = field_394;
    }
    if (who)
        who->M_4B77B0();
}

// 0x4B77B0 — pop the first queued message: hide the current one (0x4B70F0),
// show the queued one through 0x4B6C60, unlink and free it.
extern void __cdecl sub_5F90B0(void* p);
MATCH_FUNC(0x4B77B0)
void C_cluster_4B7720::M_4B77B0()
{
    if (!queue_38c)
        return;
    M_4B70F0();
    T4B77B0Msg* q = queue_38c;
    M_4B6C60(q->state_04, q->text_08, q->color_23c, q->shadow_23d, q->font_230,
             q->field_234, q->field_238, q->field_22c, q->text_208, q->field_228);
    q = queue_38c;
    queue_38c = q->next_240;
    sub_5F90B0(q);
}

#include "ui/C_pnl_lst.hpp"

MATCH_FUNC(0x4B7830)
int S4BGetBulk::Get_4B7830()
{
    return *(int*)((char*)this + 0x300);
}

// S4BSetBulk: see ui/C_pnl_lst.hpp

MATCH_FUNC(0x4B7840)
void S4BSetBulk::SetInt_4B7840(int v)
{
    *(int*)((char*)this + 0x300) = v;
}

// 0x4B7850 — pnl_msg::render_to_image_buffer: clear the +0x334 area's +0x338
// rect (0x460360 colour 1); with no text set a 1x1 source rect at the panel
// origin; else GDI-draw the text into the area (shadow at +-1, then colour, as
// 0x4B7170), lay the text rect out in +0x348 by state/alignment (clamped to
// +0x338), draw the +0x374/+0x378 shapes (frames +0x37C/+0x380) to its left,
// set the panel-space blit rect +0x358..+0x364 and return +0x370 (cached).
// WIP: 1648 vs 1666 bytes here (1664 alone in a scratch TU). Original keeps &field_338 in ebx and the text
// in edi (ours swaps them, so x/y land in ebx/ebp the other way), clamps with
// `test ecx,ecx; jge` (ours `jns`) and places the field_328 == 1 arm out of
// line after the ret (0x657). Tried: text/clip locals, x/y/w/h order, switch.
#include "ui/T51E7F0Entry.hpp"
#define A4B7850 ((TDrawArea*)field_334)
#define DC4B7850 ((void*)((TDrawArea*)field_334)->field_38)
// W5-06: the orig `lea edi,[esi+0xfc]` is the strlen text pointer hoisted to
// the top; a `char* text = text_fc` local is split into low-prio pieces
// (ralog) and changes nothing (231).
WIP_FUNC(0x4B7850)
int C_cluster_4B7720::Draw_4B7850()
{
    if (!field_334)
        return 0;
    int* clip = field_338;
    A4B7850->Fill_460360(clip, 1);

    if (!text_fc[0])
    {
        SetRect(field_348, 0, 0, 1, 1);
        SetRect(&field_358, P4B7170->field_90, P4B7170->field_94, P4B7170->field_90 + 1, P4B7170->field_94 + 1);
        field_370 = 1;
        return 1;
    }
    if (!A4B7850->GetDC_45FE50((int)"pnl_msg::render_to_image_buffer"))
        return 0;
    unsigned char pe[4];
    int size[2];
    int rc[4];
    A4B7850->SetClipRect_460660(clip);
    SelectClipRgn(DC4B7850, field_330);
    int oldFont = SelectObject(DC4B7850, field_308);
    unsigned long color;
    unsigned long shadow;
    if (field_318)
    {
        GetPaletteEntries(*(void**)((char*)g_6645c4->field_68 + 8), color_314, 1, pe);
        color = RGB_4B7170(pe[0], pe[1], pe[2]);
        GetPaletteEntries(*(void**)((char*)g_6645c4->field_68 + 8), shadow_315, 1, pe);
        shadow = RGB_4B7170(pe[0], pe[1], pe[2]);
    }
    else
    {
        color = field_31c;
        shadow = field_320;
    }
    if (field_f8 == 2)
    {
        SetBkColor(DC4B7850, 0);
        SetBkMode(DC4B7850, 2);
    }
    else
        SetBkMode(DC4B7850, 1);
    int w = P4B7170->field_14 - 2;
    int h = P4B7170->field_18 - 2;
    int x = clip[0] + 1;
    int y = field_338[1] + 1;
    if (!GetTextExtentPoint32A(DC4B7850, text_fc, strlen(text_fc), size))
    {
        SetRect(rc, x - 1, y - 1, (x + w) - 2, (y + h) - 2);
        SetRect(field_348, 0, 0, 1, 1);
        field_370 = 0;
    }
    else
    {
        int cx = size[0];
        int th = size[1] + 2;
        int ox = 0;
        int oy = 0;
        int tw = cx + 2;
        unsigned int fmt;
        if (field_f8 == 1)
        {
            fmt = 0x21;
            ox = ((P4B7170->field_14 - tw) >> 1) - 1;
        }
        else if (field_f8 == 5)
        {
            fmt = 0x22;
            ox = P4B7170->field_14 - tw - 1;
            oy = 0;
        }
        else
        {
            int fit;
            if (field_32c && cx > w)
            {
                th = P4B7170->field_18;
                tw = P4B7170->field_14;
                ox = 0;
                oy = 0;
                fmt = 0x10;
                fit = 0;
            }
            else
            {
                tw = cx + 1;
                th = size[1] + 1;
                fmt = 0x20;
                fit = 1;
            }
            if (field_324 == 4)
            {
                fmt |= 1;
                if (fit)
                    ox = ((P4B7170->field_14 - tw) >> 1) - 1;
            }
            else if (field_324 == 3)
            {
                fmt |= 2;
                if (fit)
                    ox = P4B7170->field_14 - tw - 1;
            }
            else if (fit)
                ox = 0;
            if (field_328 == 4)
            {
                fmt |= 4;
                if (fit)
                {
                    oy = ((P4B7170->field_18 - th) >> 1) - 1;
                    if (oy < 0)
                        oy = 0;
                }
            }
            else if (field_328 == 1)
            {
                fmt |= 8;
                if (fit)
                {
                    oy = P4B7170->field_18 - th - 1;
                    if (oy < 0)
                        oy = 0;
                }
            }
            else if (fit)
                oy = 0;
        }
        if (ox < 0)
            ox = 0;
        field_348[0] = ox;
        field_348[1] = oy;
        field_348[2] = ox + tw;
        field_348[3] = oy + th;
        if (field_348[2] > field_338[2])
            field_348[2] = field_338[2];
        if (field_348[3] > field_338[3])
            field_348[3] = field_338[3];
        SetTextColor(DC4B7850, shadow);
        SetRect(rc, x - 1, y - 1, (x + w) - 2, (y + h) - 2);
        DrawTextA(DC4B7850, text_fc, -1, rc, fmt);
        SetRect(rc, x - 1, y + 1, (x + w) - 2, (y + h));
        DrawTextA(DC4B7850, text_fc, -1, rc, fmt);
        SetRect(rc, x + 1, y - 1, (x + w), (y + h) - 2);
        DrawTextA(DC4B7850, text_fc, -1, rc, fmt);
        SetRect(rc, x + 1, y + 1, (x + w), (y + h));
        DrawTextA(DC4B7850, text_fc, -1, rc, fmt);
        SetTextColor(DC4B7850, color);
        SetRect(rc, x, y, (x + w) - 1, (y + h) - 1);
        DrawTextA(DC4B7850, text_fc, -1, rc, fmt);
        if (field_374)
        {
            T51E7F0Entry* s = (T51E7F0Entry*)field_374;
            TShapeRow* r = &s->rows_10[field_37c];
            s->Draw_51EFF0(A4B7850, r->hotspot_x_18 - r->width_10 + field_348[0] - 4,
                           r->hotspot_y_1c + field_348[1] + 6, field_37c, 0);
            field_348[0] += -4 - r->width_10;
        }
        if (field_378)
        {
            T51E7F0Entry* s = (T51E7F0Entry*)field_378;
            TShapeRow* r = &s->rows_10[field_380];
            s->Draw_51EFF0(A4B7850, r->hotspot_x_18 - r->width_10 + field_348[0] - 4,
                           r->hotspot_y_1c + field_348[1] + 6, field_380, 0);
            field_348[0] += -4 - r->width_10;
        }
        field_370 = 1;
    }
    SelectObject(DC4B7850, oldFont);
    SelectClipRgn(DC4B7850, 0);
    A4B7850->ReleaseDC_45FEA0((int)"pnl_msg::render_to_image_buffer");
    field_358 = P4B7170->field_90 + field_348[0];
    field_35c = field_348[1] + P4B7170->field_94;
    field_360 = field_348[2] + P4B7170->field_90;
    field_364 = field_348[3] + P4B7170->field_94;
    return field_370;
}
