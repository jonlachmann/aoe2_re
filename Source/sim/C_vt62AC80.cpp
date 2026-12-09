// C_vt62AC80 — vtable class 0x62AC80 ("panel_ez" in the class map; 89 slots,
// most inherited from the panel base in ui/). This TU carries its scalar
// deleting destructor 0x58EE40, moved out of sim/free_sim.cpp; the real
// destructor 0x58EE60 is still lifted.
#include "Function.hpp"
#include "C_vt62AC80.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "sim/C_cluster_520CE0.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_vt621F6C_views.hpp"
#include <string.h>
#include "sim/S5BFCC0.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td58ee60 {
public:
    void Other_58ee60();
};
MATCH_FUNC(0x58EE40)
C_vt62AC80* C_vt62AC80::D_58EE40(int flags)
{
    ((Td58ee60*)this)->Other_58ee60();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x58EE60 — destructor body: delete the six child panels (+0x800..+0x814,
// virtual deleting dtors) and the +0x818 helper (dtor 0x51EAE0), then the
// screen base dtor 0x4B11A0.
class T58EE60Panel { public: virtual ~T58EE60Panel(); };
class T58EE60Aux { public: ~T58EE60Aux(); };   // 0x51EAE0
class B58EE60 {
public:
    virtual ~B58EE60();           // 0x4B11A0
    char pad_04[0x800 - 4];
};
class C_vt62AC80_58EE60 : public B58EE60 {
public:
    T58EE60Panel* p_800;          // +0x800
    T58EE60Panel* p_804;          // +0x804
    T58EE60Panel* p_808;          // +0x808
    T58EE60Panel* p_80c;          // +0x80C
    T58EE60Panel* p_810;          // +0x810
    T58EE60Panel* p_814;          // +0x814
    T58EE60Aux* aux_818;          // +0x818
    ~C_vt62AC80_58EE60();
};
MATCH_FUNC(0x58EE60)
C_vt62AC80_58EE60::~C_vt62AC80_58EE60()
{
    if (p_800)
        delete p_800;
    if (p_804)
        delete p_804;
    if (p_808)
        delete p_808;
    if (p_80c)
        delete p_80c;
    if (p_810)
        delete p_810;
    if (p_814)
        delete p_814;
    if (aux_818) {
        delete aux_818;
        aux_818 = 0;
    }
}
#endif

// 0x58EF30 — fill the objectives list: mode 1 shows the scenario
// instructions (title 0x2AA0, string 0x2A9F, history text 1); mode 0 lists
// the trigger objectives (title 0x2A9E; is2 rows highlighted), or the
// history text 0 when there are none.
// WIP: VC6 threads our 'any' flag into a rotated, duplicated loop head (no
// bl flag, no ebp zero, mode-1 pushes 0 via ebx); original keeps an unrotated
// loop with `mov bl,1; jmp head`. Tried int/char flag, scopes of is2.
// local view kept: pnl_txt (slot +0xF8 set title, 0x4BD5E0 clear,
// 0x4BA810/0x4BA7C0 word-wrap append) and the world fields have no header.
class T58EF30Txt {
public:
    virtual void t_000(); virtual void t_004(); virtual void t_008(); virtual void t_00C(); virtual void t_010(); virtual void t_014(); virtual void t_018(); virtual void t_01C();
    virtual void t_020(); virtual void t_024(); virtual void t_028(); virtual void t_02C(); virtual void t_030(); virtual void t_034(); virtual void t_038(); virtual void t_03C();
    virtual void t_040(); virtual void t_044(); virtual void t_048(); virtual void t_04C(); virtual void t_050(); virtual void t_054(); virtual void t_058(); virtual void t_05C();
    virtual void t_060(); virtual void t_064(); virtual void t_068(); virtual void t_06C(); virtual void t_070(); virtual void t_074(); virtual void t_078(); virtual void t_07C();
    virtual void t_080(); virtual void t_084(); virtual void t_088(); virtual void t_08C(); virtual void t_090(); virtual void t_094(); virtual void t_098(); virtual void t_09C();
    virtual void t_0A0(); virtual void t_0A4(); virtual void t_0A8(); virtual void t_0AC(); virtual void t_0B0(); virtual void t_0B4(); virtual void t_0B8(); virtual void t_0BC();
    virtual void t_0C0(); virtual void t_0C4(); virtual void t_0C8(); virtual void t_0CC(); virtual void t_0D0(); virtual void t_0D4(); virtual void t_0D8(); virtual void t_0DC();
    virtual void t_0E0(); virtual void t_0E4(); virtual void t_0E8(); virtual void t_0EC(); virtual void t_0F0(); virtual void t_0F4();
    virtual void SetTitle_F8(int id);   // +0xF8
    void M_4BD5E0();
    int M_4BA7C0(int id, void* style, int a3);
    int Hook_4BA810(void* text, void* style, int a3);
};
class T58EF30Hist { public: char* M_4CFA00(int which); };
struct T58EF30World { char pad_00[0x6c]; T58EF30Hist* hist_6c; char pad_70[0x298 - 0x70]; S5BFCC0* trig_298; };
WIP_FUNC(0x58EF30)
void C_vt62AC80::M_58EF30(int mode)
{
#ifndef MATCHED_NATIVE
    if (mode == 1) {
        ((T58EF30Txt*)p_800)->SetTitle_F8(0x2aa0);
        ((T58EF30Txt*)p_804)->M_4BD5E0();
        ((T58EF30Txt*)p_804)->Hook_4BA810(" ", 0, 0);
        ((T58EF30Txt*)p_804)->M_4BA7C0(0x2a9f, 0, 0);
        ((T58EF30Txt*)p_804)->Hook_4BA810(((T58EF30World*)g_6645c4->field_41c)->hist_6c->M_4CFA00(1), 0, 0);
    } else {
        ((T58EF30Txt*)p_800)->SetTitle_F8(0x2a9e);
        ((T58EF30Txt*)p_804)->M_4BD5E0();
        char any = 0;
        char is2;
        S5BFCC0* tr = ((T58EF30World*)g_6645c4->field_41c)->trig_298;
        if (tr) {
            tr->flag_04 = 0;
            tr->M_5C0840();
            int st[3];
            st[0] = 0;
            st[2] = 0;
            for (;;) {
                char* s = tr->Next_5C0850(&is2);
                st[1] = is2 != 0;
                if (!s)
                    break;
                ((T58EF30Txt*)p_804)->Hook_4BA810(s, st, 1);
                st[1] = 0;
                ((T58EF30Txt*)p_804)->Hook_4BA810(" ", st, 1);
                any = 1;
            }
            if (any)
                return;
        }
        ((T58EF30Txt*)p_804)->Hook_4BA810(" ", 0, 0);
        ((T58EF30Txt*)p_804)->Hook_4BA810(((T58EF30World*)g_6645c4->field_41c)->hist_6c->M_4CFA00(0), 0, 0);
    }
#endif
}

// 0x58F080 — panel action: the "CloseProgramDialog" answer (stop sounds;
// no = destroy it and quit 0x41F5F0, yes = destroy it, resume a paused game
// and re-arm +0x81C); a click on the close button returns to "Game Screen"
// (dropping "Objective Dialog"), the two mode buttons refill the list
// (0x58EF30); the rest go to the panel_ez handler 0x4A6360.
MATCH_FUNC(0x58F080)
int C_vt62AC80::Action_58F080(C_vt621F6C* p, int a2, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    if (((S4A2060*)p)->Get_4A2060() && !strcmp((char*)((S4A2060*)p)->Get_4A2060(), "CloseProgramDialog")) {
        if (g_6645c4->field_90)
            g_6645c4->field_90->M_520F10();
        if (!a2) {
            g_66EA48.M_49F960("CloseProgramDialog");
            g_6645c4->M_41F5F0();
            return 1;
        }
        g_66EA48.M_49F960("CloseProgramDialog");
        if (g_6645c4->Get9A9_4217B0() == 1 && !g_6645c4->field_B3C)
            g_6645c4->Hook_41F730(0, 0);
        f81c = 0;
        return 1;
    }
    if (a2 == 1) {
        if (p == p_80c) {
            if (g_6645c4->Get9A9_4217B0() == a2 && !g_6645c4->field_B3C)
                g_6645c4->Hook_41F730(0, 0);
            g_66EA48.M_49F770("Game Screen", 0);
            g_66EA48.M_49F960("Objective Dialog");
            return 1;
        }
        if (p == p_814)
            M_58EF30(1);
        else if (p == p_810)
            M_58EF30(0);
    }
    return M_4A6360((T4A6360Panel*)p, a2, a3, a4);
#else
    return 0;
#endif
}

// 0x58F200 — slot +0x48 (input): key 0x10 opens the "CloseProgramDialog"
// yes/no box (string 0xC1D, 450x100) once; everything else goes to the
// panel base dispatcher 0x4A0CD0.
MATCH_FUNC(0x58F200)
int C_vt62AC80::Input_58F200(int a1, unsigned a2, unsigned a3, int a4)
{
    if (a2 == 0x10 && f81c != 1) {
        f81c = 1;
        M_4A5E50(0xc1d, "CloseProgramDialog", 0x1c2, 0x64);
        return 1;
    }
    return C_vt621F6C::M_4A0CD0(a1, a2, a3, a4);
}
