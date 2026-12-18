// C_vt628368 — see C_vt628368.hpp.
#include "C_vt628368.hpp"
#include <math.h>

// 0x53F310 / 0x53F470 — ctors (saved game / unit, type, target): base action
// 0x4095A0 / 0x409600, vptr 0x628368, code 0x68, defaults +0x44 = 1,
// +0x48 = -1, +0x5C = -1.
#ifndef MATCHED_NATIVE
int __cdecl sub_4BE980(int file, void* buf, int len);
extern float g_6611fc;                // data file version
class T53F310Target { public: char pad_00[0x38]; float x_38, y_3c, z_40; };
class T53F310Action {
public:
    T53F310Action(int file, int unit, int a3);
    T53F310Action(int unit, int a2);
    ~T53F310Action();
    virtual void V0();
    void Hook_409AD0(T53F310Target* t);
    short code_04;                // +0x04
    short pad_06;
    int unit_08;                  // +0x08
    char pad_0c[0x20 - 0x0c];
    float x_20, y_24, z_28;       // +0x20
    char pad_2c[4];
    int type_30;                  // +0x30
    char pad_34[0x40 - 0x34];
};
class C_vt628368_53F310 : public T53F310Action {
public:
    C_vt628368_53F310(int file, int unit);
    unsigned char b40;            // +0x40
    char pad_41[3];
    float f44;                    // +0x44 range factor
    float f48;                    // +0x48
    unsigned char b4c;            // +0x4C
    unsigned char b4d;            // +0x4D
    char pad_4e[2];
    int f50;                      // +0x50
    float seen_x_54, seen_y_58;   // +0x54
    int target_id_5c;             // +0x5C
};
MATCH_FUNC(0x53F310)
C_vt628368_53F310::C_vt628368_53F310(int file, int unit)
    : T53F310Action(file, unit, 1), f44(1.0f), f48(-1.0f), b4c(0), b4d(0), f50(0),
      seen_x_54(0), seen_y_58(0), target_id_5c(-1)
{
    code_04 = 0x68;
    sub_4BE980(file, &b40, 1);
    sub_4BE980(file, &f44, 4);
    if (g_6611fc >= 9.53f)
        sub_4BE980(file, &f48, 4);
    if (g_6611fc >= 9.54f) {
        sub_4BE980(file, &b4c, 1);
        sub_4BE980(file, &b4d, 1);
        sub_4BE980(file, &f50, 4);
    }
    if (g_6611fc >= 10.33f) {
        sub_4BE980(file, &seen_x_54, 4);
        sub_4BE980(file, &seen_y_58, 4);
        sub_4BE980(file, &target_id_5c, 4);
    }
}
#endif

// Scalar deleting destructor (vtable slot 0): the class dtor, then free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td53f590 {
public:
    void Other_53f590();
};
MATCH_FUNC(0x53F450)
C_vt628368* C_vt628368::D_53F450(int flags)
{
    ((Td53f590*)this)->Other_53f590();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
class C_vt628368_53F470 : public T53F310Action {
public:
    C_vt628368_53F470(int unit, int type, T53F310Target* target);
    unsigned char b40;            // +0x40
    char pad_41[3];
    float f44;                    // +0x44 range factor
    float f48;                    // +0x48
    unsigned char b4c;            // +0x4C
    unsigned char b4d;            // +0x4D
    char pad_4e[2];
    int f50;                      // +0x50
    float seen_x_54, seen_y_58;   // +0x54
    int target_id_5c;             // +0x5C
};
MATCH_FUNC(0x53F470)
C_vt628368_53F470::C_vt628368_53F470(int unit, int type, T53F310Target* target)
    : T53F310Action(unit, 1), f44(1.0f), f48(-1.0f), b4c(0), b4d(0), f50(0),
      seen_x_54(0), seen_y_58(0), target_id_5c(-1)
{
    type_30 = type;
    code_04 = 0x68;
    Hook_409AD0(target);
    if (target) {
        x_20 = target->x_38;
        y_24 = target->y_3c;
        z_28 = target->z_40;
        seen_x_54 = x_20;
        seen_y_58 = y_24;
    }
    b40 = 0;
}
#endif

#include "app/C_vt61C524.hpp"   // base action: Init_4095A0 / Init_409600
// 0x53F520 — five-argument constructor wrapper with default fields at +0x40..+0x5c.
extern char g_vt_628368f;
MATCH_FUNC(0x53F520)
C_vt628368* C_vt628368::Init_53F520(int a1, int a2, int a3, int a4, int a5)
{
    ((C_vt61C524*)this)->Init_409600(a1, 1);
    // Store order found by hill-climbing (see 0x5433C0).
    (*(char*)&this->engaged_4c) = 0;
    this->field_30 = a2;
    this->byte_4d = 0;
    (*(int*)&this->x_20) = a3;
    this->field_50 = 0;
    (*(int*)&this->seen_x_54) = 0;
    this->range_44 = 1.0f;
    (*(int*)&this->seen_y_58) = 0;
    this->field_48 = -1.0f;
    this->target_id_5c = -1;
    *(void**)this = &g_vt_628368f;
    this->type_04 = 0x68;
    (*(int*)&this->y_24) = a4;
    this->byte_40 = 0;
    (*(int*)&this->z_28) = a5;
    return this;
}

// 0x53F590 — dtor: release the engaged target (0x540730), then the base
// action dtor 0x409630.
#ifndef MATCHED_NATIVE
class B53F590Action {
public:
    ~B53F590Action();             // 0x409630
    virtual void V0();
};
class C_vt628368_53F590 : public B53F590Action {
public:
    ~C_vt628368_53F590();
};
MATCH_FUNC(0x53F590)
C_vt628368_53F590::~C_vt628368_53F590()
{
    ((C_vt628368*)this)->Release_540730();
}
#endif

// 0x53F5E0 — vtable +0x14 save: base 0x4098D0, then +0x40..+0x5C.
#ifndef MATCHED_NATIVE
#include "sim/Ta4098D0.hpp"
extern void __cdecl sub_4BEBD0(int file, void* buf, int len);
MATCH_FUNC(0x53F5E0)
void C_vt628368::Save_53F5E0(int file)
{
    ((Ta4098D0*)this)->Save_4098D0(file);
    sub_4BEBD0(file, &byte_40, 1);
    sub_4BEBD0(file, &range_44, 4);
    sub_4BEBD0(file, &field_48, 4);
    sub_4BEBD0(file, &engaged_4c, 1);
    sub_4BEBD0(file, &byte_4d, 1);
    sub_4BEBD0(file, &field_50, 4);
    sub_4BEBD0(file, &seen_x_54, 4);
    sub_4BEBD0(file, &seen_y_58, 4);
    sub_4BEBD0(file, &target_id_5c, 4);
}
#endif

// 0x53F670 — vtable +0x1C (start): with a target, remember whether it is our
// own (+0x40) and refuse what the unit cannot attack: class 0x3A; walls, gates
// and other untouchable ids / classes (msg 0x79); a unit whose +0x44 is below
// 100 (msg 0x81 for class 0x35, else 0x76); then the range (+0x44: 0.5 for
// melee classes unless player attribute 0x1C > 1, else the type's +0x134);
// class 0x1E; and missing player abilities (attributes 0x43, 0x1B, 0x1C, 0x57:
// msgs 0x77 / 0x87 / 0x78). A refusal goes to state 0xB for a human player,
// else 0xD. Otherwise state 4 (ok with a target) or 3.
// WIP (~414 diff lines, same block order): register roles differ from the
// start (original: target eax, unit edx, unit->player ebx; ours: unit ebx), so
// the scratch round robin and the cross-jumped Notify_40(0x77) tails (shared
// push/vtable prefix at 0x53F8D4 / 0x53FA4B) come out different.
// W9-3 ralog: u is the split piece 2/2 of the unit_08 CSE temp (prio 2 -> ebx),
// the target temp piece -> edx. Same 412 with u replaced by unit_08 everywhere
// and with a named `up = u->player_0c` (orig loads it into ebx for the +0x40 test).
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
class T53F670Res {
public:
    char pad_000[0x6c];
    float f6c, f70;               // +0x6C attribute 0x1B / 0x1C
    char pad_074[0x10c - 0x74];
    float f10c;                   // +0x10C attribute 0x43
    char pad_110[0x15c - 0x110];
    float f15c;                   // +0x15C attribute 0x57
};
class T53F670Player {
public:
    char pad_00[0x9c];
    int id_9c;                    // +0x9C
    char pad_a0[0xa8 - 0xa0];
    T53F670Res* res_a8;           // +0xA8
    int IsHuman_48F970();
};
class T53F670Master {
public:
    char pad_00[0x10];
    short id_10;                  // +0x10
    char pad_12[0x16 - 0x12];
    short class_16;               // +0x16
    char pad_18[0x134 - 0x18];
    float range_134;              // +0x134
};
class T53F670Obj {
public:
    int vtable_00;
    int id_04;                    // +0x04
    T53F670Master* master_08;     // +0x08
    T53F670Player* player_0c;     // +0x0C
    char pad_10[0x44 - 0x10];
    float f44;                    // +0x44
};
class C_vt628368_53F670 {
public:
    T628368_PAD4(a) T628368_PAD4(b) T628368_PAD4(c) T628368_PAD4(d) T628368_PAD4(e) virtual void f0(); virtual void f1(); virtual void f2();
    virtual void SetState_5C(unsigned char s);             // +0x5C
    int pad_04;
    T53F670Obj* unit_08;          // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T53F670Obj* target_10;        // +0x10
    char pad_14[0x40 - 0x14];
    unsigned char own_40;         // +0x40
    char pad_41[3];
    float range_44;               // +0x44
    void Start_53F670(char ok);
};
// WIP 2026-12-17 (Scripts/guided_search.py) blk 93 -> 47: one Notify_40(0x77) after the IsHuman if/else instead of a copy per arm.
WIP_FUNC(0x53F670)
void C_vt628368_53F670::Start_53F670(char ok)
{
    if (target_10) {
        int cls = target_10->master_08->class_16;
        T53F670Obj* u = unit_08;
        if (target_10->player_0c == u->player_0c)
            own_40 = 1;
        else
            own_40 = 0;
        if (target_10->master_08->class_16 == 0x3a) {
            SetState_5C(0xd);
            return;
        }
        short id = target_10->master_08->id_10;
        if (id == 0x6d || id == 0x26a || id == 0x26b || id == 0x26c || id == 0x26d || cls == 0x1b || cls == 0x27
            || id == 0x9f || id == 0x114 || id == 0x52 || id == 0x68 || id == 0x32 || id == 0xc7) {
            if (u->player_0c->IsHuman_48F970() == 1)
                SetState_5C(0xb);
            else
                SetState_5C(0xd);
            g_6645c4->Notify_40(0x79, unit_08->player_0c->id_9c, 0, 0, 0);
            return;
        }
        if (u->f44 < 100.0f) {
            SetState_5C(0xd);
            T53F670Obj* v = unit_08;
            if (v->master_08->class_16 == 0x35)
                g_6645c4->Notify_40(0x81, v->player_0c->id_9c, 0, 0, 0);
            else
                g_6645c4->Notify_40(0x76, v->player_0c->id_9c, 0, 0, 0);
            return;
        }
        if ((cls == 3 || cls == 0xb || cls == 0x34 || cls == 0x36 || cls == 0x33 || id == 0x23 || id == 0x1a6 || id == 0x224)
            && u->player_0c->res_a8->f70 <= 1.0f)
            range_44 = 0.5f;
        else
            range_44 = u->master_08->range_134;
        if (cls == 0x1e) {
            SetState_5C(0xd);
            return;
        }
        T53F670Res* res = u->player_0c->res_a8;
        if (res->f10c <= 0.0f) {
            if (u->player_0c->IsHuman_48F970() == 1)
                SetState_5C(0xb);
            else
                SetState_5C(0xd);
            g_6645c4->Notify_40(0x77, unit_08->player_0c->id_9c, 1, 0, 0);
            return;
        }
        short tid = target_10->master_08->id_10;
        if (tid == 0x1ae || tid == 0x275) {
            if (u->player_0c->IsHuman_48F970() == 1) {
                SetState_5C(0xb);
                g_6645c4->Notify_40(0x77, unit_08->player_0c->id_9c, 2, 0, 0);
            } else {
                SetState_5C(0xd);
                g_6645c4->Notify_40(0x77, unit_08->player_0c->id_9c, 2, 0, 0);
            }
            return;
        }
        short tcls = target_10->master_08->class_16;
        if ((tcls == 0x12 || tcls == 0x2b) && res->f6c <= 0.0f) {
            if (u->player_0c->IsHuman_48F970() == 1)
                SetState_5C(0xb);
            else
                SetState_5C(0xd);
            g_6645c4->Notify_40(0x77, unit_08->player_0c->id_9c, 0, 0, 0);
            return;
        }
        if ((tcls == 0x36 || tcls == 0x33 || tid == 0x117 || tid == 0x21e || cls == 0xd) && res->f70 <= 0.0f) {
            if (u->player_0c->IsHuman_48F970() == 1)
                SetState_5C(0xb);
            else
                SetState_5C(0xd);
            g_6645c4->Notify_40(0x87, unit_08->player_0c->id_9c, 0, 0, 0);
            return;
        }
        if ((cls == 3 || cls == 0xb || cls == 0x34) && res->f70 <= 0.0f) {
            if (u->player_0c->IsHuman_48F970() == 1)
                SetState_5C(0xb);
            else
                SetState_5C(0xd);
            g_6645c4->Notify_40(0x78, unit_08->player_0c->id_9c, 0, 0, 0);
            return;
        }
        if (unit_08->master_08->class_16 == 0x12 && res->f15c <= 0.0f
            && (cls == 0x15 || cls == 2 || cls == 0x14 || cls == 0x16 || cls == 0x35)) {
            if (u->player_0c->IsHuman_48F970() == 1)
                SetState_5C(0xb);
            else
                SetState_5C(0xd);
            g_6645c4->Notify_40(0x77, unit_08->player_0c->id_9c, 0, 0, 0);
            return;
        }
        if (cls == 0x3b) {
            if (u->player_0c->IsHuman_48F970() == 1)
                SetState_5C(0xb);
            else
                SetState_5C(0xd);
            g_6645c4->Notify_40(0x77, unit_08->player_0c->id_9c, 0, 0, 0);
            return;
        }
    }
    if (ok) {
        if (target_10)
            SetState_5C(4);
        else
            SetState_5C(3);
    } else
        SetState_5C(3);
}
#endif

// 0x53FB30 — vtable +0x5C: release the engaged target and store the state;
// 2/3/1/13/14 hand the type's idle task to the unit (3 also reports
// 0x202/0x25C, 1/13/14 stop it via slot +0x258), 4 / 0xB queue a move to the
// target / goal point at range +0x44 (state 0xD when it cannot be built),
// 6 / 7 start the type's +0x34 / +0x38 task (7 plays its sound and the
// attack effect 0x70 and reloads +0x2C).
#ifndef MATCHED_NATIVE
class T53FB30Snd { public: void Play_51FF10(int a, int b, int c, int d, int e); };
class T53FB30Type {
public:
    char pad_00[0x34];
    int task_34;                  // +0x34
    int task_38;                  // +0x38
    char pad_3c[0x44 - 0x3c];
    T53FB30Snd* snd_44;           // +0x44
};
class T53FB30Player {
public:
    virtual void p000(); virtual void p004(); virtual void p008(); virtual void p00c(); virtual void p010(); virtual void p014(); virtual void p018(); virtual void p01c(); virtual void p020(); virtual void p024(); virtual void p028(); virtual void p02c(); virtual void p030(); virtual void p034(); virtual void p038(); virtual void p03c(); virtual void p040(); virtual void p044(); virtual void p048(); virtual void p04c(); virtual void p050(); virtual void p054(); virtual void p058(); virtual void p05c(); virtual void p060(); virtual void p064(); virtual void p068(); virtual void p06c(); virtual void p070(); virtual void p074(); virtual void p078(); virtual void p07c(); virtual void p080(); virtual void p084(); virtual void p088(); virtual void p08c(); virtual void p090(); virtual void p094(); virtual void p098(); virtual void p09c(); virtual void p0a0(); virtual void Effect_A4(int type, float x, float y, float z, int a5);   // +0xA4 
    char pad_04[0x9c - 0x04];
    int id_9c;                    // +0x9C
};
class T53FB30Obj {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01c(); virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c();
    virtual void Task_40(int id);   // +0x40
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
    virtual void v14c(); virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15c(); virtual void v160();
    virtual void v164(); virtual void v168(); virtual void v16c();
    virtual void Notify_170(int a, int b, int ev, int c, int d, int e);   // +0x170
    virtual void v174(); virtual void v178(); virtual void v17c(); virtual void v180(); virtual void v184(); virtual void v188();
    virtual void v18c(); virtual void v190(); virtual void v194(); virtual void v198(); virtual void v19c(); virtual void v1a0();
    virtual void v1a4(); virtual void v1a8(); virtual void v1ac(); virtual void v1b0(); virtual void v1b4(); virtual void v1b8();
    virtual void v1bc(); virtual void v1c0(); virtual void v1c4(); virtual void v1c8(); virtual void v1cc(); virtual void v1d0();
    virtual void v1d4(); virtual void v1d8(); virtual void v1dc(); virtual void v1e0(); virtual void v1e4(); virtual void v1e8();
    virtual void v1ec(); virtual void v1f0(); virtual void v1f4(); virtual void v1f8(); virtual void v1fc(); virtual void v200();
    virtual void v204(); virtual void v208(); virtual void v20c(); virtual void v210(); virtual void v214(); virtual void v218();
    virtual void v21c(); virtual void v220(); virtual void v224(); virtual void v228(); virtual void v22c(); virtual void v230();
    virtual void v234(); virtual void v238(); virtual void v23c(); virtual void v240(); virtual void v244(); virtual void v248();
    virtual void v24c(); virtual void v250(); virtual void v254();
    virtual void Stop_258();   // +0x258
    int id_04;                    // +0x04
    char* master_08;              // +0x08
    T53FB30Player* player_0c;     // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;       // +0x38
};
class T53FB30Move {
public:
    T53FB30Move(T628368Obj* unit, T628368Obj* target, float range, int a4);
    T53FB30Move(T628368Obj* unit, float x, float y, float z, float range, int a6);
    void SetByte_409E10(unsigned char v);
    char pad_00[0x3d];
    unsigned char mode_3d;        // +0x3D
    char pad_3e[0x44 - 0x3e];
};
MATCH_FUNC(0x53FB30)
void C_vt628368::SetState_53FB30(unsigned char s)
{
    actions_34->Clear_4058C0();
    state_0c = s;
    switch (s) {
    case 3:
        ((C_vt628368*)this)->Release_540730();
        ((T53FB30Obj*)unit_08)->Notify_170(((T53FB30Obj*)unit_08)->id_04, ((T53FB30Obj*)unit_08)->id_04, 0x202, 0x25c, 0, 0);
        ((T53FB30Obj*)unit_08)->Task_40(*(int*)(((T53FB30Obj*)unit_08)->master_08 + 0x18));
        break;
    case 2:
        ((C_vt628368*)this)->Release_540730();
        ((T53FB30Obj*)unit_08)->Task_40(*(int*)(((T53FB30Obj*)unit_08)->master_08 + 0x18));
        break;
    case 11: {
        ((C_vt628368*)this)->Release_540730();
        T53FB30Move* a = new T53FB30Move(unit_08, x_20, y_24, z_28, range_44, ((T53FB30Type*)field_30)->task_34);
        if (!a) {
            SetState_5C(0xd);
            return;
        }
        a->SetByte_409E10(1);
        actions_34->Prepend_405F00(a);
        break;
    }
    case 4: {
        x_20 = ((T53FB30Obj*)target_10)->x_38;
        y_24 = ((T53FB30Obj*)target_10)->y_3c;
        z_28 = ((T53FB30Obj*)target_10)->z_40;
        T53FB30Move* a = new T53FB30Move(unit_08, target_10, range_44, ((T53FB30Type*)field_30)->task_34);
        if (!a) {
            SetState_5C(0xd);
            return;
        }
        actions_34->Prepend_405F00(a);
        a->SetByte_409E10(1);
        a->mode_3d = 2;
        break;
    }
    case 6:
        ((T53FB30Obj*)unit_08)->Task_40(((T53FB30Type*)field_30)->task_34);
        if (*(short*)(((T53FB30Obj*)unit_08)->master_08 + 0x16) == 0x35 && !((C_vt628368*)this)->Engage_540700())
            SetState_5C(0xd);
        break;
    case 7:
        ((T53FB30Obj*)unit_08)->Task_40(((T53FB30Type*)field_30)->task_38);
        if (((T53FB30Type*)field_30)->snd_44)
            ((T53FB30Type*)field_30)->snd_44->Play_51FF10(1, 0, 0, -1, -1);
        if (target_10 && ((T53FB30Obj*)target_10)->player_0c->id_9c > 0)
            ((T53FB30Obj*)target_10)->player_0c->Effect_A4(0x70, ((T53FB30Obj*)unit_08)->x_38, ((T53FB30Obj*)unit_08)->y_3c, ((T53FB30Obj*)unit_08)->z_40, 0);
        f2c = *(float*)(((T53FB30Obj*)unit_08)->master_08 + 0x140);
        if (field_48 < 0.0f)
            field_48 = 0;
        break;
    case 1:
    case 13:
    case 14:
        ((C_vt628368*)this)->Release_540730();
        ((T53FB30Obj*)unit_08)->Task_40(*(int*)(((T53FB30Obj*)unit_08)->master_08 + 0x18));
        ((T53FB30Obj*)unit_08)->Stop_258();
        break;
    }
}
#endif

// 0x53FE60 — vtable +0x28 update of the convert action: drop a vanished /
// dead / held target (state 3), a vanished +0x1C target; stop on a target
// of an allied player (state 1, report 0x1FB/0x25C, ret 4). Re-acquire
// (0x540580), then: 11 / 4 follow the move (4: in range -> 6); 6 waits for
// reach (-> 7, announcing a resumed attempt); 7 chants (+0x48 grows by dt),
// every +0x2C seconds rolls a 0..100 chance against the attempt time window
// (both players' attributes 0x2C0..0x2CC, monks vs buildings / siege 0x2D0..
// 0x2D8) and on success takes the target over (msg 0x7B, population, owner
// slot +0x4C, faith 0x22).
// WIP (prologue and cases 6/7 near-exact; ~118 diff lines against the real
// 1615-byte body): the catalog / size_overrides size 435 is wrong (code ends
// 0x5404AF, jump tables to 0x540504). Left: the shared `return 0` block sits
// after case 0xB's status-4 arm in the original (ours reuses the prologue's),
// case 0xB's 1/2/5 SetState(3) keeps an edx copy (ours merges it into the
// prologue's), case 4's status-3 failure jumps into case 0xB's 0xD copy, and
// ebx/ebp swap in cases 6/7. permute.py 8x40: no gain.
#ifndef MATCHED_NATIVE
extern int __cdecl rand_5FCA45();
class T53FE60Obj;
class T53FE60Player;
class T53FE60World { public: char pad_00[0xa8]; float dt_a8; T53FE60Obj* Get_5EA420(int id); };
class T53FE60Res { public: float f[0x2dc / 4]; };
class T53FE60Player {
public:
    virtual void p000(); virtual void p004(); virtual void p008(); virtual void p00c(); virtual void p010(); virtual void p014();
    virtual void p018();
    virtual int Ally_1C(int player);   // +0x1C
    virtual void p020(); virtual void p024(); virtual void p028(); virtual void p02c(); virtual void p030(); virtual void p034();
    virtual void p038(); virtual void p03c(); virtual void p040(); virtual void p044(); virtual void p048(); virtual void p04c();
    virtual void p050(); virtual void p054(); virtual void p058(); virtual void p05c(); virtual void p060(); virtual void p064();
    virtual void p068(); virtual void p06c(); virtual void p070();
    virtual void Clear_74(int attr, int a2);   // +0x74
    virtual void Add_78(int attr, float v, int a3);   // +0x78
    virtual void p07c(); virtual void p080(); virtual void p084(); virtual void p088(); virtual void p08c(); virtual void p090();
    virtual void p094(); virtual void p098(); virtual void p09c(); virtual void p0a0();
    virtual void Effect_A4(int type, float x, float y, float z, int a5);   // +0xA4
    char pad_04[0x8c - 0x04];
    T53FE60World* world_8c;       // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                    // +0x9C
    char pad_a0[0xa8 - 0xa0];
    T53FE60Res* res_a8;           // +0xA8
};
struct T53FE60Cost { short type; short amount; unsigned char flag; unsigned char pad; };
class T53FE60Master {
public:
    char pad_00[0x10];
    short id_10;                  // +0x10
    char pad_12[0x16 - 0x12];
    short class_16;               // +0x16
    char pad_18[0x2a - 0x18];
    short maxhp_2a;               // +0x2A
    char pad_2c[0x97 - 0x2c];
    unsigned char b97;            // +0x97
    char pad_98[0x146 - 0x98];
    short s146;                   // +0x146
    char pad_148[0x16c - 0x148];
    T53FE60Cost cost_16c[3];      // +0x16C
};
class T53FE60Obj {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01c(); virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c(); virtual void v040(); virtual void v044();
    virtual void v048();
    virtual void Own_4C(T53FE60Player* p);   // +0x4C
    virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c(); virtual void v060(); virtual void v064();
    virtual void v068(); virtual void v06c(); virtual void v070(); virtual void v074(); virtual void v078(); virtual void v07c();
    virtual void v080(); virtual void v084();
    virtual void Res_88(int type, float amount);   // +0x88
    virtual void v08c(); virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09c(); virtual void v0a0();
    virtual void v0a4(); virtual void v0a8(); virtual void v0ac(); virtual void v0b0(); virtual void v0b4(); virtual void v0b8();
    virtual void v0bc(); virtual void v0c0(); virtual void v0c4(); virtual void v0c8(); virtual void v0cc(); virtual void v0d0();
    virtual void v0d4(); virtual void v0d8(); virtual void v0dc(); virtual void v0e0(); virtual void v0e4(); virtual void v0e8();
    virtual void v0ec(); virtual void v0f0(); virtual void v0f4(); virtual void v0f8(); virtual void v0fc(); virtual void v100();
    virtual void v104(); virtual void v108(); virtual void v10c(); virtual void v110(); virtual void v114(); virtual void v118();
    virtual void v11c(); virtual void v120(); virtual void v124(); virtual void v128(); virtual void v12c(); virtual void v130();
    virtual void v134(); virtual void v138(); virtual void v13c(); virtual void v140(); virtual void v144(); virtual void v148();
    virtual void v14c(); virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15c(); virtual void v160();
    virtual void v164(); virtual void v168(); virtual void v16c();
    virtual void Sound_170(int a1, int a2, int a3, int a4, int a5, int a6);   // +0x170
    virtual void v174(); virtual void v178(); virtual void v17c(); virtual void v180(); virtual void v184(); virtual void v188();
    virtual void v18c(); virtual void v190(); virtual void v194(); virtual void v198(); virtual void v19c(); virtual void v1a0();
    virtual void v1a4(); virtual void v1a8(); virtual void v1ac(); virtual void v1b0(); virtual void v1b4(); virtual void v1b8();
    virtual void v1bc(); virtual void v1c0(); virtual void v1c4(); virtual void v1c8(); virtual void v1cc(); virtual void v1d0();
    virtual void v1d4(); virtual void v1d8(); virtual void v1dc(); virtual void v1e0(); virtual void v1e4(); virtual void v1e8();
    virtual void v1ec(); virtual void v1f0(); virtual void v1f4(); virtual void v1f8(); virtual void v1fc(); virtual void v200();
    virtual void v204(); virtual void v208(); virtual void v20c(); virtual void v210(); virtual void v214(); virtual void v218();
    virtual void v21c(); virtual void v220(); virtual void v224(); virtual void v228(); virtual void v22c(); virtual void v230();
    virtual void v234(); virtual void v238(); virtual void v23c(); virtual void v240(); virtual void v244(); virtual void v248();
    virtual void v24c(); virtual void v250(); virtual void v254(); virtual void v258(); virtual void v25c(); virtual void v260();
    virtual void v264(); virtual void v268(); virtual void v26c(); virtual void v270(); virtual void v274(); virtual void v278();
    virtual void v27c(); virtual void v280(); virtual void v284(); virtual void v288(); virtual void v28c(); virtual void v290();
    virtual void v294(); virtual void v298(); virtual void v29c(); virtual void v2a0(); virtual void v2a4(); virtual void v2a8();
    virtual void v2ac(); virtual void v2b0(); virtual void v2b4(); virtual void v2b8(); virtual void v2bc(); virtual void v2c0();
    virtual void v2c4(); virtual void v2c8(); virtual void v2cc(); virtual void v2d0(); virtual void v2d4(); virtual void v2d8();
    virtual void v2dc(); virtual void v2e0(); virtual void v2e4(); virtual void v2e8(); virtual void v2ec();
    virtual char Reach_2F0(T53FE60Obj* t, int a2, int a3);   // +0x2F0
    int id_04;                    // +0x04
    T53FE60Master* master_08;     // +0x08
    T53FE60Player* player_0c;     // +0x0C
    char pad_10[0x20 - 0x10];
    T53FE60Obj* holder_20;        // +0x20
    char pad_24[0x30 - 0x24];
    float hp_30;                  // +0x30
    char pad_34[0x38 - 0x34];
    float x_38, y_3c, z_40;       // +0x38
    char pad_44[0x48 - 0x44];
    unsigned char state_48;       // +0x48
    float Dist_52B460(T53FE60Obj* o);
};
class T53FE60Ping { public: void AddPing_5C3260(T53FE60Obj* o, int notify); };
class T53FE60Ui { public: char pad_00[0x1068]; T53FE60Ping* ping_1068; };
class T53FE60Type { public: char pad_00[0x1c]; float min_1c; float max_20; };
class T53FE60List {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual unsigned char Status_10();                     // +0x10
};
class C_vt628368_53FE60 {
public:
    T628368_PAD4(a) T628368_PAD4(b) T628368_PAD4(c) T628368_PAD4(d) T628368_PAD4(e) virtual void f0();
    virtual void SetTarget_54(T53FE60Obj* t);              // +0x54
    virtual void SetTarget2_58(T53FE60Obj* t);             // +0x58
    virtual void SetState_5C(unsigned char s);             // +0x5C
    int pad_04;
    T53FE60Obj* unit_08;          // +0x08
    unsigned char state_0c;       // +0x0C
    char pad_0d[3];
    T53FE60Obj* target_10;        // +0x10
    int pad_14;
    int target_id_18;             // +0x18
    int target2_id_1c;            // +0x1C
    char pad_20[0x2c - 0x20];
    float timer_2c;               // +0x2C
    T53FE60Type* type_30;         // +0x30
    T53FE60List* actions_34;      // +0x34
    char pad_38[0x44 - 0x38];
    float range_44;               // +0x44
    float time_48;                // +0x48
    unsigned char engaged_4c;     // +0x4C
    char Update_53FE60();
};
// WIP: 78 instructions differ, blk 28 (was 46 instr/blk 40; blk-near guided_search: case 4 outer break -> return 0). Left: remaining register/scheduling differences.
// logic-check 2026-12-16: calls 47/49 = codegen: the original cross-jumps the post-fcomp `slot +0x5C(0xD); return 0` into an earlier identical block; ours keeps copies (branch sense inverted, same values)
// blk-near 2026-12-18: 5 tries + guided_search baseline 40 -> 28 (78 instr), kept improvement, no drop.
// Tried scoped T53FE60Obj* t6 local for target_10 guard (40), case11 status 1/2/5 return0 (40),
// reorder case11 inner arms 1/2/5 first (45), case11 inner switch->if/else (55), swap outer case11/case4 (56);
// guided_search best edit case4 outer break -> return0 (40 -> 28); guided_search improved base 28 -> 28.
WIP_FUNC(0x53FE60)
char C_vt628368_53FE60::Update_53FE60()
{
    if (target_id_18 != -1 && !unit_08->player_0c->world_8c->Get_5EA420(target_id_18)) {
        SetTarget_54(0);
        SetState_5C(3);
        return 0;
    }
    if (target2_id_1c != -1 && !unit_08->player_0c->world_8c->Get_5EA420(target2_id_1c))
        SetTarget2_58(0);
    if (target_10 && (target_10->state_48 != 2 || target_10->holder_20)) {
        SetTarget_54(0);
        SetState_5C(3);
        return 0;
    }
    if (target_10 && unit_08->player_0c->Ally_1C(target_10->player_0c->id_9c) == 1) {
        unsigned char s = state_0c;
        if (s == 7 || s == 6 || s == 4) {
            if (unit_08->master_08->class_16 != 0x35 || engaged_4c)
                unit_08->Res_88(0x22, 0);
        }
        SetState_5C(1);
        unit_08->Sound_170(unit_08->id_04, unit_08->id_04, 0x1fb, 0x25c, 0, 0);
        return 4;
    }
    ((C_vt628368*)this)->Update_540580();
    switch (state_0c) {
    case 11:
        switch (actions_34->Status_10()) {
        case 4:
            SetTarget_54(0);
            SetState_5C(0xb);
            break;
        case 3:
            SetState_5C(0xd);
            break;
        case 1:
        case 2:
        case 5:
            SetState_5C(3);
            break;
        }
        break;
    case 4:
        switch (actions_34->Status_10()) {
        case 4:
        case 5:
            SetTarget_54(0);
            SetState_5C(0xb);
            break;
        case 3:
            if (unit_08->Dist_52B460(target_10) > range_44) {
                SetState_5C(0xd);
                break;
            }
        case 1:
            SetState_5C(6);
            break;
        case 2:
            SetState_5C(6);
            break;
        }
        return 0;
    case 6:
        if (!target_10) {
            SetState_5C(3);
            return 0;
        }
        if (!unit_08->Reach_2F0(target_10, 0, 0))
            break;
        SetState_5C(7);
        if (time_48 <= 0.0f) {
            g_6645c4->Notify_40(0x89, unit_08->player_0c->id_9c, target_10->player_0c->id_9c, target_10->id_04,
                                (int)(time_48 * 100.0f));
            T53FE60Obj* t = target_10;
            t->Sound_170(unit_08->id_04, t->id_04, 0x1f4, unit_08->id_04, (int)t->hp_30, t->master_08->maxhp_2a);
            T53FE60Ping* p = ((T53FE60Ui*)g_6645c4->field_149c)->ping_1068;
            if (p)
                p->AddPing_5C3260(unit_08, 1);
        }
        break;
    case 7: {
        T53FE60Obj* t = target_10;
        if (!t) {
            SetState_5C(3);
            return 0;
        }
        t->Sound_170(unit_08->id_04, t->id_04, 0x1f4, unit_08->id_04, (int)t->hp_30, t->master_08->maxhp_2a);
        time_48 += unit_08->player_0c->world_8c->dt_a8;
        timer_2c -= unit_08->player_0c->world_8c->dt_a8;
        if (timer_2c > 0.0f)
            break;
        if (target_10 && target_10->player_0c->id_9c > 0)
            target_10->player_0c->Effect_A4(0x70, unit_08->x_38, unit_08->y_3c, unit_08->z_40, 0);
        int roll = rand_5FCA45() * 100 / 0x7fff;
        T53FE60Obj* u = unit_08;
        float bonus = 0;
        if (u->master_08->class_16 != 0x35) {
            T53FE60Master* m = target_10->master_08;
            if (m->id_10 == 0x1c0 || m->id_10 == 0x222 || m->class_16 == 2 || m->class_16 == 0x14
                || m->class_16 == 0x15 || m->class_16 == 0x16 || m->class_16 == 0x35 || m->b97 == 2 || m->b97 == 0xa)
                bonus = 3.0f;
        }
        T53FE60Obj* tt = target_10;
        T53FE60Player* tp = tt->player_0c;
        T53FE60Res* tr = tp->res_a8;
        if (tr->f[0x134 / 4] != 0.0f)
            bonus += tr->f[0x134 / 4];
        if (bonus > 0.0f)
            roll = (int)(roll * bonus);
        float maxt;
        float mint;
        int thresh;
        if (tt->master_08->class_16 == 3 || tt->master_08->class_16 == 0x34) {
            T53FE60Res* ur = u->player_0c->res_a8;
            thresh = (int)ur->f[0x2d8 / 4];
            mint = ur->f[0x2d0 / 4];
            maxt = ur->f[0x2d4 / 4];
        } else {
            thresh = u->master_08->s146;
            mint = type_30->min_1c;
            maxt = type_30->max_20;
        }
        T53FE60Player* up = u->player_0c;
        if (time_48 < up->res_a8->f[0x2c0 / 4] + tr->f[0x2c8 / 4] + mint)
            thresh = -1000;
        else if (!(up->res_a8->f[0x2c4 / 4] + tr->f[0x2cc / 4] + maxt > time_48))
            thresh = 1000;
        if (roll <= thresh) {
            g_6645c4->Notify_40(0x7b, up->id_9c, tp->id_9c, tt->id_04, (int)(time_48 * 100.0f));
            ((C_vt628368*)this)->Release_540730();
            int n = 0;
            T53FE60Obj* o = target_10;
            if (o->master_08) {
                for (int k = 0; k < 3; k++)
                    if (o->master_08->cost_16c[k].type >= 0 && o->master_08->cost_16c[k].flag == 1)
                        n += o->master_08->cost_16c[k].amount;
            }
            o->player_0c->Add_78(0x9a, 1.0f, 0);
            target_10->player_0c->Add_78(0x62, (float)-n, 0);
            if (target_10->player_0c->res_a8->f[0x188 / 4] < 0.0f)
                target_10->player_0c->Clear_74(0x62, 0);
            target_10->Own_4C(unit_08->player_0c);
            unit_08->player_0c->Add_78(0x29, 1.0f, 0);
            unit_08->player_0c->Add_78(0xaa, (float)n, 0);
            unit_08->Res_88(0x22, 0);
            SetState_5C(3);
        }
        SetState_5C(4);
        break;
    }
    case 1:
        return 1;
    case 13:
        unit_08->Sound_170(unit_08->id_04, unit_08->id_04, 0x1f9, 0x25c, 0, 0);
        SetState_5C(2);
        return 3;
    }
    return 0;
}
#endif

// 0x540510 — vtable +0x30: chase object o (code via slot +0x1C), keeping
// its position as the goal and last seen spot.
MATCH_FUNC(0x540510)
int C_vt628368::Target_540510(T628368Obj* o, float x, float y, float z)
{
    if (o) {
        if (o == target_10 && (state_0c == 4 || state_0c == 6 || state_0c == 7))
            return 1;
        SetTarget_54(o);
        x_20 = o->x_38;
        y_24 = o->y_3c;
        z_28 = o->z_40;
        seen_x_54 = x_20;
        seen_y_58 = y_24;
        target_id_5c = -1;
        Activate_1C(1);
        return 1;
    }
    return 0;
}

// 0x540580 — re-acquire the remembered target id when idle, then chase:
// 1 = in range, 3 = moving to the last seen spot, 4 = out of range, 5 = wait.
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x540580)
int C_vt628368::Update_540580()
{
    if (state_0c != 6 && state_0c != 7 && !target_10) {
        T628368Obj* o = unit_08->owner_0c->world_8c->Get_5EA420(target_id_5c);
        if (o && unit_08->Dist_52B460(o) < unit_08->master_08->range_2c) {
            Work_34(o, o->x_38, o->y_3c, o->z_40);
            return 1;
        }
    }
    if (!target_10)
        return 0;
    char vis = 0;
    if (unit_08->Get_52BDA0()) {
        T628368Obj* t = target_10;
        T628368Obj* u = unit_08;
        vis = u->Get_52BDA0()->M_416E20(u->owner_0c->f88, (int)t->x_38, (int)t->y_3c);
        if (vis == 0xf) {
            seen_x_54 = target_10->x_38;
            seen_y_58 = target_10->y_3c;
        }
    }
    if (unit_08->Dist_52B460(target_10) <= range_44)
        return 1;
    float d = 0.0f;
    if (vis != 0xf) {
        float dx = seen_x_54 - target_10->x_38;
        float dy = seen_y_58 - target_10->y_3c;
        d = (float)sqrt(dy * dy + dx * dx);
        if (d > unit_08->master_08->range_2c) {
            x_20 = seen_x_54;
            y_24 = seen_y_58;
            target_id_5c = target_10->id_04;
            SetTarget_54(0);
            SetState_5C(0xb);
            return 3;
        }
    }
    if (d > unit_08->master_08->range_2c) {
        SetState_5C(4);
        return 4;
    }
    return 5;
}
#endif

// 0x540700 — engage the target once (slot +0x21C), remembering it in +0x4C.
MATCH_FUNC(0x540700)
int C_vt628368::Engage_540700()
{
    if (engaged_4c)
        return 1;
    if (!target_10)
        return 0;
    target_10->Engage_21C();
    engaged_4c = 1;
    return 1;
}

// 0x540730 — undo 0x540700 (slot +0x220).
MATCH_FUNC(0x540730)
void C_vt628368::Release_540730()
{
    if (engaged_4c) {
        engaged_4c = 0;
        if (target_10)
            target_10->Release_220();
    }
}
