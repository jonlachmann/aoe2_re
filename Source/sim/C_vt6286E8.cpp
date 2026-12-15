// C_vt6286E8 — see C_vt6286E8.hpp.
#include "C_vt6286E8.hpp"
#ifndef MATCHED_NATIVE
#include "../app/C_vt61CE24.hpp"
#endif

// 0x541250 / 0x5412E0 — ctors (saved game / unit, type, target): base action
// 0x4095A0 / 0x409600, vptr 0x6286E8, code 0x7A. The unit ctor aims at the
// target and keeps its object id; type kind 1 tells the unit's sound object
// 0x2DB/0x277.
#ifndef MATCHED_NATIVE
int __cdecl sub_4BE980(int file, void* buf, int len);
class T541250Sound {
public:
    void M_412BE0(int id);
    void M_412BF0(int id);
};
class T541250Unit {
public:
    T541250Sound* Get_52BDA0();
};
class T541250Master { public: char pad_00[0x10]; short id_10; };
class T541250Target {
public:
    char pad_00[8];
    T541250Master* master_08;     // +0x08
    char pad_0c[0x38 - 0x0c];
    float x_38, y_3c, z_40;       // +0x38
};
class T51FF10Snd541 { public: void Play_51FF10(int a, int b, int c, int d, int e); };
class T541250Type {
public:
    char pad_00[0x28];
    unsigned char f28;            // +0x28 (0x541A80)
    char pad_29[0x30 - 0x29];
    short kind_30;                // +0x30
    char pad_32[0x48 - 0x32];
    T51FF10Snd541* snd_48;        // +0x48 (0x541A80)
};
class T541250Action {
public:
    T541250Action(int file, int unit, int a3);
    T541250Action(int unit, int a2);
    ~T541250Action();
    virtual void V0();
    void Hook_409AD0(T541250Target* target);
    short code_04;                // +0x04
    short pad_06;
    T541250Unit* unit_08;         // +0x08
    char pad_0c[0x20 - 0x0c];
    float x_20, y_24, z_28;       // +0x20
    char pad_2c[4];
    T541250Type* type_30;         // +0x30
    char pad_34[0x40 - 0x34];
    int target_id_40;             // +0x40
};
class C_vt6286E8_541250 : public T541250Action {
public:
    C_vt6286E8_541250(int file, int unit);
};
MATCH_FUNC(0x541250)
C_vt6286E8_541250::C_vt6286E8_541250(int file, int unit)
    : T541250Action(file, unit, 1)
{
    code_04 = 0x7a;
    sub_4BE980(file, &target_id_40, 4);
}

#endif

// Scalar deleting destructor (vtable slot 0): the class dtor, then free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td5413b0 {
public:
    void Other_5413b0();
};
MATCH_FUNC(0x5412C0)
C_vt6286E8* C_vt6286E8::D_5412C0(int flags)
{
    ((Td5413b0*)this)->Other_5413b0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE

class C_vt6286E8_5412E0 : public T541250Action {
public:
    C_vt6286E8_5412E0(int unit, T541250Type* type, T541250Target* target);
};
MATCH_FUNC(0x5412E0)
C_vt6286E8_5412E0::C_vt6286E8_5412E0(int unit, T541250Type* type, T541250Target* target)
    : T541250Action(unit, 1)
{
    type_30 = type;
    code_04 = 0x7a;
    Hook_409AD0(target);
    if (target) {
        x_20 = target->x_38;
        y_24 = target->y_3c;
        z_28 = target->z_40;
        target_id_40 = target->master_08->id_10;
    }
    if (type_30->kind_30 == 1 && unit_08->Get_52BDA0()) {
        unit_08->Get_52BDA0()->M_412BE0(0x2db);
        unit_08->Get_52BDA0()->M_412BF0(0x277);
    }
}

class T5429A0Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32();
    virtual bool M_84();  // +0x84
    virtual void Set_88(short a, float b);  // +0x88
    virtual void Add_8C(float v, char add, char clamp);  // +0x8C
    virtual void u090(); virtual void u094(); virtual void u098(); virtual void u09c();
    virtual void u0a0(); virtual void u0a4(); virtual void u0a8(); virtual void u0ac();
    virtual void u0b0(); virtual void u0b4(); virtual void u0b8(); virtual void u0bc();
    virtual void u0c0(); virtual void u0c4(); virtual void u0c8(); virtual void u0cc();
    virtual void u0d0(); virtual void u0d4(); virtual void u0d8(); virtual void u0dc();
    virtual void u0e0(); virtual void u0e4(); virtual void u0e8(); virtual void u0ec();
    virtual void u0f0(); virtual void u0f4(); virtual void u0f8(); virtual void u0fc();
    virtual void u100(); virtual void u104(); virtual void u108(); virtual void u10c();
    virtual void u110(); virtual void u114(); virtual void u118(); virtual void u11c();
    virtual void u120(); virtual void u124(); virtual void u128(); virtual void u12c();
    virtual void u130(); virtual void u134(); virtual void u138(); virtual void u13c();
    virtual void u140(); virtual void u144(); virtual void u148(); virtual void u14c();
    virtual void u150();
    virtual bool M_154(int id);  // +0x154
    virtual void u158(); virtual void u15c(); virtual void u160(); virtual void u164();
    virtual void u168(); virtual void u16c();
    virtual void Note_170(int a, int b, int c, int d, int e, int f);  // +0x170
    virtual void u174(); virtual void u178(); virtual void u17c(); virtual void u180();
    virtual void u184(); virtual void u188(); virtual void u18c(); virtual void u190();
    virtual void u194(); virtual void u198(); virtual void u19c(); virtual void u1a0();
    virtual void u1a4(); virtual void u1a8(); virtual void u1ac(); virtual void u1b0();
    virtual void u1b4(); virtual void u1b8(); virtual void u1bc(); virtual void u1c0();
    virtual void u1c4(); virtual void u1c8(); virtual void u1cc(); virtual void u1d0();
    virtual void u1d4(); virtual void u1d8(); virtual void u1dc(); virtual void u1e0();
    virtual void u1e4(); virtual void u1e8(); virtual void u1ec(); virtual void u1f0();
    virtual void u1f4(); virtual void u1f8(); virtual void u1fc(); virtual void u200();
    virtual void u204(); virtual void u208(); virtual void u20c(); virtual void u210();
    virtual void u214(); virtual void u218(); virtual void u21c(); virtual void u220();
    virtual void u224(); virtual void u228(); virtual void u22c(); virtual void u230();
    virtual void u234(); virtual void u238(); virtual void u23c(); virtual void u240();
    virtual void u244(); virtual void u248(); virtual void u24c(); virtual void u250();
    virtual void u254(); virtual void u258(); virtual void u25c(); virtual void u260();
    virtual void u264(); virtual void u268(); virtual void u26c(); virtual void u270();
    virtual void u274(); virtual void u278(); virtual void u27c(); virtual void u280();
    virtual void u284(); virtual void u288(); virtual void u28c(); virtual void u290();
    virtual void u294(); virtual void u298(); virtual void u29c(); virtual void u2a0();
    virtual void u2a4(); virtual void u2a8(); virtual void u2ac(); virtual void u2b0();
    virtual void u2b4(); virtual void u2b8(); virtual void u2bc(); virtual void u2c0();
    virtual void u2c4(); virtual void u2c8(); virtual void u2cc(); virtual void u2d0();
    virtual void u2d4(); virtual void u2d8(); virtual void u2dc(); virtual void u2e0();
    virtual void u2e4(); virtual void u2e8();
    virtual void Stop_2EC();  // +0x2EC
    virtual char Turn_2F0(T5429A0Unit* t, float x, float y);  // +0x2F0
    virtual void u2f4(); virtual void u2f8(); virtual void u2fc(); virtual void u300();
    virtual void u304(); virtual void u308(); virtual void u30c(); virtual void u310();
    virtual void u314(); virtual void u318(); virtual void u31c(); virtual void u320();
    virtual void u324(); virtual void u328(); virtual void u32c(); virtual void u330();
    virtual void u334();
    virtual void Hit_338(T5429A0Unit* t, T5429A0Unit* u);  // +0x338
    virtual void u33c(); virtual void u340(); virtual void u344(); virtual void u348();
    virtual void u34c(); virtual void u350(); virtual void u354(); virtual void u358();
    virtual void u35c();
    virtual void Refresh_360();  // +0x360
    int id_04;                    // +0x04
    class T541A80Master* master_08; // +0x08
    class T541A80Player* owner_0c;  // +0x0C
    char pad_10[0x20 - 0x10];
    void* f20;                    // +0x20 holder
    char pad_24[0x44 - 0x24];
    float f44;                    // +0x44
    unsigned char state_48;       // +0x48
    char pad_49[0x4c - 0x49];
    short res_4c;                 // +0x4C
    char pad_4e[0x170 - 0x4e];
    short carry_170[6];           // +0x170 (indexed by 0x536FF0)
    char pad_17c[0x1c4 - 0x17c];
    T5429A0Unit* f1c4;            // +0x1C4 transport
    short Group_536FF0(int res);  // 0x536FF0 (C_vt627428)
    int M_537090(int i);          // 0x537090 (C_vt627428)
    void M_435830();              // 0x435830
    float Dist_52B460(T5429A0Unit* o); // 0x52B460 (C_vt627094)
};
// local view kept: the unit type / player / world slots 0x541A80 reads have no shared typed header.
class T541A80Master {
public:
    char pad_00[4];
    unsigned char kind_04;        // +0x04
    char pad_05[0x10 - 5];
    short id_10;                  // +0x10
    char pad_12[0x84 - 0x12];
    short f84;                    // +0x84 carry capacity
    char pad_86[0x20e - 0x86];
    unsigned char f20e[6];        // +0x20E
};
class T541A80World { public: char pad_00[0xa8]; float dt_a8; void* Find_5EA420(int id); };
class T541A80Player {
public:
    virtual void p000(); virtual void p004(); virtual void p008(); virtual void p00c();
    virtual void p010(); virtual void p014(); virtual void p018(); virtual void p01c();
    virtual void p020(); virtual void p024(); virtual void p028(); virtual void p02c();
    virtual void p030(); virtual void p034(); virtual void p038(); virtual void p03c();
    virtual void p040(); virtual void p044(); virtual void p048(); virtual void p04c();
    virtual void p050(); virtual void p054();
    virtual void Credit_58(int id, int res, int amount);  // +0x58
    virtual void p05c(); virtual void p060(); virtual void p064(); virtual void p068();
    virtual void p06c(); virtual void p070(); virtual void p074();
    virtual void Add_78(short res, float v, int z);  // +0x78
    char pad_04[0x8c - 0x04];
    T541A80World* world_8c;       // +0x8C
    char pad_90[0xa8 - 0x90];
    float* res_a8;                // +0xA8
    int M_48F970();
};
class T541A80Acts {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual unsigned char Status_10();                 // +0x10
};
class C_vt6286E8_5429A0 {
public:
    virtual void V0();
    virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04();
    virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08();
    virtual void s09(); virtual void s10(); virtual void s11(); virtual void s12();
    virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16();
    virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20();
    virtual void SetTarget_54(T5429A0Unit* t);         // +0x54
    virtual void SetTarget2_58(T5429A0Unit* t);        // +0x58
    virtual void SetCode_5C(int code);                 // +0x5C
    short code_04;                // +0x04
    short pad_06;
    T5429A0Unit* unit_08;         // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T5429A0Unit* target_10;       // +0x10
    T5429A0Unit* target2_14;      // +0x14
    int target_id_18;             // +0x18
    int target_id_1c;             // +0x1C
    float x_20, y_24, z_28;       // +0x20
    float timer_2c;               // +0x2C
    T541250Type* type_30;         // +0x30
    T541A80Acts* actions_34;      // +0x34
    char pad_38[0x40 - 0x38];
    int target_id_40;             // +0x40
    void Release_5429A0(int all);
    char Update_541A80();
    void M_541440(char a);
};
// 0x5413B0 — dtor: release the work target (0x5429A0), stop the unit's work
// sound for kind-1 types, then the base action dtor 0x409630.
class C_vt6286E8_5413B0 : public T541250Action {
public:
    ~C_vt6286E8_5413B0();
};
MATCH_FUNC(0x5413B0)
C_vt6286E8_5413B0::~C_vt6286E8_5413B0()
{
    ((C_vt6286E8_5429A0*)this)->Release_5429A0(1);
    if (type_30->kind_30 == 1 && unit_08->Get_52BDA0()) {
        C_vt61CE24* u = (C_vt61CE24*)unit_08;
        u->M_407BF0(u->field_04, u->field_04, 0x1fa, 0x277, 0, 0);
    }
}

// 0x541440 — clear the work target and pick a drop site: a unit drop (code 8)
// when the target's site is the unit's player and carries the matching resource
// (kind-0x50 transports looked through), code 3 when no target/flag, code 4
// when the site/resource mismatches, code 0xD for resource 0x39.
// WIP (352 vs 266): full logic decoded and every instruction present, but block
// layout inverts the two early guards. Original keeps the fail-3 blocks at the
// end (`je 0xfb`/`je 0xec` far forward, main fall-through, fail-4 at 0xdd after
// the success); ours inverts each guard (`jne main`) and lays the fail-3 blocks
// inline, then duplicates the tails (+86 bytes). The id lands in edi (orig eax)
// and push edi is at entry (orig after the +0x1C4 test). Tried: inline
// SetCode(3)/return arms, goto labels stacked at the end, separate switch-index
// local, uninitialized locals before the gotos. The two earlier WIPs 5426A0/
// 542800 in this TU show the same block/register plateau.
extern float g_61c584;
WIP_FUNC(0x541440)
void C_vt6286E8_5429A0::M_541440(char a)
{
    Release_5429A0(0);
    T5429A0Unit* unit = unit_08;
    short res = unit->res_4c;
    T5429A0Unit* o;
    T5429A0Unit* p;
    int idx;
    int id;
    int tid;
    if (res == 0x39) {
        SetCode_5C(0xd);
        return;
    }
    if (!a)
        goto fail_a;
    o = target_10;
    if (!o)
        goto fail_o;
    p = o;
    if (o->master_08->kind_04 == 0x50 && o->f1c4)
        p = o->f1c4;
    idx = res;
    id = -1;
    switch (idx) {
    case 2:
    case 3:
    case 56:
        id = 0x248;
        break;
    case 1:
        id = 0x232;
        break;
    case 0:
        id = 0x44;
        break;
    }
    if (o->owner_0c != unit->owner_0c)
        goto fail4;
    tid = p->master_08->id_10;
    if (tid != 0x6d && tid != id)
        goto fail4;
    if (unit->f44 > g_61c584) {
        SetTarget2_58(o);
        SetTarget_54(0);
        x_20 = -1.0f;
        y_24 = -1.0f;
        z_28 = -1.0f;
        SetCode_5C(8);
        return;
    }
    goto fail4;
fail4:
    SetCode_5C(4);
    return;
fail_o:
    SetCode_5C(3);
    return;
fail_a:
    SetCode_5C(3);
}

// 0x5415A0 — vtable +0x5C: store the state; 3 reports 0x202/0x261 for
// kind-0 types with +0x28 set and waits 10 s, 2/1/13/14 idle the unit
// (0x542680 task; 2 also drops both targets and the goal), 11/15 / 4 queue a
// move to the goal point / target (range type +0x24), 6 starts the work task
// (0x542660), 7 releases the work target and starts the type's +0x38 task,
// 8 heads for the nearest own drop site for the carried resource (no site ->
// report 0x203/0x261, state 2; empty-handed -> state 3).
class T5415A0Obj;
class T5415A0Sites { public: T5415A0Obj* M_49A6F0(int type, int a2, float x, float y, int a5, int a6, int a7); };
class T5415A0Player { public: char pad_00[0x78]; T5415A0Sites* sites_78; };
class T5415A0Master { public: char pad_00[0x10]; short id_10; };
class T5415A0Obj {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01c(); virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c();
    virtual void Task_40(int task);   // +0x40
    virtual void v044(); virtual void v048(); virtual void v04c(); virtual void v050(); virtual void v054(); virtual void v058();
    virtual void v05c(); virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c(); virtual void v070();
    virtual void v074(); virtual void v078(); virtual void v07c(); virtual void v080(); virtual void v084(); virtual void v088();
    virtual void v08c(); virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09c(); virtual void v0a0();
    virtual void v0a4(); virtual void v0a8(); virtual void v0ac(); virtual void v0b0(); virtual void v0b4(); virtual void v0b8();
    virtual void v0bc(); virtual void v0c0(); virtual void v0c4(); virtual void v0c8(); virtual void v0cc(); virtual void v0d0();
    virtual void v0d4(); virtual void v0d8(); virtual void v0dc(); virtual void v0e0(); virtual void v0e4(); virtual void v0e8();
    virtual void v0ec(); virtual void v0f0(); virtual void v0f4(); virtual void v0f8(); virtual void v0fc(); virtual void v100();
    virtual void v104(); virtual void v108(); virtual void v10c(); virtual void v110(); virtual void v114(); virtual void v118();
    virtual void v11c(); virtual void v120(); virtual void v124(); virtual void v128(); virtual void v12c(); virtual void v130();
    virtual void v134(); virtual void v138(); virtual void v13c(); virtual void v140(); virtual void v144(); virtual void v148();
    virtual void v14c(); virtual void v150();
    virtual char Has_154(int id);   // +0x154
    virtual void v158(); virtual void v15c(); virtual void v160(); virtual void v164(); virtual void v168(); virtual void v16c();
    virtual void Note_170(int a, int b, int c, int d, int e, int f);   // +0x170
    int id_04;                    // +0x04
    T5415A0Master* master_08;     // +0x08
    T5415A0Player* owner_0c;      // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;       // +0x38
    float f44;                    // +0x44
    char pad_48[0x4c - 0x48];
    short res_4c;                 // +0x4C
};
class T5415A0Type {
public:
    char pad_00[0x24];
    float range_24;               // +0x24
    unsigned char f28;            // +0x28
    char pad_29[0x30 - 0x29];
    short kind_30;                // +0x30
    char pad_32[0x38 - 0x32];
    int task_38;                  // +0x38
    char pad_3c[0x44 - 0x3c];
    T51FF10Snd541* snd_44;        // +0x44
};
class T5415A0List { public: void Clear_4058C0(); void M_405F00(void* a); };
class T5415A0Move {
public:
    T5415A0Move(T5415A0Obj* unit, T5415A0Obj* target, float range, int a4);
    T5415A0Move(T5415A0Obj* unit, float x, float y, float z, float range, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x44];
};
class C_vt6286E8_5415A0 {
public:
    virtual void V0();
    virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04();
    virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08();
    virtual void s09(); virtual void s10(); virtual void s11(); virtual void s12();
    virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16();
    virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20();
    virtual void SetTarget_54(T5415A0Obj* t);          // +0x54
    virtual void SetTarget2_58(T5415A0Obj* t);         // +0x58
    virtual void SetState_5C(unsigned char s);         // +0x5C
    short code_04;                // +0x04
    short pad_06;
    T5415A0Obj* unit_08;          // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T5415A0Obj* target_10;        // +0x10
    T5415A0Obj* target2_14;       // +0x14
    char pad_18[0x20 - 0x18];
    float x_20, y_24, z_28;       // +0x20
    float timer_2c;               // +0x2C
    T5415A0Type* type_30;         // +0x30
    T5415A0List* actions_34;      // +0x34
    char pad_38[0x40 - 0x38];
    int target_id_40;             // +0x40
    int Task_542660();
    int Idle_542680();
    void SetState_5415A0(unsigned char s);
};
MATCH_FUNC(0x5415A0)
void C_vt6286E8_5415A0::SetState_5415A0(unsigned char s)
{
    actions_34->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 3:
        if (type_30->kind_30 != 0 || !type_30->f28) {
            SetState_5C(2);
            return;
        }
        unit_08->Note_170(unit_08->id_04, unit_08->id_04, 0x202, 0x261, target_id_40, 0);
        timer_2c = -10.0f;
        unit_08->Task_40(Idle_542680());
        break;
    case 2:
        timer_2c = 0;
        unit_08->Task_40(Idle_542680());
        SetTarget_54(0);
        SetTarget2_58(0);
        x_20 = -1.0f;
        y_24 = -1.0f;
        z_28 = -1.0f;
        break;
    case 11:
    case 15: {
        timer_2c = 0;
        T5415A0Move* a = new T5415A0Move(unit_08, x_20, y_24, z_28, type_30->range_24, Task_542660());
        if (!a) {
            SetState_5C(0xd);
            return;
        }
        a->SetByte_409E10(1);
        actions_34->M_405F00(a);
        break;
    }
    case 4: {
        timer_2c = 0;
        if (!target_10) {
            SetState_5C(0xd);
            return;
        }
        x_20 = target_10->x_38;
        y_24 = target_10->y_3c;
        z_28 = target_10->z_40;
        T5415A0Move* a = new T5415A0Move(unit_08, target_10, type_30->range_24, Task_542660());
        if (!a) {
            SetState_5C(0xd);
            return;
        }
        actions_34->M_405F00(a);
        a->SetByte_409E10(1);
        break;
    }
    case 6:
        timer_2c = 0;
        unit_08->Task_40(Task_542660());
        break;
    case 7:
        if (type_30->kind_30 == 1)
            timer_2c = -3.0f;
        else
            timer_2c = 0;
        ((C_vt6286E8_5429A0*)this)->Release_5429A0(0);
        if (type_30->kind_30 == 1)
            unit_08->Task_40(type_30->task_38);
        if (type_30->snd_44)
            type_30->snd_44->Play_51FF10(1, 0, 0, -1, -1);
        break;
    case 8: {
        T5415A0Obj* u = unit_08;
        if (u->f44 > 0.0f) {
            int site = -1;
            switch (u->res_4c) {
            case 2:
            case 3:
            case 0x38:
                site = 0x248;
                break;
            case 1:
                site = 0x232;
                break;
            case 0:
                site = 0x44;
                break;
            }
            SetTarget2_58(u->owner_0c->sites_78->M_49A6F0(0x6d, site, u->x_38, u->y_3c, 1, 2, 0));
            if (target2_14) {
                T5415A0Move* a = new T5415A0Move(unit_08, target2_14, type_30->range_24, Task_542660());
                if (!a) {
                    SetState_5C(2);
                    return;
                }
                actions_34->M_405F00(a);
                a->SetByte_409E10(1);
                return;
            }
            unit_08->Note_170(unit_08->id_04, unit_08->id_04, 0x203, 0x261, 0, 0);
            SetState_5C(2);
            return;
        }
        if (target_10 && target_10->f44 <= 0.0f && !u->Has_154(target_10->master_08->id_10))
            SetTarget_54(0);
        SetState_5C(3);
        break;
    }
    case 1:
    case 13:
    case 14:
        timer_2c = 0;
        unit_08->Task_40(Idle_542680());
        break;
    }
}

// 0x541A80 — vtable +0x28 update of the work/gather action: drop vanished or
// dead targets, then run the state machine (3 wait/notify, 11/15 queued-move
// status, 4 approach, 6 face, 7 work: take resource from the target into the
// unit's carry, 8 return/drop at the site, 13 failed).
// WIP (full size, same block layout): three register-choice misses left.
// (a) state-11 inner case 1/2/5 SetCode(3) loads the vptr into eax (orig edx),
// so VC6 cross-jumps the 'retry' SetCode(3) there (long jne) instead of into
// case 6's copy (+4 bytes). (b) else branch (res != 0xC): the (short)u->f44
// gives movsx ecx,ax (orig eax), flipping eax/edx in the next 8 vtable loads
// (incl. the state-8 Status/Stop copies). (c) state 8's !target2_14 SetCode(8)
// stays inline; the orig cross-jumps it into state 7's copy (a goto in either
// direction makes VC6 lay the shared block in case 8). Fixed so far: case 3
// goto retry, if/else got arms (VC6 tail-duplicates SetCode(8)), local su keeps
// the 3/4/5 Stop copy apart from the dist>1 copy. permute.py: no real gain.
// Batch 46: (a) is one round-robin pick missing between the 0xF copy (edx) and
// the 1/2/5 SetCode(3) (orig edx too, so a block VC6 later deletes sits there
// in the original). Writing the retry code out in state-11 case 3 gives that
// pick (SetCode(3) -> edx, its retry SetCode(3) jumps into case 6's copy like
// the original) but its SetCode(0xd) copy then survives and case 4's retry
// merges into it: net worse (normalized diff 107 -> 135), reverted.
extern int __cdecl rand_5FCA45();
WIP_FUNC(0x541A80)
char C_vt6286E8_5429A0::Update_541A80()
{
    if (target_id_18 != -1 && !unit_08->owner_0c->world_8c->Find_5EA420(target_id_18))
        SetTarget_54(0);
    if (target_id_1c != -1 && !unit_08->owner_0c->world_8c->Find_5EA420(target_id_1c))
        SetTarget2_58(0);
    if (target_10 && target_10->state_48 >= 7)
        SetTarget_54(0);
    if (target2_14 && target2_14->state_48 >= 7)
        SetTarget2_58(0);
    if (target_10 && target_10->f20 && target_10->f20 != unit_08)
        SetTarget_54(0);
    switch (state_0c) {
    case 3:
        if (timer_2c < 0.0) {
            timer_2c += unit_08->owner_0c->world_8c->dt_a8;
            if (timer_2c > 0.0) {
                timer_2c = -10.0f;
                unit_08->Note_170(unit_08->id_04, unit_08->id_04, 0x202, 0x261, target_id_40, 0);
                return 0;
            }
        }
        break;
    case 11:
    case 15:
        switch (actions_34->Status_10()) {
        case 4:
            SetTarget_54(0);
            if (state_0c == 0xb) {
                SetCode_5C(0xb);
                return 0;
            }
            SetCode_5C(0xf);
            return 0;
        case 3:
            goto retry;
        case 1:
        case 2:
        case 5:
            if (state_0c == 0xb) {
                SetCode_5C(3);
                return 0;
            }
            if (unit_08->owner_0c->M_48F970() == 1) {
                SetCode_5C(1);
                return 0;
            }
            SetCode_5C(2);
            return 0;
        }
        break;
    case 4:
        switch (actions_34->Status_10()) {
        case 4:
        case 5:
            SetTarget_54(0);
            SetCode_5C(0xb);
            return 0;
        case 3:
        retry:
            if (unit_08->owner_0c->M_48F970() == 1) {
                SetCode_5C(0xd);
                return 0;
            }
            SetCode_5C(3);
            return 0;
        case 1:
        case 2:
            SetCode_5C(6);
            return 0;
        }
        break;
    case 6:
        if (!target_10) {
            SetCode_5C(3);
            return 0;
        }
        if (unit_08->Turn_2F0(target_10, 0, 0)) {
            if (type_30->kind_30 == 0) {
                if (!(target_10->f44 > 0.0f) && !unit_08->M_154(target_10->master_08->id_10)) {
                    SetTarget_54(0);
                    SetCode_5C(3);
                    return 0;
                }
                SetCode_5C(7);
                return 0;
            }
            SetCode_5C(7);
            return 0;
        }
        break;
    case 7: {
        T5429A0Unit* t = target_10;
        if (!t) {
            if (unit_08->f44 > 0.0f) {
                SetCode_5C(8);
                return 0;
            }
            SetCode_5C(3);
            return 0;
        }
        short list[6];
        short n;
        if (type_30->kind_30 == 1) {
            if (unit_08->M_84()) {
                unit_08->M_435830();
                unit_08->Hit_338(target_10, unit_08);
            }
            timer_2c += unit_08->owner_0c->world_8c->dt_a8;
            if (timer_2c >= 0.0f) {
                T5429A0Unit* t = target_10;
                T541A80Master* m = t->master_08;
                float amt = (float)(rand_5FCA45() % 15) + 10.0f;
                if (amt < 10.0f)
                    amt = 10.0f;
                else if (amt > 25.0f)
                    amt = 25.0f;
                n = 0;
                for (int i = 0; i < 6; i++) {
                    if (m->f20e[i] == 1 && t->owner_0c->res_a8[t->M_537090(i)] > 0.0f)
                        list[n++] = (short)t->M_537090(i);
                }
                if (n > 0) {
                    short k = (short)(rand_5FCA45() % n);
                    if (k >= n)
                        k = n - 1;
                    short r = list[k];
                    if (r != -1) {
                        float* res = t->owner_0c->res_a8;
                        if (amt > res[r])
                            amt = res[r];
                        if (amt > 0.0f) {
                            res[r] -= amt;
                            unit_08->Set_88(r, amt);
                            SetCode_5C(8);
                            return 0;
                        }
                    }
                }
                SetCode_5C(2);
                return 0;
            }
            break;
        }
        {
            T5429A0Unit* u = unit_08;
            short res = t->res_4c;
            char got = 0;
            float cap = (float)u->master_08->f84;
            short g;
            int i;
            if (res == 0xc) {
                if (u->f44 > 0.0f) {
                    g = t->Group_536FF0(u->res_4c);
                    if (t->carry_170[g] > 0) {
                        cap = cap - (short)unit_08->f44;
                        got = 1;
                        if (g != -1)
                            goto have;
                    }
                }
                n = 0;
                for (i = 0; i < 6; i++) {
                    if (t->carry_170[i] > 0)
                        list[n++] = (short)i;
                }
                if (n <= 0)
                    goto done;
                {
                    short k = (short)(rand_5FCA45() % n);
                    if (k >= n)
                        k = n - 1;
                    g = list[k];
                }
                if (g == -1)
                    goto done;
            have:
                {
                    short c = t->carry_170[g];
                    float fc = (float)c;
                    if (cap > fc)
                        cap = fc;
                    if (cap <= 0.0f)
                        goto done;
                    t->carry_170[g] = c - (short)cap;
                    t->Add_8C(-cap, 1, 0);
                    t->Refresh_360();
                    if (got)
                        unit_08->Add_8C(cap, 1, 0);
                    else
                        unit_08->Set_88(t->M_537090(g), cap);
                    SetCode_5C(8);
                    return 0;
                }
            }
            if (u->f44 > 0.0f) {
                got = 1;
                short q = (short)u->f44;
                cap -= q;
            }
            if (cap > t->f44)
                cap = t->f44;
            if (cap <= 0.0f)
                goto done;
            t->Add_8C(-cap, 1, 0);
            if (got)
                unit_08->Add_8C(cap, 1, 0);
            else
                unit_08->Set_88(res, cap);
        done:
            SetCode_5C(8);
            return 0;
        }
    }
    case 8:
        if (timer_2c < 0.0) {
            timer_2c += unit_08->owner_0c->world_8c->dt_a8;
            if (timer_2c > 0.0) {
                timer_2c = 0;
                SetCode_5C(8);
                return 0;
            }
            break;
        }
        switch (actions_34->Status_10()) {
        case 3:
        case 4:
        case 5: {
            T5429A0Unit* su = unit_08;
            timer_2c = -3.0f;
            su->Stop_2EC();
            return 0;
        }
        case 1:
        case 2:
            if (!target2_14) {
                SetCode_5C(8);
                return 0;
            }
            if (unit_08->Dist_52B460(target2_14) > 1.0) {
                timer_2c = -3.0f;
                unit_08->Stop_2EC();
                return 0;
            }
            if (type_30->snd_48)
                type_30->snd_48->Play_51FF10(1, 0, 0, -1, -1);
            unit_08->f44 = (float)(int)(unit_08->f44 + 0.5f);
            unit_08->owner_0c->Add_78(unit_08->res_4c, unit_08->f44, 1);
            unit_08->owner_0c->Credit_58(unit_08->id_04, unit_08->res_4c, (int)unit_08->f44);
            unit_08->Set_88(-1, 0);
            if (type_30->kind_30 == 1) {
                SetCode_5C(1);
                return 0;
            }
            if (target_10) {
                SetTarget2_58(0);
                SetCode_5C(4);
                return 0;
            }
            if (x_20 != -1.0f && y_24 != -1.0f && type_30->f28) {
                SetCode_5C(0xb);
                return 0;
            }
            if (unit_08->owner_0c->M_48F970() == 1) {
                SetCode_5C(1);
                return 0;
            }
            SetCode_5C(2);
            return 0;
        }
        break;
    case 1:
        return 1;
    case 13:
        unit_08->Note_170(unit_08->id_04, unit_08->id_04, 0x1f9, 0x261, 0, 0);
        if (unit_08->owner_0c->M_48F970() == 1) {
            SetCode_5C(1);
            return 3;
        }
        SetCode_5C(2);
        return 3;
    }
    return 0;
}

// 0x5429A0 — drop the carried resource (unit slot +0x88) unless the unit
// still works the target's matching resource (kind-0 types only).
// WIP: tail merging only — ours merges the f44<=0 drop call into the final
// generic drop; the original keeps its own copy (tried !(>)/<=, if/else,
// u-> vs unit_08-> calls, kind check placement). Inverse of 0x54A720.
WIP_FUNC(0x5429A0)
void C_vt6286E8_5429A0::Release_5429A0(int all)
{
    T5429A0Unit* u = unit_08;
    if (u->f44 <= 0.0f) {
        u->Set_88(-1, 0);
    } else {
        short r = u->res_4c;
        if (r == 0x39)
            return;
        if (!all) {
            T5429A0Unit* t = target_10;
            if (t && type_30->kind_30 == 0) {
                if (t->res_4c == 0xc) {
                    short i = t->Group_536FF0(r);
                    if (i != -1) {
                        if (t->carry_170[i] > 0)
                            return;
                        unit_08->Set_88(-1, 0);
                        return;
                    }
                } else if (r == t->res_4c) {
                    return;
                }
            }
        }
        unit_08->Set_88(-1, 0);
    }
}
#endif

#ifndef MATCHED_NATIVE
// 0x5426A0 — vtable +0x30: a drop site of the unit's player (type 0x6D or
// the carried resource's site, through a transport's +0x1C4) while carrying
// (code 8 via slot +0x58); else move to the point (code 0xF). Kind-0 types
// also drop the work target.
#include "sim/TActionView.hpp"
class U6286E8Master { public: char pad_00[4]; unsigned char kind_04; char pad_05[0x10 - 5]; short id_10; };
class U6286E8 {
public:
    char pad_00[8];
    U6286E8Master* master_08;     // +0x08
    void* owner_0c;               // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;       // +0x38
    float carry_44;               // +0x44
    char pad_48[0x4c - 0x48];
    short res_4c;                 // +0x4C
    char pad_4e[0x1c4 - 0x4e];
    U6286E8* f1c4;                // +0x1C4 transport
    int DropId() {
        int id = -1;
        switch (res_4c) {
        case 2:
        case 3:
        case 56:
            id = 0x248;
            break;
        case 1:
            id = 0x232;
            break;
        case 0:
            id = 0x44;
            break;
        }
        return id;
    }
};
class C_vt6286E8_5426A0 : public TActView {
public:
    T541250Type* Type() { return *(T541250Type**)((char*)this + 0x30); }
    U6286E8* Unit() { return (U6286E8*)unit_08; }
    int DropId() {
        int id = -1;
        switch (Unit()->res_4c) {
        case 2:
        case 3:
        case 56:
            id = 0x248;
            break;
        case 1:
            id = 0x232;
            break;
        case 0:
            id = 0x44;
            break;
        }
        return id;
    }
    int M_5426A0(U6286E8* o, float x, float y, float z);
    int M_542800(U6286E8* o, float x, float y, float z);
};
// WIP: register roles only (as 0x549480): the DropId result should take ecx
// and the unit ebp; ours swaps them (permuter --types: no gain).
WIP_FUNC(0x5426A0)
int C_vt6286E8_5426A0::M_5426A0(U6286E8* o, float x, float y, float z)
{
    U6286E8* p = o;
    if (o && o->master_08->kind_04 == 0x50 && o->f1c4)
        p = o->f1c4;
    int id = DropId();
    if (o && o->owner_0c == Unit()->owner_0c) {
        int tid = p->master_08->id_10;
        if ((tid == 0x6d || tid == id) && Unit()->carry_44 > 0.0f) {
            if (o == (U6286E8*)target2_14 && state_0c == 8)
                return 1;
            if (Type()->kind_30 == 0) {
                SetTarget_54(0);
                x_20 = -1.0f;
                y_24 = -1.0f;
                z_28 = -1.0f;
            }
            SetTarget2_58((TActUnit*)o);
            SetCode_5C(8);
            return 1;
        }
    }
    x_20 = x;
    y_24 = y;
    z_28 = z;
    if (Type()->kind_30 == 0)
        SetTarget_54(0);
    SetCode_5C(0xf);
    return 1;
}

// 0x542800 — vtable +0x2C: work on object o: a drop site of the unit's player
// (as 0x5426A0, code 8); any other object becomes the work target (code 4,
// releasing the old one through 0x5429A0); no object moves (code 0xF).
// WIP: register roles only (as 0x5426A0): the original pushes ebx/ebp late
// around the drop-id switch, unit in ebp and the id in ecx; ours keeps the
// unit in ecx and the id in ebp (pushed at entry). Tried DropId helpers.
WIP_FUNC(0x542800)
int C_vt6286E8_5426A0::M_542800(U6286E8* o, float x, float y, float z)
{
    if (o) {
        if (o == (U6286E8*)target_10 && (state_0c == 4 || state_0c == 6 || state_0c == 7))
            return 1;
        U6286E8* p = o;
        if (o->master_08->kind_04 == 0x50 && o->f1c4)
            p = o->f1c4;
        int id = -1;
        switch (Unit()->res_4c) {
        case 2:
        case 3:
        case 56:
            id = 0x248;
            break;
        case 1:
            id = 0x232;
            break;
        case 0:
            id = 0x44;
            break;
        }
        if (o->owner_0c == Unit()->owner_0c) {
            int tid = p->master_08->id_10;
            if (tid == 0x6d || tid == id) {
                if (Type()->kind_30 == 0) {
                    *(int*)((char*)this + 0x2c) = 0;
                    SetTarget_54(0);
                    x_20 = -1.0f;
                    y_24 = -1.0f;
                    z_28 = -1.0f;
                }
                SetTarget2_58((TActUnit*)o);
                SetCode_5C(8);
                return 1;
            }
        }
        SetTarget_54((TActUnit*)o);
        x_20 = o->x_38;
        y_24 = o->y_3c;
        z_28 = o->z_40;
        SetTarget2_58(0);
        ((C_vt6286E8_5429A0*)this)->Release_5429A0(0);
        SetCode_5C(4);
        return 1;
    }
    x_20 = x;
    y_24 = y;
    z_28 = z;
    if (Type()->kind_30 == 0)
        SetTarget_54(0);
    SetCode_5C(0xf);
    return 1;
}
#endif
