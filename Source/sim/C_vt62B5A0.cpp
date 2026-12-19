#include "C_vt62B5A0.hpp"
#include "engine-late/C_objlists.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "game/C_global_66451C.hpp"
#include "game/C_cluster_423AC0.hpp"

class TGlobal66DB74 { public: void Add_49B660(TB5Obj* o); void Remove_49BBB0(TB5Obj* o); };
extern TGlobal66DB74* g_66db74;
extern float g_61d990;          // 0.0f
extern float g_61c584;          // x87 scale threshold
extern double g_61c690;         // tech-tree output clamp threshold
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);

// Types used by 0x5A0F60.
struct T5A0F60Proto {
    char pad_00[4];
    unsigned char kind_04;        // +0x04
    char pad_05[0x16 - 5];
    short id_16;                  // +0x16
    char pad_18[0x1fa - 0x18];
    short field_1fa;              // +0x1FA
};
struct T5A0F60Obj {
    char pad_00[4];
    int id_04;                    // +0x04
    T5A0F60Proto* proto_08;       // +0x08
};
class T5A0F60List {
public:
    void UnitCreated_5502B0(T5A0F60Obj* obj, int flag);
};
class T5A0F60View {
public:
    virtual void Vt_00(); virtual void Vt_01(); virtual void Vt_02(); virtual void Vt_03();
    virtual void Vt_04(); virtual void Vt_05(); virtual void Vt_06(); virtual void Vt_07();
    virtual void Vt_08(); virtual void Vt_09(); virtual void Vt_10(); virtual void Vt_11();
    virtual void Vt_12(); virtual void Vt_13(); virtual void Vt_14(); virtual void Vt_15();
    virtual void Add_40(T5A0F60Obj* obj);   // slot +0x40
    char pad_04[0x104 - 4];
    T5A0F60List list_104;         // +0x104
};
class T5A0F60Set {
public:
    void Add_499D90(T5A0F60Obj* obj);
};
struct T5A0F60Game {
    char pad_00[0x29];
    unsigned char mode_29;        // +0x29
};
struct T5A0F60Self {
    char pad_00[0x8c];
    T5A0F60Game* game_8c;         // +0x8C
    char pad_90[0x1068 - 0x90];
    T5A0F60View* view_1068;       // +0x1068
    char pad_106c[0x1bd8 - 0x106c];
    T5A0F60Set* set_1bd8;         // +0x1BD8 ids 0x2A/0x2B
    char pad_1bdc[0x1c00 - 0x1bdc];
    T5A0F60Set* set_1c00;         // +0x1C00 kind 0x50 with +0x1FA >= 0
};


class S5A02C0Row {
public:
    char pad_00[0x5a];
    unsigned char field_5a;
};


// 0x59D7F0 — tail-call forwarder to 0x4AC4B0.
extern void sub_4AC4B0();

// 0x5A10E0 — thiscall wrapper around the cdecl helper at 0x55A0D0.
extern void __cdecl sub_55A0D0(int a1);

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);
extern void* __cdecl sub_5F8FF0(int a1, int a2);

// 0x580920 — scan the +0x564 table of 0x18-byte strategic-number records for
// the id at +0x00; 0x32 entries; return the record pointer or null.
MATCH_FUNC(0x580920)
TB5Rec40E4* TB5View40E4::FindSN_580920(int id)
{
    for (int i = 0; i < 0x32; ++i) {
        if (rec_564[i].id_00 == id)
            return &rec_564[i];
    }
    return 0;
}

// 0x580B20 — the dword at +0x3F8 (argument unused).
#include "ui/C_cluster_4ED280.hpp"

MATCH_FUNC(0x580B20)
int T4ED280Bulk::Get_580B20(int unused)
{
    return *(int*)((char*)this + 0x3f8);
}

// 0x580B30 — look up a1 in the +0x564 table and, when its +0x04 key equals a2,
// add a3 to the record counter at +0x0c.
MATCH_FUNC(0x580B30)
void TB5View40E4::AddSN_580B30(int a1, int a2, int a3)
{
    TB5Rec40E4* r = FindSN_580920(a1);
    if (r != 0 && r->key_04 == a2)
        r->count_0c += a3;
}

// 0x590381 — release the +0x00 output table through 5F90B0 and clear it.
#pragma optimize("g", off)
MATCH_FUNC(0x590381)
void TB5Tech::Free_590381()
{
    if (table_00 != 0) {
        sub_5F90B0(table_00);
        table_00 = 0;
    }
}
#pragma optimize("g", on)

// 0x5903AB — return the status halfword (byte +0x04) of entry idx, or -1 when
// idx is outside [0, count_04).
#pragma optimize("g", off)
MATCH_FUNC(0x5903AB)
short TB5Tech::M_5903AB(short idx)
{
    if (idx < 0 || idx >= count_04)
        return -1;
    return ((short*)((char*)table_00 + (idx << 4)))[2];
}
#pragma optimize("g", on)

// 0x5903E6 — clear entry idx's status when it is at least 1 and refresh the
// table, reporting 1; otherwise report 0.
#pragma optimize("g", off)
MATCH_FUNC(0x5903E6)
char TB5Tech::ClearStatus_5903E6(short idx)
{
    if (idx < 0 || idx >= count_04)
        return 0;
    if (((short*)((char*)table_00 + (idx << 4)))[2] >= 1) {
        ((short*)((char*)table_00 + (idx << 4)))[2] = 0;
        Sweep_591290();
        return 1;
    }
    return 0;
}
#pragma optimize("g", on)

// 0x590445 — clear entry idx's status when it is at least 1, reporting 1;
// otherwise report 0 (no refresh).
#pragma optimize("g", off)
MATCH_FUNC(0x590445)
char TB5Tech::ClearStatusNoSweep_590445(short idx)
{
    if (idx < 0 || idx >= count_04)
        return 0;
    if (((short*)((char*)table_00 + (idx << 4)))[2] >= 1) {
        ((short*)((char*)table_00 + (idx << 4)))[2] = 0;
        return 1;
    }
    return 0;
}
#pragma optimize("g", on)

// 0x5900E6 — load ctor: read the entry count and the 0x10-byte entries
// (version-dependent: float/short +0x00, the three +0x06 slots, +0x0C);
// with a3's low byte set, restart every in-progress (status 3) entry
// through 0x5904DD, then refresh 0x591290.
#pragma optimize("", off)
MATCH_FUNC(0x5900E6)
TB5Tech* TB5Tech::Load_5900E6(int fd, C_cluster_58F260* src, C_vt62B5A0* player, int flag)
{
#ifndef MATCHED_NATIVE
    short i;
    int j;
    int k;
    sub_4BE980(fd, (char*)&count_04, 2);
    src_08 = src;
    field_0c = player;
    table_00 = 0;
    if (count_04 > 0) {
        table_00 = sub_5F8FF0(0x10, count_04);
        for (i = 0; i < count_04; i++) {
            if (g_6611fc <= 7.03f)
                sub_4BE980(fd, (char*)table_00 + (i << 4), 2);
            else
                sub_4BE980(fd, (char*)table_00 + (i << 4), 4);
            sub_4BE980(fd, (char*)table_00 + (i << 4) + 4, 2);
            if (g_6611fc >= 10.09f) {
                for (j = 0; j < 3; j++)
                    sub_4BE980(fd, (char*)&((short*)((char*)table_00 + (i << 4)))[j + 3], 2);
            } else {
                for (k = 0; k < 3; k++)
                    ((short*)((char*)table_00 + (i << 4)))[k + 3] = 0;
            }
            if (g_6611fc >= 10.45f)
                sub_4BE980(fd, (char*)table_00 + (i << 4) + 0xc, 2);
        }
        if ((flag & 0xff) != 0) {
            for (i = 0; i < count_04; i++) {
                if (((short*)((char*)table_00 + (i << 4)))[2] == 3) {
                    ((short*)((char*)table_00 + (i << 4)))[2] = 1;
                    Research_5904DD(i);
                }
            }
            Sweep_591290();
        }
    }
#endif
    return this;
}
#pragma optimize("", on)

// 0x59030F — initialize the tech table: adopt the source table at +0x08, the
// world/player object at +0x0C, copy its short count, allocate count*0x10
// output entries at +0, and run the refresh 0x591290 when a3's low byte is set.
#pragma optimize("g", off)
MATCH_FUNC(0x59030F)
TB5Tech* TB5Tech::Init_59030F(C_cluster_58F260* a1, C_vt62B5A0* player, int a3)
{
    src_08 = a1;
    field_0c = player;
    count_04 = a1->count_4;
    if (count_04 > 0)
        table_00 = sub_5F8FF0(0x10, count_04);
    else
        table_00 = 0;
    if ((a3 & 0xff) != 0)
        Sweep_591290();
    return this;
}
#pragma optimize("g", on)

// 0x590D26 — apply the three research slots of record a1: for each flag byte,
// when the record's +0x16 slot equals a2, write a3 (or a3 minus the +0x1C
// slot when a4's low byte is zero) into the output table entry's short slots
// +6/+8/+10, then return. The outer success-first `if` with an explicit
// trailing `continue` reproduces the original's far continue-merge block
// (0xC4 -> jmp 0x42), placed after the store-return merge.
#pragma optimize("g", off)
MATCH_FUNC(0x590D26)
void TB5Tech::M_590D26(short a1, short a2, short a3, int a4)
{
    if (a1 < 0 || a1 >= count_04)
        return;
    C_cluster_58F260_Rec* rec = &src_08->recs_0[a1];
    for (int i = 0; i < 3; i++)
    {
        if (rec->a22[i] && rec->a16[i] == a2)
        {
            if ((a4 & 0xff) != 0)
                ((short*)((char*)table_00 + (a1 << 4)))[i + 3] = a3;
            else
                ((short*)((char*)table_00 + (a1 << 4)))[i + 3] = a3 - rec->a1c[i];
            return;
        }
        continue;
    }
}
#pragma optimize("g", on)

// 0x590793 — when entry idx has status 2 and its output float at +0x00, add v;
// then scale the record's +0x26 value by the world sound factor at
// [field_0c+0xA8]->[0x158] (only when above g_61c584) and compare
// outputFloat[idx] against slot6 + scale: 1 when it is smaller, else clear
// through Research_5904DD and report 0. Bad idx or status != 2 reports 0.
// Built without optimisation ("" off): the /Od stack slots follow the
// local names' hash buckets, and the compare's left operand loads first.
#pragma optimize("", off)
MATCH_FUNC(0x590793)
char TB5Tech::M_590793(short idx, float v)
{
    float mul;   // /Od slots follow the name hash: mul [ebp-8], x [ebp-4]
    float x;
    if (idx < 0 || idx >= count_04)
        return 0;
    if (((short*)((char*)table_00 + (idx << 4)))[2] == 2)
    {
        *(float*)((char*)table_00 + (idx << 4)) += v;
        mul = (float)src_08->recs_0[idx].w26;
        x = *(float*)((char*)(*(char**)((char*)field_0c + 0xa8)) + 0x158);
        if (x > g_61c584)
            mul *= x;
        if (!(*(float*)((char*)table_00 + (idx << 4)) < (float)((short*)((char*)table_00 + (idx << 4)))[6] + mul)) {
            Research_5904DD(idx);
            return 0;
        }
        return 1;
    }
    return 0;
}
#pragma optimize("", on)

// 0x590DF5 — set the research output entry slot at +0xC for index a1: when the
// a3 low byte is set write a2, else write a2 minus the record's +0x26 short.
#pragma optimize("g", off)
MATCH_FUNC(0x590DF5)
void TB5Tech::M_590DF5(short a1, short a2, int a3)
{
    if (a1 < 0 || a1 >= count_04)
        return;
    C_cluster_58F260_Rec* rec = &src_08->recs_0[a1];
    if ((a3 & 0xff) != 0)
        ((short*)((char*)table_00 + (a1 << 4)))[6] = a2;
    else
        ((short*)((char*)table_00 + (a1 << 4)))[6] = a2 - rec->w26;
}
#pragma optimize("g", on)

// 0x59049C — clear every entry's status; reports 1.
#pragma optimize("", off)
MATCH_FUNC(0x59049C)
char TB5Tech::Clear_59049C()
{
    for (int i = 0; i < count_04; i++)
        ((short*)((char*)table_00 + (i << 4)))[2] = 0;
    return 1;
}
#pragma optimize("", on)

// 0x5904DD — begin research on entry idx. Guard range; require the table
// status in (-1,3) then set it to 3; forward to the record sink
// 0x58FAA3(idx, field_0c); refresh 0x591290. For a reachable record
// (idx < src count, w30 >= 0, b2e > 0) send the 0x15 marker, read the six
// cost slots via Costs_59088F and send their amount sum as 0x63. Then per
// idx 0x65/0x66/0x67 feed the +0x1674 resource tracker with mode 0/1/2, and
// for idx in 0x65..0x68, when field_04 is set and the game byte +0x9BE is
// clear, send the four 0x5B..0x5E markers at 1000.0. Reports 1 on success.
#pragma optimize("g", off)
MATCH_FUNC(0x5904DD)
char TB5Tech::Research_5904DD(short idx)
{
    int total = 0;
    if (idx < 0 || idx >= count_04)
        return 0;
    if (((short*)((char*)table_00 + (idx << 4)))[2] < 3 &&
        ((short*)((char*)table_00 + (idx << 4)))[2] > -1)
    {
        ((short*)((char*)table_00 + (idx << 4)))[2] = 3;
        src_08->Forward_58FAA3(idx, (int)field_0c);
        Sweep_591290();
        if (idx < src_08->count_4)
        {
            if (src_08->recs_0[idx].w30 >= 0)
            {
                if (src_08->recs_0[idx].b2e > 0)
                {
                    ((TB5PlayerVt*)field_0c)->Notify_78(0x15, 1.0f, 0);
                    struct T5904DDCosts { int a1, k2, k1, k0, a0, a2; };
                    T5904DDCosts c;
                    Costs_59088F(idx, (short*)&c.k0, (short*)&c.a0, (short*)&c.k1,
                                 (short*)&c.a1, (short*)&c.k2, (short*)&c.a2);
                    total = (short)c.a0 + (short)c.a1 + (short)c.a2;
                    ((TB5PlayerVt*)field_0c)->Notify_78(0x63, (float)total, 0);
                }
            }
        }
        if (idx == 0x65)
            field_0c->res_1674->AddSite_5397F0(0, 0, 0, 0);
        else if (idx == 0x66)
            field_0c->res_1674->AddSite_5397F0(1, 0, 0, 0);
        else if (idx == 0x67)
            field_0c->res_1674->AddSite_5397F0(2, 0, 0, 0);
        if (idx == 0x68 || idx == 0x65 || idx == 0x66 || idx == 0x67)
        {
            if (field_0c->Get_48F970())
            {
                if (g_6645c4->Get9BE_4219E0() == 0)
                {
                    ((TB5PlayerVt*)field_0c)->Notify_78(0 + (idx == 0x68 ? 0x5B : 0), 500.0f, 0);
                    ((TB5PlayerVt*)field_0c)->Notify_78(1 + (idx == 0x68 ? 0x5B : 0), 500.0f, 0);
                    ((TB5PlayerVt*)field_0c)->Notify_78(3 + (idx == 0x68 ? 0x5B : 0), 500.0f, 0);
                    ((TB5PlayerVt*)field_0c)->Notify_78(2 + (idx == 0x68 ? 0x5B : 0), 500.0f, 0);
                }
            }
        }
        return 1;
    }
    return 0;
}
#pragma optimize("g", on)

// 0x59088F — the three (kind, amount) cost pairs of tech id: each flagged
// record slot gives its kind (+0x16) and, for a valid kind, its amount
// (+0x1C plus the entry's +0x06 slot) scaled by the player attribute 0x55
// (0 for ids 0x65..0x67; id 0x198 multiplies it by 0x5A5B90 clamped to
// 1..150). Pairs with no positive amount get kind -1.
#pragma optimize("", off)
MATCH_FUNC(0x59088F)
void TB5Tech::Costs_59088F(short id, short* k0, short* a0, short* k1, short* a1, short* k2, short* a2)
{
    int n;   // /Od slots follow the name hash: n -0xC, f -8, r -4
    float f;
    C_cluster_58F260_Rec* r;
    f = field_0c->attrs[0x55];
    if (id >= 0x65 && id <= 0x67)
        f = 0;
    if (id == 0x198) {
        n = field_0c->M_5A5B90();
        if (n < 1)
            n = 1;
        if (n > 0x96)
            n = 0x96;
        if (f <= g_61c584)
            f = 1.0f;
        f = n * f;
    }
    *k0 = -1;
    *a0 = 0;
    *k1 = -1;
    *a1 = 0;
    *k2 = -1;
    *a2 = 0;
    if (id < 0 || id >= count_04)
        return;
    r = &src_08->recs_0[id];
    if (r->a22[0]) {
        *k0 = r->a16[0];
        if (*k0 >= 0) {
            *a0 = r->a1c[0] + ((short*)((char*)table_00 + (id << 4)))[3];
            if (f > g_61c584)
                *a0 = (short)(*a0 * f);
        }
    }
    if (r->a22[1]) {
        *k1 = r->a16[1];
        if (*k1 >= 0) {
            *a1 = r->a1c[1] + ((short*)((char*)table_00 + (id << 4)))[4];
            if (f > g_61c584)
                *a1 = (short)(*a1 * f);
        }
    }
    if (r->a22[2]) {
        *k2 = r->a16[2];
        if (*k2 >= 0) {
            *a2 = r->a1c[2] + ((short*)((char*)table_00 + (id << 4)))[5];
            if (f > g_61c584)
                *a2 = (short)(*a2 * f);
        }
    }
    if (*a0 <= 0)
        *k0 = -1;
    if (*a1 <= 0)
        *k1 = -1;
    if (*a2 <= 0)
        *k2 = -1;
}
#pragma optimize("", on)

// 0x590AFF — whether the player can afford tech id (status 1 only): each
// flagged cost (scaled as in 0x59088F) against the player attribute,
// resources 0..3 optionally minus the 0x4AEC90 / 0x4AECC0 reservations; the
// first short kind goes to *miss (-1 when the tech is unavailable).
class T590AFFPlayer { public: float Get40_4AEC90(int i); float Get50_4AECC0(int i); };
#pragma optimize("", off)
MATCH_FUNC(0x590AFF)
int TB5Tech::CanAfford_590AFF(short id, short* miss, int sub40, int sub50)
{
    // /Od slots follow the name hash buckets (avail, n, kk, ratio, k, pr, price).
    float avail;
    int n;
    int kk;
    float ratio;
    int k;
    C_cluster_58F260_Rec* pr;
    float price;
    ratio = field_0c->attrs[0x55];
    if (id < 0 || id >= count_04) {
        if (miss)
            *miss = -1;
        return 0;
    }
    pr = &src_08->recs_0[id];
    if (id >= 0x65 && id <= 0x67)
        ratio = 0;
    if (id == 0x198) {
        n = field_0c->M_5A5B90();
        if (n < 1)
            n = 1;
        if (n > 0x96)
            n = 0x96;
        if (ratio <= g_61c584)
            ratio = 1.0f;
        ratio = n * ratio;
    }
    if (((short*)((char*)table_00 + (id << 4)))[2] == 1) {
        for (kk = 0; kk < 3; kk++) {
            k = pr->a16[kk];
            if (k >= 0 && pr->a22[kk]) {
                price = (float)(pr->a1c[kk] + ((short*)((char*)table_00 + (id << 4)))[kk + 3]);
                if (ratio > g_61c584)
                    price = (short)(ratio * price);
                avail = field_0c->attrs[k];
                if (k == 0 || k == 1 || k == 2 || k == 3) {
                    if (sub40)
                        avail = avail - ((T590AFFPlayer*)field_0c)->Get40_4AEC90(k);
                    if (sub50)
                        avail = avail - ((T590AFFPlayer*)field_0c)->Get50_4AECC0(k);
                }
                if (avail < price) {
                    if (miss)
                        *miss = (short)k;
                    return 0;
                }
            }
        }
        return 1;
    }
    if (miss)
        *miss = -1;
    return 0;
}
#pragma optimize("", on)

// 0x590E73 — start researching tech id: civ filter (+0x30 vs civ, -1 = any),
// then 0x590AFF; with pay set, deduct each scaled cost from its resource
// (a shortfall is taken from resource 3 and the resource zeroed) and mark the
// entry in progress (2). *miss gets the missing kind, -1 when unavailable.
#pragma optimize("", off)
MATCH_FUNC(0x590E73)
char TB5Tech::Start_590E73(short id, int pay, short* miss, int civ)
{
    // /Od slots follow the name hash buckets (n, kk, ratio, k, pr, price).
    int n;
    int kk;
    float ratio;
    int k;
    C_cluster_58F260_Rec* pr;
    float price;
    ratio = field_0c->attrs[0x55];
    if (id < 0 || id >= count_04) {
        if (miss)
            *miss = -1;
        return 0;
    }
    pr = &src_08->recs_0[id];
    if (civ > -1 && pr->w30 > -1 && pr->w30 != civ)
        return 0;
    if (id >= 0x65 && id <= 0x67)
        ratio = 0;
    if (id == 0x198) {
        n = field_0c->M_5A5B90();
        if (n < 1)
            n = 1;
        if (n > 0x96)
            n = 0x96;
        if (ratio <= g_61c584)
            ratio = 1.0f;
        ratio = n * ratio;
    }
    if (CanAfford_590AFF(id, miss, 0, 0)) {
        if ((pay & 0xff) != 0) {
            for (kk = 0; kk < 3; kk++) {
                k = pr->a16[kk];
                if (k >= 0 && pr->a22[kk]) {
                    price = (float)(pr->a1c[kk] + ((short*)((char*)table_00 + (id << 4)))[kk + 3]);
                    if (ratio > g_61c584)
                        price = (short)(ratio * price);
                    if (field_0c->attrs[k] < price) {
                        field_0c->attrs[3] = field_0c->attrs[3] - (price - field_0c->attrs[k]);
                        field_0c->attrs[k] = 0;
                    } else {
                        field_0c->attrs[k] = field_0c->attrs[k] - price;
                    }
                }
            }
            ((short*)((char*)table_00 + (id << 4)))[2] = 2;
        }
        return 1;
    }
    if (miss)
        *miss = -1;
    return 0;
}
#pragma optimize("", on)

// 0x5910EE — cancel the in-progress (2) tech id: with refund set, give the
// scaled costs back; status 1, progress 0. Reports 1, else 0.
#pragma optimize("", off)
MATCH_FUNC(0x5910EE)
char TB5Tech::Refund_5910EE(short id, int refund)
{
    short kk;
    float ratio;
    C_cluster_58F260_Rec* pr;
    float price;
    if (id < 0 || id >= count_04)
        return 0;
    pr = &src_08->recs_0[id];
    ratio = field_0c->attrs[0x55];
    if (id >= 0x65 && id <= 0x67)
        ratio = 0;
    if (((short*)((char*)table_00 + (id << 4)))[2] == 2) {
        if ((refund & 0xff) != 0) {
            for (kk = 0; kk < 3; kk++) {
                if (pr->a16[kk] >= 0 && pr->a22[kk]) {
                    price = (float)(pr->a1c[kk] + ((short*)((char*)table_00 + (id << 4)))[kk + 3]);
                    if (ratio > g_61c584)
                        price = (short)(ratio * price);
                    field_0c->attrs[pr->a16[kk]] = price + field_0c->attrs[pr->a16[kk]];
                }
            }
        }
        ((short*)((char*)table_00 + (id << 4)))[2] = 1;
        *(int*)((char*)table_00 + (id << 4)) = 0;
        return 1;
    }
    return 0;
}
#pragma optimize("", on)

// 0x591290 — research progress sweep over the entry table (repeated while
// `flag` is set): available entries (status 0/1) are rejected (-1) when their
// civ (+0x12) doesn't match [field_0c+0x155] or 0x5BB100 is live without
// +0x14, and entry 0x198 when 0x5BB150 or 0x5BB140 is live; otherwise count
// them, count the prerequisite slots (+0x04) whose entry is researched
// (status 3): too few drop the status to 0, else when w26 + slot3 exceeds the
// entry float the status becomes at least 1, otherwise research completes
// (0x5904DD). Status 2 entries count too. With none counted, the player
// attribute 0x27 resets to 1.0 when it equals g_61c690. Reports 1.
// Built without optimisation: /Od stack slots follow the local names' hash
// buckets (file, id, kk, num, cnt2, total, flag).
#pragma optimize("", off)
MATCH_FUNC(0x591290)
char TB5Tech::Sweep_591290()
{
    C_cluster_58F260_Rec* file;
    short id;
    short kk;
    unsigned char num;
    short cnt2;
    short total;
    unsigned char flag;
    total = 0;
    file = src_08->recs_0;
    do {
        flag = 0;
        for (id = 0; id < count_04; id++) {
            if (((short*)((char*)table_00 + (id << 4)))[2] < 2 && ((short*)((char*)table_00 + (id << 4)))[2] > -1) {
                if (file[id].w12 > 0 && (file[id].w12 != ((unsigned char*)field_0c)[0x155]
                                         || (g_6645c4->Get_5BB100() && file[id].w14 == 0))) {
                    ((short*)((char*)table_00 + (id << 4)))[2] = -1;
                    continue;
                }
                if (id == 0x198 && (g_6645c4->Get_5BB150() || g_6645c4->Get_5BB140())) {
                    ((short*)((char*)table_00 + (id << 4)))[2] = -1;
                    continue;
                }
                total++;
                num = 0;
                cnt2 = 0;
                for (kk = 0; kk < 6; kk++) {
                    if (file[id].attr_4[kk] >= 0) {
                        cnt2++;
                        if (((short*)((char*)table_00 + (file[id].attr_4[kk] << 4)))[2] == 3)
                            num++;
                    }
                }
                if (num >= file[id].w10) {
                    if ((float)(file[id].w26 + ((short*)((char*)table_00 + (id << 4)))[6]) <= *(float*)((char*)table_00 + (id << 4))) {
                        Research_5904DD(id);
                        total--;
                    } else {
                        if (((short*)((char*)table_00 + (id << 4)))[2] < 1)
                            ((short*)((char*)table_00 + (id << 4)))[2] = 1;
                    }
                } else {
                    if (((short*)((char*)table_00 + (id << 4)))[2] > 0)
                        ((short*)((char*)table_00 + (id << 4)))[2] = 0;
                }
            } else {
                if (((short*)((char*)table_00 + (id << 4)))[2] == 2)
                    total++;
            }
        }
    } while (flag);
    if (total == 0) {
        if (field_0c->attrs[0x27] == g_61c690)
            field_0c->attrs[0x27] = 1.0f;
    }
    return 1;
}
#pragma optimize("", on)

// 0x591594 — write the entry table (count, then per entry the float,
// status, the three +0x06 slots and +0x0C).
#pragma optimize("", off)
MATCH_FUNC(0x591594)
void TB5Tech::Save_591594(int fd)
{
    short i;
    int j;
    sub_4BEBD0(fd, &count_04, 2);
    for (i = 0; i < count_04; i++) {
        sub_4BEBD0(fd, (char*)table_00 + (i << 4), 4);
        sub_4BEBD0(fd, (char*)table_00 + (i << 4) + 4, 2);
        for (j = 0; j < 3; j++)
            sub_4BEBD0(fd, &((short*)((char*)table_00 + (i << 4)))[j + 3], 2);
        sub_4BEBD0(fd, (char*)table_00 + (i << 4) + 0xc, 2);
    }
}
#pragma optimize("", on)

// 0x59167D — research percentage of idx: in progress (2) = progress * 100 /
// (w26 + slot3) when positive, researched (3) = 100, else 0.
#pragma optimize("", off)
MATCH_FUNC(0x59167D)
short TB5Tech::Pct_59167D(short idx)
{
    short r;
    if (idx < 0 || idx >= count_04)
        return 0;
    if (((short*)((char*)table_00 + (idx << 4)))[2] == 2
        && src_08->recs_0[idx].w26 + ((short*)((char*)table_00 + (idx << 4)))[6] > 0)
        r = (short)(*(float*)((char*)table_00 + (idx << 4)) * 100.0f
                    / (src_08->recs_0[idx].w26 + ((short*)((char*)table_00 + (idx << 4)))[6]));
    else if (((short*)((char*)table_00 + (idx << 4)))[2] == 3)
        r = 100;
    else
        r = 0;
    return r;
}
#pragma optimize("", on)

// 0x591761 / 0x59179E / 0x5917DC / 0x59181A — return record idx's +0x00 name
// pointer / +0x32 short / +0x34 short / +0x2E byte; out-of-range reports the
// default 0x75FBE8 / -1 / -1 / 0.
#pragma optimize("g", off)
MATCH_FUNC(0x591761)
char* TB5Tech::Name_591761(short idx)
{
    if (idx < 0 || idx >= count_04)
        return (char*)0x75fbe8;
    return src_08->recs_0[idx].name_0;
}
MATCH_FUNC(0x59179E)
short TB5Tech::M_59179E(short idx)
{
    if (idx < 0 || idx >= count_04)
        return -1;
    return src_08->recs_0[idx].w32;
}
MATCH_FUNC(0x5917DC)
short TB5Tech::M_5917DC(short idx)
{
    if (idx < 0 || idx >= count_04)
        return -1;
    return src_08->recs_0[idx].w34;
}
MATCH_FUNC(0x59181A)
char TB5Tech::M_59181A(short idx)
{
    if (idx < 0 || idx >= count_04)
        return 0;
    return src_08->recs_0[idx].b2e;
}
#pragma optimize("g", on)

// 0x591855 — grant tech idx with its prerequisites: recurse into every
// prerequisite slot (+0x04) that is available but not researched, then
// complete idx (0x5904DD).
#pragma optimize("", off)
MATCH_FUNC(0x591855)
void TB5Tech::Grant_591855(short idx)
{
    int j;
    int p;
    if (idx < 0 || idx >= count_04)
        return;
    for (j = 0; j < 6; j++) {
        p = src_08->recs_0[idx].attr_4[j];
        if (p >= 0 && ((short*)((char*)table_00 + (p << 4)))[2] < 3 && ((short*)((char*)table_00 + (p << 4)))[2] >= 0)
            Grant_591855((short)p);
    }
    Research_5904DD(idx);
}
#pragma optimize("", on)

// 0x5918FC — complete tech a, then grant every tech (but 0x198) that lists a
// as a prerequisite. Reports 1, 0 for a bad index.
#pragma optimize("", off)
MATCH_FUNC(0x5918FC)
char TB5Tech::Complete_5918FC(short a)
{
    int j;
    int i;
    if (a < 0 || a >= count_04)
        return 0;
    Research_5904DD(a);
    for (i = 0; i < count_04; i++) {
        for (j = 0; j < 6; j++) {
            if (src_08->recs_0[i].attr_4[j] == a && i != 0x198)
                Grant_591855((short)i);
        }
    }
    return 1;
}
#pragma optimize("", on)

// 0x5919A5 — clear (to -1) every table status slot differing from 3 for a1<0
// entries; for a valid index clear only when the status is not 3.
#pragma optimize("g", off)
MATCH_FUNC(0x5919A5)
void TB5Tech::M_5919A5(short a1)
{
    if (a1 < 0)
    {
        for (int i = 0; i < count_04; i++)
            if (((short*)((char*)table_00 + (i << 4)))[2] != 3)
                ((short*)((char*)table_00 + (i << 4)))[2] = -1;
    }
    else if (a1 < count_04 && ((short*)((char*)table_00 + (a1 << 4)))[2] != 3)
    {
        ((short*)((char*)table_00 + (a1 << 4)))[2] = -1;
    }
}
#pragma optimize("g", on)

// 0x591A3D — clear (to 0) every table status slot equal to -1 for a1<0 entries;
// for a valid index clear only when the status is -1.
#pragma optimize("g", off)
MATCH_FUNC(0x591A3D)
void TB5Tech::M_591A3D(short a1)
{
    if (a1 < 0)
    {
        for (int i = 0; i < count_04; i++)
            if (((short*)((char*)table_00 + (i << 4)))[2] == -1)
                ((short*)((char*)table_00 + (i << 4)))[2] = 0;
    }
    else if (a1 < count_04 && ((short*)((char*)table_00 + (a1 << 4)))[2] == -1)
    {
        ((short*)((char*)table_00 + (a1 << 4)))[2] = 0;
    }
}
#pragma optimize("g", on)

// 0x591AD5 / 0x591B0E / 0x591B47 / 0x591B80 — forward a valid entry index to
// the four source-table helpers (this = src_08), reporting -1 for an index
// outside [0, count_04).
#pragma optimize("g", off)
MATCH_FUNC(0x591AD5)
int TB5Tech::M_591AD5(short idx)
{
    if (idx < 0 || idx >= count_04)
        return -1;
    return src_08->M_58FE5A(idx);
}
MATCH_FUNC(0x591B0E)
int TB5Tech::M_591B0E(short idx)
{
    if (idx < 0 || idx >= count_04)
        return -1;
    return src_08->M_58FE93(idx);
}
MATCH_FUNC(0x591B47)
int TB5Tech::M_591B47(short idx)
{
    if (idx < 0 || idx >= count_04)
        return -1;
    return src_08->M_58FECC(idx);
}
MATCH_FUNC(0x591B80)
int TB5Tech::M_591B80(short idx)
{
    if (idx < 0 || idx >= count_04)
        return -1;
    return src_08->M_58FF05(idx);
}
#pragma optimize("g", on)

#ifndef MATCHED_NATIVE
// 0x59BC60 — tribe player load constructor: base player load ctor 0x4A9FD0,
// then the tribe fields read from fd gated by the data version g_6611fc,
// a new tech tree (0x5900E6), resource tracker (0x538660), tech-link object
// (0x591BC0), the AI (0x56AC30, computer players only) and two object sets.
// Local views kept: the EH load ctor needs a polymorphic base view with a
// ctor/dtor, and every new'd member needs a C++ ctor for its EH state.
// WIP: structure, EH states and every read/store match. Remaining: after the
// 9.13 per-player loop (ebx = loop pointer) ours re-zeroes ebx (`xor ebx,ebx`,
// +2 bytes) and stores the +0x1BAE/+0x1BC2 clears from ebx; the original
// clears them with fresh `xor ecx,ecx` / `xor eax,eax`. That shifts the rest
// (scratch-register rotation in the reads that follow; the final +0xA8 load
// is scheduled earlier). Tried: block-scoped loop index, float / inline-helper
// clears, memset forms.
#include "sim/C_cluster_591BC0.hpp"
extern char g_75fc58;
struct T59BC60Game { char pad_00[0x1f4]; void* techsrc_1f4; };
class T59BC60Tech { public: T59BC60Tech(int fd, void* src, void* player, int flag); char pad_00[0x10]; };  // 0x5900E6
class T59BC60Res { public: T59BC60Res(void* owner, int fd); char pad_00[0xcc]; };                         // 0x538660
class T59BC60Ai { public: T59BC60Ai(int id, char* name, void* player, int fd); char pad_00[0x52fc]; };    // 0x56AC30
class T59BC60Set { public: T59BC60Set(); char pad_00[0x10]; };                                            // 0x499CA0
class B59BC60 {
public:
    B59BC60(int fd, T59BC60Game* g, int a3);   // 0x4A9FD0 base player load ctor
    virtual ~B59BC60();                         // 0x4AAB20
    int f_04;                     // +0x04
    char pad_08[0x98 - 8];
    char* name_98;                // +0x98
    int id_9c;                    // +0x9C
    unsigned char b_a0;           // +0xA0
    char pad_a1[0xa8 - 0xa1];
    float* attr_a8;               // +0xA8
    char pad_ac[0x102c - 0xac];
};
class C_vt62B5A0_59BC60 : public B59BC60 {
public:
    C_vt62B5A0_59BC60(int fd, T59BC60Game* g, int a3);
    ~C_vt62B5A0_59BC60();         // 0x59CBE0 (defined there on its own view)
    T59BC60Tech* tech_102c;       // +0x102C
    int f_1030;                   // +0x1030
    int f_1034;                   // +0x1034
    int f_1038;                   // +0x1038
    int f_103c;                   // +0x103C
    unsigned char b_1040;         // +0x1040
    char pad_1041[3];
    int f_1044;                   // +0x1044
    int f_1048;                   // +0x1048
    int f_104c;                   // +0x104C
    unsigned char b_1050;         // +0x1050
    char pad_1051[3];
    int f_1054;                   // +0x1054
    int f_1058;                   // +0x1058
    void* alerts_105c;            // +0x105C
    int f_1060;                   // +0x1060
    float f_1064;                 // +0x1064 (float: 0x59D370 fadd/fst)
    T59BC60Ai* view_1068;         // +0x1068
    char pad_106c[0x166c - 0x106c];
    float f_166c;                 // +0x166C
    float f_1670;                 // +0x1670
    T59BC60Res* res_1674;         // +0x1674
    int f_1678;                   // +0x1678
    int f_167c, f_1680, f_1684, f_1688, f_168c, f_1690, f_1694, f_1698;   // +0x167C
    int arr_169c[9];              // +0x169C
    C_cluster_591BC0* obj_16c0;   // +0x16C0
    unsigned char b_16c4;         // +0x16C4
    unsigned char b_16c5;         // +0x16C5
    unsigned char stance_16c6[9]; // +0x16C6
    unsigned char b_16cf[9];      // +0x16CF
    unsigned char b_16d8[9];      // +0x16D8
    char pad_16e1[3];
    TB5Slot slots_16e4[9];        // +0x16E4
    char pad_1b64[0x1bac - 0x1b64];
    short ally_1bac;              // +0x1BAC
    char buf_1bae[20];            // +0x1BAE
    char buf_1bc2[20];            // +0x1BC2
    char pad_1bd6[2];
    T59BC60Set* set_1bd8;         // +0x1BD8
    char pad_1bdc[0x1bfc - 0x1bdc];
    unsigned char b_1bfc;         // +0x1BFC
    char pad_1bfd[3];
    T59BC60Set* set_1c00;         // +0x1C00
    int count_1c04;               // +0x1C04
    int f_1c08, f_1c0c, f_1c10, f_1c14, f_1c18, f_1c1c, f_1c20, f_1c24;   // +0x1C08
    float f_1c28;                 // +0x1C28
    int f_1c2c;                   // +0x1C2C
    int f_1c30;                   // +0x1C30
};
// W11 (247): first real miss is the 9.17/9.18 buffer clears: the orig zeroes
// them with a local `xor ecx/eax` + [ebp+disp] stores, ours with the ebx
// zero register, which forces an `xor ebx,ebx` at the end of the 9.13 arm and
// shifts the rest. memset fixes the ebx part but adds `lea edx` (318);
// unsigned/float stores and a POD struct assign: no change or worse.
#pragma intrinsic(memset)
WIP_FUNC(0x59BC60)
C_vt62B5A0_59BC60::C_vt62B5A0_59BC60(int fd, T59BC60Game* g, int a3)
    : B59BC60(fd, g, a3), view_1068(0)
{
    int i;
    if (g_6611fc >= 10.55f)
        sub_4BE980(fd, &g_75fc58, 1);
    sub_4BE980(fd, (char*)&b_a0, 1);
    sub_4BE980(fd, (char*)&f_1034, 4);
    sub_4BE980(fd, (char*)&f_1060, 4);
    if (g_6611fc >= 10.02f) {
        sub_4BE980(fd, (char*)&f_1038, 4);
        sub_4BE980(fd, (char*)&f_103c, 4);
        sub_4BE980(fd, (char*)&b_1040, 1);
        sub_4BE980(fd, (char*)&f_1044, 4);
        sub_4BE980(fd, (char*)&f_1048, 4);
        sub_4BE980(fd, (char*)&f_104c, 4);
        sub_4BE980(fd, (char*)&b_1050, 1);
        sub_4BE980(fd, (char*)&f_1054, 4);
        sub_4BE980(fd, (char*)&f_1058, 4);
    }
    sub_4BE980(fd, (char*)&f_1030, 4);
    sub_4BE980(fd, (char*)&f_1064, 4);
    tech_102c = new T59BC60Tech(fd, g->techsrc_1f4, this, 0);
    if (g_6611fc > 5.0f) {
        sub_4BE980(fd, (char*)&f_1678, 4);
        res_1674 = new T59BC60Res(this, fd);
    } else {
        f_1678 = 0;
        res_1674 = new T59BC60Res(this, -1);
    }
    if (g_6611fc >= 5.3f) {
        sub_4BE980(fd, (char*)&f_166c, 4);
        sub_4BE980(fd, (char*)&f_1670, 4);
    } else {
        f_166c = -1.0f;
        f_1670 = -1.0f;
    }
    if (g_6611fc >= 10.55f)
        sub_4BE980(fd, &g_75fc58, 1);
    if (g_6611fc >= 9.13f) {
        for (i = 0; i < 9; i++) {
            unsigned char len;
            sub_4BE980(fd, (char*)&stance_16c6[i], 1);
            sub_4BE980(fd, (char*)&b_16cf[i], 1);
            sub_4BE980(fd, (char*)&b_16d8[i], 1);
            sub_4BE980(fd, (char*)&slots_16e4[i].b_00, 1);
            sub_4BE980(fd, (char*)&slots_16e4[i].b_01, 1);
            sub_4BE980(fd, (char*)&slots_16e4[i].time_08, 4);
            sub_4BE980(fd, (char*)&slots_16e4[i].b_0c, 1);
            sub_4BE980(fd, (char*)&slots_16e4[i].b_0d, 1);
            sub_4BE980(fd, (char*)&slots_16e4[i].b_0e, 1);
            sub_4BE980(fd, (char*)&slots_16e4[i].b_0f, 1);
            sub_4BE980(fd, (char*)&slots_16e4[i].b_10, 1);
            sub_4BE980(fd, (char*)&slots_16e4[i].b_11, 1);
            sub_4BE980(fd, (char*)&slots_16e4[i].b_12, 1);
            sub_4BE980(fd, (char*)&slots_16e4[i].b_13, 1);
            sub_4BE980(fd, (char*)&slots_16e4[i].i_14, 4);
            len = 0;
            sub_4BE980(fd, (char*)&len, 1);
            if (len > 0)
                sub_4BE980(fd, slots_16e4[i].text_18, len);
            slots_16e4[i].text_18[len] = 0;
            sub_4BE980(fd, &slots_16e4[i].flag_7c, 1);
        }
        sub_4BE980(fd, (char*)&ally_1bac, 2);
    } else {
        memset(stance_16c6, 0, 9);
        memset(b_16cf, 0, 9);
        memset(b_16d8, 0, 9);
        memset(slots_16e4, 0, sizeof(slots_16e4));
        ally_1bac = 0;
    }
    if (g_6611fc >= 10.55f)
        sub_4BE980(fd, &g_75fc58, 1);
    if (g_6611fc >= 9.17f)
        sub_4BE980(fd, buf_1bae, 0x14);
    else
    {
        ((int*)buf_1bae)[0] = 0;
        ((int*)buf_1bae)[1] = 0;
        ((int*)buf_1bae)[2] = 0;
        ((int*)buf_1bae)[3] = 0;
        ((int*)buf_1bae)[4] = 0;
    }
    if (g_6611fc >= 9.18f)
        sub_4BE980(fd, buf_1bc2, 0x14);
    else
    {
        ((int*)buf_1bc2)[0] = 0;
        ((int*)buf_1bc2)[1] = 0;
        ((int*)buf_1bc2)[2] = 0;
        ((int*)buf_1bc2)[3] = 0;
        ((int*)buf_1bc2)[4] = 0;
    }
    if (g_6611fc >= 10.55f)
        sub_4BE980(fd, &g_75fc58, 1);
    if (g_6611fc >= 9.22f) {
        sub_4BE980(fd, (char*)&f_1c08, 4);
        sub_4BE980(fd, (char*)&f_1c0c, 4);
        sub_4BE980(fd, (char*)&f_1c10, 4);
        sub_4BE980(fd, (char*)&f_1c14, 4);
        sub_4BE980(fd, (char*)&f_1c18, 4);
        sub_4BE980(fd, (char*)&f_1c1c, 4);
        sub_4BE980(fd, (char*)&f_1c20, 4);
        sub_4BE980(fd, (char*)&f_1c24, 4);
        sub_4BE980(fd, (char*)&f_1c28, 4);
        sub_4BE980(fd, (char*)&f_1c2c, 4);
        sub_4BE980(fd, (char*)&f_1c30, 4);
    } else {
        f_1c08 = 1;
        f_1c0c = 1;
        f_1c24 = 100;
        f_1c10 = 100;
        f_1c14 = 100;
        f_1c18 = 100;
        f_1c1c = 100;
        f_1c20 = 100;
        f_1c30 = 500;
        f_1c28 = 0.1f;
        f_1c2c = 501;
    }
    if (g_6611fc >= 9.67f)
        sub_4BE980(fd, (char*)&b_1bfc, 1);
    else
        b_1bfc = 1;
    if (g_6611fc >= 9.9f) {
        sub_4BE980(fd, (char*)&b_16c4, 1);
        sub_4BE980(fd, (char*)&b_16c5, 1);
    } else {
        b_16c4 = 100;
        b_16c5 = 100;
    }
    if (g_6611fc >= 11.42f)
        sub_4BE980(fd, (char*)&count_1c04, 4);
    else
        count_1c04 = 0;
    if (g_6611fc >= 9.3f) {
        sub_4BE980(fd, (char*)&f_167c, 4);
        sub_4BE980(fd, (char*)&f_1684, 4);
        sub_4BE980(fd, (char*)&f_1688, 4);
        sub_4BE980(fd, (char*)&f_168c, 4);
        sub_4BE980(fd, (char*)&f_1690, 4);
        sub_4BE980(fd, (char*)&f_1698, 4);
    } else {
        f_167c = 0;
        f_1684 = 0;
        f_1688 = 0;
        f_168c = 0;
        f_1690 = 0;
        f_1698 = 0;
    }
    if (g_6611fc >= 9.31f) {
        sub_4BE980(fd, (char*)&f_1680, 4);
        sub_4BE980(fd, (char*)&f_1694, 4);
    } else {
        f_1680 = 0;
        f_1694 = 0;
    }
    if (g_6611fc >= 9.32f) {
        for (i = 0; i < 9; i++)
            sub_4BE980(fd, (char*)&arr_169c[i], 4);
    } else {
        for (i = 0; i < 9; i++)
            arr_169c[i] = 0;
    }
    if (g_6611fc >= 9.38f)
        obj_16c0 = new C_cluster_591BC0(fd, 0);
    else
        obj_16c0 = 0;
    if (g_6611fc >= 10.55f)
        sub_4BE980(fd, &g_75fc58, 1);
    if (b_a0 == 3) {
        int flag = 1;
        if (g_6611fc >= 7.03f)
            sub_4BE980(fd, (char*)&flag, 4);
        if (flag == 1)
            view_1068 = new T59BC60Ai(id_9c, name_98, this, fd);
        f_04 = 1;
    }
    if (g_6611fc >= 10.55f)
        sub_4BE980(fd, &g_75fc58, 1);
    set_1bd8 = new T59BC60Set();
    set_1c00 = new T59BC60Set();
    alerts_105c = 0;
    attr_a8[7] = 0.0f;
}
#pragma function(memset)
#endif

class Td59cbe0 {
public:
    void Other_59cbe0();
};
MATCH_FUNC(0x59C5E0)
C_vt62B5A0* C_vt62B5A0::D_59C5E0(int flags)
{
    ((Td59cbe0*)this)->Other_59cbe0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x59C600 — tribe player constructor (new game): base player ctor 0x4AA600,
// cleared diplomacy/message slots, the +0x164 object (0x5DD260), the AI
// (0x56A880, computer players on the host; rand state kept around it), the
// three object lists and the +0x88 object for a full player, default stances
// to every other player, a fresh tech tree (0x59030F), tech-link object
// (0x591C10), resource tracker (0x538660), two object sets, civ bonuses and
// the tech refresh. Local views as for 0x59BC60.
extern int __cdecl rand_5FCA45();
extern void __cdecl srand_5FCA3B(int seed);
class T59C600Civ { public: void M_595B60(short civ, void* p); };
struct T59C600World {
    char pad_00[0x34];
    int f_34;                     // +0x34
    char pad_38[0x48 - 0x38];
    short count_48;               // +0x48 player count
    char pad_4a[0x58 - 0x4a];
    T59C600Civ* civ_58;           // +0x58
    char pad_5c[0x1f4 - 0x5c];
    void* techsrc_1f4;            // +0x1F4
    char pad_1f8[0x29c - 0x1f8];
    void* links_29c;              // +0x29C
};
struct T59C600Info { char pad_00[0x2a]; short civ_2a; };
class T59C600Obj164 { public: T59C600Obj164(void* player, int n); char pad_00[0x14]; };      // 0x5DD260
class T59C600Ai { public: T59C600Ai(int a1, int id, char* name, void* player, int a5, int a6, int a7); char pad_00[0x52fc]; };  // 0x56A880
class T59C600List { public: T59C600List(int size, int grow); char pad_00[0x18]; };          // 0x59BB70
class T59C600Obj88 { public: T59C600Obj88(int a1, void* player); char pad_00[0x38]; };      // 0x5DD890
class T59C600Tech { public: T59C600Tech(void* src, void* player, int flag); char pad_00[0x10]; void Sweep_591290(); };  // 0x59030F
class T59C600Links { public: T59C600Links(void* src, int a2); char pad_00[0x2c]; void ApplyCiv_593D30(void* p); };      // 0x591C10
class T59C600Res { public: T59C600Res(void* owner, int fd); char pad_00[0xcc]; };           // 0x538660
class T59C600Set { public: T59C600Set(); char pad_00[0x10]; };                               // 0x499CA0
class B59C600 {
public:
    B59C600(T59C600World* w, T59C600Info* info, int a3, int a4, int a5, int a6);   // 0x4AA600
    virtual ~B59C600();           // 0x4AAB20
    int f_04;                     // +0x04
    char pad_08[0x78 - 8];
    T59C600List* list_78;         // +0x78
    T59C600List* list_7c;         // +0x7C
    T59C600List* list_80;         // +0x80
    char pad_84[4];
    T59C600Obj88* obj_88;         // +0x88
    T59C600World* world_8c;       // +0x8C
    char pad_90[0x98 - 0x90];
    char* name_98;                // +0x98
    int id_9c;                    // +0x9C
    unsigned char b_a0;           // +0xA0
    char pad_a1[0x164 - 0xa1];
    T59C600Obj164* obj_164;       // +0x164
    char pad_168[0x102c - 0x168];
};
class C_vt62B5A0_59C600 : public B59C600 {
public:
    C_vt62B5A0_59C600(T59C600World* w, T59C600Info* info, int a3, int a4, int a5,
                      char computer, char full, int a8, int a9, int a10);
    ~C_vt62B5A0_59C600();         // 0x59CBE0 (defined there on its own view)
    void New84_5A23B0();
    void SetStance_5A47A0(int p, int v);
    void SetA_5A4800(int p, int v);
    void SetB_5A4820(int p, int v);
    T59C600Tech* tech_102c;       // +0x102C
    int f_1030;                   // +0x1030
    int f_1034;                   // +0x1034
    int f_1038;                   // +0x1038
    int f_103c;                   // +0x103C
    unsigned char b_1040;         // +0x1040
    char pad_1041[3];
    int f_1044;                   // +0x1044
    int f_1048;                   // +0x1048
    int f_104c;                   // +0x104C
    unsigned char b_1050;         // +0x1050
    char pad_1051[3];
    int f_1054;                   // +0x1054
    int f_1058;                   // +0x1058
    void* alerts_105c;            // +0x105C
    int f_1060;                   // +0x1060
    float f_1064;                 // +0x1064 (float: 0x59D370 fadd/fst)
    T59C600Ai* view_1068;         // +0x1068
    char pad_106c[0x166c - 0x106c];
    float f_166c;                 // +0x166C
    float f_1670;                 // +0x1670
    T59C600Res* res_1674;         // +0x1674
    int f_1678;                   // +0x1678
    int f_167c, f_1680, f_1684, f_1688, f_168c, f_1690, f_1694, f_1698;   // +0x167C
    int arr_169c[9];              // +0x169C
    T59C600Links* obj_16c0;       // +0x16C0
    unsigned char b_16c4;         // +0x16C4
    unsigned char b_16c5;         // +0x16C5
    unsigned char stance_16c6[9]; // +0x16C6
    unsigned char b_16cf[9];      // +0x16CF
    unsigned char b_16d8[9];      // +0x16D8
    char pad_16e1[3];
    TB5Slot slots_16e4[9];        // +0x16E4
    int arr_1b64[9];              // +0x1B64
    int arr_1b88[9];              // +0x1B88
    short ally_1bac;              // +0x1BAC
    char buf_1bae[20];            // +0x1BAE
    char buf_1bc2[20];            // +0x1BC2
    char pad_1bd6[2];
    T59C600Set* set_1bd8;         // +0x1BD8
    int f_1bdc, f_1be0, f_1be4, f_1be8, f_1bec, f_1bf0, f_1bf4, f_1bf8;   // +0x1BDC
    unsigned char b_1bfc;         // +0x1BFC
    char pad_1bfd[3];
    T59C600Set* set_1c00;         // +0x1C00
    int count_1c04;               // +0x1C04
    int f_1c08, f_1c0c, f_1c10, f_1c14, f_1c18, f_1c1c, f_1c20, f_1c24;   // +0x1C08
    float f_1c28;                 // +0x1C28
    int f_1c2c;                   // +0x1C2C
    int f_1c30;                   // +0x1C30
};
#pragma intrinsic(memset)
MATCH_FUNC(0x59C600)
C_vt62B5A0_59C600::C_vt62B5A0_59C600(T59C600World* w, T59C600Info* info, int a3, int a4,
                                     int a5, char computer, char full, int a8, int a9, int a10)
    : B59C600(w, info, a3, a4, a5, 0), view_1068(0)
{
    int i;
    memset(stance_16c6, 0, 9);
    memset(b_16cf, 0, 9);
    memset(b_16d8, 0, 9);
    memset(slots_16e4, 0, sizeof(slots_16e4));
    ally_1bac = 0;
    b_16c4 = 100;
    b_16c5 = 100;
    count_1c04 = 0;
    obj_164 = new T59C600Obj164(this, 7);
    int seed = rand_5FCA45();
    if (computer == 0)
        b_a0 = 1;
    else
    {
        b_a0 = 3;
        f_04 = 1;
        if (g_664520->IsHost_42D490() == 1)
            view_1068 = new T59C600Ai(0, id_9c, name_98, this, a8, a9, a10);
    }
    srand_5FCA3B(seed);
    if (full != 0)
    {
        list_78 = new T59C600List(0x800, 0x200);
        if (id_9c == 0)
            list_7c = new T59C600List(0x4000, 0x2000);
        else
            list_7c = new T59C600List(0x40, 0x80);
        list_80 = new T59C600List(0x200, 0x200);
        New84_5A23B0();
        obj_88 = new T59C600Obj88(w->f_34, this);
    }
    for (i = 1; i < world_8c->count_48; i++)
    {
        if (i != id_9c)
        {
            SetStance_5A47A0(i, 2);
            SetA_5A4800(i, 1);
            SetB_5A4820(i, 3);
        }
    }
    for (i = 0; i < 10; i++)
    {
        arr_1b64[i] = 0;
        arr_1b88[i] = 0;
    }
    f_1034 = 0;
    f_1038 = 0;
    f_1060 = 0;
    f_103c = 0;
    b_1040 = 0;
    f_1044 = 0;
    f_1048 = 0;
    f_104c = 0;
    b_1050 = 0;
    f_1054 = 0;
    f_1058 = 0;
    f_1030 = rand_5FCA45() * 3 / 0x7fff + 3;
    f_1064 = 0;
    tech_102c = new T59C600Tech(w->techsrc_1f4, this, 0);
    obj_16c0 = new T59C600Links(w->links_29c, 0);
    res_1674 = new T59C600Res(this, -1);
    f_166c = -1.0f;
    f_1670 = -1.0f;
    set_1bd8 = new T59C600Set();
    f_1c08 = 1;
    f_1c24 = 100;
    f_1c0c = 1;
    f_1c10 = 100;
    f_1c14 = 100;
    f_1c18 = 100;
    f_1c1c = 100;
    f_1c20 = 100;
    b_1bfc = 1;
    f_1c30 = 500;
    f_1c28 = 0.1f;
    f_1c2c = 501;
    f_1678 = 0;
    f_167c = 0;
    f_1680 = 0;
    f_1684 = 0;
    f_1690 = 0;
    f_1694 = 0;
    f_1698 = 0;
    f_1688 = 0;
    f_168c = 0;
    for (i = 0; i < 9; i++)
        arr_169c[i] = 0;
    f_1bdc = 0;
    f_1be8 = 0;
    f_1be4 = 0;
    f_1be0 = 0;
    f_1bec = 0;
    f_1bf8 = 0;
    f_1bf4 = 0;
    f_1bf0 = 0;
    for (i = 0; i < 5; i++)
        ((int*)buf_1bae)[i] = 0;
    for (i = 0; i < 5; i++)
        ((int*)buf_1bc2)[i] = 0;
    if (full != 0 && info->civ_2a >= 0 && !g_6645c4->Get_5BB100())
        world_8c->civ_58->M_595B60(info->civ_2a, this);
    if (!g_6645c4->Get9D4_421780() && !g_6645c4->Get928_421760())
        tech_102c->Sweep_591290();
    obj_16c0->ApplyCiv_593D30(this);
    set_1c00 = new T59C600Set();
    alerts_105c = 0;
}
#pragma function(memset)
#endif
#ifndef MATCHED_NATIVE
// 0x59CBE0 — destructor body: free the tech tree (+0x102C, dtor 0x590381),
// the +0x16C0 object (dtor 0x592960), the AI (+0x1068, virtual), the
// resource tracker (+0x1674, dtor 0x5387B0), the two +0x1BD8/+0x1C00 lists
// (cleared by 0x499D50 first, dtor 0x499CC0) and the +0x105C chain, then the
// base player dtor 0x4AAB20.
class T59CBE0Tech { public: ~T59CBE0Tech(); };      // 0x590381
class T59CBE0Obj16C0 { public: ~T59CBE0Obj16C0(); };   // 0x592960
class T59CBE0Ai { public: virtual ~T59CBE0Ai(); };
class T59CBE0Res { public: ~T59CBE0Res(); };        // 0x5387B0
class T59CBE0List { public: ~T59CBE0List(); void Clear_499D50(); };   // 0x499CC0
struct T59CBE0Node { char pad_00[0x18]; T59CBE0Node* next_18; };
class B59CBE0 {
public:
    virtual ~B59CBE0();           // 0x4AAB20
    char pad_04[0x102c - 4];
};
class C_vt62B5A0_59CBE0 : public B59CBE0 {
public:
    T59CBE0Tech* tech_102c;       // +0x102C
    char pad_1030[0x105c - 0x1030];
    T59CBE0Node* chain_105c;      // +0x105C
    char pad_1060[0x1068 - 0x1060];
    T59CBE0Ai* ai_1068;           // +0x1068
    char pad_106c[0x1674 - 0x106c];
    T59CBE0Res* res_1674;         // +0x1674
    char pad_1678[0x16c0 - 0x1678];
    T59CBE0Obj16C0* obj_16c0;     // +0x16C0
    char pad_16c4[0x1bd8 - 0x16c4];
    T59CBE0List* list_1bd8;       // +0x1BD8
    char pad_1bdc[0x1c00 - 0x1bdc];
    T59CBE0List* list_1c00;       // +0x1C00
    ~C_vt62B5A0_59CBE0();
};
MATCH_FUNC(0x59CBE0)
C_vt62B5A0_59CBE0::~C_vt62B5A0_59CBE0()
{
    if (tech_102c) {
        delete tech_102c;
        tech_102c = 0;
    }
    if (obj_16c0) {
        delete obj_16c0;
        obj_16c0 = 0;
    }
    if (ai_1068) {
        delete ai_1068;
        ai_1068 = 0;
    }
    if (res_1674) {
        delete res_1674;
        res_1674 = 0;
    }
    if (list_1bd8) {
        list_1bd8->Clear_499D50();
        delete list_1bd8;
        list_1bd8 = 0;
    }
    if (list_1c00) {
        list_1c00->Clear_499D50();
        delete list_1c00;
        list_1c00 = 0;
    }
    while (chain_105c) {
        T59CBE0Node* next = chain_105c->next_18;
        delete chain_105c;
        chain_105c = next;
    }
}
#endif

// 0x59CD30 — create an object of master id at (x, y, z) through the
// master's slot +0x1C (ids reserved for scenario/terrain objects give 0):
// state >= 7 finishes it (slot +0x70), 3..6 slot +0x74, else sets its hit
// points (slot +0xC0 for types > 0x1E, the +0x35 byte otherwise); a type
// 0x50 in state 2 also gets 0x52F5D0(10000).
class T59CD30Proto {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18();
    virtual TB5Obj* Make_1C(C_vt62B5A0* p, float x, float y, float z);   // +0x1C
    unsigned char type_04;        // +0x04
};
MATCH_FUNC(0x59CD30)
TB5Obj* C_vt62B5A0::Create_59CD30(float x, float y, float z, short id, unsigned char state, float hp)
{
    TB5Obj* o;
    switch (id) {
    case 0x50: case 0x51: case 0x180: case 0x1e1: case 0x1e2: case 0x1e3:
    case 0x263: case 0x264: case 0x265: case 0x266: case 0x267: case 0x268:
    case 0x26a: case 0x26b: case 0x26c: case 0x297: case 0x298: case 0x29f: case 0x2a0:
        return 0;
    }
    o = 0;
    if (((TB5Proto**)masters_74)[id]) {
        o = ((T59CD30Proto*)((TB5Proto**)masters_74)[id])->Make_1C(this, x, y, z);
        if (state >= 7)
            o->Built_70();
        else if (state > 2)
            o->Vb5_1d();
        else if (o->proto_08->type_04 > 0x1e)
            o->SetHp_C0(hp);
        else
            o->b_35 = (unsigned char)hp;
        if (((T59CD30Proto*)((TB5Proto**)masters_74)[id])->type_04 == 0x50 && state == 2)
            o->M_52F5D0(10000.0f);
    }
    return o;
}

// 0x59CE70 — TRIBE_Player save: the base player save (0x4AC4E0), then the
// player fields, tech tree, resource tracker, the nine per-player
// diplomacy/message slots (text as a length byte + bytes), the claimed
// slots, the counters and the tech-link object (0x593590), and, for a
// computer player, whether an AI follows plus the AI itself (slot +0x3C).
// Sections are separated by the marker byte at 0x65CA24.
#include "ui/C_vt622368.hpp"
class T59CE70Links { public: void Save_593590(int fd); };
class T59CE70Ai {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38();
    virtual void Save_3C(int fd);    // +0x3C
};
extern char g_65ca24;              // save section marker
#define P59CE70(o) ((char*)this + (o))
MATCH_FUNC(0x59CE70)
void C_vt62B5A0::Save_59CE70(int fd)
{
#ifndef MATCHED_NATIVE
    ((C_vt622368*)this)->C_vt622368::Save_4AC4E0(fd);
    sub_4BEBD0(fd, &g_65ca24, 1);
    sub_4BEBD0(fd, P59CE70(0xa0), 1);
    sub_4BEBD0(fd, P59CE70(0x1034), 4);
    sub_4BEBD0(fd, P59CE70(0x1060), 4);
    sub_4BEBD0(fd, P59CE70(0x1038), 4);
    sub_4BEBD0(fd, P59CE70(0x103c), 4);
    sub_4BEBD0(fd, P59CE70(0x1040), 1);
    sub_4BEBD0(fd, P59CE70(0x1044), 4);
    sub_4BEBD0(fd, P59CE70(0x1048), 4);
    sub_4BEBD0(fd, P59CE70(0x104c), 4);
    sub_4BEBD0(fd, P59CE70(0x1050), 1);
    sub_4BEBD0(fd, P59CE70(0x1054), 4);
    sub_4BEBD0(fd, P59CE70(0x1058), 4);
    sub_4BEBD0(fd, P59CE70(0x1030), 4);
    sub_4BEBD0(fd, &time_1064, 4);
    tech_102c->Save_591594(fd);
    sub_4BEBD0(fd, P59CE70(0x1678), 4);
    res_1674->Save_5387F0(fd);
    sub_4BEBD0(fd, P59CE70(0x166c), 4);
    sub_4BEBD0(fd, P59CE70(0x1670), 4);
    sub_4BEBD0(fd, &g_65ca24, 1);
    int i;
    for (i = 0; i < 9; i++)
    {
        sub_4BEBD0(fd, &stance_16c6[i], 1);
        sub_4BEBD0(fd, &b_16cf[i], 1);
        sub_4BEBD0(fd, &b_16d8[i], 1);
        sub_4BEBD0(fd, &slots_16e4[i].b_00, 1);
        sub_4BEBD0(fd, &slots_16e4[i].b_01, 1);
        sub_4BEBD0(fd, &slots_16e4[i].time_08, 4);
        sub_4BEBD0(fd, &slots_16e4[i].b_0c, 1);
        sub_4BEBD0(fd, &slots_16e4[i].b_0d, 1);
        sub_4BEBD0(fd, &slots_16e4[i].b_0e, 1);
        sub_4BEBD0(fd, &slots_16e4[i].b_0f, 1);
        sub_4BEBD0(fd, &slots_16e4[i].b_10, 1);
        sub_4BEBD0(fd, &slots_16e4[i].b_11, 1);
        sub_4BEBD0(fd, &slots_16e4[i].b_12, 1);
        sub_4BEBD0(fd, &slots_16e4[i].b_13, 1);
        sub_4BEBD0(fd, &slots_16e4[i].i_14, 4);
        unsigned char len = (unsigned char)strlen(slots_16e4[i].text_18);
        sub_4BEBD0(fd, &len, 1);
        if (len > 0)
            sub_4BEBD0(fd, slots_16e4[i].text_18, len);
        sub_4BEBD0(fd, &slots_16e4[i].flag_7c, 1);
    }
    sub_4BEBD0(fd, &ally_1bac, 2);
    sub_4BEBD0(fd, &g_65ca24, 1);
    sub_4BEBD0(fd, P59CE70(0x1bae), 0x14);
    sub_4BEBD0(fd, slots_1bc2, 0x14);
    sub_4BEBD0(fd, &g_65ca24, 1);
    sub_4BEBD0(fd, P59CE70(0x1c08), 4);
    sub_4BEBD0(fd, P59CE70(0x1c0c), 4);
    sub_4BEBD0(fd, P59CE70(0x1c10), 4);
    sub_4BEBD0(fd, P59CE70(0x1c14), 4);
    sub_4BEBD0(fd, P59CE70(0x1c18), 4);
    sub_4BEBD0(fd, P59CE70(0x1c1c), 4);
    sub_4BEBD0(fd, P59CE70(0x1c20), 4);
    sub_4BEBD0(fd, &count_1c24, 4);
    sub_4BEBD0(fd, P59CE70(0x1c28), 4);
    sub_4BEBD0(fd, P59CE70(0x1c2c), 4);
    sub_4BEBD0(fd, P59CE70(0x1c30), 4);
    sub_4BEBD0(fd, P59CE70(0x1bfc), 1);
    sub_4BEBD0(fd, P59CE70(0x16c4), 1);
    sub_4BEBD0(fd, P59CE70(0x16c5), 1);
    sub_4BEBD0(fd, &count_1c04, 4);
    sub_4BEBD0(fd, P59CE70(0x167c), 4);
    sub_4BEBD0(fd, P59CE70(0x1684), 4);
    sub_4BEBD0(fd, P59CE70(0x1688), 4);
    sub_4BEBD0(fd, P59CE70(0x168c), 4);
    sub_4BEBD0(fd, P59CE70(0x1690), 4);
    sub_4BEBD0(fd, P59CE70(0x1698), 4);
    sub_4BEBD0(fd, P59CE70(0x1680), 4);
    sub_4BEBD0(fd, P59CE70(0x1694), 4);
    for (i = 0; i < 9; i++)
        sub_4BEBD0(fd, (int*)P59CE70(0x169c) + i, 4);
    ((T59CE70Links*)obj_16c0)->Save_593590(fd);
    sub_4BEBD0(fd, &g_65ca24, 1);
    if (*(int*)P59CE70(4) == 1)
    {
        int hasAi;
        if (view_1068 && g_664520->IsHost_42D490() == 1)
        {
            hasAi = 1;
            sub_4BEBD0(fd, &hasAi, 4);
            ((T59CE70Ai*)view_1068)->Save_3C(fd);
        }
        else
        {
            hasAi = 0;
            sub_4BEBD0(fd, &hasAi, 4);
        }
    }
    sub_4BEBD0(fd, &g_65ca24, 1);
#endif
}
#undef P59CE70

// 0x59D370 — per-tick player update: run whole 1.0 s steps of the
// accumulated world time (resource tracker, score attribute +0x58, +0xB0
// clamp, 9 timed slots, alert node countdown with sound/chat), then the
// defeat test over the object list; afterwards the base update, the
// current-player check and the end-of-turn view notification.
class T59D370Self { public: virtual void V00(); virtual void Resign_04(int how); };
class T59D370View { public: void AddPing_5C3260(TB5Obj* o, int a2); };
struct T59D370Main { char pad_00[0x1068]; T59D370View* view_1068; };
class T59D370Chat { public: void AddLine_422A80(int a1, char* text, int player, int a4); };
class T59D370Mouse { public: void Poll_48B5B0(); };
class T59D370ViewVt {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void EndTurn_30(int a);
};
extern T59D370Chat* g_664524;
extern T59D370Mouse* g_66db7c;
extern int __cdecl rand_5FCA45();
extern void __cdecl srand_5FCA3B(int seed);
extern int __cdecl sprintf_5FCE14(char* buf, const char* fmt, ...);
MATCH_FUNC(0x59D370)
void C_vt62B5A0::Update_59D370()
{
    char buf[400];
    time_1064 += ((TB5World*)world_8c)->step_a8;
    while (time_1064 >= 1.0f) {
        time_1064 -= 1.0f;
        res_1674->Update_538F90();
        if (g_6645c4->Get_5BAD50() == 1)
            attrs[0x58 / 4] = 100.0f;
        else if (g_6645c4->Get_5BAD50() == 2)
            attrs[0x58 / 4] = 100.0f;
        else
            attrs[0x58 / 4] = ((TB5Obj88*)visible_88)->Ratio_5DDCF0() * 100.0f;
        attrs[0xb0 / 4] = attrs[0x50 / 4] - (attrs[0x4c / 4] - attrs[0x2c / 4]);
        if (attrs[0xb0 / 4] < 0.0f)
            attrs[0xb0 / 4] = 0.0f;
        int i;
        for (i = 0; i < 9; i++) {
            if (slots_16e4[i].flag_7c == 1
                && ((TB5World*)world_8c)->time_10 - slots_16e4[i].time_08 >= 240000)
                M_5A4A60(i, slots_16e4[i].b_00, 6, 0, 0);
        }
        TB5Alert** pp = &alerts_105c;
        while (*pp) {
            if ((*pp)->flags_14 & 4) {
                TB5Obj* o = ((TB5World*)world_8c)->Get_5EA420((*pp)->id_00);
                if (o) {
                    if ((*pp)->flags_14 & 1)
                        g_6645c4->PlaySound_4222C0(0x10, 0, 0);
                    else if ((*pp)->flags_14 & 8)
                        g_6645c4->PlaySound_4222C0(0x2f, 0, 0);
                    else
                        g_6645c4->PlaySound_4222C0(0xf, 0, 0);
                    if (((T59D370Main*)g_6645c4->field_149c)->view_1068)
                        ((T59D370Main*)g_6645c4->field_149c)->view_1068->AddPing_5C3260(o, 1);
                    if (g_6645c4->helpMode_B48 && g_664524) {
                        if ((*pp)->flags_14 & 8)
                            sprintf_5FCE14(buf, g_6645c4->GetStringStatic_020(0x2912d));
                        else
                            sprintf_5FCE14(buf, g_6645c4->GetStringStatic_020(0x29128),
                                           ((TB5World*)world_8c)->players_4c[(*pp)->player_08]->name_98);
                        g_664524->AddLine_422A80(0, buf, (*pp)->player_08, 1);
                    }
                }
                (*pp)->flags_14 -= 4;
            }
            (*pp)->count_04--;
            if ((*pp)->count_04 < 0) {
                TB5Alert* next = (*pp)->next_18;
                sub_5F90B0(*pp);
                *pp = next;
            } else {
                pp = &(*pp)->next_18;
            }
        }
        if (player_id > 0) {
            TB5ObjList* l = ((TB5ObjList*)list_78);
            int n = l->count_08;
            for (i = 0; i < n; i++) {
                TB5Obj* o = l->items_04[i];
                int cls = o->proto_08->class_16;
                int id = o->proto_08->id_10;
                if (!(cls == 0xb || cls == 0x1e || cls == 0x1b || cls == 0x34 || cls == 0x27
                      || cls == 1 || cls == 0x2a || cls == 0x15 || cls == 0x14 || cls == 2
                      || cls == 0x13 || cls == 0x31 || cls == 0x25 || cls == 0x3a || cls == 0xe
                      || id == 0x46 || id == 0x67 || id == 0xd1 || id == 0x80 || id == 0x256
                      || id == 0x248 || id == 0x44 || id == 0x232
                      || (id >= 0x270 && id <= 0x272) || (id >= 0x2c8 && id <= 0x2cf))
                    && o->b_48 == 2)
                    goto found;
                if ((cls == 0x33 || cls == 0x36) && !o->b_48)
                    goto found;
            }
            goto lost;
        found:
            if (!g_6645c4->Get_5BB150() || type_count_2d0[434] != 0)
                continue;
        lost:
            ((T59D370Self*)this)->Resign_04(2);
            attrs[0xb4 / 4] = 0.0f;
        }
    }
    C_vt622368::M_4AC440();
    int seed = rand_5FCA45();
    int cur = ((TB5World*)world_8c)->player_11c;
    if (cur == -1 || (cur == player_id && (!view_1068 || b_a2)))
        ((TB5World*)world_8c)->NextPlayer_5EA1F0(3);
    if (view_1068 && g_664520->IsHost_42D490() && g_664520->M_42F5F0() == 1
        && g_664520->cmdLog_1610->playing_4 <= 0 && !b_a2)
        ((T59D370ViewVt*)view_1068)->EndTurn_30(0);
    srand_5FCA3B(seed);
    if (g_66db7c)
        g_66db7c->Poll_48B5B0();
}
MATCH_FUNC(0x59D7F0)
void __cdecl sub_59D7F0()
{
    sub_4AC4B0();
}

// 0x59D800 — save: base (0x408650, folded empty) then six attributes.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
MATCH_FUNC(0x59D800)
void C_vt62B5A0::Save_59D800(int fd)
{
    Base_408650(fd);
    sub_4BEBD0(fd, &attrs[0], 4);
    sub_4BEBD0(fd, &attrs[1], 4);
    sub_4BEBD0(fd, &attrs[3], 4);
    sub_4BEBD0(fd, &attrs[2], 4);
    sub_4BEBD0(fd, &attrs[56], 4);
    sub_4BEBD0(fd, &attrs[9], 4);
}

// 0x59DAC0 — base 0x4AB660, then map every other player's diplomacy
// 0x59D890 — load: the base player load 0x4AB2C0, the version-dependent
// stock attributes, then a new tech tree (read from fd up to version 1.03,
// else built fresh and the civ bonuses / tech links / scenario tech state
// applied), refreshed through 0x591290.
#include "sim/C_cluster_593D30.hpp"
class T59D890Tech {
public:
    T59D890Tech(int fd, void* src, void* player, int flag);   // 0x5900E6
    T59D890Tech(void* src, void* player, int flag);           // 0x59030F
    ~T59D890Tech();                                            // 0x590381
    char pad_00[0x10];
};
#include "sim/C_vt62AF98.hpp"
class T59D890Scen { public: int M_5C1A30(int a); void ApplyPlayerLists_5C21F0(C_vt62B5A0* p); };
struct T59D890World {
    char pad_00[0x58];
    C_vt62AF98* civ_58;           // +0x58
    char pad_5c[0x6c - 0x5c];
    T59D890Scen* scen_6c;         // +0x6C
    char pad_70[0x1f4 - 0x70];
    void* techsrc_1f4;            // +0x1F4
};
MATCH_FUNC(0x59D890)
void C_vt62B5A0::Load_59D890(int fd, int a2, float ver)
{
#ifndef MATCHED_NATIVE
    Load_4AB2C0(fd, a2, ver);
    if (tech_102c)
        delete (T59D890Tech*)tech_102c;
    if (ver > 1.06) {
        sub_4BE980(fd, (char*)attrs, 4);
        sub_4BE980(fd, (char*)(attrs + 1), 4);
        sub_4BE980(fd, (char*)(attrs + 3), 4);
        sub_4BE980(fd, (char*)(attrs + 2), 4);
    }
    if (ver > 1.12) {
        sub_4BE980(fd, (char*)(attrs + 0x38), 4);
        sub_4BE980(fd, (char*)(attrs + 9), 4);
    }
    attrs[0x1e] = 0;
    attrs[0x15] = 0;
    if (ver <= 1.03) {
        tech_102c = (TB5Tech*)new T59D890Tech(fd, ((T59D890World*)world_8c)->techsrc_1f4, this, 0);
    } else {
        tech_102c = (TB5Tech*)new T59D890Tech(((T59D890World*)world_8c)->techsrc_1f4, this, 0);
        if (f_15c >= 0 && !g_6645c4->Get_5BB100() && !((T59D890World*)world_8c)->scen_6c->M_5C1A30(2))
            ((T59D890World*)world_8c)->civ_58->M_595B60((short)f_15c, this);
        obj_16c0->ApplyCiv_593D30((S593D30Arg*)this);
        if (g_6645c4->field_1DC != 7)
            ((T59D890World*)world_8c)->scen_6c->ApplyPlayerLists_5C21F0(this);
    }
    tech_102c->Sweep_591290();
#endif
}

// 0x59DB40 — load the player's objects: the master table (count, pointers,
// then each present master through 0x59DF30), the +0x88 / +0x164 helpers,
// the three object lists (+0x78/+0x7C/+0x80, sized by gaia or not) and the
// +0x1C00 set of finished buildings with a +0x1FA link. Files from version
// 10.55 carry a marker byte (g_75fc58) between the sections.
extern char g_75fc58;
class T59DB40Obj88 { public: T59DB40Obj88(int fd, TB5World* w); char pad_00[0x38]; };     // 0x5DD960
class T59DB40Obj164 { public: T59DB40Obj164(int fd, C_vt62B5A0* p); char pad_00[0x14]; };  // 0x5DD310
class T59DB40List {
public:
    T59DB40List(int size, int grow);   // 0x59BB70
    void Load_49A1A0(int fd, TB5World* w);
    char pad_00[0x18];
};
#define B5_MARK(fd) if (g_6611fc >= 10.55f) sub_4BE980(fd, &g_75fc58, 1)
MATCH_FUNC(0x59DB40)
void C_vt62B5A0::LoadObjs_59DB40(int fd)
{
#ifndef MATCHED_NATIVE
    int kind;
    B5_MARK(fd);
    if (g_6611fc >= 9.28f) {
        sub_4BE980(fd, (char*)&obj_count, 4);
    } else {
        short n;
        sub_4BE980(fd, (char*)&n, 2);
        obj_count = n;
    }
    if (!player_id)
        ((unsigned char*)this)[0x155] = 0;
    if (obj_count > 0) {
        masters_74 = (S622368Obj**)((TB5Proto**)sub_5F8FF0(obj_count, 4));
        sub_4BE980(fd, (char*)masters_74, obj_count * 4);
        B5_MARK(fd);
        for (short i = 0; i < obj_count; i++) {
            if (((TB5Proto**)masters_74)[i]) {
                B5_MARK(fd);
                sub_4BE980(fd, (char*)&kind, 1);
                LoadMaster_59DF30(fd, i, kind, ((TB5World*)world_8c)->f_44, ((TB5World*)world_8c)->f_3c);
                B5_MARK(fd);
            }
        }
    } else {
        masters_74 = 0;
    }
    B5_MARK(fd);
    visible_88 = (T5DDB90*)((TB5Obj88*)new T59DB40Obj88(fd, ((TB5World*)world_8c)));
    map_164 = (S622368Map*)(new T59DB40Obj164(fd, this));
    B5_MARK(fd);
    list_78 = (S622368List*)((TB5ObjList*)new T59DB40List(0x800, 0x200));
    if (!player_id)
        list_7c = (S622368List*)((TB5ObjList*)new T59DB40List(0x4000, 0x2000));
    else
        list_7c = (S622368List*)((TB5ObjList*)new T59DB40List(0x40, 0x80));
    list_80 = (S622368List*)((TB5ObjList*)new T59DB40List(0x200, 0x200));
    ((T59DB40List*)list_78)->Load_49A1A0(fd, ((TB5World*)world_8c));
    B5_MARK(fd);
    ((T59DB40List*)list_7c)->Load_49A1A0(fd, ((TB5World*)world_8c));
    B5_MARK(fd);
    ((T59DB40List*)list_80)->Load_49A1A0(fd, ((TB5World*)world_8c));
    for (int k = 0; k < ((TB5ObjList*)list_78)->count_08; k++) {
        TB5Obj* o = ((TB5ObjList*)list_78)->items_04[k];
        if (o->proto_08->type_04 == 0x50 && o->proto_08->field_1fa >= 0)
            set_1c00->Add_499D90(o);
    }
    B5_MARK(fd);
#endif
}
#undef B5_MARK

// 0x59DF30 — load master i of the given kind: buildings (0x50), living
// units (0x46) and doppelgangers (0xF) get their tribe master class (from
// 10.8 with the civ's sound/graphics set world +0x54[civ]->+0x1C), the rest
// go to the base loader 0x4ABBD0.
// Every case ends in `break` (not `return`): that gives the original's two
// alternating null/store exit copies (hint from 0x4ABBD0, W6-3).
class T59DF30Civ { public: char pad_00[0x1c]; int set_1c; };
struct T59DF30World { char pad_00[0x54]; T59DF30Civ** civs_54; };
class T59DF30Bldg { public: T59DF30Bldg(int fd, int set, int a, int b, int f); T59DF30Bldg(int fd, int a, int b, int f); char pad_00[0x214]; };   // 0x5962A0 / 0x5961B0
class T59DF30Unit { public: T59DF30Unit(int fd, int set, int a, int b, int f); T59DF30Unit(int fd, int a, int b, int f); char pad_00[0x1b8]; };   // 0x597B30 / 0x597A40
class T59DF30Dopp { public: T59DF30Dopp(int fd, int set, int a, int b, int f); T59DF30Dopp(int fd, int a, int b, int f); char pad_00[0xc4]; };    // 0x5990B0 / 0x598FB0
MATCH_FUNC(0x59DF30)
void C_vt62B5A0::LoadMaster_59DF30(int fd, short i, char kind, int a, int b)
{
#ifndef MATCHED_NATIVE
    if (g_6611fc >= 10.8f) {
        switch (kind) {
        case 0x46:
            ((TB5Proto**)masters_74)[i] = (TB5Proto*)new T59DF30Unit(fd, ((T59DF30World*)world_8c)->civs_54[((unsigned char*)this)[0x155]]->set_1c, a, b, 1);
            break;
        case 0x50:
            ((TB5Proto**)masters_74)[i] = (TB5Proto*)new T59DF30Bldg(fd, ((T59DF30World*)world_8c)->civs_54[((unsigned char*)this)[0x155]]->set_1c, a, b, 1);
            break;
        case 0xf:
            ((TB5Proto**)masters_74)[i] = (TB5Proto*)new T59DF30Dopp(fd, ((T59DF30World*)world_8c)->civs_54[((unsigned char*)this)[0x155]]->set_1c, a, b, 1);
            break;
        default:
            C_vt622368::LoadRec_4ABBD0(fd, i, kind, a, b);
            break;
        }
    } else {
        switch (kind) {
        case 0x46:
            ((TB5Proto**)masters_74)[i] = (TB5Proto*)new T59DF30Unit(fd, a, b, 1);
            break;
        case 0x50:
            ((TB5Proto**)masters_74)[i] = (TB5Proto*)new T59DF30Bldg(fd, a, b, 1);
            break;
        case 0xf:
            ((TB5Proto**)masters_74)[i] = (TB5Proto*)new T59DF30Dopp(fd, a, b, 1);
            break;
        default:
            C_vt622368::LoadRec_4ABBD0(fd, i, kind, a, b);
            break;
        }
    }
#endif
}

// relation (+0xD4) onto the +0x16C6 stance bytes (0 -> 4, 1 -> 3, 3 -> 2).
MATCH_FUNC(0x59DAC0)
void C_vt62B5A0::M_59DAC0(int a1, int a2, int a3)
{
    LoadGated_4AB660(a1, a2, a3);
    for (int i = 1; i < ((TB5World*)world_8c)->count_48; i++) {
        if (i != player_id) {
            switch (((unsigned char*)diplomacy)[i]) {
            case 3:
                stance_16c6[i] = 2;
                break;
            case 1:
                stance_16c6[i] = 3;
                break;
            case 0:
                stance_16c6[i] = 4;
                break;
            }
        }
    }
}

// 0x59E300 — cost of master object id scaled by mult into three
// (kind, amount) pairs (kind -1 = unused); optional name id. When the
// player can afford it (0x59F7F0) amounts above the stock are capped and the
// 0x59E1F0 — set the player state; on resigning (state 2) hand all six
// stock resources (0..3, 9, 0x38) and the transferable objects (+0x97 >= 2,
// slot +0x4C) to the heir player +0x1BAC.
MATCH_FUNC(0x59E1F0)
void C_vt62B5A0::SetState_59E1F0(char st)
{
    char old = b_a2;
    C_vt622368::SetState_4AACE0(st);
    if (b_a2 == 2 && old != 2) {
        Resign_5A5890();
        if (ally_1bac > 0 && !((TB5World*)world_8c)->b_29) {
            C_vt62B5A0* heir = (C_vt62B5A0*)((TB5World*)world_8c)->players_4c[ally_1bac];
            for (int k = 0; k < 6; k++) {
                int r = 0;
                switch (k) {
                case 0: r = 0; break;
                case 1: r = 1; break;
                case 2: r = 2; break;
                case 3: r = 3; break;
                case 4: r = 9; break;
                case 5: r = 0x38; break;
                }
                heir->attrs[r] = attrs[r] + heir->attrs[r];
                attrs[r] = 0;
            }
            TB5Obj** objs = ((TB5ObjList*)list_78)->items_04;
            for (int i = 0; i < ((TB5ObjList*)list_78)->count_08; i++) {
                if (objs[i]->proto_08->b_97 >= 2)
                    objs[i]->Give_4C(heir);
            }
        }
    }
}

// shortfall is moved onto the gold (3) entry.
MATCH_FUNC(0x59E300)
void C_vt62B5A0::GetCost_59E300(short id, int* name, short* k0, short* a0, short* k1, short* a1,
                                short* k2, short* a2, float mult)
{
    short extra = 0;
    short have;
    *k0 = -1;
    *a0 = 0;
    *k1 = -1;
    *a1 = 0;
    *k2 = -1;
    *a2 = 0;
    char ok = CanAfford_59F7F0(id, 0, 1.0f, 0, 0, 0);
    TB5Proto* m = ((TB5Proto**)masters_74)[id];
    if (!m || m->type_04 < 0x46)
        return;
    if (name)
        *name = m->name_08;
    *k0 = m->cost_16c[0].kind;
    if (*k0 >= 0) {
        *a0 = (short)(m->cost_16c[0].amount * mult);
        if (*a0 > attrs[*k0] && ok) {
            have = (short)attrs[*k0];
            extra += *a0 - have;
            *a0 = have;
        }
    }
    *k1 = m->cost_16c[1].kind;
    if (*k1 >= 0) {
        *a1 = (short)(m->cost_16c[1].amount * mult);
        if (*a1 > attrs[*k1] && ok) {
            have = (short)attrs[*k1];
            extra += *a1 - have;
            *a1 = have;
        }
    }
    *k2 = m->cost_16c[2].kind;
    if (*k2 >= 0) {
        *a2 = (short)(m->cost_16c[2].amount * mult);
        if (*a2 > attrs[*k2] && ok) {
            have = (short)attrs[*k2];
            extra += *a2 - have;
            *a2 = have;
        }
    }
    if (extra > 0) {
        if (*k0 == 3 || *k0 == -1) {
            *k0 = 3;
            *a0 += extra;
        } else if (*k1 == 3 || *k1 == -1) {
            *k1 = 3;
            *a1 += extra;
        } else if (*k2 == 3 || *k2 == -1) {
            *k2 = 3;
            *a2 = extra;
        }
    }
    if (*a0 <= 0)
        *k0 = -1;
    if (*a1 <= 0)
        *k1 = -1;
    if (*a2 <= 0)
        *k2 = -1;
}

// 0x59E570 — next object of master type `type` after `after` in the
// object list (+0x48 <= 2); else the first one with +0x48 == 2.
MATCH_FUNC(0x59E570)
TB5Obj* C_vt62B5A0::NextOfType_59E570(short type, TB5Obj* after)
{
    TB5Obj** items = ((TB5ObjList*)list_78)->items_04;
    int n = ((TB5ObjList*)list_78)->count_08;
    int i;
    if (after) {
        int found = 0;
        for (i = 0; i < n; i++) {
            TB5Obj* o = items[i];
            if (found) {
                if (o->proto_08->id_10 == type && o->b_48 <= 2)
                    return o;
            } else if (o == after) {
                found = 1;
            }
        }
    }
    for (i = 0; i < n; i++) {
        TB5Obj* o = items[i];
        if (o && o->proto_08->id_10 == type && o->b_48 == 2)
            return o;
    }
    return 0;
}

// 0x59E600 — create an object (base 0x4AD4F0); for new placements also tell
// the world (0x5C9E10) and give buildings (type 0x50) 10000 of +0x38 via
// 0x52F5D0; in game mode 7 notify the +0x18 owner of classes 5/0x21/0x1F.
// Then mark it explored for every player that can see its tile. The second
// half dereferences obj without a null check (original behaviour).
MATCH_FUNC(0x59E600)
TB5Obj* C_vt62B5A0::Make_59E600(int a1, int a2, int a3, int a4, int a5)
{
    TB5Obj* obj = Base_4AD4F0(a1, a2, a3, a4, a5);
    if (obj) {
        if (a5) {
            ((TB5World*)world_8c)->ClearFootprint_5C9E10((short)player_id, a1, a2, a3, 0);
            if (obj->proto_08->type_04 == 0x50)
                obj->M_52F5D0(10000.0f);
        }
        if (g_6645c4->gameMode_1D8 == 7) {
            short c = obj->proto_08->class_16;
            if ((c == 5 || c == 0x21 || c == 0x1f) && obj->sub_18)
                obj->sub_18->Notify_1C(obj->f_10, 5);
        }
    }
    if (obj->proto_08->b_b1 && !((TB5World*)world_8c)->b_29) {
        int x = (int)obj->x_38;
        int y = (int)obj->y_3c;
        for (int i = 0; i < ((TB5World*)world_8c)->count_48; i++) {
            if (((TB5World*)world_8c)->players_4c[i]->vis_88->Get_5DDB50(x, y))
                ((TB5World*)world_8c)->players_4c[i]->exp_164->Add_5DD5F0(obj->id_04, obj->proto_08->b_b3);
        }
    }
    return obj;
}

// 0x59E740 / 0x59E910 — build a calloc'd list of 0x28-byte entries (id, index,
// +0x2C/+0x54 word, three cost (kind, amount) pairs, two dwords) for the
// available techs (0x59E740, tech-tree status 1 and record +0x30 == kind) or
// master objects (0x59E910, +0x180 == kind; kind 0x76 may append 0x26D).
// The second 0x59E910 loop tests masters[0x26D]->+0x5B, not masters[i] (original).
struct T59E740Item {              // 0x28 bytes
    int id_00;                    // +0x00
    short idx_04;                 // +0x04
    short w_06;                   // +0x06
    short k0_08;                  // +0x08
    char pad_0a[2];
    float a0_0c;                  // +0x0C
    short k1_10;                  // +0x10
    char pad_12[2];
    float a1_14;                  // +0x14
    short k2_18;                  // +0x18
    char pad_1a[2];
    float a2_1c;                  // +0x1C
    int f_20;                     // +0x20
    int f_24;                     // +0x24
};

MATCH_FUNC(0x59E740)
void C_vt62B5A0::List_59E740(T59E740Item** out, short* count, short kind)
{
    short n = 0;
    C_cluster_58F260_Rec* recs = ((TB5World*)world_8c)->techs_1f4->recs_0;
    short i;
    short k0, a0, k1, a1, k2, a2;
    for (i = 0; i < tech_102c->count_04; i++) {
        if (((short*)((char*)tech_102c->table_00 + (i << 4)))[2] == 1 && recs[i].w30 == kind)
            n++;
    }
    if (*out) {
        sub_5F90B0(*out);
        *out = 0;
    }
    *count = n;
    if (n == 0)
        return;
    *out = (T59E740Item*)sub_5F8FF0(n, 0x28);
    short j = 0;
    for (i = 0; i < tech_102c->count_04; i++) {
        if (((short*)((char*)tech_102c->table_00 + (i << 4)))[2] == 1 && recs[i].w30 == kind) {
            (*out)[j].idx_04 = i;
            (*out)[j].w_06 = recs[i].w2c;
            (*out)[j].id_00 = (int)recs[i].name_0;
            tech_102c->Costs_59088F(i, &k0, &a0, &k1, &a1, &k2, &a2);
            (*out)[j].k0_08 = k0;
            (*out)[j].a0_0c = a0;
            (*out)[j].k1_10 = k1;
            (*out)[j].a1_14 = a1;
            (*out)[j].k2_18 = k2;
            (*out)[j].a2_1c = a2;
            (*out)[j].f_20 = tech_102c->M_591AD5(i);
            (*out)[j].f_24 = tech_102c->M_591B0E(i);
            j++;
        }
    }
}

class T59E910Proto {
public:
    char pad_00[4];
    unsigned char type_04;        // +0x04
    char pad_05[3];
    int name_08;                  // +0x08
    char pad_0c[0x54 - 0x0c];
    short w_54;                   // +0x54
    char pad_56[0x5a - 0x56];
    unsigned char b_5a;           // +0x5A
    unsigned char b_5b;           // +0x5B
    char pad_5c[0x180 - 0x5c];
    short w_180;                  // +0x180
    int Get_40A430();
    int Get_47ADA0();
};
#define P59E910(i) ((T59E910Proto*)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)((TB5Proto**)masters_74)))))))))))))))))[i])

MATCH_FUNC(0x59E910)
void C_vt62B5A0::List_59E910(T59E740Item** out, short* count, short kind)
{
    short n = 0;
    short flag = 0;
    short i;
    short k0, a0, k1, a1, k2, a2;
    for (i = 0; i < obj_count; i++) {
        T59E910Proto* m = P59E910(i);
        if (m && m->type_04 >= 0x46 && m->b_5a && m->w_180 == kind && !m->b_5b)
            n++;
    }
    if (kind == 0x76 && attrs[0x30] == g_61c584 && !P59E910(0x26d)->b_5b &&
        obj_count > 0x26d && P59E910(0x26d) && !P59E910(0x26d)->b_5a) {
        flag = 1;
        for (int k = 0; k < ((TB5ObjList*)list_78)->count_08; k++) {
            short id = ((TB5ObjList*)list_78)->items_04[k]->proto_08->id_10;
            if (id == 0x26d || id == 0x6d)
                flag = 0;
        }
        if (flag)
            n++;
    }
    if (*out) {
        sub_5F90B0(*out);
        *out = 0;
    }
    *count = n;
    if (n == 0)
        return;
    *out = (T59E740Item*)sub_5F8FF0(n, 0x28);
    short j = 0;
    for (i = 0; i < obj_count; i++) {
        if (P59E910(i) && P59E910(i)->type_04 >= 0x46 && P59E910(i)->b_5a &&
            P59E910(i)->w_180 == kind && !P59E910(0x26d)->b_5b) {
            (*out)[j].idx_04 = i;
            (*out)[j].w_06 = P59E910(i)->w_54;
            (*out)[j].id_00 = P59E910(i)->name_08;
            GetCost_59E300(i, 0, &k0, &a0, &k1, &a1, &k2, &a2, 1.0f);
            (*out)[j].k0_08 = k0;
            (*out)[j].a0_0c = a0;
            (*out)[j].k1_10 = k1;
            (*out)[j].a1_14 = a1;
            (*out)[j].k2_18 = k2;
            (*out)[j].a2_1c = a2;
            (*out)[j].f_20 = P59E910(i)->Get_40A430();
            (*out)[j].f_24 = P59E910(i)->Get_47ADA0();
            j++;
        }
    }
    if (flag) {
        (*out)[j].idx_04 = 0x26d;
        (*out)[j].w_06 = P59E910(0x26d)->w_54;
        (*out)[j].id_00 = P59E910(0x26d)->name_08;
        GetCost_59E300(0x26d, 0, &k0, &a0, &k1, &a1, &k2, &a2, 1.0f);
        (*out)[j].k0_08 = k0;
        (*out)[j].a0_0c = a0;
        (*out)[j].k1_10 = k1;
        (*out)[j].a1_14 = a1;
        (*out)[j].k2_18 = k2;
        (*out)[j].a2_1c = a2;
        (*out)[j].f_20 = P59E910(0x26d)->Get_40A430();
        (*out)[j].f_24 = P59E910(0x26d)->Get_47ADA0();
    }
}

// ---- command senders 0x59EF10..0x59F250: queue a world command (+0x8C +0x68).
// Local views: the player's selection getter (vtable +0xA8) and the command
// object's slot +0x18.
#ifndef MATCHED_NATIVE
class T59EF90Vt {
public:
#define V59E(n) virtual void V59E_##n();
    V59E(00) V59E(01) V59E(02) V59E(03) V59E(04) V59E(05) V59E(06) V59E(07) V59E(08) V59E(09) V59E(0a) V59E(0b) V59E(0c) V59E(0d) V59E(0e) V59E(0f)
    V59E(10) V59E(11) V59E(12) V59E(13) V59E(14) V59E(15) V59E(16) V59E(17) V59E(18) V59E(19) V59E(1a) V59E(1b) V59E(1c) V59E(1d) V59E(1e) V59E(1f)
    V59E(20) V59E(21) V59E(22) V59E(23) V59E(24) V59E(25) V59E(26) V59E(27) V59E(28)
    virtual TB5Obj* Make_A4(int type, float x, float y, float z, int a);   // +0xA4
#undef V59E
    virtual char Select_A8(TB5Obj*** objs, int* n, int a, int b, int c, int d, int e, int f);   // +0xA8
};
class T59F250Cmd {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14();
    virtual void Cmd_18(int player, int a1, int a2, float a3, int a4);   // +0x18
};
#endif

// 0x59EC80 — build command for object o: types 0x165 / 0x116 queue master
// object 0x32 / 0xC7 at o (0x59ED30) when affordable, else notify 0x7E;
// anything else goes to the base (0x4AE130).
MATCH_FUNC(0x59EC80)
char C_vt62B5A0::Build_59EC80(TB5Obj* o, int a2, int a3)
{
    short tid;
    if (o && ((tid = o->proto_08->id_10) == 0x165 || tid == 0x116)) {
        short t = tid == 0x165 ? 0x32 : 0xc7;
        short why;
        if (CanAfford_59F7F0(t, &why, 1.0f, 0, 0, 0))
            return Cmd_59ED30(t, o->x_38, o->y_3c, 0);
        g_6645c4->Notify_40(0x7e, player_id, o->id_04, 0, 0);
        return 0;
    }
    return CmdOrder_4AE130(o, a2, a3);
}

// 0x59ED30 — queue master object id (0x58DA50) for the selection; 0xC7 uses
// selection kind 0x15, the rest kind 4 plus the slot +0x30 hook of type 0xD4
// (leader type +0x10C == 2) or 0x76.
#ifndef MATCHED_NATIVE
class T59ED30Proto { public: virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C(); virtual void V20();
    virtual void V24(); virtual void V28(); virtual void V2C(); virtual void Hook_30(C_vt62B5A0* p); };
#endif
MATCH_FUNC(0x59ED30)
char C_vt62B5A0::Cmd_59ED30(short id, float x, float y, int a4)
{
#ifndef MATCHED_NATIVE
    TB5Proto* p = ((TB5Proto**)masters_74)[id];
    if (p && (p->b_5a || id == 0x26d)) {
        TB5Obj** objs;
        int n;
        if (id == 0xc7) {
            if (((T59EF90Vt*)this)->Select_A8(&objs, &n, 4, 0x15, -1, -1, 0, 0)) {
                ((TB5World*)world_8c)->f_68->Send102_58DA50(objs, n, id, x, y, a4);
                return 1;
            }
        } else if (((T59EF90Vt*)this)->Select_A8(&objs, &n, 4, 4, -1, -1, 0, 0)) {
            if (objs[0]->proto_08->b_10c == 2)
                ((T59ED30Proto*)((TB5Proto**)masters_74)[0xd4])->Hook_30(this);
            else
                ((T59ED30Proto*)((TB5Proto**)masters_74)[0x76])->Hook_30(this);
            ((TB5World*)world_8c)->f_68->Send102_58DA50(objs, n, id, x, y, a4);
            return 1;
        }
    }
#endif
    return 0;
}

// 0x59EE50 — queue master object id (0x58DBF0) for the selection (kind 4)
// with the same slot +0x30 hook.
MATCH_FUNC(0x59EE50)
char C_vt62B5A0::Cmd_59EE50(short id, int a2, int a3, int a4, int a5)
{
#ifndef MATCHED_NATIVE
    TB5Proto* p = ((TB5Proto**)masters_74)[id];
    if (!p || !p->b_5a)
        return 0;
    TB5Obj** objs;
    int n;
    if (!((T59EF90Vt*)this)->Select_A8(&objs, &n, 4, 4, -1, -1, 0, 0))
        return 0;
    if (objs[0]->proto_08->b_10c == 2)
        ((T59ED30Proto*)((TB5Proto**)masters_74)[0xd4])->Hook_30(this);
    else
        ((T59ED30Proto*)((TB5Proto**)masters_74)[0x76])->Hook_30(this);
    ((TB5World*)world_8c)->f_68->Send105_58DBF0(objs, n, id, a2, a3, a4, a5);
    return 1;
#else
    return 0;
#endif
}

// 0x59EF10 — command 0x65 for the +0x1A4 object when it is a building.
MATCH_FUNC(0x59EF10)
char C_vt62B5A0::Cmd_59EF10(int a)
{
    TB5Obj* o = ((TB5Obj*)ADDR(selected_1a4));
    if (o && o->proto_08->type_04 == 0x50) {
        ((TB5World*)world_8c)->f_68->Send101_58D950(o, a);
        return 1;
    }
    return 0;
}

// 0x59EF50 — command 0x6A for one of our own buildings / type-0x46 objects.
MATCH_FUNC(0x59EF50)
char C_vt62B5A0::Cmd_59EF50(TB5Obj* o)
{
    if (o && o->owner_0c == this) {
        unsigned char t = o->proto_08->type_04;
        if (t == 0x50 || t == 0x46) {
            ((TB5World*)world_8c)->f_68->Send106_58E080(o);
            return 1;
        }
    }
    return 0;
}

// 0x59EF90 — command for the current selection (kind 5).
MATCH_FUNC(0x59EF90)
char C_vt62B5A0::Cmd_59EF90(int a)
{
#ifndef MATCHED_NATIVE
    TB5Obj** objs;
    int n;
    if (((T59EF90Vt*)this)->Select_A8(&objs, &n, 4, -1, -1, 5, 0, 0)) {
        objs[0]->Vb5_2e();
        ((TB5World*)world_8c)->f_68->Send109_58E230(objs, n, a);
        return 1;
    }
#endif
    return 0;
}

// 0x59F000 — command 0x?? (a, player, b).
MATCH_FUNC(0x59F000)
char C_vt62B5A0::Cmd_59F000(int a, int b)
{
    ((TB5World*)world_8c)->f_68->Send109_58E2E0(a, player_id, b);
    return 1;
}

// 0x59F030 — command for the current selection (kind 4).
MATCH_FUNC(0x59F030)
char C_vt62B5A0::Cmd_59F030(int a, int b)
{
#ifndef MATCHED_NATIVE
    TB5Obj** objs;
    int n;
    if (((T59EF90Vt*)this)->Select_A8(&objs, &n, 4, -1, -1, 4, 0, 0)) {
        objs[0]->Vb5_2e();
        ((TB5World*)world_8c)->f_68->Send107_58E0E0(objs, n, a, b);
        return 1;
    }
#endif
    return 0;
}

// 0x59F0A0 — command 6 for the selection; the first live (+0x44 > 0)
// member that is a class-0x15 type, or a class-4 unit whose civ (+0x4C)
// selects one of the per-civ types, gets its type's slot +0x30(this) hook.
MATCH_FUNC(0x59F0A0)
char C_vt62B5A0::Cmd_59F0A0()
{
#ifndef MATCHED_NATIVE
    TB5Obj** objs;
    short n;
    if (((T59EF90Vt*)this)->Select_A8(&objs, (int*)&n, 4, -1, -1, -1, 0, 0)) {
    TB5Proto* t = 0;
    for (int i = 0; i < n; i++) {
        if (t)
            break;
        TB5Obj* o = objs[i];
        if (o->f44 > 0.0f) {
            TB5Proto* p = o->proto_08;
            if (p->class_16 == 0x15) {
                t = p;
            } else if (p->class_16 == 4) {
                int b = p->b_10c == 1;
                switch (o->civ_4c) {
                case 0:
                    t = ((TB5Proto**)masters_74)[b ? 0x250 : 0x24e];
                    break;
                case 0x10:
                    t = ((TB5Proto**)masters_74)[b ? 0x78 : 0x162];
                    break;
                case 1:
                    t = ((TB5Proto**)masters_74)[b ? 0x7b : 0xda];
                    break;
                case 2:
                    t = ((TB5Proto**)masters_74)[b ? 0x7c : 0xdc];
                    break;
                case 3:
                    t = ((TB5Proto**)masters_74)[b ? 0x243 : 0x245];
                    break;
                case 0xf:
                    t = ((TB5Proto**)masters_74)[b ? 0x7a : 0xd8];
                    break;
                case 0x11:
                    t = ((TB5Proto**)masters_74)[b ? 0x38 : 0x39];
                    break;
                }
            }
        }
    }
    if (t)
        ((T59ED30Proto*)t)->Hook_30(this);
    ((TB5World*)world_8c)->f_68->SendUnitOrder_58E4A0(objs, n, 6, 0, 0, -1.0f, -1.0f, -1);
    return 1;
    }
#endif
    return 0;
}

// 0x59F250 — command slot +0x18 (player, a1, a2, a3, a4) unless a2 is -1 or a3 is 0.
MATCH_FUNC(0x59F250)
char C_vt62B5A0::Cmd_59F250(int a1, int a2, float a3, int a4)
{
    if (a2 == -1 || a3 == 0.0f)
        return 0;
#ifndef MATCHED_NATIVE
    ((T59F250Cmd*)((TB5World*)world_8c)->f_68)->Cmd_18(player_id, a1, a2, a3, a4);
#endif
    return 1;
}

// 0x59F2A0 — repair command: our / allied / gaia damaged buildings (type
// 0x50), or mutually allied damaged objects of the repairable classes, with
// +0x48 < 3; the selection leader's slot +0xC8 result gets slot +0x30(this),
// then command 0x58E330.
#ifndef MATCHED_NATIVE
class T59F2A0Vt {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18();
    virtual int Ally_1C(int player);   // +0x1C
};
class T59F400Res { public: virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C(); virtual void V20();
    virtual void V24(); virtual void V28(); virtual void V2C(); virtual void Bind_30(C_vt62B5A0* p); };
#endif
static inline int Hurt59F2A0(TB5Obj* t) { return (float)t->proto_08->hp_2a > t->hp_30; }
MATCH_FUNC(0x59F2A0)
char C_vt62B5A0::Repair_59F2A0(TB5Obj* t)
{
#ifndef MATCHED_NATIVE
    TB5Obj** objs;
    int n;
    if (((t->owner_0c == this || ((T59F2A0Vt*)this)->Ally_1C(t->owner_0c->player_id)
          || t->owner_0c->player_id == 0)
         && t->proto_08->type_04 == 0x50 && Hurt59F2A0(t) && t->b_48 < 3)
        || ((t->owner_0c == this
             || (((T59F2A0Vt*)this)->Ally_1C(t->owner_0c->player_id)
                 && ((T59F2A0Vt*)t->owner_0c)->Ally_1C(player_id)))
            && (t->proto_08->class_16 == 0x14 || t->proto_08->class_16 == 0x15
                || t->proto_08->class_16 == 0x16 || t->proto_08->class_16 == 2
                || t->proto_08->class_16 == 0x35 || t->proto_08->class_16 == 0xd
                || t->proto_08->class_16 == 0x33 || t->proto_08->class_16 == 0x36
                || t->proto_08->class_16 == 0x37)
            && Hurt59F2A0(t) && t->b_48 < 3)) {
        if (((T59EF90Vt*)this)->Select_A8(&objs, &n, 4, 4, -1, -1, 0, 0)) {
            T59F400Res* r = (T59F400Res*)objs[0]->Find_C8((int)t, 0, 0, 0);
            if (r)
                r->Bind_30(this);
            ((TB5World*)world_8c)->f_68->Send110_58E330(objs, n, t);
            return 1;
        }
    }
#endif
    return 0;
}

// 0x59F400 — selection command (kind -1): the leader's slot +0xC8 result
// gets slot +0x30(this); then command 0x58E4A0 (type 5).
MATCH_FUNC(0x59F400)
char C_vt62B5A0::Cmd_59F400(int a)
{
#ifndef MATCHED_NATIVE
    TB5Obj** objs;
    int n;
    if (((T59EF90Vt*)this)->Select_A8(&objs, &n, 4, -1, -1, -1, 0, 0)) {
        T59F400Res* r = (T59F400Res*)objs[0]->Find_C8(a, 0, 0, 0);
        if (r)
            r->Bind_30(this);
        ((TB5World*)world_8c)->f_68->SendUnitOrder_58E4A0(objs, n, 5, 0, a, -1.0f, -1.0f, -1);
        return 1;
    }
#endif
    return 0;
}

// 0x59F490 — selection command (kind 7) 0x58E5E0.
MATCH_FUNC(0x59F490)
char C_vt62B5A0::Cmd_59F490(int a1, int a2)
{
#ifndef MATCHED_NATIVE
    TB5Obj** objs;
    int n;
    if (((T59EF90Vt*)this)->Select_A8(&objs, &n, 4, -1, -1, 7, 0, 0)) {
        objs[0]->Vb5_2e();
        ((TB5World*)world_8c)->f_68->Send111_58E5E0(objs, n, a1, a2, 0, -1);
        return 1;
    }
#endif
    return 0;
}

// 0x59F500 — attack-building command (needs the +0x1A4 object and attribute
// 0x52 > 0): enemy buildings with +0x48 < 3 above ~half health use mode 1;
// a class-0x39 +0x1A4 object against enemy class-4 objects uses mode 2.
MATCH_FUNC(0x59F500)
char C_vt62B5A0::Cmd_59F500(TB5Obj* t)
{
#ifndef MATCHED_NATIVE
    TB5Obj** objs;
    int n;
    if (selected_1a4 && attrs[0x52] > 0.0f) {
        if (t->owner_0c != this && !((T59F2A0Vt*)this)->Ally_1C(t->owner_0c->player_id)
            && t->proto_08->type_04 == 0x50 && t->b_48 < 3
            && t->hp_30 / t->proto_08->hp_2a >= 0.5045f) {
            if (!((T59EF90Vt*)this)->Select_A8(&objs, &n, 4, 0x39, -1, 4, 0, 0))
                return 0;
            T59F400Res* r = (T59F400Res*)objs[0]->Find_C8((int)t, 0, 0, 0);
            if (r)
                r->Bind_30(this);
            ((TB5World*)world_8c)->f_68->Send116_58E3E0(objs, n, t, 1);
            return 1;
        }
        if (((TB5Obj*)ADDR(selected_1a4))->proto_08->class_16 == 0x39 && t->owner_0c != this
            && !((T59F2A0Vt*)this)->Ally_1C(t->owner_0c->player_id)
            && t->proto_08->class_16 == 4 && t->b_48 < 3) {
            if (!((T59EF90Vt*)this)->Select_A8(&objs, &n, 4, 0x39, -1, -1, 0, 0))
                return 0;
            T59F400Res* r = (T59F400Res*)objs[0]->Find_C8((int)t, 0, 0, 0);
            if (r)
                r->Bind_30(this);
            ((TB5World*)world_8c)->f_68->Send116_58E3E0(objs, n, t, 2);
            return 1;
        }
    }
#endif
    return 0;
}

// 0x59F6B0 / 0x59F750 — commands 0x58E910 / 0x58E950 for kinds 0, 1, 2 and
// 0x38 with the +0x1A4 object's id (-1 none).
// The original's byte-indexed jump table (2 entries) needs explicit labels for
// 3..0x37 that `goto` the default (a `break` is dropped before lowering, a
// separate `return 0` gives a third entry).
MATCH_FUNC(0x59F6B0)
char C_vt62B5A0::Cmd_59F6B0(unsigned char a)
{
    switch (a) {
    case 0:
    case 1:
    case 2:
    case 0x38:
        ((TB5World*)world_8c)->f_68->Send122_58E910((char)player_id, a, selected_1a4 ? ((TB5Obj*)ADDR(selected_1a4))->id_04 : -1);
        return 1;
    case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14:
    case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25: case 26:
    case 27: case 28: case 29: case 30: case 31: case 32: case 33: case 34: case 35: case 36: case 37: case 38:
    case 39: case 40: case 41: case 42: case 43: case 44: case 45: case 46: case 47: case 48: case 49: case 50:
    case 51: case 52: case 53: case 54: case 55:
        goto none;
    default:
    none:
        return 0;
    }
}

MATCH_FUNC(0x59F750)
char C_vt62B5A0::Cmd_59F750(unsigned char a)
{
    switch (a) {
    case 0:
    case 1:
    case 2:
    case 0x38:
        ((TB5World*)world_8c)->f_68->Send123_58E950((char)player_id, a, selected_1a4 ? ((TB5Obj*)ADDR(selected_1a4))->id_04 : -1);
        return 1;
    case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14:
    case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25: case 26:
    case 27: case 28: case 29: case 30: case 31: case 32: case 33: case 34: case 35: case 36: case 37: case 38:
    case 39: case 40: case 41: case 42: case 43: case 44: case 45: case 46: case 47: case 48: case 49: case 50:
    case 51: case 52: case 53: case 54: case 55:
        goto none;
    default:
    none:
        return 0;
    }
}

// 0x59F7F0 — can the player afford master object id (cost scaled by mult)?
// Buildings with an upgrade use the upgraded type's cost. Kind 4 is the
// population check (skipped with noPop): *why = 0x20 when housed out, 4 when
// a house would help. Resources 0..3 optionally net of the +0x40 / +0x50
// reservations; *why = the missing resource.
// WIP: 1-byte diff: original re-reads type_04 for the == 0x50 test (cmp byte
// [eax+4] twice), ours caches it in dl. Tried split ifs, a local, a second
// struct view, masters_74[id] re-index, permute.py (no gain).
// W7-8: a TU-local view does not stop the CSE; declaring m after the first
// guard and reading masters_74[id] directly in it prevents it (0x50 re-read).
MATCH_FUNC(0x59F7F0)
char C_vt62B5A0::CanAfford_59F7F0(short id, short* why, float mult, int noPop, int a5, int a6)
{
    if (why)
        *why = -1;
    if (!((TB5Proto**)masters_74)[id] || ((TB5Proto**)masters_74)[id]->type_04 < 0x46) {
        if (why)
            *why = -1;
        return 0;
    }
    TB5Proto* m = ((TB5Proto**)masters_74)[id];
    if (m->type_04 == 0x50 && m->upgrade_1f8 != -1 && ((TB5Proto**)masters_74)[m->upgrade_1f8])
        m = ((TB5Proto**)masters_74)[m->upgrade_1f8];
    for (int i = 0; i < 3; i++) {
        int kind = m->cost_16c[i].kind;
        if (kind < 0)
            continue;
        float need = m->cost_16c[i].amount * mult;
        if (kind == 4) {
            if (noPop)
                continue;
            if (!(attrs[0x2c / 4] < attrs[0x80 / 4])) {
                if (why)
                    *why = 0x20;
                return 0;
            }
            float cap = attrs[0x10 / 4] + attrs[0x2c / 4];
            float lim = attrs[0x80 / 4];
            if (lim < cap)
                cap = attrs[0x80 / 4];
            if (attrs[0x140 / 4] + attrs[0x2c / 4] + need > cap) {
                if (why) {
                    if (attrs[0x2c / 4] + attrs[0x10 / 4] < attrs[0x80 / 4])
                        *why = 4;
                    else
                        *why = 0x20;
                }
                return 0;
            }
        } else {
            float have = attrs[kind];
            if (kind == 0 || kind == 1 || kind == 2 || kind == 3) {
                if (a5)
                    have -= field_40[kind];
                if (a6)
                    have -= field_50[kind];
            }
            if (have < need) {
                if (why)
                    *why = kind;
                return 0;
            }
        }
    }
    return 1;
}

// 0x59FA00 — add master object id's flagged cost entries (types >= 0x46) to
// the attributes.
MATCH_FUNC(0x59FA00)
void C_vt62B5A0::AddCost_59FA00(short id)
{
    TB5Proto* p = ((TB5Proto**)masters_74)[id];
    if (p->type_04 >= 0x46) {
        for (int i = 0; i < 3; i++) {
            if (p->cost_16c[i].kind >= 0 && (char)p->cost_16c[i].flag)
                attrs[p->cost_16c[i].kind] += p->cost_16c[i].amount;
        }
    }
}

// 0x59FA90 — attribute 3 (net of the +0x4C / +0x5C reservations when asked)
// is at least 400.
MATCH_FUNC(0x59FA90)
int C_vt62B5A0::M_59FA90(int a1, int a2)
{
    float v = attrs[3];
    if (a1)
        v -= field_40[3];
    if (a2)
        v -= field_50[3];
    if (v < 400.0f)
        return 0;
    return 1;
}

// 0x59FB00 — age advance a (0x17..0x19, 0x27, 0x3A): apply the previous
// stages first (recursively), then push the age attributes into the tech
// tree (0x5919A5 / 0x5918FC / 0x591A3D / 0x5904DD); always clears attr 99.
MATCH_FUNC(0x59FB00)
void C_vt62B5A0::Age_59FB00(int a)
{
    switch (a) {
    case 0x3a:
        tech_102c->Research_5904DD((short)attrs[58]);
        break;
    case 0x19:
        tech_102c->M_5919A5((short)attrs[25]);
        tech_102c->Complete_5918FC((short)attrs[58]);
        tech_102c->M_591A3D((short)attrs[25]);
        tech_102c->Research_5904DD((short)attrs[25]);
        break;
    case 0x17:
        Age_59FB00(0x19);
        tech_102c->M_5919A5((short)attrs[23]);
        tech_102c->Complete_5918FC((short)attrs[25]);
        tech_102c->M_591A3D((short)attrs[23]);
        tech_102c->Research_5904DD((short)attrs[23]);
        break;
    case 0x18:
        Age_59FB00(0x17);
        tech_102c->M_5919A5((short)attrs[24]);
        tech_102c->Complete_5918FC((short)attrs[23]);
        tech_102c->M_591A3D((short)attrs[24]);
        tech_102c->Research_5904DD((short)attrs[24]);
        break;
    case 0x27:
        Age_59FB00(0x18);
        tech_102c->Complete_5918FC((short)attrs[24]);
        break;
    }
    attrs[99] = 0.0f;
}

// 0x59FAD0 — tech tree +0x102C: 0x591A3D when flag is set, else 0x5919A5.
MATCH_FUNC(0x59FAD0)
void C_vt62B5A0::Tech_59FAD0(int a1, char flag)
{
    if (flag)
        tech_102c->M_591A3D(a1);
    else
        tech_102c->M_5919A5(a1);
}

MATCH_FUNC(0x59FCF0)
// 0x59FCF0 — AI resource-site tracker feed: below threshold sends (0,0,0).
void C_vt62B5A0::Res_59FCF0()
{
    float* attr = attrs;
    if (attr[0x2c / 4] < g_61c584)
        res_1674->Add_539720(0, 0, 0);
    else
        res_1674->Add_539720(0, (float)(short)attr[0x94 / 4], (float)(short)attr[0xa0 / 4]);
}

// 0x59FD70 — place the player's start: with no objects yet, drop a town
// centre (0x6D, or 0x1BC when +0x148 is set) at a random free spot (5000
// tries), centre the view on it, give it 10000 hp-units and scatter +0x150
// villagers (0x53 / 0x125) within 3 tiles; with objects, centre on the
// existing town centre. Player 1 in a scenario with a camera start uses it.
class T59FD70Master {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18();
    virtual TB5Obj* Make_1C(C_vt62B5A0* owner, float x, float y, int a4);
    virtual void V20();
    virtual char Blocked_24(C_vt62B5A0* owner, float x, float y, int a4, int a5,
                            int a6, int a7, int a8, int a9, int a10, int a11, int a12);
    char pad_04[0x34 - 4];
    float sx_34;                  // +0x34
    float sy_38;                  // +0x38
};
MATCH_FUNC(0x59FD70)
void C_vt62B5A0::Start_59FD70()
{
    if (((TB5ObjList*)list_78)->count_08 == 0) {
        int idx = 0x6d;
        if (!Get_48F970() && attrs[0x148 / 4] > 0.0f)
            idx = 0x1bc;
        T59FD70Master* m = (T59FD70Master*)((TB5Proto**)masters_74)[idx];
        float hx = (m->sx_34 - (short)m->sx_34 > 0.0f) ? 0.5f : 0.0f;
        float hy = (m->sy_38 - (short)m->sy_38 > 0.0f) ? 0.5f : 0.0f;
        float y = (float)(rand_5FCA45() * (((TB5World*)world_8c)->map_34->h_0c - 30) / 32767 + 15) + hy;
        float x = (float)(rand_5FCA45() * (((TB5World*)world_8c)->map_34->w_08 - 30) / 32767 + 15) + hx;
        int tries;
        for (tries = 1; tries < 5000; tries++) {
            if (!m->Blocked_24(this, x, y, 0, 0, 1, 1, 1, 1, 1, 0, 0))
                break;
            y = (float)(rand_5FCA45() * (((TB5World*)world_8c)->map_34->h_0c - 30) / 32767 + 15) + hy;
            x = (float)(rand_5FCA45() * (((TB5World*)world_8c)->map_34->w_08 - 30) / 32767 + 15) + hx;
        }
        if (tries < 5000) {
            TB5Obj* tc = m->Make_1C(this, x, y, 0);
            Set_4ACA10((int)x, (int)y);
            SetPos_4ACA30(x, y, 0);
            tc->M_52F5D0(10000.0f);
            int n = (int)attrs[0x150 / 4];
            for (int k = 0; k < n; k++) {
                short type = 0x53;
                if (rand_5FCA45() % 100 >= 50)
                    type = 0x125;
                float px, py;
                do {
                    int dy = rand_5FCA45() * 6 / 32767 - 3;
                    int dx = rand_5FCA45() * 6 / 32767 - 3;
                    py = rand_5FCA45() * 3.0518509e-05f + dy + y;
                    px = rand_5FCA45() * 3.0518509e-05f + dx + x;
                } while (py < 0.0f || ((TB5World*)world_8c)->map_34->h_0c <= py
                         || px < 0.0f || ((TB5World*)world_8c)->map_34->w_08 <= px
                         || ((T59FD70Master*)((TB5Proto**)masters_74)[type])->Blocked_24(this, px, py, 0, 0, 1, 1, 1, 1, 1, 0, 0));
                ((T59FD70Master*)((TB5Proto**)masters_74)[type])->Make_1C(this, px, py, 0);
            }
        }
    } else {
        TB5Obj* o = ((TB5ObjList*)list_78)->Find_49A920(0x6d, 0, 0, 0, 0, 0);
        if (!o) {
            o = ((TB5ObjList*)list_78)->Find_49A920(0x1bc, 0, 0, 0, 0, 0);
            if (!o)
                o = ((TB5ObjList*)list_78)->items_04[0];
        }
        Set_4ACA10((int)o->x_38, (int)o->y_3c);
        SetPos_4ACA30(o->x_38, o->y_3c, 0);
    }
    if (player_id == 1 && g_6645c4->Get9A9_4217B0()
        && (g_6645c4->Get928_421760() || g_6645c4->Get9D4_421780())) {
        TB5Scen* sc = ((TB5World*)world_8c)->scen_6c;
        if (sc) {
            int sx = sc->x_61f0;
            if (sx != -1)
                SetPos_4ACA30((float)sx, (float)sc->y_61f4, 0);
        }
    }
}

// 0x5A01F0 — add the (full-price) cost of master object id to a resource
// accumulator (0x4118E0 per pair).
class T5A01F0Out { public: void Add_4118E0(int kind, int amount); };
MATCH_FUNC(0x5A01F0)
void C_vt62B5A0::AddCost_5A01F0(short id, int a2, T5A01F0Out* out, int a4)
{
    short k0, a0, k1, a1, k2, a2_;
    GetCost_59E300(id, 0, &k0, &a0, &k1, &a1, &k2, &a2_, 1.0f);
    out->Add_4118E0(k0, a0);
    out->Add_4118E0(k1, a1);
    out->Add_4118E0(k2, a2_);
}

// 0x5A0270 — total cost (sum of the three amounts) of master object id.
MATCH_FUNC(0x5A0270)
int C_vt62B5A0::TotalCost_5A0270(short id)
{
    short k0, a0, k1, a1, k2, a2;
    GetCost_59E300(id, 0, &k0, &a0, &k1, &a1, &k2, &a2, 1.0f);
    return a0 + a1 + a2;
}

MATCH_FUNC(0x5A02C0)
int C_vt62B5A0::Check_5A02C0(int index)
{
    S5A02C0Row* row = (*(S5A02C0Row ***)&masters_74)[index];
    if ((row != 0 && row->field_5a != 0) || index == 0x6d)
        return 1;
    return 0;
}

// 0x5A02F0 — turn the player into a computer player: create the AI object
// (0x56A880), name it, then feed its knowledge base every visible tile
// (0x55EB20) and the objects there (0x55FF90: own type-0x19 objects; gold
// (class 0xF) within 30 and class 5 within 100 tiles of the town center
// 0x6D when there is one), add the player's own objects (+0x40) and start
// the plan (+0x3818 slot +0x30).
extern "C" int __cdecl abs(int);
extern char g_662be0[];

#include "ui/C_vt621200.hpp"   // folded: M403250, ViewPlayerInfo, DiamMapMaster, T5836B0Type, T5A02F0Proto, S62AType, M6213Type, S622368Rec
struct T5A02F0Obj {
    char pad_00[4];
    int id_04;                    // +0x04
    C_vt621200* proto_08;       // +0x08
    void* owner_0c;               // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    char pad_40[0xa8 - 0x40];
    int f_a8;                     // +0xA8
};
struct T5A02F0Tile {              // 0x1C bytes
    char pad_00[0xd];
    unsigned char count_0d;       // +0x0D
    char pad_0e[0x14 - 0xe];
    T5A02F0Obj** objs_14;         // +0x14
    char pad_18[4];
};
struct T5A02F0Map {
    char pad_00[8];
    int w_08;                     // +0x08
    int h_0c;                     // +0x0C
    char pad_10[0x8e8c - 0x10];
    T5A02F0Tile** rows_8e8c;      // +0x8E8C
};
struct T5A02F0World { char pad_00[0x34]; T5A02F0Map* map_34; };
class T5A02F0Vis { public: char Get_5DDB50(int x, int y); };
struct T5A02F0List {
    char pad_00[4];
    T5A02F0Obj** items_04;        // +0x04
    int count_08;                 // +0x08
    T5A02F0Obj* Find_49A920(int type, float x, float y, int a4, int a5, int a6);
};
class T5A02F0Know { public: void Clear_55EB20(int x, int y); void NoteObject_55FF90(T5A02F0Obj* o, int a); };
class T5A02F0Plan {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void Start_30(int a);   // +0x30
};
class T5A02F0Ai {
public:
    T5A02F0Ai(int a, int id, char* name, void* player, char* s1, char* s2, char* s3);   // 0x56A880
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void Add_40(T5A02F0Obj* o);   // +0x40
    char pad_04[0x1658 - 4];
    T5A02F0Know know_1658;        // +0x1658
    char pad_1659[0x3818 - 0x1659];
    T5A02F0Plan plan_3818;        // +0x3818
    char pad_381c[0x52fc - 0x381c];
};
class Cv_5A02F0 {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28();
    virtual void Name_2C(char* a, char* b, char* c, int d, int e);   // +0x2C
    int f_04;                     // +0x04
    char pad_08[0x78 - 8];
    T5A02F0List* list_78;         // +0x78
    char pad_7c[0x88 - 0x7c];
    T5A02F0Vis* vis_88;           // +0x88
    T5A02F0World* world_8c;       // +0x8C
    char pad_90[0x98 - 0x90];
    char* name_98;                // +0x98
    int id_9c;                    // +0x9C
    unsigned char b_a0;           // +0xA0
    char pad_a1[0x1068 - 0xa1];
    T5A02F0Ai* ai_1068;           // +0x1068
    void MakeAi_5A02F0();
};

MATCH_FUNC(0x5A02F0)
void Cv_5A02F0::MakeAi_5A02F0()
{
    char buf[256];
    if (ai_1068)
        return;
    b_a0 = 3;
    f_04 = 1;
    ai_1068 = new T5A02F0Ai(0, id_9c, name_98, this, g_662be0, g_662be0, g_662be0);
    g_6645c4->GetString_41C920(0x277b, buf, 0x100);
    Name_2C(buf, buf, buf, 0, g_6645c4->Get_5BAEA0());
    int x = -1;
    int y = -1;
    if (list_78) {
        T5A02F0Obj* tc = list_78->Find_49A920(0x6d, -1.0f, -1.0f, 1, 2, 0);
        if (tc) {
            x = (int)tc->x_38;
            y = (int)tc->y_3c;
        }
    }
    for (int row = 0; row < world_8c->map_34->h_0c; row++) {
        for (int col = 0; col < world_8c->map_34->w_08; col++) {
            char vis = vis_88->Get_5DDB50(col, row);
            if (vis) {
                ai_1068->know_1658.Clear_55EB20(col, row);
                T5A02F0Tile* tile = &world_8c->map_34->rows_8e8c[row][col];
                if (tile && tile->count_0d > 0) {
                    for (int k = 0; k < tile->count_0d; k++) {
                        T5A02F0Obj* o = tile->objs_14[k];
                        if (o->id_04 > 0) {
                            C_vt621200* pr = o->proto_08;
                            if (pr->type_04 != 0x19) {
                                if (vis != 0xf && (vis != (char)0x80 || !pr->fog_visibility_6d))
                                    continue;
                                int cls = pr->cls_16;
                                if (cls == 0xf) {
                                    if (x != -1) {
                                        if (abs(x - (int)o->x_38) > 30)
                                            continue;
                                        if (abs(y - (int)o->y_3c) > 30)
                                            continue;
                                    }
                                } else if (cls == 5) {
                                    if (x != -1) {
                                        if (abs(x - (int)o->x_38) > 100)
                                            continue;
                                        if (abs(y - (int)o->y_3c) > 100)
                                            continue;
                                    }
                                }
                            } else {
                                if (vis != (char)0x80 || o->owner_0c != this || !o->f_a8)
                                    continue;
                            }
                            ai_1068->know_1658.NoteObject_55FF90(o, 0);
                        }
                    }
                }
            }
        }
    }
    if (list_78) {
        for (int i = 0; i < list_78->count_08; i++) {
            T5A02F0Obj* o = list_78->items_04[i];
            if (o && o->id_04 > 0)
                ai_1068->Add_40(o);
        }
    }
    ai_1068->plan_3818.Start_30(0);
}

// 0x5A0640 — AI debug status line `line` (1..6) into the matching +0x106C
// buffer: selected AI group / target / formation, gatherer split and counts,
// the 40 goal values, doctrine and rule timing. Without an AI of its own the
// player reports the world's current computer player instead.
// WIP (full size, 2160 vs 2153; lines 0 and 2..6 match): in line 1 the original
// keeps the selected group (+0x41D4) test value in edi and the view (eax) live,
// re-loading [eax+0x41D4] for NthUnit_570AA0 and re-testing edi before the
// strcpy arm; VC6 here reuses the test value (eax) for the call, which shifts
// the text/last registers (ebx/edi swapped) and the eax/ecx/edx rotation of the
// rest of line 1. Tried: named g (threads the 2nd test), volatile read, nested
// ifs, test through the +0x40E4 sub-object path, SP3 compiler: no change.
// Batch 48: a volatile read in the NthUnit_570AA0 call only (the tests stay
// plain) gives the orig's edi test value + reload (diff 242 -> 66 lines). Left:
// text/last ebx/edi swapped in the first arm, `fg = 0` stored before `push 0`
// (orig after), and the id/units/type/task slots (orig ebp = task, [0x14] type,
// [0x18] id, [0x1c] units); 48 orders of those statements and of `fg = 0`: best
// 47 vs 48 lines, no fix.
// W11: nested `if (g==0) { if (cp != -1) {...} }` without volatile: 229.
// The volatile can't stay in a MATCH body anyway; park candidate.
#include "sim/C_vt629C38.hpp"
#include "sim/C_vt629AB0.hpp"
// WIP 2026-12-17 (Scripts/guided_search.py) blk 43 -> 15: the AI-status sprintf jumps to the shared `return lines_106c[0]` (done:), `task` read before units/type.
WIP_FUNC(0x5A0640)
char* C_vt62B5A0::Status_5A0640(int line)
{
    if (view_1068 == 0) {
        if (((TB5World*)world_8c)->player_11c != -1 && ((TB5World*)world_8c)->players_4c[((TB5World*)world_8c)->player_11c] != 0) {
            TB5View* ai = ((TB5World*)world_8c)->players_4c[((TB5World*)world_8c)->player_11c]->view_1068;
            if (ai != 0) {
                int last = ai->lastMs_5004;
                int ave = ai->aveMs_5008;
                sprintf_5FCE14(lines_106c[0], "ConCP=%d, CurCP=%d, AveUAms=%3d, LastUAms=%3d, UA=%s.",
                               ((TB5World*)world_8c)->b_216, ((TB5World*)world_8c)->player_11c, ave, last,
                               ((TB5View40E4*)((char*)ai + 0x40E4))->StepName_573680());
                return lines_106c[0];
            }
            sprintf_5FCE14(lines_106c[0], "ConCP=%d, CurCP=%d.", ((TB5World*)world_8c)->b_216, ((TB5World*)world_8c)->player_11c);
            return lines_106c[0];
        }
        return "Invalid currentUpdateComputerPlayer...";
    }
    if (line == 1) {
        if (view_1068->group_41d4 == 0 && ((TB5World*)world_8c)->player_11c != -1) {
            TB5View* ai = ((TB5World*)world_8c)->players_4c[((TB5World*)world_8c)->player_11c]->view_1068;
            int last = ai->lastMs_5004;
            int ave = ai->aveMs_5008;
            sprintf_5FCE14(lines_106c[0], "No selected AI group:  CurCP=%d, AveUAms=%3d, LastUAms=%3d, UA=%s.",
                           ((TB5World*)world_8c)->player_11c, ave, last,
                           ((TB5View40E4*)((char*)ai + 0x40E4))->StepName_573680());
            goto done;
        }
        if (view_1068->group_41d4 == 0) {
            strcpy(lines_106c[0], "No selected AI group, curCP=-1.");
        done:
            return lines_106c[0];
        }
        char buf[0x100];
        TB5FormGroup* fg = 0;
        TB5Obj* u = ((TB5World*)world_8c)->Get_5EA420((*(C_vt629C38* volatile*)&view_1068->group_41d4)->NthUnit_570AA0(0));
        if (u != 0 && u->group_78 != -1)
            fg = ((TB5World*)world_8c)->Find_5EB0F0(u->group_78);
        TB5Obj* t = 0;
        if (view_1068->group_41d4->f_fc != -1)
            t = ((TB5World*)world_8c)->Get_5EA420(view_1068->group_41d4->f_fc);
        int id = view_1068->group_41d4->id_40;
        int task = view_1068->group_41d4->sub_f8;
        int units = view_1068->group_41d4->count_f0;
        int type = view_1068->group_41d4->type_48;
        sprintf_5FCE14(lines_106c[0], "AIGroup ID=%d: Type=%d (%s), %d Units, Action=%d (%s), ",
                       id, type, view_1068->group_41d4->TypeName_570710(), units, task,
                       view_1068->group_41d4->TaskName_570AF0());
        if (t != 0)
            sprintf_5FCE14(buf, "Target=%d (%s, (%6.2f, %6.2f)), ", t->id_04,
                           (char*)t->proto_08->name_08, t->x_38, t->y_3c);
        else
            sprintf_5FCE14(buf, "No Target, ");
        strcat(lines_106c[0], buf);
        if (fg == 0)
            sprintf_5FCE14(buf, "No FormGroup.");
        else {
            int fid = fg->id_c4;
            sprintf_5FCE14(buf, "FormGroupID=%d (%6.2f, %6.2f).", fid, fg->Pos_04()[0],
                           fg->Pos_04()[2]);
        }
        strcat(lines_106c[0], buf);
        return lines_106c[0];
    }
    if (line == 2) {
        sprintf_5FCE14(lines_106c[1], "Gatherer percentage: Food %d%%, Wood %d%%, Gold %d%%, Stone %d%%",
                       ((TB5View40E4*)((char*)view_1068 + 0x40E4))->Get_579640(0x75),
                       ((TB5View40E4*)((char*)view_1068 + 0x40E4))->Get_579640(0x78),
                       ((TB5View40E4*)((char*)view_1068 + 0x40E4))->Get_579640(0x76),
                       ((TB5View40E4*)((char*)view_1068 + 0x40E4))->Get_579640(0x77));
        return lines_106c[1];
    }
    if (line == 3) {
#define SN() ((TB5View40E4*)((char*)view_1068 + 0x40E4))
#define RES() ((C_vt629AB0*)((char*)view_1068 + 0x3720))
        sprintf_5FCE14(lines_106c[2], "Gatherer count: %s %d, %s %d, %s %d, %s %d.  Total civilians %d",
                       RES()->Name_56C5F0(0), SN()->Get_580E50(0), RES()->Name_56C5F0(1),
                       SN()->Get_580E50(1), RES()->Name_56C5F0(2), SN()->Get_580E50(2),
                       RES()->Name_56C5F0(3), SN()->Get_580E50(3), SN()->Get_579580());
        return lines_106c[2];
    }
    if (line == 4) {
#define G(i) view_1068->obj_1658.Get_562EE0(i)
        sprintf_5FCE14(lines_106c[3], "Goals: %4d %4d %4d %4d %4d %7d %4d %4d %4d %4d %7d %4d %4d %4d %4d %7d %4d %4d %4d %4d",
                       G(0), G(1), G(2), G(3), G(4), G(5), G(6), G(7), G(8), G(9),
                       G(10), G(11), G(12), G(13), G(14), G(15), G(16), G(17), G(18), G(19));
        return lines_106c[3];
    }
    if (line == 5) {
        sprintf_5FCE14(lines_106c[4], "            %4d %4d %4d %4d %4d %7d %4d %4d %4d %4d %7d %4d %4d %4d %4d %7d %4d %4d %4d %4d",
                       G(20), G(21), G(22), G(23), G(24), G(25), G(26), G(27), G(28), G(29),
                       G(30), G(31), G(32), G(33), G(34), G(35), G(36), G(37), G(38), G(39));
        return lines_106c[4];
    }
#undef G
#undef SN
#undef RES
    if (line == 6) {
        sprintf_5FCE14(lines_106c[5], "Doctrine: %4d;     Timing per loop: %dms with %d rules evaluated, and %d rules fired",
                       view_1068->obj_1658.doctrine_104, view_1068->loopMs_3f50,
                       view_1068->rulesEval_3f4c, view_1068->rulesFired_3f4e);
        return lines_106c[5];
    }
    return "Invalid status line number.";
}
MATCH_FUNC(0x5A10E0)
void C_vt62B5A0::M_5A10E0(int a1)
{
    sub_55A0D0(a1);
}

// 0x5A0EB0 — read strategic number a from the +0x40E4 stat holder; -1 when
// there is no view.
MATCH_FUNC(0x5A0EB0)
int C_vt62B5A0::GetSN_5A0EB0(int a)
{
    if (view_1068)
        return ((TB5View40E4*)((char*)view_1068 + 0x40E4))->Get_579640(a);
    return -1;
}

// 0x5A0EE0 — printf-style log through the +0x1068 view (0x411630).
extern void __cdecl log_411630(void* m, const char* fmt, ...);
#ifndef MATCHED_NATIVE
extern "C" int __cdecl vsprintf_5FD11E(char* buf, const char* fmt, char* args);
typedef void (__cdecl *FnLog5A0EE0)(void* m, char* s);
#endif
MATCH_FUNC(0x5A0EE0)
void __cdecl Log_5A0EE0(C_vt62B5A0* p, const char* fmt, ...)
{
#ifndef MATCHED_NATIVE
    char buf[1024];
    if (p->view_1068) {
        vsprintf_5FD11E(buf, fmt, (char*)(&fmt + 1));
        ((FnLog5A0EE0)log_411630)(p->view_1068, buf);
    }
#endif
}

// 0x5A0F30 — forward five command args to the +0x1068 view entry 0x56BE30;
// returns 0 when there is no view.
MATCH_FUNC(0x5A0F30)
int C_vt62B5A0::M_5A0F30(int a1, int a2, int a3, int a4, int a5)
{
    if (!view_1068)
        return 0;
    return view_1068->Notify_56BE30(a1, a2, a3, a4, a5);
}

// 0x5A0F60 — vtable +0x110: base add (0x4AE810), then (unless proto id 11)
// register the object with the +0x1068 view and its +0x104 list (flag 0 in
// game modes 2/3), and with the +0x1BD8 / +0x1C00 sets by proto id/kind.
MATCH_FUNC(0x5A0F60)
int C_vt62B5A0::AddObject_5A0F60(void* obj, int a2, int a3)
{
    T5A0F60Obj* o = (T5A0F60Obj*)obj;
    T5A0F60Self* self = (T5A0F60Self*)this;
    int r = C_vt622368::Added_4AE810(o, a2, a3);
    if (o->proto_08->id_16 == 11)
        return r;
    if (self->view_1068 && o->id_04 >= 0)
    {
        self->view_1068->Add_40(o);
        int flag = 1;
        if (self->game_8c->mode_29 == 2 || self->game_8c->mode_29 == 3)
            flag = 0;
        self->view_1068->list_104.UnitCreated_5502B0(o, flag);
    }
    if (o->proto_08->id_16 == 0x2a || o->proto_08->id_16 == 0x2b)
        self->set_1bd8->Add_499D90(o);
    if (o->proto_08->kind_04 == 0x50 && o->proto_08->field_1fa >= 0)
        self->set_1c00->Add_499D90(o);
    return r;
}

// 0x5A1020 — counterpart of 0x5A0F60: unregister from the view, base remove
// (0x4AE880), then drop from the +0x1BD8 / +0x1C00 sets.
MATCH_FUNC(0x5A1020)
void C_vt62B5A0::Remove_5A1020(TB5Obj* o, int a2, int a3, int a4)
{
    if (view_1068 && o->proto_08->class_16 != 11 && o->id_04 >= 0)
        view_1068->Remove_44(o->id_04);
    C_vt622368::Removed_4AE880(o, a2, a3, a4);
    if (o->proto_08->class_16 == 0x2a || o->proto_08->class_16 == 0x2b)
        set_1bd8->Remove_499DD0(o, 0);
    if (o->proto_08->type_04 == 0x50 && o->proto_08->field_1fa >= 0)
        set_1c00->Remove_499DD0(o, 0);
}

// 0x5A10F0 / 0x5A1310 — allocate a 4-byte holder for a1, hand it to the
// world's +0x68 manager (58DB40 / 43D7B0) as (id_9c, holder, 1, a2, a3, a4, a5),
// then free it. 0x5A1240 is the same manager call without a holder (58D8D0).
extern void* __cdecl Calloc_5F8FF0(int count, int size);
extern void __cdecl Free_5F90B0(void* p);

// 0x5A10B0 — apply float change a2 to player command a1 on the world +0x68
// manager entry (0x43D9A0).
MATCH_FUNC(0x5A10B0)
void C_vt62B5A0::M_5A10B0(int a1, int a2)
{
    ((TB5World*)world_8c)->f_68->SendAddAttribute_43D9A0(player_id, a1, (float)a2);
}

MATCH_FUNC(0x5A10F0)
void C_vt62B5A0::M_5A10F0(int a1, int a2, int a3, int a4, int a5)
{
    int* p = (int*)Calloc_5F8FF0(1, 4);
    *p = a1;
    ((TB5World*)world_8c)->f_68->Send102_58DB40(player_id, p, 1, a2, a3, a4, a5);
    Free_5F90B0(p);
}

// 0x5A1150 / 0x5A11B0 — seven-argument +0x1068 view forwards: 0x58DD40 with a
// fresh 4-byte holder carrying a1, then free it; and the +0x104 list entry
// 0x550600 followed by the +0x1658 object update 0x408650 when a6 > 10000.
extern void* __cdecl sub_5F8FF0(int n, int size);
extern void __cdecl sub_5F90B0(void* p);

MATCH_FUNC(0x5A1150)
void C_vt62B5A0::M_5A1150(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    int* p = (int*)sub_5F8FF0(1, 4);
    *p = a1;
    ((TB5World*)world_8c)->f_68->Send105_58DD40(player_id, p, 1, a2, a3, a4, a5, a6, a7);
    sub_5F90B0(p);
}

MATCH_FUNC(0x5A11B0)
void C_vt62B5A0::M_5A11B0(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    if (view_1068) {
        view_1068->list_104.M_550600(a1, a2, a3, a4, a5, a6, a7);
        if (a6 > 0x2710)
            view_1068->obj_1658.M_408650(a6);
    }
}

MATCH_FUNC(0x5A1210)
void C_vt62B5A0::M_5A1210(int a1, int a2)
{
    if (view_1068)
        view_1068->list_104.BindUnit_550380(a1, a2);
}

MATCH_FUNC(0x5A1240)
void C_vt62B5A0::M_5A1240(int a1, int a2, int a3)
{
    ((TB5World*)world_8c)->f_68->Send100_58D8D0(player_id, a2, a1, a3);
}

// 0x5A1270 / 0x5A12D0 — when the +0x1068 view exists, forward a2 to its
// +0x40E4 sub-object entry (0x56BC40). The unused args keep the original
// 0x10 / 0xc stack pops.
MATCH_FUNC(0x5A1270)
void C_vt62B5A0::M_5A1270(int a1, int a2, int a3, int a4)
{
    (void)a1; (void)a3; (void)a4;
    if (view_1068)
        view_1068->M_56BC40(a2);
}

MATCH_FUNC(0x5A1290)
void C_vt62B5A0::M_5A1290(int a1, int a2, int a3)
{
    ((TB5World*)world_8c)->f_68->Send101_58D9D0(player_id, a2, a1, a3);
}

MATCH_FUNC(0x5A12C0)
void C_vt62B5A0::M_5A12C0(int a, int b, int c, int d)
{
    (void)a; (void)b; (void)c; (void)d;
}

MATCH_FUNC(0x5A12D0)
void C_vt62B5A0::M_5A12D0(int a1, int a2, int a3)
{
    (void)a1; (void)a3;
    if (view_1068)
        view_1068->M_56BC40(a2);
}

// 0x5A12F0 — forward the object's short id to the +0x68 world manager entry
// (0x58DFD0).
MATCH_FUNC(0x5A12F0)
void C_vt62B5A0::M_5A12F0()
{
    ((TB5World*)world_8c)->f_68->Send103Sub10_58DFD0((short)player_id);
}

MATCH_FUNC(0x5A1310)
void C_vt62B5A0::M_5A1310(int a1, int a2, int a3, int a4, int a5)
{
    int* p = (int*)Calloc_5F8FF0(1, 4);
    *p = a1;
    ((TB5World*)world_8c)->f_68->Cmd02_43D7B0(player_id, p, 1, a2, a3, a4, a5);
    Free_5F90B0(p);
}

// 0x5A1370 — short-id variant of the same world +0x68 command entry (0x58DE90).
MATCH_FUNC(0x5A1370)
void C_vt62B5A0::M_5A1370(int a1, int a2)
{
    ((TB5World*)world_8c)->f_68->SendStance_58DE90((short)player_id, (short)a1, (short)a2);
}

// 0x5A13A0 — set up the AI of this player (only with a +0x1068 AI view):
// load the city plan (+0x1030 slot +0x40), reset the +0x1658 build lists,
// load the rule set (+0x3818, 0x56F350) from the lobby name, the scenario
// per-player name, "RandomGameSpecialized" or "RandomGame", set diplomacy
// stances (+0x1348) toward every player, the difficulty (+0x1498) and an
// optional scenario AI file. The RNG state is preserved around it.
class T5A13A0Plan {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void Load_40(char* name, int w, int h, int a4, int a5, int a6);
};
class T5A13A0Build { public: void M_55F910(); void M_55F940(); void Learn_565670(char* file); };
class T5A13A0Rules { public: void SetNames_56F350(char* name, char* path, char* base); };
class T5A13A0Dipl { public: void M_40CE70(int player, int kind, int value); void Set_40CFB0(int player, int enemy); };
class T5A13A0Diff { public: void SetPersonality_40D690(int level); };
#include "sim/C_vt6299CC.hpp"
class T5A13A0Game { public: int Get9BE_4219E0(); };
class T5A13A0Self {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14();
    virtual int IsAlly_18(int player);
    virtual int IsNeutral_1C(int player);
};
extern char g_662be0[];
typedef void (__cdecl* FnLog5A13A0_2)(void* m, const char* fmt);
typedef void (__cdecl* FnLog5A13A0_3)(void* m, const char* fmt, char* a);
typedef void (__cdecl* FnLog5A13A0_3i)(void* m, const char* fmt, int a);
typedef int (__cdecl* FnSpr5A13A0_3)(char* buf, const char* fmt, char* a);
typedef int (__cdecl* FnSpr5A13A0_4)(char* buf, const char* fmt, char* a, char* b);
extern void __cdecl log_411630(void* m, const char* fmt, ...);
MATCH_FUNC(0x5A13A0)
void C_vt62B5A0::InitAI_5A13A0(int a1, char* plan, char* rules, int a4, int a5)
{
#ifndef MATCHED_NATIVE
    char path[224];
    char rname[224];
    char sel[256];
    char none[256];
    char noplan[256];
    char tmp[256];
    int seed = rand_5FCA45();
    if (view_1068) {
        g_6645c4->GetString_41C920(0x2775, noplan, 256);
        g_6645c4->GetString_41C920(0x277b, none, 256);
        strcpy(tmp, g_662be0);
        strcpy(sel, g_662be0);
        if (plan) {
            if (strcmp(plan, none) == 0) {
                ((FnLog5A13A0_2)log_411630)(view_1068, "Loading no city plan (influence placement will be used).");
                ((T5A13A0Plan*)((char*)view_1068 + 0x1030))->Load_40("NONE", ((TB5World*)world_8c)->map_34->w_08, ((TB5World*)world_8c)->map_34->h_0c, 0, 0, 0);
            } else {
                ((FnLog5A13A0_3)log_411630)(view_1068, "Loading city plan=%s.", plan);
                ((T5A13A0Plan*)((char*)view_1068 + 0x1030))->Load_40(plan, ((TB5World*)world_8c)->map_34->w_08, ((TB5World*)world_8c)->map_34->h_0c, 0, 0, 0);
            }
        } else {
            ((FnLog5A13A0_2)log_411630)(view_1068, "Loading no city plan (influence placement will be used).");
            ((T5A13A0Plan*)((char*)view_1068 + 0x1030))->Load_40("NONE", ((TB5World*)world_8c)->map_34->w_08, ((TB5World*)world_8c)->map_34->h_0c, 0, 0, 0);
        }
        ((T5A13A0Build*)((char*)view_1068 + 0x1658))->M_55F910();
        ((T5A13A0Build*)((char*)view_1068 + 0x1658))->M_55F940();
        strcpy(path, g_662be0);
        strcpy(rname, g_662be0);
        if (*g_6645c4->M_5BB060(player_id - 1)) {
            ((FnLog5A13A0_3)log_411630)(view_1068, "Loading rule set=%s.", g_6645c4->M_5BB060(player_id - 1));
            char* dir = (char*)g_6645c4->field_24 + 0x156c;
            ((FnSpr5A13A0_4)sprintf_5FCE14)(path, "%s%s.per", dir, g_6645c4->M_5BB060(player_id - 1));
            ((T5A13A0Rules*)((char*)view_1068 + 0x3818))->SetNames_56F350(0, path, g_6645c4->M_5BB060(player_id - 1));
        } else if (rules && strcmp(rules, none) != 0) {
            ((FnLog5A13A0_3)log_411630)(view_1068, "Loading rule set=%s.", rules);
            TB5Scen* sc = ((TB5World*)g_6645c4->world_41C)->scen_6c;
            if (sc) {
                ((FnSpr5A13A0_3)sprintf_5FCE14)(rname, "%s", sc->aiNames_1398[player_id]);
                ((FnSpr5A13A0_4)sprintf_5FCE14)(path, "%s%s.per", (char*)g_6645c4->field_24 + 0x156c, rname);
            }
            if (strcmp(rname, g_662be0) != 0)
                ((T5A13A0Rules*)((char*)view_1068 + 0x3818))->SetNames_56F350(rules, path, rname);
        } else if (strcmp(sel, "RandomGameSpecialized") != 0) {
            ((FnLog5A13A0_3)log_411630)(view_1068, "Loading random game selected rule set=%s.", sel);
            ((FnSpr5A13A0_4)sprintf_5FCE14)(path, "%s%s.per", (char*)g_6645c4->field_24 + 0x156c, "RandomGame");
            ((T5A13A0Rules*)((char*)view_1068 + 0x3818))->SetNames_56F350(sel, path, "RandomGame");
        } else {
            ((FnLog5A13A0_2)log_411630)(view_1068, "Rule set has been initialized with code-controlled options.");
            ((FnSpr5A13A0_4)sprintf_5FCE14)(path, "%s%s.per", (char*)g_6645c4->field_24 + 0x156c, "RandomGame");
            ((T5A13A0Rules*)((char*)view_1068 + 0x3818))->SetNames_56F350(0, path, "RandomGame");
        }
        ((FnLog5A13A0_3i)log_411630)(view_1068, "Setting difficulty level to %d.", ((T5A13A0Game*)g_6645c4)->Get9BE_4219E0());
        ((C_vt6299CC*)view_1068)->Refresh_56BCD0();
        int i;
        for (i = 1; i < ((TB5World*)world_8c)->count_48; i++) {
            if (i == player_id) {
                ((T5A13A0Dipl*)((char*)view_1068 + 0x1348))->M_40CE70(i, 0, 0);
                ((T5A13A0Dipl*)((char*)view_1068 + 0x1348))->M_40CE70(i, 2, 0x64);
            } else if (((T5A13A0Self*)this)->IsAlly_18(i)) {
                ((T5A13A0Dipl*)((char*)view_1068 + 0x1348))->M_40CE70(i, 0, 0x4a);
                ((T5A13A0Dipl*)((char*)view_1068 + 0x1348))->M_40CE70(i, 2, 0x18);
            } else if (((T5A13A0Self*)this)->IsNeutral_1C(i)) {
                ((T5A13A0Dipl*)((char*)view_1068 + 0x1348))->M_40CE70(i, 0, 0x18);
                ((T5A13A0Dipl*)((char*)view_1068 + 0x1348))->M_40CE70(i, 2, 0x4a);
            }
        }
        for (i = 1; i < ((TB5World*)world_8c)->count_48; i++) {
            if (((T5A13A0Self*)this)->IsAlly_18(i) || ((T5A13A0Self*)this)->IsNeutral_1C(i))
                ((T5A13A0Dipl*)((char*)view_1068 + 0x1348))->Set_40CFB0(i, 0);
            else
                ((T5A13A0Dipl*)((char*)view_1068 + 0x1348))->Set_40CFB0(i, 1);
        }
        ((T5A13A0Diff*)((char*)view_1068 + 0x1498))->SetPersonality_40D690(a4);
        char* file = ((TB5World*)world_8c)->scen_6c->aiFile_1050;
        if (file && strlen(file))
            ((T5A13A0Build*)((char*)view_1068 + 0x1658))->Learn_565670(file);
    }
    srand_5FCA3B(seed);
#endif
}

// 0x5A1CD0 — nonzero test on the +0x40E4 stat holder entry (0x580180); 0 when
// there is no view.
MATCH_FUNC(0x5A1CD0)
int C_vt62B5A0::M_5A1CD0(int a)
{
    if (!view_1068)
        return 0;
    return ((TB5View40E4*)((char*)view_1068 + 0x40E4))->M_580180(a);
}

// 0x5A1CF0 — when the +0x1068 view exists, call the embedded +0x1658 object's
// setup with a2 and then its two-argument update with (a1, a2).
MATCH_FUNC(0x5A1CF0)
void C_vt62B5A0::M_5A1CF0(int a1, int a2)
{
    if (view_1068) {
        view_1068->obj_1658.M_5603C0(a2);
        view_1068->obj_1658.Track_569DD0(a1, a2);
    }
}

// 0x5A1D30 — AI notification a3 about object a1: unless a3 is one of the
// always-forwarded codes, the object must exist and be active. Then one switch
// (VC6 lowers it to the original's compare tree + 0x202..0x20D table): shared
// V_40 forward, 0x1F9 disband, 0x202 spot/detask (inner switch on a4), 0x207
// scatter, 0x209/0x20A adds, 0x20D the +0x1658 setup. Cases in body order.
MATCH_FUNC(0x5A1D30)
void C_vt62B5A0::M_5A1D30(int a1, int a2, int a3, int a4, int a5, int a6)
{
    TB5Obj* o = ((TB5World*)world_8c)->Get_5EA420(a1);
    if (!(a3 == 0x20a || a3 == 0x72 || a3 == 0x73 || a3 == 0x74 || a3 == 0x75 ||
          a3 == 0x6d || a3 == 0x6e || a3 == 0x6c || a3 == 0x88 || a3 == 0x68 ||
          a3 == 0x20d)) {
        if (!o || !o->Act_52BDA0())
            return;
    }
    switch (a3) {
    case 0x1f9: {
        if (a4 != 0x25d)
            return;
        S5A1D30Res* r = (S5A1D30Res*)((TB5View40E4*)((char*)view_1068 + 0x40E4))->FindGroup_5800B0(a1);
        if (!r || r->f48 != 0x69)
            return;
        ((TB5View40E4*)((char*)view_1068 + 0x40E4))->Disband_57FCD0(r->f40);
        return;
    }
    case 0x68:
    case 0x6c:
    case 0x6d:
    case 0x6e:
    case 0x72:
    case 0x73:
    case 0x74:
    case 0x75:
    case 0x88:
    case 0x201:
        ((TB5View40E4*)((char*)view_1068 + 0x40E4))->V_40(a1, a2, a3, a4, a5, a6);
        return;
    case 0x202:
        switch (a4) {
        case 0x25d:
        case 0x26f:
            if (view_1068->obj_1658.Spot_55E710(a1, o->x_38, o->y_3c, &a5, &a4) == 1)
                ((TB5View40E4*)((char*)view_1068 + 0x40E4))->Mark_57D3D0(a1, a5, a4);
            else
                ((TB5View40E4*)((char*)view_1068 + 0x40E4))->Detask_579600(a1);
        }
        return;
    case 0x209: {
        TB5Obj* r = ((TB5World*)world_8c)->Get_5EA420(a4);
        if (!r)
            return;
        int id = *(int*)(*(char**)((char*)r + 0xc) + 0x9c);
        ((TB5View1348*)((char*)view_1068 + 0x1348))->Add_40CD50(id, 0, 0xa);
        return;
    }
    case 0x20a:
        view_1068->Add_56BDF0(a1, a4, a5);
        return;
    case 0x20d:
        view_1068->obj_1658.M_5603C0(a4);
        return;
    case 0x207:
        ((TB5View40E4*)((char*)view_1068 + 0x40E4))->ScatterFrom_583E60(a1);
        return;
    default:
        return;
    }
}

// 0x5A1FC0 — debug dump of the player to FILE f (fprintf 0x5FD58E): id, civ /
// AI names (detail 1), score points, population, kills, resources and the
// AI tactical civilian/soldier counts.
extern "C" int __cdecl sub_5FD58E(void* f, const char* fmt, ...);
typedef int (__cdecl* Fn5A1FC0P2)(void* f, const char* fmt);
typedef int (__cdecl* Fn5A1FC0P3)(void* f, const char* fmt, int a);
typedef int (__cdecl* Fn5A1FC0P3s)(void* f, const char* fmt, char* a);
typedef int (__cdecl* Fn5A1FC0P7)(void* f, const char* fmt, int a, int b, int c, int d, int e);

MATCH_FUNC(0x5A1FC0)
void C_vt62B5A0::Dump_5A1FC0(void* f, int detail)
{
    char buf[256];
    if (!f)
        return;
    ((Fn5A1FC0P3)sub_5FD58E)(f, "Player %d:\n", player_id);
    if (detail == 1) {
        g_6645c4->GetString_41C920(b155 + 0x27f6, buf, 0x100);
        if (!view_1068) {
            ((Fn5A1FC0P3s)sub_5FD58E)(f, "  Human Player, %s.\n", buf);
        } else {
            ((Fn5A1FC0P3s)sub_5FD58E)(f, "  Computer Player, %s.\n", buf);
            ((Fn5A1FC0P3s)sub_5FD58E)(f, "  City Plan:       %s.\n", view_1068->name_1030.Get_40C520());
            ((Fn5A1FC0P3s)sub_5FD58E)(f, "  VC File:         %s.\n", view_1068->plan_3818.Get_56F2D0());
        }
    }
    ((Fn5A1FC0P2)sub_5FD58E)(f, "  Points:\n");
    ((Fn5A1FC0P3)sub_5FD58E)(f, "    Combat         %d.\n", ((TB5Obj84*)score_84)->Sum_5D1ED0(0));
    ((Fn5A1FC0P3)sub_5FD58E)(f, "    Economy        %d.\n", ((TB5Obj84*)score_84)->Sum_5D1ED0(1));
    ((Fn5A1FC0P3)sub_5FD58E)(f, "    Religion       %d.\n", ((TB5Obj84*)score_84)->Sum_5D1ED0(2));
    ((Fn5A1FC0P3)sub_5FD58E)(f, "    Science        %d.\n", ((TB5Obj84*)score_84)->Sum_5D1ED0(3));
    ((Fn5A1FC0P3)sub_5FD58E)(f, "    Survival       %d.\n", ((TB5Obj84*)score_84)->Last_5D1F00(0x16));
    ((Fn5A1FC0P3)sub_5FD58E)(f, "    Wonder         %d.\n", ((TB5Obj84*)score_84)->Last_5D1F00(0x17));
    ((Fn5A1FC0P3)sub_5FD58E)(f, "      Total:       %d.\n", ((TB5Obj84*)score_84)->M_4A2060());
    ((Fn5A1FC0P3)sub_5FD58E)(f, "  Population:      %d.\n", (int)attrs[0xb]);
    ((Fn5A1FC0P3)sub_5FD58E)(f, "  Kills:           %d.\n", ((TB5Obj84*)score_84)->Best_5D1F20(0));
    ((Fn5A1FC0P3)sub_5FD58E)(f, "  Kill Ratio:      %d.\n", ((TB5Obj84*)score_84)->Best_5D1F20(2));
    ((Fn5A1FC0P3)sub_5FD58E)(f, "  Razings:         %d.\n", ((TB5Obj84*)score_84)->Best_5D1F20(1));
    ((Fn5A1FC0P3)sub_5FD58E)(f, "  Food:            %d.\n", (int)attrs[0]);
    ((Fn5A1FC0P3)sub_5FD58E)(f, "  Gold:            %d.\n", (int)attrs[3]);
    ((Fn5A1FC0P3)sub_5FD58E)(f, "  Stone:           %d.\n", (int)attrs[2]);
    ((Fn5A1FC0P3)sub_5FD58E)(f, "  Wood:            %d.\n", (int)attrs[1]);
    ((Fn5A1FC0P3)sub_5FD58E)(f, "  Technology:      %d.\n", ((TB5Obj84*)score_84)->Best_5D1F20(0x11));
    ((Fn5A1FC0P3)sub_5FD58E)(f, "  Exploration:     %d.\n", ((TB5Obj84*)score_84)->Best_5D1F20(7));
    if (view_1068) {
        ((Fn5A1FC0P7)sub_5FD58E)(f, "Civilians: Total=%d, Exp(%d/%d), Gat(%d/%d).\n",
            ((TB5View40E4*)((char*)view_1068 + 0x40E4))->Get_579580(), ((TB5View40E4*)((char*)view_1068 + 0x40E4))->Get_579590(), ((TB5View40E4*)((char*)view_1068 + 0x40E4))->Get_5795B0(),
            ((TB5View40E4*)((char*)view_1068 + 0x40E4))->Get_5795A0(), ((TB5View40E4*)((char*)view_1068 + 0x40E4))->Get_5795C0());
        ((Fn5A1FC0P3)sub_5FD58E)(f, "Number Soldiers=%d.\n", ((TB5View40E4*)((char*)view_1068 + 0x40E4))->Get_5795D0());
    }
}

// 0x5A2310 — forward the three command args to the +0x40E4 stat holder entry
// (0x580B30) when the view exists.
MATCH_FUNC(0x5A2310)
void C_vt62B5A0::AddSN_5A2310(int a1, int a2, int a3)
{
    if (view_1068)
        ((TB5View40E4*)((char*)view_1068 + 0x40E4))->AddSN_580B30(a1, a2, a3);
}

// 0x5A2340 — replace the +0x84 object (0x5C3090 ctor).
MATCH_FUNC(0x5A2340)
void C_vt62B5A0::New84_5A2340(int a1, int a2, int a3)
{
    score_84 = (void*)(new TB5Obj84(this, a1, a2, a3));
}

MATCH_FUNC(0x5A23B0)
void C_vt62B5A0::New84_5A23B0()
{
    score_84 = (void*)(new TB5Obj84(this));
}

// 0x5A2410 — set attribute (base 0x4AC250); attr 0x32 / 0xB7 refresh the world.
MATCH_FUNC(0x5A2410)
void C_vt62B5A0::SetAttr_5A2410(short attr, float v)
{
    if (attr == 0x32) {
        ally_all_150 = 1;
        ((TB5World*)world_8c)->UpdateAllies_5EA9D0();
    }
    C_vt622368::SetAttr_4AC250(attr, v);
    if (attr == 0xb7) {
        ((TB5World*)world_8c)->UpdateAllies_5EA9D0();
        g_6645c4->Notify_40(0x8b, player_id, 0, 0, 0);
    }
}

// 0x5A2480 — add to an attribute (base 0x4AC310) with the side effects of
// food/wood/stone/gold (running totals 0xA6..0xA9); notify 0x80 when a
// resource crosses zero.
MATCH_FUNC(0x5A2480)
void C_vt62B5A0::AddAttr_5A2480(short attr, float v, char flag)
{
    if (attr == 3) {
        if (flag)
            attrs[0x31] += v;
        if (flag == 1)
            C_vt622368::AddAttr_4AC310(0xa9, v, 1);
    } else if (attr == 0) {
        if (flag == 1)
            C_vt622368::AddAttr_4AC310(0xa6, v, 1);
    } else if (attr == 1) {
        if (flag == 1)
            C_vt622368::AddAttr_4AC310(0xa7, v, 1);
    } else if (attr == 2) {
        if (flag == 1)
            C_vt622368::AddAttr_4AC310(0xa8, v, 1);
    } else if (attr == 0x32) {
        ally_all_150 = 1;
        ((TB5World*)world_8c)->UpdateAllies_5EA9D0();
    } else if (attr == 0xb7) {
        ((TB5World*)world_8c)->UpdateAllies_5EA9D0();
        g_6645c4->Notify_40(0x8b, player_id, 0, 0, 0);
    }
    float old = attrs[attr];
    C_vt622368::AddAttr_4AC310(attr, v, flag);
    if (attr == 1 || attr == 0 || attr == 2 || attr == 0x38) {
        if ((old >= g_61d990 && attrs[attr] < g_61d990) || (old < g_61d990 && attrs[attr] >= g_61d990))
            g_6645c4->Notify_40(0x80, attr, 0, 0, 0);
    } else if (attr == 3) {
        g_6645c4->Notify_40(0x80, 3, 0, 0, 0);
    }
}

// 0x5A2640: rebuild the +0x248 selection-flag mask from the 40 selected units
// (+0x1A8, +0x24C non-null count); g_75FC54/g_75FC50 count/remember class-0x12 units.
extern int g_75FC50;
extern int g_75FC54;
extern int g_65ca20;              // class flag table size
extern int g_65c930[];            // per-class flag bits


MATCH_FUNC(0x5A2640)
void C_vt62B5A0::Flags_5A2640()
{
    g_75FC54 = 0;
    field_248 = 0;
    if (sel_count_24c == 0)
        return;
    int n = 0;
    for (int i = 0; i < 40; i++) {
        if (n >= sel_count_24c)
            return;
        if (sel_list_1a8[i]) {
            if (((TB5Obj*)ADDR(sel_list_1a8[i]))->owner_0c->player_id == player_id) {
                int cls = ((TB5Obj*)ADDR(sel_list_1a8[i]))->proto_08->class_16;
                if (cls >= 0 && cls < g_65ca20) {
                    if (cls == 0x12) {
                        field_248 |= 0x116;
                        g_75FC54++;
                        g_75FC50 = ((TB5Obj*)ADDR(sel_list_1a8[i]))->id_04;
                        if (((TB5Obj*)ADDR(sel_list_1a8[i]))->f44 >= g_61d990)
                            field_248 |= 0x80;
                    } else {
                        field_248 |= g_65c930[cls];
                        if (cls == 4) {
                            if (((TB5Obj*)ADDR(sel_list_1a8[i]))->f44 > g_61c584) {
                                switch (((TB5Obj*)ADDR(sel_list_1a8[i]))->civ_4c) {
                                case 2: case 3:
                                    field_248 |= 0x2000;
                                    break;
                                case 1:
                                    field_248 |= 0x1000;
                                    break;
                                case 0: case 15: case 16: case 17:
                                    field_248 |= 0x800;
                                    break;
                                }
                            }
                        } else if (((TB5Obj*)ADDR(sel_list_1a8[i]))->proto_08->id_10 == 0xd) {
                            if (((TB5Obj*)ADDR(sel_list_1a8[i]))->f44 > g_61c584)
                                field_248 |= 0x4000;
                        } else if (cls == 0x2b) {
                            field_248 |= 0x8000;
                        }
                    }
                }
                int id = ((TB5Obj*)ADDR(sel_list_1a8[i]))->proto_08->id_10;
                if (id == 0x4f || id == 0xea || id == 0xeb || id == 0xec)
                    field_248 |= 1;
            }
            n++;
        }
    }
}


#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int vk);

struct T5A2800Master {
    char pad_00[4];
    unsigned char type_04;        // +0x04
    char pad_05[0x10 - 5];
    short id_10;                  // +0x10
    char pad_12[0x16 - 0x12];
    short class_16;               // +0x16
    char pad_18[0x2A - 0x18];
    short hp_2A;                  // +0x2A
    char pad_2C[0x30 - 0x2C];
    unsigned char b_30;           // +0x30
};

struct T5A2800Player {
    char pad_00[0x9C];
    int id_9C;                    // +0x9C
};

struct T5A2800Attr {
    char pad_00[0x30];
    float amount_30;              // +0x30
    char pad_34[0x48 - 0x34];
    unsigned char b_48;           // +0x48
};

struct T5A2800Obj {
    char pad_00[8];
    T5A2800Master* master_08;     // +0x08
    T5A2800Player* player_0C;     // +0x0C
    char pad_10[0x30 - 0x10];
    float amount_30;              // +0x30
    char pad_34[0x48 - 0x34];
    unsigned char b_48;           // +0x48
    char pad_49[0x4E - 0x49];
    unsigned char kind_4E;        // +0x4E
    char pad_4F[0xA8 - 0x4F];
    T5A2800Attr* attr_A8;         // +0xA8
    char pad_AC[0xB0 - 0xAC];
    T5A2800Master* master_B0;     // +0xB0
    int owner_B4;                 // +0xB4
    char pad_B8[0x1C4 - 0xB8];
    T5A2800Obj* inner_1C4;        // +0x1C4
};

struct T5A2800Entry {             // 0x2C bytes
    int id_00;
    int s04, s08, s0C, s10, s14, s18, s1C, s20, s24, s28;
};

struct T5A2800Opts {
    char pad_00[0x8E0];
    short w_8E0;                  // +0x8E0
};

struct T5A2800App {
    char pad_00[0x24];
    T5A2800Opts* opts_24;         // +0x24
    char pad_28[0x1DC - 0x28];
    int mode_1DC;                 // +0x1DC
    char pad_1E0[0x11C0 - 0x1E0];
    T5A2800Entry* alt_11C0;       // +0x11C0
    int altCount_11C4;            // +0x11C4
    T5A2800Entry* list_11C8;      // +0x11C8
    int listCount_11CC;           // +0x11CC
    char pad_11D0[0x1C90 - 0x11D0];
    int f_1C90;                   // +0x1C90
};

extern T5A2800App* g_app5A2800_6645C4;
extern int g_75FC50;
extern int g_75FC54;

inline T5A2800Entry* FindEntry5A2800(T5A2800Entry* arr, int cnt, int id)
{
    if (id >= 0 && id < cnt && arr[id].id_00 == id)
        return &arr[id];
    for (int i = 0; i < cnt; i++)
        if (arr[i].id_00 == id)
            return &arr[i];
    return 0;
}

class T5A2800World {
public:
    char pad_00[0x48];
    short count_48;               // +0x48
    T5A2800Obj* Find_5EA420(int id);
};

struct T5A2800Res {
    char pad_00[0x6C];
    float f_6C;                   // +0x6C
    float f_70;                   // +0x70
};

class T5A2800Self {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9C();
    virtual void VA0(); virtual void VA4(); virtual void VA8();
    virtual void Vac_AC();        // slot +0xAC

    char pad_04[0x8C - 4];
    T5A2800World* world_8C;       // +0x8C
    char pad_90[0x9C - 0x90];
    int player_9C;                // +0x9C
    char pad_A0[0xA8 - 0xA0];
    T5A2800Res* res_A8;           // +0xA8
    char pad_AC[0xD8 - 0xAC];
    int stance_D8[0x5C];          // +0xD8
    int flags_248;                // +0x248
    int alt_24C;                  // +0x24C
};

#endif

// Hover help for the object under the cursor: writes cursor id / help string id.
// Catalog size 703 is wrong: the body runs to 0x5A3308 (+ jump tables); the
// catalog "start" 0x5A2ABF is a chunk of this function. size_overrides.json
// now says 2824, so the whole body is compared (ours is 3056 bytes, about 230 too long).
// WIP: control flow and layout match; remaining diffs are register/slot choice
// (owner gets edi instead of a stack slot, this/base slots 0x14/0x18 swapped),
// case 0's shared "*help=h; *cursor=3" tail is not cross-jumped, and the
// class-0x14 hp check threads one jump further than the original.
// WIP: 106 instructions differ (was 166; permute: swapped independent field assignments, pre/post ++i, inlined c/fl reads, comm swaps bit &, if->ternary civ, swapped cursor/help stores, paren remove pass cond; cleaned tmp1, ternary parens, blank lines). Left: register/scheduling differences.
// logic-check 2026-12-16: imms 0/1 = codegen: +0x7090609 is our switch table data disassembled past the body end
// WIP: 104 instructions differ (was 106; permute: moved owner=obj->owner_B4 after cls/id assignments kept for gain; restored neutral paren around flags & 0x100). Left: register/scheduling differences.
// 2026-12-17 big-WIP wave: 104 -> 85 (the count is mostly our jump table
// disassembled past the end; one real diff left). The 0xC7 civ branch is two
// full arms `{ *cursor = 3; *help = base + K; }`: VC6 head-merges their common
// first instructions (base load, cursor store) above the branch like the
// original; case 5 stores cursor before help. Left: the loop back edge reloads
// cls (ebp) before this (edi), the original this first; `this` macro instead of
// the self local and three loop-tail spellings: no change.
// blk-near 2026-12-17: 18 tries, best blk 2 (baseline), no drop; guided_search no improvement.
// Left: loop back edge reloads cls (ebp) before this (edi); orig this first. Tried loop tail/condition forms,
// for/while/do/goto, declaration/assignment order, self alias; only swaps touching loop header/assignments worsened (4-402).
// W13: move self decl after mode/base, swap loop-local arr/cnt decls, guided baseline --force all blk 2; drop.
WIP_FUNC(0x5A2800)
int C_vt62B5A0::GetHelp_5A2800(int a1, int a2, int a3, int a4, int a5, int* cursor, int* help)
{
#ifndef MATCHED_NATIVE
    T5A2800Self* self = (T5A2800Self*)this;
    int mode = g_app5A2800_6645C4->mode_1DC;
    int base = 0;
    if (g_app5A2800_6645C4->opts_24->w_8E0 != 1)
        base = 200;

    switch (mode) {
    case 105:
        *cursor = 15;
        *help = base + 0xE83;
        return 1;
    case 111:
        *cursor = 18;
        *help = base + 0xE88;
        return 1;
    case 136:
        *cursor = 10;
        *help = base + 0xE85;
        return 1;
    case 107:
        *cursor = 9;
        *help = base + 0xE86;
        return 1;
    case 106:
        *cursor = 11;
        *help = base + 0xE87;
        return 1;
    case 109:
        *cursor = 18;
        *help = base + 0xE89;
        return 1;
    case 113:
        *cursor = 14;
        *help = 0;
        return 1;
    case 100:
        *cursor = 8;
        *help = 0;
        return 1;
    case 7:
    case 104:
        *cursor = 7;
        *help = 0;
        return 1;
    default:
        break;
    }

    *cursor = 0;
    *help = 0;
    if (a1 == 0)
        return 0;
    T5A2800Obj* obj = self->world_8C->Find_5EA420(a2);
    *cursor = 0;
    *help = 0;
    if (obj == 0)
        return 0;
    if (obj->master_08->type_04 == 0x50 && obj->inner_1C4 != 0)
        obj = obj->inner_1C4;

    int owner;
    int cls;
    int id;
    int maxHp;
    float amount;
    unsigned char civ;
    unsigned char extra;
    if (obj->kind_4E == 0x19) {
        T5A2800Attr* at = obj->attr_A8;
        if (at == 0)
            return 0;
        T5A2800Master* m = obj->master_B0;
        if (m == 0)
            return 0;
        cls = m->class_16;
        id = m->id_10;
        owner = obj->owner_B4;
        maxHp = m->hp_2A;
        civ = at->b_48;
        extra = m->b_30;
        amount = at->amount_30;
    } else {
        T5A2800Master* m = obj->master_08;
        owner = obj->player_0C->id_9C;
        maxHp = m->hp_2A;
        cls = m->class_16;
        id = m->id_10;
        civ = obj->b_48;
        extra = m->b_30;
        amount = obj->amount_30;
    }
    if (owner < 0 || owner >= self->world_8C->count_48)
        return 0;
    self->Vac_AC();

    int useAlt;
    int bonus;
    int f;
    int kind;
    int str;
    for (;;) {
        if (id == 0x9E || id == 0xA3)
            bonus = 50;
        else
            bonus = 0;
        T5A2800Entry* arr;
        int cnt;
        if (self->alt_24C != 0 && self->flags_248 != 0) {
            useAlt = 1;
            arr = g_app5A2800_6645C4->alt_11C0;
            cnt = g_app5A2800_6645C4->altCount_11C4;
        } else {
            useAlt = 0;
            arr = g_app5A2800_6645C4->list_11C8;
            cnt = g_app5A2800_6645C4->listCount_11CC;
        }
        T5A2800Entry* e = 0;
        if (cls >= 0 && cls < cnt && arr[cls].id_00 == cls)
            e = &arr[cls];
        if (e == 0) {
            for (int i = 0; i < cnt; ++i) {
                if (arr[i].id_00 == cls) {
                    e = &arr[i];
                    break;
                }
            }
        }
        if (e == 0)
            return 0;

        switch (self->stance_D8[owner]) {
        case 0: kind = e->s0C; str = e->s10; break;
        case 1: kind = e->s04; str = e->s08; break;
        case 2: kind = e->s14; str = e->s18; break;
        case 3: kind = e->s1C; str = e->s20; break;
        case 4: kind = e->s24; str = e->s28; break;
        default: kind = -1; str = -1; break;
        }

        if (obj != 0) {
            int fl = self->flags_248;
            if (fl & 0x20) {
                T5A2800Master* m = obj->master_08;
                if ((float)m->hp_2A > obj->amount_30) {
                    if (m->class_16 == 2) {
                        *cursor = 3;
                        *help = base + 0xE95;
                        return 1;
                    }
                    if (m->class_16 == 0x14 && !(fl & 2)) {
                        *cursor = 3;
                        *help = base + 0xE95;
                        return 1;
                    }
                    if (m->class_16 == 0x15 || m->class_16 == 0x16 || m->class_16 == 0xD || m->class_16 == 0x33 || 0x36 == m->class_16 || m->class_16 == 0x37) {
                        *cursor = 3;
                        *help = base + 0xE95;
                        return 1;
                    }
                }
            }
        }
        if (kind == -1)
            return 0;

    again:
        switch (kind) {
        case 0:
            if (owner == self->player_9C) {
                int fl = self->flags_248;
                if (fl != 0) {
                    if (id == 0x165) {
                        if ((fl & 0x40) && (fl & 1)) {
                            *help = base + 0xE92;
                            *cursor = 3;
                            break;
                        }
                    } else if (id == 0x116) {
                        if ((fl & 0x40) && !(fl & 1)) {
                            *help = base + 0xE93;
                            *cursor = 3;
                            break;
                        }
                    }
                }
                if (id == 0x165) {
                    *help = 0xEF6;
                    *cursor = 0;
                } else if (id == 0x116) {
                    *help = 0xEF7;
                    *cursor = 0;
                } else {
                    *cursor = 0;
                    *help = str + bonus;
                    if (id == 0xC7)
                        *help = str + bonus + 1;
                }
            } else {
                *cursor = 0;
                *help = str + bonus;
            }
            break;
        case 1:
        case 8:
            if ((self->flags_248 & 1) && civ <= 2) {
                *cursor = 4;
                *help = str + bonus;
                break;
            }
            if (kind == 8) {
                bonus = 50;
                kind = 7;
                goto again;
            }
            break;
        case 2:
            if (self->flags_248 & 2) {
                *cursor = 16;
                *help = str + bonus;
            }
            break;
        case 3:
            if (self->flags_248 & 4) {
                *cursor = 5;
                *help = str + bonus;
            }
            break;
        case 4:
            if (self->flags_248 & 0x10) {
                if (g_75FC54 == 1 && a2 == g_75FC50)
                    break;
                int n = (int)amount;
                if (n > 0 && n < maxHp) {
                    *cursor = 5;
                    *help = str + bonus;
                }
            }
            break;
        case 5:
            if (0x20 & self->flags_248) {
                if (civ == 0)
                    bonus = 50;
                int n = (int)amount;
                if (n > 0 && n < maxHp) {
                    *cursor = 3;
                    *help = str + bonus;
                }
            }
            break;
        case 6:
        case 9:
            if (self->flags_248 & 0x40) {
                if (self->flags_248 & 1) {
                    if (id == 0x32) {
                        if (civ == 0) {
                            *cursor = 3;
                            *help = base + 0xEAB;
                            break;
                        }
                    } else if (id == 0xC7) {
                        break;
                    }
                    if (cls == 5 || cls == 0x1F)
                        break;
                    *cursor = 3;
                    *help = str + bonus;
                } else {
                    if (id == 0xC7) {
                        if (civ == 0) {
                            *cursor = 3;
                            *help = base + 0xE8C;
                        } else {
                            *cursor = 3;
                            *help = base + 0xE90;
                        }
                        break;
                    }
                    if (cls == 5 || cls == 0x1F || cls == 0x21) {
                        *cursor = 3;
                        *help = str + bonus;
                    }
                }
                break;
            }
            if (kind == 9) {
                bonus = 50;
                kind = 1;
                goto again;
            }
            break;
        case 7:
            if (self->flags_248 & 0x80) {
                if ((cls == 0x12 || cls == 0x2B) && self->res_A8->f_6C == 0.0f)
                    break;
                if (cls == 3) {
                    if (self->res_A8->f_70 == 0.0f)
                        break;
                    if (id == 0x6D || id == 0x114)
                        break;
                }
                *cursor = 5;
                *help = str + bonus;
            }
            break;
        case 10:
            if ((self->flags_248 & 0x100) && civ == 2) {
                *cursor = 14;
                *help = str + bonus;
            }
            break;
        case 11: {
            f = g_app5A2800_6645C4->f_1C90;
            for (int pass = 1; pass < 3; pass++) {
                if (pass == 1 && f == 0 || (pass == 2 && f != 0)) {
                    if (civ == 2) {
                        if (((self->flags_248 & 0x800) && (id == 0x6D || id == 0x44)) ||
                            ((self->flags_248 & 0x1000) && (id == 0x6D || id == 0x232)) ||
                            ((self->flags_248 & 0x2000) && (id == 0x6D || id == 0x248)) ||
                            ((self->flags_248 & 0x4000) && id == 0x2D)) {
                            *cursor = 3;
                            *help = base + 0xE8B;
                            return 1;
                        }
                        if ((0x8000 & self->flags_248) && id == 0x68) {
                            *cursor = 3;
                            *help = base + 0xE94;
                            return 1;
                        }
                    }
                    if (self->flags_248 & 0x20) {
                        if (civ == 0 && id != 0xC7) {
                            *cursor = 3;
                            *help = base + 0xEAB;
                            return 1;
                        }
                        int n = (int)amount;
                        if (n > 0 && n < maxHp) {
                            *cursor = 3;
                            *help = base + 0xE79;
                            return 1;
                        }
                    }
                }
                if ((pass == 2 && f == 0) || (pass == 1 && f != 0)) {
                    if (civ == 2) {
                        if (id == 0x6D || cls == 0x34) {
                            if (extra > 0 && (self->flags_248 & 0x100))
                                goto garrison;
                        } else if (extra > 0 && id == 0x52 && (self->flags_248 & 0x500)) {
                            goto garrison;
                        }
                    }
                }
            }
            break;
        }
        default:
            *cursor = 0;
            *help = 0;
            break;
        }

        if (useAlt != 1 || *cursor != 0 || *help != 0)
            return 1;
        self->flags_248 = 0;
    }

garrison:
    if (f != 0) {
        *cursor = 14;
        *help = base + 0xE96;
        return 1;
    }
    if (GetKeyState(0x12) < 0)
        *cursor = 14;
    *help = str + bonus;
    return 1;
#else
    return 0;
#endif
}

// 0x5A3480 / 0x5A3500 — wrap base 0x4ACFC0 / 0x4AD150 with 0x537610 before
// and 0x537690 after on every object of type 0x46/0x50 in the +0x78 list.
// 0x5A3400 / 0x5A3480 / 0x5A3500 — wrap base 0x4ACE30 / 0x4ACFC0 / 0x4AD150 with
// 0x537610 before and 0x537690 after on every object of type 0x46/0x50 in the
// +0x78 list.
MATCH_FUNC(0x5A3400)
void C_vt62B5A0::M_5A3400(int a1, int a2, int a3, int a4)
{
    int n = ((TB5ObjList*)list_78)->count_08;
    TB5Obj** items = ((TB5ObjList*)list_78)->items_04;
    int i;
    for (i = 0; i < n; i++)
        if (items[i]->proto_08->type_04 == 0x46 || items[i]->proto_08->type_04 == 0x50)
            items[i]->M_537610();
    C_vt622368::Notify_4ACE30(a1, a2, a3, a4);
    for (i = 0; i < n; i++)
        if (items[i]->proto_08->type_04 == 0x46 || items[i]->proto_08->type_04 == 0x50)
            items[i]->M_537690();
}

MATCH_FUNC(0x5A3480)
void C_vt62B5A0::M_5A3480(int a1, int a2, int a3, int a4)
{
    int n = ((TB5ObjList*)list_78)->count_08;
    TB5Obj** items = ((TB5ObjList*)list_78)->items_04;
    int i;
    for (i = 0; i < n; i++)
        if (items[i]->proto_08->type_04 == 0x46 || items[i]->proto_08->type_04 == 0x50)
            items[i]->M_537610();
    C_vt622368::Notify_4ACFC0(a1, a2, a3, a4);
    for (i = 0; i < n; i++)
        if (items[i]->proto_08->type_04 == 0x46 || items[i]->proto_08->type_04 == 0x50)
            items[i]->M_537690();
}

MATCH_FUNC(0x5A3500)
void C_vt62B5A0::M_5A3500(int a1, int a2, int a3, int a4)
{
    int n = ((TB5ObjList*)list_78)->count_08;
    TB5Obj** items = ((TB5ObjList*)list_78)->items_04;
    int i;
    for (i = 0; i < n; i++)
        if (items[i]->proto_08->type_04 == 0x46 || items[i]->proto_08->type_04 == 0x50)
            items[i]->M_537610();
    C_vt622368::Notify_4AD150(a1, a2, a3, a4);
    for (i = 0; i < n; i++)
        if (items[i]->proto_08->type_04 == 0x46 || items[i]->proto_08->type_04 == 0x50)
            items[i]->M_537690();
}

// 0x5A3580 — wrap base 0x4AD2E0 with 0x537610 before and 0x537690 after.
MATCH_FUNC(0x5A3580)
void C_vt62B5A0::M_5A3580(int a1, int a2)
{
    int n = ((TB5ObjList*)list_78)->count_08;
    TB5Obj** items = ((TB5ObjList*)list_78)->items_04;
    int i;
    for (i = 0; i < n; i++)
        if (items[i]->proto_08->type_04 == 0x46 || items[i]->proto_08->type_04 == 0x50)
            items[i]->M_537610();
    C_vt622368::M_4AD2E0(a1, a2);
    for (i = 0; i < n; i++)
        if (items[i]->proto_08->type_04 == 0x46 || items[i]->proto_08->type_04 == 0x50)
            items[i]->M_537690();
}

// 0x5A19A0 — when the +0x1068 view exists, tail-forward to the object embedded
// at view+0x3818 (0x56F3B0).
class T5A19A0View {
public:
    int Load_56F3B0();
};
MATCH_FUNC(0x5A19A0)
int C_vt62B5A0::M_5A19A0()
{
#ifndef MATCHED_NATIVE
    if (view_1068 == 0)
        return 0;
    return ((T5A19A0View*)((char*)view_1068 + 0x3818))->Load_56F3B0();
#else
    return 0;
#endif
}

// 0x5A19C0 — player notification (vtable): codes 0x201/0x212 raise or
// refresh an "under attack" alert node (+0x105C list, merged within 10
// tiles of an existing node from the same attacker), 0x206/0x207/0x20C post
// game notifications; then forward to the view slot +0x18C, with the RNG
// state preserved around it.
class T5A19C0Act { public: int Target_412C00(); };
class T5A19C0Vt {
public:
#define V5A(n) virtual void V5A_##n();
    V5A(00) V5A(01) V5A(02) V5A(03) V5A(04) V5A(05) V5A(06) V5A(07) V5A(08) V5A(09)
    V5A(10) V5A(11) V5A(12) V5A(13) V5A(14) V5A(15) V5A(16) V5A(17) V5A(18) V5A(19)
    V5A(20) V5A(21) V5A(22) V5A(23) V5A(24) V5A(25) V5A(26) V5A(27) V5A(28) V5A(29)
    V5A(30) V5A(31) V5A(32) V5A(33) V5A(34) V5A(35) V5A(36) V5A(37) V5A(38) V5A(39)
    V5A(40) V5A(41) V5A(42) V5A(43) V5A(44) V5A(45) V5A(46) V5A(47) V5A(48) V5A(49)
    V5A(50) V5A(51) V5A(52) V5A(53) V5A(54) V5A(55) V5A(56) V5A(57) V5A(58) V5A(59)
    V5A(60) V5A(61) V5A(62) V5A(63) V5A(64) V5A(65) V5A(66) V5A(67) V5A(68) V5A(69)
    V5A(70) V5A(71) V5A(72) V5A(73) V5A(74) V5A(75) V5A(76) V5A(77) V5A(78) V5A(79)
    V5A(80) V5A(81) V5A(82) V5A(83) V5A(84) V5A(85) V5A(86) V5A(87) V5A(88) V5A(89)
    V5A(90) V5A(91) V5A(92) V5A(93) V5A(94) V5A(95) V5A(96) V5A(97) V5A(98)
#undef V5A
    virtual void Notify_18C(int a1, int a2, int code, int a4, int a5, int a6);
};
extern unsigned char g_664544;
extern void* __cdecl new_5F8F60(int size);
MATCH_FUNC(0x5A19C0)
void C_vt62B5A0::Notify_5A19C0(int a1, int a2, int code, int a4, int a5, int a6)
{
    switch (code) {
    case 0x201:
    case 0x212:
        if (player_id == ((TB5World*)world_8c)->curPlayer_94 && !g_664544) {
            TB5Obj* target = ((TB5World*)world_8c)->Get_5EA420(a1);
            TB5Obj* attacker = ((TB5World*)world_8c)->Get_5EA420(a4);
            if (target && attacker && attacker->Act_52BDA0()
                && ((T5A19C0Act*)attacker->Act_52BDA0())->Target_412C00() == a1
                && attacker->proto_08->class_16 != 0x12 && attacker->proto_08->id_10 != 0x30) {
                unsigned char kind;
                if (attacker->proto_08->class_16 != 0xa) {
                    switch (target->proto_08->class_16) {
                    case 3: case 4: case 21: case 27: case 52:
                        kind = 1;
                        break;
                    default:
                        kind = 2;
                        break;
                    }
                } else
                    kind = 8;
                float x = target->x_38;
                float y = target->y_3c;
                TB5Alert* n;
                for (n = alerts_105c; n; n = n->next_18) {
                    float dx = x - n->x_0c;
                    float dy = y - n->y_10;
                    if (dx < 0.0f)
                        dx = -dx;
                    if (dy < 0.0f)
                        dy = -dy;
                    if (dx < 10.0f && dy < 10.0f && n->player_08 == attacker->owner_0c->player_id) {
                        if ((kind & 1) && (n->flags_14 & 2)) {
                            n->flags_14 = 5;
                            n->count_04 = 0xf;
                            n->x_0c = x;
                            n->y_10 = y;
                            n->player_08 = attacker->owner_0c->player_id;
                            n->id_00 = target->id_04;
                        } else {
                            n->count_04 = 0xf;
                        }
                        break;
                    }
                }
                if (!n) {
                    TB5Alert* p = (TB5Alert*)new_5F8F60(0x1c);
                    p->flags_14 = kind + 4;
                    p->count_04 = 0xf;
                    p->x_0c = x;
                    p->y_10 = y;
                    p->player_08 = attacker->owner_0c->player_id;
                    p->id_00 = target->id_04;
                    p->next_18 = alerts_105c;
                    alerts_105c = p;
                }
            }
        }
        break;
    case 0x20c:
        if (a4 == 0x267)
            g_6645c4->Notify_40(3, player_id, 0, 0, 0);
        break;
    case 0x207:
        g_6645c4->Notify_40(1, player_id, 0, 0, 0);
        break;
    case 0x206:
        g_6645c4->Notify_40(2, player_id, 0, 0, 0);
        break;
    }
    int seed = rand_5FCA45();
    if (view_1068)
        ((T5A19C0Vt*)this)->Notify_18C(a1, a2, code, a4, a5, a6);
    srand_5FCA3B(seed);
}

// 0x5A3600 — add the cost of a tech (tech != 0, via 0x59088F) or of a master
// object (its three +0x16C cost entries) to the four resource counters.
MATCH_FUNC(0x5A3600)
void C_vt62B5A0::Costs_5A3600(short id, int tech, short* c0, short* c1, short* c2, short* c3)
{
    if (tech) {
        if (tech_102c && id >= 0 && id < tech_102c->count_04) {
            short amt[3];
            short kind[3];
            tech_102c->Costs_59088F(id, &kind[0], &amt[0], &kind[1], &amt[1], &kind[2], &amt[2]);
            for (int i = 0; i < 3; i++) {
                switch (kind[i]) {
                case 0: *c0 += amt[i]; break;
                case 1: *c1 += amt[i]; break;
                case 2: *c2 += amt[i]; break;
                case 3: *c3 += amt[i]; break;
                }
            }
        }
    } else {
        if (id >= 0 && id < obj_count) {
            TB5Proto* p = ((TB5Proto**)masters_74)[id];
            if (p && (p->type_04 == 0x46 || p->type_04 == 0x50)) {
                for (int i = 0; i < 3; i++) {
                    switch (p->cost_16c[i].kind) {
                    case 0: *c0 += p->cost_16c[i].amount; break;
                    case 1: *c1 += p->cost_16c[i].amount; break;
                    case 2: *c2 += p->cost_16c[i].amount; break;
                    case 3: *c3 += p->cost_16c[i].amount; break;
                    }
                }
            }
        }
    }
}

MATCH_FUNC(0x5A3760)
void C_vt62B5A0::Add_5A3760(int index, float value)
{
    unsigned idx = index & 0xff;
    float* p = (float*)((char*)this + 0x40 + idx * 4);
    float t = value;
    t += *p;
    *p = t;
}

// 0x5A3780 — accumulate that cost into the float totals at +0x40..+0x4C.
MATCH_FUNC(0x5A3780)
void C_vt62B5A0::AddCosts_5A3780(short id, int tech)
{
    short c0 = 0;
    short c1 = 0;
    short c2 = 0;
    short c3 = 0;
    Costs_5A3600(id, tech, &c0, &c1, &c2, &c3);
    field_40[0] += c0;
    field_40[1] += c1;
    field_40[2] += c2;
    field_40[3] += c3;
}

MATCH_FUNC(0x5A3810)
void C_vt62B5A0::Sub_5A3810(int index, float value)
{
    unsigned idx = index & 0xff;
    float* p = (float*)((char*)this + 0x40 + idx * 4);
    *p -= value;
}

// 0x5A3830 — subtract that cost from the float totals at +0x40..+0x4C.
MATCH_FUNC(0x5A3830)
void C_vt62B5A0::SubCosts_5A3830(int id, int tech)
{
    int c0 = 0;
    int c1 = 0;
    int c2 = 0;
    int c3 = 0;
    Costs_5A3600(id, tech, (short*)&c0, (short*)&c1, (short*)&c2, (short*)&c3);
    field_40[0] -= (float)(short)c0;
    field_40[1] -= (float)(short)c1;
    field_40[2] -= (float)(short)c2;
    field_40[3] -= (float)(short)c3;
}

// 0x5A38C0 — town bell around object id (type 0x6D): every type 0x6D /
// class 0x34 / type 0x52 building within 25 tiles opens for garrison (sound,
// +0x184 = 1), then the class-4 units there are sent, in rings of growing
// radius (5..625 squared tiles), into the nearest building with room left.
MATCH_FUNC(0x5A38C0)
void C_vt62B5A0::TownBell_5A38C0(int id)
{
    TB5Obj* o = ((TB5World*)world_8c)->Get_5EA420(id);
    if (!o || o->proto_08->id_10 != 0x6d)
        return;
    int x = (int)o->x_38;
    int x0 = x - 25;
    int y = (int)o->y_3c;
    int y0 = y - 25;
    int x1 = x + 25;
    int y1 = y + 25;
    char used[1000];
    TB5Obj* units[999];
    int cap[999];
    TB5Obj* bld[999];
    int dist[999];
    int target[999];
    int nu = ((TB5ObjList*)list_78)->Find_49AC80(-1, 4, 2, x0, y0, x1, y1, -1, units);
    int nb = ((TB5ObjList*)list_78)->Find_49AC80(0x6d, -1, 2, x0, y0, x1, y1, -1, bld);
    nb += ((TB5ObjList*)list_78)->Find_49AC80(-1, 0x34, 2, x0, y0, x1, y1, -1, &bld[nb]);
    nb += ((TB5ObjList*)list_78)->Find_49AC80(0x52, -1, 2, x0, y0, x1, y1, -1, &bld[nb]);
    int i;
    for (i = 0; i < nb; i++) {
        int k = (int)bld[i]->kids_24;
        if (k)
            k = bld[i]->kids_24->count_04;
        cap[i] = bld[i]->proto_08->cap_30 - k;
        int a;
        int b;
        bld[i]->M_52C240(&a, &b);
        if (b > -3000)
            g_6645c4->PlaySound_4222C0(0x27, a, b);
        bld[i]->b_184 = 1;
    }
    for (i = 0; i < nu; i++) {
        used[i] = 0;
        dist[i] = 999999;
        target[i] = -1;
    }
    int r = 5;
    while (1) {
        if (r > 0x271)
            return;
        char done = 1;
        for (i = 0; i < nu; i++) {
            if (used[i] || units[i]->parent_20)
                continue;
            int t = target[i];
            int d = dist[i];
            done = 0;
            if (t < 0 || cap[t] <= 0) {
                t = -1;
                d = 999999;
                int ux = (int)units[i]->x_38;
                int uy = (int)units[i]->y_3c;
                for (int j = 0; j < nb; j++) {
                    if (cap[j] > 0) {
                        int dx = (int)bld[j]->x_38 - ux;
                        int dy = (int)bld[j]->y_3c - uy;
                        int dd = dy * dy + dx * dx;
                        if (dd < d) {
                            d = dd;
                            t = j;
                        }
                    }
                }
            }
            if (t >= 0 && d <= r) {
                units[i]->Alert_538150(1);
                units[i]->Garrison_308(bld[t], bld[t]->x_38, bld[t]->y_3c, 0, 1, 3);
                cap[t]--;
                used[i] = 1;
            } else if (d > 0x271) {
                used[i] = 1;
            } else {
                dist[i] = d;
                target[i] = t;
            }
        }
        r += 5;
        if (done)
            break;
    }
}

// 0x5A3C10 — town bell all-clear around object id (type 0x6D): every type
// 0x6D / class 0x34 / type 0x52 object within 25 tiles releases its
// garrison (0x52C240 + sound, contained type-0x46 objects flagged +0x184 go
// back out via 0x530460), then the idle units there resume (0x538200).
MATCH_FUNC(0x5A3C10)
void C_vt62B5A0::AllClear_5A3C10(int id)
{
    TB5Obj* o = ((TB5World*)world_8c)->Get_5EA420(id);
    if (!o || o->proto_08->id_10 != 0x6d)
        return;
    int x = (int)o->x_38;
    int x0 = x - 25;
    int y = (int)o->y_3c;
    int y0 = y - 25;
    int x1 = x + 25;
    int y1 = y + 25;
    TB5Obj* found[999];
    TB5Obj* units[999];
    int n = ((TB5ObjList*)list_78)->Find_49AC80(0x6d, -1, 2, x0, y0, x1, y1, -1, found);
    n += ((TB5ObjList*)list_78)->Find_49AC80(-1, 0x34, 2, x0, y0, x1, y1, -1, &found[n]);
    n += ((TB5ObjList*)list_78)->Find_49AC80(0x52, -1, 2, x0, y0, x1, y1, -1, &found[n]);
    if (n == 0)
        return;
    for (int i = 0; i < n; i++) {
        int a;
        int b;
        found[i]->M_52C240(&a, &b);
        if (b > -3000)
            g_6645c4->PlaySound_4222C0(0x28, a, b);
        found[i]->b_184 = 0;
        if (found[i]->kids_24) {
            for (int j = found[i]->kids_24->count_04 - 1; j >= 0; j--) {
                if (found[i]->kids_24->items_00[j]->proto_08->type_04 == 0x46) {
                    TB5Obj* c = found[i]->kids_24->items_00[j];
                    if (c && c->b_184) {
                        if (!found[i]->M_530460(c, c->f_18c, c->f_190))
                            break;
                        c->b_184 = 1;
                    }
                }
            }
        }
    }
    int m = ((TB5ObjList*)list_78)->Find_49AC80(-1, 4, 2, x0, y0, x1, y1, -1, units);
    for (int k = 0; k < m; k++)
        if (!units[k]->parent_20)
            units[k]->Resume_538200();
}

// 0x5A3E00 — every selected object of type 0x50 gets world command 0x58EA20.
MATCH_FUNC(0x5A3E00)
void C_vt62B5A0::M_5A3E00()
{
#ifndef MATCHED_NATIVE
    TB5Obj** objs;
    short n;
    if (((T59EF90Vt*)this)->Select_A8(&objs, (int*)&n, -1, -1, -1, -1, 0, 0)) {
        for (int i = 0; i < n; i++) {
            TB5Obj* o = objs[i];
            if (o->proto_08->type_04 == 0x50)
                ((TB5World*)world_8c)->f_68->Send128_58EA20(o);
        }
    }
#endif
}

// 0x5A3E70 — type-0x50 object o: for each contained type-0x46 class-4 object
// (last first), 0x530460 with its +0x18C/+0x190; stop on failure, else mark
// +0x184 and resume it (0x538200).
// WIP: the class test reloads the proto as `mov ecx,eax; cmp [ecx+0x16]` and
// the two pushed fields swap registers (edx/eax vs eax/ecx); tried a proto
// local, an inline accessor, nested ifs, permute.py.
// W7-8: CSE of c->proto_08 (no p local), an inline Class() accessor on a
// TU-local proto view, named f_18c/f_190 locals in both orders: no change.
// W8-5: ralog: the proto load is a global eax temp; the original adds a local
// copy (rr pick ecx). No change from p used twice, p at function scope, an
// int-typed reload, one && condition. Park candidate.
// close-0: same copy pattern as 0x48C240 and 0x50A060; (pp = c->proto_08)->,
// inline Cls(c)/Cls(proto), a reference, char* offset, ternary: all 6.
WIP_FUNC(0x5A3E70)
void C_vt62B5A0::Unload_5A3E70(TB5Obj* o)
{
    if (o && o->proto_08->type_04 == 0x50 && o->kids_24) {
        for (int i = o->kids_24->count_04 - 1; i >= 0; i--) {
            TB5Obj* c = o->kids_24->items_00[i];
            if (c->proto_08->type_04 == 0x46 && c && c->proto_08->class_16 == 4) {
                if (!o->M_530460(c, c->f_18c, c->f_190))
                    return;
                c->b_184 = 1;
                c->Resume_538200();
            }
        }
    }
}

// 0x5A3EE0 — every selected object of type id 0x6D gets world command
// 0x58E9D0 with !+0x184.
MATCH_FUNC(0x5A3EE0)
void C_vt62B5A0::M_5A3EE0()
{
#ifndef MATCHED_NATIVE
    TB5Obj** objs;
    short n;
    if (((T59EF90Vt*)this)->Select_A8(&objs, (int*)&n, -1, -1, -1, -1, 0, 0)) {
        for (int i = 0; i < n; i++) {
            TB5Obj* o = objs[i];
            if (o->proto_08->id_10 == 0x6d) {
                if (o->b_184)
                    ((TB5World*)world_8c)->f_68->Send127_58E9D0(o, 0);
                else
                    ((TB5World*)world_8c)->f_68->Send127_58E9D0(o, 1);
            }
        }
    }
#endif
}

// 0x5A3F60 — buy the enemy-reveal for 400 gold (attribute 3): every allied
// player gets a type-0x2B9 marker at each non-allied player's type-0x1B2
// object (or its +0x20 parent), with the local sound and a map ping.
class TB5Map30 { public: void AddPing_5C3260(TB5Obj* o, int notify); };
MATCH_FUNC(0x5A3F60)
void C_vt62B5A0::Reveal_5A3F60()
{
#ifndef MATCHED_NATIVE
    if (attrs[3] < 400.0f)
        return;
    if (!g_6645c4->Get_5BB150())
        return;
    attrs[3] -= 400.0f;
    g_6645c4->Notify_40(0x91, player_id, 0, 0, 0);
    for (int i = 1; i < ((TB5World*)world_8c)->count_48; i++) {
        if (((T59F2A0Vt*)this)->Ally_1C(i))
            continue;
        TB5Obj* o = ((TB5World*)world_8c)->players_4c[i]->list_78->Find_49A920(0x1b2, -1.0f, -1.0f, 0, 0, 0);
        if (!o)
            continue;
        if (o->parent_20)
            o = o->parent_20;
        for (int j = 1; j < ((TB5World*)world_8c)->count_48; j++) {
            if (((T59F2A0Vt*)this)->Ally_1C(j)) {
                ((T59EF90Vt*)((TB5World*)world_8c)->players_4c[j])->Make_A4(0x2b9, o->x_38, o->y_3c, o->z_40, 0);
                if (j == ((TB5World*)world_8c)->curPlayer_94)
                    g_6645c4->PlaySound_4222C0(0x11, 0, 0);
                TB5Map30* m = (TB5Map30*)g_6645c4->slot_012();
                if (m)
                    m->AddPing_5C3260(o, 1);
            }
        }
    }
#endif
}

// 0x5A5190 / 0x5A51E0 — bump the +0x1C04 counter and re-run 0x49BBB0 /
// 0x49B660 on g_66db74 for every +0x1C00 object whose slot +0x2E0 accepts a1.
MATCH_FUNC(0x5A5190)
void C_vt62B5A0::Inc_5A5190(int a1)
{
    count_1c04++;
    for (TB5Node* n = set_1c00->head_04; n; n = n->next_04)
        if (n->obj_00->Test_2E0(a1))
            g_66db74->Remove_49BBB0(n->obj_00);
}

MATCH_FUNC(0x5A51E0)
void C_vt62B5A0::Dec_5A51E0(int a1)
{
    count_1c04--;
    for (TB5Node* n = set_1c00->head_04; n; n = n->next_04)
        if (n->obj_00->Test_2E0(a1))
            g_66db74->Add_49B660(n->obj_00);
}

MATCH_FUNC(0x5A4800)
void C_vt62B5A0::SetA_5A4800(short index, unsigned char v)
{
    ((unsigned char*)this)[0x16cf + index] = v;
}

MATCH_FUNC(0x5A4820)
void C_vt62B5A0::SetB_5A4820(short index, unsigned char v)
{
    ((unsigned char*)this)[0x16d8 + index] = v;
}

// 0x5A4840 — diplomacy message from player: when seq matches the slot,
// fill the slot (sender, ticks, game time, stance changes, text), bump the
// sequence and copy it into the sender's slot of player; a = 0 answers it at
// once (flag 2, local sound + screen refresh), else 0x5A4A60 with code 3.
#include "ui/C_scr_game.hpp"
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
extern char g_662be0[];
MATCH_FUNC(0x5A4840)
int C_vt62B5A0::DiploMessage_5A4840(short player, unsigned char seq, char a, unsigned char b,
                         unsigned char c, unsigned char d, char e, short f, char* text)
{
    TB5Slot* s = &slots_16e4[player];
    if (seq != slots_16e4[player].b_00)
        return 0;
    C_vt62B5A0* other = (C_vt62B5A0*)((TB5World*)world_8c)->players_4c[player];
    slots_16e4[player].b_01 = (char)player_id;
    slots_16e4[player].tick_04 = timeGetTime();
    slots_16e4[player].time_08 = ((TB5World*)world_8c)->time_10;
    slots_16e4[player].b_0c = a;
    if (b && b != stance_16c6[player]) {
        slots_16e4[player].b_0d = stance_16c6[player];
        slots_16e4[player].b_0e = b;
    } else {
        slots_16e4[player].b_0d = 0;
        slots_16e4[player].b_0e = 0;
    }
    if (c && c != b_16cf[player]) {
        slots_16e4[player].b_0f = b_16cf[player];
        slots_16e4[player].b_10 = c;
    } else {
        slots_16e4[player].b_0f = 0;
        slots_16e4[player].b_10 = 0;
    }
    if (d && d != b_16d8[player]) {
        slots_16e4[player].b_11 = b_16d8[player];
        slots_16e4[player].b_12 = d;
    } else {
        slots_16e4[player].b_11 = 0;
        slots_16e4[player].b_12 = 0;
    }
    slots_16e4[player].b_13 = e;
    slots_16e4[player].i_14 = f;
    if (text == 0)
        slots_16e4[player].text_18[0] = 0;
    else
        strcpy(slots_16e4[player].text_18, text);
    slots_16e4[player].flag_7c = 1;
    if (seq < 0xff)
        seq++;
    else
        seq = 0;
    s->b_00 = seq;
    other->slots_16e4[player_id] = *s;
    if (a == 0) {
        other->slots_16e4[player_id].flag_7c = 2;
        if (((TB5World*)world_8c)->curPlayer_94 == player) {
            C_scr_game* scr = (C_scr_game*)g_6645c4->field_149c;
            if (scr) {
                g_6645c4->PlaySound_4222C0(4, 0, 0);
                scr->M_4E63F0(1);
                return 1;
            }
        }
    } else {
        M_5A4A60(player, seq, 3, 0, g_662be0);
    }
    return 1;
}

MATCH_FUNC(0x5A4A60)
int C_vt62B5A0::M_5A4A60(short idx, char b, char code, short a4, void* a5)
{
    return 1;
}

#include <math.h>
// 0x5A4A70 — distance-scaled cost for o: from the nearest other object of
// its type (edge to edge, 0x49A920), (d / map width + 0.3) * d * 0.46,
// rounded; 100 when there is none.
MATCH_FUNC(0x5A4A70)
int C_vt62B5A0::Cost_5A4A70(TB5Obj* o)
{
    int cost = 100;
    TB5Obj* m = ((TB5ObjList*)list_78)->Find_49A920(o->proto_08->id_10, o->x_38, o->y_3c, 1, 2, (int)o);
    if (m) {
        float dx = o->x_38 - m->x_38;
        float dy = o->y_3c - m->y_3c;
        if (dx < 0.0f)
            dx = -dx;
        if (dy < 0.0f)
            dy = -dy;
        TB5Proto* p = o->proto_08;
        dx = dx - (p->size_34 + p->size_34);
        dy = dy - (p->size_38 + p->size_38);
        if (dx < 0.0f)
            dx = 0.0f;
        if (dy < 0.0f)
            dy = 0.0f;
        float d = (float)sqrt(dx * dx + dy * dy);
        cost = (int)((d / ((TB5World*)world_8c)->map_34->w_08 + 0.3f) * d * 0.46f + 0.5f);
    }
    return cost;
}

// 0x5A4B70 — market sale: when the stock of resource res covers the trade
// amount (+0x1C24) and its price is positive, lower the price (0x5CE3F0),
// credit gold (attribute 3) less the +0x138 commission and debit res.
MATCH_FUNC(0x5A4B70)
char C_vt62B5A0::Sell_5A4B70(unsigned char res)
{
    float have = 0;
    GetRecord_4AC3E0(res, &have);
    if ((float)count_1c24 <= have) {
        float rate;
        ((TB5World*)world_8c)->GetRate_5CE1C0(res, &rate);
        if (rate > 0.0f) {
            ((TB5World*)world_8c)->RateDown_5CE3F0(res);
            float v = count_1c24 * rate;
            float fee = v * attrs[78];
            int gain = (int)(v - fee + 0.5f);
            ((TB5PlayerVt*)this)->Notify_78(3, (float)gain, 1);
            ((TB5PlayerVt*)this)->Notify_78(res, (float)-count_1c24, 0);
            return 1;
        }
    }
    return 0;
}

// 0x5A4C50 — market purchase of the trade amount of resource res: gold cost
// (price plus the +0x138 commission, at least 25) when affordable; raises the
// price (0x5CE280).
MATCH_FUNC(0x5A4C50)
char C_vt62B5A0::Buy_5A4C50(unsigned char res)
{
    int amt = count_1c24;
    if (amt >= 1) {
        float gold;
        GetRecord_4AC3E0(3, &gold);
        float rate;
        ((TB5World*)world_8c)->GetRate_5CE1C0(res, &rate);
        if (rate > 0.0f) {
            float famt = (float)amt;
            float v = famt * rate;
            float fee = v * attrs[78];
            float cost = v + fee + 0.5f;
            if (cost < 25.0f)
                cost = 25.0f;
            if (cost <= gold) {
                ((TB5PlayerVt*)this)->Notify_78(3, -(float)(int)cost, 0);
                ((TB5World*)world_8c)->RateUp_5CE280(res);
                ((TB5PlayerVt*)this)->Notify_78(res, famt, 0);
                return 1;
            }
        }
    }
    return 0;
}

// 0x5A4D40 — whether resource res, optionally minus the +0x40 / +0x50
// reservations, is at least 100.
MATCH_FUNC(0x5A4D40)
int C_vt62B5A0::Has_5A4D40(unsigned char res, int sub40, int sub50)
{
    float v = attrs[res];
    if (sub40)
        v -= field_40[res];
    if (sub50)
        v -= field_50[res];
    int r = 0;
    if (!(v < 100.0f))
        r = 1;
    return r;
}

// 0x5A4D90 — whether the commission-inclusive price of id (0x5A4E00) is
// covered by gold (attribute 3) less the optional reservations; *out = 100.
MATCH_FUNC(0x5A4D90)
int C_vt62B5A0::M_5A4D90(int id, int* out, int a, int b)
{
    *out = 100;
    float v = attrs[3];
    if (a)
        v -= field_40[3];
    if (b)
        v -= field_50[3];
    int r = 0;
    if (Count_5A4E00(id, 1) <= v)
        r = 1;
    return r;
}

// 0x5A4E00 — resource id's market price as a percentage: plain, or with the
// +0x138 commission added (a = 1, at least 25) or taken off (a = 2).
// Case 2 assigns v and breaks to the shared return (a direct return kept v live
// on x87); `(r * 100.0f)` parenthesised schedules the fld before the `a` load.
MATCH_FUNC(0x5A4E00)
int C_vt62B5A0::Count_5A4E00(int id, unsigned char a)
{
    float r = 0;
    ((TB5World*)world_8c)->GetRate_5CE1C0(id, &r);
    double v = (r * 100.0f);
    float fee;
    switch (a) {
    case 2:
        fee = attrs[78] * v;
        v = v - fee + 0.5;
        break;
    case 1:
        fee = attrs[78] * v;
        v = v + fee + 0.5;
        if (v < 25.0)
            v = 25.0;
    }
    return (int)v;
}

// 0x5A5230 — run 0x5A5310 on object id (when the id is valid and live): 1,
// else 0.
MATCH_FUNC(0x5A5230)
int C_vt62B5A0::M_5A5230(int id)
{
    TB5Obj* o = ((TB5World*)world_8c)->Get_5EA420(id);
    if (id >= 0 && o) {
        M_5A5310(o);
        return 1;
    }
    return 0;
}

// 0x5A5270 — run 0x5A52C0 on object id unless its slot +0x2D8 says 1.
MATCH_FUNC(0x5A5270)
int C_vt62B5A0::M_5A5270(int id)
{
    TB5Obj* o = ((TB5World*)world_8c)->Get_5EA420(id);
    if (id >= 0 && o && o->Kind_2D8() != 1) {
        M_5A52C0(o);
        return 1;
    }
    return 0;
}

// 0x5A52C0 — 0x5A5340 for an object whose type +0x3C is at least 1 and whose
// slot +0x2D8 is not 1.
MATCH_FUNC(0x5A52C0)
char C_vt62B5A0::M_5A52C0(TB5Obj* o)
{
    if (o->proto_08->f3c < 1.0f)
        return 0;
    if (o->Kind_2D8() == 1)
        return 0;
    Upgrade_5A5340(o);
    return 1;
}

// 0x5A5310 — 0x5A5340 for an object whose type +0x3C is not positive.
MATCH_FUNC(0x5A5310)
char C_vt62B5A0::M_5A5310(TB5Obj* o)
{
    if (o->proto_08->f3c > 0.0f)
        return 0;
    Upgrade_5A5340(o);
    return 1;
}

// 0x5A5340 — upgrade an object to its +0x1FA type (slot +0x5C); live
// objects (+0x3C > 0) then refresh (slot +0x74) the up to 25 objects 0x531D80
// lists and stamp +0x114 with the world time.
extern int g_75fbec[25];
MATCH_FUNC(0x5A5340)
void C_vt62B5A0::Upgrade_5A5340(TB5Obj* o)
{
    short t;
    if (o && (t = o->proto_08->field_1fa) != -1) {
        TB5Proto* np = ((TB5Proto**)o->owner_0c->masters_74)[t];
        if (np) {
            o->SetType_5C(np);
            if (o->proto_08->f3c > 0.0f) {
                int n;
                int m;
                o->Scan_531D80(g_75fbec, &n, 0x19, &m);
                for (int i = 0; i < n; i++) {
                    TB5Obj* c = ((TB5World*)world_8c)->Get_5EA420(g_75fbec[i]);
                    if (c)
                        c->Vb5_1d();
                }
                o->time_114 = ((TB5World*)g_6645c4->world_41C)->time_10;
            }
        }
    }
}

// 0x5A4E90 — tribute amount of resource res to player to: the fee (rate, 1.0
// = this player's attribute 46) comes on top, the gift is capped to what
// is left; both sides' tribute statistics (0x35/0xAF/0x66+to, 0xAB/0x9C+id)
// are updated, then the chat notice (7) and the receiver's event 0x20A.
// WIP: one scheduling diff: the original compares against [eax+ebp*4] and
// only then forms lea edx for the cap subtraction (ours hoists the lea);
// permute.py found nothing.
// W11: `attr < fee+amount`, `-fee + attr`: no change (fcomp operand form is
// codegen, not the scheduler). Park candidate.
WIP_FUNC(0x5A4E90)
char C_vt62B5A0::Tribute_5A4E90(int to, int res, float amount, int a4, float rate)
{
    float fee = 0;
    if (to < 0 || to > ((TB5World*)world_8c)->count_48)
        return 0;
    TB5Player* p = ((TB5World*)world_8c)->players_4c[to];
    if (!p)
        return 0;
    float r = rate == 1.0f ? attrs[46] : rate;
    float give = amount;
    if (amount > 0.0)
        fee = r * amount;
    if (fee + amount > attrs[res])
        give = attrs[res] - fee;
    ((TB5PlayerVt*)p)->Notify_78(res, give, 0);
    amount = give + fee;
    ((TB5PlayerVt*)this)->Notify_78(res, -amount, 0);
    ((TB5PlayerVt*)this)->Notify_78(0x35, give, 0);
    ((TB5PlayerVt*)this)->Notify_78(0xaf, amount, 0);
    switch (to) {
    case 1:
        ((TB5PlayerVt*)this)->Notify_78(0x66, give, 0);
        break;
    case 2:
        ((TB5PlayerVt*)this)->Notify_78(0x67, give, 0);
        break;
    case 3:
        ((TB5PlayerVt*)this)->Notify_78(0x68, give, 0);
        break;
    case 4:
        ((TB5PlayerVt*)this)->Notify_78(0x69, give, 0);
        break;
    case 5:
        ((TB5PlayerVt*)this)->Notify_78(0x6a, give, 0);
        break;
    case 6:
        ((TB5PlayerVt*)this)->Notify_78(0x6b, give, 0);
        break;
    case 7:
        ((TB5PlayerVt*)this)->Notify_78(0x6c, give, 0);
        break;
    case 8:
        ((TB5PlayerVt*)this)->Notify_78(0x6d, give, 0);
        break;
    }
    ((TB5PlayerVt*)((TB5World*)world_8c)->players_4c[to])->Notify_78(0xab, give, 0);
    switch (player_id) {
    case 1:
        ((TB5PlayerVt*)((TB5World*)world_8c)->players_4c[to])->Notify_78(0x9c, give, 0);
        break;
    case 2:
        ((TB5PlayerVt*)((TB5World*)world_8c)->players_4c[to])->Notify_78(0x9d, give, 0);
        break;
    case 3:
        ((TB5PlayerVt*)((TB5World*)world_8c)->players_4c[to])->Notify_78(0x9e, give, 0);
        break;
    case 4:
        ((TB5PlayerVt*)((TB5World*)world_8c)->players_4c[to])->Notify_78(0x9f, give, 0);
        break;
    case 5:
        ((TB5PlayerVt*)((TB5World*)world_8c)->players_4c[to])->Notify_78(0xa0, give, 0);
        break;
    case 6:
        ((TB5PlayerVt*)((TB5World*)world_8c)->players_4c[to])->Notify_78(0xa1, give, 0);
        break;
    case 7:
        ((TB5PlayerVt*)((TB5World*)world_8c)->players_4c[to])->Notify_78(0xa2, give, 0);
        break;
    case 8:
        ((TB5PlayerVt*)((TB5World*)world_8c)->players_4c[to])->Notify_78(0xa3, give, 0);
        break;
    }
    int n = (int)give;
    g_6645c4->Notify_40(7, player_id, to, res, n);
    ((TB5PlayerVt*)((TB5World*)world_8c)->players_4c[to])->Event_11C(player_id, to, 0x20a, res, n, 0);
    return 1;
}

// 0x5A5400 — claim a random free slot of the ten at +0x1BC2 (+10 unless
// o's class is 0x14); -1 when all are taken.
MATCH_FUNC(0x5A5400)
int C_vt62B5A0::Claim_5A5400(TB5Obj* o)
{
    int n = 0;
    int base = o->proto_08->class_16 == 0x14 ? 0 : 10;
    int i;
    for (i = 0; i < 10; i++)
        if (!slots_1bc2[base + i])
            n++;
    int pick = rand_5FCA45() * n / 32767;
    int k = 0;
    for (i = 0; i < 10; i++) {
        if (!slots_1bc2[base + i]) {
            if (pick == k) {
                int slot = base + i;
                slots_1bc2[slot] = 1;
                return slot;
            }
            k++;
        }
    }
    return -1;
}

MATCH_FUNC(0x5A5490)
void C_vt62B5A0::Set_5A5490(int unused, int index)
{
    *(unsigned char*)((char*)this + 0x1bae + index) = 1;
}

// 0x5A54A0 — random value for slot k (0..19, the two halves share one
// range table); -1 otherwise.
MATCH_FUNC(0x5A54A0)
int C_vt62B5A0::Roll_5A54A0(int k)
{
    int r = -1;
    switch (k) {
    case 0: case 10:
        r = rand_5FCA45() * 180 / 32767 + 810;
        break;
    case 1: case 11:
        r = rand_5FCA45() * 118 / 32767 + 545;
        break;
    case 2: case 12:
        r = rand_5FCA45() * 230 / 32767 + 1037;
        break;
    case 3: case 13:
        r = rand_5FCA45() * 82 / 32767 + 373;
        break;
    case 4: case 14:
        r = rand_5FCA45() * 98 / 32767 + 444;
        break;
    case 5: case 15:
        r = rand_5FCA45() * 108 / 32767 + 486;
        break;
    case 6: case 16:
        r = rand_5FCA45() * 196 / 32767 + 883;
        break;
    case 7: case 17:
        r = rand_5FCA45() * 116 / 32767 + 527;
        break;
    case 8: case 18:
        r = rand_5FCA45() * 2002 / 32767 + 916;
        break;
    case 9: case 19:
        r = rand_5FCA45() * 54 / 32767 + 243;
        break;
    }
    return r;
}

// 0x5A56C0 — slot k's value/chance pair: an object in state 9 keeps value *
// +0x44 unless a 0..100 roll is within the chance (then 0); state becomes 3.
MATCH_FUNC(0x5A56C0)
void C_vt62B5A0::Apply_5A56C0(int k, TB5Obj* o)
{
    int val = 0;
    int chance = 100;
    float f = 0;
    switch (k) {
    case 0: case 10:
        val = 100;
        chance = 10;
        break;
    case 1: case 11:
        val = 120;
        chance = 20;
        break;
    case 2: case 12:
        val = 140;
        chance = 10;
        break;
    case 3: case 13:
        val = 160;
        chance = 30;
        break;
    case 4: case 14:
        val = 180;
        chance = 40;
        break;
    case 5: case 15:
        val = 200;
        chance = 50;
        break;
    case 6: case 16:
        val = 220;
        chance = 20;
        break;
    case 7: case 17:
        val = 240;
        chance = 70;
        break;
    case 8: case 18:
        val = 260;
        chance = 30;
        break;
    case 9: case 19:
        val = 280;
        chance = 40;
        break;
    }
    if (o->civ_4c == 9)
        f = val * o->f44;
    int r = rand_5FCA45() * 100 / 32767;
    if (chance >= r)
        f = 0.0f;
    o->civ_4c = 3;
    o->f44 = f;
}

// 0x5A5840 — o's +0x130 component 0x83 (created through o's slot +0x310
// when missing) gets value a.
// The found case's own `SetInt; return;` (cross-jumped into the second one)
// makes the round-robin pick that puts the vptr load in edx.
MATCH_FUNC(0x5A5840)
void C_vt62B5A0::M_5A5840(int a, TB5Obj* o)
{
#ifndef MATCHED_NATIVE
    TB5Obj130Res* r = o->obj_130->FindByType_406180(0x83);
    if (r) {
        r->SetInt_548110(a);
        return;
    }
    o->Make_310(0x83);
    r = o->obj_130->FindByType_406180(0x83);
    if (r)
        r->SetInt_548110(a);
#endif
}

// 0x5A5890 — on resigning (state 2, not +0xA3 == 1): the other player with
// the highest of attributes 69..76 (one per player id) gets an AI site node
// (mode 0x14, 0x5397F0) with its id and the value.
MATCH_FUNC(0x5A5890)
int C_vt62B5A0::Resign_5A5890()
{
    unsigned char who = 1;
    int best = 0;
    if (b_a2 != 2 || b_a3 == 1 || player_id <= 0)
        return 0;
    for (int i = 0; i < ((TB5World*)world_8c)->count_48; i++) {
        C_vt62B5A0* p = (C_vt62B5A0*)((TB5World*)world_8c)->players_4c[i];
        if (p->player_id == 0 || p->player_id == player_id)
            continue;
        switch (p->player_id) {
        case 1:
            if (best < p->attrs[69]) {
                best = (int)p->attrs[69];
                who = (unsigned char)p->player_id;
            }
            break;
        case 2:
            if (best < p->attrs[70]) {
                best = (int)p->attrs[70];
                who = (unsigned char)p->player_id;
            }
            break;
        case 3:
            if (best < p->attrs[71]) {
                best = (int)p->attrs[71];
                who = (unsigned char)p->player_id;
            }
            break;
        case 4:
            if (best < p->attrs[72]) {
                best = (int)p->attrs[72];
                who = (unsigned char)p->player_id;
            }
            break;
        case 5:
            if (best < p->attrs[73]) {
                best = (int)p->attrs[73];
                who = (unsigned char)p->player_id;
            }
            break;
        case 6:
            if (best < p->attrs[74]) {
                best = (int)p->attrs[74];
                who = (unsigned char)p->player_id;
            }
            break;
        case 7:
            if (best < p->attrs[75]) {
                best = (int)p->attrs[75];
                who = (unsigned char)p->player_id;
            }
            break;
        case 8:
            if (best < p->attrs[76]) {
                best = (int)p->attrs[76];
                who = (unsigned char)p->player_id;
            }
            break;
        }
    }
    res_1674->AddSite_5397F0(0x14, (float)who, (float)best, 0);
    return 1;
}

// 0x5A5AD0 — negated sum of the type-4 cost slots (+0x72 words, +0x78
// floats) of master a2 in the +0x74 table.
MATCH_FUNC(0x5A5AD0)
double C_vt62B5A0::Sum_5A5AD0(int a2)
{
    float result = 0.0;
    int* v3 = *(int**)((char*)this->masters_74 + 4 * a2);
    if (v3) {
        float* v4 = (float*)((char*)v3 + 120);
        __int16* v5 = (__int16*)((char*)v3 + 114);
        int v6 = 3;
        do {
            if (*v5 == 4)
                result = result - *v4;
            ++v5;
            ++v4;
            --v6;
        } while (v6);
    }
    return result;
}

// 0x5A5B90 — summed attribute 0x25 (+0x94) of every other live player that
// is not mutually allied with this one.
MATCH_FUNC(0x5A5B90)
int C_vt62B5A0::M_5A5B90()
{
    int total = 0;
#ifndef MATCHED_NATIVE
    for (int i = 1; i < ((TB5World*)world_8c)->count_48; i++) {
        if (i != player_id && !((TB5World*)world_8c)->players_4c[i]->b_a2) {
            if (!((T59F2A0Vt*)this)->Ally_1C(i)
                || !((T59F2A0Vt*)((TB5World*)world_8c)->players_4c[i])->Ally_1C(player_id))
                total += (int)((TB5World*)world_8c)->players_4c[i]->attr_a8[0x25];
        }
    }
#endif
    return total;
}

MATCH_FUNC(0x5A5C20)
void C_vt62B5A0::M_5A5C20(int a1, int a2)
{
    if (view_1068)
        view_1068->obj_1658.Clear_55EB20(a1, a2);
}
