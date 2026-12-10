// C_vt62551C — panel_ez screen with vtable 0x62551C (87 slots). Deleting dtor
// 0x4F2980 (slot 0) runs the dtor body 0x4F29A0.
#include "Function.hpp"
#include "C_vt62551C.hpp"

extern void __cdecl sub_5F90B0(void* p);

// 0x4F25D0 — constructor ("Load Multiplayer Saved Game Screen", vtable
// 0x62551C, "scr2"): title and two captions, the saved game list (+0x7F0)
// with its scroll bar, the player list (+0x7F4), the load / delete / cancel
// buttons, then fill the list, show the first game, select the current game
// name and link the tab ring. Written as the ctor of an address-suffixed view
// over a local screen base, like 0x4EAB30.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_pnl_txt.hpp"
extern char g_vt_62551C;
class TScr4F25D0 {               // local view kept: real screen base ctor/dtor (0x4B9B30/0x4B9B50) for the EH frame
public:
    TScr4F25D0(char* name);
    ~TScr4F25D0();
    int M_4B9B60(int dd, char* name, int id, int a4);
    void Set_4A39C0(int a, int b);
    void SetInt_4A39E0(int v);
    void SetupShadowArea_4A2D50(int force);
    void SetF8_4A3410(int a, int b);
    int M_4A4570(void* parent, void* out, int a3, int a4, int a5, int a6, int a7, int a8, int a9,
                 int a10, int a11);
    int M_4A5230(void* parent, void* out, int x, int y, int w, int h, int font);
    int M_4A55F0(void* out, void* list, int w);
    int M_4A3D40(void* parent, void* out, int a3, int a4, int a5, int a6, int a7, int a8, int a9,
                 int a10, int a11);
    void M_4A1FF0(C_vt621F6C** list, short n);
    void SetCurrChild_4A1DD0(C_vt621F6C* child);
    char pad_00[0xdc];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x7e4 - 0xe0];
};
class C_vt62551C_4F25D0 : public TScr4F25D0 {
public:
    C_vt62551C_4F25D0();
    void Fill_4F30F0();
    void Show_4F2A70(int name);
    C_vt621F6C* f_7e4;            // +0x7E4 title
    C_vt621F6C* f_7e8;            // +0x7E8 caption
    C_vt621F6C* f_7ec;            // +0x7EC caption
    C_pnl_lst* list_7f0;          // +0x7F0 saved game list
    C_pnl_lst* list_7f4;          // +0x7F4 player list
    C_vt621F6C* f_7f8;            // +0x7F8 scroll bar
    C_pnl_btn* btn_7fc;           // +0x7FC load
    C_pnl_btn* btn_800;           // +0x800 cancel
    C_pnl_btn* btn_804;           // +0x804 delete
};
MATCH_FUNC(0x4F25D0)
C_vt62551C_4F25D0::C_vt62551C_4F25D0() : TScr4F25D0("Load Multiplayer Saved Game Screen")
{
    C_vt621F6C* list[4];
    *(void**)this = &g_vt_62551C;
    f_7e4 = 0;
    f_7e8 = 0;
    list_7f0 = 0;
    f_7f8 = 0;
    list_7f4 = 0;
    btn_7fc = 0;
    btn_800 = 0;
    btn_804 = 0;
    f_7ec = 0;
    if (g_6645c4->field_1D8 == 2)
        g_6645c4->M_421A50();
    int dd = g_6645c4->field_6c;
    if (!M_4B9B60(dd, "scr2", 0xc384, 1)) {
        field_dc = 1;
        return;
    }
    Set_4A39C0(0, 0);
    SetInt_4A39E0(0);
    SetupShadowArea_4A2D50(0);
    SetF8_4A3410(0x280, 0x1e0);
    if (!M_4A4570(this, &f_7e4, 0x24ff, 0x14, 0xa, 0x258, 0x1e, 1, 1, 0, 0))
        return;
    if (!M_4A4570(this, &f_7e8, 0x2502, 0x46, 0x32, 0x12c, 0x14, 4, 0, 0, 0))
        return;
    if (!M_4A4570(this, &f_7ec, 0x3336, 0x46, 0x113, 0x12c, 0x14, 4, 0, 0, 0))
        return;
    if (!M_4A5230(this, &list_7f0, 0x46, 0x46, 0x1f4, 0xc8, 0xb))
        return;
    if (!M_4A55F0(&f_7f8, list_7f0, 0x14))
        return;
    f_7f8->SetHelp_4A21B0(0x7670, -1);
    if (!M_4A5230(this, &list_7f4, 0x46, 0x127, 0x1f4, 0x87, 0xb))
        return;
    list_7f4->field_88 = 0;
    ((S4BBA00*)list_7f4)->M_4BBA60(0);
    if (!M_4A3D40(this, &btn_7fc, 0xfa1, 0, 0x5a, 0x1b8, 0x8c, 0x1e, 0, 0, 0))
        return;
    if (!M_4A3D40(this, &btn_804, 0x24c9, 0, 0xfa, 0x1b8, 0x8c, 0x1e, 0, 0, 0))
        return;
    if (!M_4A3D40(this, &btn_800, 0xfa2, 0, 0x19a, 0x1b8, 0x8c, 0x1e, 0, 0, 0))
        return;
    btn_7fc->SetHelp_4A21B0(0x7531, -1);
    btn_800->SetHelp_4A21B0(0x7532, -1);
    C_pnl_btn* b = btn_800;
    b->field_2a8 = 0x1b;
    b->field_2ac = 0;
    b->field_2b0 = 0;
    b->field_2b4 = 0;
    b = btn_804;
    b->field_2a8 = 0x2e;
    b->field_2ac = 0;
    b->field_2b0 = 0;
    b->field_2b4 = 0;
    Fill_4F30F0();
    if (*(char*)list_7f0->M_4BCE80() == 0) {
        btn_7fc->M_4AF980(1);
        btn_804->M_4AF980(1);
        list_7f4->M_4BD5E0();
    } else
        Show_4F2A70(list_7f0->M_4BCE80());
    int i = list_7f0->M_4BD430(g_6645c4->Get_5B42E0());
    if (i != -1)
        list_7f0->Hook_4B60B0(1, i, 1);
    SetCurrChild_4A1DD0(list_7f0);
    list[0] = list_7f0;
    list[1] = btn_7fc;
    list[2] = btn_804;
    list[3] = btn_800;
    M_4A1FF0(list, 4);
}
#endif

class Td4f29a0 {
public:
    void Other_4f29a0();
};
MATCH_FUNC(0x4F2980)
C_vt62551C* C_vt62551C::D_4F2980(int flags)
{
    ((Td4f29a0*)this)->Other_4f29a0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}


// 0x4F29A0 — dtor: release the child panels (0x4A2120), then the screen base
// dtor 0x4B9B50 (address-suffixed dtor view, like 0x503E00).

class B4F29A0 {
public:
    virtual void vslot_00(int a1);
    ~B4F29A0();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x7e4 - 4];
};
class C_vt62551C_4F29A0 : public B4F29A0 {
public:
    virtual void vslot_00(int a1);
    ~C_vt62551C_4F29A0();
    void* f_7e4;                  // +0x7E4
    void* f_7e8;                  // +0x7E8
    void* f_7ec;                  // +0x7EC
    void* f_7f0;                  // +0x7F0
    void* f_7f4;                  // +0x7F4
    void* f_7f8;                  // +0x7F8
    void* f_7fc;                  // +0x7FC
    void* f_800;                  // +0x800
    void* f_804;                  // +0x804
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4F29A0)
C_vt62551C_4F29A0::~C_vt62551C_4F29A0()
{
    Destroy_4A2120(&f_7e4);
    Destroy_4A2120(&f_7e8);
    Destroy_4A2120(&f_7f0);
    Destroy_4A2120(&f_7f4);
    Destroy_4A2120(&f_7f8);
    Destroy_4A2120(&f_7fc);
    Destroy_4A2120(&f_800);
    Destroy_4A2120(&f_804);
    Destroy_4A2120(&f_7ec);
}
#endif

// 0x4F30F0 — refill the saved game list: every listed game (last first) whose
// header loads with both valid flags set goes in with its index.
#include "game/C_cluster_438F10.hpp"
extern C_cluster_438F10* g_66450c;
MATCH_FUNC(0x4F30F0)
void C_vt62551C::Fill_4F30F0()
{
    list_7f0->M_4BD5E0();
    for (int i = g_66450c->field_E58 - 1; i >= 0; i--) {
        char name[260];
        R439840Hdr hdr;
        g_66450c->GetName_4393A0(i, name);
        g_66450c->Default_439410(&hdr);
        int ok = g_66450c->Load_439C90(&hdr, name);
        if (hdr.field_14 && hdr.field_18 && ok)
            list_7f0->Other_4BCF90((int)name, i, 0);
    }
}

// 0x4F3190 — with a saved game selected, hand its name to the main menu's
// join path (0x4F1390) and drop this screen.
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_vt6251E4.hpp"
MATCH_FUNC(0x4F3190)
void C_vt62551C::Load_4F3190()
{
    if (*(char*)list_7f0->M_4BCE80()) {
        C_vt6251E4* menu = (C_vt6251E4*)g_66EA48.M_49F630("Main Menu");
        if (menu) {
            menu->M_4F1390(list_7f0->M_4BCE80());
            g_66EA48.M_49F960("Load Multiplayer Saved Game Screen");
        }
    }
}

// 0x4F31E0 — slot +0xC4 child notify. "Cancel Dialog" answers (yes deletes
// the selected game and refills the list), delete asks first (string 0x24CA),
// list double click = load, load / cancel buttons.
#include "ui/C_vt621F6C_views.hpp"
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);   // sprintf
#include "sim/C_vt62C1E0.hpp"
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4F31E0)
int C_vt62551C::Notify_4F31E0(C_vt621F6C* who, int code, int a3, int a4)
{
    char fmt[0x100];
    char buf[0x22c];

    if (who) {
        if (((S4A2060*)who)->Get_4A2060()
            && !strcmp((char*)((S4A2060*)who)->Get_4A2060(), "Cancel Dialog")) {
            g_66EA48.M_49F960("Cancel Dialog");
            if (code)
                return 1;
            g_66450c->Delete_439A70((char*)list_7f0->M_4BCE80());
            Fill_4F30F0();
            if (!*(char*)list_7f0->M_4BCE80()) {
                btn_7fc->M_4AF980(1);
                btn_804->M_4AF980(1);
                list_7f4->M_4BD5E0();
                return 1;
            }
            Show_4F2A70(list_7f0->M_4BCE80());
            return 1;
        }
        if (who == btn_804 && code == 1 && *(char*)list_7f0->M_4BCE80()) {
            Hook_4A2140(0x24ca, fmt, 0x100);
            sub_5FCE14(buf, fmt, list_7f0->M_4BCE80());
            M_4A5EA0(buf, "Cancel Dialog", 0x1c2, 0x64);
        }
        if (who == list_7f0) {
            if (code == 3) {
                slot_49(btn_7fc, 1, 0, 0);
                return 1;
            }
            if (code == 1) {
                Show_4F2A70(list_7f0->M_4BCE80());
                return 1;
            }
        } else if (who == btn_7fc) {
            if (code == 1) {
                Load_4F3190();
                return 1;
            }
        } else if (who == btn_800 && code == 1) {
            g_6645c4->Hook_421E60();
            g_66EA48.M_49F770("Main Menu", 0);
            g_66EA48.M_49F960("Load Multiplayer Saved Game Screen");
            return 1;
        }
    }
    return M_4A6360((T4A6360Panel*)who, code, a3, a4);
}
#endif
