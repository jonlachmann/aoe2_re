#include "Function.hpp"
#include "ui/S4ACC60.hpp"
#include "ui/S4AGetBulk.hpp"
#include "ui/S4ASetBulk.hpp"

// 0x4ACB80 — reset-slot one: only when the +0xA2 gate is clear.
MATCH_FUNC(0x4ACB80)
void S4ACC60::SetOne_4ACB80()
{
    if (field_a2 == 0)
        V1(1);
}

// 0x4ACBA0 — reset-slot two: only when the +0xA2 gate is clear.
MATCH_FUNC(0x4ACBA0)
void S4ACC60::SetTwo_4ACBA0()
{
    if (field_a2 == 0)
        V1(2);
}

// Local view of the +0x8C world for the 4ACBC0/4ACC80 scans.
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30

// 0x4ACBC0 — reset slot one on this player, then per other player: slot one
// when both sides are valid (+0x154) and neither holds the other in its +0xD4
// table, else slot two.
MATCH_FUNC(0x4ACBC0)
void S4ACC60::M_4ACBC0()
{
    SetOne_4ACB80();
    for (int i = 1; i < world_8c->player_count_48; i++) {
        if (i == player_id)
            continue;
        if (valid_154 != 0 && Stance_4AD440(i) == 0 &&
            ((S4ACC60**)world_8c->players_4c)[i]->Stance_4AD440(player_id) == 0 &&
            ((S4ACC60**)world_8c->players_4c)[i]->valid_154 != 0)
            ((S4ACC60**)world_8c->players_4c)[i]->SetOne_4ACB80();
        else
            ((S4ACC60**)world_8c->players_4c)[i]->SetTwo_4ACBA0();
    }
}

// 0x4ACC60 — clear gate -> the +0x84 score subobject's 0x5D17D0 state query;
// gate value 2 reports true without the query.
MATCH_FUNC(0x4ACC60)
bool S4ACC60::Check_4ACC60()
{
    if (field_a2 != 2)
        return field_84->Check_5D17D0();
    return true;
}

// 0x4ACC80 — reset/scan gate: with +0xA2 == 2 or a <=1 player count it returns
// the true flag untouched; otherwise it zeroes `out` and scans players 1..count-1,
// failing when a player with a zero +0xD4 byte also reports nonzero through
// 4AD440(player_id) or a zero +0x154 flag; `start` preserves the caller's `*out`
// so only an unchanged counter returns true. The `o` copy of `out` frees the
// argument home for `ret` (original keeps ret at [esp+0x14]).
MATCH_FUNC(0x4ACC80)
char S4ACC60::M_4ACC80(int* out)
{
    int start = *out;
    int* o = out;
    char ret = 1;
    if (field_a2 != 2) {
        *o = 0;
        for (int i = 1; i < world_8c->player_count_48; i++) {
            if (table_d4[i] == 0 &&
                (((S4ACC60*)((S4ACC60**)world_8c->players_4c)[i])->Stance_4AD440(player_id) != 0 ||
                 ((S4ACC60*)((S4ACC60**)world_8c->players_4c)[i])->valid_154 == 0)) {
                ret = 0;
                break;
            }
            (*o)++;
        }
    }
    if (start >= 0 && *o != start)
        return 0;
    return ret;
}

// 0x4AD420/0x4AD430 — set/get the +0x154 per-player valid flag byte.
MATCH_FUNC(0x4AD420)
void S4ASetBulk::SetByte_4AD420(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x154) = v;
}

MATCH_FUNC(0x4AD430)
unsigned char S4AGetBulk::Get_4AD430()
{
    return *(unsigned char*)((char*)this + 0x154);
}

// 0x4AD440 — byte table at +0xD4 indexed by the index argument.
MATCH_FUNC(0x4AD440)
char S4ACC60::Stance_4AD440(int index)
{
    char* base = (char*)table_d4;
    return base[index];
}
