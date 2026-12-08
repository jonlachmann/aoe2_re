#include "C_scr_ach.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

class Td4d0af0 {
public:
    void Other_4d0af0();
};
class Sd4D0AD0 {
public:
    Sd4D0AD0* D_4D0AD0(int flags);
};
MATCH_FUNC(0x4D0AD0)
Sd4D0AD0* Sd4D0AD0::D_4D0AD0(int flags)
{
    ((Td4d0af0*)this)->Other_4d0af0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// The screen's own virtual slot +0x20 (redraw), reached through a view.
class T4D30E0Vt {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void slot_08(int a1);                               // +0x20
};

// 0x4D30C0 — forward four args to the shared screen input dispatcher 0x4A0CD0
// on the same `this` (ecx passes through; the callee pops the 0x10 args).
class S4A0CD0Fwd {
public:
    int M_4A0CD0(int a1, int a2, int a3, int a4);
};
MATCH_FUNC(0x4D30C0)
int C_scr_ach::M_4D30C0(int a1, int a2, int a3, int a4)
{
    return ((S4A0CD0Fwd*)this)->M_4A0CD0(a1, a2, a3, a4);
}

// 0x4D30E0 — reset the seven page tab labels to white, highlight the chosen
// page's tab (1..7) and redraw.
MATCH_FUNC(0x4D30E0)
void C_scr_ach::SelectPage_4D30E0(int page)
{
    field_ab0[0]->M_4BBA80(0xffffff, 0);
    field_ab0[1]->M_4BBA80(0xffffff, 0);
    field_ab0[2]->M_4BBA80(0xffffff, 0);
    field_ab0[3]->M_4BBA80(0xffffff, 0);
    field_ab0[4]->M_4BBA80(0xffffff, 0);
    field_ab0[5]->M_4BBA80(0xffffff, 0);
    field_ab0[6]->M_4BBA80(0xffffff, 0);
    switch (page)
    {
    case 1:
        field_ab0[0]->M_4BBA80(0x94edfc, 0);
        break;
    case 2:
        field_ab0[1]->M_4BBA80(0x94edfc, 0);
        break;
    case 3:
        field_ab0[2]->M_4BBA80(0x94edfc, 0);
        break;
    case 4:
        field_ab0[3]->M_4BBA80(0x94edfc, 0);
        break;
    case 5:
        field_ab0[4]->M_4BBA80(0x94edfc, 0);
        break;
    case 6:
        field_ab0[5]->M_4BBA80(0x94edfc, 0);
        break;
    case 7:
        field_ab0[6]->M_4BBA80(0x94edfc, 0);
        break;
    }
    ((T4D30E0Vt*)this)->slot_08(1);
}

// 0x4D3970 — start the end-of-game music once: the victory stream (won2 for
// game-over kinds 0x64/0x65, else won1) or the defeat stream, each loaded on
// first use into the app's +0x10/+0x14.
MATCH_FUNC(0x4D3970)
void C_scr_ach::PlayMusic_4D3970()
{
    if (field_c98 == 0)
    {
        field_c84 = g_6645c4->field_90;
        if (field_c84)
        {
            if (g_6645c4->M_41F840()->field_a2 == 1)
            {
                if (g_6645c4->field_10 == -1)
                {
                    char k = g_6645c4->field_41c->game_over_2a;
                    if (k == 0x64 || k == 0x65)
                        g_6645c4->field_10 = field_c84->M_521090((int)"stream\\won2.mp3", 0, 0, 6);
                    else
                        g_6645c4->field_10 = field_c84->M_521090((int)"stream\\won1.mp3", 0, 0, 6);
                }
                field_c84->M_5215F0(g_6645c4->field_10);
            }
            else
            {
                if (g_6645c4->field_14 == -1)
                    g_6645c4->field_14 = field_c84->M_521090((int)"stream\\lost.mp3", 0, 0, 6);
                field_c84->M_5215F0(g_6645c4->field_14);
            }
        }
        field_c98 = 1;
    }
}

// 0x4D3B00 — the colour pair of achievement row `index` (0..7; white
// otherwise).
MATCH_FUNC(0x4D3B00)
void C_scr_ach::GetColors_4D3B00(int index, int* color, int* shadow)
{
    switch (index)
    {
    case 0:
        *color = 0x6b2d0c;
        *shadow = 0x6b2d0c;
        return;
    case 1:
        *color = 0x6096b;
        *shadow = 0x6096b;
        return;
    case 2:
        *color = 0x93406;
        *shadow = 0x93406;
        return;
    case 3:
        *color = 0x313b;
        *shadow = 0x313b;
        return;
    case 4:
        *color = 0x35330b;
        *shadow = 0x35330b;
        return;
    case 5:
        *color = 0x30112a;
        *shadow = 0x30112a;
        return;
    case 6:
        *color = 0x10204;
        *shadow = 0x10204;
        return;
    case 7:
        *color = 0x71828;
        *shadow = 0x71828;
        return;
    }
    *color = 0xffffff;
    *shadow = 0xffffff;
}

MATCH_FUNC(0x4D3C10)
void C_scr_ach::M_4D3C10()
{
    if (field_C7C != 0)
        field_C7C = 0;
    Sub_4A2280();
}
