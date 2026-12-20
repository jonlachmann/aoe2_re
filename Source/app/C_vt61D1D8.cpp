// C_vt61D1D8 — unit action class 0x61D1D8 (action type 0xC; base: the
// 0x4095A0/0x409600 action, C_vt61C524::Init_4095A0 / Init_409600 in app/C_vt61C524.cpp). This TU carries the load-ctor
// wrapper 0x408ED0 and the five-argument ctor 0x408F00, moved out of
// app/free_app.cpp.
#include "Function.hpp"
#include "C_vt61D1D8.hpp"
#include "C_vt61CAB4.hpp"
#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600

// 0x408ED0 — three-argument constructor wrapper with type word 0xc.
extern char g_vt_61D1D8;
MATCH_FUNC(0x408ED0)
C_vt61D1D8* C_vt61D1D8::Init_408ED0(int a1, int a2)
{
    ((C_vt61C524*)this)->Init_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_61D1D8;
    this->actionType_04 = 0xc;
    return this;
}


// 0x408F00 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_61D1D8f;
MATCH_FUNC(0x408F00)
C_vt61D1D8* C_vt61D1D8::Init_408F00(int a1, int a2, float a3, float a4, float a5)
{
    ((C_vt61C524*)this)->Init_409600(a1, 1);
    this->task_30 = (S589AF0*)((S589AF0*)a2);
    *(void**)this = &g_vt_61D1D8f;
    this->actionType_04 = 0xc;
    this->targetX_20 = a3;
    this->targetY_24 = a4;
    this->targetZ_28 = a5;
    return this;
}

class V61D1D8Unit {
public:
    char pad_00[0x40];
    int field_40;                 // +0x40
    float Dist_52B510(float x, float y, int a3);
    unsigned char Zone_52BDB0(int x, int y);
    int M_52BF20(int zone, float r);
};

// 0x408F40 — slot +0x1C: state 0xB when the point is valid (x, y >= 0), else 2.
MATCH_FUNC(0x408F40)
void C_vt61D1D8::Start_408F40(char a1)
{
    if (a1) {
        if (targetX_20 >= 0.0f && targetY_24 >= 0.0f)
            SetState_4015F0(0xb);
        else
            SetState_4015F0(2);
    } else {
        SetState_4015F0(2);
    }
}

// 0x408F90 — slot +0x5C set state: 4/11 queue a 0x44-byte move-to-point
// action (0x4073F0, radius 0.3) to the stored point on the +0x34 list, giving
// up with state 2; 2 restarts the actor's slot +0x40 with its master +0x18.
#ifndef MATCHED_NATIVE
class N408F90 {
public:
    N408F90(void* unit, float x, float y, float z, float r, int a6);   // 0x4073F0
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
class U408F90 {
public:
#define V4(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3();
    V4(0) V4(1) V4(2) V4(3)
#undef V4
    virtual void V_40(int v);                   // +0x40
    char pad_04[4];
    C_vt621200* master_08;           // +0x08
};
#include "sim/S589AF0.hpp"   // folded: D403FC0, T6288B8Type, T628FE4Task, T5415A0Type, T53DAC0Type, T541250Type, T548870Type, T542B80Type, T53FB30Type, D61C71C, T54B2B0Type, T402AF0Target, T6280B4Owner, T61C800Target, V406300Obj, T548BC0Type, T542E00Type, T53E1C0Type, T4093F0, T406330Node, O408F90, Id02_4098D0, T4053A0Node, D403250, E407A00, T543ED0Type
MATCH_FUNC(0x408F90)
void C_vt61D1D8::SetState_408F90(unsigned char st)
{
    subActions_34->Clear_4058C0();
    state_0c = st;
    switch (st) {
    case 4:
    case 11: {
        N408F90* a;
        if (task_30)
            a = new N408F90(actor_08, targetX_20, targetY_24, targetZ_28, 0.3f, ((int)task_30->moveGfx_34));
        else
            a = new N408F90(actor_08, targetX_20, targetY_24, targetZ_28, 0.3f, ((int)((U408F90*)actor_08)->master_08->standing_graphic_18));
        if (a == 0) {
            SetState_4015F0(2);
            return;
        }
        subActions_34->Prepend_405F00((int)a);
        a->SetByte_409E10(1);
        return;
    }
    case 2:
        ((U408F90*)actor_08)->V_40(((int)((U408F90*)actor_08)->master_08->standing_graphic_18));
        return;
    }
}
#endif

#ifndef MATCHED_NATIVE
// 0x4090D0 — slot: per-state update. 11/4 poll the +0x34 move list (done ->
// state 2 / 6), 6 checks the reached point (zone, terrain 1/0x16/0x17 or slot
// +0x60 with 0x52B840) and notifies the owner 0x206/0x207, 13 notifies 0x1F9.
#define V8(p, n) virtual void p##n##_0(); virtual void p##n##_1(); virtual void p##n##_2(); virtual void p##n##_3(); \
    virtual void p##n##_4(); virtual void p##n##_5(); virtual void p##n##_6(); virtual void p##n##_7();
class L4090D0 {
public:
    virtual void l0(); virtual void l1(); virtual void l2(); virtual void l3();
    virtual unsigned char Poll_10();      // +0x10
};
class Map4090D0 { public: char M_481740(int x, int y); };
#include "engine-late/C_vt62D238.hpp"   // folded: M6213PlayerInfo, PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750, TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
struct G4090D0 { int field_0; int count_4; };
class U4090D0 {
public:
    V8(u, 0) V8(u, 1) V8(u, 2) V8(u, 3) V8(u, 4) V8(u, 5) V8(u, 6) V8(u, 7)
    V8(u, 8) V8(u, 9) V8(u, 10)
    virtual void ub_0(); virtual void ub_1(); virtual void ub_2(); virtual void ub_3();
    virtual void Notify_170(int a, int b, int msg, int c, int d, int e);   // +0x170
    int id_04;                    // +0x04
    char pad_08[4];
    C_vt622368* owner_0c;            // +0x0C
    char pad_10[0x24 - 0x10];
    G4090D0* field_24;            // +0x24
    char M_52B840(int zone);
    int M_52BF20(int zone, float r);
};
#undef V8
MATCH_FUNC(0x4090D0)
char C_vt61D1D8::Update_4090D0()
{
    switch (state_0c) {
    case 11: {
        unsigned char r = ((L4090D0*)subActions_34)->Poll_10();
        if (r > 0 && r <= 5)
            SetState_4015F0(2);
        break;
    }
    case 4: {
        unsigned char r = ((L4090D0*)subActions_34)->Poll_10();
        if (r > 0 && r <= 5) {
            SetState_4015F0(6);
            return 0;
        }
        break;
    }
    case 6: {
        int zone = M_409560();
        if (zone == -1 || ((U4090D0*)actor_08)->M_52BF20(zone, 2.0f)) {
            if (((U4090D0*)actor_08)->field_24 && ((U4090D0*)actor_08)->field_24->count_4 > 0) {
                if (Reached_4093F0()) {
                    if (((U4090D0*)actor_08)->M_52B840(M_409560())) {
                        if (((U4090D0*)actor_08)->field_24 && ((U4090D0*)actor_08)->field_24->count_4 > 0)
                            ((U4090D0*)actor_08)->owner_0c->M_4AE900(((U4090D0*)actor_08)->id_04, ((U4090D0*)actor_08)->id_04, 0x206, 0x266, 0, 0);
                    } else
                        ((U4090D0*)actor_08)->owner_0c->M_4AE900(((U4090D0*)actor_08)->id_04, ((U4090D0*)actor_08)->id_04, 0x207, 0x266, 0, 0);
                } else {
                    Map4090D0* map = ((Map4090D0*)((C_vt62D238*)((U4090D0*)actor_08)->owner_0c->world_8c)->map_34);
                    if (targetX_20 == -1.0f ||
                        (map->M_481740((int)targetX_20, (int)targetY_24) != 1 &&
                         map->M_481740((int)targetX_20, (int)targetY_24) != 0x16 &&
                         map->M_481740((int)targetX_20, (int)targetY_24) != 0x17))
                        ((U4090D0*)actor_08)->owner_0c->M_4AE900(((U4090D0*)actor_08)->id_04, ((U4090D0*)actor_08)->id_04, 0x207, 0x266, 0, 0);
                }
            }
        } else
            ((U4090D0*)actor_08)->owner_0c->M_4AE900(((U4090D0*)actor_08)->id_04, ((U4090D0*)actor_08)->id_04, 0x207, 0x266, 0, 0);
        SetState_4015F0(2);
        return 0;
    }
    case 1:
        return 1;
    case 13:
        ((U4090D0*)actor_08)->Notify_170(((U4090D0*)actor_08)->id_04, ((U4090D0*)actor_08)->id_04, 0x1f9, 0x266, 0, 0);
        SetState_4015F0(2);
        return 3;
    }
    return 0;
}
#endif

// 0x4092B0 — slot +0x30: new target point, clear +0x1C, state 0xB.
MATCH_FUNC(0x4092B0)
int C_vt61D1D8::SetPoint_4092B0(int a1, float x, float y, float z)
{
    targetX_20 = x;
    targetY_24 = y;
    target2Id_1C = 0;
    targetZ_28 = z;
    SetState_4015F0(0xb);
    return 1;
}

// 0x4092E0 — slot +0x34: move to (x, y, z): state 6 when the point is within
// 2.0 and its zone passes the unit's 0x52BF20 test; else, for a valid point,
// state 4 (unit == the actor) or 0xB.
MATCH_FUNC(0x4092E0)
int C_vt61D1D8::MoveTo_4092E0(void* unit, float x, float y, float z)
{
    target2Id_1C = 1;
    int zone = ((V61D1D8Unit*)actor_08)->Zone_52BDB0((int)x, (int)y);
    float d = ((V61D1D8Unit*)actor_08)->Dist_52B510(x, y, ((V61D1D8Unit*)actor_08)->field_40);
    if (zone != -1 && ((V61D1D8Unit*)actor_08)->M_52BF20(zone, 2.0f) == 1 && d <= 2.0f) {
        targetX_20 = x;
        targetY_24 = y;
        targetZ_28 = z;
        SetState_4015F0(6);
        return 1;
    }
    if (x < 0.0 || y < 0.0)
        return 1;
    targetX_20 = x;
    targetY_24 = y;
    targetZ_28 = z;
    if (unit != actor_08)
        SetState_4015F0(0xb);
    else
        SetState_4015F0(4);
    return 1;
}

#ifndef MATCHED_NATIVE
// 0x4093F0 — slot: is the target reached? (no-target object done; else any
// tile in the unit's footprint grown by 2.0 lies in the target zone, or with
// no zone is terrain 2 or 4).
struct MapT4093F0 {
    char pad_00[8];
    int w_08;                     // +0x08
    int h_0c;                     // +0x0C
    char M_481740(int x, int y);
};
#include "engine-late/C_vt62D238.hpp"   // folded: M6213PlayerInfo, PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750, TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
class U4093F0 {
public:
    char pad_00[8];
    C_vt621200* master_08;           // +0x08
    C_vt622368* owner_0c;            // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    unsigned char Zone_52BDB0(int x, int y);
};
MATCH_FUNC(0x4093F0)
int C_vt61D1D8::Reached_4093F0()
{
    if (task_30 && task_30->terrain_0e == -1)
        return 1;
    U4093F0* u = ((U4093F0*)actor_08);
    C_vt621200* m = u->master_08;
    int x0 = (int)(u->x_38 - m->radius_x_34 - 2.0f);
    int y0 = (int)(u->y_3c - m->radius_y_38 - 2.0f);
    int x1 = (int)(m->radius_x_34 + u->x_38 + 2.0f);
    int y1 = (int)(u->y_3c + m->radius_y_38 + 2.0f);
    MapT4093F0* map = ((MapT4093F0*)u->owner_0c->world_8c->map_34);
    if (x0 < 0)
        x0 = 0;
    if (x1 >= map->w_08)
        x1 = map->w_08 - 1;
    if (y0 < 0)
        y0 = 0;
    if (y1 >= map->h_0c)
        y1 = map->h_0c - 1;
    int zone = M_409560();
    if (targetX_20 != -1.0f)
        zone = ((U4093F0*)actor_08)->Zone_52BDB0((int)targetX_20, (int)targetY_24);
    for (int y = y0; y <= y1; y++) {
        for (int x = x0; x <= x1; x++) {
            if (zone != -1) {
                if (((U4093F0*)actor_08)->Zone_52BDB0(x, y) == zone)
                    return 1;
            } else {
                if (map->M_481740(x, y) == 2)
                    return 1;
                if (map->M_481740(x, y) == 4)
                    return 1;
            }
        }
    }
    return 0;
}
#endif
