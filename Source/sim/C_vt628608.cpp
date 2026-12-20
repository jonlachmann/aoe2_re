#include "C_vt628608.hpp"

#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
// 0x541020 — three-argument constructor wrapper with type word 0x79.
extern char g_vt_628608;
MATCH_FUNC(0x541020)
C_vt628608* C_vt628608::Init_541020(int a1, int a2)
{
    ((C_vt61C524*)this)->Init_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_628608;
    this->actionType_04 = 0x79;
    return this;
}

// 0x541050 — two-argument constructor wrapper, field +0x30.
extern char g_vt_628608f;
MATCH_FUNC(0x541050)
C_vt628608* C_vt628608::Init_541050(int a1, int a2)
{
    ((C_vt61C524*)this)->Init_409600(a1, 1);
    *(void**)this = &g_vt_628608f;
    this->actionType_04 = 0x79;
    this->task_30 = (S589AF0*)a2;
    return this;
}

// 0x541080 — vtable +0x1C: code 100, and deselect a selected unit.
#ifndef MATCHED_NATIVE
#include "ui/C_vt622368.hpp"
class U541080 {
public:
    char pad_00[0x0c];
    C_vt622368* owner_0c;         // +0x0C
    char pad_10[0x36 - 0x10];
    unsigned char sel_36;         // +0x36
    unsigned char sel_37;         // +0x37
};
MATCH_FUNC(0x541080)
void C_vt628608::Activate_541080(char a)
{
    SetState_4015F0(100);
    U541080* u = ((U541080*)actor_08);
    if (u->sel_36 & 1)
    {
        u->owner_0c->SelectRemove_4AD860((S622368Item*)u);
        ((U541080*)actor_08)->sel_37 = 0;
    }
}
#endif

MATCH_FUNC(0x5410B0)
void C_vt628608::SetState_5410B0(unsigned char v)
{
    state_0c = v;
    if (v == 0x64) {
        char* a = (char*)actor_08;
        char* b = *(char**)(a + 0xc);
        char* c = *(char**)(b + 0xa8);
        *(int*)&timer_2C = *(int*)(c + 0x90);
    }
}

// 0x5410E0 — vtable +0x28 update: states 100/101 wait (+0x2C countdown) while
// the unit is busy (+0x4F), then hand over (0x531470(8), state 0x65); states
// 102/103 wait until it is free again, then 0x531470(7) / state 0x67 (from
// 102) or the unit's slot +0x74 and state 1.
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
class U5410E0Player { public: char pad_00[0x8c]; C_vt62D238* world_8c; };
#include "sim/C_vt627428.hpp"   // folded: U5410E0
MATCH_FUNC(0x5410E0)
char C_vt628608::Update_5410E0()
{
    switch (state_0c) {
    case 100:
    case 101: {
        C_vt627428* u = (C_vt627428*)actor_08;
        if (!u->worker_num_4f) {
            SetState_4015F0(0x66);
            break;
        }
        u->SetAttr_52B350(1000.0f, 0, 0);
        if (state_0c == 100) {
            timer_2C -= ((U5410E0Player*)((C_vt627428*)actor_08)->owner_0c)->world_8c->delta_sec_a8;
            if (timer_2C <= 0.0f) {
                ((C_vt627428*)actor_08)->M_531470(8);
                SetState_4015F0(0x65);
            }
        }
        break;
    }
    case 102:
    case 103: {
        C_vt627428* u = (C_vt627428*)actor_08;
        if (u->worker_num_4f > 0) {
            SetState_4015F0(0x64);
            break;
        }
        timer_2C -= ((U5410E0Player*)u->owner_0c)->world_8c->delta_sec_a8;
        if (timer_2C <= 0.0f) {
            if (state_0c == 0x66) {
                u->M_531470(7);
                SetState_4015F0(0x67);
                break;
            }
            u->ZeroHp_74();
            SetState_4015F0(1);
        }
        break;
    }
    case 1:
        return 1;
    }
    return 0;
}
