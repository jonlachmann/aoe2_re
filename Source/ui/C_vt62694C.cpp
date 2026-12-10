#include "C_vt62694C.hpp"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

// 0x51CFE0 / 0x51D380 — screen ctor / dtor (vtable 0x62694C, "scr_stms"):
// a text panel at +0x7E4 and 20 list rows at +0x7E8. Written as
// address-suffixed views over a local vptr-carrying screen base (ctor 0x4B9B30
// / dtor 0x4B9B50) so the vtable and EH-state stores are compiler-emitted.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
class P51CFE0;
class B51CFE0 {
public:
    virtual void vslot_00(int a1);
    B51CFE0(char* name);          // 0x4B9B30
    ~B51CFE0();                   // 0x4B9B50
    int M_4B9B60(int a1, char* a2, int a3, int a4);
    void SetInt_4A39E0(int v);
    void SetF8_4A3410(int a, int b);
    int M_4A4830(void* parent, P51CFE0** out, char* text, int x, int y, int w, int h,
                 int font, int a9, int a10, int a11);
    int M_4A4570(void* parent, P51CFE0** out, char* text, int x, int y, int w, int h,
                 int font, int a9, int a10, int a11);
    void Destroy_4A2120(void* slot);
    char pad_04[0xdc - 4];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x7e4 - 0xe0];
};
class C_vt62694C_51CFE0 : public B51CFE0 {
public:
    virtual void vslot_00(int a1);
    C_vt62694C_51CFE0(char* name, char* text, int a3, int a4, int show);
    P51CFE0* text_7e4;            // +0x7E4
    P51CFE0* rows_7e8[20];        // +0x7E8
    void Refresh_51D500();
};
class C_vt62694C_51D140 : public B51CFE0 {
public:
    virtual void vslot_00(int a1);
    C_vt62694C_51D140(char* name, char* text, char* pic, int picId, int show);
    P51CFE0* text_7e4;            // +0x7E4
    P51CFE0* rows_7e8[20];        // +0x7E8
    void Refresh_51D500();
};
class C_vt62694C_51D380 : public B51CFE0 {
public:
    virtual void vslot_00(int a1);
    ~C_vt62694C_51D380();
    P51CFE0* text_7e4;            // +0x7E4
    P51CFE0* rows_7e8[20];        // +0x7E8
};
extern char g_662be0[];

MATCH_FUNC(0x51CFE0)
C_vt62694C_51CFE0::C_vt62694C_51CFE0(char* name, char* text, int a3, int a4, int show)
    : B51CFE0(name)
{
    text_7e4 = 0;
    for (int i = 0; i < 20; i++)
        rows_7e8[i] = 0;
    int dd = g_6645c4->field_6c;
    if (!M_4B9B60(dd, "scr_stms", 0xc3a5, 0)) {
        field_dc = 1;
        return;
    }
    SetInt_4A39E0(0);
    SetF8_4A3410(0x280, 0x1e0);
    if (show) {
        M_4A4830(this, &text_7e4, text, 0x28, 0x28, 0x1cc, 0x190, 4, 1, 1, 1);
        for (int k = 0; k < 20; k++)
            if (!M_4A4830(this, &rows_7e8[k], g_662be0, 0x1a4, k * 0x14 + 0x53, 0xdc, 0x14, 0xb, 0, 0, 0))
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
        sub_5F90B0(this);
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
    S4AGetBulk* cur = (S4AGetBulk*)g_66EA48.Get_49F620();
    if (pic == 0 && picId == -1) {
        if (cur && (int)cur != g_66EA48.M_49F630("Achievements Screen")) {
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
        if (g_6645c4->Get9AA_4217C0()) {
            strcpy(buf, "scr3");
            id = 0xc385;
        } else {
            strcpy(buf, "scr2");
            id = 0xc384;
        }
    }
    int dd = g_6645c4->field_6c;
    if (!M_4B9B60(dd, buf, id, 0)) {
        field_dc = 1;
        return;
    }
    SetF8_4A3410(0x280, 0x1e0);
    M_4A4570(this, &text_7e4, text, 0x28, 0x28, 0x230, 0x190, 4, 1, 1, 1);
    if (show) {
        for (int k = 0; k < 20; k++)
            if (!M_4A4830(this, &rows_7e8[k], g_662be0, 0x1a4, k * 0x14 + 0x53, 0xdc, 0x14, 0xb, 0, 0, 0))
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
extern char g_662be0[];
MATCH_FUNC(0x51D400)
void C_vt62694C::Show_51D400(char* text, char show)
{
    text_7e4->slot_63(text, 0);
    if (show) {
        slot_86(text_7e4, 0x28, 0x28, 0x1cc, 0x190);
        if (rows_7e8[0] == 0) {
            for (int i = 0; i < 20; i++)
                if (!slot_74(this, &rows_7e8[i], g_662be0, 0x1a4, i * 0x14 + 0x53, 0xdc, 0x14, 0xb, 0, 0, 0))
                    return;
        }
        for (int i = 0; i < 20; i++)
            rows_7e8[i]->slot_05(1);
        Refresh_51D500();
    } else {
        slot_86(text_7e4, 0x28, 0x28, 0x230, 0x190);
        for (int i = 0; i < 20; i++)
            if (rows_7e8[i])
                rows_7e8[i]->slot_05(0);
    }
}

// 0x51DFC0 — slot +0x64: pass the message to the "MP Setup Screen" while a
// multiplayer game (or its launcher) is active, else to the "Main Menu".
#ifndef MATCHED_NATIVE
#include "ui/C_cluster_49F630.hpp"
#include "game/C_global_66451C.hpp"
MATCH_FUNC(0x51DFC0)
int C_vt62694C::Msg_51DFC0(unsigned a4, int a5)
{
    C_vt621F6C* p = (C_vt621F6C*)g_66EA48.M_49F630("MP Setup Screen");
    if (p && ((g_664520->M_42DBB0() && *(int*)((char*)g_664520->field_15f0 + 0x17c) == 1)
              || g_664520->M_42DBB0()))
        return p->slot_25(a4, a5);
    p = (C_vt621F6C*)g_66EA48.M_49F630("Main Menu");
    if (p)
        return p->slot_25(a4, a5);
    return 0;
}
#endif

MATCH_FUNC(0x51E050)
void C_vt62694C::M_51E050()
{
    ((T4A1160*)this)->Init_4A1160();
}
