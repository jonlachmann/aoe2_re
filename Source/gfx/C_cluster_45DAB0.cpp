// C_cluster_45DAB0 — per-object player-mask watcher (0x45D9B0..0x45DCB0 region).
// +0x08 count, +0x0C tracked objects, +0x10 pointers to each object's live
// player bitmask, +0x14 last-seen mask, +0x18 object ids. 0x45DAB0 removes an
// entry (swap-with-last); 0x45DB50 diffs masks and notifies newly-set players.
#include "Function.hpp"
#include "C_cluster_45DAB0.hpp"
#include <string.h>

#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
class C_vt622368;
class TrkObj45DB {
public:
    int pad_00;
    int id_04;
    C_vt621200* type_08;
    C_vt622368* player_0c;
    char pad_10[0x38 - 0x10];
    float x_38;
    float y_3c;
    float z_40;
    char pad_44[0x15c - 0x44];
    unsigned int mask_15c;
    unsigned char seen_160;
};
class TrkView45DB {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0a(); virtual void V0b();
    virtual void V0c(); virtual void V0d(); virtual void V0e(); virtual void V0f();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18();
    virtual void Notify_64(void* player, float x, float y, float z, TrkObj45DB* obj);
};
class TrkPlayerInfo45DB {
public:
    char pad_00[0x3cc];
    TrkView45DB* view_3cc;
};
class TrkPlayer45DB {
public:
    virtual void P00(); virtual void P01(); virtual void P02(); virtual void P03(); virtual void P04(); virtual void P05(); virtual void P06(); virtual void P07(); virtual void P08(); virtual void P09(); virtual void P0a(); virtual void P0b(); virtual void P0c(); virtual void P0d(); virtual void P0e(); virtual void P0f(); virtual void P10(); virtual void P11(); virtual void P12(); virtual void P13(); virtual void P14(); virtual void P15(); virtual void P16(); virtual void P17(); virtual void P18(); virtual void P19(); virtual void P1a(); virtual void P1b(); virtual void P1c(); virtual void P1d(); virtual void P1e(); virtual void P1f(); virtual void P20(); virtual void P21(); virtual void P22(); virtual void P23(); virtual void P24(); virtual void P25(); virtual void P26(); virtual void P27(); virtual void P28(); virtual void P29(); virtual void P2a(); virtual void P2b(); virtual void P2c(); virtual void P2d(); virtual void P2e(); virtual void P2f(); virtual void P30(); virtual void P31(); virtual void P32(); virtual void P33(); virtual void P34(); virtual void P35(); virtual void P36(); virtual void P37(); virtual void P38(); virtual void P39(); virtual void P3a(); virtual void P3b(); virtual void P3c(); virtual void P3d(); virtual void P3e(); virtual void P3f(); virtual void P40(); virtual void P41(); virtual void P42(); virtual void P43(); virtual void P44(); virtual void P45(); virtual void P46();
    virtual void Send_11c(int a, int b, int c, int d, int e, int f);
    char pad_04[0x74 - 0x04];
    TrkPlayerInfo45DB* info_74;
    int Get_48F970();
};
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer


extern void* __cdecl calloc_5F8FF0(int n, int size);

// 0x45D960 — init: four calloc'd arrays of cap entries, owner player, count 0.
MATCH_FUNC(0x45D960)
C_cluster_45DAB0* C_cluster_45DAB0::Init_45D960(C_vt622368* g, int cap)
{
    objs_0c = (TrkObj45DB**)calloc_5F8FF0(cap, 4);
    masks_10 = (unsigned int**)calloc_5F8FF0(cap, 4);
    prev_14 = (unsigned int*)calloc_5F8FF0(cap, 4);
    ids_18 = (int*)calloc_5F8FF0(cap, 4);
    cap_04 = cap;
    game_00 = g;
    count_08 = 0;
    return this;
}

// 0x45D9B0 — free the four arrays.
extern void __cdecl free_5F90B0(void* p);
MATCH_FUNC(0x45D9B0)
void C_cluster_45DAB0::Free_45D9B0()
{
    if (objs_0c)
        free_5F90B0(objs_0c);
    if (masks_10)
        free_5F90B0(masks_10);
    if (prev_14)
        free_5F90B0(prev_14);
    if (ids_18)
        free_5F90B0(ids_18);
}

// 0x45DA00 — track o (only when owned by this player, not yet tracked); the
// watched mask is the given pointer, or o+0x15C for kind>=50 objects with +0x160 set.
MATCH_FUNC(0x45DA00)
int C_cluster_45DAB0::Add_45DA00(TrkObj45DB* o, unsigned int* mask)
{
    if (count_08 >= cap_04)
        Grow_45DCB0(30);
    if (o->player_0c->player_id != game_00->player_id)
        return 0;
    if (count_08 > 0)
        for (int i = 0; i < count_08; i++)
            if (objs_0c[i] == o)
                return 0;
    objs_0c[count_08] = o;
    masks_10[count_08] = mask;
    prev_14[count_08] = *mask;
    ids_18[count_08] = o->id_04;
    if (o->type_08->type_04 >= 50 && o->seen_160 > 0)
        masks_10[count_08] = &o->mask_15c;
    count_08++;
    return 1;
}

// 0x45DAB0 — untrack o: swap the last entry into its slot, clear the tail.
MATCH_FUNC(0x45DAB0)
int C_cluster_45DAB0::Remove_45DAB0(TrkObj45DB* o)
{
    if (count_08 <= 0)
        return 0;
    for (int i = 0; i < count_08; i++) {
        if (objs_0c[i] == o) {
            count_08--;
            if (i < count_08) {
                objs_0c[i] = objs_0c[count_08];
                masks_10[i] = masks_10[count_08];
                prev_14[i] = prev_14[count_08];
                ids_18[i] = ids_18[count_08];
            }
            objs_0c[count_08] = 0;
            masks_10[count_08] = 0;
            prev_14[count_08] = 0;
            ids_18[count_08] = 0;
            return 1;
        }
    }
    return 0;
}

// 0x45DB50 — for each entry whose mask changed: if the object still resolves by
// id, notify every player bit (from bit 1, skipping the local player at
// game+0x9C) via view slot +0x64 and, when 0x48F970 is set, player slot
// +0x11C (msg 0x20D); otherwise remember it and drop it after the loop.
MATCH_FUNC(0x45DB50)
void C_cluster_45DAB0::Update_45DB50()
{
    TrkObj45DB* bad = 0;
    if (count_08 <= 0)
        return;
    for (int i = 0; i < count_08; i++) {
        unsigned int cur = *masks_10[i];
        if (cur == prev_14[i])
            continue;
        if (objs_0c[i] != 0 && ((TrkObj45DB*)game_00->world_8c->GetObject_5EA420(ids_18[i])) == objs_0c[i]) {
            int p = 1;
            unsigned int bits = ((prev_14[i] ^ cur) >> 1) & (prev_14[i] >> 1) & 0x7fff;
            while (bits) {
                if ((bits & 1) == 1 && p != game_00->player_id) {
                    TrkPlayer45DB* pl = ((TrkPlayer45DB**)game_00->world_8c->players_4c)[p];
                    pl->info_74->view_3cc->Notify_64(pl, objs_0c[i]->x_38, objs_0c[i]->y_3c, objs_0c[i]->z_40, objs_0c[i]);
                    if (((TrkPlayer45DB**)game_00->world_8c->players_4c)[p]->Get_48F970())
                        ((TrkPlayer45DB**)game_00->world_8c->players_4c)[p]->Send_11c(-1, p, 0x20d, objs_0c[i]->id_04, 0, 0);
                }
                p++;
                bits >>= 1;
            }
        } else {
            bad = objs_0c[i];
        }
        prev_14[i] = cur;
    }
    if (bad)
        Remove_45DAB0(bad);
}

// 0x45DCB0 — grow the capacity by `by`: new arrays, copy the live entries,
// free the old ones.
#pragma intrinsic(memcpy)
MATCH_FUNC(0x45DCB0)
void C_cluster_45DAB0::Grow_45DCB0(int by)
{
    cap_04 += by;
    TrkObj45DB** o = (TrkObj45DB**)calloc_5F8FF0(cap_04, 4);
    unsigned int** m = (unsigned int**)calloc_5F8FF0(cap_04, 4);
    unsigned int* pv = (unsigned int*)calloc_5F8FF0(cap_04, 4);
    int* id = (int*)calloc_5F8FF0(cap_04, 4);
    memcpy(o, objs_0c, count_08 * 4);
    memcpy(m, masks_10, count_08 * 4);
    memcpy(pv, prev_14, count_08 * 4);
    memcpy(id, ids_18, count_08 * 4);
    free_5F90B0(objs_0c);
    free_5F90B0(masks_10);
    free_5F90B0(prev_14);
    free_5F90B0(ids_18);
    objs_0c = o;
    masks_10 = m;
    prev_14 = pv;
    ids_18 = id;
}
#pragma function(memcpy)
