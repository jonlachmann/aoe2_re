#include "C_vt620A64.hpp"

MATCH_FUNC(0x46A900)
C_vt620A64* C_vt620A64::Ref_46A900()
{
    return (C_vt620A64*)((char*)this + 4);
}

MATCH_FUNC(0x46A940)
C_vt620A64* C_vt620A64::Ref_46A940()
{
    return (C_vt620A64*)((char*)this + 0x10);
}

MATCH_FUNC(0x46A950)
C_vt620A64* C_vt620A64::Ref_46A950()
{
    return (C_vt620A64*)((char*)this + 0x1c);
}

MATCH_FUNC(0x46A960)
C_vt620A64* C_vt620A64::Ref_46A960()
{
    return (C_vt620A64*)((char*)this + 0x28);
}

MATCH_FUNC(0x46A970)
C_vt620A64* C_vt620A64::Ref_46A970()
{
    return (C_vt620A64*)((char*)this + 0x64);
}

MATCH_FUNC(0x46A980)
void C_vt620A64::Copy_46A980(Three46* src)
{
    field_64 = *src;
}

MATCH_FUNC(0x46A9A0)
float C_vt620A64::Get_46A9A0()
{
    return *(float*)((char*)this + 0x6c);
}

MATCH_FUNC(0x46A9B0)
void C_vt620A64::SetInt_46A9B0(int v)
{
    *(int*)((char*)this + 0x6c) = v;
}

MATCH_FUNC(0x46A9C0)
void C_vt620A64::SetInt_46A9C0(int v)
{
    *(int*)((char*)this + 0xb0) = v;
}

MATCH_FUNC(0x46A9D0)
float C_vt620A64::Get_46A9D0()
{
    return *(float*)((char*)this + 0x68);
}

MATCH_FUNC(0x46A9E0)
void C_vt620A64::SetInt_46A9E0(int v)
{
    *(int*)((char*)this + 0x68) = v;
}

MATCH_FUNC(0x46A9F0)
float C_vt620A64::Get_46A9F0()
{
    return *(float*)((char*)this + 0x64);
}

MATCH_FUNC(0x46AA00)
void C_vt620A64::SetInt_46AA00(int v)
{
    *(int*)((char*)this + 0x64) = v;
}

MATCH_FUNC(0x46AA10)
C_vt620A64* C_vt620A64::Ref_46AA10()
{
    return (C_vt620A64*)((char*)this + 0x70);
}

MATCH_FUNC(0x46AA20)
void C_vt620A64::Copy_46AA20(Three46* src)
{
    field_70 = *src;
}

MATCH_FUNC(0x46AA40)
float C_vt620A64::Get_46AA40()
{
    return *(float*)((char*)this + 0x78);
}

MATCH_FUNC(0x46AA50)
void C_vt620A64::SetInt_46AA50(int v)
{
    *(int*)((char*)this + 0x78) = v;
}

MATCH_FUNC(0x46AA60)
float C_vt620A64::Get_46AA60()
{
    return *(float*)((char*)this + 0x74);
}

MATCH_FUNC(0x46AA70)
void C_vt620A64::SetInt_46AA70(int v)
{
    *(int*)((char*)this + 0x74) = v;
}

MATCH_FUNC(0x46AA80)
float C_vt620A64::Get_46AA80()
{
    return *(float*)((char*)this + 0x70);
}

MATCH_FUNC(0x46AA90)
void C_vt620A64::SetInt_46AA90(int v)
{
    *(int*)((char*)this + 0x70) = v;
}

MATCH_FUNC(0x46AAA0)
float C_vt620A64::Get_46AAA0()
{
    return *(float*)((char*)this + 0x94);
}

MATCH_FUNC(0x46AAB0)
float C_vt620A64::Get_46AAB0()
{
    return *(float*)((char*)this + 0x98);
}

MATCH_FUNC(0x46AAC0)
float C_vt620A64::Get_46AAC0()
{
    return *(float*)((char*)this + 0x9c);
}

MATCH_FUNC(0x46AB60)
void C_vt620A64::SetInt_46AB60(int v)
{
    *(int*)((char*)this + 0xac) = v;
}

extern void __cdecl sub_5F90B0(void* p);

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td46ab90 {
public:
    void Other_46ab90();
};
class Sd46AB70 {
public:
    Sd46AB70* D_46AB70(int flags);
};
MATCH_FUNC(0x46AB70)
Sd46AB70* Sd46AB70::D_46AB70(int flags)
{
    ((Td46ab90*)this)->Other_46ab90();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}


class S4886C0 {
public:
    char pad_00[0xa8];
    char* field_a8;
    int M_4886C0();
};

class Td488350 {
public:
    void Other_488350();
};
extern int __cdecl rand_5FCA45();

// --- 0x470DA0..0x4727D0: unit-group order helpers (batch 25) ---
#include "gfx/C_cluster_465B10.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
static inline C_vt62D238* World() { return g_6645c4->field_41c; }
extern void* __cdecl sub_5F8F60(int n);


// 0x46AE40 — set the group's world id (+0xC4); 0x5E5CF0 hands out ids.
MATCH_FUNC(0x46AE40)
void C_vt620A64::SetId_46AE40(int v)
{
    id_C4 = v;
}

// 0x46AE50 — set the group stance; a whole world group (+0xF4 == 1) pushes
// it to every member's AI (0x4174A0).
MATCH_FUNC(0x46AE50)
void C_vt620A64::SetStance_46AE50(int v)
{
    field_CC = v;
    if (field_F4 == 1) {
        for (int i = 0; i < count_D0; i++) {
            C_vt61CE24* u = World()->GetObject_5EA420(ids_D8[i]);
            if (u && u->AI_52BDA0())
                u->AI_52BDA0()->SetStance_4174A0(v);
        }
    }
}

// 0x46B080 — majority vote over the members' AI +0x190 stance; adopt it
// (0x46C910) unless it is 0..2, else reset (0x46C950) and clear the votes.
MATCH_FUNC(0x46B080)
void C_vt620A64::Vote_46B080()
{
    int counts[9];
    int i;
    for (i = 0; i < 9; i++)
        counts[i] = 0;
    for (i = 0; i < count_D0; i++) {
        C_vt61CE24* u = World()->GetObject_5EA420(ids_D8[i]);
        if (u && u->AI_52BDA0()) {
            unsigned char s = u->AI_52BDA0()->byte_190;
            if (s < 9)
                counts[s]++;
        }
    }
    int best = 0;
    for (int k = 1; k < 9; k++) {
        if (counts[k] > counts[best])
            best = k;
    }
    if (best != -1 && best != 0 && best != 2 && best != 1) {
        M_46C910(best);
        return;
    }
    M_46C950();
    for (i = 0; i < count_D0; i++) {
        C_vt61CE24* u = World()->GetObject_5EA420(ids_D8[i]);
        if (u && u->AI_52BDA0())
            u->AI_52BDA0()->byte_190 = 0;
    }
}

// 0x46B1B0 — replace the +0xE4 id list with a copy of ids[n].
#pragma intrinsic(memcpy)
MATCH_FUNC(0x46B1B0)
int C_vt620A64::SetIds_46B1B0(int* ids, int n)
{
    if (ids_E4) {
        sub_5F90B0(ids_E4);
        ids_E4 = 0;
    }
    count_E4 = 0;
    ids_E4 = (int*)sub_5F8F60(n * 4);
    if (!ids_E4)
        return 0;
    memcpy(ids_E4, ids, n * 4);
    count_E4 = n;
    return 1;
}
#pragma function(memcpy)

// 0x46C730 / 0x46C750 — clear / bump the +0x1C counter of the per-unit
// 0x30-byte record `i` (+0xDC); -1 is ignored.
MATCH_FUNC(0x46C730)
int C_vt620A64::Clear_46C730(int i)
{
    int result = i;
    if (i != -1) {
        result = 48 * i;
        *(int*)((char*)this->recs_DC + 48 * i + 28) = 0;
    }
    return result;
}

MATCH_FUNC(0x46C750)
int* C_vt620A64::Count_46C750(int i)
{
    int* result = (int*)i;
    if (i != -1) {
        result = (int*)((char*)this->recs_DC + 48 * i + 28);
        ++*result;
    }
    return result;
}

// 0x46CDF0 — formation type of the current layout (+0xF0), -1 without one.
MATCH_FUNC(0x46CDF0)
int C_vt620A64::FormType_46CDF0()
{
    char* p = (char*)this->form_F0;
    if (p != 0)
        return *(int*)p;
    return -1;
}
#pragma function(memcpy)

struct TUGVec {
    float x, y, z;
    TUGVec() { x = 0.0f; y = 0.0f; z = 0.0f; }
};
struct TUGRec {
    int id_00;
    int field_04;
    int field_08;
    TUGVec a_0c;
    Vector3 b_18;
    TUGVec c_24;
    TUGRec() { Reset(); }
    void Reset()
    {
        id_00 = 0;
        field_04 = -1;
        field_08 = -1;
        a_0c.x = 0.0f; a_0c.y = 0.0f; a_0c.z = 0.0f;
        b_18.x = 0.0f; b_18.y = 0.0f; b_18.z = 0.0f;
        c_24.x = 0.0f; c_24.y = 0.0f; c_24.z = 0.0f;
    }
};

extern unsigned int g_620960;
extern unsigned int g_62096c;
class T416E90 { public: void M_416E90(int ms); };
// Unit view for the float-returning slot +0x118 (C_vt61CE24 declares double).
class TUnitSpeed {
public:
    virtual void p00();
    virtual void p01();
    virtual void p02();
    virtual void p03();
    virtual void p04();
    virtual void p05();
    virtual void p06();
    virtual void p07();
    virtual void p08();
    virtual void p09();
    virtual void p10();
    virtual void p11();
    virtual void p12();
    virtual void p13();
    virtual void p14();
    virtual void p15();
    virtual void p16();
    virtual void p17();
    virtual void p18();
    virtual void p19();
    virtual void p20();
    virtual void p21();
    virtual void p22();
    virtual void p23();
    virtual void p24();
    virtual void p25();
    virtual void p26();
    virtual void p27();
    virtual void p28();
    virtual void p29();
    virtual void p30();
    virtual void p31();
    virtual void p32();
    virtual void p33();
    virtual void p34();
    virtual void p35();
    virtual void p36();
    virtual void p37();
    virtual void p38();
    virtual void p39();
    virtual void p40();
    virtual void p41();
    virtual void p42();
    virtual void p43();
    virtual void p44();
    virtual void p45();
    virtual void p46();
    virtual void p47();
    virtual void p48();
    virtual void p49();
    virtual void p50();
    virtual void p51();
    virtual void p52();
    virtual void p53();
    virtual void p54();
    virtual void p55();
    virtual void p56();
    virtual void p57();
    virtual void p58();
    virtual void p59();
    virtual void p60();
    virtual void p61();
    virtual void p62();
    virtual void p63();
    virtual void p64();
    virtual void p65();
    virtual void p66();
    virtual void p67();
    virtual void p68();
    virtual void p69();
    virtual float Speed_118();
};
class T52BDA0 { public: T416E90* Get_52BDA0(); };

struct TUGMaster {
    char pad_00[0x34];
    int field_34;
    char pad_38[0x6e - 0x38];
    short field_6e;
};
class TUGPath {
public:
    char pad_00[0x08];
    int field_08;
    int count_0c;
    char pad_10[0x18 - 0x10];
    float dist_18;
    int M_4A70C0();
    void M_4A7270(int* ids, int n);
};
extern int __cdecl sub_4A7720(const Vector3& from, Vector3* to, int a3, int a4, int target,
                              int* ids, int nids, int a8, int a9, TWorldPath* path, int a11,
                              int a12, int a13);
extern int g_66c9b8[2];

// 0x470DA0 — idle/finish check: done when slot +0x94(1) reports done with
// no +0xF4 pending order, or slot +0x78 reports done. Otherwise, unless +0xB4
// is set or 0x4886C0 is busy, drop the order: re-lay the formation (0x472170
// mode 1) when +0xF4 is clear, else reset the target block. The flag updates
// go through a pointer, which keeps the original's reload/store order.
MATCH_FUNC(0x470DA0)
int C_vt620A64::M_470DA0(int* done)
{
    if (Check_94(1) == 1 && field_F4 == 0) {
        *done = 1;
        return 0;
    }
    if (Done_78() == 1) {
        *done = 1;
        return 0;
    }
    if (field_B4 == 0 && ((S4886C0*)this)->M_4886C0() == 0) {
        field_33C = -1;
        unsigned* pf = &flags_FC;
        *pf &= ~g_620960;
        if (field_F4 == 0) {
            unsigned* pg = &flags_FC;
            *pg |= g_62096c;
            M_472170(form_F0, 1, -1, ids_D8, count_D0);
            return 1;
        }
        field_350 = -1;
        target_34C = -1;
        pos_354[0] = 0.0f;
        pos_354[1] = 0.0f;
        pos_354[2] = 0.0f;
        range_360 = 0.0f;
        field_364 = 0;
    }
    return 0;
}

struct TUGA8 { char pad_00[0x10]; int field_10; };
class TUGPlanner {
public:
    void M_43FAC0(C_vt620A64* g, int* ids, int n, C_vt61CE24* t, TFormSaved* out, int a6, float r);
};
struct TUGEffect { char pad_00[0xd0]; int count_d0; char pad_d4[4]; int* ids_d8; };
class TUGMaster2 { public: char pad_00[0x6d]; char byte_6d; };
class TUnitFC {
public:
    virtual void q00();
    virtual void q01();
    virtual void q02();
    virtual void q03();
    virtual void q04();
    virtual void q05();
    virtual void q06();
    virtual void q07();
    virtual void q08();
    virtual void q09();
    virtual void q10();
    virtual void q11();
    virtual void q12();
    virtual void q13();
    virtual void q14();
    virtual void q15();
    virtual void q16();
    virtual void q17();
    virtual void q18();
    virtual void q19();
    virtual void q20();
    virtual void q21();
    virtual void q22();
    virtual void q23();
    virtual void q24();
    virtual void q25();
    virtual void q26();
    virtual void q27();
    virtual void q28();
    virtual void q29();
    virtual void q30();
    virtual void q31();
    virtual void q32();
    virtual void q33();
    virtual void q34();
    virtual void q35();
    virtual void q36();
    virtual void q37();
    virtual void q38();
    virtual void q39();
    virtual void q40();
    virtual void q41();
    virtual void q42();
    virtual void q43();
    virtual void q44();
    virtual void q45();
    virtual void q46();
    virtual void q47();
    virtual void q48();
    virtual void q49();
    virtual void q50();
    virtual void q51();
    virtual void q52();
    virtual void q53();
    virtual void q54();
    virtual void q55();
    virtual void q56();
    virtual void q57();
    virtual void q58();
    virtual void q59();
    virtual void q60();
    virtual void q61();
    virtual void q62();
    virtual char M_fc(int a);
};
extern float g_6209d8;
extern unsigned int g_620964;
extern unsigned int g_620968;
extern int g_66d4c0[];

// 0x470EA0 — per-tick group step (slot +0xA8 caller 0x46B270): pick the
// target (+0x350 == 1: object +0x34C, else the first unit of effect +0x34C);
// without one, reset and walk to the +0x354 point (0x46DEF0). Per rank 0..3
// (0x46A500) with a positive +0x1C range that passes 0x469E10, order the rank
// at the target (0x471E30 when range >= 7, else plan through the world +0x1E4
// planner 0x43FAC0 and 0x471E30/0x471F60). Then follow-up checks on +0xFC.
// Real size 1064 (catalog 916; tails 0x471234/0x47128F are fragments).
// WIP: logic reconstructed; far off (~400 lines): orig keeps 1 in ebp and t
// in esi, reloads rank->f1c per use (ours caches it with fst), different
// branch layout. Needs a top-down pass.
#pragma intrinsic(memcpy)
WIP_FUNC(0x470EA0)
int C_vt620A64::Step_470EA0(int* done)
{
    if (field_F4 == 1)
        return 0;
    C_vt61CE24* lead = World()->GetObject_5EA420(ids_D8[0]);
    if (lead == 0)
        return 0;
    C_vt61CE24* t;
    if (field_350 == 1)
        t = World()->GetObject_5EA420(target_34C);
    else {
        TUGEffect* e = (TUGEffect*)World()->FindEffect_5EB0F0(target_34C);
        if (e == 0 || e->count_d0 <= 0)
            goto none;
        t = World()->GetObject_5EA420(e->ids_d8[0]);
    }
    if (t == 0) {
    none:
        float r = range_360;
        Vector3 p = *(Vector3*)pos_354;
        Reset_471BE0();
        M_46DEF0(0, p.x, p.z, r, 0);
        *done = 1;
        return 0;
    }
    TUGPlanner* planner = *(TUGPlanner**)((char*)World() + 0x1e4);
    for (int k = 0; k < 4; k++) {
        C_cluster_469D80* rk = ranks_174.Find_46A500(k);
        if (rk == 0 || rk->count_C <= 0 || !((*(float*)&rk->field_1C) > 0.0f))
            continue;
        if (rk->InRange_469E10(t, (*(float*)&rk->field_1C), g_6209d8) == 0)
            continue;
        int n = rk->count_C;
        memcpy(g_66d4c0, rk->arr_14, n * 4);
        if ((*(float*)&rk->field_1C) >= 7.0f)
            Order_471E30(g_66d4c0, n, t->field_04, 1);
        else {
            TFormSaved* sv = (TFormSaved*)saved_340;
            planner->M_43FAC0(this, g_66d4c0, n, t, sv, field_A8->field_10, (*(float*)&rk->field_1C));
            if (sv->count_00 <= 0)
                Order_471E30(g_66d4c0, n, t->field_04, 1);
            else
                Order_471F60(sv, g_66d4c0, n);
        }
    }
    if (field_350 == 1) {
        Vector3 d = t->CopyE4_407CB0() - *(Vector3*)pos_354;
        if ((float)sqrt(d.z * d.z + d.x * d.x) > 1.0f) {
            char c = ((TUnitFC*)t)->M_fc(lead->field_0C);
            if (c != 0xf && !(c == (char)0x80 && ((TUGMaster2*)t->field_08)->byte_6d != 0)) {
                M_46DEF0(0, pos_354[0], pos_354[2], 0, 0);
                return 0;
            }
            M_46E2D0(t, t->CopyE4_407CB0().x, t->CopyE4_407CB0().z);
            return 0;
        }
    }
    if (Done_78() == 1)
        *done = 1;
    else if (((S4886C0*)this)->M_4886C0() == 0)
        flags_FC |= g_620964;
    if (((T52B460Target*)t)->Method_52B510(*(int*)&pos_04[0], *(int*)&pos_04[2], *(int*)&pos_04[1]) <= range_360) {
        slot_32();
        flags_FC |= g_620964;
    }
    if ((flags_FC & g_620964) == 0)
        return 0;
    if ((g_620968 & flags_FC) == 0)
        return 0;
    flags_FC &= ~g_620968;
    int n = count_D0;
    memcpy(g_66d4c0, ids_D8, n * 4);
    TFormSaved* sv = (TFormSaved*)saved_340;
    planner->M_43FAC0(this, ids_D8, count_D0, t, sv, field_A8->field_10, range_360);
    if (sv->count_00 <= 0)
        Order_471E30(g_66d4c0, n, t->field_04, 1);
    else
        Order_471F60(sv, g_66d4c0, n);
    return 1;
}
#pragma function(memcpy)

// 0x471A90 — attack the +0x34C target: done when slot +0x78 says so and the
// target is gone or out of +0x360 range; otherwise order every unit at it
// (0x2713 = attack-move via slot +0x308, else slot +0xA0), then reset.
MATCH_FUNC(0x471A90)
int C_vt620A64::Attack_471A90(int* done)
{
    float best = 3.402823466e+38F;
    C_vt61CE24* t = World()->GetObject_5EA420(target_34C);
    if (t != 0)
        best = ((T52B460Target*)t)->Method_52B510(*(int*)&pos_04[0], *(int*)&pos_04[2], 0);
    if (Done_78() == 1 && (t == 0 || best > range_360)) {
        *done = 1;
        return 0;
    }
    if (t != 0) {
        for (int i = 0; i < count_D0; i++) {
            C_vt61CE24* u = World()->GetObject_5EA420(ids_D8[i]);
            if (u != 0) {
                u->M_4088A0();
                u->Halt_48F170();
                if (field_33C == 0x2713)
                    u->Order_408370(t, t->field_38, t->field_3C, t->field_40, 0, 3);
                else
                    u->M_408060(t, t->field_38, t->field_3C, t->field_40);
            }
        }
    }
    field_33C = -1;
    Reset_471BE0();
    unsigned* pf = &flags_FC;
    *pf &= ~g_620960;
    return field_F4 == 0;
}

// 0x471C30 — stop every unit of the +0xEC layout that the +0xF0 layout
// no longer holds (slots +0x290, +0x2D4).
MATCH_FUNC(0x471C30)
void C_vt620A64::M_471C30()
{
    if (form_EC != 0 && form_F0 != 0) {
        TFormSlot* s = form_EC->slots_0c;
        if (s != 0) {
            for (int i = 0; i < form_EC->count_04; i++) {
                if (form_F0->Find_465BB0(s[i].id_00) == -1) {
                    C_vt61CE24* u = World()->GetObject_5EA420(s[i].id_00);
                    if (u != 0) {
                        u->Stop_48F830();
                        u->M_4921F0();
                    }
                }
            }
        }
    }
}

// 0x471CB0 — path every +0xF0 layout slot's unit to its slot point
// (0x4A7720); hand good paths to the unit (+0x250) and 0x46C560.
MATCH_FUNC(0x471CB0)
void C_vt620A64::Path_471CB0()
{
    if (form_F0 != 0) {
        TFormSlot* s = form_F0->slots_0c;
        if (s != 0) {
            for (int i = 0; i < form_F0->count_04; i++) {
                if (form_F0->Find_465BB0(s[i].id_00) == -1)
                    continue;
                C_vt61CE24* u = World()->GetObject_5EA420(s[i].id_00);
                if (u == 0)
                    continue;
                TWorldPath* path = World()->AddPath_5EACE0();
                if (path == 0)
                    continue;
                Vector3* p = &s[i].pos_1c;
                TUGMaster* m = (TUGMaster*)u->field_08;
                int res = sub_4A7720(u->CopyE4_407CB0(), p, m->field_34, 0, -1, ids_D8,
                                     count_D0, 0, 0, path,
                                     (int)World()->tbl_60[m->field_6e], 0, field_C8);
                if (res != 4 && res != 3 && res != 0 && ((TUGPath*)path)->count_0c >= 2) {
                    if (u->SetPath_48EEB0(path, -1, 0, 0) == 1)
                        Place_46C560(u->field_04, ((TUGPath*)path)->field_08, 1, *p, 0, 0);
                } else
                    World()->RemovePath_5EAD90(path);
            }
        }
    }
}

// 0x471E30 — order n units at the target object; optionally drop them from
// the group (0x46BE70) and set their AI timer to 2000 ms per speed unit.
MATCH_FUNC(0x471E30)
void C_vt620A64::Order_471E30(int* ids, int n, int targetId, int remove)
{
    C_vt61CE24* t = World()->GetObject_5EA420(targetId);
    if (targetId != -1 && t != 0 && n > 0) {
        int k = n;
        do {
            C_vt61CE24* u = World()->GetObject_5EA420(*ids);
            if (*ids != -1 && u != 0 && ((T52BDA0*)u)->Get_52BDA0() != 0) {
                if (remove == 1)
                    Remove_46BE70(u->field_04);
                u->Stop_48F830();
                u->M_408060(t, t->field_38, t->field_3C, t->field_40);
                if (M_46F770(u->field_04) == 1 && ((TUnitSpeed*)u)->Speed_118() > 1e-07f) {
                    float d = u->Dist_52B460(t);
                    int ms = (int)(d / ((TUnitSpeed*)u)->Speed_118()) * 1000;
                    ((T52BDA0*)u)->Get_52BDA0()->M_416E90(ms + ms);
                }
            }
            ids++;
        } while (--k);
    }
}

// 0x471F60 — saved-formation variant of 0x471E30: per record, path the unit
// to its point (0x4A7720) and give the path (+0x254), then order it at the
// record's target.
MATCH_FUNC(0x471F60)
void C_vt620A64::Order_471F60(TFormSaved* L, int* ids, int n)
{
    TFormRec* r = L->recs_08;
    if (r != 0 && L->count_00 > 0) {
        for (int i = 0; i < L->count_00; i++) {
            C_vt61CE24* u = World()->GetObject_5EA420(r[i].id_00);
            if (r[i].id_00 == -1 || u == 0)
                continue;
            C_vt61CE24* t = World()->GetObject_5EA420(r[i].field_04);
            if (r[i].field_04 == -1 || t == 0)
                continue;
            u->Stop_48F830();
            TWorldPath* path = World()->AddPath_5EACE0();
            if (path != 0) {
                g_66c9b8[0] = u->field_04;
                g_66c9b8[1] = t->field_04;
                TUGMaster* m = (TUGMaster*)u->field_08;
                int res = sub_4A7720(u->CopyE4_407CB0(), &r[i].pos_0c, m->field_34, 0,
                                     t->field_04, g_66c9b8, 2, 0, 0, path,
                                     (int)World()->tbl_60[m->field_6e], 0, field_C8);
                if (res != 1 && res != 2) {
                    World()->RemovePath_5EAD90(path);
                    path = 0;
                } else
                    u->SetPending_48EFC0(path, r[i].field_04, 0, 0);
            }
            Remove_46BE70(u->field_04);
            u->M_408060(t, t->field_38, t->field_3C, t->field_40);
            if (M_46F770(u->field_04) == 1 && ((TUnitSpeed*)u)->Speed_118() > 1e-07f) {
                float d = path != 0 ? (((TUGPath*)path)->M_4A70C0(), ((TUGPath*)path)->dist_18)
                                    : u->Dist_52B460(t);
                int ms = (int)(d / ((TUnitSpeed*)u)->Speed_118()) * 1000;
                ((T52BDA0*)u)->Get_52BDA0()->M_416E90(ms + ms);
            }
        }
    }
}

// 0x472170 — move the units of layout f to their slots (mode 1) or at the
// target (mode 9); slots of type 3 only take the mode-9 target order.
MATCH_FUNC(0x472170)
void C_vt620A64::M_472170(C_cluster_465B10* f, int mode, int targetId, int* ids, int n)
{
    if (f == 0)
        return;
    C_vt61CE24* t = World()->GetObject_5EA420(targetId);
    TFormSlot* s = f->slots_0c;
    if (s == 0)
        return;
    for (int i = 0; i < f->count_04; i++) {
        if (s[i].id_00 == -1)
            continue;
        C_vt61CE24* u = World()->GetObject_5EA420(s[i].id_00);
        if (u == 0)
            continue;
        if (s[i].field_2c == 3) {
            if (mode == 9 && t != 0)
                u->M_408060(t, t->field_38, t->field_3C, t->field_40);
            continue;
        }
        TWorldPath* path = World()->AddPath_5EACE0();
        if (path == 0)
            continue;
        Vector3* p = &s[i].pos_1c;
        TUGMaster* m = (TUGMaster*)u->field_08;
        int res = sub_4A7720(u->CopyE4_407CB0(), p, m->field_34, 0, -1, ids_D8,
                             count_D0, 0, 0, path,
                             (int)World()->tbl_60[m->field_6e], 0, field_C8);
        if (res == 4 || res == 3 || res == 0 || ((TUGPath*)path)->count_0c < 2) {
            World()->RemovePath_5EAD90(path);
            path = 0;
        }
        u->Stop_48F830();
        if (path != 0) {
            if (ids != 0 && n > 0)
                ((TUGPath*)path)->M_4A7270(ids, n);
            u->SetPending_48EFC0(path, target_34C, 0, 0);
        }
        if (mode == 1)
            u->M_408060(0, s[i].pos_1c.x, s[i].pos_1c.z, s[i].pos_1c.y);
        else if (mode == 9 && t != 0)
            u->M_408060(t, t->field_38, t->field_3C, t->field_40);
    }
}

// 0x472380 — hand every unit in range of target over to it (0x46BE70 +
// slot +0xA0). Note: a missing unit does not advance i (original behaviour).
MATCH_FUNC(0x472380)
void C_vt620A64::M_472380(C_vt61CE24* target)
{
    if (target != 0) {
        int i = 0;
        while (i < count_D0) {
            C_vt61CE24* u = World()->GetObject_5EA420(ids_D8[i]);
            if (u != 0) {
                float d = u->Dist_52B460(target);
                if (u->F_474800() >= d) {
                    Remove_46BE70(ids_D8[i]);
                    u->M_408060(target, target->field_38, target->field_3C, target->field_40);
                } else
                    i++;
            }
        }
    }
}

// 0x472470 — grow the unit arrays (+0xD8 ids, +0xDC records, +0x3A0 floats)
// to n entries. WIP: logic and the new[] ctor loop match; the two Reset loops
// differ: orig keeps -1 in edx for +4/+8 in the copy-tail loop and bases the
// record pointer at +0x14 (ours +8, -1 immediates). Tried chained/param/local
// -1, Reset(int) — no fix.
WIP_FUNC(0x472470)
int C_vt620A64::Grow_472470(int n)
{
    if (n > 0 && cap_D4 < n) {
        int* ids = (int*)sub_5F8F60(n * 4);
        if (ids != 0) {
            TUGRec* recs = new TUGRec[n];
            if (recs != 0) {
                float* vals = (float*)sub_5F8F60(n * 4);
                if (vals == 0) {
                    sub_5F90B0(ids);
                    sub_5F90B0(recs);
                    return 0;
                }
                int i;
                if (ids_D8 != 0) {
                    for (i = 0; i < count_D0; i++) {
                        ids[i] = ids_D8[i];
                        recs[i] = recs_DC[i];
                        vals[i] = vals_3A0[i];
                    }
                    for (; i < n; i++) {
                        ids[i] = -1;
                        recs[i].Reset();
                        vals[i] = 3.402823466e+38F;
                    }
                    sub_5F90B0(ids_D8);
                    sub_5F90B0(recs_DC);
                    sub_5F90B0(vals_3A0);
                } else {
                    for (i = 0; i < n; i++) {
                        ids[i] = -1;
                        recs[i].Reset();
                        vals[i] = 3.402823466e+38F;
                    }
                }
                vals_3A0 = vals;
                cap_D4 = n;
                ids_D8 = ids;
                recs_DC = recs;
                return 1;
            }
            sub_5F90B0(ids);
        }
    }
    return 0;
}

// 0x472700 — grow the +0x330 12-byte array to n entries (zeroed).
MATCH_FUNC(0x472700)
int C_vt620A64::Grow_472700(int n)
{
    if (n > 0 && cap_338 < n) {
        Three46* p = (Three46*)sub_5F8F60(n * 12);
        if (p != 0) {
            int i;
            Three46* q = p;
            int k = n;
            while (--k >= 0) {
                q->a = 0;
                q->b = 0;
                q->c = 0;
                q++;
            }
            if (arr_330 != 0) {
                for (i = 0; i < count_334; i++)
                    p[i] = arr_330[i];
                sub_5F90B0(arr_330);
            }
            arr_330 = p;
            cap_338 = n;
            return 1;
        }
    }
    return 0;
}

// 0x4727D0 — free every node of the +0x370 list and clear +0x394.
MATCH_FUNC(0x4727D0)
void C_vt620A64::ClearList_4727D0()
{
    TUGNode* n = list_370.next_1c;
    while (n != &list_370) {
        TUGNode* next = n->next_1c;
        sub_5F90B0(n);
        n = next;
    }
    count_394 = 0;
}

// 0x472820 — reseed the +0x36C timer to rand() % 750 (callers reset it once
// it passes 3000).
MATCH_FUNC(0x472820)
void C_vt620A64::RandTimer_472820()
{
    field_36C = (unsigned int)rand_5FCA45() % 750;
}

class Sd488330 {
public:
    Sd488330* D_488330(int flags);
};
MATCH_FUNC(0x488330)
Sd488330* Sd488330::D_488330(int flags)
{
    ((Td488350*)this)->Other_488350();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x4886C0)
int S4886C0::M_4886C0()
{    char* p = field_a8;
    if (!p)
        return 0;
    int v = *(int*)(p + 0x1c);
    if (v != 1 && v != 2)
        return 0;
    return 1;
}

MATCH_FUNC(0x4886F0)
void C_vt620A64::M_4886F0()
{
    Vat_28(0);
    Vat_4c(0);
}

// Views of the +0xA8 order list (S4A6990 in ui/C_cluster_4A6990.cpp).
struct TUGPathEnt { char pad_00[0xc]; int count_0c; };
struct TUGOrderEnt {
    char pad_00[0x10];
    TWorldPath* path_10;          // +0x10
    int path_id_14;               // +0x14
    int step_18;                  // +0x18
};
class TUGOrder {
public:
    char pad_00[4];
    TUGOrder* next_04;            // +0x04
    char pad_08[0x0c - 0x08];
    int kind_0c;                  // +0x0C
    char pad_10[0x18 - 0x10];
    int field_18;                 // +0x18
    int field_1c;                 // +0x1C
    char pad_20[0x2c - 0x20];
    int field_2c;                 // +0x2C
    ~TUGOrder();                  // 0x4A6980
    void M_4A6990();
    TUGOrderEnt* Cur_4A6A30();
};

// 0x488730 — drop finished orders off the front of the +0xA8 list up to the
// first kind-2 (or last) entry; a kind-2 head is re-armed (+0x18 = 1,
// +0x1C = 2, +0x2C = 10), any other head is reset (0x4A6990).
// WIP: VC6 keeps the constant 2 in eax across the loop (3 uses); the
// original compares the loop with an immediate and loads eax=2 only for the
// tail. Tried while/for/break shapes, inline IsHold(), 2u/2L, switch tail,
// cached kind, permute --climb 6: best 19 lines.
WIP_FUNC(0x488730)
void C_vt620A64::M_488730()
{
    TUGOrder* p = (TUGOrder*)field_A8;
    if (!p || !p->next_04)
        return;
    TUGOrder* n;
    for (; p; p = n) {
        if (p->kind_0c == 2 || !p->next_04)
            break;
        n = p->next_04;
        p->next_04 = 0;
        delete p;
    }
    field_A8 = (TUGA8*)p;
    if (!p)
        return;
    if (p->kind_0c == 2) {
        ((TUGOrder*)field_A8)->field_18 = 1;
        ((TUGOrder*)field_A8)->field_1c = 2;
        ((TUGOrder*)field_A8)->field_2c = 10;
    } else {
        p->M_4A6990();
    }
}

// 0x488800 — the current order's path is finished: its step reached the last
// node (path from +0x10, else looked up by id +0x14 in the world).
MATCH_FUNC(0x488800)
int C_vt620A64::M_488800()
{
    if (!field_A8)
        return 0;
    TUGOrderEnt* e = ((TUGOrder*)field_A8)->Cur_4A6A30();
    if (!e)
        return 0;
    TWorldPath* path = e->path_10;
    if (!path) {
        path = World()->FindPath_5EACB0(e->path_id_14);
        if (!path)
            return 0;
    }
    return e->step_18 >= ((TUGPathEnt*)path)->count_0c - 1;
}
