#include "C_vt61FD48.hpp"
#include "sim/C_vt62C1E0.hpp"          // g_6645c4
#include "engine-late/C_vt62D238.hpp"  // the world
#include "game/S422D50.hpp"

extern "C" void __cdecl sub_619860(int a1);
extern S422D50* g_664524;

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
