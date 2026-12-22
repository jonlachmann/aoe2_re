// pnl_msg.cpp: TU134 of the original link order (0x4B6890-0x4B7F20), low confidence; name: stem.
// Classes: vt:0x622C74 nv:0x4B70F0 nv:0x4B7720; pnl_msg (view)
// Assembled by Scripts/tu_move.py from Source/ui/C_cluster_4B7720.cpp, Source/ui/C_pnl_msg.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_pnl_msg.cpp
// TMessagePanel — pnl_msg panel (vtable 0x622C74, 62 slots; ctor 0x4B6890 calls
// the panel-base ctor 0x4A0270, deleting dtor 0x4B69A0 / dtor body 0x4B69C0).
// Fields from +0xF8 are its own.
#include "Function.hpp"
#include "crt/win32_imports.hpp"
#include "crt/crt_callees.hpp"
#include "C_pnl_msg.hpp"

#ifndef MATCHED_NATIVE
// Constructor shape written as a real C++ ctor so VC6 emits the EH frame; the
// base subobject is the panel base (ctor 0x4A0270).
#include "ui/TField20Obj.hpp"
class C_pnl_msg_Base {
public:
    C_pnl_msg_Base();             // 0x4A0270
    ~C_pnl_msg_Base();
    virtual void vslot_00();
    void SetActive_4A07A0(int v);
    void SetPosSize_4A0630(int a1, int a2, int a3, int a4);
    char pad_04[0x0c - 4];
    int field_0c;                 // +0x0C
    int field_10;                 // +0x10
    int field_14;                 // +0x14 width
    int field_18;                 // +0x18 height
    int field_1c;                 // +0x1C name pointer
    TDrawArea* field_20;        // +0x20 draw area
    char pad_24[0x80 - 0x24];
    int field_80;                 // +0x80
    char pad_84[0xf7 - 0x84];
    unsigned char field_f7;       // +0xF7
};
class C_pnl_msg_4B6890 : public C_pnl_msg_Base {
public:
    C_pnl_msg_4B6890(int a1, int a2, int a3);
    int field_f8;                 // +0xF8
    unsigned char field_fc;       // +0xFC
    char pad_fd[0x2fc - 0xfd];
    int field_2fc;                // +0x2FC
    int field_300;                // +0x300
    int field_304;                // +0x304 default 10000
    int field_308;                // +0x308 a1
    int field_30c;                // +0x30C a2
    int field_310;                // +0x310 a3
    unsigned char field_314;      // +0x314
    unsigned char field_315;      // +0x315
    char pad_316[0x324 - 0x316];
    int field_324;                // +0x324 default 2
    int field_328;                // +0x328
    int field_32c;                // +0x32C
    int field_330;                // +0x330
    int field_334;                // +0x334
    int field_338;                // +0x338
    int field_33c;                // +0x33C
    int field_340;                // +0x340
    int field_344;                // +0x344
    int field_348[4];             // +0x348 copied rect
    char pad_358[0x368 - 0x358];
    int field_368;                // +0x368 default -1
    int field_36c;                // +0x36C default -1
    int field_370;                // +0x370
    int field_374;                // +0x374
    int field_378;                // +0x378
    int field_37c;                // +0x37C
    int field_380;                // +0x380
    int field_384;                // +0x384 default -1
    char pad_388[4];
    int field_38c;                // +0x38C
    int field_390;                // +0x390
    int field_394;                // +0x394
};

#endif

class Td4b69c0 {
public:
    void Other_4b69c0();
};

#ifndef MATCHED_NATIVE
// 0x4B69C0 — destructor body: release the +0x330 GDI object and the +0x334
// draw area, stop the +0x384 sound on the game's sound manager, free the
// +0x38C chain (next link at +0x240), then the panel-base destructor.
#include "sim/C_cluster_520CE0.hpp"
#include "sim/C_vt62C1E0.hpp"   // g_game_6645c4 (TRIBE_Game)
#include "gfx/TDrawArea.hpp"   // folded: T503FE0Area, S5AC4Effect, S4B6AAEffect, S461CA0, T45EDE0Sub, S5AC4Draw, S4B69C0Draw, S4B6AADraw
class C_pnl_msg_4B69C0 : public C_pnl_msg_Base {
public:
    ~C_pnl_msg_4B69C0();
    char pad_f8[0x330 - 0xf8];
    int field_330;                // +0x330 GDI object
    int field_334;                // +0x334 draw area
    char pad_338[0x384 - 0x338];
    int field_384;                // +0x384 sound id (-1 = none)
    char pad_388[4];
    int field_38c;                // +0x38C chain head
};
#endif

#ifndef MATCHED_NATIVE

// 0x4B6AA0 — vtable slot +0x0C: configure the message panel's rect, cull the
// old draw area and create the 0x208 one, then copy the rect or clear the two
// sentinels and notify slot +0x20.
#include "gfx/TDrawArea.hpp"   // folded: T503FE0Area, S5AC4Effect, S4B6AAEffect, S461CA0, T45EDE0Sub, S5AC4Draw, S4B69C0Draw, S4B6AADraw
class S4B6AAArea208 {
public:
    S4B6AAArea208(char* name, int a2);
    char pad_00[0x208];
};
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_
#include "ui/C_pnl_msg.hpp"   // folded: S4B6AAVT
#endif

// sub_4B6C30 (VA 0x4B6C30) - member: stores three args at +0x324, +804, +808.

#ifndef MATCHED_NATIVE
// 0x4B75E0 — the visible text rect: the +0x358 one when the +0x334 draw area
// exists and the panel is drawable with text (+0x2FC), else the +0x90 rect.
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_

#endif

// ---- from Source/ui/C_cluster_4B7720.cpp
#include "C_cluster_4B7720.hpp"
#include "crt/crt_callees.hpp"
#include "ui/C_vt621F6C.hpp"

#include "crt/win32_imports.hpp"

#include "sim/C_cluster_520CE0.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x4B6C60 — show (or queue) a message. Unless the same state/text/font is
// already shown: when no sound is pending here or on the +0x390/+0x394
// sibling panels, take the font triple (when font is given), state and text,
// mark it shown, restart the timer (+0x304 period when a8 > 0), take the
// colours, redraw, activate and redraw self and parent (as 0x4B6F80); then
// run a10 through 0x4222C0 and start the scenario\a9.mp3 (else .wav) sound
// (0x521090/0x5215F0). Otherwise append a 0x244-byte copy to the +0x38C queue.
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);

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
extern "C" __declspec(dllimport) int __stdcall SetBkMode(void* dc, int mode);
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(void* dc, unsigned long c);
#define P4B7170 ((TPanel*)this)
#define RGB_4B7170(r, g, b) ((unsigned long)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) \
                                             | (((unsigned long)(unsigned char)(b)) << 16)))

#include "ui/C_pnl_lst.hpp"

// S4BSetBulk: see ui/C_pnl_lst.hpp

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
#define A4B7850 ((TDrawArea*)drawArea_334)
#define DC4B7850 ((void*)((TDrawArea*)drawArea_334)->DC_38)

#undef P4B7170
#undef RGB_4B7170
#undef A4B7850
#undef DC4B7850

#ifndef MATCHED_NATIVE
// 0x4B6890 — constructor: panel base, keep a1/a2/a3 at +0x308/+0x30C/+0x310,
// clear the message state (+0x304 = 10000, +0x324 = 2, three -1 fields),
// vtable 0x622C74, then the base 0x4A07A0(0).
// Matched by writing the stores in field (offset) order; the scheduler then
// produces the original interleaving.
MATCH_FUNC(0x4B6890)
C_pnl_msg_4B6890::C_pnl_msg_4B6890(int a1, int a2, int a3)
{
    field_f8 = 0;
    field_2fc = 0;
    field_300 = 0;
    field_304 = 10000;
    field_308 = a1;
    field_30c = a2;
    field_310 = a3;
    field_314 = 0;
    field_315 = 0;
    field_324 = 2;
    field_328 = 0;
    field_32c = 0;
    field_330 = 0;
    field_334 = 0;
    field_368 = -1;
    field_36c = -1;
    field_370 = 0;
    field_374 = 0;
    field_378 = 0;
    field_37c = 0;
    field_380 = 0;
    field_384 = -1;
    field_38c = 0;
    field_390 = 0;
    field_394 = 0;
    *(int*)this = 0x622c74;
    field_fc = 0;
    field_80 = 0;
    SetActive_4A07A0(0);
}
#endif

MATCH_FUNC(0x4B69A0)
TMessagePanel* TMessagePanel::D_4B69A0(int flags)
{
    ((Td4b69c0*)this)->Other_4b69c0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4B69C0)
C_pnl_msg_4B69C0::~C_pnl_msg_4B69C0()
{
    if (field_330 != 0)
    {
        g_61C098((void*)field_330);
        field_330 = 0;
    }
    TDrawArea* d = (TDrawArea*)field_334;
    if (d != 0)
    {
        d->Destroy_45FA20();
        free_5F90B0(d);
        field_334 = 0;
    }
    if (field_384 != -1)
    {
        if (g_game_6645c4->soundManager_90)
            g_game_6645c4->soundManager_90->Release_521470(field_384);
        field_384 = -1;
    }
    while (field_38c != 0)
    {
        int n = field_38c;
        field_38c = *(int*)(n + 0x240);
        free_5F90B0((void*)n);
    }
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4B6AA0)
void TMessagePanel::SetPosition_4B6AA0(int a1, int a2, int a3, int a4)
{
    SetPosSize_4A0630(a1, a2, a3, a4);
    int old;
    S4B6AAArea208* p;
    if (width_14 <= areaWidth_368 && height_18 <= areaHeight_36c &&
        areaWidth_368 + a1 < render_area_20->Width)
        goto tail;
    if (gdiObject_330 != 0) {
        g_61C098((void*)gdiObject_330);
        gdiObject_330 = 0;
    }
    old = drawArea_334;
    if (old != 0) {
        ((TDrawArea*)old)->Destroy_45FA20();
        free_5F90B0((void*)old);
        drawArea_334 = 0;
    }
    p = new S4B6AAArea208((char*)0x653750, 0);
    drawArea_334 = (int)p;
    ((TDrawArea*)p)->Attach_45FB60(((int)render_area_20->DrawSystem_0), width_14, height_18, 0, 0);
    areaWidth_368 = width_14;
    areaHeight_36c = height_18;
    field_338 = 0;
    field_33c = 0;
    field_340 = width_14 - 1;
    field_344 = height_18 - 1;
    gdiObject_330 = g_61C088(0, 0, field_340, field_344);
tail:
    if (drawArea_334 != 0) {
        *(TRect*)&savedRect_348 = *(TRect*)&field_338;
    } else {
        areaWidth_368 = -1;
        areaHeight_36c = -1;
    }
    need_restore_f7 = 1;
    this->SetRedraw_20(1);
}
#endif

MATCH_FUNC(0x4B6C30)
void TMessagePanel::M_4B6C30(int a, int b, int c)
{
    field_324 = a;
    field_328 = b;
    field_32c = c;
}

#pragma intrinsic(memset)
MATCH_FUNC(0x4B6C60)
void C_cluster_4B7720::M_4B6C60(int state, char* text, unsigned char color, unsigned char shadow,
                                int font, int a6, int a7, int a8, char* a9, int a10)
{
    char buf[100];
    if (hasText_2fc && state_f8 == state && !strncmp_5FF7F0(text, text_fc, 0x1ff) &&
        (!font || font == font_308))
        return;
    if (soundId_384 == -1 && (!sibling1_390 || sibling1_390->soundId_384 == -1) &&
        (!sibling2_394 || sibling2_394->soundId_384 == -1))
    {
        if (font)
        {
            font_308 = font;
            field_30c = a6;
            field_310 = a7;
        }
        state_f8 = state;
        memset(text_fc, 0, sizeof(text_fc));
        strncpy_5FCB40(text_fc, text, 0x1ff);
        this->field_e4++;
        hasText_2fc = 1;
        timerStart_300 = timeGetTime();
        if (a8 > 0)
            timerPeriod_304 = a8;
        playerColors_318 = 1;
        color_314 = color;
        shadow_315 = shadow;
        if (drawArea_334)
            RenderToImageBuffer_4B7850();
        this->SetActive_14(1);
        this->SetRedraw_20(1);
        if (this->parent_40)
            this->parent_40->SetRedraw_20(1);
        if (a10 > -1)
            g_game_6645c4->PlaySound_4222C0(a10, 0, 0);
        if (!a9)
            return;
        TSound_Driver* snd = g_game_6645c4->soundManager_90;
        if (!snd)
            return;
        sub_5FCE14(buf, "scenario\\%s.mp3", a9);
        soundId_384 = snd->LoadEx_521090((int)buf, 0, 0, 6);
        if (soundId_384 == -1)
        {
            sub_5FCE14(buf, "scenario\\%s.wav", a9);
            soundId_384 = snd->LoadEx_521090((int)buf, 0, 0, 6);
        }
        if (soundId_384 > -1)
        {
            snd->Play_5215F0(soundId_384);
            lastPoll_388 = timeGetTime();
        }
        return;
    }
    T4B77B0Msg* m = (T4B77B0Msg*)calloc_5F8FF0(1, sizeof(T4B77B0Msg));
    if (!m)
        return;
    m->time_00 = timeGetTime();
    m->state_04 = state;
    strncpy_5FCB40(m->text_08, text, 0x1ff);
    strncpy_5FCB40(m->text_208, a9, 0x20);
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
#pragma function(memset)

// 0x4B6F80 — show a message: unless the same text/state/font/a8..a11 are
// already shown, record the font triple (when a5 is given), the state and
// a8..a11, copy the text (0x1FF bytes into the zeroed +0xFC buffer), mark it
// shown, bump the +0xE4 counter, restart the timer, take the colours, redraw
// through 0x4B7850 when a draw area is attached, then activate (slot +0x14)
// and request a redraw of this panel and its parent (slot +0x20).
#pragma intrinsic(memset)
MATCH_FUNC(0x4B6F80)
void C_cluster_4B7720::ShowMessage_4B6F80(int state, char* text, int color, int shadow, int font,
                                  int a6, int a7, int a8, int a9, int a10, int a11)
{
    if (hasText_2fc && state_f8 == state && !strncmp_5FF7F0(text, text_fc, 0x1ff) &&
        (!font || font == font_308) && field_374 == a8 && field_378 == a10 &&
        field_37c == a9 && field_380 == a11)
        return;
    if (font)
    {
        font_308 = font;
        field_30c = a6;
        field_310 = a7;
    }
    state_f8 = state;
    field_374 = a8;
    field_37c = a9;
    field_380 = a11;
    field_378 = a10;
    memset(text_fc, 0, sizeof(text_fc));
    strncpy_5FCB40(text_fc, text, 0x1ff);
    hasText_2fc = 1;
    this->field_e4++;
    timerStart_300 = timeGetTime();
    playerColors_318 = 0;
    textColor_31c = color;
    shadowColor_320 = shadow;
    if (drawArea_334)
        RenderToImageBuffer_4B7850();
    this->SetActive_14(1);
    this->SetRedraw_20(1);
    if (this->parent_40)
        this->parent_40->SetRedraw_20(1);
}
#pragma function(memset)
#pragma function(memset)

// 0x4B70F0 — hide the message: when shown, clear the shown flag and timer,
// deactivate (slot +0x14) and redraw this panel and its parent (slot +0x20);
// clear +0x370 and release a pending sound id through 0x521470 (then 0x4B7730).
MATCH_FUNC(0x4B70F0)
void C_cluster_4B7720::Hide_4B70F0()
{
    if (hasText_2fc)
    {
        hasText_2fc = 0;
        timerStart_300 = 0;
        this->SetActive_14(0);
        this->SetRedraw_20(1);
        if (this->parent_40)
            this->parent_40->SetRedraw_20(1);
    }
    field_370 = 0;
    if (soundId_384 != -1)
    {
        TSound_Driver* o = g_game_6645c4->soundManager_90;
        if (o != 0)
            o->Release_521470(soundId_384);
        soundId_384 = -1;
        ShowNextQueued_4B7730();
    }
}

#define P4B7170 ((TPanel*)this)
#define RGB_4B7170(r, g, b) ((unsigned long)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) \
                                             | (((unsigned long)(unsigned char)(b)) << 16)))
MATCH_FUNC(0x4B7170)
void C_cluster_4B7720::Draw_4B7170()
{
    if (!P4B7170->render_area_20 || !P4B7170->visible_70 || !P4B7170->active_6c || !hasText_2fc)
    {
        P4B7170->need_redraw_38 = 0;
        return;
    }
    P4B7170->BeginDraw_28(0);
    if (field_370 && drawArea_334)
    {
        if (P4B7170->need_restore_f7)
        {
            RenderToImageBuffer_4B7850();
            P4B7170->need_restore_f7 = 0;
        }
        else
        {
            drawArea_334->SetMode_460EC0(1, 1);
            drawArea_334->Blt_460880((TDrawArea*)P4B7170->render_area_20, blitX_358, blitY_35c,
                                                 savedRect_348, 1);
            drawArea_334->SetMode_460EC0(0, 1);
        }
    }
    else
    {
        unsigned char pe[4];
        int size[2];
        int rc[4];
        char* text = text_fc;
        if (*text && P4B7170->render_area_20->GetDC_45FE50("pnl_msg::draw"))
        {
            SelectClipRgn(P4B7170->render_area_20->DC_38, P4B7170->clip_rgn_8c);
            int oldFont = SelectObject(P4B7170->render_area_20->DC_38, font_308);
            unsigned long color;
            unsigned long shadow;
            if (playerColors_318)
            {
                GetPaletteEntries(*(void**)((char*)g_game_6645c4->drawSystem_68 + 8), color_314, 1, pe);
                color = RGB_4B7170(pe[0], pe[1], pe[2]);
                GetPaletteEntries(*(void**)((char*)g_game_6645c4->drawSystem_68 + 8), shadow_315, 1, pe);
                shadow = RGB_4B7170(pe[0], pe[1], pe[2]);
            }
            else
            {
                color = textColor_31c;
                shadow = shadowColor_320;
            }
            if (state_f8 == 2)
            {
                SetBkColor(P4B7170->render_area_20->DC_38, 0);
                SetBkMode(P4B7170->render_area_20->DC_38, 2);
            }
            else
                SetBkMode(P4B7170->render_area_20->DC_38, 1);
            int x = P4B7170->rect_l_90 + 1;
            int y = P4B7170->rect_t_94 + 1;
            int w = P4B7170->width_14 - 2;
            int h = P4B7170->height_18 - 2;
            GetTextExtentPoint32A(P4B7170->render_area_20->DC_38, text, strlen(text), size);
            unsigned int fmt;
            if (state_f8 == 1)
                fmt = 0x21;
            else if (state_f8 == 5)
                fmt = 0x22;
            else
            {
                GetTextExtentPoint32A(P4B7170->render_area_20->DC_38, text, strlen(text), size);
                if (wordBreak_32c && size[0] > w)
                    fmt = 0x10;
                else
                    fmt = 0x20;
                if (hAlign_324 == 4)
                    fmt |= 1;
                else if (hAlign_324 == 3)
                    fmt |= 2;
                if (vAlign_328 == 4)
                    fmt |= 4;
                else if (vAlign_328 == 1)
                    fmt |= 8;
            }
            SetTextColor(P4B7170->render_area_20->DC_38, shadow);
            SetRect(rc, x - 1, y - 1, (x + w) - 2, (y + h) - 2);
            DrawTextA(P4B7170->render_area_20->DC_38, text, -1, rc, fmt);
            SetRect(rc, x - 1, y + 1, (x + w) - 2, (y + h));
            DrawTextA(P4B7170->render_area_20->DC_38, text, -1, rc, fmt);
            SetRect(rc, x + 1, y - 1, (x + w), (y + h) - 2);
            DrawTextA(P4B7170->render_area_20->DC_38, text, -1, rc, fmt);
            SetRect(rc, x + 1, y + 1, (x + w), (y + h));
            DrawTextA(P4B7170->render_area_20->DC_38, text, -1, rc, fmt);
            SetTextColor(P4B7170->render_area_20->DC_38, color);
            SetRect(rc, x, y, (x + w) - 1, (y + h) - 1);
            DrawTextA(P4B7170->render_area_20->DC_38, text, -1, rc, fmt);
            SelectObject(P4B7170->render_area_20->DC_38, oldFont);
            SelectClipRgn(P4B7170->render_area_20->DC_38, 0);
            P4B7170->render_area_20->ReleaseDC_45FEA0("pnl_msg::draw");
        }
    }
    P4B7170->EndDraw_2C();
}
#undef P4B7170
#undef RGB_4B7170

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4B75E0)
void TMessagePanel::GetRect_4B75E0(int* out)
{
    if (drawArea_334 && render_area_20 && this->visible_70 && this->active_6c
        && hasText_2fc)
        *(TRect*)out = *(TRect*)((char*)this + 0x358);
    else
        *(TRect*)out = *(TRect*)((char*)this + 0x90);
}
#endif

#define P4B7170 ((TPanel*)this)
#define RGB_4B7170(r, g, b) ((unsigned long)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) \
                                             | (((unsigned long)(unsigned char)(b)) << 16)))
// 0x4B7650 — pnl_msg vtable slot +0x4C (idle tick). While the panel is
// active (+0x6C, +0x2FC) with no pending id and in state 1/3/4, fire 0x4B70F0
// once the +0x300/+0x304 timer expires. With a pending id at +0x384, poll the
// g_game_6645c4+0x90 object once per second: if 0x5217F0 rejects the id, release
// it through 0x521470 and clear it; a cleared id runs 0x4B7730.
MATCH_FUNC(0x4B7650)
int C_cluster_4B7720::Tick_4B7650()
{
    if (active_6c != 0 && hasText_2fc != 0 && soundId_384 == -1)
    {
        int s = state_f8;
        if (s == 1 || s == 3 || s == 4)
        {
            if ((int)(timeGetTime() - timerStart_300) >= timerPeriod_304)
                Hide_4B70F0();
        }
    }
    if (soundId_384 != -1)
    {
        unsigned long t = timeGetTime();
        if (t - lastPoll_388 >= 1000)
        {
            lastPoll_388 = t;
            TSound_Driver* o = g_game_6645c4->soundManager_90;
            if (o != 0)
            {
                if (o->IsPlaying_5217F0(soundId_384) != 0)
                    goto check;
                o->Release_521470(soundId_384);
            }
            soundId_384 = -1;
        check:
            if (soundId_384 == -1)
                ShowNextQueued_4B7730();
        }
    }
    return 0;
}
#undef P4B7170
#undef RGB_4B7170

#define P4B7170 ((TPanel*)this)
#define RGB_4B7170(r, g, b) ((unsigned long)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) \
                                             | (((unsigned long)(unsigned char)(b)) << 16)))
MATCH_FUNC(0x4B7720)
int C_cluster_4B7720::GetQueueTime_4B7720()
{
    char* p = ((char *)this->queue_38c);
    if (p != 0)
        return *(int*)p;
    return 0;
}
#undef P4B7170
#undef RGB_4B7170

#define P4B7170 ((TPanel*)this)
#define RGB_4B7170(r, g, b) ((unsigned long)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) \
                                             | (((unsigned long)(unsigned char)(b)) << 16)))
// 0x4B7730 — of this panel and its two siblings (+0x390/+0x394), show the
// queued message that is due first (smallest non-zero due time) via 0x4B77B0.
MATCH_FUNC(0x4B7730)
void C_cluster_4B7720::ShowNextQueued_4B7730()
{
    unsigned int best = 0;
    C_cluster_4B7720* who = 0;
    unsigned int t;
    if (queue_38c) {
        t = GetQueueTime_4B7720();
        if (t > 0) {
            best = t;
            who = this;
        }
    }
    if (sibling1_390) {
        t = sibling1_390->GetQueueTime_4B7720();
        if (t > 0 && (best == 0 || t < best)) {
            who = sibling1_390;
            best = t;
        }
    }
    if (sibling2_394) {
        t = sibling2_394->GetQueueTime_4B7720();
        if (t > 0 && (best == 0 || t < best))
            who = sibling2_394;
    }
    if (who)
        who->ShowQueued_4B77B0();
}
#undef P4B7170
#undef RGB_4B7170

#define P4B7170 ((TPanel*)this)
#define RGB_4B7170(r, g, b) ((unsigned long)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) \
                                             | (((unsigned long)(unsigned char)(b)) << 16)))
// 0x4B77B0 — pop the first queued message: hide the current one (0x4B70F0),
// show the queued one through 0x4B6C60, unlink and free it.
MATCH_FUNC(0x4B77B0)
void C_cluster_4B7720::ShowQueued_4B77B0()
{
    if (!queue_38c)
        return;
    Hide_4B70F0();
    T4B77B0Msg* q = queue_38c;
    M_4B6C60(q->state_04, q->text_08, q->color_23c, q->shadow_23d, q->font_230,
             q->field_234, q->field_238, q->field_22c, q->text_208, q->field_228);
    q = queue_38c;
    queue_38c = q->next_240;
    free_5F90B0(q);
}
#undef P4B7170
#undef RGB_4B7170

#define P4B7170 ((TPanel*)this)
#define RGB_4B7170(r, g, b) ((unsigned long)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) \
                                             | (((unsigned long)(unsigned char)(b)) << 16)))
MATCH_FUNC(0x4B7830)
int S4BGetBulk::Get_4B7830()
{
    return *(int*)((char*)this + 0x300);
}
#undef P4B7170
#undef RGB_4B7170

#define P4B7170 ((TPanel*)this)
#define RGB_4B7170(r, g, b) ((unsigned long)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) \
                                             | (((unsigned long)(unsigned char)(b)) << 16)))
MATCH_FUNC(0x4B7840)
void S4BSetBulk::SetInt_4B7840(int v)
{
    *(int*)((char*)this + 0x300) = v;
}
#undef P4B7170
#undef RGB_4B7170

#define P4B7170 ((TPanel*)this)
#define RGB_4B7170(r, g, b) ((unsigned long)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) \
                                             | (((unsigned long)(unsigned char)(b)) << 16)))
#define A4B7850 ((TDrawArea*)drawArea_334)
#define DC4B7850 ((void*)((TDrawArea*)drawArea_334)->DC_38)
// W5-06: the orig `lea edi,[esi+0xfc]` is the strlen text pointer hoisted to
// the top; a `char* text = text_fc` local is split into low-prio pieces
// (ralog) and changes nothing (231).
// W9-9: `if (!strlen(text_fc))` hoists the lea but emits a real scasb (243);
// a `char* t` used only for strlen is copy-propagated away (231). The orig
// lea sits between the text load and its test: a hoisted address, source
// shape unknown. Recommend park.
// WIP: 131 instructions differ (was 140; permute: swapped y/x declarations, swapped h with y/x decl order; cleaned pads). Left: register/scheduling differences.
WIP_FUNC(0x4B7850)
int C_cluster_4B7720::RenderToImageBuffer_4B7850()
{
    if (!drawArea_334)
        return 0;
    int* clip = imageRect_338;
    A4B7850->Fill_460360(clip, 1);
    if (!text_fc[0])
    {
        SetRect(savedRect_348, 0, 0, 1, 1);
        SetRect(&blitX_358, P4B7170->rect_l_90, P4B7170->rect_t_94, P4B7170->rect_l_90 + 1, P4B7170->rect_t_94 + 1);
        field_370 = 1;
        return 1;
    }
    if (!A4B7850->GetDC_45FE50("pnl_msg::render_to_image_buffer"))
        return 0;
    unsigned char pe[4];
    int size[2];
    int rc[4];
    A4B7850->SetClipRect_460660(clip);
    SelectClipRgn(DC4B7850, field_330);
    int oldFont = SelectObject(DC4B7850, font_308);
    unsigned long color;
    unsigned long shadow;
    if (playerColors_318)
    {
        GetPaletteEntries(*(void**)((char*)g_game_6645c4->drawSystem_68 + 8), color_314, 1, pe);
        color = RGB_4B7170(pe[0], pe[1], pe[2]);
        GetPaletteEntries(*(void**)((char*)g_game_6645c4->drawSystem_68 + 8), shadow_315, 1, pe);
        shadow = RGB_4B7170(pe[0], pe[1], pe[2]);
    }
    else
    {
        color = textColor_31c;
        shadow = shadowColor_320;
    }
    if (state_f8 == 2)
    {
        SetBkColor(DC4B7850, 0);
        SetBkMode(DC4B7850, 2);
    }
    else
        SetBkMode(DC4B7850, 1);
    int w = P4B7170->width_14 - 2;
    int y = imageRect_338[1] + 1;
    int x = clip[0] + 1;
    int h = P4B7170->height_18 - 2;
    if (!GetTextExtentPoint32A(DC4B7850, text_fc, strlen(text_fc), size))
    {
        SetRect(rc, x - 1, y - 1, (x + w) - 2, (y + h) - 2);
        SetRect(savedRect_348, 0, 0, 1, 1);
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
        if (state_f8 == 1)
        {
            fmt = 0x21;
            ox = ((P4B7170->width_14 - tw) >> 1) - 1;
        }
        else if (state_f8 == 5)
        {
            fmt = 0x22;
            ox = P4B7170->width_14 - tw - 1;
            oy = 0;
        }
        else
        {
            int fit;
            if (wordBreak_32c && cx > w)
            {
                th = P4B7170->height_18;
                tw = P4B7170->width_14;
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
            if (hAlign_324 == 4)
            {
                fmt |= 1;
                if (fit)
                    ox = ((P4B7170->width_14 - tw) >> 1) - 1;
            }
            else if (hAlign_324 == 3)
            {
                fmt |= 2;
                if (fit)
                    ox = P4B7170->width_14 - tw - 1;
            }
            else if (fit)
                ox = 0;
            if (vAlign_328 == 4)
            {
                fmt |= 4;
                if (fit)
                {
                    oy = ((P4B7170->height_18 - th) >> 1) - 1;
                    if (oy < 0)
                        oy = 0;
                }
            }
            else if (vAlign_328 == 1)
            {
                fmt |= 8;
                if (fit)
                {
                    oy = P4B7170->height_18 - th - 1;
                    if (oy < 0)
                        oy = 0;
                }
            }
            else if (fit)
                oy = 0;
        }
        if (ox < 0)
            ox = 0;
        savedRect_348[0] = ox;
        savedRect_348[1] = oy;
        savedRect_348[2] = ox + tw;
        savedRect_348[3] = oy + th;
        if (savedRect_348[2] > imageRect_338[2])
            savedRect_348[2] = imageRect_338[2];
        if (savedRect_348[3] > imageRect_338[3])
            savedRect_348[3] = imageRect_338[3];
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
            TShape* s = (TShape*)field_374;
            TShapeRow* r = &s->rows_10[field_37c];
            s->Draw_51EFF0(A4B7850, r->hotspot_x_18 - r->width_10 + savedRect_348[0] - 4,
                           r->hotspot_y_1c + savedRect_348[1] + 6, field_37c, 0);
            savedRect_348[0] += -4 - r->width_10;
        }
        if (field_378)
        {
            TShape* s = (TShape*)field_378;
            TShapeRow* r = &s->rows_10[field_380];
            s->Draw_51EFF0(A4B7850, r->hotspot_x_18 - r->width_10 + savedRect_348[0] - 4,
                           r->hotspot_y_1c + savedRect_348[1] + 6, field_380, 0);
            savedRect_348[0] += -4 - r->width_10;
        }
        field_370 = 1;
    }
    SelectObject(DC4B7850, oldFont);
    SelectClipRgn(DC4B7850, 0);
    A4B7850->ReleaseDC_45FEA0("pnl_msg::render_to_image_buffer");
    blitX_358 = P4B7170->rect_l_90 + savedRect_348[0];
    blitY_35c = savedRect_348[1] + P4B7170->rect_t_94;
    blitRight_360 = savedRect_348[2] + P4B7170->rect_l_90;
    blitBottom_364 = savedRect_348[3] + P4B7170->rect_t_94;
    return field_370;
}
#undef P4B7170
#undef RGB_4B7170
#undef A4B7850
#undef DC4B7850

#ifndef MATCHED_NATIVE
// 0x4B7EE0 — set the message (a1) with its two parameters; on change mark
// dirty (+0xF7) and redraw (slot +0x20).
MATCH_FUNC(0x4B7EE0)
void TMessagePanel::SetText_4B7EE0(int a1, int a2, int a3)
{
    if (msgId_308 != a1)
    {
        msgId_308 = a1;
        msgParam1_30c = a2;
        msgParam2_310 = a3;
        need_restore_f7 = 1;
        this->SetRedraw_20(1);
    }
}
#endif
