#include "C_vt6242DC.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_pnl_edit.hpp"
#include <string.h>

extern "C" void __cdecl sub_5F90B0(void* p);                // free
extern void* __cdecl sub_5F8FF0(unsigned int n, int size);   // calloc
extern void __cdecl sub_499BC0(char** dst, char* a, char* b);  // *dst = a + b (new string)
extern void __cdecl sub_499C40(char** dst, char* s);           // *dst = strdup(s)

// 0x4D3F90 — constructor ("Campaign Editor Screen", vtable 0x6242DC, "scr4"):
// clear the child pointers, title / caption texts, the campaign drop-down
// (+0x828) with its name edit box (+0x808, width from the player name), the
// save / add / remove / move buttons, both scenario lists with scroll bars,
// cancel / exit, the tab ring, then fill the lists and open the campaign.
// Written as the ctor of an address-suffixed view over a local screen base.
#ifndef MATCHED_NATIVE
extern char g_vt_6242DC;
class TScr4D3F90 {               // local view kept: real screen base ctor/dtor (0x4B9B30/0x4B9B50) for the EH frame
public:
    TScr4D3F90(char* name);
    ~TScr4D3F90();
    int M_4B9B60(int dd, char* name, int id, int a4);
    void Set_4A39C0(int a, int b);
    void SetInt_4A39E0(int v);
    void SetupShadowArea_4A2D50(int force);
    void SetF8_4A3410(int a, int b);
    int M_4A4570(void* parent, void* out, int a3, int a4, int a5, int a6, int a7, int a8, int a9,
                 int a10, int a11);
    int M_4A4ED0(void* parent, void* out, int a3, int a4, int a5, int a6, int a7, int a8, int a9);
    int M_4A4CE0(void* parent, void* out, char* text, int a4, int a5, int a6, int a7, int a8,
                 int a9, int a10, int a11, int a12, int a13);
    int CreateList_4A5230(void* parent, void* out, int x, int y, int w, int h, int font);
    int M_4A3D40(void* parent, void* out, int a3, int a4, int a5, int a6, int a7, int a8, int a9,
                 int a10, int a11);
    char* GetString_4A2180(int id);
    void M_4A1FF0(TPanel** list, short n);
    void SetCurrChild_4A1DD0(TPanel* child);
    char pad_00[0xdc];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x7e4 - 0xe0];
};
class C_vt6242DC_4D3F90 : public TScr4D3F90 {
public:
    C_vt6242DC_4D3F90();
    void FillCampaigns_4D4600();
    void FillScenarios_4D4710();
    void Open_4D48E0();
    unsigned char field_7e4;      // +0x7E4 campaign modified
    char pad_7e5[0x7e8 - 0x7e5];
    TPanel* field_7e8;        // +0x7E8 title
    TPanel* field_7ec;        // +0x7EC caption
    TPanel* field_7f0;        // +0x7F0 caption
    TPanel* field_7f4;        // +0x7F4 caption
    TListPanel* field_7f8;         // +0x7F8 available scenarios list
    TListPanel* field_7fc;         // +0x7FC campaign scenarios list
    TPanel* field_800;        // +0x800 scroll bar
    TPanel* field_804;        // +0x804 scroll bar
    TPanel* field_808;        // +0x808 campaign name edit box
    TPanel* field_80c;        // +0x80C cancel button
    TButtonPanel* field_810;         // +0x810 exit button
    TPanel* field_814;        // +0x814 save button
    TPanel* field_818;        // +0x818 add button
    TPanel* field_81c;        // +0x81C remove button
    TPanel* field_820;        // +0x820 move-up button
    TPanel* field_824;        // +0x824 move-down button
    TPanel* field_828;        // +0x828 campaign drop-down
    void* field_82c;              // +0x82C open campaign
};
#include "ui/C_pnl_btn.hpp"
MATCH_FUNC(0x4D3F90)
C_vt6242DC_4D3F90::C_vt6242DC_4D3F90() : TScr4D3F90("Campaign Editor Screen")
{
    TPanel* list[8];
    *(void**)this = &g_vt_6242DC;
    g_game_6645c4->M_421A50();
    field_7f0 = 0;
    field_7f8 = 0;
    field_7e8 = 0;
    field_800 = 0;
    field_7f4 = 0;
    field_7fc = 0;
    field_804 = 0;
    field_7ec = 0;
    field_808 = 0;
    field_810 = 0;
    field_814 = 0;
    field_80c = 0;
    field_82c = 0;
    field_828 = 0;
    field_818 = 0;
    field_81c = 0;
    field_820 = 0;
    field_824 = 0;
    int dd = g_game_6645c4->drawArea_6C;
    if (!M_4B9B60(dd, "scr4", 0xc386, 1)) {
        field_dc = 1;
        return;
    }
    Set_4A39C0(0, 0);
    SetInt_4A39E0(0);
    SetupShadowArea_4A2D50(0);
    SetF8_4A3410(0x320, 0x258);
    M_4A4570(this, &field_7e8, 0x2bc1, 0x19, 0xc, 0x2ee, 0x25, 1, 1, 0, 0);
    M_4A4570(this, &field_7ec, 0x2bc2, 0x64, 0x64, 0x104, 0x14, 4, 0, 0, 0);
    M_4A4ED0(this, &field_828, 0x17c, 0xc8, 0x64, 0x78, 0x17c, 0x18, 0xb);
    char* pname = g_game_6645c4->installDir_210;
    int w = 0xf6 - strlen(pname) > 0x50 ? 0x50 : 0xf6 - strlen(pname);
    M_4A4CE0(field_828, &field_808, GetString_4A2180(0x2bca), w, 5, 0, 0, 0x168, 0x18, 0xb, 1, 1, 1);
    M_4A3D40(this, &field_814, 0x2bc4, 0, 0x1f4, 0x78, 0xc8, 0x1e, 0, 0, 0);
    M_4A3D40(this, &field_818, 0x2bc5, 0, 0x168, 0x140, 0xa0, 0x1e, 0, 0, 0);
    M_4A3D40(this, &field_81c, 0x2bc6, 0, 0x21c, 0x140, 0xa0, 0x1e, 0, 0, 0);
    M_4A4570(this, &field_7f0, 0x2bc7, 0x64, 0xa0, 0xc8, 0x14, 4, 0, 0, 0);
    CreateList_4A5230(this, &field_7f8, 0x64, 0xb4, 0x258, 0x82, 0xb);
    ((TEasy_Panel*)this)->M_4A55F0(&field_800, field_7f8, 0x14);
    M_4A4570(this, &field_7f4, 0x2bc8, 0x64, 0x154, 0xc8, 0x14, 4, 0, 0, 0);
    CreateList_4A5230(this, &field_7fc, 0x64, 0x168, 0x1f4, 0x82, 0xb);
    ((TEasy_Panel*)this)->M_4A55F0(&field_804, field_7fc, 0x14);
    M_4A3D40(this, &field_820, 0x2bd5, 0, 0x262, 0x168, 0x5a, 0x1e, 0, 0, 0);
    M_4A3D40(this, &field_824, 0x2bd6, 0, 0x262, 0x190, 0x5a, 0x1e, 0, 0, 0);
    M_4A3D40(this, &field_80c, 0xfa1, 0, 0xd4, 0x226, 0xaf, 0x25, 0, 0, 0);
    M_4A3D40(this, &field_810, 0xfa2, 0, 0x19c, 0x226, 0xaf, 0x25, 0, 0, 0);
    TButtonPanel* b = field_810;
    b->hotkey_2a8 = 0x1b;
    b->hotkeyShift_2ac = 0;
    b->hotkeyCtrl_2b0 = 0;
    b->hotkeyAlt_2b4 = 0;
    list[0] = field_828;
    list[1] = field_814;
    list[2] = field_7f8;
    list[3] = field_818;
    list[4] = field_81c;
    list[5] = field_7fc;
    list[6] = field_80c;
    list[7] = field_810;
    M_4A1FF0(list, 8);
    field_828->SetCurrChild_4A1DD0(field_808);
    SetCurrChild_4A1DD0(field_828);
    FillScenarios_4D4710();
    FillCampaigns_4D4600();
    field_7fc->Clear_4BD5E0();
    Open_4D48E0();
    field_7e4 = 0;
}
#endif

// The campaign file built by 0x4D4A30: a real ctor/dtor pair over the
// TCampaignFile object so `new` gets its EH state (the original allocates
// 0x20C bytes, 4 less than the TCampaignFile declaration).
class T4D4A30Cpn {
public:
    char pad_00[0x20c];
    T4D4A30Cpn(char* fname, char* title, int count, char** files, char** names); // 0x422560
    T4D4A30Cpn(char* fname);                                                     // 0x422460 load
    ~T4D4A30Cpn();                                                               // 0x462F00
};
#ifndef MATCHED_NATIVE
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);   // sprintf
struct T6242DCFind {
    unsigned attrib;
    long time_create, time_access, time_write;
    unsigned long size;
    char name[260];
};
extern "C" long __cdecl sub_5FEB15(const char* spec, T6242DCFind* fd);   // _findfirst
extern "C" int __cdecl sub_5FEBDF(long h, T6242DCFind* fd);              // _findnext
extern "C" char* __cdecl sub_5FCB40(char* d, const char* s, unsigned n); // strncpy
extern "C" int __cdecl sub_5FF7F0(const char* a, const char* b, unsigned n); // _strnicmp
extern "C" char* __cdecl sub_608925(char* s);                            // _strlwr
#endif

class Td4d4480 {
public:
    void Other_4d4480();
};
MATCH_FUNC(0x4D4460)
TRIBE_Screen_Campaign_Editor* TRIBE_Screen_Campaign_Editor::D_4D4460(int flags)
{
    ((Td4d4480*)this)->Other_4d4480();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4D4480 — campaign editor destructor: drop the cancel/load dialogs, delete
// the child panels through their virtual deleting dtors, then the screen base
// dtor 0x4B9B50. Written as an address-suffixed dtor view (like 0x4D5920).
class P4D4480 {
public:
    virtual ~P4D4480();
};
class B4D4480 {
public:
    virtual void vslot_00(int a1);
    ~B4D4480();                   // 0x4B9B50
    char pad_04[0x7e8 - 4];
};
class C_vt6242DC_4D4480 : public B4D4480 {
public:
    virtual void vslot_00(int a1);
    ~C_vt6242DC_4D4480();
    P4D4480* field_7e8;           // +0x7E8
    P4D4480* field_7ec;           // +0x7EC
    P4D4480* field_7f0;           // +0x7F0
    P4D4480* field_7f4;           // +0x7F4
    P4D4480* field_7f8;           // +0x7F8
    P4D4480* field_7fc;           // +0x7FC
    P4D4480* field_800;           // +0x800
    P4D4480* field_804;           // +0x804
    P4D4480* field_808;           // +0x808
    P4D4480* field_80c;           // +0x80C
    P4D4480* field_810;           // +0x810
    P4D4480* field_814;           // +0x814
    P4D4480* field_818;           // +0x818
    P4D4480* field_81c;           // +0x81C
    P4D4480* field_820;           // +0x820
    P4D4480* field_824;           // +0x824
    P4D4480* field_828;           // +0x828
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4D4480)
C_vt6242DC_4D4480::~C_vt6242DC_4D4480()
{
    g_panel_system_66ea48.DestroyPanel_49F960("Cancel Dialog");
    g_panel_system_66ea48.DestroyPanel_49F960("Load Dialog");
    if (field_7e8)
        delete field_7e8;
    if (field_7f0)
        delete field_7f0;
    if (field_7f4)
        delete field_7f4;
    if (field_7f8)
        delete field_7f8;
    if (field_800)
        delete field_800;
    if (field_7fc)
        delete field_7fc;
    if (field_804)
        delete field_804;
    if (field_7ec)
        delete field_7ec;
    if (field_808)
        delete field_808;
    if (field_828)
        delete field_828;
    if (field_810)
        delete field_810;
    if (field_814)
        delete field_814;
    if (field_80c)
        delete field_80c;
    if (field_818)
        delete field_818;
    if (field_81c)
        delete field_81c;
    if (field_820)
        delete field_820;
    if (field_824)
        delete field_824;
}
#endif

// 0x4D4600 — refill the campaign drop-down with the "<dir>*.cpn" files (minus
// the 4-char extension; the bare "cam" file is skipped), then restore the
// focus chain (drop-down -> name box, screen -> drop-down, screen -> +0x810).
MATCH_FUNC(0x4D4600)
void TRIBE_Screen_Campaign_Editor::FillCampaigns_4D4600()
{
#ifndef MATCHED_NATIVE
    char buf[0x100];
    T6242DCFind fd;
    long h;
    int len;

    campaign_drop_828->M_4B27F0(1);
    campaign_drop_828->Clear_4B2AD0();
    sub_5FCE14(buf, "%s*.cpn", g_game_6645c4->progInfo_24->dir_e49);
    h = sub_5FEB15(buf, &fd);
    if (h != -1)
    {
        do
        {
            len = strlen(fd.name) - 4;
            sub_5FCB40(buf, fd.name, len);
            buf[len] = 0;
            if (sub_5FF7F0(buf, "cam", 3) != 0 || len != 4)
                campaign_drop_828->AddText_4B2910(buf, 0);
        } while (sub_5FEBDF(h, &fd) != -1);
    }
    campaign_drop_828->SetCurrChild_4A1DD0(name_edit_808);
    SetCurrChild_4A1DD0(campaign_drop_828);
    SetCurrChild_4A1DD0(exit_btn_810);
#endif
}

// 0x4D4710 — refill the available-scenarios list with the "<dir>*.scn" files
// (bulk-add mode on, extension stripped).
MATCH_FUNC(0x4D4710)
void TRIBE_Screen_Campaign_Editor::FillScenarios_4D4710()
{
#ifndef MATCHED_NATIVE
    char buf[0x100];
    T6242DCFind fd;
    long h;
    int len;

    scenario_list_7f8->bulkAdd_174 = 1;
    scenario_list_7f8->Clear_4BD5E0();
    sub_5FCE14(buf, "%s*.scn", g_game_6645c4->progInfo_24->dir_d44);
    h = sub_5FEB15(buf, &fd);
    if (h != -1)
    {
        do
        {
            len = strlen(fd.name) - 4;
            sub_5FCB40(buf, fd.name, len);
            buf[len] = 0;
            scenario_list_7f8->AddLine_4BCF90((int)buf, 0, 0);
        } while (sub_5FEBDF(h, &fd) != -1);
    }
#endif
}

// 0x4D47E0 — load the open campaign's scenario names into the +0x7FC list.
MATCH_FUNC(0x4D47E0)
void TRIBE_Screen_Campaign_Editor::LoadCampaign_4D47E0()
{
    char** names;
    int n;
    int i;

    if (campaign_82c)
    {
        campaign_list_7fc->Clear_4BD5E0();
        n = campaign_82c->GetNames_4228F0(&names);
        if (names)
        {
            for (i = 0; i < n; i++)
            {
                campaign_list_7fc->AddLine_4BCF90((int)names[i], 0, 0);
                sub_5F90B0(names[i]);
            }
            sub_5F90B0(names);
        }
    }
}

// 0x4D4860 — every campaign scenario must exist in the available list; then
// remove them from it.
MATCH_FUNC(0x4D4860)
bool TRIBE_Screen_Campaign_Editor::CheckScenarios_4D4860()
{
    int n = campaign_list_7fc->GetLineCount_4BCE40();
    int i;

    for (i = 0; i < n; i++)
        if (scenario_list_7f8->FindText_4BD430((char*)campaign_list_7fc->GetLineText_11C(i)) == -1)
            return false;
    for (i = 0; i < n; i++)
        scenario_list_7f8->RemoveLine_4BD310(scenario_list_7f8->FindText_4BD430((char*)campaign_list_7fc->GetLineText_11C(i)));
    return true;
}

// 0x4D48E0 — open the campaign named in the edit box: if "<dir><name>.cpn"
// exists, load it (0x422460), refill the scenario lists and keep the campaign
// list only if every scenario is available; the load object is deleted again.
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4D48E0)
void TRIBE_Screen_Campaign_Editor::Open_4D48E0()
{
    char* fname = 0;
    char* path = 0;
    T6242DCFind fd;
    bool ok;

    if (M_4D5340())
    {
        sub_499BC0(&fname, name_edit_808->GetText_4B32E0(), ".cpn");
        sub_499BC0(&path, g_game_6645c4->progInfo_24->dir_e49, fname);
        if (sub_5FEB15(path, &fd) != -1)
        {
            campaign_82c = (TCampaignFile*)new T4D4A30Cpn(fname);
            FillScenarios_4D4710();
            LoadCampaign_4D47E0();
            ok = CheckScenarios_4D4860();
            delete (T4D4A30Cpn*)campaign_82c;
            campaign_82c = 0;
            if (ok)
                goto done;
        }
        campaign_list_7fc->Clear_4BD5E0();
done:
        sub_5F90B0(fname);
        sub_5F90B0(path);
        modified_7e4 = 0;
    }
}
#endif

// 0x4D4A30 — save: build "<name>.cpn" from the edit box and the campaign list
// (display names + "<name>.scn" files), write it through the 0x422560 build
// ctor and delete it again, then refresh the campaign drop-down.
MATCH_FUNC(0x4D4A30)
void TRIBE_Screen_Campaign_Editor::Save_4D4A30()
{
    char* fname = 0;
    char* name;
    char** disp;
    char** files;
    int n;
    int i;
    T4D4A30Cpn* cpn;

    g_game_6645c4->Hook_421E60();
    if (!M_4D5340())
        return;
    name = name_edit_808->GetText_4B32E0();
    if (name)
    {
        if (*name == 0 || *name == ' ')
        {
            MessageBoxId_4A5CE0(0x2bcc, 0, 0x1c2, 0x64, 1);
            return;
        }
        sub_499BC0(&fname, name, ".cpn");
        n = campaign_list_7fc->GetLineCount_4BCE40();
        if (n > 0)
        {
            disp = (char**)sub_5F8FF0(n, 4);
            files = (char**)sub_5F8FF0(n, 4);
            for (i = 0; i < n; i++)
            {
                sub_499C40(&disp[i], (char*)campaign_list_7fc->GetLineText_11C(i));
                sub_499C40(&files[i], (char*)campaign_list_7fc->GetLineText_11C(i));
                sub_499BC0(&files[i], files[i], ".scn");
            }
            cpn = new T4D4A30Cpn(fname, name, n, files, disp);
            campaign_82c = (TCampaignFile*)cpn;
            delete cpn;
            campaign_82c = 0;
            for (i = 0; i < n; i++)
            {
                sub_5F90B0(disp[i]);
                sub_5F90B0(files[i]);
            }
            sub_5F90B0(disp);
            sub_5F90B0(files);
        }
        else
            MessageBoxId_4A5CE0(0x2bcb, 0, 0x1c2, 0x64, 1);
        sub_5F90B0(fname);
        FillCampaigns_4D4600();
        g_game_6645c4->M_421A50();
    }
    modified_7e4 = 0;
}

// 0x4D4C60 — move the selected available scenario into the campaign list.
MATCH_FUNC(0x4D4C60)
void TRIBE_Screen_Campaign_Editor::Add_4D4C60()
{
    char* t = (char*)scenario_list_7f8->GetCurLineValue_4BD490();
    if (t && *t)
    {
        campaign_list_7fc->AddLine_4BCF90((int)t, 0, 0);
        campaign_list_7fc->SetCurLine_4BCEB0(campaign_list_7fc->FindText_4BD430(t));
        scenario_list_7f8->RemoveLine_4BD310(scenario_list_7f8->GetSelection_4BD3E0());
        campaign_list_7fc->MoveSelection_4B60B0(1, campaign_list_7fc->GetSelection_4BD3E0(), 1);
    }
    modified_7e4 = 1;
}

// 0x4D4CE0 — move the selected campaign scenario back to the available list.
MATCH_FUNC(0x4D4CE0)
void TRIBE_Screen_Campaign_Editor::Remove_4D4CE0()
{
    char* t = (char*)campaign_list_7fc->GetCurLineValue_4BD490();
    if (t && *t)
    {
        scenario_list_7f8->AddLine_4BCF90((int)t, 0, 0);
        scenario_list_7f8->SetCurLine_4BCEB0(scenario_list_7f8->FindText_4BD430(t));
        campaign_list_7fc->RemoveLine_4BD310(campaign_list_7fc->GetSelection_4BD3E0());
        scenario_list_7f8->MoveSelection_4B60B0(1, scenario_list_7f8->GetSelection_4BD3E0(), 1);
    }
    modified_7e4 = 1;
}

// 0x4D4D60 — move the selected campaign scenario one row up.
MATCH_FUNC(0x4D4D60)
void TRIBE_Screen_Campaign_Editor::MoveUp_4D4D60()
{
    if (campaign_list_7fc->GetSelection_4BD3E0() > 0)
    {
        char* t = (char*)campaign_list_7fc->GetCurLineValue_4BD490();
        if (t && *t)
        {
            campaign_list_7fc->InsertLineText_4BD000(campaign_list_7fc->GetSelection_4BD3E0() - 1, (int)t, 0, 0);
            campaign_list_7fc->RemoveLine_4BD310(campaign_list_7fc->GetSelection_4BD3E0() + 1);
            campaign_list_7fc->SetCurLine_4BCEB0(campaign_list_7fc->GetSelection_4BD3E0() - 1);
            campaign_list_7fc->MoveSelection_4B60B0(1, campaign_list_7fc->GetSelection_4BD3E0(), 1);
        }
        modified_7e4 = 1;
    }
}

// 0x4D4E00 — move the selected campaign scenario one row down.
MATCH_FUNC(0x4D4E00)
void TRIBE_Screen_Campaign_Editor::MoveDown_4D4E00()
{
    int last = campaign_list_7fc->GetLineCount_4BCE40() - 1;
    if (campaign_list_7fc->GetSelection_4BD3E0() < last)
    {
        char* t = (char*)campaign_list_7fc->GetCurLineValue_4BD490();
        if (t && *t)
        {
            campaign_list_7fc->InsertLineText_4BD000(campaign_list_7fc->GetSelection_4BD3E0() + 2, (int)t, 0, 0);
            campaign_list_7fc->RemoveLine_4BD310(campaign_list_7fc->GetSelection_4BD3E0());
            campaign_list_7fc->SetCurLine_4BCEB0(campaign_list_7fc->GetSelection_4BD3E0() + 1);
            campaign_list_7fc->MoveSelection_4B60B0(1, campaign_list_7fc->GetSelection_4BD3E0(), 1);
        }
        modified_7e4 = 1;
    }
}

// 0x4D4EB0 — slot +0xC4 child notify: drop-down / list / button handling;
// leaving or loading over a modified campaign first asks through the
// "Cancel Dialog" / "Load Dialog" yes/no boxes, whose answers arrive here too.
class T4D4EB0Who { public: char* Get_4A2060(); };
class T4D4EB0Menu {
public:
    T4D4EB0Menu();                // 0x4EB4B0
    char pad_00[0xd2c];
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4D4EB0)
int TRIBE_Screen_Campaign_Editor::Notify_4D4EB0(TPanel* who, int code, int a3, int a4)
{
    char buf[300];
    char fmt1[0x100];
    char fmt2[0x100];

    if (!who)
        return M_4A6360((T4A6360Panel*)who, code, a3, a4);
    {
        if (who == campaign_drop_828 && code == 2)
        {
            campaign_drop_828->SetCurrChild_4A1DD0(name_edit_808);
            SetCurrChild_4A1DD0(campaign_drop_828);
        }
        else if (code == 3)
        {
            if (who == scenario_list_7f8)
                Add_4D4C60();
            else if (who == campaign_list_7fc)
                Remove_4D4CE0();
        }
        if (who == campaign_drop_828 && code == 0)
        {
            if (modified_7e4 > 0 && campaign_list_7fc->GetLineCount_4BCE40() > 0)
            {
                if (!M_4D5340())
                    return 1;
                Hook_4A2140(0x2bc9, fmt1, 0x100);
                sub_5FCE14(buf, fmt1, name_edit_808->GetText_4B32E0());
                YesNoDialog_4A6090(buf, "Load Dialog", 0x1c2, 0x64);
            }
            else
            {
                ((TEditPanel*)name_edit_808)->SetText_4B3160(campaign_drop_828->GetSelectedText_4B2A50());
                Open_4D48E0();
            }
        }
        else if (code == 1)
        {
            if (who == cancel_btn_80c)
            {
                if (modified_7e4 > 0 && campaign_list_7fc->GetLineCount_4BCE40() > 0)
                {
                    if (!M_4D5340())
                        return 1;
                    Hook_4A2140(0x2bc9, fmt2, 0x100);
                    sub_5FCE14(buf, fmt2, name_edit_808->GetText_4B32E0());
                    YesNoDialog_4A6090(buf, "Cancel Dialog", 0x1c2, 0x64);
                }
                else
                {
                    g_game_6645c4->Hook_421E60();
                    if (!g_panel_system_66ea48.FindPanel_49F630("Main Menu"))
                        new T4D4EB0Menu;
                    g_panel_system_66ea48.SetCurrentPanel_49F770("Main Menu", 0);
                    g_panel_system_66ea48.DestroyPanel_49F960("Campaign Editor Screen");
                    return 1;
                }
            }
            else if (who == save_btn_814)
                Save_4D4A30();
            else if (who == exit_btn_810)
            {
                g_game_6645c4->Hook_421E60();
                if (!g_panel_system_66ea48.FindPanel_49F630("Main Menu"))
                    new T4D4EB0Menu;
                g_panel_system_66ea48.SetCurrentPanel_49F770("Main Menu", 0);
                g_panel_system_66ea48.DestroyPanel_49F960("Campaign Editor Screen");
                return 1;
            }
            else if (who == add_btn_818)
                Add_4D4C60();
            else if (who == remove_btn_81c)
                Remove_4D4CE0();
            else if (who == up_btn_820)
                MoveUp_4D4D60();
            else if (who == down_btn_824)
                MoveDown_4D4E00();
        }
        if (((T4D4EB0Who*)who)->Get_4A2060() && !strcmp(((T4D4EB0Who*)who)->Get_4A2060(), "Cancel Dialog"))
        {
            g_panel_system_66ea48.DestroyPanel_49F960("Cancel Dialog");
            if (code == 0)
                Save_4D4A30();
            else if (code != 1)
                goto out1;
            g_game_6645c4->Hook_421E60();
            if (!g_panel_system_66ea48.FindPanel_49F630("Main Menu"))
                new T4D4EB0Menu;
            g_panel_system_66ea48.SetCurrentPanel_49F770("Main Menu", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Campaign Editor Screen");
out1:
            return 1;
        }
        if (((T4D4EB0Who*)who)->Get_4A2060() && !strcmp(((T4D4EB0Who*)who)->Get_4A2060(), "Load Dialog"))
        {
            g_panel_system_66ea48.DestroyPanel_49F960("Load Dialog");
            if (code == 0)
                Save_4D4A30();
            else if (code != 1)
                goto out2;
            ((TEditPanel*)name_edit_808)->SetText_4B3160(campaign_drop_828->GetSelectedText_4B2A50());
            Open_4D48E0();
out2:
            return 1;
        }
    }
    return M_4A6360((T4A6360Panel*)who, code, a3, a4);
}
#endif

// 0x4D5340 — the campaign name may not be the reserved "cam" (any case);
// complain with string 0x2BD7 and fail, else succeed (empty name fails
// silently).
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4D5340)
int TRIBE_Screen_Campaign_Editor::M_4D5340()
{
    char buf[0x104];
    char* t = name_edit_808->GetText_4B32E0();
    if (t && *t)
    {
        strcpy(buf, t);
        if (strlen(buf) != 4 || (sub_608925(buf), sub_5FF7F0(buf, "cam", 3) != 0))
            return 1;
        MessageBoxId_4A5CE0(0x2bd7, 0, 0x1c2, 0x64, 1);
    }
    return 0;
}
#endif
