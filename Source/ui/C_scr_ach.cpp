#include "C_scr_ach.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "ui/T51E7F0Entry.hpp"
#include "game/C_global_66451C.hpp"
#include "ui/C_scr_game.hpp"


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

// 0x4D0AF0 — achievements screen destructor: stop the end music, drop the
// yes/no dialog, delete the six shapes (+0xC64..+0xC78), release the child
// panels (0x4A2120), mark the screen dead and run the screen base dtor
// 0x4B9B50. Written as an address-suffixed dtor view (like 0x4D5920).
class B4D0AF0 {
public:
    virtual void vslot_00(int a1);
    ~B4D0AF0();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0xdc - 4];
    int field_dc;                 // +0xDC
    char pad_e0[0x824 - 0xe0];
};
class C_scr_ach_4D0AF0 : public B4D0AF0 {
public:
    virtual void vslot_00(int a1);
    ~C_scr_ach_4D0AF0();
    void StopMusic_4D3A70();
    void* field_824;              // +0x824
    void* field_828;              // +0x828
    void* field_82c;              // +0x82C
    char pad_830[0xab0 - 0x830];
    void* field_ab0[6];           // +0xAB0 page tabs
    void* field_ac8;              // +0xAC8
    void* field_acc;              // +0xACC
    void* field_ad0[8][8];        // +0xAD0
    void* field_bd0[8];           // +0xBD0
    void* field_bf0[8];           // +0xBF0
    void* field_c10;              // +0xC10
    void* field_c14[8];           // +0xC14
    void* field_c34;              // +0xC34
    void* field_c38[8];           // +0xC38
    void* field_c58;              // +0xC58
    void* field_c5c;              // +0xC5C
    void* field_c60;              // +0xC60
    T51E7F0Entry* field_c64;      // +0xC64
    T51E7F0Entry* field_c68;      // +0xC68
    T51E7F0Entry* field_c6c;      // +0xC6C
    T51E7F0Entry* field_c70;      // +0xC70
    T51E7F0Entry* field_c74;      // +0xC74
    T51E7F0Entry* field_c78;      // +0xC78
    char pad_c7c[0xc90 - 0xc7c];
    void* field_c90;              // +0xC90
    void* field_c94;              // +0xC94
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4D0AF0)
C_scr_ach_4D0AF0::~C_scr_ach_4D0AF0()
{
    int i;
    int j;

    StopMusic_4D3A70();
    g_66EA48.M_49F960("YesNoDialog");
    if (field_c64)
    {
        delete field_c64;
        field_c64 = 0;
    }
    if (field_c68)
    {
        delete field_c68;
        field_c68 = 0;
    }
    if (field_c6c)
    {
        delete field_c6c;
        field_c6c = 0;
    }
    if (field_c70)
    {
        delete field_c70;
        field_c70 = 0;
    }
    if (field_c78)
    {
        delete field_c78;
        field_c78 = 0;
    }
    if (field_c74)
    {
        delete field_c74;
        field_c74 = 0;
    }
    Destroy_4A2120(&field_acc);
    Destroy_4A2120(&field_ac8);
    Destroy_4A2120(&field_824);
    Destroy_4A2120(&field_828);
    Destroy_4A2120(&field_82c);
    Destroy_4A2120(&field_c58);
    if (field_c90)
        Destroy_4A2120(&field_c90);
    Destroy_4A2120(&field_c94);
    Destroy_4A2120(&field_c60);
    for (i = 0; i < 6; i++)
        Destroy_4A2120(&field_ab0[i]);
    for (i = 0; i < 8; i++)
    {
        Destroy_4A2120(&field_bf0[i]);
        Destroy_4A2120(&field_c14[i]);
        for (j = 0; j < 8; j++)
            Destroy_4A2120(&field_ad0[i][j]);
    }
    for (i = 0; i < 8; i++)
        Destroy_4A2120(&field_bd0[i]);
    Destroy_4A2120(&field_c10);
    Destroy_4A2120(&field_c5c);
    Destroy_4A2120(&field_c34);
    for (i = 0; i < 8; i++)
        Destroy_4A2120(&field_c38[i]);
    field_dc = -1;
}
#endif

class T4D2DB0Snd {
public:
    void M_520A80(int a1);
    void M_520BA0();
    int M_520C40();
};

// 0x4D2DB0 — slot +0x48 input dispatcher: on a click, find the page tab under
// the pointer, open that page (0x4D0D60) and play the click sound.
// WIP (register allocation, ~120 diff lines): orig keeps y in ebx, the row
// loop counter in ebp and loads x lazily (stack in the loop, edi after it);
// ours gives x/y ebx/ebp and spills the counter. Tried: do-while, an inline
// helper for the row loop, permute.py --climb 8 (no gain).
WIP_FUNC(0x4D2DB0)
int C_scr_ach::M_4D2DB0(char a1, int a2, int a3, int a4, int a5)
{
    if (a1 == 1)
    {
        int i;
        for (i = 0; i < 8; i++)
        {
            if (field_bd0[i]->slot_51(a2, a3))
                break;
        }
        if (field_ab0[0]->slot_51(a2, a3))
            M_4D0D60(1);
        else if (field_ab0[1]->slot_51(a2, a3))
            M_4D0D60(2);
        else if (field_ab0[2]->slot_51(a2, a3))
            M_4D0D60(3);
        else if (field_ab0[3]->slot_51(a2, a3))
            M_4D0D60(4);
        else if (field_ab0[4]->slot_51(a2, a3))
            M_4D0D60(5);
        else if (field_ab0[5]->slot_51(a2, a3))
        {
            M_4D0D60(6);
            if (field_C7C)
            {
                if (((T4D2DB0Snd*)field_C7C)->M_520C40())
                    ((T4D2DB0Snd*)field_C7C)->M_520BA0();
                ((T4D2DB0Snd*)field_C7C)->M_520A80(1);
            }
            goto done;
        }
        else
            goto done;
        if (field_C7C)
        {
            if (((T4D2DB0Snd*)field_C7C)->M_520C40())
                ((T4D2DB0Snd*)field_C7C)->M_520BA0();
            ((T4D2DB0Snd*)field_C7C)->M_520A80(1);
        }
    }
done:
    return M_4A3370(a1, a2, a3, a4, a5);
}

MATCH_FUNC(0x4D2EF0)
int C_scr_ach::M_4D2EF0(void* who, int code, int a3, int a4)
{
    if (code == 1)
    {
        if (who == field_c60)
        {
            StopMusic_4D3A70();
            g_6645c4->M_41F5F0();
            return 1;
        }
        if (who == field_ab0[6])
        {
            switch (field_7ec)
            {
            case 1:
                if (g_6645c4->Get9A9_4217B0() == 1 && g_6645c4->field_B3C == 0)
                    g_6645c4->Hook_41F730(0, 0);
            case 2:
                g_66EA48.M_49F770("Blank Screen", 0);
                g_6645c4->M_421F20();
                g_66EA48.M_49F770("Game Screen", 0);
                break;
            case 3:
                StopMusic_4D3A70();
                g_6645c4->M_41F5F0();
                break;
            case 4:
            case 5:
                StopMusic_4D3A70();
                g_6645c4->M_5B5360();
                break;
            }
            g_66EA48.M_49F960("Achievements Screen");
            return 1;
        }
        if (who == field_acc)
        {
            C_scr_game* game = (C_scr_game*)g_66EA48.M_49F630("Game Screen");
            if (game && game->M_4E85F0())
            {
                g_6645c4->slot03_41BC00(5);
                g_664520->M_428460(0x17cb);
                return 1;
            }
            g_6645c4->M_5B55A0();
            return 1;
        }
    }
    return M_4A6360(who, code, a3, a4);
}

MATCH_FUNC(0x4D3070)
int C_scr_ach::M_4D3070()
{
    if (!g_6645c4->field_200)
        g_6645c4->Hook_421EC0();
    if (!field_c98 && field_78 && field_7e4)
        PlayMusic_4D3970();
    return Sub_4A1160();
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

class T4D3870Keys {
public:
    int Find_472FB0(int row, int value, unsigned char f8, unsigned char f9,
                    unsigned char fa);
};

MATCH_FUNC(0x4D3870)
int C_scr_ach::Key_4D3870(int key, int a2, int alt, int ctrl, int shift)
{
    if (((T4D3870Keys*)g_6645c4->Get_5BC9B0())->Find_472FB0(1, key, ctrl, alt, shift) != 0x2c)
    {
        if (key == 0x1b)
        {
            if (!field_7e4)
            {
                if (g_6645c4->Get9A9_4217B0() == 1 && g_6645c4->field_B3C == 0)
                    g_6645c4->Hook_41F730(0, 0);
                g_66EA48.M_49F770("Blank Screen", 0);
                g_6645c4->M_421F20();
                g_66EA48.M_49F770("Game Screen", 0);
            }
            else
            {
                StopMusic_4D3A70();
                g_6645c4->M_5B5360();
            }
        }
        else
            return 0;
    }
    else
    {
        if (field_7e4)
        {
            StopMusic_4D3A70();
            g_6645c4->M_5B5360();
        }
        else
        {
            if (g_6645c4->Get9A9_4217B0() == 1 && g_6645c4->field_B3C == 0)
                g_6645c4->Hook_41F730(0, 0);
            g_66EA48.M_49F770("Blank Screen", 0);
            g_6645c4->M_421F20();
            g_66EA48.M_49F770("Game Screen", 0);
        }
    }
    g_66EA48.M_49F960("Achievements Screen");
    return 1;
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

MATCH_FUNC(0x4D3A70)
void C_scr_ach::StopMusic_4D3A70()
{
    field_c84 = g_6645c4->field_90;
    if (field_c84)
    {
        field_c84->M_521720(g_6645c4->field_10);
        field_c84->M_521470(g_6645c4->field_10);
        g_6645c4->field_10 = -1;
        field_c84->M_521720(g_6645c4->field_14);
        field_c84->M_521470(g_6645c4->field_14);
        g_6645c4->field_14 = -1;
    }
    field_c98 = 0;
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

MATCH_FUNC(0x4D3C30)
int C_scr_ach::M_4D3C30()
{
    if (field_c80 != -1)
        field_C7C = g_6645c4->Hook_41F6E0(field_c80);
    return Sub_4A22A0();
}
