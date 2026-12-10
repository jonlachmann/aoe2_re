#include "C_vt61F084.hpp"
#include "sim/C_vt62C1E0.hpp"          // g_6645c4
#include "engine-late/C_vt62D238.hpp"  // the world

extern "C" void __cdecl sub_619860(int a1);

// Player view: +0x158 civ record (+0x0C palette/colour handle).
struct T44B330Civ {
    char pad_00[0x0c];
    int field_0c;                 // +0x0C
};
struct T44B330Player {
    char pad_00[0x158];
    T44B330Civ* civ_158;          // +0x158
};

extern void __cdecl sub_5F90B0(void* p);
class Td44a260 {
public:
    void Other_44a260();
};
MATCH_FUNC(0x44A240)
C_vt61F084* C_vt61F084::D_44A240(int flags)
{
    ((Td44a260*)this)->Other_44a260();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x44A260 — destructor body: delete every child panel (virtual dtor,
// slot 0) in the original order, the two shapes (dtor 0x51EAE0), then the
// screen base dtor 0x4B11A0.
// local view kept: an EH dtor needs a real base class with the 0x4B11A0 dtor.
class TChild44A260 {
public:
    virtual ~TChild44A260();
};
class TShape44A260 {
public:
    ~TShape44A260();              // 0x51EAE0
};
class B44A260_4B11A0 {
public:
    virtual void vslot_00();
    ~B44A260_4B11A0();            // 0x4B11A0
    char pad_04[0x800 - 4];
};
class C_vt61F084_44A260 : public B44A260_4B11A0 {
public:
    TChild44A260* p_800[11];      // +0x800
    TChild44A260* a_82c[8];       // +0x82C
    TChild44A260* b_84c[8];       // +0x84C
    TChild44A260* c_86c[8];       // +0x86C
    TChild44A260* d_88c[8];       // +0x88C
    TChild44A260* p_8ac;          // +0x8AC
    TChild44A260* e_8b0[8];       // +0x8B0 (buttons_8b0)
    TChild44A260* f_8d0[8];       // +0x8D0
    TChild44A260* g_8f0[8];       // +0x8F0
    TChild44A260* h_910[8];       // +0x910
    TChild44A260* p_930[0x18];    // +0x930
    TChild44A260* p_990;          // +0x990
    TChild44A260* p_994;          // +0x994
    TChild44A260* p_998;          // +0x998
    TChild44A260* p_99c;          // +0x99C
    TChild44A260* p_9a0;          // +0x9A0
    TShape44A260* shape_9a4;      // +0x9A4
    TShape44A260* shape_9a8;      // +0x9A8
    char pad_9ac[0x9bc - 0x9ac];
    TChild44A260* p_9bc;          // +0x9BC
    TChild44A260* p_9c0;          // +0x9C0
    TChild44A260* p_9c4;          // +0x9C4
    TChild44A260* p_9c8;          // +0x9C8
    virtual void vslot_00();
    ~C_vt61F084_44A260();
};
MATCH_FUNC(0x44A260)
C_vt61F084_44A260::~C_vt61F084_44A260()
{
    int i;
    for (i = 0; i < 11; i++)
        delete p_800[i];
    for (i = 0; i < 8; i++) {
        delete b_84c[i];
        delete a_82c[i];
        delete c_86c[i];
        delete d_88c[i];
        delete f_8d0[i];
        delete g_8f0[i];
        delete e_8b0[i];
        delete h_910[i];
    }
    for (i = 0; i < 0x18; i++)
        delete p_930[i];
    delete p_990;
    delete p_994;
    delete p_99c;
    delete p_998;
    delete p_9a0;
    delete p_9bc;
    delete p_9c0;
    delete p_9c4;
    delete p_9c8;
    delete p_8ac;
    delete shape_9a4;
    delete shape_9a8;
}
#endif

// 0x44B0F0 / 0x44B180 / 0x44B210 — 0x44B2A0's twins for the other three
// button rows (attributes 3, 1, 0 against +0x9B4, +0x9B0, +0x9AC).
MATCH_FUNC(0x44B0F0)
int C_vt61F084::M_44B0F0()
{
    int on;
    if (g_6645c4->field_1D8 == 5 || !(g_6645c4->M_41F840()->attrs_a8[3] - time_9b4 > 0.0f))
        on = 1;
    else
        on = 0;
    for (int i = 0; i < 8; i++) {
        if (buttons_8b0[i]) {
            if (i == selected_a4c)
                buttons_8b0[i]->M_4AF980(1);
            else
                buttons_8b0[i]->M_4AF980(on);
            if (field_a50)
                buttons_8b0[i]->slot_05(1);
            else
                buttons_8b0[i]->slot_05(0);
        }
    }
    return on;
}

MATCH_FUNC(0x44B180)
int C_vt61F084::M_44B180()
{
    int on;
    if (g_6645c4->field_1D8 == 5 || !(g_6645c4->M_41F840()->attrs_a8[1] - time_9b0 > 0.0f))
        on = 1;
    else
        on = 0;
    for (int i = 0; i < 8; i++) {
        if (buttons_8d0[i]) {
            if (i == selected_a4c)
                buttons_8d0[i]->M_4AF980(1);
            else
                buttons_8d0[i]->M_4AF980(on);
            if (field_a50)
                buttons_8d0[i]->slot_05(1);
            else
                buttons_8d0[i]->slot_05(0);
        }
    }
    return on;
}

MATCH_FUNC(0x44B210)
int C_vt61F084::M_44B210()
{
    int on;
    if (g_6645c4->field_1D8 == 5 || !(g_6645c4->M_41F840()->attrs_a8[0] - time_9ac > 0.0f))
        on = 1;
    else
        on = 0;
    for (int i = 0; i < 8; i++) {
        if (buttons_8f0[i]) {
            if (i == selected_a4c)
                buttons_8f0[i]->M_4AF980(1);
            else
                buttons_8f0[i]->M_4AF980(on);
            if (field_a50)
                buttons_8f0[i]->slot_05(1);
            else
                buttons_8f0[i]->slot_05(0);
        }
    }
    return on;
}

// 0x44B2A0 — enable state: in game mode 5 or once attribute 2 has not
// grown past +0x9B8, every button is enabled; otherwise only +0xA4C is.
// +0xA50 picks the slot_05 argument.
MATCH_FUNC(0x44B2A0)
int C_vt61F084::M_44B2A0()
{
    int on;
    if (g_6645c4->field_1D8 == 5 || !(g_6645c4->M_41F840()->attrs_a8[2] - time_9b8 > 0.0f))
        on = 1;
    else
        on = 0;
    for (int i = 0; i < 8; i++) {
        if (buttons_910[i]) {
            if (i == selected_a4c)
                buttons_910[i]->M_4AF980(1);
            else
                buttons_910[i]->M_4AF980(on);
            if (field_a50)
                buttons_910[i]->slot_05(1);
            else
                buttons_910[i]->slot_05(0);
        }
    }
    return on;
}

// 0x44B330 — draw: the panel_ez body, then one civ icon per player (from
// player 1) in 0x1E-pixel rows at x + 0x2A, y + 0x88.
MATCH_FUNC(0x44B330)
void C_vt61F084::Draw_44B330()
{
    M_4A2F40();
    if (!shape_9a8)
        return;
    C_vt62D238* w = g_6645c4->field_41c;
    slot_10(0);
    for (int i = 0; i < w->player_count_48 - 1; i++) {
        if (((T44B330Player*)w->players_4c[i + 1])->civ_158) {
            sub_619860(((T44B330Player*)w->players_4c[i + 1])->civ_158->field_0c);
            shape_9a8->M_51EFF0(field_20, field_0c + 0x2a, field_10 + i * 0x1e + 0x88, 0, 0);
        }
    }
    slot_11();
}
