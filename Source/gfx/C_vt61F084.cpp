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
