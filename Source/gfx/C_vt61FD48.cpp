#include "C_vt61FD48.hpp"
#include "sim/C_vt62C1E0.hpp"          // g_6645c4
#include "engine-late/C_vt62D238.hpp"  // the world
#include "game/S422D50.hpp"

extern "C" void __cdecl sub_619860(int a1);
extern S422D50* g_664524;

extern void __cdecl sub_5F90B0(void* p);
class Td44e2f0 {
public:
    void Other_44e2f0();
};
MATCH_FUNC(0x44E2D0)
C_vt61FD48* C_vt61FD48::D_44E2D0(int flags)
{
    ((Td44e2f0*)this)->Other_44e2f0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x44E2F0 — destructor body: drop the child panels (four 8-row columns,
// the optional +0x884 row, the buttons), delete the two civ icon shapes
// (0x51EAE0), restore the 0x66BDA4 flag from +0x89C, then the screen base
// dtor 0x4B11A0.
// local view kept: an EH dtor needs a real base class with the 0x4B11A0 dtor.
class S44E2F0Shape { public: ~S44E2F0Shape(); };   // 0x51EAE0
extern unsigned char g_66BDA4;
class B44E2F0_4B11A0 {
public:
    virtual void vslot_00();
    ~B44E2F0_4B11A0();            // 0x4B11A0
    void Destroy_4A2120(void* slot);
    char pad_04[0x804 - 4];
};
class C_vt61FD48_44E2F0 : public B44E2F0_4B11A0 {
public:
    void* col_804[8];
    void* col_824[8];
    void* col_844[8];
    void* col_864[8];
    void* opt_884[4];
    char pad_894[0x89c - 0x894];
    unsigned char flag_89c;
    char pad_89d[0x8a4 - 0x89d];
    void* f_8a4;
    void* f_8a8;
    void* f_8ac;
    void* f_8b0;
    void* f_8b4;
    void* f_8b8;
    void* f_8bc;
    void* f_8c0;
    void* f_8c4;
    S44E2F0Shape* shape_8c8;
    S44E2F0Shape* shape_8cc;
    virtual void vslot_00();
    ~C_vt61FD48_44E2F0();
};
MATCH_FUNC(0x44E2F0)
C_vt61FD48_44E2F0::~C_vt61FD48_44E2F0()
{
    int i;
    Destroy_4A2120(&f_8bc);
    Destroy_4A2120(&f_8c0);
    Destroy_4A2120(&f_8c4);
    for (i = 0; i < 8; i++) {
        Destroy_4A2120(&col_804[i]);
        Destroy_4A2120(&col_824[i]);
        Destroy_4A2120(&col_844[i]);
        Destroy_4A2120(&col_864[i]);
    }
    for (i = 0; i < 4; i++) {
        if (opt_884[i])
            Destroy_4A2120(&opt_884[i]);
    }
    Destroy_4A2120(&f_8a4);
    Destroy_4A2120(&f_8a8);
    Destroy_4A2120(&f_8b0);
    Destroy_4A2120(&f_8b4);
    Destroy_4A2120(&f_8b8);
    delete shape_8c8;
    delete shape_8cc;
    g_66BDA4 = flag_89c;
}
#endif

// 0x44EA30 — toggle: with +0x89C clear show the four row columns and put
// the chat below them (caption 0x266F), else hide them and let the chat use
// the whole area (caption 0x2670); then a full redraw.
// WIP: scratch-register rotation only: the hide loop's four vtable loads use
// edx,eax,edx,eax in the original, eax,edx,eax,edx here (tried block-scope i, a
// cached row pointer, an inline show helper, swapped if/else).
WIP_FUNC(0x44EA30)
void C_vt61FD48::Toggle_44EA30()
{
    int i;
    if (!field_89c) {
        for (i = 0; i < 8; i++) {
            if (col_804[i])
                col_804[i]->slot_05(1);
            if (col_824[i])
                col_824[i]->slot_05(1);
            if (checkA_844[i])
                checkA_844[i]->slot_05(1);
            if (checkB_864[i])
                checkB_864[i]->slot_05(1);
        }
        chat_8ac->slot_07(0x26, field_8f4, 0x1f4, field_8f8);
        toggle_898->M_4AF720(0, 0x266f);
    } else {
        for (i = 0; i < 8; i++) {
            if (col_804[i])
                col_804[i]->slot_05(0);
            if (col_824[i])
                col_824[i]->slot_05(0);
            if (checkA_844[i])
                checkA_844[i]->slot_05(0);
            if (checkB_864[i])
                checkB_864[i]->slot_05(0);
        }
        chat_8ac->slot_07(0x26, field_8f0, 0x1f4, field_8f8 + field_8f4 - field_8f0);
        toggle_898->M_4AF720(0, 0x2670);
    }
    slot_08(2);
}

// 0x44EB40 — store both check boxes of every used row into the 0x664524
// player table (0x422D50 / 0x422D90).
MATCH_FUNC(0x44EB40)
void C_vt61FD48::Apply_44EB40()
{
    for (int i = 0; i < 8; i++) {
        if (players_8d0[i] && checkA_844[i]) {
            if (!checkA_844[i]->Get_4AF9F0())
                g_664524->M_422D50(players_8d0[i], 0);
            else
                g_664524->M_422D50(players_8d0[i], 1);
            if (!checkB_864[i]->Get_4AF9F0())
                g_664524->M_422D90(players_8d0[i], 0);
            else
                g_664524->M_422D90(players_8d0[i], 1);
        }
    }
}

// Player view: +0x158 civ record (+0x0C palette/colour handle).
struct T44EBB0Civ {
    char pad_00[0x0c];
    int field_0c;                 // +0x0C
};
struct T44EBB0Player {
    char pad_00[0x158];
    T44EBB0Civ* civ_158;          // +0x158
};

// 0x44EBB0 — draw: the panel_ez body, then the civ icon of each row's
// player at x + 0x50, y + +0x8F0 + row * 0x1E.
MATCH_FUNC(0x44EBB0)
void C_vt61FD48::Draw_44EBB0()
{
    M_4A2F40();
    if (!shape_8c8)
        return;
    C_vt62D238* w = g_6645c4->field_41c;
    slot_10(0);
    if (field_89c)
        return;
    for (int i = 0, y = 0; y < 0xf0; i++, y += 0x1e) {
        if (players_8d0[i] > 0) {
            int idx = g_6645c4->Get_422210(players_8d0[i]);
            if (((T44EBB0Player*)w->players_4c[idx])->civ_158) {
                sub_619860(((T44EBB0Player*)w->players_4c[idx])->civ_158->field_0c);
                shape_8c8->M_51EFF0(field_20, field_0c + 0x50, field_8f0 + field_10 + y, 0, 0);
            }
        }
    }
    slot_11();
}

// 0x44EC60 — chat line from a player: outside 0x4217B0 mode, drop the
// oldest of 100 lines, append the player's 0x664524 text and keep the view
// scrolled to the end when it was there.
MATCH_FUNC(0x44EC60)
void C_vt61FD48::AddChat_44EC60(int player)
{
    if (g_6645c4->Get9A9_4217B0())
        return;
    int n = chat_8ac->M_4BCE40();
    int atEnd;
    if (n > 0 && chat_8ac->field_102 == n - 1)
        atEnd = 1;
    else
        atEnd = 0;
    if (n >= 100)
        chat_8ac->M_4BD310(0);
    chat_8ac->M_4BA810(g_664524->M_422CE0(player), 0, 0);
    if (atEnd)
        chat_8ac->M_4BBF20(7, 0, 1);
}

// 0x44ECF0 — mouse handler: a press outside the screen (slot +0xCC) acts as
// the ok button; otherwise the panel_ez handler 0x4A3370.
MATCH_FUNC(0x44ECF0)
int C_vt61FD48::M_44ECF0(int a1, int x, int y, int a4, int a5)
{
    if (!slot_51(x, y)) {
        slot_49(ok_8a4, 1, 0, 0);
        return 1;
    }
    return M_4A3370(a1, x, y, a4, a5);
}

// 0x44ED50 — send a chat line: a ';' line goes only to allies: save the
// nine 0x664524 send flags, set each from the current player's ally test
// (vtable +0x1C), send (0x42A630), restore the flags.
// local view kept: the player class (0x622368) declares no virtual slots.
#include "game/C_global_66451C.hpp"
class T44ED50Player {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual int IsAlly_1C(int player);   // +0x1C (0x4AAEE0)
};
MATCH_FUNC(0x44ED50)
void C_vt61FD48::Send_44ED50(char* text)
{
    unsigned char saved[9];
    int i;
    if (!text)
        return;
    if (*text == ';') {
        for (i = 0; i < 9; i++)
            saved[i] = g_664524->M_422D70(i);
        for (i = 0; i < 9; i++) {
            int id = g_6645c4->Get_422210(i);
            if (id > 0)
                g_664524->M_422D50(i, ((T44ED50Player*)g_6645c4->M_41F840())->IsAlly_1C(id));
        }
        g_664520->M_42A630((int)text);
        for (i = 0; i < 9; i++)
            g_664524->M_422D50(i, saved[i]);
        return;
    }
    g_664520->M_42A630((int)text);
}
