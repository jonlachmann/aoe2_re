#include "C_scr_cred.hpp"
#include <string.h>

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(void* dc, unsigned long color);
extern "C" __declspec(dllimport) int __stdcall TextOutA(void* dc, int x, int y, const char* s, int n);
extern "C" __declspec(dllimport) int __stdcall SelectClipRgn(void* dc, void* rgn);
extern "C" __declspec(dllimport) void* __stdcall SelectObject(void* dc, void* obj);
extern "C" __declspec(dllimport) int __stdcall SetBkMode(void* dc, int mode);

extern void __cdecl sub_5F90B0(void* p);

// 0x4D6930 — constructor (vtable 0x624770): pnl_txt base ctor 0x4B9F70, scroll
// delay/step from a7/a8, clear the scroll state, set up the list (0x4BA310)
// and, on success, its mode, the credits text (0x4D6A50) and colours.
class SdBase4D6930 {             // local view kept: real base ctor/dtor (0x4B9F70/0x4BA100) for the EH frame
public:
    SdBase4D6930();
    ~SdBase4D6930();
    virtual void Vt_00();
};
class C_scr_cred_4D6930 : public SdBase4D6930 {
public:
    char pad_04[0x138 - 4];
    int field_138;                // +0x138 text colour
    int field_13c;                // +0x13C shadow colour
    char pad_140[0x1a8 - 0x140];
    int field_1a8;                // +0x1A8 finished
    int field_1ac;                // +0x1AC scroll offset
    int field_1b0;                // +0x1B0 last tick
    int field_1b4;                // +0x1B4 tick delay
    int field_1b8;                // +0x1B8 scroll step
    int field_1bc;                // +0x1BC end timer armed
    C_scr_cred_4D6930(int parent, int area, int x, int y, int w, int h, int delay, int step,
                      int f0, int f4, int f8, char* text);
    virtual void Vt_00();
    int M_4BA310(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9,
                 int a10, int a11, int a12, int a13, int a14, int a15, int a16);
    void SetAlign_4BB9E0(int a1, int a2);
    void M_4BBA20(int a1);
    int SetTextResetTimer_4D6A50(char* text);
    void SetTextColors_4BBA80(int a1, int a2);
};
MATCH_FUNC(0x4D6930)
C_scr_cred_4D6930::C_scr_cred_4D6930(int parent, int area, int x, int y, int w, int h, int delay,
                                     int step, int f0, int f4, int f8, char* text)
    : field_1b4(delay), field_1b8(step)
{
    field_1ac = 0;
    field_1b0 = 0;
    field_1a8 = 0;
    field_1bc = 0;
    if (M_4BA310(area, parent, x, y, w, h, f0, f4, f8, 0, 0, 0, 0, 0, 0, 0)) {
        SetAlign_4BB9E0(3, 0);
        M_4BBA20(1);
        SetTextResetTimer_4D6A50(text);
        SetTextColors_4BBA80(field_138, field_13c);
    }
}

#include "ui/C_scr_cred.hpp"
MATCH_FUNC(0x4D6A20)
TRIBE_Panel_Credits* TRIBE_Panel_Credits::D_4D6A20(int flags)
{
    (this)->Dtor_4D6A40();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4D6A40 — install the vtable at 0x624770 then forward.
extern char g_vt_624770;
class TD6A40 {
public:
    void Other_4BA100();
};
MATCH_FUNC(0x4D6A40)
void TRIBE_Panel_Credits::Dtor_4D6A40()
{
    *(void**)this = &g_vt_624770;
    ((TD6A40*)this)->Other_4BA100();
}

// 0x4D6A90 — slot +0x4C idle: every +0x1B4 ms advance the scroll offset by
// +0x1B8 and redraw; once the end timer expired tell the parent (code 1).
MATCH_FUNC(0x4D6A90)
int TRIBE_Panel_Credits::Idle_4D6A90()
{
    if (!tickInterval_1b0)
        tickInterval_1b0 = timeGetTime();
    else
    {
        unsigned long now = timeGetTime();
        if (now - tickInterval_1b0 < (unsigned long)autoScrollUp_1b4)
            return 0;
        lastTick_1ac += autoScrollDown_1b8;
        SetRedraw_20(1);
        tickInterval_1b0 = now;
    }
    if (timerGate_1a8 && parent_40)
        parent_40->Notify_C4(this, 1, 0, 0);
    return M_4A1160();
}

// 0x4D6B20 — slot +0x30 draw: parent background, then every line with its
// shadow in the list font, clipped to the panel.
MATCH_FUNC(0x4D6B20)
void TRIBE_Panel_Credits::Draw_4D6B20()
{
    void* dc;
    void* old;
    short i;

    need_redraw_38 = 0;
    if (render_area_20 && visible_70 && active_6c)
    {
        parent_40->DrawBackground_34(clip_rect_24);
        BeginDraw_28(0);
        dc = (void*)render_area_20->GetDC_45FE50("scr_cred::draw");
        if (dc)
        {
            SelectClipRgn(dc, (void*)clip_rgn_8c);
            old = SelectObject(dc, (void*)font_108);
            SetBkMode(dc, 1);
            for (i = 0; i < lineCount_fc; i++)
                DrawLine_4D6C00((int)dc, i, i, textColor_138, shadowColor_13c);
            SelectObject(dc, old);
            SelectClipRgn(dc, 0);
            render_area_20->ReleaseDC_45FEA0("scr_cred::draw");
        }
        EndDraw_2C();
    }
}

// 0x4D6C00 — draw one credits line: lay it out through the pnl_lst line
// helper, latch the 12 s end timer once the last line is on screen (and flag
// +0x1A8 when it expires), then draw the text with a (-1, +1) shadow.
MATCH_FUNC(0x4D6C00)
void TRIBE_Panel_Credits::DrawLine_4D6C00(int dc, short line, short row, int color, int shadow)
{
    int rect[4];
    int len;
    int x;
    int y;
    int r;
    char* text;

    MeasureRow_4BCBC0(dc, line, row, rect, 0, 0);
    x = rect[0];
    y = height_18 - lastTick_1ac + rect[1];
    if (drawHighlight_1bc && timeGetTime() - field_1c0 > 12000)
        timerGate_1a8 = 1;
    if (y + lineHeight_11c > height_18 + y_10 - 1 || y < y_10)
        return;
    r = row;
    text = (char*)GetLineText_11C(r);
    if (!text)
        return;
    len = strlen(text);
    if (r == lineCount_fc - 1 && drawHighlight_1bc == 0)
    {
        drawHighlight_1bc = 1;
        field_1c0 = timeGetTime();
    }
    SetTextColor((void*)dc, shadow);
    TextOutA((void*)dc, x - 1, y + 1, text, (short)len);
    SetTextColor((void*)dc, color);
    TextOutA((void*)dc, x, y, text, (short)len);
}
