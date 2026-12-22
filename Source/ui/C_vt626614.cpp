// TRIBE_Screen_Edit_Scenario — panel_ez screen with vtable 0x626614 (87 slots). Deleting dtor
// 0x51BE20 (slot 0) runs the dtor body 0x51BE40.
#include "Function.hpp"
#include "C_vt626614.hpp"

extern void __cdecl sub_5F90B0(void* p);

// 0x51BB40 — ctor ("Scenario Editor Open", vtable 0x626614): screen base
// 0x4B9B30, background "scr2"/0xC384; title, prompt, scenario list with its
// scroll bar, load/cancel/delete buttons (Esc / Del hotkeys), fill the list,
// disable load/delete when nothing is selected, then the tab ring.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
class B51BB40 {                   // local view kept: real screen-base ctor/dtor (0x4B9B30/0x4B9B50) for the EH frame
public:
    virtual void vslot_00(int a1);
    B51BB40(char* name);          // 0x4B9B30
    ~B51BB40();                   // 0x4B9B50
    int M_4B9B60(int a1, char* a2, int a3, int a4);
    void Set_4A39C0(int a, int b);
    void SetInt_4A39E0(int v);
    void SetupShadowArea_4A2D50(int force);
    void SetF8_4A3410(int a, int b);
    int M_4A4570(void* parent, void* out, int text, int x, int y, int w, int h,
                 int font, int a9, int a10, int a11);
    int CreateList_4A5230(void* parent, void* out, int x, int y, int w, int h, int font);
    int M_4A3D40(void* parent, void* out, int text, int text2, int x, int y, int w, int h,
                 int a9, int a10, int a11);
    void SetCurrChild_4A1DD0(void* child);
    void M_4A1FF0(void** list, short n);
    char pad_04[0xdc - 4];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x7e4 - 0xe0];
};
class C_vt626614_51BB40 : public B51BB40 {
public:
    virtual void vslot_00(int a1);
    C_vt626614_51BB40();
    TPanel* field_7e4;        // +0x7E4
    TPanel* field_7e8;        // +0x7E8
    TListPanel* list_7ec;          // +0x7EC
    TPanel* field_7f0;        // +0x7F0
    TButtonPanel* field_7f4;         // +0x7F4
    TButtonPanel* field_7f8;         // +0x7F8
    TButtonPanel* field_7fc;         // +0x7FC
    void Fill_51BEE0();
};
MATCH_FUNC(0x51BB40)
C_vt626614_51BB40::C_vt626614_51BB40()
    : B51BB40("Scenario Editor Open")
{
    void* tab[4];
    field_7e4 = 0;
    field_7e8 = 0;
    list_7ec = 0;
    field_7f0 = 0;
    field_7f4 = 0;
    field_7f8 = 0;
    field_7fc = 0;
    int dd = g_game_6645c4->drawArea_6C;
    if (!M_4B9B60(dd, "scr2", 0xc384, 1)) {
        field_dc = 1;
        return;
    }
    Set_4A39C0(0, 0);
    SetInt_4A39E0(0);
    SetupShadowArea_4A2D50(0);
    SetF8_4A3410(0x280, 0x1e0);
    if (!M_4A4570(this, &field_7e4, 0x24cd, 0x14, 0xa, 0x258, 0x1e, 1, 1, 0, 0))
        return;
    if (!M_4A4570(this, &field_7e8, 0x24d0, 0x46, 0x32, 0x12c, 0x14, 4, 0, 0, 0))
        return;
    if (!CreateList_4A5230(this, &list_7ec, 0x46, 0x46, 0x1f4, 0x15c, 0xb))
        return;
    if (!((TEasy_Panel*)this)->M_4A55F0(&field_7f0, list_7ec, 0x14))
        return;
    if (!M_4A3D40(this, &field_7f4, 0xfa1, 0, 0x5a, 0x1b8, 0x8c, 0x1e, 0, 0, 0))
        return;
    if (!M_4A3D40(this, &field_7fc, 0x24c9, 0, 0xfa, 0x1b8, 0x8c, 0x1e, 0, 0, 0))
        return;
    if (!M_4A3D40(this, &field_7f8, 0xfa2, 0, 0x19a, 0x1b8, 0x8c, 0x1e, 0, 0, 0))
        return;
    TButtonPanel* b = field_7f8;
    b->hotkey_2a8 = 0x1b;
    b->hotkeyShift_2ac = 0;
    b->hotkeyCtrl_2b0 = 0;
    b->hotkeyAlt_2b4 = 0;
    b = field_7fc;
    b->hotkeyShift_2ac = 0;
    b->hotkeyCtrl_2b0 = 0;
    b->hotkeyAlt_2b4 = 0;
    b->hotkey_2a8 = 0x2e;
    Fill_51BEE0();
    if (*(char*)list_7ec->GetCurLineValueThunk_4BCE80() == 0) {
        field_7f4->SetDisabled_4AF980(1);
        field_7fc->SetDisabled_4AF980(1);
    }
    SetCurrChild_4A1DD0(list_7ec);
    tab[0] = list_7ec;
    tab[1] = field_7f4;
    tab[2] = field_7fc;
    tab[3] = field_7f8;
    M_4A1FF0(tab, 4);
}
#endif

class Td51be40 {
public:
    void Other_51be40();
};
MATCH_FUNC(0x51BE20)
TRIBE_Screen_Edit_Scenario* TRIBE_Screen_Edit_Scenario::D_51BE20(int flags)
{
    ((Td51be40*)this)->Other_51be40();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}


// 0x51BE40 — dtor: release the child panels (0x4A2120), then the screen base
// dtor 0x4B9B50 (address-suffixed dtor view, like 0x503E00).

class B51BE40 {
public:
    virtual void vslot_00(int a1);
    ~B51BE40();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x7e4 - 4];
};
class C_vt626614_51BE40 : public B51BE40 {
public:
    virtual void vslot_00(int a1);
    ~C_vt626614_51BE40();
    void* f_7e4;                  // +0x7E4
    char pad_7e8[0x7ec - 0x7e8];
    void* f_7ec;                  // +0x7EC
    void* f_7f0;                  // +0x7F0
    void* f_7f4;                  // +0x7F4
    void* f_7f8;                  // +0x7F8
    void* f_7fc;                  // +0x7FC
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x51BE40)
C_vt626614_51BE40::~C_vt626614_51BE40()
{
    Destroy_4A2120(&f_7e4);
    Destroy_4A2120(&f_7ec);
    Destroy_4A2120(&f_7f0);
    Destroy_4A2120(&f_7f4);
    Destroy_4A2120(&f_7f8);
    Destroy_4A2120(&f_7fc);
}
#endif

// 0x51BEE0 — fill the list with the scenario names ("<dir>*.scn" without the
// extension).
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include <string.h>
typedef int (__cdecl *Sprintf2_51BEE0)(char* dst, const char* fmt, char* a);
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);   // sprintf
struct T51BEE0Find {
    unsigned attrib;
    long time_create, time_access, time_write;
    unsigned long size;
    char name[260];
};
extern "C" long __cdecl sub_5FEB15(const char* spec, T51BEE0Find* fd);   // _findfirst
extern "C" int __cdecl sub_5FEBDF(long h, T51BEE0Find* fd);              // _findnext
extern "C" char* __cdecl sub_5FCB40(char* d, const char* s, unsigned n); // strncpy
MATCH_FUNC(0x51BEE0)
void TRIBE_Screen_Edit_Scenario::Fill_51BEE0()
{
    long h;
    char buf[260];
    T51BEE0Find fd;
    list_7ec->Clear_4BD5E0();
    list_7ec->bulkAdd_174 = 1;
    ((Sprintf2_51BEE0)sub_5FCE14)(buf, "%s*.scn", g_game_6645c4->progInfo_24->dir_d44);
    h = sub_5FEB15(buf, &fd);
    if (h != -1)
    {
        do
        {
            int len = strlen(fd.name) - 4;
            sub_5FCB40(buf, fd.name, len);
            buf[len] = 0;
            list_7ec->AddLine_4BCF90((int)buf, 0, 0);
        } while (sub_5FEBDF(h, &fd) != -1);
    }
}
#endif

// 0x51BFB0 — slot +0xC4 (child notify): the "Cancel Dialog" answer deletes
// the selected scenario file (code 0); delete asks first; the list double
// click = load; load opens "<dir><name>.scn" when it exists (else a message
// box); cancel returns to the scenario editor or the main menu.
#ifndef MATCHED_NATIVE
#include "ui/C_vt621F6C_views.hpp"   // S4A2060 (+0x1C name)
#include "ui/C_cluster_49F630.hpp"   // g_panel_system_66ea48
extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char* name, unsigned long access,
    unsigned long share, void* sa, unsigned long disp, unsigned long flags, void* tmpl);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* h);
extern "C" int __cdecl sub_5FCC68(const char* path);              // _unlink
typedef int (__cdecl *Sprintf3_51BFB0)(char* dst, const char* fmt, char* a, char* b);
class T51BFB0Menu {               // local view kept: real ctor (0x4EB4B0) for the new-expression EH state
public:
    T51BFB0Menu();                // 0x4EB4B0
    char pad_00[0xd2c];
};
MATCH_FUNC(0x51BFB0)
int TRIBE_Screen_Edit_Scenario::Notify_51BFB0(TPanel* who, int code, int a3, int a4)
{
    char text[0x100];
    if (who) {
        if (who->Get_4A2060() && !strcmp((char*)who->Get_4A2060(), "Cancel Dialog")) {
            g_panel_system_66ea48.DestroyPanel_49F960("Cancel Dialog");
            if (!code) {
                char* dir = g_game_6645c4->progInfo_24->dir_d44;
                ((Sprintf3_51BFB0)sub_5FCE14)(text, "%s%s.scn", dir, (char*)list_7ec->GetCurLineValueThunk_4BCE80());
                sub_5FCC68(text);
                list_7ec->RemoveLine_4BD310(list_7ec->GetSelection_4BD3E0());
                if (!*(char*)list_7ec->GetCurLineValueThunk_4BCE80()) {
                    ok_btn_7f4->SetDisabled_4AF980(1);
                    delete_btn_7fc->SetDisabled_4AF980(1);
                }
            }
            return 1;
        }
        if (who == delete_btn_7fc && code == 1 && *(char*)list_7ec->GetCurLineValueThunk_4BCE80()) {
            char msg[556];
            Hook_4A2140(0x24ca, text, 0x100);
            ((Sprintf2_51BEE0)sub_5FCE14)(msg, text, (char*)list_7ec->GetCurLineValueThunk_4BCE80());
            YesNoBox_4A5EA0(msg, "Cancel Dialog", 0x1c2, 0x64);
        }
        if (who == list_7ec) {
            if (code == 3) {
                Notify_C4(ok_btn_7f4, 1, 0, 0);
                return 1;
            }
        } else if (who == ok_btn_7f4) {
            if (code == 1) {
                if (list_7ec->GetLineCount_4BCE40() > 0) {
                    char path[0x104];
                    char* dir = g_game_6645c4->progInfo_24->dir_d44;
                    ((Sprintf3_51BFB0)sub_5FCE14)(path, "%s%s.scn", dir, (char*)list_7ec->GetCurLineValueThunk_4BCE80());
                    void* h = CreateFileA(path, 0x80000000, 1, 0, 3, 0x80, 0);
                    if (h != (void*)-1) {
                        CloseHandle(h);
                        ((Sprintf2_51BEE0)sub_5FCE14)(path, "%s.scn", (char*)list_7ec->GetCurLineValueThunk_4BCE80());
                        g_game_6645c4->M_5BA080(path, 0);
                        return 1;
                    }
                    MessageBoxId_4A5CE0(0x24cf, 0, 0x1c2, 0x64, 1);
                }
                return 1;
            }
        } else if (who == cancel_btn_7f8 && code == 1) {
            if (g_panel_system_66ea48.FindPanel_49F630("Scenario Editor Screen")) {
                g_panel_system_66ea48.SetCurrentPanel_49F770("Scenario Editor Screen", 0);
                return 1;
            }
            if (!g_panel_system_66ea48.FindPanel_49F630("Main Menu"))
                new T51BFB0Menu;
            g_panel_system_66ea48.SetCurrentPanel_49F770("Main Menu", 0);
            return 1;
        }
    }
    return M_4A6360((T4A6360Panel*)who, code, a3, a4);
}
#endif
