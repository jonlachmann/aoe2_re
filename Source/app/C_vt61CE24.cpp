#include "sim/C_vt62983C.hpp"
#include "C_vt61D4E8.hpp"
#include "sim/C_vt629C5C.hpp"
#include "sim/C_vt629B74.hpp"
#include "app/C_vt61D4A0.hpp"
#include "app/C_vt61D460.hpp"
#include "app/C_vt61D384.hpp"
#include "sim/C_vt627D4C.hpp"
#include "C_vt61D704.hpp"
#include "C_vt61D6C8.hpp"
#include "C_vt61CE24.hpp"
#include "globals.hpp"

extern float g_61c598;
extern float g_61c5a8;
extern float g_61c584;
extern float g_61C584;
extern void __stdcall sub_48CB50(int a1);
extern void __stdcall sub_48C860(void* a1);
extern void __cdecl sub_4BEBD0(void* a1, void* a2, int a3);

MATCH_FUNC(0x4079B0)
int C_vt61CE24::M_4079B0()
{
    if (this->sprite_10 != 0)
    {
        if (((T52B460Target*)this->master_08)->Method_52B460((int)this->sprite_10) <= this->world_z_40)
            return 1;
        return 0;
    }
    if (((T52B460Target*)this->master_08)->Method_52B510((int)this->inside_obj_20, (int)this->objects_24, this->screen_offset_28i) <= this->world_z_40)
        return 1;
    return 0;
}

MATCH_FUNC(0x407B50)
void C_vt61CE24::M_407B50(void* a1)
{
    int x = (int)this->world_y_alias_3c;
    int y = (int)this->world_x_38;
    ((T5DDB50Target*)*(void**)((char*)a1 + 0x88))->Hook_5DDB50(y, x);
}
#include "app/S40GetBulk.hpp"
#include "app/S40SetBulk.hpp"

// 0x410840 — install the vtable at 0x61D4E8 and forward to 0x4114F0.
extern void sub_4114F0();
#include "app/S410840.hpp"

// 0x4107F0 / 0x411980 / 0x4119E0 — AI module ctors: base 0x411450 with the
// module's name string and id (0x3ED / 0x3F0 / 0x3F1), then the derived vtable.
#include "app/C_vt61D604.hpp"
#include "matched_mem.h"
// (ctors declared in app/C_vt61D4E8.hpp, C_vt61D6C8.hpp, C_vt61D704.hpp)

// 0x4119D0 — install the vtable at 0x61D6C8 and forward to 0x4114F0.

// 0x411A30 — install the vtable at 0x61D704 and forward to 0x4114F0.

// 0x4089C0 — boolean test on the helper result through the pointer at +0x130.
#include "app/T4060A0.hpp"

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);






#include "app/C_vt61D604.hpp"

#include "app/C_vt61D6C8.hpp"

#include "app/C_vt61D704.hpp"

// 0x408C20 — one-argument call on the field at +0x130, zero when null.
class Tc4060B0 {
public:
    int HasActionType_4060B0(int a1);
};

// 0x408830 — conditional call on the object referenced at +0x130.
class T405F00 {
public:
    void Prepend_405F00(int a1);     // unresolved callee at 0x405F00
};

// 0x408880 — conditional call on the object referenced at +0x130.
class T405F50 {
public:
    void Append_405F50(int a1);     // unresolved callee at 0x405F50
};
MATCH_FUNC(0x407D30)
C_vt61CE24* C_vt61CE24::D_407D30(int flags)
{
    Dtor_407DC0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x407D50 — unit load ctor: base 0x48C0B0(fd, a2, 0), then the unit's own
// saved fields (0x407ED0) when a3 is set.
#include "app/T_407D50.hpp"
MATCH_FUNC(0x407D50)
T_407D50::T_407D50(int fd, int a2, int a3) : B407D50(fd, a2, 0)
{
    if (a3)
        Load_407ED0(fd, a2);
}
#endif

#ifndef MATCHED_NATIVE
// 0x407DC0 — unit destructor body: delete the +0x130 action list, then the
// base 0x48C1F0. Real C++ dtor (EH state 0), named by class suffix.
class L407DC0 {
public:
    virtual ~L407DC0();
};
class B407DC0 {
public:
    ~B407DC0();                   // 0x48C1F0
    virtual void V0();
};
class T_407DC0 : public B407DC0 {
public:
    ~T_407DC0();
    char pad_04[0x130 - 4];
    L407DC0* list_130;            // +0x130
};
MATCH_FUNC(0x407DC0)
T_407DC0::~T_407DC0()
{
    if (list_130) {
        delete list_130;
        list_130 = 0;
    }
}
#endif

void __cdecl sub_4BE980(int fd, char* buf, int n);
extern float g_6611fc;
// 0x407ED0 — vtable +0x22C: load from a saved game: base 0x48C430, the +0x12C
// byte, the +0x134 byte (data version >= 6.5), then a fresh action list.
MATCH_FUNC(0x407ED0)
int C_vt61CE24::Load_407ED0(int fd, int a2)
{
    Load_48C430(fd, a2);
    byte_4e = 0x28;
    sub_4BE980(fd, &byte_12c, 1);
    if (g_6611fc >= 6.5f)
        sub_4BE980(fd, &orders_134, 1);
    else
        orders_134 = 0;
    actions_130 = (T4058C0Target*)Make_407F50();
    actions_130->Load_4057F0(fd);
    return 1;
}

// 0x407F50 — vtable +0x32C: build the unit's action list.
MATCH_FUNC(0x407F50)
void* C_vt61CE24::Make_407F50()
{
    return new T4058C0Target(this);
}

// 0x408770 — vtable +0x30C: look up object type id in the unit's owner list
// (field_08 +0x474400); if the +0x130 list doesn't hold its class yet, add it
// and hand the new entry to slot +0x318.
class T408770Type {
public:
    char pad_00[6];
    short field_06;               // +0x06
};
class T408770Types {
public:
    T408770Type* Find_474400(short id);
};
class T408770List {
public:
    virtual void s00(); virtual void s04();
    virtual void* Add_08(T408770Type* t, int a, float b, float c, float d); // +0x08
    int Find_4060B0(int a1);
};
MATCH_FUNC(0x408770)
void C_vt61CE24::Attach_408770(short id)
{
    T408770Type* t = ((T408770Types*)master_08)->Find_474400(id);
    if (t && !((T408770List*)actions_130)->Find_4060B0(t->field_06)) {
        void* e = ((T408770List*)actions_130)->Add_08(t, 0, -1.0f, -1.0f, -1.0f);
        if (e)
            SetAction_408850(e);
    }
}

// 0x4087D0 — vtable +0x310: as 0x408770 but by type id (0x474430) and the
// id itself as the class key.
class T4087D0Types {
public:
    void* Find_474430(int id);
};
MATCH_FUNC(0x4087D0)
void C_vt61CE24::AttachById_4087D0(int a1)
{
    void* t = ((T4087D0Types*)master_08)->Find_474430(a1);
    if (t && !actions_130->Find_4060B0(a1)) {
        T61CE24Action* e = actions_130->Add_08(t, 0, -1.0f, -1.0f, -1.0f);
        if (e)
            SetAction_408850(e);
    }
}

MATCH_FUNC(0x408830)
void C_vt61CE24::M_408830(int a1)
{
    if (a1 != 0)
        ((T405F00*)this->actions_130)->Prepend_405F00(a1);
}
// 0x408850 — vtable +0x318: clear the +0x130 list, then add a1 when non-null.
MATCH_FUNC(0x408850)
void C_vt61CE24::SetAction_408850(void* a1)
{
    actions_130->Clear_4058C0();
    if (a1)
        ((T405F00*)actions_130)->Prepend_405F00((int)a1);
}
MATCH_FUNC(0x408880)
void C_vt61CE24::M_408880(int a1)
{
    if (a1 != 0)
        ((T405F50*)this->actions_130)->Append_405F50(a1);
}
// 0x4088A0 — vtable +0xB0: clear the +0x130 action list unless 0x4060F0 says
// it is busy.
MATCH_FUNC(0x4088A0)
void C_vt61CE24::StopActions_4088A0()
{
    if (!actions_130->IsBusy_4060F0())
        actions_130->Clear_4058C0();
}

// 0x408960 — vtable +0x4C: clear the actions, base 0x52A460, reset slot +0x318.
MATCH_FUNC(0x408960)
void C_vt61CE24::ChangeOwner_408960(C_vt622368* a1)
{
    StopActions_4088A0();
    ChangeOwner_52A460(a1);
    SetAction_408850(0);
}

// 0x408990 — vtable +0x60: update the action list (slot +0x18), then 0x48E8F0.
MATCH_FUNC(0x408990)
void C_vt61CE24::Retype_408990(int a1)
{
    actions_130->Update_18(a1);
    Change_48E8F0(a1);
}
MATCH_FUNC(0x4089C0)
bool C_vt61CE24::HasAction_4089C0()
{
    return ((T4060A0*)this->actions_130)->Other_4060A0() ? true : false;
}

// 0x4089E0 — vtable +0x1E4: the current action's type, -1 when none.
MATCH_FUNC(0x4089E0)
int C_vt61CE24::ActionType_4089E0()
{
    T61CE24Action* e = actions_130->Cur_406170();
    if (!e)
        return -1;
    return e->type_04;
}

// 0x408A00 — vtable +0x164: is the unit idle? With a resolved target (+0x78)
// its +0x33C must be -1; else the current action's state (+0x0C) is one of
// 0/1/2/3/13/14, or it is a targetless type 107 action at time -1.
struct T408A00Unit {
    char pad_00[0x33c];
    int field_33c;
};
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
struct T408A00Owner {
    char pad_00[0x8c];
    C_vt62D238* world_8c;
};
MATCH_FUNC(0x408A00)
bool C_vt61CE24::IsIdle_408A00()
{
    if (group_id_78 != -1) {
        T408A00Unit* u = ((T408A00Unit*)((T408A00Owner*)owner_int_0c)->world_8c->FindEffect_5EB0F0(group_id_78));
        if (u)
            return u->field_33c == -1 ? true : false;
    }
    T61CE24Action* e = actions_130->Cur_406170();
    if (e) {
        int s = e->byte_0c;
        if (s == 0 || s == 1 || s == 2 || s == 13 || s == 3 || s == 14)
            return 1;
        if (e->type_04 == 0x6b && !e->Target_4C() && e->Time_409DE0() == g_61c5a8)
            return 1;
        return 0;
    }
    return 1;
}
// 0x408A90 — vtable +0xD8: forward to slot +0x4C of the +0x130 list's current
// entry, zero when there is none.
class T408A90Entry {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void s10(); virtual void s11(); virtual void s12();
    virtual C_vt627094* V4C();    // +0x4C (the action's target: C_vt61D2C0::Target_409E20)
};
class T408A90List {
public:
    T408A90Entry* CurrentAction_406170();
};
MATCH_FUNC(0x408A90)
C_vt627094* C_vt61CE24::ActionTarget_408A90()
{
    T408A90Entry* e = ((T408A90List*)actions_130)->CurrentAction_406170();
    if (e)
        return e->V4C();
    return 0;
}

// 0x408B90 — vtable +0x150: the current entry's +0x0C byte when the +0x130
// list has one, else 0.
struct T408B90Entry {
    char pad_00[0xc];
    unsigned char byte_0c;        // +0x0C
};
MATCH_FUNC(0x408B90)
unsigned char C_vt61CE24::ActionState_408B90()
{
    if (((T4060A0*)actions_130)->Other_4060A0() == 1)
        return ((T408B90Entry*)((T408A90List*)actions_130)->CurrentAction_406170())->byte_0c;
    return 0;
}

// 0x408BD0 — vtable +0x20C: current action's state + type, 0 when none.
MATCH_FUNC(0x408BD0)
int C_vt61CE24::ActionKey_408BD0()
{
    int r = 0;
    if (actions_130) {
        T61CE24Action* e = actions_130->Cur_406170();
        if (e)
            r = e->byte_0c + e->type_04;
    }
    return r;
}

// 0x408C00 — vtable +0x244: current action's type, -1 when no list/action.
MATCH_FUNC(0x408C00)
int C_vt61CE24::CurActionType_408C00()
{
    if (!actions_130)
        return -1;
    T61CE24Action* e = actions_130->Cur_406170();
    if (!e)
        return -1;
    return e->type_04;
}

MATCH_FUNC(0x408C20)
int C_vt61CE24::HasActionType_408C20(int a1)
{
    if (this->actions_130)
        return ((Tc4060B0*)this->actions_130)->HasActionType_4060B0(a1);
    return 0;
}

// 0x408C40 — vtable +0x324: tell the unit AI (+0x6C) about an order of the
// given kind (pair of AI codes per kind), toward a target unit or a point.
MATCH_FUNC(0x408C40)
void C_vt61CE24::NotifyAI_408C40(int kind, C_vt61CE24* target, float x, float y, float z)
{
    if (!unit_ai_6c)
        return;
    int a = -1;
    int b = -1;
    switch (kind) {
    case 9: b = 0x258; a = 0x2bc; break;
    case 101: b = 0x25a; a = 0x2be; break;
    case 3: b = 0x269; a = 0x2cd; break;
    case 4: b = 0x25d; a = 0x2c1; break;
    case 5: b = 0x261; a = 0x2c5; break;
    case 1: b = 0x262; a = 0x2c6; break;
    case 110: b = 0x265; a = 0x2c9; break;
    case 12: b = 0x266; a = 0x2ca; break;
    case 111: b = 0x267; a = 0x2cb; break;
    case 104: b = 0x25c; a = 0x2c0; break;
    case 105: b = 0x25b; a = 0x2bf; break;
    case 106: b = 0x26a; a = 0x2ce; break;
    }
    unit_ai_6c->SetA_412BE0(a);
    unit_ai_6c->SetB_412BF0(b);
    if (target) {
        unit_ai_6c->Set_416DA0(target->id_04, *(short*)((char*)target->master_08 + 0x16), x, y, z);
        unit_ai_6c->Notify_4199C0(a, b, Position_407CB0(), target->id_04, target->Position_407CB0());
    } else {
        unit_ai_6c->Set_416DA0(-1, -1, x, y, z);
        Vector3 p;
        p.x = x;
        p.y = z;              // sic: the original passes (x, z, y)
        p.z = y;
        unit_ai_6c->Notify_4199C0(a, b, Position_407CB0(), -1, p);
    }
    unit_ai_6c->Flush_416ED0();
}

MATCH_FUNC(0x40C520)
char* S40GetBulk::Get_40C520()
{
    return (char*)this + 0x1f8;
}

MATCH_FUNC(0x40CBC0)
void S40SetBulk::SetInt_40CBC0(int v)
{
    *(int*)((char*)this + 0xf0) = v;
}
MATCH_FUNC(0x4107F0)
C_vt61D4E8* C_vt61D4E8::Init_4107F0(int a4, int player)
{
    Init_411450((char*)ADDR(0x64d3bc), 0x3ed, player, a4);
    vtbl_00 = (void*)0x61d4e8;
    return this;
}
MATCH_FUNC(0x410820)
C_vt61D4E8* C_vt61D4E8::D_410820(int flags)
{
    ((Td410840*)this)->Other_410840();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x410840)
void S410840::M_410840()
{
    *(void**)this = (void*)0x61D4E8;
    sub_4114F0();
}
MATCH_FUNC(0x411430)
C_vt61D608* C_vt61D608::D_411430(int flags)
{
    (this)->Dtor_4114F0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x411980)
C_vt61D6C8* C_vt61D6C8::Init_411980(int a4, int player)
{
    Init_411450((char*)ADDR(0x64d46c), 0x3f0, player, a4);
    vtbl_00 = (void*)0x61d6c8;
    return this;
}
MATCH_FUNC(0x4119B0)
C_vt61D6C8* C_vt61D6C8::D_4119B0(int flags)
{
    (this)->M_4119D0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x4119D0)
void C_vt61D6C8::M_4119D0()
{
    *(void**)this = (void*)0x61D6C8;
    sub_4114F0();
}
MATCH_FUNC(0x4119E0)
C_vt61D704* C_vt61D704::Init_4119E0(int a4, int player)
{
    Init_411450((char*)ADDR(0x64d478), 0x3f1, player, a4);
    vtbl_00 = (void*)0x61d704;
    return this;
}
MATCH_FUNC(0x411A10)
C_vt61D704* C_vt61D704::D_411A10(int flags)
{
    (this)->M_411A30();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x411A30)
void C_vt61D704::M_411A30()
{
    *(void**)this = (void*)0x61D704;
    sub_4114F0();
}

MATCH_FUNC(0x407FD0)
void C_vt61CE24::Save_407FD0(void* a1)
{
    sub_48C860(a1);
    sub_4BEBD0(a1, &this->byte_12c, 1);
    sub_4BEBD0(a1, &this->orders_134, 1);
    ((T4058C0Target*)this->actions_130)->Method_405880(a1);
}

MATCH_FUNC(0x407E30)
void C_vt61CE24::Destroy_407E30()
{
    if (this->actions_130 != 0)
        this->actions_130->Clear_4058C0();
    this->C_vt627094::Destroy_526CA0();
}

MATCH_FUNC(0x407FB0)
void C_vt61CE24::Relink_407FB0()
{
    this->Relink_529AF0();
    this->actions_130->Clear_405860();
}

MATCH_FUNC(0x408010)
void C_vt61CE24::SetType_408010(C_vt621200* a1)
{
    sub_48CB50((int)a1);
    this->actions_130->Clear_4058C0();
}

MATCH_FUNC(0x408030)
void C_vt61CE24::Kill_408030()
{
    this->actions_130->Clear_4058C0();
    this->Kill_52A990();
}

MATCH_FUNC(0x407E80)
int C_vt61CE24::Init_407E80(int a1, int a2, int a3, int a4, int a5)
{
    C_vt61CE24::Init_48C330(a1, a2, a3, a4, a5);
    this->byte_4e = 0x28;
    this->byte_12c = 0;
    this->actions_130 = (T4058C0Target*)this->Make_407F50();
    this->orders_134 = 0;
    return 1;
}

MATCH_FUNC(0x408060)
void C_vt61CE24::OrderTask_408060(void* a1, float a2, float a3, float a4)
{
    if (a1 != (void*)this)
    {
        Order_408370(a1, a2, a3, a4, 0, -1);
        this->orders_134++;
    }
}

#ifndef MATCHED_NATIVE
// Actions queued by 0x408200 (both 0x44 bytes): 0x407460 move to an object,
// 0x4073F0 move to a point.
class N61CE24MoveObj {
public:
    N61CE24MoveObj(C_vt61CE24* unit, C_vt61CE24* target, int a3, int a4);
    char pad_00[0x44];
};
class N61CE24MovePt {
public:
    N61CE24MovePt(C_vt61CE24* unit, float x, float y, float z, int a5, int a6);
    char pad_00[0x44];
};
#endif

// 0x408200 — vtable +0xA8: order a move to a target unit or a point. Returns
// 1 when the action list already holds it; else queues a new move action,
// notifies the unit AI and bumps the order counter.
MATCH_FUNC(0x408200)
char C_vt61CE24::MoveTo_408200(C_vt61CE24* target, float x, float y, float z)
{
#ifndef MATCHED_NATIVE
    if (target != this) {
        if (actions_130->Find_406110(target, x, y, z))
            return 1;
        void* a;
        if (target)
            a = new N61CE24MoveObj(this, target, 0, 0);
        else
            a = new N61CE24MovePt(this, x, y, z, 0, 0);
        if (unit_ai_6c) {
            unit_ai_6c->SetA_412BE0(0x2c6);
            unit_ai_6c->SetB_412BF0(0x262);
            if (target)
                unit_ai_6c->Set_416DA0(target->id_04, *(short*)((char*)target->master_08 + 0x16), x, y, z);
            else
                unit_ai_6c->Set_416DA0(-1, -1, x, y, z);
        }
        if (a)
            SetAction_408850(a);
        orders_134++;
    }
#endif
    return 0;
}

// 0x408330 — vtable +0xAC: 0x408060 with mode 1.
MATCH_FUNC(0x408330)
void C_vt61CE24::OrderTaskMode1_408330(void* a1, float a2, float a3, float a4)
{
    if (a1 != (void*)this)
    {
        Order_408370(a1, a2, a3, a4, 1, -1);
        this->orders_134++;
    }
}

// 0x408370 — vtable +0x308: order this unit at a target unit / point. Ask the
// unit type's task maker (+0xF8 slot +0x04) for a task; when it has none (or
// only type 7), try the owner's other unit types of the same class (+0x16,
// +0x04, +0x10C) and switch to the first giving a different task. Then
// retarget the current action, queue a new one for the task, or fall back to
// a plain move (0x408200) when the type has a range (+0xC4).
struct T408370Task { char pad_00[6]; short type_06; };
class T408370Master;
class T408370Maker {
public:
    virtual void s00();
    virtual T408370Task* Make_04(C_vt61CE24* u, T408370Master* m, void* target,
                                 float x, float y, float z, int a6, int zero);
};
class T408370Master {
public:
    char pad_00[4];
    char b_04;                    // +0x04
    char pad_05[0x16 - 5];
    short id_16;                  // +0x16 class
    char pad_18[0xc4 - 0x18];
    float range_c4;               // +0xC4
    char pad_c8[0xf8 - 0xc8];
    T408370Maker* maker_f8;       // +0xF8
    char pad_fc[0x10c - 0xfc];
    char b_10c;                   // +0x10C
};
struct T408370Owner {
    char pad_00[0x70];
    int count_70;                 // +0x70
    T408370Master** types_74;     // +0x74
};
MATCH_FUNC(0x408370)
void C_vt61CE24::Order_408370(void* a1, float a2, float a3, float a4, int a5, int a6)
{
    C_vt61CE24* target = (C_vt61CE24*)a1;
    if (target == this)
        return;
    T408370Task* task = ((T408370Master*)master_08)->maker_f8->Make_04(this, (T408370Master*)master_08, target, a2, a3, a4, a6, 0);
    if (!task || task->type_06 == 7) {
        T408370Task* first = task;
        if (((T408370Master*)master_08)->b_10c) {
            for (int i = 0; i < ((T408370Owner*)owner_int_0c)->count_70; i++) {
                T408370Master* o = ((T408370Owner*)owner_int_0c)->types_74[i];
                if (o && o->id_16 == ((T408370Master*)master_08)->id_16 && o->b_04 == ((T408370Master*)master_08)->b_04
                    && o->b_10c == ((T408370Master*)master_08)->b_10c) {
                    task = o->maker_f8->Make_04(this, (T408370Master*)master_08, target, a2, a3, a4, a6, 0);
                    if (task && (!first || first->type_06 != task->type_06)) {
                        SetType_408010((C_vt621200*)o);
                        break;
                    }
                }
            }
        }
        if (!task)
            task = first;
    }
    if (!task && (short)a6 != -1)
        return;
    void* cur = actions_130->CurrentTask_4061B0();
    int done = 0;
    if (cur && task == cur) {
        if (actions_130->Can_406140(target, a2, a3, a4)) {
            NotifyAI_408C40(actions_130->Cur_406170()->GetType_18(), target, a2, a3, a4);
            done = 1;
        }
    }
    if (actions_130->State_4060A0() == 1
        && actions_130->Cur_406170()->Target_4C() == target
        && actions_130->Cur_406170()->GetType_18() == 9
        && actions_130->Cur_406170()->Retarget_34(target, a2, a3, a4)) {
        NotifyAI_408C40(actions_130->Cur_406170()->GetType_18(), target, a2, a3, a4);
        return;
    }
    if (done)
        return;
    if (task) {
        T61CE24Action* a = actions_130->Add_08(task, target, a2, a3, a4);
        if (a) {
            NotifyAI_408C40(a->GetType_18(), target, a2, a3, a4);
            SetAction_408850(a);
            return;
        }
    }
    if (((T408370Master*)master_08)->range_c4 > g_61c584) {
        NotifyAI_408C40(1, target, a2, a3, a4);
        MoveTo_408200(target, a2, a3, a4);
    }
}

struct T4080A0Diplo {
    char pad_00[0x70];
    float f70;                    // +0x70
};
struct T4080A0Owner {
    char pad_00[0xa8];
    T4080A0Diplo* f_a8;           // +0xA8
};
struct T4080A0Task {
    char pad_00[6];
    short type_06;                // +0x06
    char pad_08[0x24 - 8];
    float f24;                    // +0x24
};
// 0x4080A0 — vtable +0xA4: task type this unit would get for a target/point
// (trying the owner's other unit types of the same class), and its range.
MATCH_FUNC(0x4080A0)
int C_vt61CE24::TaskType_4080A0(void* a1, float a2, float a3, float a4, float* a5)
{
    *a5 = 0;
    if (a1 != (void*)this) {
        T4080A0Task* task = (T4080A0Task*)((T408370Master*)master_08)->maker_f8->Make_04(this, (T408370Master*)master_08, a1, a2, a3, a4, -1, 0);
        if (!task && ((T408370Master*)master_08)->b_10c) {
            for (int i = 0; i < ((T408370Owner*)owner_int_0c)->count_70; i++) {
                T408370Master* o = ((T408370Owner*)owner_int_0c)->types_74[i];
                if (o && o->id_16 == ((T408370Master*)master_08)->id_16 && o->b_04 == ((T408370Master*)master_08)->b_04
                    && o->b_10c == ((T408370Master*)master_08)->b_10c) {
                    task = (T4080A0Task*)o->maker_f8->Make_04(this, (T408370Master*)master_08, a1, a2, a3, a4, -1, 0);
                    if (task)
                        break;
                }
            }
        }
        if (task) {
            if (task->type_06 == 0x68) {
                short c = ((T408370Master*)((C_vt61CE24*)a1)->master_08)->id_16;
                if ((c == 3 || c == 0x34) && ((T4080A0Owner*)owner_int_0c)->f_a8->f70 <= g_61c598) {
                    *a5 = 1.0f;
                    return task->type_06;
                }
                *a5 = F_474800();
                return task->type_06;
            }
            *a5 = task->f24;
            return task->type_06;
        }
    }
    return -1;
}

// 0x408680 — vtable +0xC8: the unit type (this one or another of the owner's
// types of the same class) that has a task for the target/point.
MATCH_FUNC(0x408680)
void* C_vt61CE24::TaskMaster_408680(void* a1, float a2, float a3, float a4)
{
    if (a1 != (void*)this && ((T408370Master*)master_08)->b_10c) {
        if (((T408370Master*)master_08)->maker_f8->Make_04(this, (T408370Master*)master_08, a1, a2, a3, a4, -1, 0))
            return master_08;
        if (((T408370Master*)master_08)->b_10c) {
            for (int i = 0; i < ((T408370Owner*)owner_int_0c)->count_70; i++) {
                T408370Master* o = ((T408370Owner*)owner_int_0c)->types_74[i];
                if (o && o->id_16 == ((T408370Master*)master_08)->id_16 && o->b_04 == ((T408370Master*)master_08)->b_04
                    && o->b_10c == ((T408370Master*)master_08)->b_10c) {
                    if (o->maker_f8->Make_04(this, (T408370Master*)master_08, a1, a2, a3, a4, -1, 0))
                        return o;
                }
            }
        }
    }
    return master_08;
}

// 0x408AB0 — vtable +0x320: make a task for the target/point, switching to
// another of the owner's unit types of the same class when this one has none.
MATCH_FUNC(0x408AB0)
void* C_vt61CE24::MakeTask_408AB0(void* a1, float a2, float a3, float a4, int a5)
{
    T408370Task* task = ((T408370Master*)master_08)->maker_f8->Make_04(this, (T408370Master*)master_08, a1, a2, a3, a4, a5, 0);
    if (!task && ((T408370Master*)master_08)->b_10c) {
        for (int i = 0; i < ((T408370Owner*)owner_int_0c)->count_70; i++) {
            T408370Master* o = ((T408370Owner*)owner_int_0c)->types_74[i];
            if (o && o->id_16 == ((T408370Master*)master_08)->id_16 && o->b_04 == ((T408370Master*)master_08)->b_04
                && o->b_10c == ((T408370Master*)master_08)->b_10c) {
                task = o->maker_f8->Make_04(this, (T408370Master*)master_08, a1, a2, a3, a4, -1, 0);
                if (task) {
                    SetType_408010((C_vt621200*)o);
                    break;
                }
            }
        }
    }
    return task;
}

MATCH_FUNC(0x407E50)
void C_vt61CE24::Reinit_407E50(int a1, int a2, int a3, int a4, int a5)
{
    this->Init_48C240(a1, a2, a3, a4, a5);
    this->byte_12c = 0;
}

#ifndef MATCHED_NATIVE
// 0x407AA0 — unit constructor: base 0x48BF30(a1..a5, 0), vtable 0x61CE24,
// and with a6 != 0 the 0x407E80 setup (a1..a5). Real C++ ctor (EH state 0).
class B407AA0 {
public:
    B407AA0(int a1, int a2, int a3, int a4, int a5, int a6);   // 0x48BF30
    ~B407AA0();
    virtual void V0();
};
class T_407AA0 : public B407AA0 {
public:
    T_407AA0(int a1, int a2, int a3, int a4, int a5, int a6);
    int M_407E80(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x407AA0)
T_407AA0::T_407AA0(int a1, int a2, int a3, int a4, int a5, int a6)
    : B407AA0(a1, a2, a3, a4, a5, 0)
{
    if (a6)
        M_407E80(a1, a2, a3, a4, a5);
}
#endif

MATCH_FUNC(0x407B30)
bool C_vt61CE24::M_407B30()
{
    return false;
}

MATCH_FUNC(0x407B40)
int C_vt61CE24::M_407B40()
{
    return 0;
}

MATCH_FUNC(0x407B80)
int C_vt61CE24::M_407B80(int unused)
{
    (void)unused;
    return 0;
}

MATCH_FUNC(0x407B90)
float C_vt61CE24::Get_407B90(int unused)
{
    (void)unused;
    return g_61c598;
}

MATCH_FUNC(0x407BA0)
int C_vt61CE24::M_407BA0()
{
    return -1;
}

MATCH_FUNC(0x407BB0)
float C_vt61CE24::Get_407BB0()
{
    return g_61c5a8;
}

MATCH_FUNC(0x407BC0)
bool C_vt61CE24::M_407BC0(int unused)
{
    (void)unused;
    return false;
}

MATCH_FUNC(0x407BD0)
bool C_vt61CE24::M_407BD0(int unused)
{
    (void)unused;
    return true;
}

MATCH_FUNC(0x407BE0)
bool C_vt61CE24::M_407BE0()
{
    return true;
}

MATCH_FUNC(0x407BF0)
void C_vt61CE24::M_407BF0(int a, int b, int c, int d, int e, int f)
{
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f;
}

MATCH_FUNC(0x407C30)
int C_vt61CE24::M_407C30(float a, float b, float c, float d, int e, int f)
{
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f;
    return 0;
}

MATCH_FUNC(0x407C50)
void C_vt61CE24::M_407C50(int unused)
{
    (void)unused;
}

MATCH_FUNC(0x407C60)
int C_vt61CE24::M_407C60(int unused)
{
    (void)unused;
    return -1;
}

MATCH_FUNC(0x407C70)
float C_vt61CE24::Get_407C70()
{
    return field_A4;
}

MATCH_FUNC(0x407C80)
float C_vt61CE24::Angle_407C80()
{
    return angle_B8;
}

MATCH_FUNC(0x407C90)
void C_vt61CE24::ResetWaypoints_407C90()
{
    waypointCount_DC = 0;
}

MATCH_FUNC(0x407CA0)
int C_vt61CE24::WaypointCount_407CA0()
{
    return waypointCount_DC;
}

MATCH_FUNC(0x407CB0)
S407CB0Vec3 C_vt61CE24::Position_407CB0()
{
    return position_E4;
}

MATCH_FUNC(0x407CE0)
int C_vt61CE24::GetPath_407CE0()
{
    return (int)path_108;
}

MATCH_FUNC(0x407CF0)
int C_vt61CE24::MoveTime_407CF0()
{
    return moveTime_114;
}

MATCH_FUNC(0x407D00)
S407CB0Vec3 C_vt61CE24::Forward_407D00()
{
    return forward_F0;
}

MATCH_FUNC(0x408650)
void C_vt61CE24::M_408650(int unused)
{
    (void)unused;
}

MATCH_FUNC(0x408660)
void C_vt61CE24::Wrap_408660()
{
    ((S408660Target*)master_08)->Vat_30(owner_int_0c);
}

MATCH_FUNC(0x408670)
void C_vt61CE24::Wrap_408670()
{
    ((S408660Target*)master_08)->Vat_34(owner_int_0c);
}

// 0x4088C0 — update override: base update 0x48D490, then drive the attached
// action list at +0x130 by state (+0x48), then 0x48D550.
MATCH_FUNC(0x4088C0)
unsigned char C_vt61CE24::Update_4088C0()
{
    unsigned char r = Update_48D490();
    if (state_48 > 2) {
        if (actions_130->head_08)
            actions_130->Clear_4058C0();
    } else if (!actions_130->head_08) {
        if (state_48 == 2) {
            short id = *(short*)((char*)master_08 + 0xfc);
            if (id != -1)
                Attach_408770(id);
        }
    } else if (inside_obj_20) {
        actions_130->Vt_0C();
    } else {
        unsigned char s = actions_130->State_10();
        if (s == 3 || s == 1)
            actions_130->PopFront_405FD0();
    }
    Post_48D550();
    return r;
}

MATCH_FUNC(0x408BC0)
float C_vt61CE24::Get_408BC0()
{
    return *(float*)((char*)master_08 + 0x100);
}

MATCH_FUNC(0x41A0A0)
float C_vt61CE24::Get_41A0A0(float a, float b, float c, float d)
{
    (void)a; (void)b; (void)c; (void)d;
    return g_61c584;
}

MATCH_FUNC(0x41A410)
char C_vt61CE24::Dec_41A410(C_vt627094* worker)
{
    (void)worker;
    unsigned char result = this->worker_num_4f;
    if (result > 0) {
        result = --result;
        this->worker_num_4f = result;
    }
    return (char)result;
}

MATCH_FUNC(0x4747F0)
float C_vt61CE24::Get_4747F0(int unused)
{
    (void)unused;
    return g_61c584;
}

MATCH_FUNC(0x474800)
float C_vt61CE24::Get_474800()
{
    return g_61c584;
}

// 0x48C330 — vtable +0x300: init (0x492210 reset, base init 0x41A210), then
// a random facing angle field_B8 for multi-facing graphics, wrapped to [0, 2pi].
// Matched with Scripts/permute (inlined temporary n; re-read
// ((T48C330Gfx*)sprite_10)->field_60 twice).
struct T48C330Gfx {
    char pad_00[0x60];
    short field_60;               // +0x60 facing count
    char pad_62[0x70 - 0x62];
    unsigned char field_70;       // +0x70 flags
};
extern "C" int __cdecl rand_5FCA45();
extern double g_621d30;
extern float g_62117c;
MATCH_FUNC(0x48C330)
int C_vt61CE24::Init_48C330(int a1, int a2, int a3, int a4, int a5)
{
    Reset_492210();
    Init_41A210(a1, a2, a3, a4, a5);
    byte_4e = 0x1e;
    T48C330Gfx* g = (T48C330Gfx*)sprite_10;
    if (g && (g->field_70 & 2) && g->field_60 > 1) {
        angle_B8 = (float)((rand_5FCA45() * ((T48C330Gfx*)sprite_10)->field_60 / 0x7fff) * (g_621d30 / ((T48C330Gfx*)sprite_10)->field_60));
        if (angle_B8 < g_61C584)
            angle_B8 += g_62117c;
        else if (angle_B8 > g_62117c)
            angle_B8 -= g_62117c;
    }
    SyncFacing_48CE80();
    return 1;
}

// 0x48C430 — vtable load slot (base load of the 0x48C860 save): reset via
// 0x492340, base load 0x41A280, +0x4E = 0x1E, the movement fields, the +0x108
// path chain (each node new'd and loaded through 0x4A6C90, linked in front),
// the +0x10C path and +0x110 mover (presence flags, version >= 10.1), the
// three vectors, +0x114, the +0xD8 record array (grown by 0x48E4F0) and the
// version-gated +0x118/+0x11C/+0x128 fields. Returns 0 when an allocation fails.
struct T48C860Vec {
    float x, y, z;
    T48C860Vec() : x(0), y(0), z(0) {}
};
class T48C860Path {
public:
    char pad_00[4];
    T48C860Path* next_04;         // +0x04
    char pad_08[0x34 - 8];
    T48C860Path();                // 0x4A6930
    void Load_4A6C90(int fd);
    void Save_4A6BF0(void* fd);
};
class T48C860Mover {
public:
    T48C860Vec vel;               // +0x00
    T48C860Vec acc;               // +0x0C
    T48C860Mover();               // 0x4A68A0
};
MATCH_FUNC(0x48C430)
int C_vt61CE24::Load_48C430(int fd, int a2)
{
    Reset_492340(fd);
    Load_41A280(fd, a2);
    byte_4e = 0x1e;
    sub_4BE980(fd, (char*)&trailRemainder_A8, 4);
    sub_4BE980(fd, (char*)&field_AC, 4);
    sub_4BE980(fd, (char*)&field_B0, 4);
    sub_4BE980(fd, (char*)&field_B4, 4);
    sub_4BE980(fd, (char*)&angle_B8, 4);
    sub_4BE980(fd, (char*)&turnTime_BC, 4);
    sub_4BE980(fd, (char*)&field_C4, 4);
    sub_4BE980(fd, (char*)&field_C8, 4);
    sub_4BE980(fd, (char*)&field_CC, 4);
    sub_4BE980(fd, (char*)&field_D0, 4);
    sub_4BE980(fd, (char*)&byte_D4, 1);
    sub_4BE980(fd, &byte_D5, 1);
    if (g_6611fc >= 9.58f)
        sub_4BE980(fd, &onGround_C0, 1);
    int n;
    T48C860Path* prev = 0;
    sub_4BE980(fd, (char*)&n, 4);
    for (int i = 0; i < n; i++) {
        T48C860Path* p = new T48C860Path();
        if (!p)
            return 0;
        p->Load_4A6C90(fd);
        p->next_04 = prev;
        prev = p;
    }
    path_108 = prev;
    if (g_6611fc >= 10.1f) {
        int has;
        sub_4BE980(fd, (char*)&has, 4);
        if (has == 1) {
            pendingPath_10C = new T48C860Path();
            if (!pendingPath_10C)
                return 0;
            ((T48C860Path*)pendingPath_10C)->Load_4A6C90(fd);
        }
    }
    int has2;
    T48C860Vec v;
    sub_4BE980(fd, (char*)&has2, 4);
    if (has2 == 1) {
        mover_110 = new T48C860Mover();
        if (!mover_110)
            return 0;
        sub_4BE980(fd, (char*)&v, 12);
        ((T48C860Mover*)mover_110)->vel = v;
        sub_4BE980(fd, (char*)&v, 12);
        ((T48C860Mover*)mover_110)->acc = v;
    }
    sub_4BE980(fd, (char*)&position_E4, 12);
    sub_4BE980(fd, (char*)&forward_F0, 12);
    sub_4BE980(fd, (char*)&side_FC, 12);
    sub_4BE980(fd, (char*)&moveTime_114, 4);
    int cnt;
    sub_4BE980(fd, (char*)&cnt, 4);
    if (cnt > 0) {
        if (!GrowWaypoints_48E4F0(cnt))
            return 0;
        for (int j = 0; j < cnt; j++) {
            sub_4BE980(fd, (char*)&v, 12);
            ((T48C860Vec*)waypoints_D8)[j] = v;
        }
    }
    waypointCount_DC = cnt;
    if (g_6611fc >= 10.05f) {
        sub_4BE980(fd, (char*)&field_118, 4);
        sub_4BE980(fd, field_11C, 12);
        if (g_6611fc >= 10.06f)
            sub_4BE980(fd, (char*)&field_128, 4);
        else
            field_128 = 0;
    } else {
        field_118 = 0;
        field_128 = 0;
    }
    if (g_6611fc == 10.64f) {
        int tmp;
        sub_4BE980(fd, (char*)&tmp, 4);
    }
    return 1;
}

// 0x48C860 — vtable save slot: the base save 0x41A3B0, the movement fields
// +0xA8..+0xD5/+0xC0, the +0x108 path chain (count, then each node through
// 0x4A6BF0, last first), the +0x10C path and +0x110 mover (presence flags),
// the three +0xE4/+0xF0/+0xFC vectors, +0x114, the +0xD8 record array
// (+0xDC count, 12 bytes each), +0x118, +0x11C and +0x128.
MATCH_FUNC(0x48C860)
void C_vt61CE24::Save_48C860(void* fd)
{
    Base_41A3B0(fd);
    sub_4BEBD0(fd, &trailRemainder_A8, 4);
    sub_4BEBD0(fd, &field_AC, 4);
    sub_4BEBD0(fd, &field_B0, 4);
    sub_4BEBD0(fd, &field_B4, 4);
    sub_4BEBD0(fd, &angle_B8, 4);
    sub_4BEBD0(fd, &turnTime_BC, 4);
    sub_4BEBD0(fd, &field_C4, 4);
    sub_4BEBD0(fd, &field_C8, 4);
    sub_4BEBD0(fd, &field_CC, 4);
    sub_4BEBD0(fd, &field_D0, 4);
    sub_4BEBD0(fd, (char*)&byte_D4, 1);
    sub_4BEBD0(fd, &byte_D5, 1);
    sub_4BEBD0(fd, &onGround_C0, 1);
    int n = 0;
    T48C860Path* p = (T48C860Path*)path_108;
    while (p) {
        p = p->next_04;
        n++;
    }
    sub_4BEBD0(fd, &n, 4);
    for (int i = 0; i < n; i++) {
        T48C860Path* q = (T48C860Path*)path_108;
        for (int k = n - i - 1; k > 0; k--)
            q = q->next_04;
        q->Save_4A6BF0(fd);
    }
    int has = pendingPath_10C != 0;
    sub_4BEBD0(fd, &has, 4);
    if (has == 1)
        ((T48C860Path*)pendingPath_10C)->Save_4A6BF0(fd);
    int has2 = mover_110 != 0;
    sub_4BEBD0(fd, &has2, 4);
    if (has2 == 1) {
        sub_4BEBD0(fd, mover_110, 12);
        sub_4BEBD0(fd, (char*)mover_110 + 12, 12);
    }
    sub_4BEBD0(fd, (char*)&position_E4, 12);
    sub_4BEBD0(fd, (char*)&forward_F0, 12);
    sub_4BEBD0(fd, (char*)&side_FC, 12);
    sub_4BEBD0(fd, &moveTime_114, 4);
    sub_4BEBD0(fd, &waypointCount_DC, 4);
    for (int j = 0; j < waypointCount_DC; j++)
        sub_4BEBD0(fd, (char*)waypoints_D8 + j * 12, 12);
    sub_4BEBD0(fd, &field_118, 4);
    sub_4BEBD0(fd, field_11C, 12);
    sub_4BEBD0(fd, &field_128, 4);
}

// 0x48CAE0 — vtable +0x40: set the graphic (null = the unit's default at
// [+0x08]+0x18), remembering the previous one, then resync the facing.
struct T48CAE0Unit {
    char pad_00[0x18];
    void* field_18;               // +0x18 default graphic
};
MATCH_FUNC(0x48CAE0)
void C_vt61CE24::SetGraphic_48CAE0(void* p)
{
    if (!p)
        p = ((T48CAE0Unit*)master_08)->field_18;
    if (sprite_10 != p) {
        old_sprite_14 = sprite_10;
        C_vt627094::SetGraphic_52A380((int)p);
        SyncFacing_48CE80();
    }
}

// 0x48CB20 — vtable +0xC4: base 0x529AB0; a resulting unit of type class
// >= 30 gets this unit's +0xB8 through its slot +0xC0.
struct T48CB20Proto {
    char pad_00[4];
    unsigned char type_04;
};
MATCH_FUNC(0x48CB20)
void* C_vt61CE24::Corpse_48CB20()
{
    C_vt61CE24* u = (C_vt61CE24*)C_vt627094::Corpse_529AB0();
    if (u && ((T48CB20Proto*)u->master_08)->type_04 >= 30)
        u->SetAngle_48D470(*(void**)&angle_B8);
    return u;
}

MATCH_FUNC(0x48CB90)
unsigned char C_vt61CE24::M_48CB90()
{
    if (field_A4 > g_61C584)
        return 1;
    return 0;
}

MATCH_FUNC(0x48CBB0)
void C_vt61CE24::Set_48CBB0()
{
    field_A4 = 0.0f;
}

// 0x48CBC0 — facing delta in facing units: angle of (t - this) [or the given
// point] normalized into (-pi,pi] after subtracting the current facing +0xB8,
// scaled by the type's facing count (min 8) and 1/(2*pi).
extern float g_621404;
extern float g_621d4c;
extern float g_621d48;
MATCH_FUNC(0x48CBC0)
float C_vt61CE24::Diff_48CBC0(C_vt61CE24* t, float x, float y)
{
    int n;
    float dx, dy;
    float a;
    if (sprite_10 != 0)
    {
        n = ((T48C330Gfx*)sprite_10)->field_60;
        if (n < 8)
            n = 8;
    }
    else
        n = 8;
    if (sprite_10 == 0 || ((T48C330Gfx*)sprite_10)->field_60 <= 0)
        return 0.0f;
    if (t != 0)
    {
        dx = t->world_x_38 - world_x_38;
        dy = t->world_y_alias_3c;
    }
    else
    {
        dx = x - world_x_38;
        dy = y;
    }
    dy -= world_y_alias_3c;
    a = (float)atan2(dy, dx);
    if (a < g_61c584)
        a += g_62117c;
    a -= angle_B8;
    if (a > g_621404)
        a -= g_62117c;
    if (a < g_621d4c)
        a += g_62117c;
    return a * n * g_621d48;
}

// 0x48CC70 — vtable +0x2F0: turn toward a unit / point. True when already
// facing it (delta within [c5a4, c588]). With no turn rate (type +0xD0) snap
// to it; else turn one facing step per rate interval of world time.
// Remaining diff (x87 scheduling only): snap path, the original stores +0xB8
// after the < 0 compare (fcom; fst) with no fxch; step path, it computes the
// step once before the d < 0 branch (fsubr/fadd [+0xB8]) and hoists the
// fld +0xB8 shared by the wrap arms. Tried: a double step local, a float
// temp for the snap value, field = field + c / c + field forms.
// W6-3: `double d` fixes the snap-path fxch and the step block shape but turns
// every d compare into `fcom qword` (original: dword), so d is a float the
// original keeps on the x87 stack; (c / n) * d order, float-global compares
// and a double step local before the branch did not close it either.
// W8 (float d): (c/n)*d, a separate d2 for the second Diff, a ternary
// `angle = d < 0 ? angle - c/n : angle + c/n` keep the fxch and the per-arm
// step; float/double step locals spill d to memory. Park.
struct T48CC70Gfx { char pad_00[0x60]; short field_60; };
struct T48CC70Type { char pad_00[0xd0]; float rate_d0; };
struct T48CC70Owner { char pad_00[0x8c]; C_vt62D238* world_8c; };
extern float g_61c588;
extern float g_61c5a4;
extern float g_61e158;
extern double g_621d30;
extern float g_62117c;
// Bucket X87 (docs/wip_analysis.md). Scripts/permute.py: no exact form.
WIP_FUNC(0x48CC70)
bool C_vt61CE24::Turn_48CC70(C_vt61CE24* t, float x, float y)
{
    int n;
    if (!sprite_10 || (n = ((T48CC70Gfx*)sprite_10)->field_60) < 8)
        n = 8;
    float d = Diff_48CBC0(t, x, y);
    if (d <= 0.5f && d >= -0.5f)
        return 1;
    T48CC70Type* type = (T48CC70Type*)master_08;
    if (type->rate_d0 == 0.0f) {
        angle_B8 += d * (6.2831853 / n);
        if (angle_B8 < 0.0f) {
            angle_B8 += 6.2831855f;
            SyncFacing_48CE80();
            return 1;
        }
        if (angle_B8 > 6.2831855f) {
            angle_B8 -= 6.2831855f;
            SyncFacing_48CE80();
            return 1;
        }
        SyncFacing_48CE80();
        return 1;
    }
    float now = (float)((T48CC70Owner*)owner_int_0c)->world_8c->world_time_10 * 0.001f;
    if (now - turnTime_BC < type->rate_d0)
        return 0;
    if (d < 0.0f)
        angle_B8 -= 6.2831853 / n;
    else
        angle_B8 += 6.2831853 / n;
    if (angle_B8 < 0.0f)
        angle_B8 += 6.2831855f;
    else if (angle_B8 > 6.2831855f)
        angle_B8 -= 6.2831855f;
    SyncFacing_48CE80();
    turnTime_BC = now;
    d = Diff_48CBC0(t, x, y);
    if (d <= 0.5f && d >= -0.5f)
        return 1;
    return 0;
}

// 0x48CE80 — vtable +0x2F4: derive the facing index from the facing angle
// field_B8 for the graphic's facing count (min 8); 0 without a graphic.
struct T48CE80Gfx {
    char pad_00[0x60];
    short field_60;               // +0x60 facing count
};
extern float g_620b10;
extern float g_621d48;
extern float g_61c588;
MATCH_FUNC(0x48CE80)
void C_vt61CE24::SyncFacing_48CE80()
{
    T48CE80Gfx* g = (T48CE80Gfx*)sprite_10;
    int n;
    if (g != 0 && (n = g->field_60) >= 8)
        ;
    else
        n = 8;
    if (g != 0 && g->field_60 > 0) {
        float fn = (float)n;
        float v = (angle_B8 - g_620b10) * fn;
        v = v * g_621d48 + g_61c588;
        if (v < g_61C584)
            v += fn;
        SetFacing_52C200((int)v);
    } else {
        SetFacing_52C200(0);
    }
}

#define UNIT ((T48CF00Unit*)master_08)
#define OWNER ((T48CF00Owner*)owner_int_0c)

// Move override: lay a trail of effects (mode 1: one at the old spot, mode 2:
// one every field_dc along the path, carrying the remainder in field_A8),
// keep the unit inside the map border, call the base move, then play the
// terrain footstep sounds when the tile's terrain changes or the unit crosses
// a sound-grid cell, and remember the last position in vec_E4 (x, z, y).
// Remaining diff: the int temp of (float)n lands in fn's slot ([1c]) instead
// of pz's ([28]), and from the same-terrain block on the scratch registers are
// rotated (eax/ecx/edx), costing one byte; statement-order and CSE variants
// fix one or the other, not both. Also tried: (float)i, `float fn = n`, fn
// declared before/between px/py/pz/i.
// W8: snd[newT].field_08/field_0c without the `e` local fixes the scratch
// rotation (97 -> 13): `e` was coloured globally, so the round-robin cursor
// was one pick behind. Left: (1) the snd[newT] CSE coalesces into snd's ebp
// (`add ebp,eax`; orig `add eax,ebp`), (2) the (float)n int temp shares fn's
// slot, not pz's: declaring fn before px/py/pz fixes the slot but rotates the
// px/py/pz loads (eax must stay busy with n there); 6 orders of fn/i/px/py/pz.
// W11: opdump5 already lists the add as (shl temp, snd); the `add ebp,eax` is
// RA coalescing the result into dying snd, not operand order. snd's id moved
// to 5 (early `snd = 0`), `snd += newT`: no change.
// Bucket RA-SPILL (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// Parked 2026-12-16: 2 diff, int temp of (float)i spills to fn slot [esp+1c] not pz slot [esp+28]; fn/i/px/py/pz decl/assign orders tried (fn before px fixes slot but rotates px/py/pz loads).
WIP_FUNC(0x48CF00)
float C_vt61CE24::SetLocation_48CF00(float x, float y, float z)
{
    if (UNIT->trailMode_D8 != 0 && unit_tile_1c != 0 && UNIT->trailGraphic_D6 != -1) {
        T48CF00Graphic* g = OWNER->field_74[UNIT->trailGraphic_D6];
        if (g != 0) {
                switch (UNIT->trailMode_D8) {
                case 1:
                    OWNER->field_8c->field_70->Add_524420(g->field_18, world_x_38, world_y_alias_3c, world_z_40, byte_35, 0, -1);
                    break;
                case 2: {
                    float dx = x - world_x_38;
                    float dy = y - world_y_alias_3c;
                    float dz = z - world_z_40;
                    float dist = (float)sqrt(dx * dx + dy * dy + dz * dz) + trailRemainder_A8;
                    short n = (short)(dist / UNIT->trailSpacing_DC);
                    if (n > 0) {
                        float px = world_x_38;
                        float py = world_y_alias_3c;
                        float pz = world_z_40;
                        int i = n;
                        float fn = (float)n;
                        dx = dx / fn;
                        dy = dy / fn;
                        dz = dz / fn;
                        do {
                            OWNER->field_8c->field_70->Add_524420(g->field_18, px, py, pz, byte_35, 0, -1);
                            px += dx;
                            py += dy;
                            pz += dz;
                        } while (--i);
                        trailRemainder_A8 = dist - fn * UNIT->trailSpacing_DC;
                    } else {
                        trailRemainder_A8 = dist + trailRemainder_A8;
                    }
                    break;
                }
                }
            }
    }

    float ox = world_x_38;
    float oy = world_y_alias_3c;
    float oz = world_z_40;
    T48CF00Tile* oldTile = unit_tile_1c;
    char oldC0 = onGround_C0;
    if (Get_48E2D0() > 0.0000001f) {
        float w;
        float lox = UNIT->radiusX_34 + 0.01f;
        if (x < lox) {
            x = lox;
        } else {
            w = (float)OWNER->field_8c->field_34->width_08;
            if (x > w - lox)
                x = w - UNIT->radiusX_34 - 0.01f;
        }
        float loy = UNIT->radiusY_38 + 0.01f;
        if (y < loy) {
            y = loy;
        } else {
            w = (float)OWNER->field_8c->field_34->width_08;
            if (y > w - loy)
                y = w - UNIT->radiusY_38 - 0.01f;
        }
    }
    float result = SetLocation_529E50(x, y, z);

    short st = UNIT->terrainSounds_6E;
    if (st >= 0 && unit_tile_1c != 0) {
        unsigned char newT = unit_tile_1c->terrain_05;
        T48CF00Sound* snd = OWNER->field_8c->field_64[st];
        unsigned char oldT = oldTile ? oldTile->terrain_05 : 0xFF;
        if (oldC0 && oldTile) {
            if (onGround_C0) {
                if (oldT != newT) {
                    int s = snd[newT].field_04;
                    if (s > 0)
                        OWNER->field_8c->field_70->Add_524420(OWNER->field_8c->field_44[s], world_x_38, world_y_alias_3c, world_z_40, byte_35, 8, -1);
                    snd += oldT;
                    if (snd->field_00 > 0)
                        OWNER->field_8c->field_70->Add_524420(OWNER->field_8c->field_44[snd->field_04], ox, oy, oz, byte_35, 8, -1);
                } else {
                    int s = snd[newT].field_08;
                    if (s > 0) {
                        float scale = (float)snd[newT].field_0c;
                        if ((int)(world_x_38 * scale) != (int)(ox * scale) || (int)(world_y_alias_3c * scale) != (int)(oy * scale))
                            OWNER->field_8c->field_70->Add_524420(OWNER->field_8c->field_44[s], world_x_38, world_y_alias_3c, world_z_40, byte_35, 0, -1);
                    }
                }
            } else {
                int s = snd[oldT].field_00;
                if (s > 0)
                    OWNER->field_8c->field_70->Add_524420(OWNER->field_8c->field_44[s], ox, oy, oz, byte_35, 8, -1);
            }
        } else if (onGround_C0 && oldTile) {
            int s = snd[newT].field_04;
            if (s > 0)
                OWNER->field_8c->field_70->Add_524420(OWNER->field_8c->field_44[s], world_x_38, world_y_alias_3c, world_z_40, byte_35, 8, -1);
        }
    }

    if (fabs(world_x_38 - position_E4.x) > 0.0000001f || fabs(world_y_alias_3c - position_E4.z) > 0.0000001f || fabs(world_z_40 - position_E4.y) > 0.0000001f) {
        moveTime_114 = OWNER->field_8c->field_10;
        position_E4.x = world_x_38;
        position_E4.y = world_z_40;
        position_E4.z = world_y_alias_3c;
    }
    return result;
}

#undef UNIT
#undef OWNER

// 0x48D400 — vtable +0x3C: set the height through the base, enable terrain
// sounds only when it took the requested value and there is a tile.
MATCH_FUNC(0x48D400)
float C_vt61CE24::SetZ_48D400(float z)
{
    if (C_vt627094::SetZ_52A340(z) == z)
        onGround_C0 = 1;
    else
        onGround_C0 = 0;
    if (unit_tile_1c == 0)
        onGround_C0 = 0;
    return world_z_40;
}

// 0x48D550 — after the update: mark this unit in the obstruction map
// (g_66db74, matched as stdcall sub_49BCA0 in ui/C_cluster_49B030.cpp) with 0x10 while
// it is moving (+0x28C), else 0. Two call sites, as in the original.
#ifndef MATCHED_NATIVE
class T48D550Map {
public:
    int Mark_49BCA0(C_vt61CE24* u, char v);
    int Color_49C070(void* p);                          // 0x48D580
    void Set_49C270(unsigned char a, int* b, int c);    // 0x48D580
    void Set_49C2F0(unsigned char on, float v);         // 0x48D580
    void Scan_49CF60(float x0, float y0, float x1, float y1, int flags, int* n,
                     void** hits, int max, int p9, int p10, int p11);
    char pad_00[8];
    int w_08;                     // +0x08 map width
    int h_0c;                     // +0x0C map height
    char pad_10[0x1c - 0x10];
    unsigned int** rows_1c;       // +0x1C per-tile visibility bits
    char pad_20[0x1b8 - 0x20];
    class T48D8D0Obst* obst_1b8;  // +0x1B8 (0x48D8D0)
};
extern T48D550Map* g_66db74;
MATCH_FUNC(0x48D550)
void C_vt61CE24::Post_48D550()
{
    if (Moving_48F7F0() == 1)
        g_66db74->Mark_49BCA0(this, 0x10);
    else
        g_66db74->Mark_49BCA0(this, 0);
}

// 0x48D580 — vtable +0x134: can this unit stand at (x, y)? The tile must be
// on the map and visible to the owner; then scan the obstruction map with
// the unit's radius (type +0x34), ignoring the unit itself.
// Remaining diff: the original loads the colour index (type +0x6E) before the
// owner chain +0x0C->+0x8C->+0x60; ours loads the chain first. Tried: a local
// int/short index, *(i + tab), an inline Get(i) on the table holder, an inline
// index getter on the type.
// Sweep 2: caching the player (`pl`) gives the original's registers (index in
// edx, chain in eax; 28 -> 24 diff lines) but VC6 then interleaves the two
// load chains; idx-first locals, inline Get on the owner, idx[tab], byte-
// offset forms and a cached type local do not separate them.
// W8 sched.sh: table chain prio 72 > index chain 70 (one load longer), so any
// source shape with the same IL loads the chain first; inline TabAt(idx, owner)
// is worse. Recommend park.
struct T48D580Type {
    char pad_00[0x34];
    float radius_34;              // +0x34
    char pad_38[0x6e - 0x38];
    short color_6e;               // +0x6E
};
struct T48D580Owner { char pad_00[0x8c]; C_vt62D238* f8c; };
extern int g_66dfd4;
extern int g_66e3f4;
extern void* g_66e380[];
// Bucket SCHED (docs/wip_analysis.md). Scripts/permute.py: no exact form.
WIP_FUNC(0x48D580)
int C_vt61CE24::CanStand_48D580(float x, float y)
{
    int ix = (int)x;
    int iy = (int)y;
    if (ix < 0 || iy < 0 || ix >= g_66db74->w_08 || iy >= g_66db74->h_0c)
        return 0;
    C_vt62D238* pl = ((T48D580Owner*)owner_int_0c)->f8c;
    int c = g_66db74->Color_49C070(((void**)pl->tbl_60)[((T48D580Type*)master_08)->color_6e]);
    if (g_66db74->rows_1c[iy][ix] & (c ^ 0xff))
        return 0;
    g_66db74->Set_49C2F0(1, ((T48D580Type*)master_08)->radius_34);
    g_66dfd4 = id_04;
    g_66db74->Set_49C270(1, &g_66dfd4, 1);
    g_66db74->Scan_49CF60(x, y, 0, 0, 0x20, &g_66e3f4, g_66e380, 0x19, -2, 0, 0);
    g_66db74->Set_49C2F0(0, 0);
    return g_66e3f4 <= 0;
}

// 0x48D680 — vtable +0x130: 0x48D580 with a caller-supplied ignore list
// (ids, n), else just the unit's owner.
// Remaining diff: same as 0x48D580 (the original loads the colour index
// before the owner chain); the rest matches.
// W8: not retried (scheduler priority, see 0x48D580). Park with 0x48D580.
extern int g_66dfcc;
WIP_FUNC(0x48D680)
int C_vt61CE24::CanStand_48D680(float x, float y, int* ids, int n)
{
    int ix = (int)x;
    int iy = (int)y;
    if (ix < 0 || iy < 0 || ix >= g_66db74->w_08 || iy >= g_66db74->h_0c)
        return 0;
    C_vt62D238* pl = ((T48D580Owner*)owner_int_0c)->f8c;
    int c = g_66db74->Color_49C070(((void**)pl->tbl_60)[((T48D580Type*)master_08)->color_6e]);
    if (g_66db74->rows_1c[iy][ix] & (c ^ 0xff))
        return 0;
    g_66db74->Set_49C2F0(1, ((T48D580Type*)master_08)->radius_34);
    if (ids && n > 0) {
        g_66db74->Set_49C270(1, ids, n);
    } else {
        g_66dfcc = id_04;
        g_66db74->Set_49C270(1, &g_66dfcc, 1);
    }
    g_66db74->Scan_49CF60(x, y, 0, 0, 0x20, &g_66e3f4, g_66e380, 0x19, -2, 0, 0);
    g_66db74->Set_49C2F0(0, 0);
    return g_66e3f4 <= 0;
}
#endif

// 0x48D790 — vtable +0x1C0: path from the unit's position (+0xE4) to the tile
// point (a1, 0, a2) through the cdecl pathfinder 0x4A7900 (a3 unused).
extern int __cdecl Path_4A7900(C_vt61CE24* u, int a5, Vector3 from, Vector3 to,
                               float a4, int a6, int a7, int a8, int one, int a9, int zero);
MATCH_FUNC(0x48D790)
int C_vt61CE24::Path_48D790(int a1, int a2, int a3, float a4, int a5, int a6, int a7, int a8, int a9)
{
    Vector3 to;
    to.x = (float)a1;
    to.y = 0;
    to.z = (float)a2;
    return Path_4A7900(this, a5, position_E4, to, a4, a6, a7, a8, 1, a9, 0);
}

#ifndef MATCHED_NATIVE
struct TPt48DCD0 { float x, y, z; };
struct T48D4MapDims { char pad_00[8]; int w_08; int h_0c; };
struct T48DC00Owner { char pad_00[0x8c]; C_vt62D238* world_8c; };
// 0x48D820 — vtable +0x1BC: path from the unit's position to object id's
// position through the cdecl pathfinder 0x4A7900.
MATCH_FUNC(0x48D820)
int C_vt61CE24::Path_48D820(int id, float a2, int a3, int a4, int a5, int a6)
{
    if (id == -1)
        return 0;
    C_vt61CE24* u = ((T48D580Owner*)owner_int_0c)->f8c->GetObject_5EA420(id);
    if (!u)
        return 0;
    return Path_4A7900(this, id, position_E4, u->Position_407CB0(), a2, a3, a4, a5, 1, 0, a6);
}

// Point list (TPtList_4A6E60, 0x34 bytes) used as path output.
class T48D8D0Pts {
public:
    T48D8D0Pts(int id);           // 0x4A6E60
    ~T48D8D0Pts();                // 0x4A6ED0
    void Len_4A70C0();            // 0x4A70C0 computes +0x18
    TPt48DCD0 GetAt_4A6EE0(int i);
    char pad_00[0xc];
    int count_0c;                 // +0x0C
    char pad_10[0x18 - 0x10];
    float len_18;                 // +0x18
    char pad_1c[0x34 - 0x1c];
};
class T48D8D0Obst {
public:
    void Set_494A80(int a1, int* ids, int n, int c);
    int Find_496480(float x0, float y0, float r, float x1, float y1, int id, int a2, int c,
                    T48D8D0Pts* pts, int z0, int a10, int z1, int z2, int one);
};
struct T48D8D0Owner {
    char pad_00[0x8c];
    C_vt62D238* f8c;              // +0x8C
    char pad_90[0x9c - 0x90];
    int f9c;                      // +0x9C
};
extern int g_66dfc0;
static inline float LenP_48D8D0(T48D8D0Pts* p) { return p->len_18; }
// 0x48D8D0 — vtable +0x1C4: can the unit reach object id (obstruction path
// finder, ignoring the target)? Optionally returns the path length.
// The length is copied through a static inline field getter (fld/fstp, not
// mov), the fix W3-A found for 0x4A7CC0.
MATCH_FUNC(0x48D8D0)
int C_vt61CE24::Path_48D8D0(int id, int a2, float* out)
{
    C_vt61CE24* u = ((T48D580Owner*)owner_int_0c)->f8c->GetObject_5EA420(id);
    if (!u)
        return 0;
    T48D8D0Pts pts(-1);
    g_66dfc0 = id;
    int c = g_66db74->Color_49C070(((void**)((T48D580Owner*)owner_int_0c)->f8c->tbl_60)[((T48D580Type*)master_08)->color_6e]);
    g_66db74->obst_1b8->Set_494A80(1, &g_66dfc0, 2, c);
    int r = g_66db74->obst_1b8->Find_496480(world_x_38, world_y_alias_3c, ((T48D580Type*)master_08)->radius_34,
                                             u->world_x_38, u->world_y_alias_3c, id, a2, c, &pts, 0,
                                             ((T48D8D0Owner*)owner_int_0c)->f9c, 0, 0, 1);
    if (r != 0 && r != 1)
        return 0;
    if (out) {
        pts.Len_4A70C0();
        *out = LenP_48D8D0(&pts);
    }
    return 1;
}

class T48DA30Zone {
public:
    unsigned char Get_5EC090(int x, int y);
    int Check_5EC0B0(int x0, int y0, int x1, int y1, int a5, int a6);
};
class T48DA30Zones {
public:
    void Make_5EC5D0(void* p, int a2, int* out);
    T48DA30Zone* Get_5EC6E0(int id);
};
struct T48DA30Map { char pad_00[0x8eec]; T48DA30Zones* zones_8eec; };
struct T48DA30Owner { char pad_00[0x8c]; C_vt62D238* world_8c; };
struct T48DA30Out { int f0; int f4; };
class T4A83B0Finder {
public:
    unsigned char Find_4A83B0(int x0, int y0, int x1, int y1, C_vt61CE24* u, int a6, int a7,
                              int a8, int a9, int a10, void* pts, int a12);
    void CopyIds_4A9A00(void* out);
};
extern T4A83B0Finder g_66FA50;
// 0x48DA30 — vtable +0x1C8: pathfind (0x66FA50) to object id when both lie
// in the same land zone (or the zones connect, 0x5EC0B0).
// Matched (W8): `int f = w->f5e;` as a named local (see 0x48E790).
MATCH_FUNC(0x48DA30)
int C_vt61CE24::Path_48DA30(int id, int a2, int a3, int a4, int a5, void* a6)
{
    int p0[2];
    int p1[2];
    C_vt61CE24* u = ((T48DA30Owner*)owner_int_0c)->world_8c->GetObject_5EA420(id);
    if (!u)
        return 0;
    int* zid = (int*)((char*)this + 0x70);
    if (*zid == -1) {
        C_vt62D238* w = ((T48DA30Owner*)owner_int_0c)->world_8c;
        void* t = ((void**)w->tbl_60)[((T48D580Type*)master_08)->color_6e];
        int f = w->tbl_cols_5e;
        ((T48DA30Map*)w->map_34)->zones_8eec->Make_5EC5D0(t, f, zid);
    }
    T48DA30Zone* z = ((T48DA30Map*)((T48DA30Owner*)owner_int_0c)->world_8c->map_34)->zones_8eec->Get_5EC6E0(*zid);
    if (!z)
        return 0;
    int za = z->Get_5EC090((int)world_x_38, (int)world_y_alias_3c);
    if (z->Get_5EC090((int)u->world_x_38, (int)u->world_y_alias_3c) != za) {
        p0[0] = (int)world_x_38;
        p0[1] = (int)world_y_alias_3c;
        p1[0] = (int)u->world_x_38;
        p1[1] = (int)u->world_y_alias_3c;
        if (!z->Check_5EC0B0(p0[0], p0[1], p1[0], p1[1], a2, 0))
            return 0;
    }
    T48D8D0Pts pts(-1);
    ((T48DA30Out*)a6)->f4 = 0;
    int r = g_66FA50.Find_4A83B0((int)world_x_38, (int)world_y_alias_3c, (int)u->world_x_38, (int)u->world_y_alias_3c,
                                 this, a2, id, a3, a4, a5, &pts, 0);
    if (a5 != -1)
        g_66FA50.CopyIds_4A9A00(a6);
    return r;
}

extern int g_73e28c;
extern int g_73e290;
extern int g_73e294;
// 0x48DC00 — vtable +0x1CC: pathfind (0x66FA50) to tile (a1, a2) into the
// point list a12, with the three 0x73E28C search globals set for the call.
MATCH_FUNC(0x48DC00)
int C_vt61CE24::Path_48DC00(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, void* a12)
{
    if (a1 < 0 || a2 < 0)
        return 0;
    T48D4MapDims* m = ((T48D4MapDims*)((T48DC00Owner*)owner_int_0c)->world_8c->map_34);
    if (a1 >= m->w_08 || a2 >= m->h_0c || !a12)
        return 0;
    g_73e28c = a7;
    g_73e290 = a8;
    g_73e294 = a9;
    int r = g_66FA50.Find_4A83B0((int)world_x_38, (int)world_y_alias_3c, a1, a2, this, a4, a5, a6, a10, a11, a12, 0);
    g_73e28c = -1;
    g_73e290 = -1;
    g_73e294 = -1;
    return r;
}

// 0x48DCD0 — vtable +0x1D0: walk the point list's segments (tile coords)
// through slot +0x1DC; the first hit gives the tile centre in (x, y).
MATCH_FUNC(0x48DCD0)
int C_vt61CE24::Line_48DCD0(int a1, float* x, float* y, void* pts)
{
    T48D8D0Pts* p = (T48D8D0Pts*)pts;
    if (!p || p->count_0c < 2)
        return 0;
    int p1[2];
    int p0[2];
    p0[0] = (int)p->GetAt_4A6EE0(0).x;
    p0[1] = (int)p->GetAt_4A6EE0(0).y;
    p1[0] = (int)p->GetAt_4A6EE0(1).x;
    p1[1] = (int)p->GetAt_4A6EE0(1).y;
    int i = 1;
    while (i < p->count_0c) {
        int out[2];
        if (Line_48E120(p0, p1, out, a1, a1, 1) == 1) {
            *x = (float)out[0] + 0.5f;
            *y = (float)out[1] + 0.5f;
            return 1;
        }
        p0[0] = p1[0];
        p0[1] = p1[1];
        i++;
        if (i >= p->count_0c)
            return 0;
        p1[0] = (int)p->GetAt_4A6EE0(i).x;
        p1[1] = (int)p->GetAt_4A6EE0(i).y;
    }
    *x = -1.0f;
    *y = -1.0f;
    return 0;
}
#endif

// 0x48DE30 / 0x48DFC0 / 0x48E120 — walk the line from -> to in half-tile
// steps through the standable test (slot +0x134).
// 0x48DE30 — vtable +0x2FC: 1 once within range of `to` (or at the end),
// 0 with the first blocked tile in out.
MATCH_FUNC(0x48DE30)
int C_vt61CE24::Line_48DE30(int* from, int* to, float range, int* out)
{
    int x0 = from[0];
    int y0 = from[1];
    float dx = (float)(to[0] - x0);
    float dy = (float)(to[1] - y0);
    if (dx == 0.0f && dy == 0.0f)
        return 0;
    int n;
    if (fabs(dy) > fabs(dx))
        n = abs((int)dy) * 2;
    else
        n = abs((int)dx) * 2;
    float sx = dx / n;
    float sy = dy / n;
    int lx = -999;
    int ly = -999;
    float fx = (float)x0;
    float fy = (float)y0;
    for (int i = 0; i < n; i++) {
        fx += sx;
        fy += sy;
        int ix = (int)fx;
        int iy = (int)fy;
        if (ix != lx || iy != ly) {
            lx = ix;
            ly = iy;
            if (!CanStand_48D580(fx, fy)) {
                out[0] = ix;
                out[1] = iy;
                return 0;
            }
            float ey = to[1] - fy;
            float ex = to[0] - fx;
            if ((float)sqrt(ex * ex + ey * ey) <= range)
                return 1;
        }
    }
    return 1;
}

// 0x48DFC0 — vtable +0x2F8: is the line (x0, y0) -> (x1, y1) standable up to
// range from the end?
MATCH_FUNC(0x48DFC0)
int C_vt61CE24::Clear_48DFC0(int x0, int y0, int x1, int y1, float range)
{
    float dx = (float)(x1 - x0);
    float dy = (float)(y1 - y0);
    if (dx == 0.0f && dy == 0.0f)
        return 0;
    int n;
    if (fabs(dy) > fabs(dx))
        n = abs((int)dy) * 2;
    else
        n = abs((int)dx) * 2;
    float sx = dx / n;
    float sy = dy / n;
    int lx = -999;
    int ly = -999;
    float fx = (float)x0;
    float fy = (float)y0;
    for (int i = 0; i < n; i++) {
        fx += sx;
        fy += sy;
        int ix = (int)fx;
        int iy = (int)fy;
        if (ix != lx || iy != ly) {
            lx = ix;
            ly = iy;
            if (!CanStand_48D580(fx, fy))
                return 0;
            float ey = y1 - fy;
            float ex = x1 - fx;
            if ((float)sqrt(ex * ex + ey * ey) <= range)
                return 1;
        }
    }
    return 1;
}

// 0x48E120 — vtable +0x1DC: first tile on the line whose terrain is a4 or a5
// and (a6 == 1) is standable -> out, 1; else 0.
class T48E120Map {
public:
    unsigned char Terrain_481740(int x, int y);
};
struct T48E120Owner { char pad_00[0x8c]; C_vt62D238* world_8c; };
MATCH_FUNC(0x48E120)
int C_vt61CE24::Line_48E120(int* from, int* to, int* out, int a4, int a5, int a6)
{
    int x0 = from[0];
    int y0 = from[1];
    float dx = (float)(to[0] - x0);
    float dy = (float)(to[1] - y0);
    if (dx == 0.0f && dy == 0.0f)
        return 0;
    int n;
    if (fabs(dy) > fabs(dx))
        n = abs((int)dy) * 2;
    else
        n = abs((int)dx) * 2;
    float sx = dx / n;
    float sy = dy / n;
    int lx = -999;
    int ly = -999;
    float fx = (float)x0;
    float fy = (float)y0;
    T48E120Map* map = ((T48E120Map*)((T48E120Owner*)owner_int_0c)->world_8c->map_34);
    for (int i = 0; i < n; i++) {
        fx += sx;
        fy += sy;
        int ix = (int)fx;
        int iy = (int)fy;
        if (ix != lx || iy != ly) {
            lx = ix;
            ly = iy;
            unsigned char t = map->Terrain_481740(ix, iy);
            if ((t == a4 || t == a5) && a6 == 1 && CanStand_48D580(fx, fy) == 1) {
                out[0] = ix;
                out[1] = iy;
                return 1;
            }
        }
    }
    return 0;
}

MATCH_FUNC(0x48E2D0)
float C_vt61CE24::Get_48E2D0()
{
    int* v1 = (int*)this->sprite_10;
    if (v1 && *(float*)((char*)v1 + 100) > 0.0)
        return *(float*)((char*)this->master_08 + 196) * *(float*)((char*)v1 + 100);
    else
        return *(float*)((char*)this->master_08 + 196);
}

// 0x48E300 — vtable +0x14C: byte_D4 unless the slot +0x150 state is 6 or 7.
MATCH_FUNC(0x48E300)
unsigned char C_vt61CE24::M_48E300()
{
    int s = ActionState_408B90();
    if (s == 6 || s == 7)
        return 0;
    return byte_D4;
}

MATCH_FUNC(0x48E330)
void C_vt61CE24::SetByte_48E330(unsigned char v)
{
    byte_D4 = v;
}

MATCH_FUNC(0x48E340)
int C_vt61CE24::Waypoint_48E340(int index)
{
    if (index < 0 || index >= this->waypointCount_DC)
        return 0;
    else
        return (int)this->waypoints_D8 + 12 * index;
}

// 0x48E370 — vtable +0x1EC: append a waypoint record (x, z, y order), growing
// the array; coordinates too close to a tile edge are moved to the centre.
MATCH_FUNC(0x48E370)
int C_vt61CE24::AddWaypoint_48E370(float x, float y, float z)
{
    if (waypointCount_DC >= waypointCapacity_E0) {
        if (waypointCapacity_E0 == 0 && !GrowWaypoints_48E4F0(5))
            return 0;
        if (!GrowWaypoints_48E4F0(waypointCapacity_E0 * 2))
            return 0;
    }
    ((Vector3*)waypoints_D8)[waypointCount_DC].x = x;
    ((Vector3*)waypoints_D8)[waypointCount_DC].y = z;
    ((Vector3*)waypoints_D8)[waypointCount_DC].z = y;
    float fx = (float)floor(((Vector3*)waypoints_D8)[waypointCount_DC].x);
    float fz = (float)floor(((Vector3*)waypoints_D8)[waypointCount_DC].z);
    if (fabs(((Vector3*)waypoints_D8)[waypointCount_DC].x - fx) < 1.0000000116860974e-07)
        ((Vector3*)waypoints_D8)[waypointCount_DC].x = fx + 0.5f;
    if (fabs(((Vector3*)waypoints_D8)[waypointCount_DC].z - fz) < 1.0000000116860974e-07)
        ((Vector3*)waypoints_D8)[waypointCount_DC].z = fz + 0.5f;
    waypointCount_DC++;
    return 1;
}

// 0x48E4C0 — vtable +0x1F4: free the 12-byte record array.
extern void __cdecl sub_5F90B0(void* p);
MATCH_FUNC(0x48E4C0)
void C_vt61CE24::ClearWaypoints_48E4C0()
{
    if (waypoints_D8) {
        sub_5F90B0(waypoints_D8);
        waypoints_D8 = 0;
    }
    waypointCount_DC = 0;
    waypointCapacity_E0 = 0;
}

// 0x48E4F0 — grow the +0xD8 12-byte record array to n entries: reject n <= 0
// and the already-sufficient case, allocate n*0xC, zero every entry, copy the
// live +0xDC entries, free the old array, then store the new pointer/capacity.
extern void* __cdecl sub_5F8F60(int n);
MATCH_FUNC(0x48E4F0)
int C_vt61CE24::GrowWaypoints_48E4F0(int n)
{
    if (n <= 0 || (waypointCapacity_E0 >= n && waypointCapacity_E0 > 0))
        return 0;
    int* p = (int*)sub_5F8F60(n * 0xC);
    if (!p)
        return 0;
    struct T48E4F0Rec { int a, b, c; };
    T48E4F0Rec* q = (T48E4F0Rec*)p;
    int i;
    for (i = n - 1; i >= 0; --i) {
        q->a = 0;
        q->b = 0;
        q->c = 0;
        ++q;
    }
    if (waypoints_D8) {
        for (int i = 0; i < waypointCount_DC; i++)
            ((Vector3*)p)[i] = ((Vector3*)waypoints_D8)[i];
        sub_5F90B0(waypoints_D8);
    }
    waypoints_D8 = p;
    waypointCapacity_E0 = n;
    return 1;
}

// 0x48E6A0 / 0x48E710 — vtable +0x204/+0x200: distance from vec_E4 (or the
// given point) along the current path's point list (by id when not cached).
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "engine-late/C_vt62D238.hpp"   // game world (g_6645c4 +0x41C)
#endif
#include "ui/C_cluster_4A6990.hpp"
class T48E6A0Pts {
public:
    float Dist_4A71D0(Vector3 p);
};
// 0x48E5C0 — vtable +0x1FC: copy the current path's point list into a new
// list; *out gets the last path node's +0x18 value.
struct T48E5C0Node {
    char pad_00[4];
    T48E5C0Node* next_04;         // +0x04
    char pad_08[0x18 - 8];
    int f18;                      // +0x18
};
#ifndef MATCHED_NATIVE
class T48E5C0Pts {
public:
    void Copy_4A72F0(T48D8D0Pts* dst);
};
#endif
MATCH_FUNC(0x48E5C0)
void* C_vt61CE24::CopyPath_48E5C0(int* out)
{
#ifndef MATCHED_NATIVE
    *out = 0;
    if (!path_108)
        return 0;
    T48E5C0Pts* p = (T48E5C0Pts*)((S4A69F0*)path_108)->M_4A6A10();
    if (!p) {
        C_vt62D238* w = (C_vt62D238*)g_6645c4->world_41C;
        p = (T48E5C0Pts*)w->FindPath_5EACB0(((S4A69F0*)path_108)->M_4A69F0());
        if (!p)
            return 0;
    }
    T48D8D0Pts* l = new T48D8D0Pts(-1);
    if (!l)
        return 0;
    p->Copy_4A72F0(l);
    T48E5C0Node* n = (T48E5C0Node*)path_108;
    while (n->next_04)
        n = n->next_04;
    *out = n->f18;
    return l;
#else
    return 0;
#endif
}

MATCH_FUNC(0x48E6A0)
float C_vt61CE24::PathDist_48E6A0()
{
#ifndef MATCHED_NATIVE
    if (!path_108)
        return g_61C584;
    T48E6A0Pts* p = (T48E6A0Pts*)((S4A69F0*)path_108)->M_4A6A10();
    if (!p) {
        C_vt62D238* w = (C_vt62D238*)g_6645c4->world_41C;
        p = ((T48E6A0Pts*)w->FindPath_5EACB0(((S4A69F0*)path_108)->M_4A69F0()));
        if (!p)
            return g_61C584;
    }
    return p->Dist_4A71D0(position_E4);
#else
    return 0.0f;
#endif
}

MATCH_FUNC(0x48E710)
float C_vt61CE24::PathDist_48E710(float x, float y, float z)
{
#ifndef MATCHED_NATIVE
    if (!path_108)
        return g_61C584;
    T48E6A0Pts* p = (T48E6A0Pts*)((S4A69F0*)path_108)->M_4A6A10();
    if (!p) {
        C_vt62D238* w = (C_vt62D238*)g_6645c4->world_41C;
        p = ((T48E6A0Pts*)w->FindPath_5EACB0(((S4A69F0*)path_108)->M_4A69F0()));
        if (!p)
            return g_61C584;
    }
    return p->Dist_4A71D0(*(Vector3*)&x);
#else
    return 0.0f;
#endif
}

// 0x48E790 — vtable +0x208: new point list with the path from the unit to
// tile pt when both lie in the same land zone (or the zones connect).
// Matched (W8): `int f = w->f5e;` (a named local is coloured globally, so the
// round-robin cursor lands like the original) and pt[0]/pt[1] in locals for
// Check_5EC0B0 (argument load order).
MATCH_FUNC(0x48E790)
void* C_vt61CE24::PathTo_48E790(int* pt, int a2, int a3)
{
#ifndef MATCHED_NATIVE
    int* zid = (int*)((char*)this + 0x70);
    if (*zid == -1) {
        C_vt62D238* w = ((T48DA30Owner*)owner_int_0c)->world_8c;
        void* t = ((void**)w->tbl_60)[((T48D580Type*)master_08)->color_6e];
        int f = w->tbl_cols_5e;
        ((T48DA30Map*)w->map_34)->zones_8eec->Make_5EC5D0(t, f, zid);
    }
    T48DA30Zone* z = ((T48DA30Map*)((T48DA30Owner*)owner_int_0c)->world_8c->map_34)->zones_8eec->Get_5EC6E0(*zid);
    int za = z->Get_5EC090((int)world_x_38, (int)world_y_alias_3c);
    if (z->Get_5EC090(pt[0], pt[1]) != za) {
        int x0 = (int)world_x_38;
        int y0 = (int)world_y_alias_3c;
        int p0 = pt[0];
        int p1 = pt[1];
        if (!z->Check_5EC0B0(x0, y0, p0, p1, a2, 0))
            return 0;
    }
    T48D8D0Pts* l = new T48D8D0Pts(-1);
    if (!l)
        return 0;
    g_66FA50.Find_4A83B0((int)world_x_38, (int)world_y_alias_3c, pt[0], pt[1], this, a2, a3, 0, -1, -1, l, 0);
    return l;
#else
    return 0;
#endif
}

// 0x48E940 — vtable +0x80: turn by steps facing frames (at least 8 per turn).
MATCH_FUNC(0x48E940)
void C_vt61CE24::Turn_48E940(int steps)
{
    int n;
    if (!sprite_10 || (n = ((T48F6A0Sub*)sprite_10)->f60) < 8)
        n = 8;
    float a = (float)(steps * 6.2831853 / n + angle_B8);
    if (a < 0.0f) {
        do
            a += 6.2831855f;
        while (a < 0.0f);
    }
    while (a >= 6.2831853)
        a -= 6.2831855f;
    SetAngle_48D470(*(void**)&a);
}

// 0x48E9F0 — vtable +0x210: world time at the end of the path (sum over all
// path nodes' point coordinates, plus +0x114).
struct T48E9F0Node {
    char pad_00[4];
    T48E9F0Node* next_04;         // +0x04
    char pad_08[0x10 - 8];
    class T48E9F0Pts* pts_10;     // +0x10
    int id_14;                    // +0x14
};
class T48E9F0Pts {
public:
    char pad_00[0xc];
    int count_0c;                 // +0x0C
    Vector3 GetAt_4A6EE0(int i);
};
struct T48E9F0Owner { char pad_00[0x8c]; C_vt62D238* world_8c; };
MATCH_FUNC(0x48E9F0)
int C_vt61CE24::PathTime_48E9F0()
{
    if (!owner_int_0c || !((T48E9F0Owner*)owner_int_0c)->world_8c)
        return 0;
    float sum = 0.0f;
    for (T48E9F0Node* n = (T48E9F0Node*)path_108; n; n = n->next_04) {
        T48E9F0Pts* p = n->pts_10;
        if (!p) {
            p = ((T48E9F0Pts*)((T48E9F0Owner*)owner_int_0c)->world_8c->FindPath_5EACB0(n->id_14));
            if (!p)
                continue;
        }
        for (int i = 0; i < p->count_0c; i++) {
            sum += p->GetAt_4A6EE0(i).x;
            sum += p->GetAt_4A6EE0(i).y;
            sum += p->GetAt_4A6EE0(i).z;
        }
    }
    return (int)((unsigned int)moveTime_114 + sum);
}

// 0x48EAE0 — vtable +0x304: build the movement path. Create (or reset) the
// path object at +0x108 and take a point list from the world pool. A pending
// computed path at +0x10C (state 2) is copied over (prefixed with the unit's
// position when it is far enough from the first point); otherwise the
// waypoints at +0xD8 are used, ending at (x, y, z) when a8 == -1.
// a6 / a7 == 1 set the list flags 0x6219A8 / 0x6219AC, else clear them.
// Remaining diff: x87 CSE of d.z in both 2D-distance tests (original loads z
// once and reuses it: fld z; ... fld st(1); fmul st(2) / fld st(0); fmulp),
// plus edx/ecx swaps in the second GetAt call and the flag updates. Tried: a
// float dz local, field = g | field forms, volatile flags.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "engine-late/C_vt62D238.hpp"   // game world (g_6645c4 +0x41C)
struct T48EAE0Flags {
    unsigned int v;
    void Clr(unsigned int m) { v &= ~m; }
    void Set(unsigned int m) { v |= m; }
};
class T48EAE0Pts {                // point list (TPtList_4A6E60)
public:
    T48EAE0Pts(int id);           // 0x4A6E60
    ~T48EAE0Pts();                // 0x4A6ED0
    char pad_00[0xc];
    int count_0c;                 // +0x0C
    int cap_10;                   // +0x10
    Vector3* data_14;             // +0x14
    float length_18;              // +0x18
    unsigned int time_1c;         // +0x1C
    T48EAE0Flags flags_20;        // +0x20
    char pad_24[0x2c - 0x24];
    int f2c;                      // +0x2C
    int f30;                      // +0x30
    Vector3 GetAt_4A6EE0(int i);
    int PushFront_4A6F50(const Vector3& p);
    int Append_4A6FF0(const Vector3& p);
    void SetIndex_4A7270(int a, int b);
    void ComputeLength_4A70C0();
    int M_4A7140(int a1, int a2);
    int FindIndex_4A7240(int id);
};
class T48EAE0Path {               // 0x34 bytes
public:
    T48EAE0Path();                // 0x4A6930
    char pad_00[4];
    int f04;                      // +0x04
    int f08;                      // +0x08
    int mode_0c;                  // +0x0C
    T48EAE0Pts* pts_10;           // +0x10
    char pad_14[4];
    int f18;                      // +0x18
    int state_1c;                 // +0x1C
    int f20;                      // +0x20
    int f24;                      // +0x24
    char pad_28[0x34 - 0x28];
    void Reset_4A6990();
    void Set_4A6AC0(T48EAE0Pts* p, int a5, int a1);
    void Set_4A6B10(T48EAE0Pts* p);
    void M_4A6B50(int a, int b);
};
extern unsigned int g_6219a8;
extern unsigned int g_6219ac;
#endif
// x87 shape: `double dz` keeps d.z on the stack for the first length, an
// inline Z() accessor called twice gives the second square from the stack,
// and the GetAt index in a named local fixes the scratch-register rotation.
static inline float Z_48EAE0(const Vector3& v) { return v.z; }
MATCH_FUNC(0x48EAE0)
int C_vt61CE24::SetPath_48EAE0(int a1, float x, float y, float z, int a5, int a6, int a7, int a8)
{
#ifndef MATCHED_NATIVE
    if (!path_108) {
        path_108 = new T48EAE0Path;
        if (!path_108)
            return 0;
    } else {
        ((T48EAE0Path*)path_108)->Reset_4A6990();
    }
    T48EAE0Pts* p = (T48EAE0Pts*)g_6645c4->world_41C->AddPath_5EACE0();
    if (!p)
        return 0;
    p->time_1c = g_6645c4->world_41C->world_time_10;
    if (pendingPath_10C && ((T48EAE0Path*)pendingPath_10C)->pts_10 && ((T48EAE0Path*)pendingPath_10C)->state_1c == 2) {
        Vector3 d;
        d = position_E4 - ((T48EAE0Path*)pendingPath_10C)->pts_10->GetAt_4A6EE0(0);
        double dz = d.z;
        if ((float)sqrt(d.x * d.x + dz * dz) > 1.0000000e-7f)
            p->PushFront_4A6F50(position_E4);
        for (int i = 0; i < ((T48EAE0Path*)pendingPath_10C)->pts_10->count_0c; i++)
            p->Append_4A6FF0(((T48EAE0Path*)pendingPath_10C)->pts_10->GetAt_4A6EE0(i));
        ((T48EAE0Path*)path_108)->mode_0c = ((T48EAE0Path*)pendingPath_10C)->mode_0c;
        if (((T48EAE0Path*)pendingPath_10C)->mode_0c == 2) {
            ((T48EAE0Path*)path_108)->Set_4A6AC0(p, a5, a1);
        } else {
            ((T48EAE0Path*)path_108)->Set_4A6B10(p);
            ((T48EAE0Path*)path_108)->f20 = a5;
            ((T48EAE0Path*)path_108)->f24 = a1;
        }
        p->SetIndex_4A7270(((T48EAE0Path*)pendingPath_10C)->pts_10->f30, ((T48EAE0Path*)pendingPath_10C)->pts_10->f2c);
        if (((T48EAE0Path*)pendingPath_10C)->f04) {
            ((T48EAE0Path*)path_108)->M_4A6B50(((T48EAE0Path*)pendingPath_10C)->f04, ((T48EAE0Path*)pendingPath_10C)->f08);
            ((T48EAE0Path*)pendingPath_10C)->f04 = 0;
        }
        ((T48EAE0Path*)pendingPath_10C)->Reset_4A6990();
        ResetWaypoints_407C90();
    } else {
        if (a8 == -1)
            p->PushFront_4A6F50(position_E4);
        for (int i = 0; i < waypointCount_DC; i++)
            p->Append_4A6FF0(*(Vector3*)((char*)waypoints_D8 + i * 12));
        ResetWaypoints_407C90();
        if (pendingPath_10C)
            ((T48EAE0Path*)pendingPath_10C)->Reset_4A6990();
        if (a8 == -1) {
            Vector3 goal;
            goal.x = x;
            goal.y = z;           // sic: the original stores (x, z, y)
            goal.z = y;
            Vector3 d;
            int k = p->count_0c - 1;
            d = goal - p->GetAt_4A6EE0(k);
            if ((float)sqrt(Z_48EAE0(d) * Z_48EAE0(d) + d.x * d.x) > 1.0000000e-7f)
                p->Append_4A6FF0(goal);
        }
        ((T48EAE0Path*)path_108)->Set_4A6AC0(p, a5, a1);
        ((T48EAE0Path*)path_108)->mode_0c = 2;
        if (a8 != -1)
            ((T48EAE0Path*)path_108)->f18 = a8;
    }
    if (a6 == 1)
        p->flags_20.Set(g_6219a8);
    else
        p->flags_20.Clr(g_6219a8);
    if (a7 == 1)
        p->flags_20.Set(g_6219ac);
    else
        p->flags_20.Clr(g_6219ac);
#endif
    return 1;
}

// 0x48EEB0 — vtable +0x250: make pts the movement path (mode 0: plain list,
// else waypoint path), dropping any pending path at +0x10C.
MATCH_FUNC(0x48EEB0)
int C_vt61CE24::SetPath_48EEB0(void* pts, int a2, int a3, int mode)
{
#ifndef MATCHED_NATIVE
    if (!pts)
        return 0;
    if (pendingPath_10C)
        ((T48EAE0Path*)pendingPath_10C)->Reset_4A6990();
    if (!path_108) {
        path_108 = new T48EAE0Path;
        if (!path_108)
            return 0;
    } else {
        ((T48EAE0Path*)path_108)->Reset_4A6990();
    }
    ((T48EAE0Path*)path_108)->mode_0c = mode;
    if (mode == 0) {
        ((T48EAE0Path*)path_108)->Set_4A6B10((T48EAE0Pts*)pts);
        ((T48EAE0Path*)path_108)->f20 = a3;
        ((T48EAE0Path*)path_108)->f24 = a2;
    } else {
        ((T48EAE0Path*)path_108)->Set_4A6AC0((T48EAE0Pts*)pts, a3, a2);
    }
#endif
    return 1;
}

// 0x48EFC0 — vtable +0x254: make pts the pending path at +0x10C; unless mode
// is 2, also queue a two-point (first/last) path in front of it.
// Remaining diff: register swap only (original: np/zero in edi, p in esi;
// ours the reverse) plus count_0c loaded into eax for the < 2 test. Tried:
// np declared late, combined mode/AddPath condition; permute.py --climb 8: no gain.
// W8: `(n = count_0c) < 2` gives the original's eax load (55 -> 50). Left:
// ralog puts the `new` temp of np (w16, prio 64) ahead of p (w12, prio 46);
// an inner q local and reusing n for count-1 don't change it.
WIP_FUNC(0x48EFC0)
int C_vt61CE24::SetPending_48EFC0(void* pts, int a2, int a3, int mode)
{
#ifndef MATCHED_NATIVE
    T48EAE0Path* np = 0;
    int n;
    if (!pts || (n = ((T48EAE0Pts*)pts)->count_0c) < 2)
        return 0;
    if (!pendingPath_10C) {
        pendingPath_10C = new T48EAE0Path;
        if (!pendingPath_10C)
            return 0;
    } else {
        ((T48EAE0Path*)pendingPath_10C)->Reset_4A6990();
    }
    if (mode != 2) {
        T48EAE0Pts* p = (T48EAE0Pts*)g_6645c4->world_41C->AddPath_5EACE0();
        if (p) {
            p->PushFront_4A6F50(((T48EAE0Pts*)pts)->GetAt_4A6EE0(0));
            p->Append_4A6FF0(((T48EAE0Pts*)pts)->GetAt_4A6EE0(((T48EAE0Pts*)pts)->count_0c - 1));
            p->time_1c = g_6645c4->world_41C->world_time_10;
            np = new T48EAE0Path;
            if (np) {
                np->mode_0c = 2;
                np->Set_4A6B10(p);
                np->f20 = a3;
                np->f24 = a2;
            } else {
                g_6645c4->world_41C->RemovePath_5EAD90((class TWorldPath*)pts);
            }
        }
    }
    ((T48EAE0Path*)pendingPath_10C)->Set_4A6AC0((T48EAE0Pts*)pts, a3, a2);
    ((T48EAE0Path*)pendingPath_10C)->mode_0c = mode;
    if (np)
        ((T48EAE0Path*)pendingPath_10C)->M_4A6B50((int)np, 1);
#endif
    return 1;
}

// 0x48F170 — vtable +0x258: stop (slot +0x290) and reset the path at +0x108.
MATCH_FUNC(0x48F170)
void C_vt61CE24::Halt_48F170()
{
    Stop_48F830();
#ifndef MATCHED_NATIVE
    if (path_108)
        ((T48EAE0Path*)path_108)->Reset_4A6990();
#endif
}

// 0x48F190 — vtable +0x25C: face along dir (base 0x52C470), keep it as the
// forward vector and make the side vector up x dir, normalized.
MATCH_FUNC(0x48F190)
void C_vt61CE24::Face_48F190(Vector3* dir, Vector3* up)
{
    Face_52C470(*dir, (int)up);
    forward_F0 = *dir;
    side_FC = up->Cross(*dir);
    side_FC.Normalize();
}

// 0x48F230..0x48F3C0 — vtable +0x260..+0x26C: get/set the position and
// velocity of the +0x110 movement record (allocated on the first non-zero).
class T48F490Path {
public:
    float f[6];
    T48F490Path();                // 0x4A68A0
};
MATCH_FUNC(0x48F230)
Vector3 C_vt61CE24::PathPos_48F230()
{
    if (mover_110)
        return ((TPath492040*)mover_110)->pos;
    Vector3 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    return v;
}

MATCH_FUNC(0x48F2A0)
void C_vt61CE24::SetPathPos_48F2A0(Vector3* v)
{
    if (!mover_110) {
        if (v->Magnitude() == g_61C584)
            return;
        mover_110 = new T48F490Path;
        if (!mover_110)
            return;
    }
    ((TPath492040*)mover_110)->pos = *v;
}

MATCH_FUNC(0x48F350)
Vector3 C_vt61CE24::PathVel_48F350()
{
    if (mover_110)
        return ((TPath492040*)mover_110)->vel;
    Vector3 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    return v;
}

MATCH_FUNC(0x48F3C0)
void C_vt61CE24::SetPathVel_48F3C0(Vector3* v)
{
    if (!mover_110) {
        if (v->Magnitude() == g_61C584)
            return;
        mover_110 = new T48F490Path;
        if (!mover_110)
            return;
    }
    ((TPath492040*)mover_110)->vel = *v;
}

MATCH_FUNC(0x48F470)
float C_vt61CE24::PathZ_48F470()
{
    if (mover_110 != 0)
        return *(float*)((char*)mover_110 + 8);
    return g_61C584;
}

// 0x48F490 / 0x48F540 — vtable +0x274/+0x27C: store into the +0x110 movement
// record (allocated on the first non-zero value).
MATCH_FUNC(0x48F490)
void C_vt61CE24::SetPathZ_48F490(float a)
{
    if (!mover_110) {
        if (a == g_61C584)
            return;
        mover_110 = new T48F490Path;
        if (!mover_110)
            return;
    }
    ((T48F490Path*)mover_110)->f[2] = a;
}

MATCH_FUNC(0x48F520)
float C_vt61CE24::PathSpeed_48F520()
{
    if (mover_110 != 0)
        return *(float*)((char*)mover_110 + 0x14);
    return g_61C584;
}

MATCH_FUNC(0x48F540)
void C_vt61CE24::SetSpeed_48F540(float speed)
{
    if (!mover_110) {
        if (speed == g_61C584)
            return;
        mover_110 = new T48F490Path;
        if (!mover_110)
            return;
    }
    ((T48F490Path*)mover_110)->f[5] = speed;
}

// 0x48F5D0 — vtable +0x280: move t along the forward vector from the last
// position (vec_E4 is x, z, y).
MATCH_FUNC(0x48F5D0)
void C_vt61CE24::Advance_48F5D0(float t)
{
    if (fabsf(t) >= g_61d998) {
        Vector3 p = position_E4;
        p += t * forward_F0;
        SetLocation_48CF00(p.x, p.z, p.y);
    }
}

// 0x48F660 — vtable +0x284: set the position (vec_E4 is x, z, y) and relocate.
MATCH_FUNC(0x48F660)
void C_vt61CE24::SetPos_48F660(Vector3* p)
{
    position_E4 = *p;
    SetLocation_48CF00(p->x, p->z, p->y);
}

// Rotate both direction vectors about the up axis, renormalize, and set the
// facing step (2*pi / frame count) for the current facing index.
MATCH_FUNC(0x48F6A0)
void C_vt61CE24::Rotate_48F6A0(float angle)
{
    Matrix3 rot;
    rot.Rotation_4875B0(angle, (Vector3*)&g_66e3e8);
    forward_F0 = rot * forward_F0;
    side_FC = rot * side_FC;
    forward_F0.Normalize();
    side_FC.Normalize();
    Face_48F190(&forward_F0, (Vector3*)&g_66e3e8);
    int n;
    T48F6A0Sub* sub = (T48F6A0Sub*)sprite_10;
    if (sub != 0 && sub->f60 > 8)
        n = sub->f60;
    else
        n = 8;
    if (byte_35 >= n) {
        angle_B8 = 0.0f;
        return;
    }
    angle_B8 = (byte_35 + 1) * (6.2831855f / n);
}

// 0x48F7F0 — vtable +0x28C: the movement record's velocity is non-zero.
MATCH_FUNC(0x48F7F0)
int C_vt61CE24::Moving_48F7F0()
{
    if (mover_110 != 0 && ((Vector3*)mover_110)->Magnitude() > g_61c584)
        return 1;
    return 0;
}

// 0x48F830 — vtable +0x290: stop (zero both movement values, clear byte_D4
// and the +0x60 dword via 0x52C120).
MATCH_FUNC(0x48F830)
void C_vt61CE24::Stop_48F830()
{
    SetPathZ_48F490(0);
    SetSpeed_48F540(0);
    SetByte_48E330(0);
    Set_52C120();
}

// 0x48F860 — vtable +0x294: projected distance a1 + a2*a3 (kept in a2), clamped to
// [0, range] (range = proto +0xC4, scaled by sub +0x64 when positive). A
// resolved target (+0x78) of the same side (0x46C690 == 2) gives 0; other
// known relations give its +0xB0; unrelated targets keep distances below 10.
MATCH_FUNC(0x48F860)
float C_vt61CE24::Range_48F860(float a1, float a2, float a3, int a4)
{
    a2 = a2 * a3 + a1;
    T48F860Target* t = ((T48F860Target*)((T48F860Owner*)owner_int_0c)->world_8c->FindEffect_5EB0F0(group_id_78));
    if (t)
    {
        if (t->Kind_78() == 1 || !t->M_46C0E0(id_04))
        {
            if (t->M_46C690(id_04) == 2)
                return g_61c584;
            if (t->M_46C690(id_04) != -1)
                return t->field_b0;
            if (a2 < 10.0f)
                return a2;
        }
    }
    float range;
    T48F860Sub* sub = (T48F860Sub*)sprite_10;
    if (sub && sub->scale_64 > 0.0)
        range = ((T48F860Proto*)master_08)->range_c4 * sub->scale_64;
    else
        range = ((T48F860Proto*)master_08)->range_c4;
    if (a2 > range)
        return range;
    if (a2 < g_61c584)
        return g_61c584;
    return a2;
}

// 0x48F950 — vtable +0x29C: set the path's wait time (+0x28; 0x48F990 passes
// 0.25 / 0.5).
MATCH_FUNC(0x48F950)
void C_vt61CE24::SetWait_48F950(float t)
{
    char* p = (char*)path_108;
    if (p != 0)
        *(float*)(p + 0x28) = t;
}

MATCH_FUNC(0x48F970)
int C_vt61CE24::Get_48F970()
{
    return id_04;
}

// 0x48F980 — slot +0x2A4 body: tail-call forwarder to 0x48F990.
MATCH_FUNC(0x48F980)
int C_vt61CE24::Follow_48F980()
{
    return FollowPath_48F990();
}

#ifndef MATCHED_NATIVE
// 0x48F990 — follow the movement path (+0x108, a chain of C_cluster_4A6990
// segments over world point lists); reached through the slot +0x2A4 jmp at
// 0x48F980. Count down the wait time (+0x28), measure the target (+0x24, a
// class-0x27 target also through its two 0x2E4 sub-objects) or the path end,
// advance the step index past reached or off-map points, pop finished
// segments (+0x08 link kind 1..3), re-plan a blocked leg (state 2: quadtree
// 0x483F00, fine obstruction path 0x4A7720, tile search 0x4A83B0) into a new
// segment chained in front, then steer toward the current point: scan for
// blockers (lower-id units get a 0.5 wait, blockers go to the 0x66DBC0 list),
// turn and pick the speed. 0 = moving, 1 = stopped/failed, 2 = arrived.
// Original quirks kept: the re-plan step after the 2nd quadtree search clears
// the new list and smooths it (the 0x483F00 result list is unused), the
// second bounds test reads collision z (+0x3C), and the failure path computes
// two distances it never uses.
// WIP (7184 vs 7189 bytes, ~1150 diff lines): logic, callees and block layout
// match; the rest is register allocation and the frame layout that follows
// from it. The original keeps `planned` in ebx through the whole state-2
// block (target, np, both quadtree pointers and the second FindPath result
// live in their stack homes); ours spills planned (its main web, prio 76 in
// ralog, loses ebx to the np split piece, quad, res and target pieces), and in
// the first target loop the original gives i ebx and splits target, ours the
// reverse. Frame 0x334 vs 0x344: our legDist vector d shares fwd's slot and
// one dword slot fewer. Small open items: the original rematerialises n-1
// (`lea ecx,[ebx-1]` ... `dec ebx`) at the two last-point distances where we
// CSE it; the l2 > l0 compare loads `fld st0; fld [cse]; fxch` (ours
// `fld [cse]; fld st1`); the original reloads +0x108 before the link-kind test
// and the state for the state-2 test. Tried: function/loop-scope locals,
// declaration orders, switch vs if-chain, a shared loop counter, permute.py
// (12 rounds, no gain), per-function pragmas.
#include "engine-late/T5E5CF0Map.hpp"
struct T48F990Master {            // unit master view: +0x16 class
    char pad_00[0x16];
    short class_16;               // +0x16
};
struct T48F990Obj {               // object found by the obstruction scan
    char pad_00[4];
    int id_04;                    // +0x04
    T48F990Master* master_08;     // +0x08
};
struct T48F990Hit { char pad_00[8]; T48F990Obj* obj_08; };
class T48F990Quad {
public:
    unsigned char FindPath_483F00(T48EAE0Pts* path, float sx, float sy, float gx, float gy,
                                  float r1, float r2, int unused, int nblk, int* blk);
};
class T48F990Quads {
public:
    T48F990Quad* GetQuadtree_487370(C_vt621200* m);
};
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
#include "types/gfx/C_cluster_46BE70.h"
class T48F990Finder {
public:
    unsigned char Find_4A83B0(int sx, int sy, int gx, int gy, C_vt61CE24* u, float r, int target,
                              float* len, int a9, int a10, T48EAE0Pts* path, char a12);
};
extern T48F990Finder g_66fa50;
extern unsigned int g_6219b0;
extern int g_64d4dc;
extern int g_64d4e0;
extern int g_64d4e4;
extern float g_653268;
extern int g_66e3fc;
extern int g_66dfe4[128];
extern int g_66dbc0[256];
extern Vector3 g_66f630;
void Clear_48BD10();
unsigned char __cdecl AddExclude_48BD20(C_vt61CE24* u);
void Smooth_48BD90(C_vt61CE24* obj, T48EAE0Pts* path);
void Scan_48BAF0(C_vt61CE24* obj, const Vector3& p0, const Vector3& p1, int* list, int count,
                 char draw, float scale);
int __cdecl sub_4A7720(const Vector3& from, const Vector3& to, float radius, float range,
                       int targetId, int* ids, int nids, int* blk, int nblk, T48EAE0Pts* path,
                       int* weights, char keepBounds, int a12);
int __cdecl sub_48BF10(int a1);
#define P48 ((C_cluster_4A6990*)path_108)
#define OW48 ((C_vt62D238*)owner_0c->world_8c)
#define CLS48(o) (((T48F990Master*)(o)->master_08)->class_16)
static inline C_vt62D238* W48() { return g_6645c4->world_41C; }
static inline Vector3* Last48(T48EAE0Pts* p)
{
    if (p->count_0c >= 2)
        return &p->data_14[p->count_0c - 1];
    return &g_66f630;
}
struct V48F990 : Vector3 {
    V48F990() { x = 0.0f; y = 0.0f; z = 0.0f; }
};
// logic-check 2026-12-16: imms 0x344/0x350 vs 0x334/0x340 = codegen: frame size (sub/add esp and esp-relative leas); ours has one 16-byte slot fewer
// WIP: 552 instructions differ (was 642; permute: swapped best2/d decls, decl reorders l0/l2 hitTarget/added, temps tmp1 world_time tmp2 lp.x tmp3 Project tmp4 e-diff tmp5 id tmp6 lp.x kept for gain, if->ternary planned, paren remove Dist cond, sqrt paren kept for gain, comm swaps, ++i/tries; cleaned neutral target/pt.z/ternary parens and restored fwd.z/=m). Left: register/scheduling differences.
// WIP: 525 instructions differ (was 552; permute: temps tmp7/tmp8 (with order), tmp9, tmp5 decl-before-lp, smooth-swap kept for gain; cleaned pad1/tparen/comm res/mask/inc). Left: register/scheduling differences.
// WIP: 513 instructions differ (was 525; permute: kept gain-driving tmp10 and tmp11 temps; restored neutral legDist/d decl order and ++i). Left: register/scheduling differences.
WIP_FUNC(0x48F990)
int C_vt61CE24::FollowPath_48F990()
{
    if (IsMode_52C620(2))
        return 1;
    float dt = OW48->DeltaSec_5EB2F0();
    int tries = 0;
    if (path_108 && P48->wait_28 > 0.0f) {
        P48->wait_28 -= dt;
        if (P48->wait_28 > 0.0f) {
            Stop_48F830();
            return 0;
        }
        P48->wait_28 = 0.0f;
    }
    V48F990 dir;
    V48F990 goal;
    int nblk = 0;
    while (1) {
        if (!path_108)
            return 1;
        T48EAE0Pts* pts = (T48EAE0Pts*)P48->entry_10;
        if (!pts) {
            pts = (T48EAE0Pts*)OW48->FindPath_5EACB0(P48->entryId_14);
            if (!pts)
                return 1;
            P48->entry_10 = (S4A6Child*)pts;
        }
        for (C_cluster_4A6990* n = P48; n; n = n->field_04)
            ;
        float best = 3.4028235e38f;
        C_vt61CE24* target = 0;
        if (P48->field_24 > -1) {
            target = OW48->GetObject_5EA420(P48->field_24);
            if (target) {
                best = Dist_52B460(target);
                if (CLS48(target) == 0x27) {
                    for (int i = 0; i < 2; ++i) {
                        C_vt61CE24* t = W48()->GetObject_5EA420(target->M_407C60(i));
                        if (t) {
                            float d = Dist_52B460(t) - 0.1f;
                            if (d < best)
                                best = d;
                        }
                    }
                }
            }
        }
        float dist = 3.4028235e38f;
        if (target) {
            dist = best;
        } else {
            C_cluster_4A6990* last = P48->LastNode_4A6A30();
            if (last) {
                T48EAE0Pts* lp = (T48EAE0Pts*)last->entry_10;
                if (lp || (lp = (T48EAE0Pts*)W48()->FindPath_5EACB0(last->entryId_14)) != 0) {
                    int cnt = lp->count_0c;
                    float tmp2 = lp->GetAt_4A6EE0(cnt - 1).x;
                    float tmp10 = lp->GetAt_4A6EE0(cnt - 1).z;
                    dist = Dist_52B510(tmp2, tmp10, 0);
                }
            }
        }
        if ((P48->categoryMask_30 & g_6219a8) > 0) {
            if ((P48->categoryMask_30 & g_6219ac) > 0) {
                if (P48->step_18 < pts->count_0c)
                    SetLocation_48CF00(pts->GetAt_4A6EE0(P48->step_18).x,
                                       pts->GetAt_4A6EE0(P48->step_18).z,
                                       pts->GetAt_4A6EE0(P48->step_18).y);
                P48->SetCategory_4A6B90(1, 0);
            }
            P48->SetCategory_4A6B90(0, 0);
            P48->step_18++;
            if (P48->step_18 < pts->count_0c) {
                if (pts->GetAt_4A6EE0(P48->step_18).x < master_08->radius_x_34
                    || pts->GetAt_4A6EE0(P48->step_18).z < master_08->radius_y_38
                    || pts->GetAt_4A6EE0(P48->step_18).x > OW48->map_34->width_8 - master_08->radius_x_34
                    || pts->GetAt_4A6EE0(P48->step_18).z > OW48->map_34->height_c - master_08->radius_y_38)
                    P48->step_18++;
            }
            if (!((pts->flags_20.v & g_6219a8) > 0)) {
                float d10 = Dist_52B510(pts->GetAt_4A6EE0(P48->step_18 - 1).x,
                                        pts->GetAt_4A6EE0(P48->step_18 - 1).z, 0);
                float d14;
                if (target) {
                    d14 = Dist_52B460(target) - P48->range_20 - 0.1f;
                    if (CLS48(target) == 0x27) {
                        for (int i = 0; i < 2; ++i) {
                            C_vt61CE24* t = W48()->GetObject_5EA420(target->M_407C60(i));
                            if (t) {
                                float d = Dist_52B460(t) - P48->range_20 - 0.1f;
                                if (d < d14)
                                    d14 = d;
                            }
                        }
                    }
                    if ((P48->categoryMask_30 & g_6219b0) > 0) {
                        d14 = 0.0f;
                        P48->SetCategory_4A6B90(2, 0);
                    }
                } else {
                    d14 = d10 - P48->range_20 - 0.1f;
                }
                if (P48->step_18 >= pts->count_0c) {
                    if (d14 < 1.0000000e-7f)
                        P48->state_1c = 4;
                    else if (!target && d14 < 1.0f && P48->field_0c)
                        P48->state_1c = 4;
                    else if (d10 < 1.0000000e-7f) {
                        if (P48->field_0c == 2) {
                            P48->state_1c = 6;
                            Stop_48F830();
                            return 1;
                        }
                        P48->state_1c = 4;
                    } else {
                        P48->step_18--;
                        P48->state_1c = 2;
                    }
                } else if (P48->field_0c > 0) {
                    P48->state_1c = 2;
                }
            } else {
                P48->step_18 = ((T48EAE0Pts*)P48->entry_10)->M_4A7140(P48->step_18 - 1, 1);
                P48->state_1c = 2;
            }
        }
        if (P48->state_1c == 4 || P48->state_1c == 5) {
            C_cluster_4A6990* next = P48->field_04;
            if (!next || best <= P48->range_20) {
                P48->Reset_4A6990();
                Stop_48F830();
                return 2;
            }
            int kind = P48->field_08;
            if (kind == 1) {
                P48->field_04 = 0;
                delete P48;
                path_108 = next;
                next->SetCategory_4A6B90(0, 1);
                continue;
            } else if (kind == 2) {
                P48->field_04 = 0;
                delete P48;
                path_108 = next;
                next->state_1c = 2;
                if (P48->entry_10 && (((T48EAE0Pts*)P48->entry_10)->flags_20.v & g_6219a8) > 0)
                    P48->step_18 = ((T48EAE0Pts*)P48->entry_10)->M_4A7140(P48->step_18, 1);
                continue;
            } else if (kind == 3) {
                P48->field_04 = 0;
                delete P48;
                path_108 = next;
                next->state_1c = 2;
                continue;
            }
        }
        if (P48->state_1c == 2) {
            Vector3 toPt = position_E4 - pts->GetAt_4A6EE0(P48->step_18);
            if (IsMode_52C620(1)) {
                if (!owner_0c->M_4AB200((unsigned char)byte_D5) || tries >= 3) {
                    Stop_48F830();
                    byte_D5++;
                    return 0;
                }
                owner_0c->Inc_4AB240();
                byte_D5 = 0;
                ++tries;
            }
            T48EAE0Pts* lp = (T48EAE0Pts*)((S4A69F0*)P48)->M_4A6A10();
            if (!lp)
                lp = (T48EAE0Pts*)W48()->FindPath_5EACB0(((S4A69F0*)P48)->M_4A69F0());
            if (!lp || !((lp->flags_20.v & g_6219a8) > 0)) {
                if (P48->M_4A6A90(1) <= 0) {
                    P48->M_4A6B70();
                    Stop_48F830();
                    return 1;
                }
            }
            SetByte_48E330(0);
            C_cluster_4A6990* np = new C_cluster_4A6990;
            if (!np) {
                P48->M_4A6B70();
                Stop_48F830();
                return 1;
            }
            T48EAE0Pts* nl = (T48EAE0Pts*)W48()->AddPath_5EACE0();
            if (!nl) {
                delete np;
                P48->M_4A6B70();
                Stop_48F830();
                return 1;
            }
            int planned = 0;
            int smoothed = 0;
            int linked = 0;
            float legDist;
            Vector3 d;
            if (!IsMode_52C620(1)) {
                nl->PushFront_4A6F50(position_E4);
                nl->Append_4A6FF0(pts->GetAt_4A6EE0(P48->step_18));
                nl->ComputeLength_4A70C0();
                planned = 1;
                goto check;
            }
            float best2;
            d = pts->GetAt_4A6EE0(P48->step_18) - position_E4;
            legDist = (float)sqrt((d.z * d.z + d.x * d.x));
            if (P48->field_0c == 2 && 1 == g_64d4e0 && legDist > g_653268) {
                T48F990Quad* quad = ((T48F990Quads*)W48()->obj_74)->GetQuadtree_487370(master_08);
                if (quad) {
                    float tr = 0.0f;
                    if (-1 != P48->field_24) {
                        C_vt61CE24* t = W48()->GetObject_5EA420(P48->field_24);
                        if (t)
                            tr = t->master_08->radius_x_34;
                    }
                    int res = quad->FindPath_483F00(nl, position_E4.x, position_E4.z,
                                                    pts->GetAt_4A6EE0(P48->step_18).x,
                                                    pts->GetAt_4A6EE0(P48->step_18).z,
                                                    tr + master_08->radius_x_34, P48->range_20, 0, 0, 0);
                    if (res != 3 && res != 4 && res != 0) {
                        planned = 1;
                        linked = 1;
                        Smooth_48BD90(this, nl);
                        smoothed = 1;
                        Vector3 e;
                        Vector3 tmp11 = pts->GetAt_4A6EE0(P48->step_18) - nl->GetAt_4A6EE0(nl->count_0c - 1);
                        e = tmp11;
                        if ((float)sqrt(e.z * e.z + e.x * e.x) > legDist) {
                            planned = 0;
                            nl->count_0c = 0;
                            smoothed = 0;
                        }
                    }
                } else {
                    nl->PushFront_4A6F50(position_E4);
                    nl->Append_4A6FF0(pts->GetAt_4A6EE0(P48->step_18));
                    planned = 1;
                    linked = 1;
                    smoothed = 1;
                }
                nl->ComputeLength_4A70C0();
                nl->time_1c = OW48->world_time_10;
            }
            best2 = 3.4028235e38f;
            if ((!planned || nl->count_0c <= 2) && g_64d4dc == 1 && legDist <= 10.0f) {
                planned = 0;
                linked = 0;
                nl->count_0c = 0;
                Clear_48BD10();
                AddExclude_48BD20(this);
                if (target)
                    AddExclude_48BD20(target);
                planned = sub_4A7720(position_E4, pts->GetAt_4A6EE0(P48->step_18),
                                     master_08->radius_x_34, P48->range_20, P48->field_24,
                                     g_66dfe4, g_66e3fc, g_66dbc0, nblk, nl,
                                     OW48->tbl_60[master_08->terrain_table_6E], 0, owner_0c->player_id);
                nl->ComputeLength_4A70C0();
                nl->time_1c = OW48->world_time_10;
                if (planned != 3 && planned != 4 && nl->length_18 > 1.0000000e-7f) {
                    planned = 1;
                    Vector3 e;
                    e = pts->GetAt_4A6EE0(P48->step_18) - nl->GetAt_4A6EE0(nl->count_0c - 1);
                    best2 = (float)sqrt(e.z * e.z + e.x * e.x);
                } else {
                    planned = smoothed;
                }
            }
            if (!planned && (legDist < 1.0f || best < 1.0f)) {
                linked = 0;
                Vector3 pt;
                pt = pts->GetAt_4A6EE0(P48->step_18);
                if (pt.x >= master_08->radius_x_34 && pt.z >= master_08->height_3c
                    && pt.x <= OW48->map_34->width_8 - master_08->radius_x_34
                    && pt.z <= OW48->map_34->height_c - master_08->radius_y_38) {
                    Clear_48BD10();
                    AddExclude_48BD20(this);
                    if (target)
                        AddExclude_48BD20(target);
                    Scan_48BAF0(this, position_E4, pts->GetAt_4A6EE0(P48->step_18), g_66dfe4, g_66e3fc, 1, 1.0f);
                    if (g_66e3f4 == 0) {
                        nl->count_0c = 0;
                        nl->PushFront_4A6F50(position_E4);
                        nl->Append_4A6FF0(pts->GetAt_4A6EE0(P48->step_18));
                        nl->time_1c = OW48->world_time_10;
                        nl->ComputeLength_4A70C0();
                        planned = 1;
                    }
                }
            }
            if (!planned || nl->count_0c < 2 || nl->length_18 < 0.01f) {
                if (!target ? legDist >= 1.0f
                            : Dist_52B460(target) >= 1.0f || target->master_08->id_10 == 0x2d) {
                    if (g_64d4e4 == 1) {
                        nl->count_0c = 0;
                        linked = 0;
                        planned = g_66fa50.Find_4A83B0((int)position_E4.x, (int)position_E4.z,
                                                       (int)pts->GetAt_4A6EE0(P48->step_18).x,
                                                       (int)pts->GetAt_4A6EE0(P48->step_18).z,
                                                       this, P48->range_20, P48->field_24, 0, -1, -1, nl, 0);
                        unsigned int tmp1 = OW48->world_time_10;
                        nl->time_1c = tmp1;
                        nl->ComputeLength_4A70C0();
                        if (nl->length_18 < 1.0000000e-7f) {
                            planned = 0;
                        } else {
                            Vector3 e;
                            Vector3 tmp4 = pts->GetAt_4A6EE0(P48->step_18) - nl->GetAt_4A6EE0(nl->count_0c - 1);
                            e = tmp4;
                            float l2 = (float)sqrt(e.z * e.z + e.x * e.x);
                            float l0 = (float)sqrt(d.z * d.z + d.x * d.x);
                            if (l2 > l0) {
                                best2 = l2;
                                nl->count_0c = 0;
                                nl->length_18 = 0.0f;
                            }
                        }
                    }
                }
            }
            if (!planned || nl->count_0c < 2 || nl->length_18 < 0.01f) {
                if (P48->field_0c == 2 && g_64d4e0 == 1 && legDist < g_653268) {
                    T48F990Quad* quad = ((T48F990Quads*)W48()->obj_74)->GetQuadtree_487370(master_08);
                    T48EAE0Pts tmp(-1);
                    if (quad) {
                        float tr = 0.0f;
                        if (P48->field_24 != -1) {
                            C_vt61CE24* t = W48()->GetObject_5EA420(P48->field_24);
                            if (t)
                                tr = t->master_08->radius_x_34;
                        }
                        int res = quad->FindPath_483F00(&tmp, position_E4.x, position_E4.z,
                                                        pts->GetAt_4A6EE0(P48->step_18).x,
                                                        pts->GetAt_4A6EE0(P48->step_18).z,
                                                        tr + master_08->radius_x_34, P48->range_20, 0, 0, 0);
                        Vector3 e;
                        e = pts->GetAt_4A6EE0(P48->step_18) - tmp.GetAt_4A6EE0(tmp.count_0c - 1);
                        if (res != 3 && res != 4 && res != 0) {
                            float len = (float)sqrt(e.z * e.z + e.x * e.x);
                            if (best2 > len) {
                                planned = 1;
                                nl->count_0c = 0;
                                linked = 1;
                                Smooth_48BD90(this, nl);
                                nl->ComputeLength_4A70C0();
                                nl->time_1c = OW48->world_time_10;
                                if (nl->length_18 < g_653268) {
                                    planned = 0;
                                    nl->count_0c = 0;
                                }
                            }
                        }
                    }
                }
            }
    check:
            if (nl->count_0c > 1 && !(nl->length_18 < 1.0000000e-7f)) {
                P48->state_1c = 0;
                P48->field_2c = 10;
                if (P48->field_0c == 2 && linked == 1) {
                    np->M_4A6AC0((S4A6Child*)nl, P48->field_20, P48->field_24);
                    if (planned == 1)
                        np->M_4A6B50((int)P48, 1);
                    else
                        np->M_4A6B50((int)P48, 2);
                    np->field_0c = 1;
                    np->field_20 = P48->field_20;
                    np->field_24 = P48->field_24;
                    path_108 = np;
                    pts = nl;
                    if (g_64d4dc == 1 || g_64d4e4 == 1)
                        continue;
                } else {
                    np->M_4A6B10((S4A6Child*)nl);
                    planned == 1 ? np->M_4A6B50((int)P48, 1) : np->M_4A6B50((int)P48, 2);
                    pts = nl;
                    np->field_0c = 0;
                    np->field_20 = P48->field_20;
                    np->field_24 = P48->field_24;
                    path_108 = np;
                }
            } else {
                delete np;
                W48()->RemovePath_5EAD90((TWorldPath*)nl);
                float tmp8 = pts->GetAt_4A6EE0(P48->step_18 - 1).z;
                float tmp7 = pts->GetAt_4A6EE0(P48->step_18 - 1).x;
                Dist_52B510(tmp7, tmp8, 0);
                if (target) {
                    Dist_52B460(target);
                    if ((P48->categoryMask_30 & g_6219b0) > 0)
                        P48->SetCategory_4A6B90(2, 0);
                }
                if (planned == 1 && dist <= P48->range_20) {
                    if (!((pts->flags_20.v & g_6219a8) > 0)) {
                        Stop_48F830();
                        return 2;
                    }
                    P48->SetCategory_4A6B90(0, 1);
                    continue;
                }
                if (P48->step_18 < pts->count_0c - 1) {
                    P48->SetCategory_4A6B90(0, 1);
                    continue;
                }
                if (P48->M_4A6A90(0) > 0) {
                    SetWait_48F950(0.25f);
                    Stop_48F830();
                    return 0;
                }
                if ((pts->flags_20.v & g_6219a8) > 0) {
                    SetWait_48F950(0.5f);
                    return 0;
                }
                if (P48->field_0c >= 2 || P48->HasMoreSteps_4A6A50() != 1) {
                    P48->M_4A6B70();
                    Stop_48F830();
                    return 1;
                }
                P48->state_1c = 5;
                continue;
            }
        }
        {
            Vector3 d;
            d = position_E4 - pts->GetAt_4A6EE0(P48->step_18);
            if ((float)sqrt(d.x * d.x + (Z_48EAE0(d) * Z_48EAE0(d))) < 1.0000000e-7f) {
                P48->SetCategory_4A6B90(1, 1);
                P48->SetCategory_4A6B90(0, 1);
                continue;
            }
        }
        Dir_4919E0(&position_E4, &pts->GetAt_4A6EE0(P48->step_18), &dir);
        Vector3 to;
        int cls;
        Vector3 tmp3 = Project_492040(&dir, dt);
        to = tmp3;
        cls = Classify_491B50(&pts->GetAt_4A6EE0(P48->step_18), &position_E4, &to);
        if (cls == 2) {
            P48->SetCategory_4A6B90(1, 1);
            P48->SetCategory_4A6B90(0, 1);
            continue;
        }
        if (cls == 1 || field_128 > 2) {
            P48->SetCategory_4A6B90(1, 1);
            P48->SetCategory_4A6B90(0, 1);
        }
        (Vector3&)goal = pts->GetAt_4A6EE0(P48->step_18);
        {
            Vector3 nxt;
            if (P48->step_18 >= pts->count_0c - 1)
                nxt = pts->GetAt_4A6EE0(P48->step_18);
            else
                nxt = pts->GetAt_4A6EE0(P48->step_18 + 1);
        }
        {
            C_cluster_46BE70* grp = (C_cluster_46BE70*)OW48->FindEffect_5EB0F0(group_id_78);
            if (IsMode_52C620(1)) {
                Clear_48BD10();
                AddExclude_48BD20(this);
                Scan_48BAF0(this, position_E4, to, g_66dfe4, g_66e3fc, 0, 1.0f);
                if (g_66e3f4 > 0) {
                    int added = 0;
                    int hitTarget = 0;
                    for (int i = 0; i < g_66e3f4; i++) {
                        T48F990Obj* ho = ((T48F990Hit*)g_66e380[i])->obj_08;
                        if (!ho)
                            continue;
                        C_vt61CE24* o = (C_vt61CE24*)sub_48BF10((int)OW48->GetObject_5EA420(ho->id_04));
                        if (!o)
                            continue;
                        int tmp9 = o->id_04;
                        if (pts->FindIndex_4A7240(tmp9) == 1)
                            continue;
                        int tmp5 = o->id_04;
                        T48EAE0Pts* lp = (T48EAE0Pts*)((S4A69F0*)P48)->M_4A6A10();
                        if (lp && lp->FindIndex_4A7240(tmp5) == 1)
                            continue;
                        if (P48->field_24 >= 0 && o->id_04 == P48->field_24)
                            hitTarget = 1;
                        if (grp && !grp->M_46C690(id_04)) {
                            short c = ((T48F990Hit*)g_66e380[i])->obj_08->master_08->class_16;
                            if (c != 3 && c != 0x1b && c != 0x27 && c != 0x34)
                                continue;
                        }
                        if (pts->time_1c < (unsigned int)o->MoveTime_407CF0()) {
                            added++;
                            if (nblk < 256) {
                                g_66dbc0[nblk] = o->id_04;
                                nblk++;
                            }
                        }
                    }
                    Avoid_4915B0(&to);
                    if (g_66e3f4 == 1 && hitTarget == 1) {
                        P48->SetCategory_4A6B90(0, 1);
                        P48->SetCategory_4A6B90(2, 1);
                        continue;
                    }
                    if (added > 0) {
                        for (int j = 0; j < g_66e3f4; j++) {
                            T48F990Obj* ho = ((T48F990Hit*)g_66e380[j])->obj_08;
                            if (!ho)
                                continue;
                            if (P48->field_24 >= 0 && ho->id_04 == P48->field_24)
                                continue;
                            C_vt61CE24* o = (C_vt61CE24*)sub_48BF10((int)OW48->GetObject_5EA420(ho->id_04));
                            if (!o)
                                continue;
                            if (o->Get_48F970() > Get_48F970())
                                o->SetWait_48F950(0.5f);
                        }
                        C_cluster_4A6990* nx = P48->field_04;
                        if (!nx) {
                            Stop_48F830();
                            return 1;
                        }
                        nx->state_1c = 2;
                        P48->field_04 = 0;
                        delete P48;
                        path_108 = nx;
                        continue;
                    }
                }
            }
        }
        if (target) {
            float dd = Dist_52B460(target) - P48->range_20;
            if (CLS48(target) == 0x27) {
                for (int k = 0; k < 2; k++) {
                    C_vt61CE24* t = W48()->GetObject_5EA420(target->M_407C60(k));
                    if (t) {
                        float d = Dist_52B460(t) - P48->range_20;
                        if (d < dd)
                            dd = d;
                    }
                }
            }
            if (dd < 1.0000000e-7f) {
                P48->SetCategory_4A6B90(0, 1);
                continue;
            }
        } else if (!((pts->flags_20.v & g_6219a8) > 0) && P48->range_20 > 0.1f) {
            T48EAE0Pts* lp = (T48EAE0Pts*)((S4A69F0*)P48)->M_4A6A10();
            if (lp) {
                int cnt = lp->count_0c;
                C_cluster_4A6990* path = P48;
                float tmp6 = lp->GetAt_4A6EE0(cnt - 1).x;
                if (Dist_52B510(tmp6, lp->GetAt_4A6EE0(cnt - 1).z, 0)
                    - path->range_20 < 1.0000000e-7f) {
                    path->Reset_4A6990();
                    Stop_48F830();
                    return 2;
                }
            }
        }
        break;
    }
    {
        Vector3 fwd = forward_F0;
        if (IsMode_52C620(3) || IsMode_52C620(4)) {
            double m = sqrt(fwd.x * fwd.x + fwd.z * fwd.z);
            fwd.x /= m;
            fwd.y = g_61c584 / m;
            fwd.z /= m;
        }
        int clamped = 0;
        float ang = TurnAngle_491AA0(&fwd, &dir, dt, &clamped);
        if (!((P48->categoryMask_30 & g_6219a8) > 0))
            Rotate_48F6A0(ang);
        T48EAE0Pts* lp = (T48EAE0Pts*)((S4A69F0*)P48)->M_4A6A10();
        if (lp && fabs(Last48(lp)->x - goal.x) < 0.5 && fabs(Last48(lp)->z - goal.z) < 0.5)
            UpdateSpeed_491CF0(&goal, 1, clamped);
        else
            UpdateSpeed_491CF0(&goal, 0, clamped);
    }
    return 0;
}
#undef P48
#undef OW48
#undef CLS48
#endif

#ifndef MATCHED_NATIVE
// 0x4915B0 — push the candidate position *pos out of every unit found by the
// last obstruction scan (g_66e380[0..g_66e3f4)) along the line from the
// unit's position (+0xE4); returns the number of pushes (*pos updated when > 0).
struct T4915B0Node { char pad_00[4]; int id_04; };
struct T4915B0Hit { char pad_00[8]; T4915B0Node* node_08; };
int __cdecl sub_48BF10(int a1);
// WIP: only the frame slots of d and len are swapped (original len at
// [esp+0x24], d at +0x28). slotlog: the >0x80 frame is a quicksort on
// refs*1000/size over creation order; ours (d refs 15, len 4) sorts d first,
// the original needs d refs <= 12 or len refs 5 plus a creation-order move.
// Tried: d/e/len at function scope, Magnitude() vs explicit sqrt,
// `len = (d = ...).Magnitude()`, symbol pads 0..63, permute (no gain).
// W8: slotlog refs tz7 hits5 len4 i3 p19 d15 e7 (12-byte rest 6, 4 $T 1). A
// list+K&R-qsort simulation finds no refs combination (len 3-8, hits 3-8, d
// 10-17, tz 5-8, i 2-4) giving the original order: likely a slot shared with
// another local, or an extra one. Park.
WIP_FUNC(0x4915B0)
int C_vt61CE24::Avoid_4915B0(Vector3* pos)
{
    int hits = 0;
    Vector3 p = *pos;
    for (int i = 0; i < g_66e3f4; i++) {
        Vector3 lo, hi, olo, ohi, ov, d, e;
        T4915B0Hit* h = (T4915B0Hit*)g_66e380[i];
        lo.x = p.x - master_08->radius_x_34;
        lo.z = p.z - master_08->radius_y_38;
        hi.x = p.x + master_08->radius_x_34;
        hi.z = p.z + master_08->radius_y_38;
        T4915B0Node* n = h->node_08;
        if (n == 0)
            continue;
        C_vt61CE24* o = (C_vt61CE24*)sub_48BF10((int)((T48D580Owner*)owner_int_0c)->f8c->GetObject_5EA420(n->id_04));
        if (o == 0)
            continue;
        if (o->Get_48E2D0() > g_61c584)
            continue;
        olo.x = o->world_x_38 - o->master_08->radius_x_34;
        olo.z = o->world_y_3c - o->master_08->radius_y_38;
        ohi.x = o->master_08->radius_x_34 + o->world_x_38;
        ohi.z = o->master_08->radius_y_38 + o->world_y_3c;
        if (i > 0 && (hi.x < olo.x || hi.z < olo.z || lo.x > ohi.x || lo.z > ohi.z))
            continue;
        d = p - position_E4;
        float len = d.Magnitude();
        if (len < g_61d998) {
            *pos = position_E4;
            return hits;
        }
        if (position_E4.x < o->Position_407CB0().x)
            ov.x = hi.x - olo.x;
        else
            ov.x = ohi.x - lo.x;
        if (position_E4.z < o->Position_407CB0().z)
            ov.z = hi.z - olo.z;
        else
            ov.z = ohi.z - lo.z;
        float tx, tz, t;
        if (d.x > g_61c584)
            tx = ov.x * len / (float)fabs(d.x);
        else
            tx = g_61c584;
        if (d.z > g_61c584)
            tz = ov.z * len / (float)fabs(d.z);
        else
            tz = 0;
        if (tx < g_61d998 && tz < g_61d998)
            continue;
        if ((tx < tz && tx > g_61d998) || tz < g_61d998)
            t = tx;
        else if (tz > g_61d998)
            t = tz;
        else
            continue;
        t /= len;
        hits++;
        if (t <= g_61c584) {
            p = position_E4;
        } else {
            p.x = p.x - t * d.x;
            p.z = p.z - t * d.z;
        }
        e = *pos - p;
        if (e.Magnitude() < g_61d998)
            break;
    }
    if (hits > 0)
        *pos = p;
    return hits;
}
#endif

MATCH_FUNC(0x4919A0)
double C_vt61CE24::Get_4919A0(int unused)
{
    (void)unused;
    int* v2 = (int*)this->sprite_10;
    if (v2 && *(float*)((char*)v2 + 100) > 0.0)
        return *(float*)((char*)this->master_08 + 196) * *(float*)((char*)v2 + 100);
    else
        return *(float*)((char*)this->master_08 + 196);
}

// Unit direction from a to b in the ground plane (y dropped); the facing
// vec_F0 when a == b. Always 1. The b - a temp goes through a by-value copy
// helper (loads into ecx/edx/esi, then stores), as in 0x489CD0.
static inline void CopyV_4919E0(Vector3* d, Vector3 s) { *d = s; }
MATCH_FUNC(0x4919E0)
int C_vt61CE24::Dir_4919E0(Vector3* a, Vector3* b, Vector3* out)
{
    if (a->x == b->x && a->y == b->y && a->z == b->z) {
        *out = forward_F0;
        return 1;
    }
    CopyV_4919E0(out, *b - *a);
    out->y = 0.0f;
    out->Normalize();
    return 1;
}

// Unit type at [this+0x08]: slot +0x58 gives the turn rate.
class T491AA0Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
    virtual void s14(); virtual void s15();
    virtual float TurnRate();              // +0x58
};

// Signed turn from b toward a: the angle between them, clamped to
// turn rate * scale (*clamped says whether it was), negated when the cross
// product b x a points up (+y).
MATCH_FUNC(0x491AA0)
float C_vt61CE24::TurnAngle_491AA0(Vector3* a, Vector3* b, float scale, int* clamped)
{
    float ang = b->Angle(*a);
    float r = ((T491AA0Unit*)master_08)->TurnRate() * scale;
    if (ang > r) {
        if (ang < 0.0f)
            ang = -r;
        else
            ang = r;
        *clamped = 1;
    } else {
        *clamped = 0;
    }
    Vector3 c;
    c = b->Cross(*a);
    if (c.y > 0.0f)
        return -ang;
    return ang;
}

// Where does c lie relative to segment a-b: 1 = at a (or a==c), 2 = past b
// from a's side within reach, 0 = farther from b than a is. Modes 3/4 compare
// in the ground plane (y dropped).
MATCH_FUNC(0x491B50)
int C_vt61CE24::Classify_491B50(Vector3* a, Vector3* b, Vector3* c)
{
    Vector3 ab, ac, cb;
    ab = *a - *b;
    ac = *a - *c;
    cb = *c - *b;
    if (IsMode_52C620(3) || IsMode_52C620(4)) {
        ab.y = 0.0f;
        ac.y = 0.0f;
    }
    float lab = ab.Magnitude();
    float lac = ac.Magnitude();
    if (lac < g_61d998)
        return 1;
    float lcb = cb.Magnitude();
    if (lcb > lab) {
        if (lab < lac)
            return 2;
        return 1;
    }
    return 0;
}

// 0x491CA0 — vtable +0x2B8: movement record speed (+0x08) scaled by the unit
// type's slot +0x48 over slot +0x4C; 0 without a record.
class T491CA0Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void s10(); virtual void s11();
    virtual float V48();          // +0x48
    virtual float V4C();          // +0x4C
};
MATCH_FUNC(0x491CA0)
float C_vt61CE24::Speed_491CA0()
{
    if (mover_110 == 0)
        return g_61c584;
    return ((T491CA0Unit*)master_08)->V48() * ((float*)mover_110)[2] / ((T491CA0Unit*)master_08)->V4C();
}

// Unit type at [this+0x08]: slots +0x40/+0x44 give the min/max speed on a
// terrain id.
class T491CF0Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual float MinSpeed(int terrain);   // +0x40
    virtual float MaxSpeed(int terrain);   // +0x44
};

// Pick the move speed toward target: the terrain's minimum with no movement
// record; the maximum in mode 1 (and reset +0x274); otherwise the maximum
// when one turning step along vec_FC (side chosen by the cross product with
// the facing) already lands within speed of the target, else the minimum
// when the record's height is below the terrain height. atEnd (0x48F990: the
// goal is the path's last point) is unused.
MATCH_FUNC(0x491CF0)
int C_vt61CE24::UpdateSpeed_491CF0(Vector3* target, int atEnd, int mode)
{
    float lo = ((T491CF0Unit*)master_08)->MinSpeed(((TMap492040*)((TOwner492040*)owner_int_0c)->world->map_34)->rows[(int)position_E4.z][(int)position_E4.x].f5);
    float hi = ((T491CF0Unit*)master_08)->MaxSpeed(((TMap492040*)((TOwner492040*)owner_int_0c)->world->map_34)->rows[(int)position_E4.z][(int)position_E4.x].f5);
    if (mover_110 == 0) {
        SetSpeed_48F540(lo);
        return 1;
    }
    float h = Get_4919A0(((TMap492040*)((TOwner492040*)owner_int_0c)->world->map_34)->rows[(int)position_E4.z][(int)position_E4.x].f5);
    Vector3 d;
    d = *target - position_E4;
    Vector3 dir = d;
    dir.Normalize();
    float ang = forward_F0.Angle(dir);
    float speed = Speed_491CA0();
    if (mode == 1) {
        SetSpeed_48F540(hi);
        SetPathZ_48F490(0);
        return 1;
    }
    if (((TPath492040*)mover_110)->pos.z > g_61C584 && fabs(ang) > 0.0000001f) {
        Vector3 c;
        c = dir.Cross(forward_F0);
        Vector3 u = side_FC;
        if (c.y > g_61C584)
            u = -u;
        u.x *= speed;
        u.y *= speed;
        u.z *= speed;
        const Vector3& e = position_E4;
        u.x += e.x;
        u.y += e.y;
        u.z += e.z;
        Vector3 r;
        r = *target - u;
        if (r.Magnitude() < speed) {
            SetSpeed_48F540(hi);
            return 1;
        }
    }
    if (((TPath492040*)mover_110)->pos.z < h)
        SetSpeed_48F540(lo);
    return 1;
}

// Position after t along the movement record, clamped to the terrain height
// at the current tile, then advanced along dir.
MATCH_FUNC(0x492040)
Vector3 C_vt61CE24::Project_492040(Vector3* dir, float t)
{
    if (mover_110 == 0)
        return position_E4;
    Vector3 p;
    p = ((TPath492040*)mover_110)->pos + t * ((TPath492040*)mover_110)->vel;
    float h = Get_4919A0(((TMap492040*)((TOwner492040*)owner_int_0c)->world->map_34)->rows[(int)position_E4.z][(int)position_E4.x].f5);
    if (p.z > h || p.z <= 0.0f)
        p.z = h;
    Vector3 r;
    r = position_E4 + (p.z * t) * *dir;
    return r;
}

// 0x492180 — vtable +0x2C4: the path's point list has flag 0x6219A8 set.
MATCH_FUNC(0x492180)
int C_vt61CE24::PathFlag_492180()
{
#ifndef MATCHED_NATIVE
    if (path_108 && ((T48EAE0Path*)path_108)->pts_10)
        return 0u < (((T48EAE0Path*)path_108)->pts_10->flags_20.v & g_6219a8);
#endif
    return 0;
}

MATCH_FUNC(0x4921B0)
int C_vt61CE24::UseCC_4921B0()
{
    int* p = ((S492100Sub*)master_08)->field_cc;
    if (p != 0) {
        SetGraphic_52A380((int)p);
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x4921D0)
int C_vt61CE24::UseC8_4921D0()
{
    int* p = ((S492100Sub*)master_08)->field_c8;
    if (p != 0) {
        SetGraphic_52A380((int)p);
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x4921F0)
int C_vt61CE24::M_4921F0()
{
    char* q = ((T4921F0*)master_08)->field_18;
    if (q != 0) {
        SetGraphic_52A380((int)q);
        return 1;
    }
    return 0;
}

// 0x492350 — walk to the reachable tile next to the rectangle (x0,y0)-(x1,y1)
// nearest the unit (0x4923D0), unless busy (slot +0xD4).
MATCH_FUNC(0x492350)
void C_vt61CE24::Goto_492350(int x0, int y0, int x1, int y1)
{
    int x = 0;
    int y = 0;
    if (M_48CB90())
        return;
    if (Near_4923D0(x0, y0, x1, y1, &x, &y))
        MoveTo_408200(0, (float)x + 0.5f, (float)y + 0.5f, world_z_40);
}

// Distance from the unit to a point (0x52B510) and the map size behind the
// owner (+0x0C -> +0x8C world -> +0x34 map).
struct T4926B0Map { char pad_00[8]; int w_08; int h_0c; };
struct T4926B0Owner { char pad_00[0x8c]; C_vt62D238* world_8c; };
class T4926B0Proto {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20();
    virtual char Blocked_24(int owner, float x, float y, float z, int a5, int a6, int a7,
                            int a8, int a9, int a10, C_vt61CE24* u, int a12);
};

// 0x4923D0 — search the ring of tiles just outside (x0,y0)-(x1,y1): start on
// the side nearest the unit, then walk two cursors around the ring, keeping
// the reachable tile (0x4926B0) closest to the unit in (*outX, *outY).
// The loop test reads cursor slot [2] (never written) in the original too.
// WIP: semantics complete; diff is register allocation (orig: esi=x/edi=side
// in phase 1, esi=s/ebp=x0 with 3/1/2 in ecx/edi/edx in the walk; ours swaps
// them) plus the first switch: the original has no `cmp 3; ja` range check
// (tried int/unsigned/&3/uchar side). pt[2][3] (y row first) fixes the cursor
// stack slots; separate xs/ys arrays land swapped whatever the decl order.
// W8: `default: __assume(0);` drops the first switch's range check, and
// count before found/best fixes the entry stores (185 -> 178). Left: the
// original keeps x0 in ebp through phase 1 (`lea edx,[ebp-1]`) and xs[0] in
// esi, reloading ys[0] after CanReach; ours splits x0 (`dec ebp`) and caches
// both cursors (xs[0] ebp, ys[0] esi).
// WIP: 128 instructions differ (was 132; permute: moved s decl before side-if and ys[1]=ys[0] after side-if kept for gain; repaired invalid pre-switch tx/ty reads and restored count-- at loop top). Left: register/scheduling differences.
WIP_FUNC(0x4923D0)
char C_vt61CE24::Near_4923D0(int x0, int y0, int x1, int y1, int* outX, int* outY)
{
    int ux = (int)world_x_38;
    int uy = (int)world_y_alias_3c;
    char found;
    float best;
    int count;
    int ty, tx;
    int dirs[2];
    int pt[2][3];   // pt[0] = y cursors, pt[1] = x cursors
#define xs pt[1]
#define ys pt[0]
    xs[0] = 0;
    ys[0] = 0;
    count = (y1 - y0) * 2 - x0 + x1 + 3;
    found = 0;
    best = 999.0f;
    int side = (ux - x0 > x1 - ux) ? 2 : 0;
    switch (side) {
    case 2:
        ys[0] = uy;
        xs[0] = x1 + 1;
        break;
    case 0:
        ys[0] = uy;
        xs[0] = x0 - 1;
        break;
    case 1:
        xs[0] = ux;
        ys[0] = y0 - 1;
        break;
    case 3:
        xs[0] = ux;
        ys[0] = y1 + 1;
        break;
    default:
        __assume(0);
    }
    if (CanReach_4926B0(xs[0], ys[0])) {
        *outX = xs[0];
        *outY = ys[0];
        best = ((C_vt627094*)this)->Dist_52B510((float)*outX + 0.5f, (float)ys[0] + 0.5f, 0);
        found = 1;
    }
    xs[1] = xs[0];
    int s = 0;
    if (side == 2 || side == 0) {
        dirs[0] = 0;
        dirs[1] = 1;
    } else {
        dirs[0] = 2;
        dirs[1] = 3;
    }
    ys[1] = ys[0];
    do {
        count--;
        switch (dirs[s]) {
        case 0:
            if (ys[s] > y0)
                ys[s]--;
            else if (xs[s] <= x0) {
                dirs[s] = 3;
                xs[s]++;
            } else {
                dirs[s] = 2;
                xs[s]--;
            }
            break;
        case 1:
            if (ys[s] < y1)
                ys[s]++;
            else if (xs[s] <= x0) {
                dirs[s] = 3;
                xs[s]++;
            } else {
                dirs[s] = 2;
                xs[s]--;
            }
            break;
        case 2:
            if (xs[s] > x0)
                xs[s]--;
            else if (ys[s] <= y0) {
                dirs[s] = 1;
                ys[s]++;
            } else {
                dirs[s] = 0;
                ys[s]--;
            }
            break;
        case 3:
            if (xs[s] < x1)
                xs[s]++;
            else if (ys[s] <= y0) {
                dirs[s] = 1;
                ys[s]++;
            } else {
                dirs[s] = 0;
                ys[s]--;
            }
            break;
        }
        ty = ys[s];
        tx = xs[s];
        if (CanReach_4926B0(tx, ty)) {
            float d = ((C_vt627094*)this)->Dist_52B510((float)tx + 0.5f, (float)ty + 0.5f, 0);
            if (d < best) {
                best = d;
                *outX = tx;
                *outY = ty;
                found = 1;
            }
        }
        s = s != 1;
    } while (xs[0] != xs[2] && ys[0] != ys[2] && count > 0);
#undef xs
#undef ys
    return found;
}

// 0x4926B0 — can the unit get to tile (x, y): the (buggy, always-false)
// bounds tests, the proto's +0x24 blocked test, then the 0x4A7900 path.
MATCH_FUNC(0x4926B0)
char C_vt61CE24::CanReach_4926B0(int x, int y)
{
    if (x < 0 && x >= ((T4926B0Map*)((T4926B0Owner*)owner_int_0c)->world_8c->map_34)->w_08)
        return 0;
    if (y < 0 && y >= ((T4926B0Map*)((T4926B0Owner*)owner_int_0c)->world_8c->map_34)->h_0c)
        return 0;
    float fy = (float)y + 0.5f;
    float fx = (float)x + 0.5f;
    if (((T4926B0Proto*)master_08)->Blocked_24(owner_int_0c, fx, fy, 0, 0, 0, 0, 0, 0, 1, this, 1))
        return 0;
    Vector3 to;
    to.x = fx;
    to.y = 0;
    to.z = fy;
    return (char)Path_4A7900(this, -1, position_E4, to, 0, 0, -1, -1, 1, 0, 0);
}

MATCH_FUNC(0x52A440)
void C_vt61CE24::M_52A440(int v)
{
    if (sprite_list_18 != 0)
        ((T41A820*)sprite_list_18)->Remove_41A820(v);
}



class S57SetBulk {
public:
    void SetInt_573F50(int v);
};

// 0x538140 — tail-call forwarder to 0x48CB20.
extern void sub_48CB20();

// 0x53CC50 — thiscall forwarder to 0x52AC50.
class T52AC50 {
public:
    void Other_52AC50(int a1);
};

class Td532eb0 {
public:
    void Other_532eb0();
};
#include "sim/C_vt627844.hpp"

// sub_5336C0 (VA 0x5336C0) - C_vt627844 slot +0x24 update: class-specific
// resource gain/decay on field_44, the +0x19d sprite overlay toggle, then the
// base update 0x435AD0 and hp regeneration for ids 0x2b4/0x2b6.
// master (prototype) object
class T5336C0Master {
public:
    char pad_00[0x10];
    short field_10;               // +0x10 id
    char pad_12[0x16 - 0x12];
    short field_16;               // +0x16 class
    char pad_18[0x2a - 0x18];
    short field_2a;               // +0x2a max hp
    char pad_2c[0x1ac - 0x2c];
    int field_1ac;                // +0x1ac
    unsigned char field_1b0;      // +0x1b0
};
class T5336C0World {
public:
    char pad_00[0x18];
    short field_18;               // +0x18
    char pad_1a[0x44 - 0x1a];
    int* field_44;                // +0x44
    char pad_48[0xa8 - 0x48];
    float field_a8;               // +0xa8
};
class T5336C0Attr {
public:
    char pad_00[0x8c];
    float field_8c;               // +0x8c
    char pad_90[0xa8 - 0x90];
    float field_a8;               // +0xa8
    char pad_ac[0x104 - 0xac];
    float field_104;              // +0x104
    char pad_108[0x14c - 0x108];
    float field_14c;              // +0x14c
    char pad_150[0x180 - 0x150];
    float field_180;              // +0x180
};
class T5336C0Player {
public:
    char pad_00[0x8c];
    T5336C0World* field_8c;       // +0x8c
    char pad_90[0xa8 - 0x90];
    T5336C0Attr* field_a8;        // +0xa8
};
class T5336C0Sprites {
public:
    void Add_41A760(int id, int a, int b, int c, short d);
    void Remove_41A820(int id);
    void Set_41AC00(int id, unsigned char v);
};
class T5336C0Check4175B0 { public: int Check_4175B0(); };
class T5336C0Check4060A0 { public: bool Check_4060A0(); };

class C_vt627844;
class T5336C0Vt {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01c(); virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c(); virtual void v040(); virtual void v044();
    virtual void v048(); virtual void v04c(); virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c(); virtual void v070(); virtual void v074();
    virtual void v078(); virtual void v07c(); virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08c();
    virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09c(); virtual void v0a0(); virtual void v0a4();
    virtual void v0a8(); virtual void v0ac(); virtual void v0b0(); virtual void v0b4(); virtual void v0b8(); virtual void v0bc();
    virtual void v0c0(); virtual void v0c4(); virtual void v0c8(); virtual void v0cc(); virtual void v0d0(); virtual void v0d4();
    virtual void v0d8(); virtual void v0dc(); virtual void v0e0(); virtual void v0e4(); virtual void v0e8(); virtual void v0ec();
    virtual void v0f0(); virtual void v0f4(); virtual void v0f8(); virtual void v0fc(); virtual void v100(); virtual void v104();
    virtual void v108(); virtual void v10c(); virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11c();
    virtual void v120(); virtual void v124(); virtual void v128(); virtual void v12c(); virtual void v130(); virtual void v134();
    virtual void v138(); virtual void v13c(); virtual void v140(); virtual void v144(); virtual void v148(); virtual void v14c();
    virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15c(); virtual void v160(); virtual void v164();
    virtual void v168(); virtual void v16c(); virtual void v170(); virtual void v174(); virtual void v178(); virtual void v17c();
    virtual void v180(); virtual void v184(); virtual void v188(); virtual void v18c(); virtual void v190(); virtual void v194();
    virtual void v198(); virtual void v19c(); virtual void v1a0(); virtual void v1a4(); virtual void v1a8(); virtual void v1ac();
    virtual void v1b0(); virtual void v1b4(); virtual void v1b8(); virtual void v1bc(); virtual void v1c0(); virtual void v1c4();
    virtual void v1c8(); virtual void v1cc(); virtual void v1d0(); virtual void v1d4(); virtual void v1d8(); virtual void v1dc();
    virtual void v1e0(); virtual void v1e4(); virtual void v1e8(); virtual void v1ec(); virtual void v1f0(); virtual void v1f4();
    virtual void v1f8(); virtual void v1fc(); virtual void v200(); virtual void v204(); virtual void v208(); virtual void v20c();
    virtual void v210(); virtual void v214(); virtual void v218(); virtual void v21c(); virtual void v220(); virtual void v224();
    virtual void v228(); virtual void v22c(); virtual void v230(); virtual void v234(); virtual void v238(); virtual void v23c();
    virtual void v240(); virtual void v244(); virtual void v248(); virtual void v24c(); virtual void v250(); virtual void v254();
    virtual void v258(); virtual void v25c(); virtual void v260(); virtual void v264(); virtual void v268(); virtual void v26c();
    virtual void v270(); virtual void v274(); virtual void v278(); virtual void v27c(); virtual void v280(); virtual void v284();
    virtual void v288(); virtual void v28c(); virtual void v290(); virtual void v294(); virtual void v298(); virtual void v29c();
    virtual void v2a0(); virtual void v2a4(); virtual void v2a8(); virtual void v2ac(); virtual void v2b0(); virtual void v2b4();
    virtual void v2b8(); virtual void v2bc(); virtual void v2c0(); virtual void v2c4(); virtual void v2c8(); virtual void v2cc();
    virtual void v2d0(); virtual void v2d4(); virtual void v2d8(); virtual void v2dc(); virtual void v2e0(); virtual void v2e4();
    virtual void v2e8(); virtual void v2ec(); virtual void v2f0(); virtual void v2f4(); virtual void v2f8(); virtual void v2fc();
    virtual void v300(); virtual void v304(); virtual void v308(); virtual void v30c(); virtual void v310(); virtual void v314();
    virtual void v318(); virtual void v31c(); virtual void v320(); virtual void v324(); virtual void v328(); virtual void v32c();
    virtual void V330(float x, float y, float z, C_vt627844* o, int a, int b);  // +0x330
};


class Td55cd10 {
public:
    void Other_55cd10();
};



#include "sim/C_vt627094.hpp"
MATCH_FUNC(0x52ADE0)
void C_vt627094::Call_52ADE0(int v)
{
    if (sprite_10 != 0 && sprite_list_18 != 0)
        sprite_list_18->Set_1C((int)sprite_10, v);
}


// sub_52AE00 (VA 0x52AE00) - member: when both +0x10 and +0x18 are set, calls
// virtual slot 4 of the +0x18 object with field_10 and returns its short; else 0.

MATCH_FUNC(0x52AE00)
short C_vt627094::M_52AE00()
{
    if (sprite_10 != 0 && sprite_list_18 != 0)
        return sprite_list_18->Frame_04((int)sprite_10);
    return 0;
}
MATCH_FUNC(0x532DC0)
C_vt627844* C_vt627844::D_532DC0(int flags)
{
    ((Td532eb0*)this)->Other_532eb0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x5336C0)
unsigned char C_vt627844::Update_5336C0()
{
    T5336C0Master* m = (T5336C0Master*)master_08;
    if (m->field_16 == 0x12 && object_state_48 == 2) {
        attribute_amount_held_44 += ((T5336C0Player*)owner_0c)->field_8c->field_a8 * ((T5336C0Player*)owner_0c)->field_a8->field_8c;
        if (!(attribute_amount_held_44 < 100.0f))
            attribute_amount_held_44 = 100.0f;
        attribute_type_held_4c = 0x22;
    }
    if (m->field_16 == 0x35 && object_state_48 == 2) {
        attribute_amount_held_44 += ((T5336C0Player*)owner_0c)->field_a8->field_14c * ((T5336C0Player*)owner_0c)->field_8c->field_a8;
        if (!(attribute_amount_held_44 < 100.0f))
            attribute_amount_held_44 = 100.0f;
        attribute_type_held_4c = 0x22;
    }
    if (m->field_16 == 0x28 && attribute_amount_held_44 > 0.0f) {
        decayTimer_17C -= ((T5336C0Player*)owner_0c)->field_8c->field_18;
        if (decayTimer_17C <= 0) {
            attribute_amount_held_44 -= 1.0f;
            for (int i = 0; i < 6; i++)
                carried_170[i]--;
            decayTimer_17C = (short)(((T5336C0Player*)owner_0c)->field_a8->field_104 * 1000.0f);
        }
    }
    if (((T5336C0Master*)master_08)->field_1b0 == 2 && ((T5336C0Master*)master_08)->field_1ac > -1) {
        if (ai_6c && ((T5336C0Check4175B0*)ai_6c)->Check_4175B0() && !((T5336C0Check4060A0*)actions_130)->Check_4060A0()) {
            if (!overlayShown_19D) {
                int id = ((T5336C0Player*)owner_0c)->field_8c->field_44[((T5336C0Master*)master_08)->field_1ac];
                ((T5336C0Sprites*)sprite_list_18)->Add_41A760(id, 0x3c, 0, 0, facet_35);
                ((T5336C0Sprites*)sprite_list_18)->Set_41AC00(id, 2);
                overlayShown_19D = 1;
            }
        } else if (overlayShown_19D) {
            ((T5336C0Sprites*)sprite_list_18)->Remove_41A820(((T5336C0Player*)owner_0c)->field_8c->field_44[((T5336C0Master*)master_08)->field_1ac]);
            overlayShown_19D = 0;
        }
    }
    if (hp_30 < 1.0f && object_state_48 == 2) {
        short id = ((T5336C0Master*)master_08)->field_10;
        if (id == 0x20f || id == 0x210 || id == 0x2c2)
            ((T5336C0Vt*)this)->V330(world_x_38, world_y_3c, world_z_40, this, 0, 0);
    }
    unsigned char r = M_435AD0();
    T5336C0Master* u = (T5336C0Master*)master_08;
    if ((u->field_10 == 0x2b4 || u->field_10 == 0x2b6) && hp_30 >= 1.0f) {
        T5336C0Player* p = (T5336C0Player*)owner_0c;
        if (p->field_a8->field_180 > 0.0f && u->field_2a > hp_30) {
            regenCarry_1A8 += p->field_8c->field_a8;
            while (regenCarry_1A8 >= p->field_a8->field_180) {
                regenCarry_1A8 -= p->field_a8->field_180;
                hp_30 += 1.0f;
                if (hp_30 >= u->field_2a) {
                    hp_30 = u->field_2a;
                    break;
                }
            }
        }
    }
    return r;
}
MATCH_FUNC(0x538140)
void __cdecl sub_538140()
{
    sub_48CB20();
}
// 0x53CBC0 — constructor of the 0x627D4C object: base 0x526890(a1..a5, 0),
// vtable 0x627D4C; a6 != 0 also runs the base init 0x526E10(a1..a5).
#ifndef MATCHED_NATIVE
class B53CBC0 {
public:
    B53CBC0(int a1, int a2, int a3, int a4, int a5, int a6);   // 0x526890
    ~B53CBC0();
    virtual void V0();
    void Init_526E10(int a1, int a2, int a3, int a4, int a5);
};
class T_53CBC0 : public B53CBC0 {
public:
    T_53CBC0(int a1, int a2, int a3, int a4, int a5, int a6);
};
MATCH_FUNC(0x53CBC0)
T_53CBC0::T_53CBC0(int a1, int a2, int a3, int a4, int a5, int a6)
    : B53CBC0(a1, a2, a3, a4, a5, 0)
{
    if (a6)
        Init_526E10(a1, a2, a3, a4, a5);
}
#endif
MATCH_FUNC(0x53CC50)
void C_vt627D4C::M_53CC50(int a1)
{
    ((T52AC50*)this)->Other_52AC50(a1);
}
MATCH_FUNC(0x55B500)
C_vt62983C* C_vt62983C::D_55B500(int flags)
{
    ((Td55cd10*)this)->Other_55cd10();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x573F50)
void S57SetBulk::SetInt_573F50(int v)
{
    *(int*)((char*)this + 0xf4) = v;
}

// 0x5274A0 — vtable +0x234: allocate a growable pointer list (8, step 8).
class T5274A0List {               // 0x14 bytes
public:
    T5274A0List(int n, int grow); // 0x49AD80
    void** items_00;
    int count_04;
    int cap_08;
    int grow_0c;
    char flag_10;
};
MATCH_FUNC(0x5274A0)
void* C_vt61CE24::Make_5274A0()
{
    return new T5274A0List(8, 8);
}

MATCH_FUNC(0x52AE20)
bool C_vt61CE24::Less_52AE20()
{
    if (Value() < ((S52AE20B*)master_08)->field_30)
        return true;
    return false;
}

MATCH_FUNC(0x52B330)
void C_vt61CE24::Set_52B330(unsigned short a, float b)
{
    attribute_type_u_4c = a;
    attribute_amount_held_44 = b;
}

MATCH_FUNC(0x52BC80)
char C_vt61CE24::Get_52BC80()
{
    return field_76;
}

MATCH_FUNC(0x52BC90)
void C_vt61CE24::SetByte_52BC90(unsigned char v)
{
    field_76 = v;
}

MATCH_FUNC(0x52C6A0)
int C_vt61CE24::Get_52C6A0()
{
    int* result = (int*)this->objects_24;
    if (!result)
        return (int)result;
    return *(int*)((char*)result + 4);
}

MATCH_FUNC(0x52AF30)
void C_vt61CE24::M_52AF30()
{
    T52AF30Sub* sub = (T52AF30Sub*)inside_obj_20;
    if (sub)
        sub->Vat_EC(this);
}

MATCH_FUNC(0x48D470)
void C_vt61CE24::SetAngle_48D470(void* p)
{
    *(void**)((char*)this + 0xb8) = p;
    SyncFacing_48CE80();
}
