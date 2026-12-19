#include "C_vt629458.hpp"
#include "engine-late/C_vt62C9CC.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td54cde0 {
public:
    void Other_54cde0();
};
// 0x54CC60 / 0x54CD30 — ctors (saved game / unit): base action 0x4095A0 /
// 0x409600, vptr 0x629458, code 0x78; +0x40 range (default by difficulty).
#ifndef MATCHED_NATIVE
int __cdecl sub_4BE980(int file, void* buf, int len);
extern float g_6611fc;                // data file version
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
class T54CC60Unit { public: char pad_00[0x0c]; C_vt622368* owner_0c; };
class T54CC60Action {
public:
    T54CC60Action(int unit, int a2);
    T54CC60Action(int file, int unit, int a3);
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
    C_vt629458_54CC60(int file, int unit);
    float f40;                    // +0x40
    unsigned char b44;            // +0x44
    unsigned char b45;            // +0x45
};
class C_vt629458_54CD30 : public T54CC60Action {
public:
    C_vt629458_54CD30(int unit);
    float f40;                    // +0x40
    unsigned char b44;            // +0x44
    unsigned char b45;            // +0x45
};
MATCH_FUNC(0x54CC60)
C_vt629458_54CC60::C_vt629458_54CC60(int file, int unit)
    : T54CC60Action(file, unit, 1)
{
    code_04 = 0x78;
    b44 = 0;
    b45 = 0;
    if (g_6611fc >= 9.33f)
        sub_4BE980(file, &f40, 4);
    else
        f40 = 2000.0f;
    if (state_0c == 7)
        g_6645c4->SetBound_422260(unit_08->owner_0c->player_id, (int)f2c);
}
#endif

MATCH_FUNC(0x54CD10)
C_vt629458* C_vt629458::D_54CD10(int flags)
{
    ((Td54cde0*)this)->Other_54cde0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x54CD30)
C_vt629458_54CD30::C_vt629458_54CD30(int unit)
    : T54CC60Action(unit, 1)
{
    code_04 = 0x78;
    b44 = 0;
    b45 = 0;
    switch (g_6645c4->Get_5BAD70()) {
    case 0:
    case 1:
    case 2:
        f40 = 2000.0f;
        break;
    case 4:
        f40 = 3500.0f;
        break;
    case 5:
        f40 = 4000.0f;
        break;
    case 3:
    default:
        f40 = 3000.0f;
        break;
    }
    f2c = f40;
}
#endif

MATCH_FUNC(0x54CF90)
void C_vt629458::Activate_54CF90(unsigned char v)
{
    if (v != 0)
        SetState_4015F0(2);
}

// 0x54CFB0 — set state (vtable +0x5C): state 7 (monument held) hides
// the unit from, then re-reveals it to, every other player, arms the 0x422260
// countdown unless the world's +0x200 flag is set and announces 0x6D; state
// 6 reveals it to the others and announces 0x6C (both with the +0x40 time).
#ifndef MATCHED_NATIVE
#include "engine-late/C_vt62D238.hpp"
class U54CFB0 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b(); virtual void v1c(); virtual void Update_74();
    virtual void v1e(); virtual void v1f(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v2a(); virtual void v2b(); virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v3a(); virtual void v3b();
    virtual void Vis_F0(void* player, int a, int b, int c);   // +0xF0
    virtual void Unvis_F4(void* player, int a, int b, int c);   // +0xF4
    int field_04;                 // +0x04
    char pad_08[0x0c - 0x08];
    C_vt622368* owner_0c;      // +0x0C
    char pad_10[0x48 - 0x10];
    unsigned char state_48;       // +0x48
    char pad_49[0x21d - 0x49];
    char b21d;                    // +0x21D
};
class W54D120 { public: char pad_00[0xa8]; float dt_a8; };
class P54D120 {
public:
    char pad_00[0x8c];
    W54D120* world_8c;            // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
    char pad_a0[0xa2 - 0xa0];
    char bA2;                     // +0xA2
    void M_4ACBC0();
};
MATCH_FUNC(0x54CFB0)
void C_vt629458::SetState_54CFB0(unsigned char st)
{
    state_0c = st;
    switch (st) {
    case 7: {
        T5E5CF0Player** players = g_6645c4->world_41C->players_4c;
        int n = g_6645c4->world_41C->player_count_48;
        for (int i = 1; i < n; i++) {
            if (i != ((U54CFB0*)actor_08)->owner_0c->player_id) {
                ((U54CFB0*)actor_08)->Unvis_F4(players[i], 1, -1, 0);
                ((U54CFB0*)actor_08)->Vis_F0(players[i], 0, -1, 0);
            }
        }
        if (!((C_TribeWorld*)g_6645c4->world_41C)->field_200)
            g_6645c4->SetBound_422260(((U54CFB0*)actor_08)->owner_0c->player_id, (int)f40);
        g_6645c4->Notify_40(0x6d, ((U54CFB0*)actor_08)->owner_0c->player_id, (int)f40,
                            ((U54CFB0*)actor_08)->field_04, 0);
        break;
    }
    case 6: {
        T5E5CF0Player** players = g_6645c4->world_41C->players_4c;
        int n = g_6645c4->world_41C->player_count_48;
        for (int i = 1; i < n; i++)
            if (i != ((U54CFB0*)actor_08)->owner_0c->player_id)
                ((U54CFB0*)actor_08)->Vis_F0(players[i], 1, -1, 0);
        g_6645c4->Notify_40(0x6c, ((U54CFB0*)actor_08)->owner_0c->player_id, (int)f40,
                            ((U54CFB0*)actor_08)->field_04, 0);
        break;
    }
    }
}

// 0x54D120 — update: state 2 waits for the unit (+0x21D clear, then state 6),
// state 6 for its owner to hold it (unit state 2, then state 7); state 7
// counts the +0x2C timer down at twice the world rate, mirrors it into the
// 0x422260 countdown, warns at 1000 / 500 (0x82 / 0x83, once each) and ends
// the game for the owner (0x4ACBC0, world +0x2A = 100) when it runs out.
MATCH_FUNC(0x54D120)
char C_vt629458::Update_54D120()
{
    U54CFB0* u = (U54CFB0*)actor_08;
    if (((P54D120*)u->owner_0c)->bA2)
        u->Update_74();
    switch (state_0c) {
    case 7:
        if (timer_2C > 0.0f) {
            U54CFB0* v = (U54CFB0*)actor_08;
            timer_2C = timer_2C - ((P54D120*)v->owner_0c)->world_8c->dt_a8 * 2.0f;
            if (timer_2C < 0.0f)
                timer_2C = 0.0f;
            if (((C_TribeWorld*)g_6645c4->world_41C)->field_200)
                break;
            g_6645c4->SetBound_422260(((P54D120*)v->owner_0c)->id_9c, (int)timer_2C);
            if (timer_2C == 0.0f) {
                ((P54D120*)((U54CFB0*)actor_08)->owner_0c)->M_4ACBC0();
                g_6645c4->world_41C->game_over_2a = 100;
                return 0;
            }
            int t = (int)timer_2C;
            if (t < 1000 && !b44) {
                g_6645c4->Notify_40(0x82, ((P54D120*)((U54CFB0*)actor_08)->owner_0c)->id_9c, 1000,
                                    ((U54CFB0*)actor_08)->field_04, 0);
                b44 = 1;
            }
            if (t < 500 && !b45) {
                g_6645c4->Notify_40(0x83, ((P54D120*)((U54CFB0*)actor_08)->owner_0c)->id_9c, 500,
                                    ((U54CFB0*)actor_08)->field_04, 0);
                b45 = 1;
            }
        }
        break;
    case 6:
        if (((U54CFB0*)actor_08)->state_48 == 2)
            SetState_4015F0(7);
        break;
    case 2:
        if (!((U54CFB0*)actor_08)->b21d)
            SetState_4015F0(6);
        break;
    }
    return 0;
}

// 0x54CDE0 — dtor: unless the game is over, drop the visibility the held
// monument gave (state 6: the others' +1 reveal, state 7: the hide) and, for
// state 7 outside scenarios, clear the owner's 0x422240 countdown and re-arm
// it (0x422260) when the owner holds another type-0x114 unit; announce 0x6E.
// Then the base action dtor 0x409630.
// WIP: 2 spots: before the 0x422240 / 0x422260 calls the original loads the
// id into edx and g_6645c4 into ecx before the push; ours loads the id into
// ecx, pushes, then g_6645c4 (tried id/arg locals, an inline g getter).
class M54CDE0 { public: char pad_00[0x10]; short id_10; };
class G54CDE0 {
public:
    char pad_00[8];
    M54CDE0* master_08;           // +0x08
    char pad_0c[0x48 - 0x0c];
    unsigned char state_48;       // +0x48
};
struct L54CDE0 { char pad_00[4]; G54CDE0** items_4; int count_8; };
class P54CDE0 { public: char pad_00[0x78]; L54CDE0* units_78; char pad_7c[0x9c - 0x7c]; int id_9c; };
class C_vt629458_54CDE0 : public T54CC60Action {
public:
    ~C_vt629458_54CDE0();
    float f40;                    // +0x40
};
// W7-6: ralog -l: the Clear_422240 id pick (L283) needs one more round-robin
// pick before it (cursor 1, needs 2). Tried an L54CDE0* list local, found/cnt/
// items orders, pl before u, a named id local, a direct owner chain, (short)0x114:
// no gain. SymPad scan 0..63: no change. W8: the Clear and SetBound picks are
// both one round-robin step early, while the notify picks already match, so a
// single extra pick is not enough (needs +1 before Clear and -1 after). Park.
// pickwhatif 2026-12-17: rr cursor +1 just before the Clear_422240 id load (pick 10) alone matches: one extra rr pick is enough (pure count; contra W8).
WIP_FUNC(0x54CDE0)
C_vt629458_54CDE0::~C_vt629458_54CDE0()
{
    if (!g_6645c4->world_41C->game_state_29) {
        T5E5CF0Player** players = g_6645c4->world_41C->players_4c;
        int n = g_6645c4->world_41C->player_count_48;
        int i;
        if (state_0c == 6) {
            for (i = 1; i < n; i++)
                if (i != ((U54CFB0*)unit_08)->owner_0c->player_id)
                    ((U54CFB0*)unit_08)->Unvis_F4(players[i], 1, -1, 0);
        }
        if (state_0c == 7) {
            for (i = 1; i < n; i++)
                if (i != ((U54CFB0*)unit_08)->owner_0c->player_id)
                    ((U54CFB0*)unit_08)->Unvis_F4(players[i], 0, -1, 0);
            if (!((C_TribeWorld*)g_6645c4->world_41C)->field_200) {
                G54CDE0* u = (G54CDE0*)unit_08;
                P54CDE0* pl = (P54CDE0*)((U54CFB0*)u)->owner_0c;
                int found = 0;
                G54CDE0** items = pl->units_78->items_4;
                int cnt = pl->units_78->count_8;
                for (int j = 0; j < cnt; j++) {
                    G54CDE0* o = items[j];
                    if (o != u && o->master_08->id_10 == 0x114 && o->state_48 >= 2) {
                        found = 1;
                        break;
                    }
                }
                g_6645c4->Clear_422240(pl->id_9c);
                if (found)
                    g_6645c4->SetBound_422260(((U54CFB0*)unit_08)->owner_0c->player_id, (int)f40);
            }
        }
        g_6645c4->Notify_40(0x6e, ((U54CFB0*)unit_08)->owner_0c->player_id, 0,
                            ((U54CFB0*)unit_08)->field_04, 0);
    }
}
#endif
