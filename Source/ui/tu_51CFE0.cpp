#include "ptrint.h"
#include "C_vt62694C.hpp"
#include "globals.hpp"
#include "crt/crt_callees.hpp"

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.

// 0x51CFE0 / 0x51D380 — screen ctor / dtor (vtable 0x62694C, "scr_stms"):
// a text panel at +0x7E4 and 20 list rows at +0x7E8. Written as
// address-suffixed views over a local vptr-carrying screen base (ctor 0x4B9B30
// / dtor 0x4B9B50) so the vtable and EH-state stores are compiler-emitted.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "globals.hpp"
class P51CFE0;
class B51CFE0 {
public:
    virtual void Delete_00(int a1);
    B51CFE0(char* name);          // 0x4B9B30
    ~B51CFE0();                   // 0x4B9B50
    int M_4B9B60(PTRINT a1, char* a2, int a3, int a4);
    void SetInt_4A39E0(int v);
    void SetF8_4A3410(int a, int b);
    int M_4A4830(void* parent, P51CFE0** out, char* text, int x, int y, int w, int h,
                 int font, int a9, int a10, int a11);
    int M_4A4570(void* parent, P51CFE0** out, char* text, int x, int y, int w, int h,
                 int font, int a9, int a10, int a11);
    void Destroy_4A2120(void* slot);
    char pad_04[0xdc - 4];
    int error_dc;                 // +0xDC error flag
    char pad_e0[0x7e4 - 0xe0];
};
class C_vt62694C_51CFE0 : public B51CFE0 {
public:
    virtual void Delete_00(int a1);
    C_vt62694C_51CFE0(char* name, char* text, PTRINT a3, int a4, int show);
    P51CFE0* text_7e4;            // +0x7E4
    P51CFE0* rows_7e8[20];        // +0x7E8
    void Refresh_51D500();
};
class C_vt62694C_51D140 : public B51CFE0 {
public:
    virtual void Delete_00(int a1);
    C_vt62694C_51D140(char* name, char* text, char* pic, int picId, int show);
    P51CFE0* text_7e4;            // +0x7E4
    P51CFE0* rows_7e8[20];        // +0x7E8
    void Refresh_51D500();
};
class C_vt62694C_51D380 : public B51CFE0 {
public:
    virtual void Delete_00(int a1);
    ~C_vt62694C_51D380();
    P51CFE0* text_7e4;            // +0x7E4
    P51CFE0* rows_7e8[20];        // +0x7E8
};

MATCH_FUNC(0x51CFE0)
C_vt62694C_51CFE0::C_vt62694C_51CFE0(char* name, char* text, PTRINT a3, int a4, int show)
    : B51CFE0(name)
{
    text_7e4 = 0;
    for (int i = 0; i < 20; i++)
        rows_7e8[i] = 0;
    PTRINT dd = g_game_6645c4->drawArea_6C;
    if (!M_4B9B60(dd, "scr_stms", 0xc3a5, 0)) {
        error_dc = 1;
        return;
    }
    SetInt_4A39E0(0);
    SetF8_4A3410(0x280, 0x1e0);
    if (show) {
        M_4A4830(this, &text_7e4, text, 0x28, 0x28, 0x1cc, 0x190, 4, 1, 1, 1);
        for (int k = 0; k < 20; k++)
            if (!M_4A4830(this, &rows_7e8[k], g_str_empty_662BE0, 0x1a4, k * 0x14 + 0x53, 0xdc, 0x14, 0xb, 0, 0, 0))
                return;
        Refresh_51D500();
    } else {
        M_4A4830(this, &text_7e4, text, 0x28, 0x28, 0x230, 0x190, 4, 1, 1, 1);
    }
}
#endif

class Td51d380 {
public:
    void Other_51d380();
};
MATCH_FUNC(0x51D120)
C_vt62694C* C_vt62694C::D_51D120(int flags)
{
    ((Td51d380*)this)->Other_51d380();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

// 0x51D140 — second screen ctor: background picture `pic`/`picId`, else the
// current screen's (unless it is the "Achievements Screen"), else "scr3"
// (0xC385) or "scr2" (0xC384) by 0x4217C0; full-width text, optional rows.
#ifndef MATCHED_NATIVE
#include "ui/C_cluster_49F630.hpp"
#include "ui/S4AGetBulk.hpp"
#include <string.h>
#pragma intrinsic(strcpy)
MATCH_FUNC(0x51D140)
C_vt62694C_51D140::C_vt62694C_51D140(char* name, char* text, char* pic, int picId, int show)
    : B51CFE0(name)
{
    char buf[260];
    int id;
    text_7e4 = 0;
    for (int i = 0; i < 20; i++)
        rows_7e8[i] = 0;
    S4AGetBulk* cur = (S4AGetBulk*)g_panel_system_66ea48.GetCurrentPanel_49F620();
    if (pic == 0 && picId == -1) {
        if (cur && (PTRINT)cur != (PTRINT)g_panel_system_66ea48.FindPanel_49F630("Achievements Screen")) {
            strcpy(buf, cur->Get_4A3CB0());
            id = cur->Get_4A3CC0();
        } else {
            buf[0] = 0;
        }
    } else {
        strcpy(buf, pic);
        id = picId;
    }
    if (buf[0] == 0) {
        if (g_game_6645c4->Get9AA_4217C0()) {
            strcpy(buf, "scr3");
            id = 0xc385;
        } else {
            strcpy(buf, "scr2");
            id = 0xc384;
        }
    }
    PTRINT dd = g_game_6645c4->drawArea_6C;
    if (!M_4B9B60(dd, buf, id, 0)) {
        error_dc = 1;
        return;
    }
    SetF8_4A3410(0x280, 0x1e0);
    M_4A4570(this, &text_7e4, text, 0x28, 0x28, 0x230, 0x190, 4, 1, 1, 1);
    if (show) {
        for (int k = 0; k < 20; k++)
            if (!M_4A4830(this, &rows_7e8[k], g_str_empty_662BE0, 0x1a4, k * 0x14 + 0x53, 0xdc, 0x14, 0xb, 0, 0, 0))
                return;
        Refresh_51D500();
    }
}
#pragma function(strcpy)
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x51D380)
C_vt62694C_51D380::~C_vt62694C_51D380()
{
    Destroy_4A2120(&text_7e4);
    for (int i = 0; i < 20; i++)
        Destroy_4A2120(&rows_7e8[i]);
}
#endif

// 0x51D400 — show/hide the 20-row list: set the +0x7E4 text, then with
// `show` shrink it (slot +0x158 place, 0x1CC wide), create the 20 rows once
// (panel_ez slot +0x128, 0x14 apart from y 0x53) and activate them before the
// 0x51D500 refresh; otherwise widen the text to 0x230 and deactivate the rows.
#include "ui/C_pnl_txt.hpp"
MATCH_FUNC(0x51D400)
void C_vt62694C::Show_51D400(char* text, char show)
{
    text_7e4->SetTextLines_FC(text, 0);
    if (show) {
        SetChildRect_158(text_7e4, 0x28, 0x28, 0x1cc, 0x190);
        if (rows_7e8[0] == 0) {
            for (int i = 0; i < 20; i++)
                if (!MakeText_128(this, &rows_7e8[i], g_str_empty_662BE0, 0x1a4, i * 0x14 + 0x53, 0xdc, 0x14, 0xb, 0, 0, 0))
                    return;
        }
        for (int i = 0; i < 20; i++)
            rows_7e8[i]->SetActive_14(1);
        Refresh_51D500();
    } else {
        SetChildRect_158(text_7e4, 0x28, 0x28, 0x230, 0x190);
        for (int i = 0; i < 20; i++)
            if (rows_7e8[i])
                rows_7e8[i]->SetActive_14(0);
    }
}

// 0x51D500 — fill the 20 rows with the game-settings summary: hide every row,
// then one "<label>: <value>" line per setting (map type/size, difficulty,
// resources, age, victory, ...), each via sprintf into `out`, row text
// (slot +0xFC) and activate.
#ifndef MATCHED_NATIVE
#include <stdio.h>
#pragma intrinsic(strcpy)
#define ROW51D500() \
    ((TTextPanel*)rows_7e8[row])->SetTextLines_FC(out, 0); \
    rows_7e8[row]->SetActive_14(1); \
    row++
MATCH_FUNC(0x51D500)
void C_vt62694C::Refresh_51D500()
{
    char a[500];
    char out[500];
    char c[500];
    int row;
    TPanel* self = (TPanel*)this;
    for (int i = 0; i < 20; i++)
        rows_7e8[i]->SetActive_14(0);
    if (g_game_6645c4->Get928_421760()) {
        sprintf(out, self->GetString_4A2180(0x25ed), g_game_6645c4->Ptr9A9_4217A0());
        row = 3;
    } else {
        if (g_game_6645c4->Get_5BB140())
            self->Hook_4A2140(0x2617, a, 500);
        else if (g_game_6645c4->Get_5BB150())
            self->Hook_4A2140(0x2619, a, 500);
        else
            self->Hook_4A2140(0x25b5, a, 500);
        sprintf(out, self->GetString_4A2180(0x25ed), a);
        row = 1;
    }
    if (g_game_6645c4->IsZero928_421770()) {
        switch (g_game_6645c4->Get_5BAD70()) {
        case 0: strcpy(a, self->GetString_4A2180(0x2973)); break;
        case 1: strcpy(a, self->GetString_4A2180(0x2974)); break;
        case 2: strcpy(a, self->GetString_4A2180(0x2975)); break;
        case 3: strcpy(a, self->GetString_4A2180(0x2976)); break;
        case 4: strcpy(a, self->GetString_4A2180(0x2977)); break;
        case 5: strcpy(a, self->GetString_4A2180(0x2978)); break;
        }
        sprintf(out, self->GetString_4A2180(0x25da), a);
        ROW51D500();
        switch (g_game_6645c4->Get_5BAEA0()) {
        case 9: strcpy(a, g_game_6645c4->GetStringStatic_020(0x2a7b)); break;
        case 10: strcpy(a, g_game_6645c4->GetStringStatic_020(0x2a7c)); break;
        case 11: strcpy(a, g_game_6645c4->GetStringStatic_020(0x2a7d)); break;
        case 12: strcpy(a, g_game_6645c4->GetStringStatic_020(0x2a7e)); break;
        case 13: strcpy(a, g_game_6645c4->GetStringStatic_020(0x2a7f)); break;
        case 14: strcpy(a, g_game_6645c4->GetStringStatic_020(0x2a80)); break;
        case 15: strcpy(a, g_game_6645c4->GetStringStatic_020(0x2a81)); break;
        case 16: strcpy(a, g_game_6645c4->GetStringStatic_020(0x2a82)); break;
        case 17: strcpy(a, g_game_6645c4->GetStringStatic_020(0x2a83)); break;
        case 18: strcpy(a, g_game_6645c4->GetStringStatic_020(0x2a84)); break;
        case 19: strcpy(a, g_game_6645c4->GetStringStatic_020(0x2a85)); break;
        case 20: strcpy(a, g_game_6645c4->GetStringStatic_020(0x2a86)); break;
        case 21: strcpy(a, g_game_6645c4->GetStringStatic_020(0x2a87)); break;
        case 22: strcpy(a, g_game_6645c4->GetStringStatic_020(0x2a88)); break;
        case 23: strcpy(a, g_game_6645c4->GetStringStatic_020(0x2a89)); break;
        case 24: strcpy(a, g_game_6645c4->GetStringStatic_020(0x2a8a)); break;
        default: strcpy(a, g_game_6645c4->Get_5BAEB0()); break;
        }
        sprintf(out, self->GetString_4A2180(0x25b6), a);
        ROW51D500();
    }
    if (!g_game_6645c4->Get_5BB150()) {
        switch (g_game_6645c4->Get_5BAF50()) {
        case 1:
            strcpy(a, self->GetString_4A2180(0x10e1));
            sprintf(out, self->GetString_4A2180(0x25bc), a);
            ROW51D500();
            break;
        case 7:
            strcpy(a, self->GetString_4A2180(0x10e9));
            sprintf(out, self->GetString_4A2180(0x25be), a, g_game_6645c4->Get_5BAF60() / 10);
            ROW51D500();
            break;
        case 8:
            strcpy(a, self->GetString_4A2180(0x10ea));
            sprintf(out, self->GetString_4A2180(0x25be), a, g_game_6645c4->Get_5BAF60());
            ROW51D500();
            break;
        case 9:
            strcpy(a, self->GetString_4A2180(0x10ec));
            sprintf(out, self->GetString_4A2180(0x25bc), a);
            ROW51D500();
            break;
        default:
            if (g_game_6645c4->IsZero928_421770())
                strcpy(a, self->GetString_4A2180(0x10ec));
            else
                strcpy(a, self->GetString_4A2180(0x10e7));
            sprintf(out, self->GetString_4A2180(0x25bc), a);
            ROW51D500();
            break;
        }
    }
    int v = g_game_6645c4->Get_5BB120();
    if (v == 0)
        self->Hook_4A2140(0x10e7, a, 500);
    else if (v == 1)
        self->Hook_4A2140(0x106e, a, 500);
    else
        self->Hook_4A2140(v + 0x1067, a, 500);
    sprintf(out, self->GetString_4A2180(0x25e4), a);
    ROW51D500();
    v = g_game_6645c4->Get_5BB110();
    if (v == 0)
        self->Hook_4A2140(0x10e7, a, 500);
    else
        self->Hook_4A2140(v + 0x25e5, a, 500);
    sprintf(out, self->GetString_4A2180(0x25e5), a);
    ROW51D500();
    if (g_game_6645c4->Get_5BB0F0())
        self->Hook_4A2140(0xfa4, a, 500);
    else
        self->Hook_4A2140(0xfa3, a, 500);
    sprintf(out, self->GetString_4A2180(0x25e9), a);
    ROW51D500();
    if (g_game_6645c4->Get_5BAD50())
        strcpy(a, self->GetString_4A2180(0xfa3));
    else
        strcpy(a, self->GetString_4A2180(0xfa4));
    sprintf(out, self->GetString_4A2180(0x25b8), a);
    ROW51D500();
    if (g_game_6645c4->Get_5BB100())
        self->Hook_4A2140(0xfa3, a, 500);
    else
        self->Hook_4A2140(0xfa4, a, 500);
    sprintf(out, self->GetString_4A2180(0x25ec), a);
    ROW51D500();
    if (g_game_6645c4->Get9AA_4217C0()) {
        if (g_game_6645c4->Get9AE_421800())
            strcpy(a, self->GetString_4A2180(0xfa3));
        else
            strcpy(a, self->GetString_4A2180(0xfa4));
        sprintf(out, self->GetString_4A2180(0x25bb), a);
        ROW51D500();
    }
    sprintf(out, self->GetString_4A2180(0x25f0), g_game_6645c4->Get_5BB160());
    ROW51D500();
    if (g_game_6645c4->Get9AA_4217C0()) {
        if (g_game_6645c4->Get9CC_421D20() == 1.0f)
            self->Hook_4A2140(0x332d, c, 500);
        else if (g_game_6645c4->Get9CC_421D20() == 1.5f)
            self->Hook_4A2140(0x332e, c, 500);
        else
            self->Hook_4A2140(0x332f, c, 500);
        if (g_game_6645c4->GetC9_421D50())
            sprintf(out, self->GetString_4A2180(0x2643), c);
        else
            sprintf(out, self->GetString_4A2180(0x2644), c);
        ROW51D500();
        if (g_game_6645c4->GetCA_421D60())
            self->Hook_4A2140(0xfa3, a, 500);
        else
            self->Hook_4A2140(0xfa4, a, 500);
        sprintf(out, self->GetString_4A2180(0x2645), a);
        ROW51D500();
    }
}
#undef ROW51D500
#pragma function(strcpy)
#endif

// 0x51DFC0 — slot +0x64: pass the message to the "MP Setup Screen" while a
// multiplayer game (or its launcher) is active, else to the "Main Menu".
#ifndef MATCHED_NATIVE
#include "ui/C_cluster_49F630.hpp"
#include "game/C_global_66451C.hpp"
#include "game/C_lobby_433550.hpp"
MATCH_FUNC(0x51DFC0)
int C_vt62694C::Msg_51DFC0(unsigned a4, int a5)
{
    TPanel* p = g_panel_system_66ea48.FindPanel_49F630("MP Setup Screen");
    if (p && ((g_comm_handler_664520->IsLobbyLaunched_42DBB0() && g_comm_handler_664520->lobby_15f0->field_17c == 1)
              || g_comm_handler_664520->IsLobbyLaunched_42DBB0()))
        return p->User_64(a4, a5);
    p = g_panel_system_66ea48.FindPanel_49F630("Main Menu");
    if (p)
        return p->User_64(a4, a5);
    return 0;
}
#endif

MATCH_FUNC(0x51E050)
void C_vt62694C::Init_51E050()
{
    ((TribePopUpHelp*)this)->Idle_4A1160();
}
