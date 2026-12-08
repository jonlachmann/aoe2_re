#include "C_scr_cred.hpp"
#include <string.h>

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(void* dc, unsigned long color);
extern "C" __declspec(dllimport) int __stdcall TextOutA(void* dc, int x, int y, const char* s, int n);
extern "C" __declspec(dllimport) int __stdcall SelectClipRgn(void* dc, void* rgn);
extern "C" __declspec(dllimport) void* __stdcall SelectObject(void* dc, void* obj);
extern "C" __declspec(dllimport) int __stdcall SetBkMode(void* dc, int mode);

extern void __cdecl sub_5F90B0(void* p);
class Td4d6a40 {
public:
    void Other_4d6a40();
};
class Sd4D6A20 {
public:
    Sd4D6A20* D_4D6A20(int flags);
};
MATCH_FUNC(0x4D6A20)
Sd4D6A20* Sd4D6A20::D_4D6A20(int flags)
{
    ((Td4d6a40*)this)->Other_4d6a40();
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
class S4D6A40 {
public:
    void M_4D6A40();
};
MATCH_FUNC(0x4D6A40)
void S4D6A40::M_4D6A40()
{
    *(void**)this = &g_vt_624770;
    ((TD6A40*)this)->Other_4BA100();
}

// 0x4D6A90 — slot +0x4C idle: every +0x1B4 ms advance the scroll offset by
// +0x1B8 and redraw; once the end timer expired tell the parent (code 1).
MATCH_FUNC(0x4D6A90)
int C_scr_cred::Idle_4D6A90()
{
    if (!field_1b0)
        field_1b0 = timeGetTime();
    else
    {
        unsigned long now = timeGetTime();
        if (now - field_1b0 < (unsigned long)field_1b4)
            return 0;
        field_1ac += field_1b8;
        slot_08(1);
        field_1b0 = now;
    }
    if (field_1a8 && field_40)
        field_40->slot_49(this, 1, 0, 0);
    return M_4A1160();
}

// 0x4D6B20 — slot +0x30 draw: parent background, then every line with its
// shadow in the list font, clipped to the panel.
MATCH_FUNC(0x4D6B20)
void C_scr_cred::Draw_4D6B20()
{
    void* dc;
    void* old;
    short i;

    field_38 = 0;
    if (field_20 && field_70 && field_6c)
    {
        field_40->DrawBackground_34(field_24);
        slot_10(0);
        dc = (void*)field_20->GetDC_45FE50("scr_cred::draw");
        if (dc)
        {
            SelectClipRgn(dc, (void*)field_8c);
            old = SelectObject(dc, (void*)field_108);
            SetBkMode(dc, 1);
            for (i = 0; i < field_fc; i++)
                DrawLine_4D6C00((int)dc, i, i, field_138, field_13c);
            SelectObject(dc, old);
            SelectClipRgn(dc, 0);
            field_20->ReleaseDC_45FEA0("scr_cred::draw");
        }
        slot_11();
    }
}

// 0x4D6C00 — draw one credits line: lay it out through the pnl_lst line
// helper, latch the 12 s end timer once the last line is on screen (and flag
// +0x1A8 when it expires), then draw the text with a (-1, +1) shadow.
MATCH_FUNC(0x4D6C00)
void C_scr_cred::DrawLine_4D6C00(int dc, short line, short row, int color, int shadow)
{
    int rect[4];
    int len;
    int x;
    int y;
    int r;
    char* text;

    M_4BCBC0(dc, line, row, rect, 0, 0);
    x = rect[0];
    y = field_18 - field_1ac + rect[1];
    if (field_1bc && timeGetTime() - field_1c0 > 12000)
        field_1a8 = 1;
    if (y + field_11c > field_18 + field_10 - 1 || y < field_10)
        return;
    r = row;
    text = (char*)slot_71(r);
    if (!text)
        return;
    len = strlen(text);
    if (r == field_fc - 1 && field_1bc == 0)
    {
        field_1bc = 1;
        field_1c0 = timeGetTime();
    }
    SetTextColor((void*)dc, shadow);
    TextOutA((void*)dc, x - 1, y + 1, text, (short)len);
    SetTextColor((void*)dc, color);
    TextOutA((void*)dc, x, y, text, (short)len);
}
