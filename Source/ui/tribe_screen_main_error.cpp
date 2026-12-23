// TRIBE_Screen_Main_Error — panel_ez screen with vtable 0x625340 (87 slots). Deleting dtor
// 0x4F24F0 (slot 0) runs the dtor body 0x4F2510.
#include "ptrint.h"
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "C_vt625340.hpp"

// 0x4F2390 — the "Main Error Screen" constructor (vtable 0x625340, "scr1"):
// a full-screen text (+0x7E4), an OK button (+0x7E8, string 0xFA1) that takes
// the focus and a hidden-frame button +0x7EC (id 0x3EA). Address-suffixed view
// over a local screen base (ctor 0x4B9B30 / dtor 0x4B9B50 = EH state 0).
#include "ui/C_vt621F6C.hpp"
#include "sim/C_vt62C1E0.hpp"
extern char g_vt_625340;
#include "globals.hpp"
class TScr4F2390 {                // local view kept: real base ctor/dtor for the EH frame
public:
    TScr4F2390(char* name);       // 0x4B9B30
    ~TScr4F2390();                // 0x4B9B50
    int M_4B9B60(PTRINT a1, char* a2, int a3, int a4);
    void SetF8_4A3410(int a, int b);
    int M_4A4830(void* parent, TPanel** out, char* text, int x, int y, int w, int h,
                 int font, int a9, int a10, int a11);
    int M_4A3D40(void* parent, TPanel** out, int id, int a4, PTRINT x, int y, int w,
                 int h, int a9, int a10, int a11);
    void SetCurrChild_4A1DD0(TPanel* p);
    char pad_00[0xdc];
    int error_dc;                 // +0xDC error flag
    char pad_e0[0x7e4 - 0xe0];
};
class C_vt625340_4F2390 : public TScr4F2390 {
public:
    C_vt625340_4F2390();
    TPanel* text_7e4;        // +0x7E4
    TPanel* ok_btn_7e8;        // +0x7E8
    TPanel* x_btn_7ec;        // +0x7EC
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4F2390)
C_vt625340_4F2390::C_vt625340_4F2390() : TScr4F2390("Main Error Screen")
{
    *(void**)this = &g_vt_625340;
    text_7e4 = 0;
    ok_btn_7e8 = 0;
    PTRINT dd = g_game_6645c4->drawArea_6C;
    if (!M_4B9B60(dd, "scr1", 0xc383, 0)) {
        error_dc = 1;
        return;
    }
    SetF8_4A3410(0x280, 0x1e0);
    M_4A4830(this, &text_7e4, g_str_empty_662BE0, 0x28, 0x28, 0x230, 0x190, 4, 1, 1, 1);
    M_4A3D40(this, &ok_btn_7e8, 0xfa1, 0, 0xc8, 0x1b8, 0xf0, 0x1e, 0, 0, 0);
    if (M_4A3D40(this, &x_btn_7ec, 0x3ea, 0, 0, 0, 0, 0, -1, -1, 0)) {
        x_btn_7ec->SetActive_14(1);
        x_btn_7ec->SetPositioning_18(9, 4, 4, 4, 4, 0x11, 0x11, 0x11, 0x11, 0, 0, 0, 0);
        SetCurrChild_4A1DD0(ok_btn_7e8);
    }
}
#endif


class Td4f2510 {
public:
    void Other_4f2510();
};
MATCH_FUNC(0x4F24F0)
TRIBE_Screen_Main_Error* TRIBE_Screen_Main_Error::D_4F24F0(int flags)
{
    ((Td4f2510*)this)->Other_4f2510();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

// 0x4F2510 — dtor: release the two child panels (+0x7E4/+0x7E8, 0x4A2120),
// then the screen base dtor 0x4B9B50 (address-suffixed view, like 0x503E00).
#include "ui/C_vt622060.hpp"
#include "sim/C_vt62C1E0.hpp"
class B4F2510 {
public:
    virtual void vslot_00(int a1);
    ~B4F2510();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x7e4 - 4];
};
class C_vt625340_4F2510 : public B4F2510 {
public:
    virtual void vslot_00(int a1);
    ~C_vt625340_4F2510();
    void* text_7e4;              // +0x7E4
    void* ok_btn_7e8;              // +0x7E8
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4F2510)
C_vt625340_4F2510::~C_vt625340_4F2510()
{
    Destroy_4A2120(&text_7e4);
    Destroy_4A2120(&ok_btn_7e8);
}
#endif

// 0x4F2580 — slot +0xC4 (child notify): either button (+0x7E8/+0x7EC)
// clicked -> game 0x41F5F0; else the panel_ez handler.
MATCH_FUNC(0x4F2580)
int TRIBE_Screen_Main_Error::Notify_4F2580(TPanel* who, int code, int a3, int a4)
{
    if (who && ((who == ok_btn_7e8 && code == 1) || (who == x_btn_7ec && code == 1)))
    {
        g_game_6645c4->M_41F5F0();
        return 1;
    }
    return M_4A6360((T4A6360Panel*)who, code, a3, a4);
}
