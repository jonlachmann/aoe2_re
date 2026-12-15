#include "C_vt622368.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "ui/S4ACC84.hpp"
#include "ui/S4ACC60.hpp"
#include "sim/C_vt627094.hpp"
#include "sim/C_cluster_48F830.hpp"
#include "game/C_global_66451C.hpp"

extern float g_61c588;            // 0.5f
extern double g_6224c0;           // +0x4AB2C0 lower gate
extern double g_61c948;           // +0x4AB2C0 second gate
extern double g_6224b8;           // +0x4AB2C0/4AB660 stance gate
extern double g_6224d8;           // +0x4AB660 attribute gate
extern double g_6224c8;           // +0x4AB660 tail gate
extern float g_6224d0;           // +0x4AB660 tab gate
extern void __cdecl sub_4BE980(int fd, char* buf, int n);
extern void* __cdecl sub_5F8FF0(int n, int size);
extern void __cdecl sub_5F90B0(void* p);

// 0x4ACB60 owner node view (shared authoritative header; body in ui/C_cluster_4ACA10.cpp).
#include "ui/S4ACB60.hpp"
// Fake vtable view for the +0x84 score subobject's slot +0xC stream hook.
class S4ACC84VT {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C(int stream);
};

MATCH_FUNC(0x4AA5D0)
void C_vt622368::M_4AA5D0(int a, int b, int c)
{
    (void)a; (void)b; (void)c;
}

// Views for 0x4AACE0's calls: the slot +0xB0 of a list item, the slot +0x20 of
// the two objects returned by the game object's +0x2C/+0x30 slots, and the
// group record returned by the world's 0x5EB0F0.
class T4AACE0Group { public: void M_46BE70(int id); };
class S4AACE0ObjVT {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(int v);      // +0x20
};
class T4AACE0ItemTail {
public:
#define V4A(n) virtual void a##n##_0(); virtual void a##n##_1(); virtual void a##n##_2(); virtual void a##n##_3();
    V4A(0) V4A(1) V4A(2) V4A(3) V4A(4) V4A(5) V4A(6) V4A(7) V4A(8) V4A(9) V4A(10)
    virtual void V_B0();          // +0xB0
    V4A(11) V4A(12) V4A(13) V4A(14) V4A(15) V4A(16) V4A(17) V4A(18) V4A(19) V4A(20)
    V4A(21) V4A(22) V4A(23) V4A(24) V4A(25) V4A(26) V4A(27) V4A(28) V4A(29) V4A(30)
    V4A(31) V4A(32) V4A(33) V4A(34) V4A(35) V4A(36)
#undef V4A
    virtual void a_45();          // +0x24C filler before the next slot
    virtual void V_258();         // +0x258
};

// 0x4AACE0 — status-change slot (+4): adopt the new byte when it differs from
// b_a2, keep the store even on the reject path, then on status 2 and a clear
// b_a3 reset the game object's per-player state and walk the +0x78 list.
MATCH_FUNC(0x4AACE0)
void C_vt622368::M_4AACE0(char a1)
{
    int j;
    char guard;
    if (a1 == b_a2)
        goto done;
    guard = b_a3;
    if (guard && a1 != 2)
        goto done;
    b_a2 = a1;
    if (a1 != 2)
        goto done;
    if (!guard) {
        g_6645c4->Notify_40(6, player_id, 0, 0, 0);
        for (int i = 0; i < 9; i++) {
            if (g_6645c4->Get_422210(i) == player_id) {
                g_6645c4->array_1095[i] = 1;
                if (g_6645c4->Get9AA_4217C0() && i == g_6645c4->M_422440()) {
                    g_6645c4->M_421C70(1);
                    g_6645c4->M_421C90(0);
                    S4AACE0ObjVT* s = (S4AACE0ObjVT*)g_6645c4->slot_011();
                    if (s)
                        s->V20(2);
                    s = (S4AACE0ObjVT*)g_6645c4->slot_012();
                    if (s)
                        s->V20(2);
                }
            }
        }
    }
    if (!g_6645c4->Get9A9_4217B0() && world_8c->time_10 <= 0xea60)
        goto done;
    if (!list_78)
        goto done;
    for (j = 0; j < list_78->count; j++) {
        S622368Item* o = list_78->items[j];
        if (!o)
            continue;
        if (o->linked_78 != -1) {
            T4AACE0Group* grp = world_8c->M_5EB0F0(o->linked_78);
            if (grp)
                grp->M_46BE70(o->id_4);
        }
        ((C_cluster_48F830*)o)->Set_52C120();
        ((T4AACE0ItemTail*)o)->V_B0();
        ((T4AACE0ItemTail*)o)->V_258();
    }
done:
    ;
}


// 0x4ADF40 — reset four trailing short slots to -1.
class S4ADF40 {
public:
    char pad_00[202*2];
    __int16 field_194;            // self[202], word stride
    __int16 field_196;            // self[203]
    __int16 field_198;            // self[204]
    __int16 field_19a;            // self[205]

    int Reset_4ADF40();
};

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

// 0x4BEBD0 — stream read helper (stream, dst, size).
extern void __cdecl sub_4BEBD0(int stream, void* dst, int size);
extern unsigned char g_6536d4;
extern unsigned char g_6536d5;
extern unsigned char g_6536d6;
extern int g_73e29c[];            // 4ADD70 collected-entry table

// 0x4AB240 — increment the dword at +0x10.

// 0x4AE910 — forward 1 through the object at +0x88.
class T5DDB90 {
public:
    char pad_00[0x38];            // size 0x38 (operator new push)
    int Other_5DDB90(int a1);
    void M_5DDAC0(int stream);  // 0x5DDAC0 (stream)
    T5DDB90(void* map, C_vt622368* parent);  // 0x5DD890 (map, parent)
    void D_5DDA80();              // 0x5DDA80
};

class Td4aab20 {
public:
    void Other_4aab20();
};
MATCH_FUNC(0x4AA5E0)
C_vt622368* C_vt622368::D_4AA5E0(int flags)
{
    ((Td4aab20*)this)->Other_4aab20();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
// 0x4AAB20 — player dtor: free the three object lists (+0x78/+0x7C/+0x80),
// the +0x84 subobject, the stance bytes, every +0x74 type record (slot 0
// deleting dtor), the +0x88/+0x90/+0x94/+0x164 owned objects, the name and
// the attribute array, then the two +0xAC/+0xC0 member vectors.
class T622368L_49A240 { public: void D_49A240(); };
class T622368S_5D03A0 { public: void D_5D03A0(); };
class T622368O_5DDA80 { public: void D_5DDA80(); };
class T622368O_45D9B0 { public: void D_45D9B0(); };
class T622368O_436E60 { public: void D_436E60(); };
class T622368M_5DD430 { public: void D_5DD430(); };
class T622368Rec_4AAB20 { public: virtual void Del(int flags); };
class V622368Vec_4AF0A0 {
public:
    char pad_00[0x14];
    ~V622368Vec_4AF0A0();
};
class C_vt622368_4AAB20 {
public:
    virtual void V00();
    char pad_04[0x70 - 0x04];
    int obj_count;                // +0x70
    T622368Rec_4AAB20** objs;     // +0x74
    T622368L_49A240* list_78;     // +0x78
    T622368L_49A240* list_7c;     // +0x7C
    T622368L_49A240* list_80;     // +0x80
    T622368S_5D03A0* field_84;    // +0x84
    T622368O_5DDA80* field_88;    // +0x88
    char pad_8c[4];
    T622368O_45D9B0* field_90;    // +0x90
    T622368O_436E60* field_94;    // +0x94
    char* str_98;                 // +0x98
    char pad_9c[0xa4 - 0x9c];
    int attr_count;               // +0xA4
    float* attrs;                 // +0xA8
    V622368Vec_4AF0A0 member_ac;  // +0xAC
    V622368Vec_4AF0A0 member_c0;  // +0xC0
    char* diplomacy;              // +0xD4
    char pad_d8[0x164 - 0xd8];
    T622368M_5DD430* map_164;     // +0x164
    ~C_vt622368_4AAB20();
};
MATCH_FUNC(0x4AAB20)
C_vt622368_4AAB20::~C_vt622368_4AAB20()
{
    T622368L_49A240* l;
    l = list_78;
    if (l) {
        l->D_49A240();
        sub_5F90B0(l);
    }
    l = list_7c;
    if (l) {
        l->D_49A240();
        sub_5F90B0(l);
    }
    l = list_80;
    if (l) {
        l->D_49A240();
        sub_5F90B0(l);
    }
    T622368S_5D03A0* s = field_84;
    if (s) {
        s->D_5D03A0();
        sub_5F90B0(s);
    }
    sub_5F90B0(diplomacy);
    diplomacy = 0;
    if (obj_count > 0) {
        for (short i = 0; i < obj_count; i++) {
            if (objs[i])
                objs[i]->Del(1);
        }
        sub_5F90B0(objs);
        objs = 0;
        obj_count = 0;
    }
    T622368O_5DDA80* o88 = field_88;
    if (o88) {
        o88->D_5DDA80();
        sub_5F90B0(o88);
    }
    T622368O_45D9B0* o90 = field_90;
    if (o90) {
        o90->D_45D9B0();
        sub_5F90B0(o90);
    }
    T622368O_436E60* o94 = field_94;
    if (o94) {
        o94->D_436E60();
        sub_5F90B0(o94);
    }
    T622368M_5DD430* m = map_164;
    if (m) {
        m->D_5DD430();
        sub_5F90B0(m);
    }
    if (str_98) {
        sub_5F90B0(str_98);
        str_98 = 0;
    }
    if (attr_count > 0) {
        sub_5F90B0(attrs);
        attr_count = 0;
    }
}

MATCH_FUNC(0x4AB240)
void C_vt622368::Inc_4AB240()
{
    ++field_10;
}

MATCH_FUNC(0x4ADF40)
int S4ADF40::Reset_4ADF40()
{
    int result = -1;
    this->field_194 = -1;
    this->field_196 = -1;
    this->field_198 = -1;
    this->field_19a = -1;
    return result;
}
MATCH_FUNC(0x4AE910)
int C_vt622368::M_4AE910()
{
    return field_88->Other_5DDB90(1);
}

// 0x4AE920 — release the owned +0x88 0x38-byte object (its dtor then free) and
// build a fresh one from the +0x8C world's +0x34 map, passing this as parent.
MATCH_FUNC(0x4AE920)
void C_vt622368::M_4AE920()
{
    T5DDB90* old = field_88;
    if (old != 0)
    {
        old->D_5DDA80();
        sub_5F90B0(old);
    }
    field_88 = new T5DDB90(world_8c->map_34, this);
}

MATCH_FUNC(0x4AAFC0)
void C_vt622368::M_4AAFC0(int a, int b, int c, int d, int e)
{
    (void)a; (void)b; (void)c; (void)d; (void)e;
}

MATCH_FUNC(0x4AC9F0)
void C_vt622368::Call_4AC9F0(int v)
{
    ((S4AC9Sub*)field_84)->V3(v);
}

MATCH_FUNC(0x4ACD30)
unsigned char C_vt622368::State_4ACD30()
{
    int v = -1;
    int i;
    unsigned char valid;
    char lost;
    do {
        if (b_a2 == 2)
            break;
        if (!((S4ACC84*)field_84)->M_5D17D0())
            break;
        valid = b154;
        lost = 0;
        if (valid != 0) {
            for (i = 1; i < world_8c->player_count; i++) {
                if (i == player_id || diplomacy[i] == 0) {
                    if (!((S4ACC60*)world_8c->players_4c[i])->M_4ACC80(&v)) {
                        lost = 1;
                        break;
                    }
                }
            }
        }
        if (b154 != 0) {
            if (lost != 0)
                break;
            for (i = 1; i < world_8c->player_count; i++) {
                if (diplomacy[i] == 0) {
                    if (!((S4ACC60*)world_8c->players_4c[i])->Check_4ACC60())
                        goto end;
                }
            }
        } else if (lost != 0)
            break;
        ((C_vt622368_VT*)this)->Del_04(1);
        world_8c->b_2a = 2;
    } while (0);
end:
    return b_a2;
}

// 0x4AC140 — slot +0x12C (new score object) with (a1, 0, 1), then refresh
// the three object lists (0x49A670).
MATCH_FUNC(0x4AC140)
void C_vt622368::M_4AC140(int a1)
{
    ((C_vt622368_VT*)this)->slot_075(a1, 0, 1);
    list_78->M_49A670();
    list_7c->M_49A670();
    list_80->M_49A670();
}

// 0x4AC180 — the three cached totals (recomputed through 0x4AC1B0 when
// stale).
MATCH_FUNC(0x4AC180)
unsigned char C_vt622368::Totals_4AC180(int* a1, int* a2, int* a3)
{
    if (!b20)
        Recalc_4AC1B0();
    *a1 = total_14;
    *a2 = total_18;
    *a3 = total_1c;
    return 1;
}

#include "app/C_vt61CE24.hpp"   // unit class (slot +0x210, +0x38..+0x40)
// 0x4AC1B0 — recompute the totals: +0x14 = sum of the +0x78 units' slot
// +0x210 values, +0x18 = 1000 x the sum of their +0x38/+0x3C/+0x40, +0x1C = 0.
// The attribute sum is computed and dropped, as in the original.
MATCH_FUNC(0x4AC1B0)
int C_vt622368::Recalc_4AC1B0()
{
    int n = 0;
    int attrSum = 0;
    float pos = 0;
    b20 = 1;
    total_1c = 0;
    int i;
    for (i = 0; i < attr_count; i++)
        attrSum += (int)attrs[i];
    for (i = 0; i < list_78->count; i++) {
        C_vt61CE24* u = (C_vt61CE24*)list_78->items[i];
        n += u->PathTime_48E9F0();
        pos += u->field_38;
        pos += u->field_3C;
        pos += u->field_40;
    }
    total_14 = n;
    total_18 = (int)(pos * 1000.0f);
    return n;
}

// 0x4ACB10 — call slot +0x70 on every object of the +0x78 list.
MATCH_FUNC(0x4ACB10)
void C_vt622368::M_4ACB10()
{
    for (int i = 0; i < list_78->count; i++)
        ((S622368ObjVT2*)list_78->items[i])->V70();
}

// 0x4ADF60 — clear the +0x37 flag of each live building-queue entry.
MATCH_FUNC(0x4ADF60)
void C_vt622368::M_4ADF60()
{
    int i = 0;
    int n = 0;
    for (; i < 40; i++)
    {
        if (n >= field_24c)
            return;
        char* e = (char*)field_1a8[i];
        if (e)
        {
            n++;
            e[0x37] = 0;
        }
    }
}

// 0x4AEC90 / 0x4AECC0 — the +0x40 / +0x50 per-resource floats (0..3), else 0.
extern float g_61c584;  // 0.0f
MATCH_FUNC(0x4AEC90)
float C_vt622368::Get40_4AEC90(int i)
{
    if (i == 0 || i == 1 || i == 2 || i == 3)
        return field_40[i];
    return g_61c584;
}

MATCH_FUNC(0x4AECC0)
float C_vt622368::Get50_4AECC0(int i)
{
    if (i == 0 || i == 1 || i == 2 || i == 3)
        return field_50[i];
    return g_61c584;
}

MATCH_FUNC(0x4ADF90)
int __stdcall C_vt622368::M_4ADF90(int a1, int a2, int a3, int a4, int a5,
                                   int* p6, int* p7)
{
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    *p6 = 0;
    *p7 = 0;
    return 0;
}

MATCH_FUNC(0x4AE900)
void C_vt622368::M_4AE900(int a, int b, int c, int d, int e, int f)
{
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f;
}

// 0x4AE9A0/0x4AEA10 — replace the +0x84 score subobject with a fresh 0x28-byte
// C_cluster_5C30C0 (its init 0x5D0370 / ctor 0x5CFFB0). Local placeholder
// constructors give the `new` EH frames; the object is only pointer-stored.
class TNew4AE9A0 {
public:
    char pad_00[0x28];
    TNew4AE9A0(C_vt622368* owner, int a1, int a2, int a3);
};
MATCH_FUNC(0x4AE9A0)
void C_vt622368::M_4AE9A0(int a1, int a2, int a3)
{
#ifndef MATCHED_NATIVE
    field_84 = new TNew4AE9A0(this, a1, a2, a3);
#endif
}

class TNew4AEA10 {
public:
    char pad_00[0x28];
    TNew4AEA10(C_vt622368* owner);
};
MATCH_FUNC(0x4AEA10)
void C_vt622368::M_4AEA10()
{
#ifndef MATCHED_NATIVE
    field_84 = new TNew4AEA10(this);
#endif
}

// 0x4AEA70 — add delta to the +0x2D0 counters for type id: resolve the base
// type (+0x12 unless +0x97 is 2/10), follow a type-0x50 redirect (+0x1C6),
// bump the per-type and (when 0<=class<100 and counted) per-class word, then
// the +0x1018/+0x101A totals for type >= 0x46 outside classes 27/39.
// Indexing the member table directly (no cached local) is what matches.
MATCH_FUNC(0x4AEA70)
void C_vt622368::Count_4AEA70(int id, int delta)
{
    if (id < 0 || id >= 750)
        return;
    if (!objs[id])
        return;
    char k = objs[id]->b97;
    if (k != 2 && k != 10)
        id = objs[id]->s12;
    S622368Obj* o = objs[id];
    if (!o)
        return;
    int counts = 1;
    if (o->type == 0x50) {
        short u = o->s1c6;
        if (u != -1) {
            id = u;
            if (!objs[id])
                return;
        }
        if (o->s1f8 != -1 && o->s1d0 == -1)
            counts = 0;
    }
    field_2d0[id] += delta;
    int cls = objs[id]->s16;
    if (cls < 0 || cls >= 100 || !counts)
        return;
    field_8ac[cls] += delta;
    S622368Obj* o2 = objs[id];
    if (o2->type < 0x46 || cls == 27 || cls == 39)
        return;
    if (o2->s180 == 0x76)
        field_101a += delta;
    else if (o2->s180 != -1)
        field_1018 += delta;
}

// 0x4AEB80 — add delta to the +0x974 counters for type id: resolve the base
// type (+0x12 unless +0x97 is 2/10), follow a type-0x50 redirect (+0x1C6),
// bump the per-type and (when 0<=class<100 and counted) per-class word, then
// the +0x101C/+0x101E totals for type >= 0x46 outside classes 27/39.
// Indexing the member table directly (no cached local) is what matches.
MATCH_FUNC(0x4AEB80)
void C_vt622368::Count_4AEB80(int id, int delta)
{
    if (id < 0 || id >= 750)
        return;
    if (!objs[id])
        return;
    char k = objs[id]->b97;
    if (k != 2 && k != 10)
        id = objs[id]->s12;
    S622368Obj* o = objs[id];
    if (!o)
        return;
    int counts = 1;
    if (o->type == 0x50) {
        short u = o->s1c6;
        if (u != -1) {
            id = u;
            if (!objs[id])
                return;
        }
        if (o->s1f8 != -1 && o->s1d0 == -1)
            counts = 0;
    }
    field_974[id] += delta;
    int cls = objs[id]->s16;
    if (cls < 0 || cls >= 100 || !counts)
        return;
    field_f50[cls] += delta;
    S622368Obj* o2 = objs[id];
    if (o2->type < 0x46 || cls == 27 || cls == 39)
        return;
    if (o2->s180 == 0x76)
        field_101e += delta;
    else if (o2->s180 != -1)
        field_101c += delta;
}

// 0x4AD530 — set the seven +0x194 shorts to -1, zero +0x24C and +0x1A4, and
// clear the +0x1A8 int[40] and +0x250 char[0x7F] arrays. Matched with plain
// loops (VC6 turns them into rep stosd / stosw / stosb); memset on the char
// array schedules `mov ecx, 0x1f` before the `lea edi` and misses.
MATCH_FUNC(0x4AD530)
void C_vt622368::M_4AD530()
{
    field_194[0] = -1;
    field_194[1] = -1;
    field_194[2] = -1;
    field_194[3] = -1;
    field_194[4] = -1;
    field_194[5] = -1;
    field_194[6] = -1;
    field_24c = 0;
    field_1a4 = 0;
    int i;
    for (i = 0; i < 40; i++)
        field_1a8[i] = 0;
    for (i = 0; i < 0x7f; i++)
        field_250[i] = 0;
}

// Queue-side view of a unit (0x4AD5A0/0x4AD680): +0x36 queued flags, +0x37
// group byte, +0x48 state, +0x78 formation key, 0x52C040 "can group".
class T51FF10Snd {
public:
    void Play_51FF10(int mode, int pan, int volume, short civ, short player);
};
struct S622368QRec {
    char pad_00[0x40];
    T51FF10Snd* snd_40;           // +0x40 selection sound
};
struct S622368QOwner {
    char pad_00[0x9c];
    int player_id;                // +0x9C
    char pad_a0;
    unsigned char b_a1;           // +0xA1
    char pad_a2[0x155 - 0xa2];
    unsigned char b155;           // +0x155
};
class S622368QUnit {
public:
    char pad_00[8];
    S622368QRec* rec_8;           // +0x08
    S622368QOwner* owner_c;       // +0x0C
    char pad_10[0x36 - 0x10];
    unsigned char b36;            // +0x36 queued flags
    unsigned char b37;            // +0x37 group
    char pad_38[0x48 - 0x38];
    unsigned char b48;            // +0x48 state
    char pad_49[0x78 - 0x49];
    int f78;                      // +0x78 formation key
    int M_52C040();
};
extern int g_772248;
extern int g_65e578;

// 0x4AD5A0 — queue o (0x4AD680) and, for our own unit, everything idle of
// the same group (when > 10) or formation; o becomes the current entry.
MATCH_FUNC(0x4AD5A0)
int C_vt622368::Queue_4AD5A0(S622368Item* item, int restart)
{
    S622368QUnit* o = (S622368QUnit*)item;
    if (!o)
        return 0;
    if (o->b36 & 1)
        return 1;
    if (!M_4AD680(item, restart))
        return 0;
    if ((C_vt622368*)o->owner_c != this)
        return 1;
    unsigned char grp = o->b37;
    int key = -1;
    if (o->M_52C040())
        key = o->f78;
    if (grp > 10 || key != -1) {
        for (int i = 0; i < list_78->count; i++) {
            S622368QUnit* p = (S622368QUnit*)list_78->items[i];
            if (p == o || (p->b36 & 1) || p->b48 > 2)
                continue;
            if ((grp && p->b37 == grp) || (key != -1 && p->f78 == key)) {
                if (!M_4AD680((S622368Item*)p, 0))
                    break;
            }
        }
    }
    field_1a4 = (int)o;
    return 1;
}

// 0x4AD680 — append o to the building queue (max 40) as the current entry,
// playing its selection sound when restarting; a queued-but-pending (+0x36
// bit 8) unit is only re-armed. Units sharing o's formation key follow it.
MATCH_FUNC(0x4AD680)
int C_vt622368::M_4AD680(S622368Item* item, int restart)
{
    S622368QUnit* o = (S622368QUnit*)item;
    if (o) {
        g_65e578 = -1;
        g_772248 = 0;
        if (o->b36 & 1) {
            if (o->b36 & 8) {
                o->b36 = 1;
                if (restart && o->b48 <= 2 && o->rec_8->snd_40) {
                    S622368QOwner* own = o->owner_c;
                    if ((C_vt622368*)own == this || own->player_id == 0)
                        o->rec_8->snd_40->Play_51FF10(1, 0, 0, own->b155, own->b_a1);
                }
            }
            return 1;
        }
        if (field_24c < 40) {
            field_1a8[field_24c] = (int)o;
            field_1a4 = (int)o;
            field_24c++;
            o->b36 = 1;
            if (restart && o->b48 <= 2 && o->rec_8->snd_40) {
                S622368QOwner* own = o->owner_c;
                if ((C_vt622368*)own == this || own->player_id == 0)
                    o->rec_8->snd_40->Play_51FF10(1, 0, 0, own->b155, own->b_a1);
            }
            if (o->M_52C040()) {
                int key = o->f78;
                if (key != -1) {
                    for (int i = 0; i < list_78->count; i++) {
                        if (field_24c >= 40)
                            break;
                        S622368QUnit* p = (S622368QUnit*)list_78->items[i];
                        if (p && p != o && !(p->b36 & 1) && p->M_52C040() && p->f78 == key) {
                            field_1a8[field_24c] = (int)p;
                            field_24c++;
                            p->b36 = 1;
                        }
                    }
                }
            }
            return 1;
        }
    }
    return 0;
}

// 0x4AD800 — empty the building queue: clear each live entry's +0x36 flag
// and its slot, then the counts.
MATCH_FUNC(0x4AD800)
void C_vt622368::M_4AD800()
{
    if (field_24c <= 0)
        return;
    short j = 0;
    field_1a4 = 0;
    short i = 0;
    for (; j < 40; j++) {
        if (i >= field_24c)
            break;
        int* p = &field_1a8[j];
        if (*p) {
            ((char*)ADDR(*p))[0x36] = 0;
            i++;
            *p = 0;
        }
    }
    field_24c = 0;
}

// 0x4AD860 — locate the +0x1A8 slot that holds `o` among the first field_24c
// non-null slots (scanning at most 40) and re-init it through 0x4AD8B0.
MATCH_FUNC(0x4AD860)
void C_vt622368::M_4AD860(S622368Item* o)
{
    int n = field_24c;
    if (n <= 0)
        return;
    short j = 0;
    short i = 0;
    for (; j < 40; j++) {
        if (i >= n)
            break;
        S622368Item* s = (S622368Item*)ADDR(field_1a8[j]);
        if (s) {
            if (s == o) {
                M_4AD8B0(j);
                return;
            }
            i++;
        }
    }
}

// 0x4ADD70 — collect the +0x1A8 entries matching the optional type filters:
// scan at most 40 slots but stop after field_24c non-null entries, and when an
// entry of kind 2 passes every gate store it in the 0x73E29C table. Return the
// table address and count through the two out params.
// The tier test is a signed 16-bit compare ((short)b95 < a3), the class/
// type filters compare shorts against (short)(unsigned char) args (cmp word
// with movzx dx) and bytes against (char); `found` is a short declared first,
// and the table gets the slot re-read (field_1a8[j]).
// 0x4AD8B0 — drop queue slot i: clear the entry's +0x36 flag, close the gap
// (shift the later slots down), and when it was the +0x1A4 current entry
// make the nearest live slot at or below i current.
extern int g_65e578;
MATCH_FUNC(0x4AD8B0)
void C_vt622368::M_4AD8B0(short i)
{
    int e = field_1a8[i];
    if (e == 0)
        return;
    g_65e578 = 0;
    ((char*)ADDR(field_1a8[i]))[0x36] = 0;
    field_1a8[i] = 0;
    field_24c--;
    short j = i;
    for (; j < field_24c; j++)
        field_1a8[j] = field_1a8[j + 1];
    field_1a8[j] = 0;
    if (field_1a4 == e) {
        field_1a4 = 0;
        for (short k = i; k >= 0; k--) {
            if (field_1a8[k]) {
                field_1a4 = field_1a8[k];
                return;
            }
        }
    }
}

// 0x4AD970 — assign a control group: id -1 picks the first free group number
// (11..126, else rebuild the used-map from the object list and take 1..126),
// a given id first clears it from every object; then stamp every queued own
// entry (not +0x36 bit 8) with it (id -1 leaves groups 1..9 alone).
class C_vt622368_4AD970 : public C_vt622368 {
public:
    int Select_4AD970(int id);
};
MATCH_FUNC(0x4AD970)
int C_vt622368_4AD970::Select_4AD970(int id)
{
    unsigned char grp = 0;
    if (field_24c == 0)
        return 0;
    if (id == -1) {
        int i;
        for (i = 11; i < 0x7f; i++) {
            if (!field_250[i]) {
                grp = (unsigned char)i;
                field_250[i] = 1;
                break;
            }
        }
        if (i == 0x7f) {
            for (i = 1; i < 0x7f; i++)
                field_250[i] = 0;
            for (int k = 0; k < list_78->count; k++) {
                grp = ((S622368QUnit*)list_78->items[k])->b37;
                if (grp && !field_250[grp])
                    field_250[grp] = 1;
            }
            for (i = 1; i < 0x7f; i++) {
                if (!field_250[i]) {
                    grp = (unsigned char)i;
                    field_250[i] = 1;
                    break;
                }
            }
            if (i == 0x7f)
                return 0;
        }
    } else {
        grp = (unsigned char)id;
        for (int k = 0; k < list_78->count; k++) {
            S622368QUnit* u = (S622368QUnit*)list_78->items[k];
            if (u->b37 == (unsigned char)id)
                u->b37 = 0;
        }
    }
    int j = 0;
    int n = 0;
    for (; j < 40; j++) {
        if (n >= field_24c)
            break;
        S622368QUnit* p = (S622368QUnit*)ADDR(field_1a8[j]);
        if (p && (C_vt622368*)p->owner_c == this && !(p->b36 & 8)) {
            n++;
            if (id != -1 || !p->b37 || p->b37 > 9)
                p->b37 = grp;
        }
    }
    return 1;
}

// 0x4ADB70/0x4ADBC0/0x4ADC10/0x4ADC60 — is there a queued entry whose type
// record has id +0x10 / +0x16 / class byte +0x97, or that is `o` itself?
MATCH_FUNC(0x4ADB70)
int C_vt622368::HasId_4ADB70(short id)
{
    short j = 0, n = 0;
    for (; j < 40; j++) {
        if (n >= field_24c)
            break;
        S622368Ent* s = (S622368Ent*)ADDR(field_1a8[j]);
        if (s) {
            n++;
            if (s->rec_8->id_10 == id)
                return 1;
        }
    }
    return 0;
}

MATCH_FUNC(0x4ADBC0)
int C_vt622368::HasId16_4ADBC0(short id)
{
    short j = 0, n = 0;
    for (; j < 40; j++) {
        if (n >= field_24c)
            break;
        S622368Ent* s = (S622368Ent*)ADDR(field_1a8[j]);
        if (s) {
            n++;
            if (s->rec_8->f16 == id)
                return 1;
        }
    }
    return 0;
}

MATCH_FUNC(0x4ADC10)
int C_vt622368::HasClass_4ADC10(unsigned char c)
{
    short j = 0, n = 0;
    for (; j < 40; j++) {
        if (n >= field_24c)
            break;
        S622368Ent* s = (S622368Ent*)ADDR(field_1a8[j]);
        if (s) {
            if (s->rec_8->b97 == c)
                return 1;
            n++;
        }
    }
    return 0;
}

MATCH_FUNC(0x4ADC60)
int C_vt622368::Has_4ADC60(S622368Item* o)
{
    short j = 0, n = 0;
    for (; j < 40; j++) {
        if (n >= field_24c)
            break;
        S622368Item* s = (S622368Item*)ADDR(field_1a8[j]);
        if (s) {
            if (s == o)
                return 1;
            n++;
        }
    }
    return 0;
}

// 0x4ADCB0 — the class byte (+0x97) shared by every queued entry, else 0.
MATCH_FUNC(0x4ADCB0)
unsigned char C_vt622368::CommonClass_4ADCB0()
{
    unsigned char v = 0;
    short j = 0, n = 0;
    for (; j < 40; j++) {
        if (n >= field_24c)
            break;
        S622368Ent* s = (S622368Ent*)ADDR(field_1a8[j]);
        if (s) {
            if (n != 0 && s->rec_8->b97 != v)
                return 0;
            v = s->rec_8->b97;
            n++;
        }
    }
    return v;
}

// 0x4ADD10 — the smallest +0x95 byte among the queued entries (0 if none).
MATCH_FUNC(0x4ADD10)
unsigned char C_vt622368::MinB95_4ADD10()
{
    unsigned char m = 0xff;
    short j = 0, n = 0;
    for (; j < 40; j++) {
        if (n >= field_24c)
            break;
        S622368Ent* s = (S622368Ent*)ADDR(field_1a8[j]);
        if (s) {
            if (s->rec_8->b95 < m)
                m = s->rec_8->b95;
            n++;
        }
    }
    return (m == 0xff) ? (unsigned char)0 : m;
}

// 0x4ADAD0 — queue every +0x78 object whose +0x37 group byte is c: the
// first one restarts the queue (unless the current entry is ours with the
// same +0x95 rank) through 0x4AD680(o, 1), the rest append (0x4AD680(o, 0)).
// 1 when something was queued.
MATCH_FUNC(0x4ADAD0)
int C_vt622368::QueueGroup_4ADAD0(char c)
{
    int first = 1;
    for (int i = 0; i < list_78->count; i++) {
        S622368Ent* o = (S622368Ent*)list_78->items[i];
        if (((char*)o)[0x37] != c)
            continue;
        if (first) {
            S622368Ent* cur = (S622368Ent*)field_1a4;
            if (cur) {
                if ((C_vt622368*)cur->owner_c != this || MinB95_4ADD10() != o->rec_8->b95)
                    M_4AD800();
            }
            if (!M_4AD680((S622368Item*)o, 1))
                break;
            first = 0;
        } else if (!M_4AD680((S622368Item*)o, 0))
            return 1;
    }
    if (!first)
        return 1;
    return 0;
}

// 0x4AECF0 — set the +0x60 percentage (0..100, stored * 0.01) of resource
// i (0..3).
MATCH_FUNC(0x4AECF0)
void C_vt622368::SetPct_4AECF0(int i, int v)
{
    if (i == 0 || i == 1 || i == 2 || i == 3) {
        if (v < 0)
            v = 0;
        else if (v > 100)
            v = 100;
        field_60[i] = v * 0.01f;
    }
}

// 0x4AED80 — start a view scroll from the current point (+0x168/+0x16C) to
// (x, y) clamped to the map: start, end, delta, distance, elapsed = 0.
extern "C" double __cdecl sqrt(double v);
#pragma intrinsic(sqrt)
MATCH_FUNC(0x4AED80)
void C_vt622368::ScrollTo_4AED80(float x, float y)
{
    field_184 = field_168;
    field_188 = field_16c;
    field_17c = x;
    if (x < 0.0f)
        field_17c = 0;
    if ((float)world_8c->map_34->w_08 <= field_17c)
        field_17c = (float)world_8c->map_34->w_08 - 1.0f;
    field_180 = y;
    if (y < 0.0f)
        field_180 = 0;
    if ((float)world_8c->map_34->h_0c <= field_180)
        field_180 = (float)world_8c->map_34->h_0c - 1.0f;
    field_190 = 0;
    float dx = field_174 = field_17c - field_168;
    float dy = field_178 = field_180 - field_16c;
    field_18c = (float)sqrt(dx * dx + dy * dy);
}

MATCH_FUNC(0x4ADD70)
bool C_vt622368::M_4ADD70(int* outArr, short* outCount, short a3, short a4,
                          short a5, short a6, char a7, char a8)
{
    short found = 0;
    *outArr = 0;
    *outCount = 0;
    if (field_24c == 0)
        return false;
    if (a3 == -1)
        a3 = 3;
    short cls = a6;
    if (cls == 2)
        cls = 10;
    int seen = 0;
    for (int j = 0; j < 40; j++) {
        if (seen >= field_24c)
            break;
        S622368Item* s = (S622368Item*)ADDR(field_1a8[j]);
        if (s) {
            do {
                if (s->b48 != 2)
                    break;
                if (s->owner_c != (S622368Owner*)this && !a7)
                    break;
                S622368Obj* r = s->type_8;
                if ((short)r->b95 < a3 && player_id != 0)
                    break;
                if (a4 != -1 && r->s16 != (short)(unsigned char)a4)
                    break;
                if (a5 != -1 && r->s10 != (short)(unsigned char)a5)
                    break;
                if (a6 != -1 && r->b97 != (char)a6)
                    break;
                if (cls != -1 && r->b97 != (char)cls)
                    break;
                if (r->type < 0x28)
                    break;
                if (a8 != 0 && r->s16 == 0x3a)
                    break;
                if (a8 == 2 && ((C_vt627094*)s)->HasGroup_52C040())
                    break;
                g_73e29c[found] = field_1a8[j];
                found++;
            } while (0);
            seen++;
        }
    }
    if (found == 0)
        return false;
    *outArr = (int)(g_73e29c);
    *outCount = found;
    return true;
}
extern S622368View* g_66db7c;
extern C_vt62C1E0* g_6645c4;

// 0x4AAE60 — flag the +0xA3 guard, reset through the +4 vtable slot, and when
// the guard was previously clear notify game message 5 with the player and arg.
MATCH_FUNC(0x4AAE60)
void C_vt622368::M_4AAE60(int a1)
{
    char old = b_a3;
    b_a3 = 1;
    ((C_vt622368_VT*)this)->Del_04(2);
    if (old == 0)
        g_6645c4->Notify_40(5, player_id, a1, 0, 0);
}

MATCH_FUNC(0x4AAEA0)
int C_vt622368::IsEnemy_4AAEA0(int p)
{
    if (p != player_id && p > 0 && p < world_8c->player_count && diplomacy[p] == 3)
        return 1;
    return 0;
}

MATCH_FUNC(0x4AAEE0)
int C_vt622368::IsSelf_4AAEE0(int p)
{
    if (p == player_id)
        return 1;
    if (p > 0 && p < world_8c->player_count && diplomacy[p] == 0)
        return 1;
    return 0;
}

MATCH_FUNC(0x4AAF30)
int C_vt622368::IsAlly_4AAF30(int p)
{
    if (p != player_id && p > 0 && p < world_8c->player_count && diplomacy[p] == 1)
        return 1;
    return 0;
}

MATCH_FUNC(0x4AAF70)
int C_vt622368::AllAllied_4AAF70()
{
    for (int i = 1; i < world_8c->player_count; i++) {
        if (i != player_id && !((C_vt622368_VT*)this)->IsAlly_20(i))
            return 0;
    }
    return 1;
}

MATCH_FUNC(0x4AAFD0)
int C_vt622368::Forward_4AAFD0(int a1, int a2, int a3, int a4, int a5, int a6,
                               int a7, int a8, int a9, int a10, int a11, int a12)
{
    return world_8c->sub_68->M_43DA20(a1, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12);
}

MATCH_FUNC(0x4AB020)
void C_vt622368::Forward_4AB020(int a1, int a2, int a3, int a4, int a5, int a6,
                                int a7, int a8, int a9, int a10, int a11, int a12)
{
    S622368Obj2* o = world_8c->Get_5EA420(a2);
    if (o && o->Act_52BDA0() && o->owner_c->player_id == player_id)
        o->Act_52BDA0()->V10(a1, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12);
}

// 0x4AB0B0 — rewrite the first argument into its stack home and relay
// (1, &a1, a2, a3, a4) to the world sub-object's 0x43D500.
MATCH_FUNC(0x4AB0B0)
void C_vt622368::M_4AB0B0(int a1, int a2, int a3, int a4)
{
    int t = a1;
    ((S622368WorldSub*)world_8c->sub_68)->M_43D500(&t, 1, a2, a3, a4);
}

// 0x4AB0E0 — relay (player, a1, a2, a3) to the world sub-object's 0x43DC80.
MATCH_FUNC(0x4AB0E0)
void C_vt622368::M_4AB0E0(int a1, int a2, int a3)
{
    ((S622368WorldSub*)world_8c->sub_68)->M_43DC80(player_id, a1, a2, a3);
}

// 0x4AB110 — resolve an id through the world's Get_5EA420 and, for each of `n`
// three-byte triples starting at `p`, convert the three unsigned bytes to floats
// (rightmost byte first) and pass them to the object's +0x1EC slot.
MATCH_FUNC(0x4AB110)
void C_vt622368::M_4AB110(int id, unsigned char* p, int n)
{
    S5EA420ObjVT* o = (S5EA420ObjVT*)world_8c->Get_5EA420(id);
    if (!o || n <= 0)
        return;
    unsigned char* q = p + 1;
    for (; n != 0; n--) {
        o->V1EC((float)q[-1], (float)q[0], (float)q[1]);
        q += 3;
    }
}

MATCH_FUNC(0x4AB180)
int C_vt622368::M_4AB180(int id)
{
    if (!objs[id])
        return 0;
    int t = objs[id]->s14;
    S622368Obj* o = objs[t];
    if (o->type == 0x50) {
        short u = o->s1f8;
        if (u != -1) {
            t = u;
            if (!objs[t])
                return 0;
            t = objs[t]->s14;
        }
    }
    S622368Obj* o3 = objs[t];
    if (!o3)
        return 0;
    if (t == 0x26d && field_2d0[109] == 0)
        return 1;
    return o3->b5a;
}

MATCH_FUNC(0x4AB200)
int C_vt622368::M_4AB200(int v)
{
    if (field_c != -1 && v > field_c)
        return 1;
    if (field_8 == -1)
        return 1;
    return field_10 < field_8;
}

// 0x4AB250 — gate on the type record for the signed-short `a4`, query it through
// its +0x1C slot with (this,a1,a2,a3), then dispatch the returned object by the
// unsigned byte `a5` (>7 → +0x70, >2 → +0x74, else +0xC0(a6)) and return it.
// The result must be a `p = 0` initialiser returned once: the original prezeroes
// eax after saving esi (this in edx, receiver in ecx) and has no tail zeroing.
MATCH_FUNC(0x4AB250)
S622368ObjVT2* C_vt622368::M_4AB250(int a1, int a2, int a3, short a4,
                                    unsigned char a5, int a6)
{
    S622368ObjVT2* p = 0;
    if (objs[a4]) {
        p = (S622368ObjVT2*)((S622368ObjVT*)objs[a4])->V1C(this, a1, a2, a3);
        if (a5 >= 7)
            p->V70();
        else if (a5 > 2)
            p->V74();
        else
            p->VC0(a6);
    }
    return p;
}

// Local thiscall view for the +0x84 score subobject's 0x5D03A0 clear.
class S5D03A0 {
public:
    void D_5D03A0();
};

// 0x4AB2C0 — stream-load the full player record behind the a3 gates: the
// +0x98 name (two-byte count then a count-byte buffer allocated with
// 0x5F8FF0), the +0x168/+0x16C move floats and +0x170/+0x172 view shorts,
// the 1..8 ally scan flag, the +0x154 valid byte, the +0xA8 attributes,
// then the +0xD4 diplomacy bytes and +0xD8 stance classes, finally the
// +0x84 score subobject rebuild. Strict x87 comparisons: the body runs when
// a3 is greater than 0x6224C0 / 0x6224B8 and when it is not greater than
// 0x61C948.
// WIP: only layout left: frame sub 8 vs 0x10 (count/c/n/flag/i homes), zero-reg
// phase (ours xor ebx before first read then test ax/ptr vs original cmp ax,bx /
// cmp eax,ebx), flag kept in a register vs [esp+0x18], and field_150 zero via
// edi vs ebx. Tried: literal zeros, int zero local, flags[1] array, flag
// declaration orders, pl cached to ebx.
// W6-3: the diplomacy loop counter is a short (movsx ecx,di / cmp di,[n]);
// with it and a scalar flag 103 diff lines (was 112). The original keeps 0 in
// ebx (cmp ax,bx / cmp eax,ebx everywhere) so flag and the counter spill;
// ours never registers the zero, which also shrinks the frame (4 vs 0x10).
WIP_FUNC(0x4AB2C0)
#ifndef MATCHED_NATIVE
void C_vt622368::M_4AB2C0(int fd, int* players, float a3)
{
    if (a3 > g_6224c0)
        return;
    int i;
    short count;
    char c;
    int flag = 0;
    sub_4BE980(fd, (char*)&count, 2);
    if (count > 0) {
        char* buf = (char*)sub_5F8FF0(count, 1);
        sub_4BE980(fd, buf, count);
        if ((int)str_98 == 0)
            str_98 = buf;
        else
            sub_5F90B0(buf);
    }
    sub_4BE980(fd, (char*)&field_168, 4);
    sub_4BE980(fd, (char*)&field_16c, 4);
    sub_4BE980(fd, (char*)&view_170, 2);
    sub_4BE980(fd, (char*)&view_172, 2);
    if (g_6645c4->field_1D8 != 7) {
        i = 1;
        while (i < 9) {
            if (g_6645c4->Get_422210(i) == player_id) {
                if (g_664520->M_42D580(i) == 2)
                    goto found;
                if (g_664520->M_42D580(i) == 4)
                    goto found;
            }
            i++;
        }
        goto after;
    found:
        if (g_6645c4->GetIndexed9C0_421A00(i - 1) > 1)
            flag = 1;
    after:;
    }
    if (a3 > g_61c948) {
        sub_4BE980(fd, &c, 1);
        if (flag == 0)
            b154 = c;
    }
    ally_all_150 = 0;
    if (attr_count > 0)
        sub_4BE980(fd, (char*)attrs, 0x74);
    short n;
    sub_4BE980(fd, (char*)&n, 2);
    int* pl = players;
    if (n > 0) {
        for (short k = 0; k < n; k++) {
            int v;
            sub_4BE980(fd, (char*)&v, 1);
            if (v != 0)
                continue;
            int id = pl[k];
            if (id >= world_8c->player_count)
                continue;
            if (id < 0)
                continue;
            diplomacy[id] = (char)v;
            if (id == 0) {
                stance_d8[id] = id;
                continue;
            }
            if (k == player_id) {
                stance_d8[id] = 1;
                continue;
            }
            if (v == 0)
                stance_d8[id] = 2;
            else if (v == 1)
                stance_d8[id] = 3;
            else
                stance_d8[id] = 4;
        }
    }
    if (a3 > g_6224b8)
        sub_4BE980(fd, (char*)stance_d8, 0x24);
    if (field_84) {
        ((S5D03A0*)field_84)->D_5D03A0();
        sub_5F90B0(field_84);
    }
    ((C_vt622368_VT*)this)->slot_075(fd, (int)pl, 0);
}
#endif

// 0x4AB560 — stream-load the player state block: the +0x98 name with a
// two-byte length prefix, the +0x168/+0x16C move floats, the +0x170/+0x172
// view shorts, the +0x154 valid byte, the world's +0x48 player count, the
// +0xD4 diplomacy bytes and the +0xD8 stance block, then the +0x158 owner id
// and the +0x84 score subobject's +0xC stream hook.
MATCH_FUNC(0x4AB560)
void C_vt622368::M_4AB560(int stream)
{
    short n = (short)(strlen(str_98) + 1);
    sub_4BEBD0(stream, &n, 2);
    sub_4BEBD0(stream, str_98, n);
    sub_4BEBD0(stream, &field_168, 4);
    sub_4BEBD0(stream, &field_16c, 4);
    sub_4BEBD0(stream, &view_170, 2);
    sub_4BEBD0(stream, &view_172, 2);
    sub_4BEBD0(stream, &b154, 1);
    sub_4BEBD0(stream, (char*)world_8c + 0x48, 2);
    sub_4BEBD0(stream, diplomacy, world_8c->player_count);
    sub_4BEBD0(stream, &stance_d8, 0x24);
    int v = ((S4ACB60*)this)->Get_4ACB60();
    sub_4BEBD0(stream, &v, 4);
    ((S4ACC84VT*)field_84)->V0C(stream);
}

// 0x4AB660 — gated stream-load sibling of M_4AB2C0: the +0x98 name count and
// buffer, the +0x168/+0x16C move floats and +0x170/+0x172 view shorts, the 1..8
// ally scan flag, the valid byte (only while a3 > 0x61C948), the +0xA4 attr
// count and the 0x74 attribute block (only while a3 <= 0x6224D8), the per-item
// byte and nth diplomacy/stance scan (players as shorts), the 0x24 stance block
// read+copy while a3 >= 0x6224B8, the 4-byte tab target while a3 >= 0x6224D0,
// the +0x84 score subobject rebuild, then the own +0x12C slot call with a3 == 1
// when a3 >= 0x6224C8 and 0 otherwise.
// WIP: layout/register only. Frame sub 0x30 vs ours 0x2c: original homes are
// c char +3, n short +4, count short +6, flag int +8, st[9] ints +0xC..0x30;
// ours packs count +2, flag +4, st +8 and reuses the dead arg1 home for c.
// Original keeps flag in ebx with a spill at [esp+0x18] (xor ebx,ebx /
// mov [esp+0x18],ebx / reload ebx each item); ours stores zero straight to
// [esp+0x14] with no ebx. Original loads g_6645c4 then field_1D8 into eax
// before cmp eax,7; ours folds field_1D8 to cmp dword [ecx+0x1d8],7. Tried
// permute.py --climb 6 --pop 60 (plateau 126, no change).
WIP_FUNC(0x4AB660)
void C_vt622368::M_4AB660(int fd, short* players, float a3)
{
    short count;
    sub_4BE980(fd, (char*)&count, 2);
    if (count > 0) {
        char* buf = (char*)sub_5F8FF0(count, 1);
        sub_4BE980(fd, buf, count);
#ifndef MATCHED_NATIVE
        if ((int)str_98 == 0)
            str_98 = buf;
        else
            sub_5F90B0(buf);
#else
        sub_5F90B0(buf);
#endif
    }
    sub_4BE980(fd, (char*)&field_168, 4);
    sub_4BE980(fd, (char*)&field_16c, 4);
    sub_4BE980(fd, (char*)&view_170, 2);
    sub_4BE980(fd, (char*)&view_172, 2);
    int flag = 0;
    if (g_6645c4->field_1D8 != 7) {
        int i = 1;
        while (i < 9) {
            if (g_6645c4->Get_422210(i) == player_id) {
                if (g_664520->M_42D580(i) == 2)
                    goto found;
                if (g_664520->M_42D580(i) == 4)
                    goto found;
            }
            i++;
        }
        goto after;
    found:
        if (g_6645c4->GetIndexed9C0_421A00(i - 1) > 1)
            flag = 1;
    after:;
    }
    if (a3 > g_61c948) {
        char c;
        sub_4BE980(fd, &c, 1);
        if (flag == 0)
            b154 = c;
    }
    if (a3 <= g_6224d8) {
        if (attr_count > 0)
            sub_4BE980(fd, (char*)attrs, 0x74);
    }
    short n;
    sub_4BE980(fd, (char*)&n, 2);
    if (n > 0) {
        for (short i = 0; i < n; i++) {
            char v;
            sub_4BE980(fd, &v, 1);
            if (flag != 0)
                continue;
            short id = i;
            if (players != 0)
                id = players[i];
            if (id >= world_8c->player_count)
                continue;
            if (id < 0)
                continue;
            diplomacy[id] = v;
            if (id == 0) {
                stance_d8[id] = 0;
                continue;
            }
            if (id == player_id) {
                stance_d8[id] = 1;
                continue;
            }
            if (v == 0)
                stance_d8[id] = 2;
            else if (v == 1)
                stance_d8[id] = 3;
            else
                stance_d8[id] = 4;
        }
    }
    if (a3 >= g_6224b8) {
        int st[9];
        sub_4BE980(fd, (char*)st, 0x24);
        if (flag == 0 && n > 0) {
            for (short k = 0; k < n; k++) {
                short id = k;
                if (players != 0 && players[k] != -1)
                    id = players[k];
                stance_d8[id] = st[k];
            }
        }
    }
    if (a3 >= g_6224d0) {
        int v;
        sub_4BE980(fd, (char*)&v, 4);
        if (player_id != 0)
            SetTab_4ACB40((unsigned char)v);
    }
    if (field_84) {
        ((S5D03A0*)field_84)->D_5D03A0();
        sub_5F90B0(field_84);
    }
#ifndef MATCHED_NATIVE
    if (a3 >= g_6224c8)
        ((C_vt622368_VT*)this)->slot_075(fd, (int)players, 1);
    else
        ((C_vt622368_VT*)this)->slot_075(fd, (int)players, 0);
#endif
}

// 0x4AB9A0 — load the player's objects: the type-record table (count,
// pointers, then each present record through 0x4ABBD0), the +0x88 / +0x164
// helpers, then the three object lists (+0x78/+0x7C/+0x80, sized by gaia or
// not) and their contents.
class T4AB9A0Obj_5DD960 { public: T4AB9A0Obj_5DD960(int fd, void* w); char pad_00[0x38]; };
class T4AB9A0Obj_5DD310 { public: T4AB9A0Obj_5DD310(int fd, void* p); char pad_00[0x14]; };
class T4AB9A0List_49A160 {
public:
    T4AB9A0List_49A160(int size, int grow);
    void Load_49A1A0(int fd, void* w);
    char pad_00[0x18];
};
struct T4AB9A0World {
    char pad_00[0x3c];
    int f_3c;                     // +0x3C
    char pad_40[4];
    int f_44;                     // +0x44
};
class C_vt622368_4AB9A0 : public C_vt622368 {
public:
    void LoadObjs_4AB9A0(int fd);
    void LoadRec_4ABBD0(int fd, short i, unsigned char kind, int a, int b);
};
MATCH_FUNC(0x4AB9A0)
void C_vt622368_4AB9A0::LoadObjs_4AB9A0(int fd)
{
    int kind;
    sub_4BE980(fd, (char*)&obj_count, 4);
    if (obj_count > 0) {
        objs = (S622368Obj**)sub_5F8FF0(obj_count, 4);
        sub_4BE980(fd, (char*)objs, obj_count * 4);
        for (short i = 0; i < obj_count; i++) {
            if (objs[i]) {
                sub_4BE980(fd, (char*)&kind, 1);
                LoadRec_4ABBD0(fd, i, kind, ((T4AB9A0World*)world_8c)->f_44,
                               ((T4AB9A0World*)world_8c)->f_3c);
            }
        }
    } else {
        objs = 0;
    }
    field_88 = (T5DDB90*)new T4AB9A0Obj_5DD960(fd, world_8c);
    map_164 = (S622368Map*)new T4AB9A0Obj_5DD310(fd, this);
    list_78 = (S622368List*)new T4AB9A0List_49A160(0x800, 0x200);
    if (!player_id)
        list_7c = (S622368List*)new T4AB9A0List_49A160(0x4000, 0x2000);
    else
        list_7c = (S622368List*)new T4AB9A0List_49A160(0x40, 0x80);
    list_80 = (S622368List*)new T4AB9A0List_49A160(0x200, 0x200);
    ((T4AB9A0List_49A160*)list_78)->Load_49A1A0(fd, world_8c);
    ((T4AB9A0List_49A160*)list_7c)->Load_49A1A0(fd, world_8c);
    ((T4AB9A0List_49A160*)list_80)->Load_49A1A0(fd, world_8c);
}

// 0x4ABBD0 — load type record i of the given kind (10 basic, 20 animated,
// 25 doppelganger, 30 moving, 40 action, 50 combat, 60 missile); from save
// version 10.8 the ctor also gets the civ's graphics set (world +0x54[civ]
// ->+0x1C). Unknown kinds leave the slot untouched.
// Each case ends in `break` to one shared slot store: VC6 then keeps the
// original's second copy of the null/store exit (after the kind-20 case)
// that the kind-60/50 cases jump to; `return` per case duplicates every tail.
class N_477E60 { public: N_477E60(int fd, int set, int a, int b, int f); char pad_00[0xc4]; };
class N_474930 { public: N_474930(int fd, int set, int a, int b, int f); char pad_00[0xc8]; };
class N_477420 { public: N_477420(int fd, int set, int a, int b, int f); char pad_00[0xf8]; };
class N_476CA0 { public: N_476CA0(int fd, int set, int a, int b, int f); char pad_00[0x178]; };
class N_473DC0 { public: N_473DC0(int fd, int set, int a, int b, int f); char pad_00[0x11c]; };
class N_474E80 { public: N_474E80(int fd, int set, int a, int b, int f); char pad_00[0x16c]; };
class N_476860 { public: N_476860(int fd, int set, int a, int b, int f); char pad_00[0xc8]; };
class N_477DF0 { public: N_477DF0(int fd, int a, int b, int f); char pad_00[0xc4]; };
class N_474840 { public: N_474840(int fd, int a, int b, int f); char pad_00[0xc8]; };
class N_4772F0 { public: N_4772F0(int fd, int a, int b, int f); char pad_00[0xf8]; };
class N_476BB0 { public: N_476BB0(int fd, int a, int b, int f); char pad_00[0x178]; };
class N_473CD0 { public: N_473CD0(int fd, int a, int b, int f); char pad_00[0x11c]; };
class N_474D90 { public: N_474D90(int fd, int a, int b, int f); char pad_00[0x16c]; };
class N_476770 { public: N_476770(int fd, int a, int b, int f); char pad_00[0xc8]; };
extern float g_6611fc;            // save-file version
struct T4ABBD0Civ { char pad_00[0x1c]; int set_1c; };
struct T4ABBD0World { char pad_00[0x54]; T4ABBD0Civ** civs_54; };
MATCH_FUNC(0x4ABBD0)
void C_vt622368_4AB9A0::LoadRec_4ABBD0(int fd, short i, unsigned char kind, int a, int b)
{
    if (g_6611fc >= 10.8f) {
        switch (kind) {
        case 10:
            objs[i] = (S622368Obj*)new N_477E60(fd, ((T4ABBD0World*)world_8c)->civs_54[b155]->set_1c, a, b, 1);
            break;
        case 20:
            objs[i] = (S622368Obj*)new N_474930(fd, ((T4ABBD0World*)world_8c)->civs_54[b155]->set_1c, a, b, 1);
            break;
        case 30:
            objs[i] = (S622368Obj*)new N_477420(fd, ((T4ABBD0World*)world_8c)->civs_54[b155]->set_1c, a, b, 1);
            break;
        case 60:
            objs[i] = (S622368Obj*)new N_476CA0(fd, ((T4ABBD0World*)world_8c)->civs_54[b155]->set_1c, a, b, 1);
            break;
        case 40:
            objs[i] = (S622368Obj*)new N_473DC0(fd, ((T4ABBD0World*)world_8c)->civs_54[b155]->set_1c, a, b, 1);
            break;
        case 50:
            objs[i] = (S622368Obj*)new N_474E80(fd, ((T4ABBD0World*)world_8c)->civs_54[b155]->set_1c, a, b, 1);
            break;
        case 25:
            objs[i] = (S622368Obj*)new N_476860(fd, ((T4ABBD0World*)world_8c)->civs_54[b155]->set_1c, a, b, 1);
            break;
        }
    } else {
        switch (kind) {
        case 10:
            objs[i] = (S622368Obj*)new N_477DF0(fd, a, b, 1);
            break;
        case 20:
            objs[i] = (S622368Obj*)new N_474840(fd, a, b, 1);
            break;
        case 30:
            objs[i] = (S622368Obj*)new N_4772F0(fd, a, b, 1);
            break;
        case 60:
            objs[i] = (S622368Obj*)new N_476BB0(fd, a, b, 1);
            break;
        case 40:
            objs[i] = (S622368Obj*)new N_473CD0(fd, a, b, 1);
            break;
        case 50:
            objs[i] = (S622368Obj*)new N_474D90(fd, a, b, 1);
            break;
        case 25:
            objs[i] = (S622368Obj*)new N_476770(fd, a, b, 1);
            break;
        }
    }
}

// 0x4AC250 — clamp and scale one attribute through the +0xA8 array.
MATCH_FUNC(0x4AC250)
void C_vt622368::SetAttr_4AC250(short i, float v)
{
    if (i < 0 || i >= attr_count)
        return;
    attrs[i] = v;
    if (!field_4)
        return;
    if (i == 0 || i == 1 || i == 2 || i == 3) {
        if (v > 0.0f && field_60[i] > 0.0f)
            field_50[i] = v * field_60[i];
        if (field_50[i] > attrs[i]) {
            if (attrs[i] < 0.0f)
                field_50[i] = 0;
            else
                field_50[i] = attrs[i];
        }
    }
}

MATCH_FUNC(0x4AC310)
void C_vt622368::AddAttr_4AC310(short i, float v, int unused)
{
    if (i < 0 || i >= attr_count)
        return;
    attrs[i] += v;
    if (!field_4)
        return;
    if (i == 0 || i == 1 || i == 2 || i == 3) {
        if (v > 0.0f && field_60[i] > 0.0f)
            field_50[i] += v * field_60[i];
        if (field_50[i] > attrs[i]) {
            if (attrs[i] < 0.0f)
                field_50[i] = 0;
            else
                field_50[i] = attrs[i];
        }
    }
}

// 0x4AC420 — index the +0x74 type-record table by the signed short id and,
// when the record exists, store the arg byte through 0x47A910 (at +0x5A when
// the +0x5B flag is clear).
#include "ui/C_vt620C7C.hpp"
MATCH_FUNC(0x4AC420)
void C_vt622368::M_4AC420(short id, int v)
{
    S622368Obj* o = objs[id];
    if (o != 0)
        ((S47A910*)o)->M_47A910((unsigned char)v);
}

MATCH_FUNC(0x4AC440)
void C_vt622368::M_4AC440()
{
    if (g_66db7c)
        g_66db7c->M_48B5B0();
    Step_4AEE80();
    field_10 = 0;
    list_78->M_49A6A0();
    M_4ADEF0();
    if (((S4AC9Sub*)field_84)->M_5D0700() == 1)
        ((C_vt622368_VT*)this)->Del_04(2);
    b20 = 0;
    if (map_164)
        map_164->M_5DD520(member_ac);
}

// 0x4AC4B0 — drop the global 0x66DB7C owner, then flush lists 0x80 and 0x90.
MATCH_FUNC(0x4AC4B0)
void C_vt622368::M_4AC4B0()
{
    if (g_66db7c)
        g_66db7c->M_48B5B0();
    list_80->M_49A6A0();
    ((S45DB50*)field_90)->M_45DB50();
}

// 0x4AC4E0 — stream-save the full player record in the mirror order of
// M_4AB560/M_4AB2C0: the +0xA0 byte, the tag bytes, the +0x8C player count
// through +0xD4, the +0xD8 stance block, the +0x150/+0x154 flags, the +0x98
// name with a 2-byte count (strlen+1) and its bytes, then the tagged +0xA4
// attribute count and the count*4 block at +0xA8, the +0x168/+0x16C move
// floats, the +0x170/+0x172 view shorts, the +0xA1/+0x155/+0xA2/+0xA3 bytes,
// the +0x158 owner's +4 byte, the +0x8/+0xC dwords, the four count arrays at
// +0x2D0/+0x8AC/+0x974/+0xF50, the +0x1018..+0x101E shorts, the +0x24..+0x3C
// dwords, the three 0x10 blocks at +0x40/+0x50/+0x60, the +0x174..+0x190
// floats and the +0x1020/+0x1024 dwords plus the +0x1028 byte, each group
// separated by a tag byte.
MATCH_FUNC(0x4AC4E0)
void C_vt622368::M_4AC4E0(int stream)
{
    sub_4BEBD0(stream, (char*)this + 0xA0, 1);
    sub_4BEBD0(stream, &g_6536d4, 1);
    sub_4BEBD0(stream, diplomacy, world_8c->player_count);
    sub_4BEBD0(stream, (char*)this + 0xD8, 0x24);
    sub_4BEBD0(stream, (char*)this + 0x150, 4);
    sub_4BEBD0(stream, (char*)this + 0x154, 1);
    short n = (short)(strlen(str_98) + 1);
    sub_4BEBD0(stream, &n, 2);
    if (n > 0)
        sub_4BEBD0(stream, str_98, n);
    sub_4BEBD0(stream, &g_6536d5, 1);
    sub_4BEBD0(stream, &attr_count, 4);
    sub_4BEBD0(stream, &g_6536d6, 1);
    if (attr_count > 0)
        sub_4BEBD0(stream, (char*)attrs, attr_count * 4);
    sub_4BEBD0(stream, &g_6536d4, 1);
    sub_4BEBD0(stream, &field_168, 4);
    sub_4BEBD0(stream, &field_16c, 4);
    sub_4BEBD0(stream, &view_170, 2);
    sub_4BEBD0(stream, &view_172, 2);
    sub_4BEBD0(stream, (char*)this + 0xA1, 1);
    sub_4BEBD0(stream, (char*)this + 0x155, 1);
    sub_4BEBD0(stream, (char*)this + 0xA2, 1);
    sub_4BEBD0(stream, (char*)this + 0xA3, 1);
    sub_4BEBD0(stream, &g_6536d4, 1);
    unsigned char owner;
    if (field_158)
        owner = (unsigned char)((S4ACB60Node*)field_158)->field_4;
    else
        owner = 0;
    sub_4BEBD0(stream, &owner, 1);
    sub_4BEBD0(stream, &g_6536d4, 1);
    sub_4BEBD0(stream, &field_8, 4);
    sub_4BEBD0(stream, &field_c, 4);
    sub_4BEBD0(stream, (char*)field_2d0, 0x5dc);
    sub_4BEBD0(stream, (char*)field_8ac, 0xc8);
    sub_4BEBD0(stream, (char*)field_974, 0x5dc);
    sub_4BEBD0(stream, (char*)field_f50, 0xc8);
    sub_4BEBD0(stream, &field_1018, 2);
    sub_4BEBD0(stream, &field_101a, 2);
    sub_4BEBD0(stream, &field_101c, 2);
    sub_4BEBD0(stream, &field_101e, 2);
    sub_4BEBD0(stream, (char*)this + 0x24, 4);
    sub_4BEBD0(stream, (char*)this + 0x28, 4);
    sub_4BEBD0(stream, (char*)this + 0x2c, 4);
    sub_4BEBD0(stream, (char*)this + 0x30, 4);
    sub_4BEBD0(stream, (char*)this + 0x34, 4);
    sub_4BEBD0(stream, (char*)this + 0x38, 4);
    sub_4BEBD0(stream, (char*)this + 0x3c, 4);
    sub_4BEBD0(stream, (char*)this + 0x40, 0x10);
    sub_4BEBD0(stream, (char*)this + 0x50, 0x10);
    sub_4BEBD0(stream, (char*)this + 0x60, 0x10);
    sub_4BEBD0(stream, &field_174, 4);
    sub_4BEBD0(stream, &field_178, 4);
    sub_4BEBD0(stream, &field_17c, 4);
    sub_4BEBD0(stream, &field_180, 4);
    sub_4BEBD0(stream, &field_184, 4);
    sub_4BEBD0(stream, &field_188, 4);
    sub_4BEBD0(stream, &field_18c, 4);
    sub_4BEBD0(stream, &field_190, 4);
    sub_4BEBD0(stream, &f1020, 4);
    sub_4BEBD0(stream, &f1024, 4);
    sub_4BEBD0(stream, &f1028, 1);
    sub_4BEBD0(stream, &g_6536d4, 1);
}

// 0x4AC890 — stream-load the +0x70 object table (each slot becomes 1 when the
// stored record is non-null, or the file's value), then the two map helpers and
// the three item lists, one tagged byte before each group.
MATCH_FUNC(0x4AC890)
void C_vt622368::M_4AC890(int stream)
{
    sub_4BEBD0(stream, &g_6536d4, 1);
    sub_4BEBD0(stream, &obj_count, 4);
    if (obj_count > 0) {
        int i;
        int v;
        for (i = 0; i < obj_count; i++) {
            v = (int)objs[i];
            if (v != 0)
                v = 1;
            sub_4BEBD0(stream, &v, 4);
        }
        sub_4BEBD0(stream, &g_6536d4, 1);
        short k;
        for (k = 0; k < obj_count; k++) {
            if (objs[k]) {
                sub_4BEBD0(stream, &g_6536d5, 1);
                ((S622368ObjVT*)objs[k])->V14(stream);
                sub_4BEBD0(stream, &g_6536d6, 1);
            }
        }
    }
    sub_4BEBD0(stream, &g_6536d4, 1);
    field_88->M_5DDAC0(stream);
    map_164->M_5DD490(stream);
    sub_4BEBD0(stream, &g_6536d4, 1);
    list_78->M_49A610(stream);
    sub_4BEBD0(stream, &g_6536d4, 1);
    list_7c->M_49A610(stream);
    sub_4BEBD0(stream, &g_6536d4, 1);
    list_80->M_49A610(stream);
    sub_4BEBD0(stream, &g_6536d4, 1);
}

MATCH_FUNC(0x4ACE30)
void C_vt622368::Notify_4ACE30(short id, short cls, int a, short b)
{
    int i = 0;
    if (id >= 0 && id < obj_count) {
        if (!objs[id])
            return;
        if (list_78) {
            for (i = 0; i < list_78->count; i++) {
                S622368Item* it = list_78->items[i];
                if (it->type_8 == objs[id])
                    it->V50(a, b);
            }
        }
        if (list_7c) {
            for (i = 0; i < list_7c->count; i++) {
                S622368Item* it = list_7c->items[i];
                if (it->type_8 == objs[id])
                    it->V50(a, b);
            }
        }
        ((S622368ObjVT*)objs[id])->V08(a, b);
        return;
    }
    if (cls < 0)
        return;
    for (int j = 0; j < obj_count; j++) {
        if (objs[j] && objs[j]->s16 == cls) {
            if (list_78) {
                for (i = 0; i < list_78->count; i++) {
                    S622368Item* it = list_78->items[i];
                    if (it->type_8 == objs[j])
                        it->V50(a, b);
                }
            }
            if (list_7c) {
                for (i = 0; i < list_7c->count; i++) {
                    S622368Item* it = list_7c->items[i];
                    if (it->type_8 == objs[j])
                        it->V50(a, b);
                }
            }
            ((S622368ObjVT*)objs[j])->V08(a, b);
        }
    }
}

MATCH_FUNC(0x4ACFC0)
void C_vt622368::Notify_4ACFC0(short id, short cls, int a, short b)
{
    int i;
    if (id >= 0 && id < obj_count) {
        if (!objs[id])
            return;
        if (list_78) {
            for (i = 0; i < list_78->count; i++) {
                S622368Item* it = list_78->items[i];
                if (it->type_8 == objs[id])
                    it->V54(a, b);
            }
        }
        if (list_7c) {
            for (i = 0; i < list_7c->count; i++) {
                S622368Item* it = list_7c->items[i];
                if (it->type_8 == objs[id])
                    it->V54(a, b);
            }
        }
        ((S622368ObjVT*)objs[id])->V0C(a, b);
        return;
    }
    if (cls < 0)
        return;
    for (int j = 0; j < obj_count; j++) {
        if (objs[j] && objs[j]->s16 == cls) {
            if (list_78) {
                for (i = 0; i < list_78->count; i++) {
                    S622368Item* it = list_78->items[i];
                    if (it->type_8 == objs[j])
                        it->V54(a, b);
                }
            }
            if (list_7c) {
                for (i = 0; i < list_7c->count; i++) {
                    S622368Item* it = list_7c->items[i];
                    if (it->type_8 == objs[j])
                        it->V54(a, b);
                }
            }
            ((S622368ObjVT*)objs[j])->V0C(a, b);
        }
    }
}

MATCH_FUNC(0x4AD150)
void C_vt622368::Notify_4AD150(short id, short cls, int a, short b)
{
    int i;
    if (id >= 0 && id < obj_count) {
        if (!objs[id])
            return;
        if (list_78) {
            for (i = 0; i < list_78->count; i++) {
                S622368Item* it = list_78->items[i];
                if (it->type_8 == objs[id])
                    it->V58(a, b);
            }
        }
        if (list_7c) {
            for (i = 0; i < list_7c->count; i++) {
                S622368Item* it = list_7c->items[i];
                if (it->type_8 == objs[id])
                    it->V58(a, b);
            }
        }
        ((S622368ObjVT*)objs[id])->V10(a, b);
        return;
    }
    if (cls < 0)
        return;
    for (int j = 0; j < obj_count; j++) {
        if (objs[j] && objs[j]->s16 == cls) {
            if (list_78) {
                for (i = 0; i < list_78->count; i++) {
                    S622368Item* it = list_78->items[i];
                    if (it->type_8 == objs[j])
                        it->V58(a, b);
                }
            }
            if (list_7c) {
                for (i = 0; i < list_7c->count; i++) {
                    S622368Item* it = list_7c->items[i];
                    if (it->type_8 == objs[j])
                        it->V58(a, b);
                }
            }
            ((S622368ObjVT*)objs[j])->V10(a, b);
        }
    }
}

// 0x4AD2E0 — vtable slot +0xA0: gate on both type records, notify each list
// (0x78 then 0x7C) item whose type equals objs[a1] through the item slot
// +0x60 with objs[a2]; then adjust both per-type count tables by the type's
// base id (or a1 when b97 is 2/0xA) around the type's +0x04 slot call.
MATCH_FUNC(0x4AD2E0)
void C_vt622368::M_4AD2E0(short a1, short a2)
{
    if (!objs[a1])
        return;
    if (!objs[a2])
        return;
    if (list_78) {
        for (int i = 0; i < list_78->count; i++) {
            S622368Item* it = list_78->items[i];
            if (it->type_8 == objs[a1])
                it->V60(objs[a2]);
        }
    }
    if (list_7c) {
        for (int i = 0; i < list_7c->count; i++) {
            S622368Item* it = list_7c->items[i];
            if (it->type_8 == objs[a1])
                it->V60(objs[a2]);
        }
    }
    S622368Obj* t = objs[a1];
    short idx = t->s12;
    if (t->b97 == 2 || t->b97 == 0xA)
        idx = a1;
    short c1 = field_2d0[idx];
    if (c1 > 0)
        Count_4AEA70(a1, -c1);
    short c2 = field_974[idx];
    if (c2 > 0)
        Count_4AEB80(a1, -c2);
    ((S622368ObjVT*)objs[a1])->V04(objs[a2]);
    if (c1 > 0)
        Count_4AEA70(a1, c1);
    if (c2 > 0)
        Count_4AEB80(a1, c2);
}

// 0x4AD450 — record a player's stance byte and its 0..4 class, then notify
// every object of list 0 through the item slot +0x9C.
MATCH_FUNC(0x4AD450)
void C_vt622368::M_4AD450(int p, char v)
{
    diplomacy[p] = v;
    if (p == 0) {
        stance_d8[0] = p;
    } else if (p == player_id) {
        stance_d8[p] = 1;
    } else if (v == 0) {
        stance_d8[p] = 2;
    } else if (v == 1) {
        stance_d8[p] = 3;
    } else {
        stance_d8[p] = 4;
    }
    for (int i = 0; i < list_78->count; i++)
        ((S622368Item*)list_78->items[i])->V9C(p, v);
}

MATCH_FUNC(0x4AD4F0)
int C_vt622368::M_4AD4F0(int id, int a, int b, int c, int d)
{
    if (id >= 0 && objs[id])
        return ((S622368ObjVT*)objs[id])->V1C(this, a, b, c);
    return 0;
}

MATCH_FUNC(0x4ADEF0)
void C_vt622368::M_4ADEF0()
{
    short i = 0, n = 0;
    for (; i < 40; i++) {
        if (n >= field_24c)
            break;
        S622368Slot* s = (S622368Slot*)ADDR(field_1a8[i]);
        if (s) {
            if (s->b48 < 7 && s->f20 == 0)
                n++;
            else
                M_4AD8B0(i);
        }
    }
}

// 0x4ADFB0 — out query (-1,-1,-1,-1,0,0), then slot +0xBC on the returned object
// and relay (out0, out1, a1, a2, a3) to the world sub's 0x43D830.
MATCH_FUNC(0x4ADFB0)
bool C_vt622368::M_4ADFB0(int a1, int a2, int a3)
{
    void* l0;
    int l1;
    if (((C_vt622368_VT*)this)->V42(&l0, &l1, -1, -1, -1, -1, 0, 0)) {
        ((C_vt622368_VT*)*(void**)l0)->V47();
        ((S622368WorldSub*)world_8c->sub_68)->M_43D830(l0, l1, a1, a2, a3);
        return true;
    }
    return false;
}

// 0x4AE030 — out query (-1,-1,-1,-1,0,0), then the +0xC8 query on the returned
// object; when it yields a pointer, call its +0x30 slot with `this`, relay
// (out0, out1, a1, a2, a3) to the world sub's 0x43D6D0, then for every element
// of the out array notify through the own +0x30 slot with the item/unit fields.
MATCH_FUNC(0x4AE030)
bool C_vt622368::M_4AE030(int a1, int a2, int a3)
{
    void* l0;
    int l1;
    if (((C_vt622368_VT*)this)->V42(&l0, &l1, -1, -1, -1, -1, 0, 0)) {
        S622368Act2* e = ((C_vt622368_VT*)*(void**)l0)->V50(a1, a2, a3, 0);
        if (e)
            ((S622368Act2*)e)->V30(this);
        ((S622368WorldSub*)world_8c->sub_68)->M_43D6D0(l0, l1, (void*)a1, a2, a3);
        if (a1) {
            for (int i = 0; i < (short)l1; i++) {
                int* p = ((int**)l0)[i];
                S622368Ent* u = (S622368Ent*)a1;
                ((C_vt622368_VT*)this)->s93(player_id, p[1], 0x2bd, u->id_4,
                    u->owner_c->player_id, u->f38, u->f3c, 1.0f,
                    u->rec_8->r_2C * 0.5f, 0, 0, 0x64);
            }
        }
        return true;
    }
    return false;
}

// 0x4AE130 — out query (-1,-1,-1,-1,0,0), then a 4-argument +0xC8 query on the
// returned object; when that yields a pointer, call its +0x30 slot with `this`,
// then relay (out0, out1, a1, a2, a3) to the world sub's 0x43D500.
MATCH_FUNC(0x4AE130)
bool C_vt622368::M_4AE130(int a1, int a2, int a3)
{
    void* l0;
    int l1;
    if (((C_vt622368_VT*)this)->V42(&l0, &l1, -1, -1, -1, -1, 0, 0)) {
        S622368Act2* e = ((C_vt622368_VT*)*(void**)l0)->V50(a1, a2, a3, 0);
        if (e)
            ((S622368Act2*)e)->V30(this);
        ((S622368WorldSub*)world_8c->sub_68)->M_43D500((int*)l0, l1, a1, a2, a3);
        return true;
    }
    return false;
}

// 0x4AE1C0 — same 0x43D500 relay as 0x4AB0B0, but always reports success.
MATCH_FUNC(0x4AE1C0)
bool C_vt622368::M_4AE1C0(int a1, int a2, int a3, int a4)
{
    int t = a1;
    ((S622368WorldSub*)world_8c->sub_68)->M_43D500(&t, 1, a2, a3, a4);
    return true;
}

// 0x4AE200 — own-slot +0xA8 out query with (3,-1,-1,-1,0,0), then slot +0xB8
// on the returned object and relay (out0, out1) to the world sub's 0x43D620.
MATCH_FUNC(0x4AE200)
bool C_vt622368::M_4AE200()
{
    void* l0;
    int l1;
    if (((C_vt622368_VT*)this)->V42(&l0, &l1, 3, -1, -1, -1, 0, 0)) {
        ((C_vt622368_VT*)*(void**)l0)->V46();
        ((S622368WorldSub*)world_8c->sub_68)->M_43D620(l0, l1);
        return true;
    }
    return false;
}

// 0x4AE260 — gate on a valid type id and an existing type record, then relay
// (a1, player, a2, a3, a4) to the world sub-object's 0x43D950.
MATCH_FUNC(0x4AE260)
bool C_vt622368::M_4AE260(int a1, int a2, int a3, int a4)
{
    short id = (short)a1;
    if (id != -1) {
        if (objs[id]) {
            ((S622368WorldSub*)world_8c->sub_68)->M_43D950(a1, (short)player_id, a2, a3, a4);
            return true;
        }
    }
    return false;
}

// 0x4AE2B0 — relay an id and a nonzero float to the world sub-object's
// 0x43D9A0; -1 or a zero float returns false.
MATCH_FUNC(0x4AE2B0)
bool C_vt622368::M_4AE2B0(int id, float v)
{
    if (id != -1 && v != 0.0f) {
        ((S622368WorldSub*)world_8c->sub_68)->M_43D9A0(player_id, id, v);
        return true;
    }
    return false;
}

// 0x4AE2F0 — gate on id != -1, a nonzero float and a float above the +0xA8
// attribute table entry for `a2`, then relay (player, a1, a2, a3) to the world
// sub-object's polymorphic +0x10 slot.
MATCH_FUNC(0x4AE2F0)
bool C_vt622368::M_4AE2F0(int a1, int a2, float a3)
{
    if (a2 != -1 && a3 != 0.0f && a3 <= attrs[a2]) {
        ((S622368SubVT*)world_8c->sub_68)->V10(player_id, a1, a2, a3);
        return true;
    }
    return false;
}

// 0x4AE350 — relay a player order to the world sub-object's 0x43DC40 when the
// +0xA2 paused gate is clear.
MATCH_FUNC(0x4AE350)
bool C_vt622368::M_4AE350(int a, int b)
{
    if (b_a2 == 0) {
        ((S622368WorldSub*)world_8c->sub_68)->M_43DC40(player_id, a, b);
        return true;
    }
    return false;
}

// 0x4AE730 — three-argument relay to the world sub-object's 0x43E320.
// 0x4AE390 — own-slot +0xA8 out query with (-1,-1,-1,-1,0,0), then slot +0xB8
// on the returned object and relay (out0, out1, (int)a1, (int)a2) to 0x43DCF0.
MATCH_FUNC(0x4AE390)
bool C_vt622368::M_4AE390(float a1, float a2, int a3)
{
    void* l0;
    int l1;
    if (((C_vt622368_VT*)this)->V42(&l0, &l1, -1, -1, -1, -1, 0, 0)) {
        ((C_vt622368_VT*)*(void**)l0)->V46();
        ((S622368WorldSub*)world_8c->sub_68)->M_43DCF0(l0, l1, (int)a1, (int)a2);
        return true;
    }
    return false;
}

// 0x4AE410 — own-slot +0xA8 out query with (4,-1,-1,4,0,0), then slot +0xB8
// on the returned object and relay (out0, out1, a1) to the world sub's 0x43DEC0.
MATCH_FUNC(0x4AE410)
bool C_vt622368::M_4AE410(int a1)
{
    void* l0;
    int l1;
    if (((C_vt622368_VT*)this)->V42(&l0, &l1, 4, -1, -1, 4, 0, 0)) {
        ((C_vt622368_VT*)*(void**)l0)->V46();
        ((S622368WorldSub*)world_8c->sub_68)->M_43DEC0(l0, l1, a1);
        return true;
    }
    return false;
}

// 0x4AE480 — own-slot +0xA8 out query with (4,-1,-1,-1,0,2), then slot +0xB8
// on the returned object and relay (out0, out1, a1) to the world sub's 0x43DF60.
MATCH_FUNC(0x4AE480)
bool C_vt622368::M_4AE480(int a1)
{
    void* l0;
    int l1;
    if (((C_vt622368_VT*)this)->V42(&l0, &l1, 4, -1, -1, -1, 0, 2)) {
        ((C_vt622368_VT*)*(void**)l0)->V46();
        ((S622368WorldSub*)world_8c->sub_68)->M_43DF60(l0, l1, a1);
        return true;
    }
    return false;
}

// 0x4AE4F0 — same out query as 0x4AE480, relayed to the world sub's 0x43E010.
MATCH_FUNC(0x4AE4F0)
bool C_vt622368::M_4AE4F0(int a1)
{
    void* l0;
    int l1;
    if (((C_vt622368_VT*)this)->V42(&l0, &l1, 4, -1, -1, -1, 0, 2)) {
        ((C_vt622368_VT*)*(void**)l0)->V46();
        ((S622368WorldSub*)world_8c->sub_68)->M_43E010(l0, l1, a1);
        return true;
    }
    return false;
}

// 0x4AE560 — own-slot +0xA8 out query with (4,-1,-1,-1,0,0), then slot +0xB8
// on the returned object and relay (out0, out1, a1, a2, a3) to world sub's 0x43E0C0.
MATCH_FUNC(0x4AE560)
bool C_vt622368::M_4AE560(int a1, int a2, int a3)
{
    void* l0;
    int l1;
    if (((C_vt622368_VT*)this)->V42(&l0, &l1, 4, -1, -1, -1, 0, 0)) {
        ((C_vt622368_VT*)*(void**)l0)->V46();
        ((S622368WorldSub*)world_8c->sub_68)->M_43E0C0(l0, l1, a1, a2, a3);
        return true;
    }
    return false;
}

// 0x4AE5E0 — same out query as 0x4AE560 with two int args, relayed to 0x43E1A0.
MATCH_FUNC(0x4AE5E0)
bool C_vt622368::M_4AE5E0(int a1, int a2)
{
    void* l0;
    int l1;
    if (((C_vt622368_VT*)this)->V42(&l0, &l1, 4, -1, -1, -1, 0, 0)) {
        ((C_vt622368_VT*)*(void**)l0)->V46();
        ((S622368WorldSub*)world_8c->sub_68)->M_43E1A0(l0, l1, a1, a2);
        return true;
    }
    return false;
}

// 0x4AE650 — out query (4,-1,-1,-1,0,1), relay (out0, out1, player, a1) to 0x43E240.
MATCH_FUNC(0x4AE650)
bool C_vt622368::M_4AE650(int a1)
{
    void* l0;
    int l1;
    if (((C_vt622368_VT*)this)->V42(&l0, &l1, 4, -1, -1, -1, 0, 1)) {
        ((C_vt622368_VT*)*(void**)l0)->V46();
        ((S622368WorldSub*)world_8c->sub_68)->M_43E240(l0, l1, (char)player_id, a1);
        return true;
    }
    return false;
}

// 0x4AE6C0 — for every list-0 item linked to `a1` that carries both the +1 and
// +8 update flags, clamp its +0x37 stance byte and re-init through 0x4AD860;
// then relay (player, a1) to the world sub-object's 0x43E2E0 and return true.
MATCH_FUNC(0x4AE6C0)
bool C_vt622368::M_4AE6C0(int a1)
{
    for (int i = 0; i < list_78->count; i++) {
        S622368Item* it = list_78->items[i];
        if (it) {
            if (it->linked_78 == a1) {
                if (it->b37 > 9)
                    it->b37 = 0;
                if (it->b36 & 1) {
                    if (it->b36 & 8)
                        M_4AD860(it);
                }
            }
        }
    }
    ((S622368WorldSub*)world_8c->sub_68)->M_43E2E0((char)player_id, a1);
    return true;
}

MATCH_FUNC(0x4AE730)
bool C_vt622368::M_4AE730(int a, int b)
{
    ((S622368WorldSub*)world_8c->sub_68)->M_43E320((char)player_id, a, b);
    return true;
}

// 0x4AE760 — three-argument relay to the world sub-object's 0x43E440.
MATCH_FUNC(0x4AE760)
bool C_vt622368::M_4AE760(int a, int b)
{
    ((S622368WorldSub*)world_8c->sub_68)->M_43E440((char)player_id, a, b);
    return true;
}

// 0x4AE790 — two-argument relay to the world sub-object's 0x43E360.
MATCH_FUNC(0x4AE790)
bool C_vt622368::M_4AE790(int a)
{
    ((S622368WorldSub*)world_8c->sub_68)->M_43E360((char)player_id, a);
    return true;
}

// 0x4AE7B0 — six-argument relay to the world sub-object's 0x43E3A0.
MATCH_FUNC(0x4AE7B0)
bool C_vt622368::M_4AE7B0(int a1, int a2, int a3, int a4, int a5, int a6)
{
    ((S622368WorldSub*)world_8c->sub_68)->M_43E3A0((char)player_id, a1, a2, a3, a4, a5, a6);
    return true;
}

// 0x4AE7F0 — two-argument relay to the world sub-object's 0x43E400.
MATCH_FUNC(0x4AE7F0)
bool C_vt622368::M_4AE7F0(int a)
{
    ((S622368WorldSub*)world_8c->sub_68)->M_43E400((char)player_id, a);
    return true;
}

MATCH_FUNC(0x4AE810)
int C_vt622368::Added_4AE810(void* obj, int a, int b)
{
    S622368Ent* e = (S622368Ent*)obj;
    Count_4AEA70(e->rec_8->id_10, 1);
    Count_4AEB80(e->rec_8->id_10, 1);
    int r;
    if (a)
        r = list_7c->M_49A260(obj);
    else if (b)
        r = list_80->M_49A260(obj);
    else
        r = list_78->M_49A260(obj);
    ((S622368WorldVT*)world_8c)->Added_114(obj);
    return r;
}

MATCH_FUNC(0x4AE880)
void C_vt622368::Removed_4AE880(void* obj, int a, int b, int c)
{
    S622368Ent* e = (S622368Ent*)obj;
    Count_4AEA70(e->rec_8->id_10, -1);
    Count_4AEB80(e->rec_8->id_10, -1);
    if (a)
        list_7c->M_49A310(obj, c);
    else if (b)
        list_80->M_49A310(obj, c);
    else
        list_78->M_49A310(obj, c);
    ((S622368WorldVT*)world_8c)->Removed_118(e->id_4);
}

// 0x5A47A0 — set one player's +0x16C6 stance byte, then map stances 1..5 to
// the 3/1/0 stance class through 0x4AD450.
MATCH_FUNC(0x5A47A0)
void C_vt622368::M_5A47A0(short p, char v)
{
    stance_16c6[p] = v;
    switch ((unsigned char)v) {
    case 1:
    case 2:
        M_4AD450(p, 3);
        break;
    case 3:
        M_4AD450(p, 1);
        break;
    case 4:
    case 5:
        M_4AD450(p, 0);
        break;
    }
}

// ---- 0x5A4800-0x5A5B50: small player methods (formerly sim/free_sim.cpp).
#include "sim/C_cluster_520CE0.hpp"




class S5A4800 {
public:
    char pad_00[0x16cf];
    unsigned char array_16cf[0x40];
    unsigned char array_16d8[0x40];
    void SetA_5A4800(short index, unsigned char v);
    void SetB_5A4820(short index, unsigned char v);
};

MATCH_FUNC(0x5A4800)
void S5A4800::SetA_5A4800(short index, unsigned char v)
{
    ((unsigned char*)this)[0x16cf + index] = v;
}

MATCH_FUNC(0x5A4820)
void S5A4800::SetB_5A4820(short index, unsigned char v)
{
    ((unsigned char*)this)[0x16d8 + index] = v;
}

class S5A4A60 {
public:
    int M_5A4A60(int a, int b, int c, int d, int e);
};
MATCH_FUNC(0x5A4A60)
int S5A4A60::M_5A4A60(int a, int b, int c, int d, int e)
{
    return 1;
}

class S5A5490 {
public:
    char pad_00[0x1bae];
    void Set_5A5490(int unused, int index);
};
MATCH_FUNC(0x5A5490)
void S5A5490::Set_5A5490(int unused, int index)
{
    *(unsigned char*)((char*)this + 0x1bae + index) = 1;
}

// 0x5A5AD0 — sum signed floats from three word-tagged slots.
class S5A5AD0 {
public:
    char pad_00[29*4];
    int* records;                 // self[29]

    double Sum_5A5AD0(int a2);
};

MATCH_FUNC(0x5A5AD0)
double S5A5AD0::Sum_5A5AD0(int a2)
{
    float result = 0.0;
    int* v3 = *(int**)((char*)this->records + 4 * a2);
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

// 0x5A5B10/0x5A5B50 — player (ui/C_vt622368) start-view x/y: the position of
// the first town centre (type 0x6D) in the +0x78 object list, else the stored
// +0x170/+0x172 words.
#include "ui/C_vt622368.hpp"

MATCH_FUNC(0x5A5B10)
int C_vt622368::ViewX_5A5B10()
{
    S622368Unit* u = list_78->Find_49A920(0x6d, -1.0f, -1.0f, 1, 2, 0);
    if (u)
        return (int)u->x_38;
    return view_170;
}

MATCH_FUNC(0x5A5B50)
int C_vt622368::ViewY_5A5B50()
{
    S622368Unit* u = list_78->Find_49A920(0x6d, -1.0f, -1.0f, 1, 2, 0);
    if (u)
        return (int)u->y_3c;
    return view_172;
}

