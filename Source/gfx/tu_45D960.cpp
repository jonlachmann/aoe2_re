// C_cluster_45DAB0 — per-object player-mask watcher (0x45D9B0..0x45DCB0 region).
// +0x08 count, +0x0C tracked objects, +0x10 pointers to each object's live
// player bitmask, +0x14 last-seen mask, +0x18 object ids. 0x45DAB0 removes an
// entry (swap-with-last); 0x45DB50 diffs masks and notifies newly-set players.
#include "Function.hpp"
#include "crt/crt_callees.hpp"
#include "C_cluster_45DAB0.hpp"
#include <string.h>

#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
class RGE_Player;
class TrkObj45DB {
public:
    char pad_00[PAD(4, 8)];
    int id_04;
    RGE_Master_Static_Object* type_08;
    RGE_Player* player_0c;
    char pad_10[PAD(0x38 - 0x10, 64)];
    float x_38;
    float y_3c;
    float z_40;
    char pad_44[PAD(0x15c - 0x44, 380)];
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
    char pad_00[PAD(0x3cc, 1212)];
    TrkView45DB* view_3cc;
};
#include "ui/C_vt622368.hpp"   // folded: TrkPlayer45DB
#include "engine-late/C_vt62D238.hpp"   // folded: TrkWorld45DB
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer



// 0x45D960 — init: four calloc'd arrays of cap entries, owner player, count 0.
MATCH_FUNC(0x45D960)
C_cluster_45DAB0* C_cluster_45DAB0::Init_45D960(RGE_Player* g, int cap)
{
    objs_0c = (TrkObj45DB**)calloc_5F8FF0(cap, sizeof(void*));
    masks_10 = (unsigned int**)calloc_5F8FF0(cap, sizeof(void*));
    prev_14 = (unsigned int*)calloc_5F8FF0(cap, 4);
    ids_18 = (int*)calloc_5F8FF0(cap, 4);
    cap_04 = cap;
    game_00 = g;
    count_08 = 0;
    return this;
}

// 0x45D9B0 — free the four arrays.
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
                    RGE_Player* pl = game_00->world_8c->players_4c[p];
                    ((TrkPlayerInfo45DB*)pl->masters_74)->view_3cc->Notify_64(pl, objs_0c[i]->x_38, objs_0c[i]->y_3c, objs_0c[i]->z_40, objs_0c[i]);
                    if (game_00->world_8c->players_4c[p]->Get_48F970())
                        game_00->world_8c->players_4c[p]->Notify_4AE900(-1, p, 0x20d, objs_0c[i]->id_04, 0, 0);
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
    TrkObj45DB** o = (TrkObj45DB**)calloc_5F8FF0(cap_04, sizeof(void*));
    unsigned int** m = (unsigned int**)calloc_5F8FF0(cap_04, sizeof(void*));
    unsigned int* pv = (unsigned int*)calloc_5F8FF0(cap_04, 4);
    int* id = (int*)calloc_5F8FF0(cap_04, 4);
    memcpy(o, objs_0c, count_08 * sizeof(*o));
    memcpy(m, masks_10, count_08 * sizeof(*m));
    memcpy(pv, prev_14, count_08 * sizeof(*pv));
    memcpy(id, ids_18, count_08 * sizeof(*id));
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
