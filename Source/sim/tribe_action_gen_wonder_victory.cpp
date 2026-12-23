#include "ptrint.h"
#include "C_vt629458.hpp"
#include "crt/crt_callees.hpp"
#include "sim/C_vt627428.hpp"   // downcasts of folded views
#include "engine-late/C_vt62C9CC.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// Scalar deleting destructor wrappers.

class Td54cde0 {
public:
    void Other_54cde0();
};
// 0x54CC60 / 0x54CD30 — ctors (saved game / unit): base action 0x4095A0 /
// 0x409600, vptr 0x629458, code 0x78; +0x40 range (default by difficulty).
#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(int file, void* buf, int len);
extern float g_save_version_6611fc;                // data file version
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
class T54CC60Unit { public: char pad_00[0x0c]; RGE_Player* owner_0c; };
class T54CC60Action {
public:
    T54CC60Action(PTRINT unit, int a2);
    T54CC60Action(int file, PTRINT unit, int a3);
    ~T54CC60Action();
    virtual void V0();
    short code_04;                // +0x04
    short pad_06;
    T54CC60Unit* unit_08;         // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[0x2c - 0x0d];
    float f2c;                    // +0x2C
    char pad_30[0x40 - 0x30];
};
class C_vt629458_54CC60 : public T54CC60Action {
public:
    C_vt629458_54CC60(int file, PTRINT unit);
    float countdown_40;                    // +0x40
    unsigned char warned_1000_44;            // +0x44
    unsigned char warned_500_45;            // +0x45
};
class C_vt629458_54CD30 : public T54CC60Action {
public:
    C_vt629458_54CD30(PTRINT unit);
    float countdown_40;                    // +0x40
    unsigned char warned_1000_44;            // +0x44
    unsigned char warned_500_45;            // +0x45
};
#endif

// 0x54CFB0 — set state (vtable +0x5C): state 7 (monument held) hides
// the unit from, then re-reveals it to, every other player, arms the 0x422260
// countdown unless the world's +0x200 flag is set and announces 0x6D; state
// 6 reveals it to the others and announces 0x6C (both with the +0x40 time).
#ifndef MATCHED_NATIVE
#include "engine-late/C_vt62D238.hpp"
#include "app/C_vt61CE24.hpp"   // folded: O416D50, T54C060Unit, T548BC0Obj, T628E24Unit, U54CFB0, U5449D0Obj, U406830, T53F670Obj, T546CC0Obj, T6290C4Unit, G62C7CCObj
#include "ui/C_vt622368.hpp"   // folded: P54D120

// 0x54CDE0 — dtor: unless the game is over, drop the visibility the held
// monument gave (state 6: the others' +1 reveal, state 7: the hide) and, for
// state 7 outside scenarios, clear the owner's 0x422240 countdown and re-arm
// it (0x422260) when the owner holds another type-0x114 unit; announce 0x6E.
// Then the base action dtor 0x409630.
// WIP: 2 spots: before the 0x422240 / 0x422260 calls the original loads the
// id into edx and g_game_6645c4 into ecx before the push; ours loads the id into
// ecx, pushes, then g_game_6645c4 (tried id/arg locals, an inline g getter).
class M54CDE0 { public: char pad_00[0x10]; short id_10; };
class G54CDE0 {
public:
    char pad_00[8];
    M54CDE0* master_08;           // +0x08
    char pad_0c[0x48 - 0x0c];
    unsigned char state_48;       // +0x48
};
struct L54CDE0 { char pad_00[4]; G54CDE0** items_4; int count_8; };
class C_vt629458_54CDE0 : public T54CC60Action {
public:
    ~C_vt629458_54CDE0();
    float countdown_40;                    // +0x40
};
// W7-6: ralog -l: the Clear_422240 id pick (L283) needs one more round-robin
// pick before it (cursor 1, needs 2). Tried an L54CDE0* list local, found/cnt/
// items orders, pl before u, a named id local, a direct owner chain, (short)0x114:
// no gain. SymPad scan 0..63: no change. W8: the Clear and SetBound picks are
// both one round-robin step early, while the notify picks already match, so a
// single extra pick is not enough (needs +1 before Clear and -1 after). Park.
// pickwhatif 2026-12-17: rr cursor +1 just before the Clear_422240 id load (pick 10) alone matches: one extra rr pick is enough (pure count; contra W8).
// 2026-12-21 wave 4: the world through an inline accessor (scripted lever 2: all four sites, or only the
// field_200 one) gives the original's Clear/SetBound picks (blk 8 -> MATCH).
static inline RGE_Game_World* World_54CDE0() { return g_game_6645c4->world_41C; }
#endif


#ifndef MATCHED_NATIVE
MATCH_FUNC(0x54CC60)
C_vt629458_54CC60::C_vt629458_54CC60(int file, PTRINT unit)
    : T54CC60Action(file, unit, 1)
{
    code_04 = 0x78;
    warned_1000_44 = 0;
    warned_500_45 = 0;
    if (g_save_version_6611fc >= 9.33f)
        sub_4BE980(file, &countdown_40, 4);
    else
        countdown_40 = 2000.0f;
    if (state_0c == 7)
        g_game_6645c4->SetBound_422260(unit_08->owner_0c->player_id, (int)f2c);
}
#endif

MATCH_FUNC(0x54CD10)
TRIBE_Action_Gen_Wonder_Victory* TRIBE_Action_Gen_Wonder_Victory::D_54CD10(int flags)
{
    ((Td54cde0*)this)->Other_54cde0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x54CD30)
C_vt629458_54CD30::C_vt629458_54CD30(PTRINT unit)
    : T54CC60Action(unit, 1)
{
    code_04 = 0x78;
    warned_1000_44 = 0;
    warned_500_45 = 0;
    switch (g_game_6645c4->Get_5BAD70()) {
    case 0:
    case 1:
    case 2:
        countdown_40 = 2000.0f;
        break;
    case 4:
        countdown_40 = 3500.0f;
        break;
    case 5:
        countdown_40 = 4000.0f;
        break;
    case 3:
    default:
        countdown_40 = 3000.0f;
        break;
    }
    f2c = countdown_40;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x54CDE0)
C_vt629458_54CDE0::~C_vt629458_54CDE0()
{
    if (!World_54CDE0()->game_state_29) {
        RGE_Player** players = World_54CDE0()->players_4c;
        int n = World_54CDE0()->player_count_48;
        int i;
        if (state_0c == 6) {
            for (i = 1; i < n; i++)
                if (i != unit_08->owner_0c->player_id)
                    ((RGE_Action_Object*)unit_08)->Unexplore_F4(players[i], 1, -1, 0);
        }
        if (state_0c == 7) {
            for (i = 1; i < n; i++)
                if (i != unit_08->owner_0c->player_id)
                    ((RGE_Action_Object*)unit_08)->Unexplore_F4(players[i], 0, -1, 0);
            if (!((TRIBE_World*)World_54CDE0())->field_200) {
                G54CDE0* u = (G54CDE0*)unit_08;
                RGE_Player* pl = ((RGE_Action_Object*)u)->owner_0c;
                int found = 0;
                G54CDE0** items = ((L54CDE0*)pl->list_78)->items_4;
                int cnt = pl->list_78->count;
                for (int j = 0; j < cnt; j++) {
                    G54CDE0* o = items[j];
                    if (o != u && o->master_08->id_10 == 0x114 && o->state_48 >= 2) {
                        found = 1;
                        break;
                    }
                }
                g_game_6645c4->Clear_422240(pl->player_id);
                if (found)
                    g_game_6645c4->SetBound_422260(unit_08->owner_0c->player_id, (int)countdown_40);
            }
        }
        g_game_6645c4->Notify_40(0x6e, unit_08->owner_0c->player_id, 0,
                            ((RGE_Action_Object*)unit_08)->id_04, 0);
    }
}
#endif

MATCH_FUNC(0x54CF90)
void TRIBE_Action_Gen_Wonder_Victory::Activate_54CF90(unsigned char v)
{
    if (v != 0)
        SetState_4015F0(2);
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x54CFB0)
void TRIBE_Action_Gen_Wonder_Victory::SetState_54CFB0(unsigned char st)
{
    state_0c = st;
    switch (st) {
    case 7: {
        RGE_Player** players = g_game_6645c4->world_41C->players_4c;
        int n = g_game_6645c4->world_41C->player_count_48;
        for (int i = 1; i < n; i++) {
            if (i != actor_08->owner_0c->player_id) {
                actor_08->Unexplore_F4(players[i], 1, -1, 0);
                actor_08->Explore_F0(players[i], 0, -1, 0);
            }
        }
        if (!((TRIBE_World*)g_game_6645c4->world_41C)->field_200)
            g_game_6645c4->SetBound_422260(actor_08->owner_0c->player_id, (int)countdown_40);
        g_game_6645c4->Notify_40(0x6d, actor_08->owner_0c->player_id, (int)countdown_40,
                            actor_08->id_04, 0);
        break;
    }
    case 6: {
        RGE_Player** players = g_game_6645c4->world_41C->players_4c;
        int n = g_game_6645c4->world_41C->player_count_48;
        for (int i = 1; i < n; i++)
            if (i != actor_08->owner_0c->player_id)
                actor_08->Explore_F0(players[i], 1, -1, 0);
        g_game_6645c4->Notify_40(0x6c, actor_08->owner_0c->player_id, (int)countdown_40,
                            actor_08->id_04, 0);
        break;
    }
    }
}
#endif

#ifndef MATCHED_NATIVE
// 0x54D120 — update: state 2 waits for the unit (+0x21D clear, then state 6),
// state 6 for its owner to hold it (unit state 2, then state 7); state 7
// counts the +0x2C timer down at twice the world rate, mirrors it into the
// 0x422260 countdown, warns at 1000 / 500 (0x82 / 0x83, once each) and ends
// the game for the owner (0x4ACBC0, world +0x2A = 100) when it runs out.
MATCH_FUNC(0x54D120)
char TRIBE_Action_Gen_Wonder_Victory::Update_54D120()
{
    RGE_Action_Object* u = actor_08;
    if (u->owner_0c->b_a2)
        u->ZeroHp_74();
    switch (state_0c) {
    case 7:
        if (timer_2C > 0.0f) {
            RGE_Action_Object* v = actor_08;
            timer_2C = timer_2C - v->owner_0c->world_8c->delta_sec_a8 * 2.0f;
            if (timer_2C < 0.0f)
                timer_2C = 0.0f;
            if (((TRIBE_World*)g_game_6645c4->world_41C)->field_200)
                break;
            g_game_6645c4->SetBound_422260(v->owner_0c->player_id, (int)timer_2C);
            if (timer_2C == 0.0f) {
                actor_08->owner_0c->M_4ACBC0();
                g_game_6645c4->world_41C->game_over_2a = 100;
                return 0;
            }
            int t = (int)timer_2C;
            if (t < 1000 && !warned_1000_44) {
                g_game_6645c4->Notify_40(0x82, actor_08->owner_0c->player_id, 1000,
                                    actor_08->id_04, 0);
                warned_1000_44 = 1;
            }
            if (t < 500 && !warned_500_45) {
                g_game_6645c4->Notify_40(0x83, actor_08->owner_0c->player_id, 500,
                                    actor_08->id_04, 0);
                warned_500_45 = 1;
            }
        }
        break;
    case 6:
        if (actor_08->object_state_48 == 2)
            SetState_4015F0(7);
        break;
    case 2:
        if (!((TRIBE_Building_Object*)actor_08)->field_21D)
            SetState_4015F0(6);
        break;
    }
    return 0;
}
#endif
