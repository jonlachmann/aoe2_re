// TRIBE_Screen_Campaign_Game — panel_ez screen with vtable 0x624AF4 (87 slots). Deleting dtor
// 0x4E8860 (slot 0) runs the dtor body 0x4E8940.
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "C_vt624AF4.hpp"

// 0x4E8620 — constructor ("Campaign Game Screen", vtable 0x624AF4): screen
// base ctor 0x4B9B30 (EH state 0), reset the fields, load the "cam" screen
// info, then build the title text, the scenario list, the back button (tab
// ring of one) and the hidden +0x978 control. Written as the ctor of an
// address-suffixed view over a local screen base, like 0x4D6120.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
extern char g_vt_624AF4;
class TListPnl4E8620 {           // +0x984 list: slot +0x10C sets the bevel colours
public:
    virtual void Delete_00(); virtual void Setup_04(); virtual void v08(); virtual void v0c();
    virtual void SetColor_10(); virtual void SetActive_14(); virtual void SetPositioning_18(); virtual void v1c();
    virtual void SetRedraw_20(); virtual void RedrawOverlaps_24(); virtual void BeginDraw_28(); virtual void v2c();
    virtual void Draw_30(); virtual void DrawBackground_34(); virtual void DrawOffset_38(); virtual void v3c();
    virtual void DrawOffsetAlt_40(); virtual void Present_44(); virtual void v48(); virtual void v4c();
    virtual void Resize_50(); virtual void Paint_54(); virtual void Key_58(); virtual void v5c();
    virtual void Command_60(); virtual void User_64(); virtual void Timer_68(); virtual void v6c();
    virtual void MouseDown_70(); virtual void MouseMove_74(); virtual void MouseUp_78(); virtual void v7c();
    virtual void Wheel_80(); virtual void OwnWheel_84(); virtual void ExtraButton_88(); virtual void v8c();
    virtual void Move_90(); virtual void LeftDown_94(); virtual void LeftHold_98(); virtual void v9c();
    virtual void va0(); virtual void va4(); virtual void va8(); virtual void vac();
    virtual void vb0(); virtual void vb4(); virtual void vb8(); virtual void vbc();
    virtual void vc0(); virtual void vc4(); virtual void vc8(); virtual void vcc();
    virtual void vd0(); virtual void vd4(); virtual void vd8(); virtual void vdc();
    virtual void ve0(); virtual void ve4(); virtual void ve8(); virtual void vec();
    virtual void vf0(); virtual void vf4(); virtual void vf8(); virtual void vfc();
    virtual void v100(); virtual void v104(); virtual void v108();
    virtual void SetBevel_10C(int style, int c0, int c1, int c2, int c3, int c4, int c5);
};
class TBtn4E8620 {               // +0x974 back button
public:
    char pad_00[0x2a8];
    int hotkey_2a8;
    int hotkeyShift_2ac;
    int hotkeyCtrl_2b0;
    int hotkeyAlt_2b4;
};
class TScr4E8620 {               // local view kept: real screen base ctor/dtor (0x4B9B30/0x4B9B50) for the EH frame
public:
    TScr4E8620(char* name);
    ~TScr4E8620();
    int M_4B9B60(PTRINT dd, char* name, int id, int a4);
    void SetupShadowArea_4A2D50(int force);
    void SetF8_4A3410(int a, int b);
    int M_4A4570(void* parent, void* out, PTRINT a3, int a4, int a5, int a6, int a7, int a8, int a9,
                 int a10, int a11);
    int M_4A4830(void* parent, void* out, char* text, int a4, int a5, int a6, int a7, int a8,
                 int a9, int a10, int a11);
    int M_4A3D40(void* parent, void* out, int a3, int a4, PTRINT a5, int a6, int a7, int a8, int a9,
                 int a10, int a11);
    void SetInt_4A6500(void* list);
    void SetInt_4A6510(int v);
    void M_4A1FF0(TPanel** list, short n);
    void SetCurrChild_4A1DD0(TPanel* child);
    char pad_00[0xdc];
    int error_dc;                 // +0xDC error flag
    char pad_e0[0x328 - 0xe0];
    unsigned char bevel_328[6];   // +0x328 bevel colours
    char pad_32e[0x7e4 - 0x32e];
};
class C_vt624AF4_4E8620 : public TScr4E8620 {
public:
    C_vt624AF4_4E8620();
    void Init_4E8880();
    void M_4E8C40();
    void M_4E8EA0();
    TPanel* title_7e4;            // +0x7E4
    char pad_7e8[0x974 - 0x7e8];
    TBtn4E8620* main_menu_btn_974;            // +0x974
    TPanel* x_btn_978;            // +0x978
    char pad_97c[0x984 - 0x97c];
    TListPnl4E8620* panel_984;        // +0x984
};
#endif

class Td4e8940 {
public:
    void Other_4e8940();
};

// 0x4E8940 — dtor: release the child panels (0x4A2120), then the screen base
// dtor 0x4B9B50 (address-suffixed dtor view, like 0x503E00).

class B4E8940 {
public:
    virtual void vslot_00(int a1);
    ~B4E8940();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x7e4 - 4];
};
class C_vt624AF4_4E8940 : public B4E8940 {
public:
    virtual void vslot_00(int a1);
    ~C_vt624AF4_4E8940();
    void* title_7e4;                  // +0x7E4
    char pad_7e8[0x7fc - 0x7e8];
    void* panel_7fc;                  // +0x7FC
    void* panel_800;                  // +0x800
    void* panel_804;                  // +0x804
    void* panel_808;                  // +0x808
    void* panel_80c;                  // +0x80C
    void* panel_button_810[8];               // +0x810
    char pad_830[0x8d0 - 0x830];
    void* f_8d0[8];               // +0x8D0
    char pad_8f0[0x970 - 0x8f0];
    void* back_btn_970;                  // +0x970
    void* main_menu_btn_974;                  // +0x974
    void* x_btn_978;                  // +0x978
    void* panel_97c;                  // +0x97C
    void* panel_980;                  // +0x980
    void* panel_984;                  // +0x984
    void* panel_988;                  // +0x988
};

// 0x4E8880 — reset the child panel pointers and the eight per-scenario button
// tables, and sync the game object's +0x9BE byte from 0x422320.
#include "sim/C_vt62C1E0.hpp"

// 0x4E8A70 — slot +0xC4 child notify: back opens the mission dialog, main
// menu rebuilds the main menu screen, +0x978 quits through 0x41F5F0, and a
// scenario button (id 1..8) selects that scenario before opening the dialog.
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_vt6251E4.hpp"   // T4E91A0_4E91A0 mission dialog ctor
#include "gfx/T464FD0.hpp"
class T4E8A70Menu {              // local view kept: real ctor (0x4EB4B0) for the new-expression EH state
public:
    T4E8A70Menu();
    char pad_00[0xd2c];
};

// 0x4E8C40 — read the campaign button table: extract resource 'bina' 0xC4A8
// to a temp file, read it whole, split it into up to eight lines and parse
// each line's space-separated numbers into the per-button tables (the last
// four optional), then close and delete the temp file.
#ifndef MATCHED_NATIVE
#include "ui/tu_4BE0F0.hpp"
#endif

// 0x4E8EA0 — build the campaign buttons: map each "cam<n>" campaign file to
// its button n (+0x8B0), then create the eight picture buttons (+0x810) and
// their eight caption texts (+0x8D0) from the table 0x4E8C40 read.
#ifndef MATCHED_NATIVE
#include "sim/C_tpnl_btn.hpp"
#include <stdio.h>
#include <string.h>
#endif

// 0x4E9110 — open the "Game Mission Dialog" and drop the campaign screen.


#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4E8620)
C_vt624AF4_4E8620::C_vt624AF4_4E8620() : TScr4E8620("Campaign Game Screen")
{
    TPanel* list[10];
    *(void**)this = &g_vt_624AF4;
    g_game_6645c4->M_421A50();
    Init_4E8880();
    M_4E8C40();
    PTRINT dd = g_game_6645c4->drawArea_6C;
    if (!M_4B9B60(dd, "cam", 0xc45b, 1)) {
        error_dc = 1;
        return;
    }
    SetupShadowArea_4A2D50(0);
    SetF8_4A3410(0x320, 0x258);
    if (!M_4A4570(this, &title_7e4, 0x2bea, 0x19, 0xc, 0x2ee, 0x25, 1, 1, 0, 0))
        return;
    if (!M_4A4830(this, &panel_984, "", 0x22, 0x162, 0x1c4, 0xbe, 0xb, 0, 0, 1))
        return;
    panel_984->SetBevel_10C(3, bevel_328[0], bevel_328[1], bevel_328[2], bevel_328[3], bevel_328[4],
                        bevel_328[5]);
    SetInt_4A6500(panel_984);
    SetInt_4A6510(1);
    if (!M_4A3D40(this, &main_menu_btn_974, 0x2be9, 0, 0x124, 0x226, 0xc3, 0x25, 0, 0, 0))
        return;
    TBtn4E8620* b = main_menu_btn_974;
    b->hotkey_2a8 = 0x1b;
    b->hotkeyShift_2ac = 0;
    b->hotkeyCtrl_2b0 = 0;
    b->hotkeyAlt_2b4 = 0;
    if (!M_4A3D40(this, &x_btn_978, 0x3ea, 0, 0, 0, 0, 0, -1, -1, 0))
        return;
    x_btn_978->SetPositioning_18(9, 4, 4, 4, 4, 0x11, 0x11, 0x11, 0x11, 0, 0, 0, 0);
    M_4E8EA0();
    ((S4A1E50*)panel_984)->M_4A1E50(1, 0);
    list[0] = (TPanel*)main_menu_btn_974;
    M_4A1FF0(list, 1);
    SetCurrChild_4A1DD0((TPanel*)main_menu_btn_974);
}
#endif

MATCH_FUNC(0x4E8860)
TRIBE_Screen_Campaign_Game* TRIBE_Screen_Campaign_Game::D_4E8860(int flags)
{
    ((Td4e8940*)this)->Other_4e8940();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

MATCH_FUNC(0x4E8880)
void TRIBE_Screen_Campaign_Game::Init_4E8880()
{
    f_7e8 = 0;
    title_7e4 = 0;
    panel_984 = 0;
    panel_988 = 0;
    panel_7fc = 0;
    panel_800 = 0;
    panel_804 = 0;
    panel_808 = 0;
    panel_80c = 0;
    back_btn_970 = 0;
    main_menu_btn_974 = 0;
    x_btn_978 = 0;
    panel_97c = 0;
    panel_980 = 0;
    g_game_6645c4->Set9BE_421C20(g_game_6645c4->Get_422320());
    for (int i = 0; i < 8; i++) {
        panel_button_810[i] = 0;
        a_830[i] = -1;
        a_850[i] = -1;
        a_870[i] = -1;
        a_890[i] = -1;
        a_8f0[i] = -1;
        a_910[i] = -1;
        a_930[i] = -1;
        a_950[i] = -1;
        f_8d0[i] = 0;
    }
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4E8940)
C_vt624AF4_4E8940::~C_vt624AF4_4E8940()
{
    Destroy_4A2120(&title_7e4);
    Destroy_4A2120(&panel_984);
    Destroy_4A2120(&panel_988);
    Destroy_4A2120(&panel_7fc);
    Destroy_4A2120(&panel_800);
    Destroy_4A2120(&panel_804);
    Destroy_4A2120(&panel_808);
    Destroy_4A2120(&panel_80c);
    Destroy_4A2120(&back_btn_970);
    Destroy_4A2120(&main_menu_btn_974);
    Destroy_4A2120(&x_btn_978);
    Destroy_4A2120(&panel_97c);
    Destroy_4A2120(&panel_980);
    for (int i = 0; i < 8; i++)
    {
        Destroy_4A2120(&panel_button_810[i]);
        Destroy_4A2120(&f_8d0[i]);
    }
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4E8A70)
int TRIBE_Screen_Campaign_Game::Notify_4E8A70(TPanel* who, int code, int id1, int id2)
{
    if (who) {
        if (who == back_btn_970 && code == 1) {
            OpenMission_4E9110();
            return 1;
        }
        if (who == main_menu_btn_974 && code == 1) {
            g_game_6645c4->SetByte_5BC9F0(0);
            g_game_6645c4->Hook_421E60();
            new T4E8A70Menu();
            g_panel_system_66ea48.SetCurrentPanel_49F770("Main Menu", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Campaign Game Screen");
            return 1;
        }
        if (who == x_btn_978 && code == 1) {
            g_game_6645c4->SetByte_5BC9F0(0);
            g_game_6645c4->M_41F5F0();
            return 1;
        }
        if ((code == 1 || code == 7) && (unsigned)id1 >= 1 && (unsigned)id1 <= 8) {
            int idx = id1 - 1;
            g_game_6645c4->playerProfile_1C->SelectCampaign_464DB0(scen_8b0[idx]);
            g_game_6645c4->playerProfile_1C->M_464FB0(idx + 1);
            g_game_6645c4->SetByte_5B4550((unsigned char)(idx + 1));
            SetRedraw_20(1);
            g_game_6645c4->M_41F8A0();
            OpenMission_4E9110();
            return 1;
        }
    }
    return M_4A6360((class T4A6360Panel*)who, code, id1, id2);
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4E8C40)
void TRIBE_Screen_Campaign_Game::M_4E8C40()
{
    char path[260];
    char* lines[8];
    void* fp;
    int k;
    void* tmp;
    char* buf;
    char nl[2] = "\n";
    char sp[2] = " ";
    buf = 0;
    path[0] = 0;
    if (!sub_4BE550(0x62696e61, 0xc4a8, path, &tmp))
        return;
    fclose_5FCD00(tmp);
    fp = fopen_5FCE01(path, "rb");
    if (!fp)
        return;
    fseek_5FFB8D(fp, 0, 0);
    ftell_5FFE0B(fp);
    if (fseek_5FFB8D(fp, 0, 2) == 0)
    {
        int size = ftell_5FFE0B(fp);
        fseek_5FFB8D(fp, 0, 0);
        buf = (char*)malloc_5F8F80(size);
        if (fread_5FFD23(buf, 1, size, fp) != size)
        {
            __asm nop
        }
    }
    lines[0] = strtok_5FE735(buf, nl);
    for (int i = 1; i < 8; i++)
    {
        lines[i] = strtok_5FE735(0, nl);
        if (!lines[i])
            break;
    }
    for (k = 0; k < 8; k++)
    {
        strtok_5FE735(lines[k], sp);
        a_830[k] = atoi_5FD067(strtok_5FE735(0, sp));
        a_850[k] = atoi_5FD067(strtok_5FE735(0, sp));
        a_870[k] = atoi_5FD067(strtok_5FE735(0, sp));
        a_890[k] = atoi_5FD067(strtok_5FE735(0, sp));
        char* t = strtok_5FE735(0, sp);
        if (t)
            a_8f0[k] = atoi_5FD067(t);
        else
            a_8f0[k] = 0;
        t = strtok_5FE735(0, sp);
        if (t)
            a_910[k] = atoi_5FD067(t);
        else
            a_910[k] = 0;
        t = strtok_5FE735(0, sp);
        if (t)
            a_930[k] = atoi_5FD067(t);
        else
            a_930[k] = 0;
        t = strtok_5FE735(0, sp);
        if (t)
            a_950[k] = atoi_5FD067(t);
        else
            a_950[k] = 0;
    }
    fclose_5FCD00(fp);
    if (path[0])
        unlink_5FCC68(path);
    if (buf)
        free_5F90B0(buf);
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4E8EA0)
void TRIBE_Screen_Campaign_Game::M_4E8EA0()
{
    char** names;
    int cur;
    int i, j;
    char buf[8];
    int n = g_game_6645c4->playerProfile_1C->GetTables(&names, &cur);
    if (!n)
        return;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < 8; j++)
        {
            sprintf(buf, "cam%d", j + 1);
            if (strcmp(names[i], buf) == 0)
            {
                scen_8b0[j] = i;
                break;
            }
        }
    }
    for (i = 0; i < n; i++)
        free_5F90B0(names[i]);
    free_5F90B0(names);
    int* font = (int*)g_game_6645c4->Font_41F6A0(6);
    PTRINT pal = g_game_6645c4->Sound_41F6E0(0);
    Set_4A64F0();
    for (j = 0; j < 8; j++)
    {
        if (a_830[j] != -1)
        {
            panel_button_810[j] = (TPanel*)new TRIBE_Panel_Button((PTRINT)render_area_20, (PTRINT)this, pal, font[0], font[1],
                                                  font[2], (PTRINT)bg_pic_208);
            if (panel_button_810[j])
            {
                panel_button_810[j]->SetFixedPos_1C(a_830[j], a_850[j], a_870[j], a_890[j]);
                ((TRIBE_Panel_Button*)panel_button_810[j])->M_5A6830(j * 4 + 1);
                ((TRIBE_Panel_Button*)panel_button_810[j])->M_5A67B0(j * 4 + 2);
                ((TRIBE_Panel_Button*)panel_button_810[j])->SetNotifyIds_4AF4B0(0, j + 1, 0);
                ((TRIBE_Panel_Button*)panel_button_810[j])->M_5A67A0();
                SetHelp_4A6520(panel_button_810[j], 0x28c58 + j * 30, 0x23);
            }
        }
    }
    for (j = 0; j < 8; j++)
    {
        if (a_830[j] != -1)
            slot_72(this, &f_8d0[j], 0x28870 + j * 30, a_8f0[j], a_910[j], a_930[j], a_950[j],
                    0xb, 0, 0, 0);
    }
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4E9110)
void TRIBE_Screen_Campaign_Game::OpenMission_4E9110()
{
    g_game_6645c4->Hook_421E60();
    new T4E91A0_4E91A0((void*)"", 0, 0, 1);
    g_panel_system_66ea48.SetCurrentPanel_49F770("Game Mission Dialog", 0);
    g_panel_system_66ea48.DestroyPanel_49F960("Campaign Game Screen");
}
#endif
