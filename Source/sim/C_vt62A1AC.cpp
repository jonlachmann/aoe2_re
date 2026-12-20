#include "C_vt62A1AC.hpp"
#include <math.h>
#include "C_cluster_411D20.hpp"

#ifndef MATCHED_NATIVE
class C_vt62A1AC_585DE0 : public C_cluster_411D20 {
public:
    C_vt62A1AC_585DE0(int a, int b);
    virtual void vslot_00();
};

// 0x585DE0 — C_vt62A1AC constructor: 30-entry type table.
MATCH_FUNC(0x585DE0)
C_vt62A1AC_585DE0::C_vt62A1AC_585DE0(int a, int b) : C_cluster_411D20(a, b)
{
    count_164 = 0x1e;
    types_160 = new int[0x1e];
    if (types_160) {
        types_160[0] = 3;
        types_160[1] = 0;
        types_160[2] = 4;
        types_160[3] = 0x1a;
        types_160[4] = 0x18;
        types_160[5] = 6;
        types_160[6] = 0x19;
        types_160[7] = 0x11;
        types_160[8] = 0xa;
        types_160[9] = 0xc;
        types_160[10] = 0x23;
        types_160[11] = 0x17;
        types_160[12] = 0x24;
        types_160[13] = 0x1c;
        types_160[14] = 0x12;
        types_160[15] = 0xd;
        types_160[16] = 0x2c;
        types_160[17] = 0x2e;
        types_160[18] = 0x2b;
        types_160[19] = 0x2d;
        types_160[20] = 0x2f;
        types_160[21] = 0x32;
        types_160[22] = 0x33;
        types_160[23] = 0x36;
        types_160[24] = 0x37;
        types_160[25] = 0x38;
        types_160[26] = 0x39;
        types_160[27] = 0x13;
        types_160[28] = 0x34;
        types_160[29] = 0x2a;
    }
    f169 = 1;
    period_13c = 0x1f4;
}
#endif

// Slot view of the 0x62A1AC expert for the bodies below (unit at +0x04,
// current task at +0x28).
#ifndef MATCHED_NATIVE
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
#include "ui/C_vt622368.hpp"   // folded: S412C30Player, T662Player, T53F670Player, Info62A1AC, Owner568DA0
class Unit62A1AC {
public:
    virtual void u00(); virtual void u04(); virtual void u08(); virtual void u0c();
    virtual void u10(); virtual void u14(); virtual void u18(); virtual void u1c();
    virtual void u20(); virtual void u24(); virtual void u28(); virtual void u2c();
    virtual void u30(); virtual void u34(); virtual void u38(); virtual void u3c();
    virtual void u40(); virtual void u44(); virtual void u48(); virtual void u4c();
    virtual void u50(); virtual void u54(); virtual void u58(); virtual void u5c();
    virtual void u60(); virtual void u64(); virtual void u68(); virtual void u6c();
    virtual void u70(); virtual void u74(); virtual void u78(); virtual void u7c();
    virtual void u80(); virtual void u84(); virtual void u88(); virtual void u8c();
    virtual void u90(); virtual void u94(); virtual void u98(); virtual void u9c();
    virtual void ua0(); virtual void ua4(); virtual void ua8(); virtual void uac();
    virtual void ub0(); virtual void ub4(); virtual void ub8(); virtual void ubc();
    virtual void uc0(); virtual void uc4(); virtual void uc8(); virtual void ucc();
    virtual void ud0(); virtual void ud4(); virtual void ud8(); virtual void udc();
    virtual void ue0(); virtual void ue4(); virtual void ue8(); virtual void uec();
    virtual void uf0(); virtual void uf4(); virtual void uf8(); virtual void ufc();
    virtual void u100(); virtual void u104(); virtual void u108(); virtual void u10c();
    virtual void u110(); virtual void u114(); virtual void u118(); virtual void u11c();
    virtual void u120(); virtual void u124();
    virtual float Range_128();   // +0x128
    virtual void u12c(); virtual void u130(); virtual void u134(); virtual void u138();
    virtual void u13c(); virtual void u140(); virtual void u144(); virtual void u148();
    virtual void u14c(); virtual void u150(); virtual void u154(); virtual void u158();
    virtual void u15c(); virtual void u160(); virtual void u164(); virtual void u168();
    virtual void u16c(); virtual void u170(); virtual void u174(); virtual void u178();
    virtual void u17c(); virtual void u180(); virtual void u184(); virtual void u188();
    virtual void u18c(); virtual void u190(); virtual void u194(); virtual void u198();
    virtual void u19c(); virtual void u1a0(); virtual void u1a4(); virtual void u1a8();
    virtual void u1ac(); virtual void u1b0(); virtual void u1b4(); virtual void u1b8();
    virtual int CanReach_1bc(int id, int a, int b, int c, int d, int e);   // +0x1BC
    char pad_04[0x8 - 4];
    class C_vt621200* type_8;    // +0x08
    C_vt622368* info_c;           // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;       // +0x38
    float hp_44;                  // +0x44
};
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
struct Obj62A1AC { char pad_00[4]; int id_4; };

// 0x586000 — slot 22: order object id. Already tracked (slot +0xC0): slot
// +0x68; else, idle and the player active: slot +0x90 with the unit's range.
// Matched once slot +0x90 got its third argument (ret 0xC: a2 is pushed
// first, then the range) and +0x128 lost its bogus argument.
MATCH_FUNC(0x586000)
int C_vt62A1AC::Order_586000(int id, int a2)
{
    if (!V_C0(id, 0)) {
        if (task_28 == -1 && unit_04->info_c->Get_48F970())
            return V_90(id, unit_04->Range_128(), a2);
        return 0;
    }
    return V_68(id, a2);
}
#endif

MATCH_FUNC(0x586070)
int C_vt62A1AC::M_586070(int v)
{
    return v == 0x2c0 || v == 0x2bf;
}

#ifndef MATCHED_NATIVE
// 0x586090 — slot 48 (+0xC0): whether object id is a target worth attacking.
// Unit class 0x2B never; below 100 hp only when forced (a). The object's
// player must be active (+0x9C), the attribute +0x10C positive, and its class
// not 0x3A. Units of type 0x35 take classes 2/20/21/22/53 only; others skip
// those while attribute +0x15C is 0, skip walls/gates/neutral ids and the
// listed classes, and need attribute +0x70 / +0x6C for the guarded classes.
struct Attr62A1AC {
    char pad_00[0x6c];
    float f6c;                    // +0x6C
    float f70;                    // +0x70
    char pad_74[0x10c - 0x74];
    float f10c;                   // +0x10C
    char pad_110[0x15c - 0x110];
    float f15c;                   // +0x15C
};
struct T586090Obj {
    char pad_00[8];
    C_vt621200* type_8;           // +0x08
    C_vt622368* info_c;           // +0x0C
};
MATCH_FUNC(0x586090)
int C_vt62A1AC::Accepts_586090(int id, int force)
{
    Unit62A1AC* u = unit_04;
    if (u->type_8->cls_16 == 0x2b)
        return 0;
    if (!force && u->hp_44 < 100.0f)
        return 0;
    T586090Obj* o = (T586090Obj*)u->info_c->world_8c->GetObject_5EA420(id);
    if (!o)
        return 0;
    if (!o->info_c->player_id)
        return 0;
    C_vt621200* t = o->type_8;
    short cls = t->cls_16;
    int c = cls;
    Attr62A1AC* at = ((Attr62A1AC*)unit_04->info_c->attrs);
    if (!(at->f10c > 0.0f))
        return 0;
    if (c == 0x3a)
        return 0;
    if (unit_04->type_8->id_10 == 0x35) {
        switch (c) {
        case 2: case 20: case 21: case 22: case 53:
            return 1;
        }
        return 0;
    }
    if (!(at->f15c > 0.0f)) {
        switch (c) {
        case 2: case 20: case 21: case 22: case 53:
            return 0;
        }
    }
    short tid = t->id_10;
    if (tid == 0x6d || tid == 0x26a || tid == 0x26b || tid == 0x26c || tid == 0x26d)
        return 0;
    if (c == 0x1b || c == 0x27)
        return 0;
    if ((cls == 0xd || tid == 0x117 || tid == 0x21e || cls == 0x36 || cls == 0x33) && !(at->f70 > 0.0f))
        return 0;
    if (tid == 0x9f || tid == 0x114 || tid == 0x68 || tid == 0x52 || tid == 0x32 || tid == 0xc7)
        return 0;
    if (c == 0x1e)
        return 0;
    if (tid == 0x1ae || tid == 0x275)
        return 0;
    if ((c == 0x12 || c == 0x2b) && !(at->f6c > 0.0f))
        return 0;
    if ((c == 3 || c == 0x34) && !(at->f70 > 0.0f))
        return 0;
    return c != 0x3b;
}

// 0x586300 — slot 19: whether the player's +0x9C flag is set and the object
// passes slot +0xC0.
MATCH_FUNC(0x586300)
int C_vt62A1AC::Handles_586300(Obj62A1AC* o)
{
    if (unit_04->info_c->player_id && o)
        return V_C0(o->id_4, 0);
    return 0;
}

// 0x586330 — slot 57 (+0xE4): pick a damaged object to repair from the
// per-distance-band object lists (counts 0x772250, 8-byte rows 0x772264):
// bands 1..2 (1..4 when the player is inactive); skip our own unit, the
// listed classes, healthy or dying (state >= 3) objects and rows above *r
// (above 5 unless a; above 2 when inactive) and unreachable ones; the lowest
// max hp - hp / workers wins per band. -1 when none (or r is 0).
extern int g_772250[5];
#include "sim/T586330Row.hpp"
extern T586330Row* g_772264[5];
struct T586330Type { char pad_00[0x16]; short class_16; char pad_18[0x2a - 0x18]; short s2a; };
struct T586330Obj {
    char pad_00[4];
    int id_4;                     // +0x04
    T586330Type* type_8;          // +0x08
    char pad_0c[0x30 - 0xc];
    float hp_30;                  // +0x30
    char pad_34[0x48 - 0x34];
    unsigned char state_48;       // +0x48
};
// WIP: register choice only -- the original keeps the row count byte n in dl
// and the index i in ebx (ebp = switch temp, then the row pointer); ours puts
// n in bl, i in ebp. Tried n as int / function-scope / via a row pointer,
// row pointer for the call, int/short switch local.
// W8: ralog: n's byte range interferes with the eax/ecx/edx temps, so it can only take ebx
// ("only ebx" term), which pushes i to ebp. A row pointer for n/id (before or after n): worse.
// W9-5: in the original n sits in dl, so n must be coloured before the &row temp (ours
// prio 124 -> edx, original ebp); ours n prio 68. Needs n's weight above that temp. Park.
WIP_FUNC(0x586330)
int C_vt62A1AC::Repair_586330(int a, float* r)
{
    if (!r)
        return -1;
    V_20(unit_04->x_38, unit_04->y_3c, 1);
    int best = -1;
    float bestv = 0;
    int bands = 2;
    if (!unit_04->info_c->player_id)
        bands = 4;
    for (int lvl = 1; lvl <= bands; lvl++) {
        for (int i = 0; i < g_772250[lvl - 1]; i++) {
            if (g_772264[lvl - 1][i].id == ((Obj62A1AC*)unit_04)->id_4)
                continue;
            T586330Obj* o = (T586330Obj*)Lookup_419790(g_772264[lvl - 1][i].id);
            if (!o)
                continue;
            switch (o->type_8->class_16) {
            case 2: case 3: case 13: case 20: case 21: case 22: case 27: case 39:
            case 49: case 51: case 52: case 53: case 54: case 55:
                continue;
            }
            if ((float)o->type_8->s2a <= o->hp_30)
                continue;
            if (o->state_48 >= 3)
                continue;
            unsigned char n = g_772264[lvl - 1][i].n;
            if ((float)n > *r)
                continue;
            if (!a && n > 5)
                continue;
            if (!unit_04->info_c->player_id && n > 2)
                continue;
            if (!unit_04->CanReach_1bc(g_772264[lvl - 1][i].id, 0, 0, -1, -1, 0))
                continue;
            float v = (float)o->type_8->s2a - o->hp_30 / (float)g_772264[lvl - 1][i].n;
            if (best == -1 || v < bestv) {
                bestv = v;
                best = o->id_4;
            }
        }
        if (best != -1)
            return best;
    }
    return -1;
}

// 0x586570 — slot 58: the g_772270 row whose live object (state < 3,
// accepted by slot +0xC0, row owner allowed by the player's +0x18) has the
// best +0x2A value per row count (count clamped to 1, +4 for types
// 0x1C0/0x222); *out = that row's count.
extern int g_77225C;
extern int* g_772270;            // 8-byte rows: id, count byte +4, player byte +5
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
MATCH_FUNC(0x586570)
int C_vt62A1AC::Best_586570(float* out)
{
    V_20(unit_04->x_38, unit_04->y_3c, 1);
    int best = -1;
    float bestv = 0;
    for (int i = 0; i < g_77225C; i++) {
        if (!unit_04->info_c->IsEnemy_4AAEA0(((unsigned char*)&g_772270[i * 2])[5]))
            continue;
        S62A1ACObj* o = Lookup_419790(g_772270[i * 2]);
        if (!o || o->state_48 >= 3)
            continue;
        if (!V_C0(o->id_4, 0))
            continue;
        float n = (float)((unsigned char*)&g_772270[i * 2])[4];
        if (n < 1.0f)
            n = 1.0f;
        float hp = (float)o->type_8->s2a;
        float v = hp / n;
        if (o->type_8->id_10 == 0x1c0 || o->type_8->id_10 == 0x222)
            v = hp / (n + 4.0f);
        if (best == -1 || v > bestv) {
            best = o->id_4;
            bestv = v;
            if (out)
                *out = n;
        }
    }
    return best;
}

// 0x5866B0 — slot 53: on 0x1F9/0x1FB/0x202 retry the 0x25C/0x25B task
// (slots +0xE8/+0x68, +0xE4/+0x6C; 3 when it sticks) or drop it (2); on
// 0x1FC give up when the target tile is unreachable (0x416E20 == 0xF).
// Matched with Scripts/permute (duplicate V_1C tail with a goto join into the surviving tail:
// its early vptr forced pick lands before V_E8, shifts the target vptr to eax, and cross-jumps
// the two V_1C copies while keeping the original layout).
// W8: ralog -l: the V_E8 vptr pick lands on rr cursor 1 (ecx busy -> edx); the original needs
// one more/less rr pick between V_54(1) and V_E8. Tried a duplicated V_1C tail in arm 1 (layout
// breaks), inverted if/else, a task local, self->V_E8, `task != 0x25c` nesting: no change. Park.
// close2: V_E8 needs rr cursor 0 (ours 1 after V_54(1)'s eax pick); the dup
// V_1C tail in the then-arm (40), in the else-arm (17), nested `id != -1`, a
// task local (14): no hit.
// pickwhatif 2026-12-17: only rr cursor -1 just before the V_E8 vptr (pick 3) matches (pure count); V_54(flag) 33, goto join 14, switch 19.
MATCH_FUNC(0x5866B0)
int C_vt62A1AC::Notify_5866B0(S62A1ACNotify* n, unsigned long t)
{
    switch (n->type_8) {
    case 0x1f9:
    case 0x1fb:
    case 0x202:
        if (!unit_04->info_c->Get_48F970() && task_30 == 0x25c) {
            Reset_416D20();
            V_54(1);
            V_1C(n);
            goto done2;
        } else {
            if (task_30 == 0x25c) {
                int id = V_E8(0);
                if (id != -1 && V_68(id, 1) == 1)
                    return 3;
            } else if (task_30 == 0x25b) {
                int id = V_E4(0, 0);
                if (id != -1 && V_6C(id, 1) == 1)
                    return 3;
            }
            Reset_416D20();
            V_54(0);
        }
        V_1C(n);
done2:
        return 2;
    case 0x1fc: {
        S62A1ACObj* o = Lookup_419790(f34);
        if (o) {
            int x = (int)o->x_38;
            int y = (int)o->y_3c;
            if (M_416E20(((int)unit_04->info_c->visible_88), x, y) == 0xf)
                return 2;
        }
        Reset_416D20();
        V_54(1);
        V_1C(n);
    }
    default:
        return Notify_417A40(n, t);
    }
}

// 0x586820 — slot 54: (not for class 0x2B) pick a target with slot +0xE4
// within 5 (inactive player) or the unit's range (sometimes, when g_77225C
// rows exist), else close in on slot +0x3C's object to the unit's +0x128
// range (slot +0x98). 6 when an order was given, 5 otherwise.
extern "C" int __cdecl rand_5FCA45();
// local view (Unit62A1AC's +0x128 now also takes no argument; kept as is).
class T586820Unit {
public:
#define S586820(n) virtual void s##n();
#define S586820x8(n) S586820(n##0) S586820(n##1) S586820(n##2) S586820(n##3) S586820(n##4) \
    S586820(n##5) S586820(n##6) S586820(n##7)
    S586820x8(a) S586820x8(b) S586820x8(c) S586820x8(d) S586820x8(e) S586820x8(f) S586820x8(g)
    S586820x8(h) S586820x8(i) S586820(j0) S586820(j1)
#undef S586820x8
#undef S586820
    virtual float Range_128();   // +0x128
};
// W5: logic checked against the asm (complete, correct). Remaining: after
// `Base_418880(1) == 6` the original returns eax through its own epilogue (no
// mov eax,6); VC6 here jumps to the final `return 6` block. Tried `k = Base;
// return k`, reusing param a, a switch; all thread into the final block.
// W8: jumps.sh: the Base_418880 `return` joins the shared return-6 label (VC6 propagates n == 6
// even for `n = Base(); if (n == 6) return n;`); likely an SP3/SP5 threading difference. Park.
// WIP: 14 instructions differ (was 16; permute: parenthesised dx * dx). Left: Base_418880 return joins the shared return-6 block (VC6 jump threading).
WIP_FUNC(0x586820)
int C_vt62A1AC::Update_586820(int a)
{
#ifndef MATCHED_NATIVE
    int n, k, t;
    S62A1ACObj* o;
    float dx, dy, d, m;
    if (unit_04->type_8->cls_16 == 0x2b)
        goto fail;
    V_20(unit_04->x_38, unit_04->y_3c, 1);
    if (!unit_04->info_c->Get_48F970()) {
        float r = 5.0f;
        int id = V_E4(1, &r);
        if (id == -1)
            goto fail;
        V_6C(id, 0);
        return 6;
    }
    if (Base_418880(1) == 6)
        return 6;
    n = g_77225C;
    k = 0;
    if (n > 0)
        k = rand_5FCA45() % (n * 2);
    if (n == 0 || k > n) {
        float r = unit_04->type_8->line_of_sight_2c;
        int id = V_E4(1, &r);
        if (id != -1) {
            V_6C(id, 0);
            return 6;
        }
    }
    t = V_3C(-1, 2, -1, -1, -1, 0);
    if (t == -1)
        goto fail;
    o = ((S62A1ACObj*)unit_04->info_c->world_8c->GetObject_5EA420(t));
    if (!o)
        goto fail;
    dx = o->x_38 - unit_04->x_38;
    dy = o->y_3c - unit_04->y_3c;
    d = (float)sqrt(dy * dy + (dx * dx));
    m = ((T586820Unit*)unit_04)->Range_128() - d;
    if (!(m > 0.0f)) {
    fail:
        return 5;
    }
    float ny = -(dy / d * m);
    float nx = -(dx / d * m);
    V_98(nx + unit_04->x_38, ny + unit_04->y_3c, unit_04->z_40, 1);
#endif
    return 6;
}

// 0x5869D0 — slot 55: 9 while on task 0x2DB or the player is active, else
// the base update 0x418930.
MATCH_FUNC(0x5869D0)
int C_vt62A1AC::Update_5869D0()
{
    if (task_28 == 0x2db || unit_04->info_c->Get_48F970())
        return 9;
    return Order_418930();
}
#endif

// 0x588C00 — slot 20: unit classes this expert keeps (all but 2-4, 0x13-0x15,
// 0x1B, 0x27, 0x31).
MATCH_FUNC(0x588C00)
int C_vt62A1AC::Keeps_588C00(int cls)
{
    if (cls == 3 || cls == 0x1b || cls == 0x27 || cls == 0x31 || cls == 4 || cls == 0x15
        || cls == 2 || cls == 0x13 || cls == 0x14)
        return 0;
    return 1;
}
