// C_vt629EF4 / C_vt62A544 — AI expert-family classes (base C_cluster_411D20 /
// unit AI 0x61D890), one TU in address order:
//  - C_vt629EF4 (vtable 0x629EF4): ctor 0x584580 keeps the unit's start point
//    at +0x1A0; slots 53 (notify, 0x5845D0) and 54 (update, 0x584770).
//  - C_vt62A544 (vtable 0x62A544): ctor 0x5876D0, slots 53 (0x587DC0) and
//    54 (0x588090). 0x5876D0 must not be the first function of its TU (as the
//    first one VC6 duplicates the EH epilogue into each +0x169 branch), which
//    is why both classes share this file.
// VC6-only views; the unit at +0x04 is the authoritative C_vt61CE24.
#include "C_cluster_411D20.hpp"
#include "app/C_vt61CE24.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "game/C_global_66451C.hpp"
#include "game/C_cluster_423AC0.hpp"

#ifndef MATCHED_NATIVE
class C_vt629EF4_584580 : public C_cluster_411D20 {
public:
    C_vt629EF4_584580(C_vt61CE24* unit, int b);
    virtual void vslot_00();
    float home_x_1a4;    // +0x1A4 (f1a0 holds x)
    float home_z_1a8;    // +0x1A8
};

// 0x584580 — constructor: no type table (+0x169 = 0), home point = the
// unit's position (+0x38/+0x3C/+0x40) at +0x1A0.
MATCH_FUNC(0x584580)
C_vt629EF4_584580::C_vt629EF4_584580(C_vt61CE24* unit, int b) : C_cluster_411D20((int)unit, b)
{
    f169 = 0;
    *(float*)&f1a0 = unit->field_38;
    home_x_1a4 = unit->field_3C;
    home_z_1a8 = unit->field_40;
}

struct S629EF4Notify { int caller_0; int recip_4; int type_8; int p1_c; int p2_10; int p3_14; };
struct T629EF4Type { char pad_00[0x16]; short class_16; };
struct T629EF4Obj { char pad_00[8]; T629EF4Type* type_08; };
class T629EF4World { public: T629EF4Obj* Get_5EA420(int id); };
struct T629EF4Owner { char pad_00[0x8c]; T629EF4World* world_8c; };
extern "C" int __cdecl rand_5FCA45();
class C_vt629EF4 {
public:
    virtual void m_00(); virtual void m_04(); virtual void m_08(); virtual void m_0C();
    virtual void m_10(); virtual void m_14(); virtual void m_18(); virtual void m_1C();
    virtual void m_20(); virtual void m_24(); virtual void m_28(); virtual void m_2C();
    virtual void m_30(); virtual void m_34();
    virtual int V_38(int a);                                      // +0x38
    virtual void m_3C(); virtual void m_40(); virtual void m_44(); virtual void m_48(); virtual void m_4C();
    virtual void m_50(); virtual void m_54();
    virtual int V_58(int id, int f);                              // +0x58
    virtual void m_5C();
    virtual void m_60(); virtual void m_64(); virtual void m_68(); virtual void m_6C();
    virtual void m_70(); virtual void m_74(); virtual void m_78(); virtual void m_7C();
    virtual void m_80(); virtual void m_84(); virtual void m_88();
    virtual int V_8C(float x, float y, float z, float r, int a, int b);   // +0x8C

    C_vt61CE24* unit_04;             // +0x04
    char pad_08[0x30 - 8];
    int field_30;                    // +0x30
    char pad_34[0x9c - 0x34];
    int* arr_9c;                     // +0x9C ids seen
    int num_a0;                      // +0xA0
    char pad_a4[4];
    int max_a8;                      // +0xA8
    char pad_ac[0x1a0 - 0xac];
    float home_x_1a0;                // +0x1A0 home point
    float home_y_1a4;                // +0x1A4

    int Notify_417A40(S629EF4Notify* n, unsigned long t);   // base slot 53
    void F_419700(unsigned long t);
    int Notify_5845D0(S629EF4Notify* n, unsigned long t);
    int Update_584770(int a1);

    int Contains(int v) {
        for (int i = 0; i < num_a0; i++) {
            if (i >= max_a8) return 0;
            if (arr_9c[i] == v) return 1;
        }
        return 0;
    }
    void Add(int v) {
        if (num_a0 > max_a8 - 1) {
            int need = num_a0 + 1;
            int size;
            if (need < max_a8) size = need;
            else size = max_a8 + 32 > need ? max_a8 + 32 : need;
            int* p = new int[size];
            if (p != 0) {
                for (int i = 0; i < max_a8 && i < size; i++)
                    p[i] = arr_9c[i];
                delete[] arr_9c;
                arr_9c = p;
                max_a8 = size;
            }
        }
        arr_9c[num_a0] = v;
        num_a0++;
    }
    void AddUnique(int v) { if (!Contains(v)) Add(v); }
};

// 0x5845D0 — slot 53 (notify): 0x1F4 with no count re-arms the timer and
// returns 4; otherwise records the caller, flags the unit (slot +0x108) and
// picks a target (slot +0x38); unless its class is 3/0x34/0xD/0x36 it is
// ordered (slot +0x58, flag = mode != 0x258). 0x20F returns 2; the rest go
// to the base handler 0x417A40.
MATCH_FUNC(0x5845D0)
int C_vt629EF4::Notify_5845D0(S629EF4Notify* n, unsigned long t)
{
    switch (n->type_8) {
    case 0x1f4: {
        if (n->p2_10 <= 0) {
            F_419700(t);
            return 4;
        }
        AddUnique(n->caller_0);
        unit_04->SetByte_52BC90(1);
        int id = V_38(0);
        T629EF4Obj* obj = ((T629EF4Owner*)unit_04->field_0C)->world_8c->Get_5EA420(id);
        if (!obj) return 3;
        short c = obj->type_08->class_16;
        if (c == 3 || c == 0x34 || c == 0xd || c == 0x36) return 3;
        if (field_30 != 0x258) {
            V_58(id, 1);
            return 3;
        }
        V_58(id, 0);
        return 3;
    }
    case 0x20f:
        return 2;
    }
    return Notify_417A40(n, t);
}

// 0x584770 — slot 54 (update): 1 in 7 ticks wander back toward the home
// point (slot +0x8C) when more than 2 tiles away, else jitter around the
// unit; returns 6 when moving, 5 otherwise.
MATCH_FUNC(0x584770)
int C_vt629EF4::Update_584770(int a1)
{
    if (rand_5FCA45() % 7 == 0) {
        float hx = home_x_1a0;
        float hy = home_y_1a4;
        float dx = unit_04->field_38 - hx;
        float dy = unit_04->field_3C - hy;
        if ((float)sqrt(dy * dy + dx * dx) > 2.0f) {
            V_8C(hx, hy, unit_04->field_40, 0.5f, 1, 1);
            return 6;
        }
        int rx = rand_5FCA45() % 6 - 3;
        int ry = rand_5FCA45() % 6 - 3;
        V_8C(rx + unit_04->field_38, ry + unit_04->field_3C, unit_04->field_40, 0.5f, 1, 1);
        return 6;
    }
    return 5;
}
#endif

// ---- C_vt62A544 (vtable 0x62A544) ----
#ifndef MATCHED_NATIVE
class T62A544Player { public: int F_48F970(); };
struct T62A544Type {
    char pad_00[0x10];
    short id_10;          // +0x10
    short f12;            // +0x12
    char pad_14[2];
    short class_16;       // +0x16
    char pad_18[0x1b1 - 0x18];
    char f1b1;            // +0x1B1
};
struct T62A544Unit { char pad_00[8]; T62A544Type* type_08; T62A544Player* owner_0c; };

class C_vt62A544_5876D0 : public C_cluster_411D20 {
public:
    C_vt62A544_5876D0(T62A544Unit* unit, int b);
    virtual void vslot_00();
};

// 0x5876D0 — constructor: 38-entry type table (39 with type 10 for the
// owner whose 0x48F970 flag is 1), 1.5 s period; +0x169 from the unit
// type (2: class 0x2F not 0x222, 3: id 0x20F/0x210, else type +0x1B1).
MATCH_FUNC(0x5876D0)
C_vt62A544_5876D0::C_vt62A544_5876D0(T62A544Unit* unit, int b) : C_cluster_411D20((int)unit, b)
{
    if (unit->owner_0c->F_48F970() == 1)
        count_164 = 0x27;
    else
        count_164 = 0x26;
    types_160 = new int[count_164];
    if (types_160) {
        types_160[0] = 0;
        types_160[1] = 3;
        types_160[2] = 4;
        types_160[3] = 0x1a;
        types_160[4] = 0x18;
        types_160[5] = 6;
        types_160[6] = 0x23;
        types_160[7] = 0x19;
        types_160[8] = 0x11;
        types_160[9] = 0xc;
        types_160[10] = 0x17;
        types_160[11] = 0x24;
        types_160[12] = 0x1c;
        types_160[13] = 0x12;
        types_160[14] = 0xd;
        types_160[15] = 0x1b;
        types_160[16] = 0x16;
        types_160[17] = 0x14;
        types_160[18] = 2;
        types_160[19] = 0x15;
        types_160[20] = 0x2c;
        types_160[21] = 0x2e;
        types_160[22] = 0x2b;
        types_160[23] = 0x2d;
        types_160[24] = 0x2f;
        types_160[25] = 0x32;
        types_160[26] = 0x33;
        types_160[27] = 0x34;
        types_160[28] = 0x35;
        types_160[29] = 0x36;
        types_160[30] = 0x37;
        types_160[31] = 0x27;
        types_160[32] = 0x38;
        types_160[33] = 0x39;
        types_160[34] = 0x13;
        types_160[35] = 0x3b;
        types_160[36] = 0x31;
        types_160[37] = 0x2a;
        if (unit->owner_0c->F_48F970() == 1)
            types_160[38] = 0xa;
    }
    period_13c = 0x5dc;
    ResetTimer_416E60();
    if (!unit->owner_0c->F_48F970() && unit->type_08->class_16 == 0x2f && unit->type_08->f12 != 0x222)
        f169 = 2;
    else if (!unit->owner_0c->F_48F970() && (unit->type_08->id_10 == 0x20f || unit->type_08->id_10 == 0x210))
        f169 = 3;
    else if (unit->type_08->f1b1)
        f169 = 1;
    else
        f169 = 0;
}

struct S62A544Notify { int caller_0; int recip_4; int type_8; int p1_c; int p2_10; int p3_14; };
struct S62A544Pt { int x, y, z; };
struct T62A544Obj { char pad_00[8]; T62A544Type* type_08; char pad_0c[0x38 - 0xc]; float x_38, y_3c, z_40; };
class T62A544World { public: T62A544Obj* Get_5EA420(int id); };
class T62A544Owner {
public:
    int F_48F970();
    char pad_00[0x8c];
    T62A544World* world_8c;          // +0x8C
    char pad_90[0x9c - 0x90];
    int id_9c;                       // +0x9C
    char pad_a0[0x1028 - 0xa0];
    char f1028;                      // +0x1028
    char pad_1029[0x16c5 - 0x1029];
    unsigned char f16c5;             // +0x16C5
};
// VC6 view of the unit's vtable slots used here (C_vt61CE24 names them slot_NNN).
class T62A544U {
public:
    virtual void u_000(); virtual void u_004(); virtual void u_008(); virtual void u_00C(); virtual void u_010(); virtual void u_014(); virtual void u_018(); virtual void u_01C();
    virtual void u_020(); virtual void u_024(); virtual void u_028(); virtual void u_02C(); virtual void u_030(); virtual void u_034(); virtual void u_038(); virtual void u_03C();
    virtual void u_040(); virtual void u_044(); virtual void u_048(); virtual void u_04C(); virtual void u_050(); virtual void u_054(); virtual void u_058(); virtual void u_05C();
    virtual void u_060(); virtual void u_064(); virtual void u_068(); virtual void u_06C(); virtual void u_070(); virtual void u_074(); virtual void u_078(); virtual void u_07C();
    virtual void u_080(); virtual void u_084(); virtual void u_088(); virtual void u_08C(); virtual void u_090(); virtual void u_094(); virtual void u_098(); virtual void u_09C();
    virtual void u_0A0(); virtual void u_0A4(); virtual void u_0A8(); virtual void u_0AC(); virtual void u_0B0(); virtual void u_0B4(); virtual void u_0B8(); virtual void u_0BC();
    virtual void u_0C0(); virtual void u_0C4(); virtual void u_0C8(); virtual void u_0CC(); virtual void u_0D0(); virtual void u_0D4(); virtual void u_0D8(); virtual void u_0DC();
    virtual void u_0E0(); virtual void u_0E4(); virtual void u_0E8(); virtual void u_0EC(); virtual void u_0F0(); virtual void u_0F4(); virtual void u_0F8(); virtual void u_0FC();
    virtual void u_100(); virtual void u_104(); virtual void u_108(); virtual void u_10C(); virtual void u_110(); virtual void u_114();
    virtual double Get_118();        // +0x118 (0x48E2D0)
    virtual void u_11C(); virtual void u_120(); virtual void u_124();
    virtual float Range_128();       // +0x128
    virtual float Range_12C();       // +0x12C
    virtual void u_130(); virtual void u_134(); virtual void u_138(); virtual void u_13C();
    virtual void u_140(); virtual void u_144(); virtual void u_148(); virtual void u_14C(); virtual void u_150(); virtual void u_154(); virtual void u_158(); virtual void u_15C();
    virtual void u_160(); virtual void u_164(); virtual void u_168(); virtual void u_16C(); virtual void u_170(); virtual void u_174(); virtual void u_178(); virtual void u_17C();
    virtual void u_180(); virtual void u_184(); virtual void u_188(); virtual void u_18C(); virtual void u_190(); virtual void u_194(); virtual void u_198(); virtual void u_19C();
    virtual void u_1A0(); virtual void u_1A4(); virtual void u_1A8(); virtual void u_1AC(); virtual void u_1B0(); virtual void u_1B4(); virtual void u_1B8(); virtual void u_1BC();
    virtual void u_1C0(); virtual void u_1C4(); virtual void u_1C8(); virtual void u_1CC(); virtual void u_1D0(); virtual void u_1D4(); virtual void u_1D8(); virtual void u_1DC();
    virtual void u_1E0(); virtual void u_1E4(); virtual void u_1E8(); virtual void u_1EC(); virtual void u_1F0(); virtual void u_1F4(); virtual void u_1F8(); virtual void u_1FC();
    virtual void u_200(); virtual void u_204(); virtual void u_208(); virtual void u_20C(); virtual void u_210(); virtual void u_214(); virtual void u_218(); virtual void u_21C();
    virtual void u_220(); virtual void u_224(); virtual void u_228(); virtual void u_22C(); virtual void u_230(); virtual void u_234(); virtual void u_238();
    virtual S62A544Pt Pos_23C(float r, int a, int b, int* ids, int n, char f1, char f2);   // +0x23C
    int id_04;                       // +0x04
    T62A544Type* type_08;            // +0x08
    T62A544Owner* owner_0c;          // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38, y_3c, z_40;          // +0x38
    char pad_44[0x78 - 0x44];
    int field_78;                    // +0x78
};
extern "C" int __cdecl rand_5FCA45();
extern int g_6642E0;
class C_vt62A544 {
public:
    virtual void m_00(); virtual void m_04(); virtual void m_08(); virtual void m_0C();
    virtual void V_10(int a, int b, int c, int d, int e, int f, int g, int h, int i, int j, int k);   // +0x10
    virtual void m_14(); virtual void m_18(); virtual void m_1C();
    virtual void V_20(float x, float y, int f);                   // +0x20
    virtual void m_24(); virtual void m_28(); virtual void m_2C(); virtual void m_30(); virtual void m_34(); virtual void m_38();
    virtual int V_3C(int a, int b, int c, int d, int e, int f);   // +0x3C
    virtual void m_40(); virtual void m_44(); virtual void m_48(); virtual void m_4C();
    virtual void m_50(); virtual void m_54();
    virtual int V_58(int id, int f);                              // +0x58
    virtual void m_5C();
    virtual void m_60(); virtual void m_64(); virtual void m_68(); virtual void m_6C();
    virtual void m_70(); virtual void m_74(); virtual void m_78(); virtual void m_7C();
    virtual void m_80(); virtual void m_84(); virtual void m_88();
    virtual int V_8C(float x, float y, float z, float r, int a, int b);   // +0x8C
    virtual void m_90(); virtual void m_94();
    virtual int V_98(float x, float y, float z, int a);           // +0x98
    virtual int V_9C(float x, float y, float z, int a, int b);    // +0x9C
    virtual void m_A0(); virtual void m_A4(); virtual void m_A8(); virtual void m_AC();
    virtual void m_B0(); virtual void m_B4(); virtual void m_B8(); virtual void m_BC();
    virtual void m_C0(); virtual void m_C4(); virtual void m_C8();
    virtual int V_CC();                                           // +0xCC
    virtual void m_D0(); virtual void m_D4(); virtual void m_D8(); virtual void m_DC();
    virtual int V_E0();                                           // +0xE0

    T62A544U* unit_04;               // +0x04
    char pad_08[0x28 - 8];
    int field_28;                    // +0x28 current order
    int field_2c;                    // +0x2C
    int field_30;                    // +0x30
    int field_34;                    // +0x34
    char pad_38[4];
    int field_3c, field_40, field_44, field_48;   // +0x3C
    char pad_4c[0x169 - 0x4c];
    char f169;                       // +0x169
    char pad_16a[0x178 - 0x16a];
    unsigned char f178;              // +0x178
    char pad_179[3];
    int f17c;                        // +0x17C

    int Notify_417A40(S62A544Notify* n, unsigned long t);   // base slot 53
    int Get_412C10();
    int F_413810(S62A544Pt p);
    void F_4174F0();
    int F_419810();
    void F_419820();
    int F_419850();
    void F_419980();
    int F_419B20(int id, float r, int f);
    int Notify_587DC0(S62A544Notify* n, unsigned long t);
    int Update_588090(int a1);
};

// 0x587DC0 — slot 53 (notify). 0x20F (attacked by class 0xD/0x36 while
// owned by the 0x48F970 player): resume the current order (slot +0x10) and
// sidestep up to 4 tiles at random (slot +0x9C), returning 3. 0x1FE / 0x200
// (0x200 only with range >= 1, an allowed task and a +0x16C5 roll) retarget
// through 0x419B20 when the mode is 0x258 or the type is 0x1FE (3 / 2).
// The rest go to the base handler 0x417A40.
MATCH_FUNC(0x587DC0)
int C_vt62A544::Notify_587DC0(S62A544Notify* n, unsigned long t)
{
    switch (n->type_8) {
    case 0x1fe:
    case 0x200:
        if (n->type_8 == 0x200) {
            if (!unit_04->owner_0c->F_48F970())
                break;
            if (unit_04->Range_128() < 1.0f)
                break;
            if (Get_412C10() == 3 || Get_412C10() == 0x1b || Get_412C10() == 0x27
                || Get_412C10() == 0x31 || Get_412C10() == 4)
                break;
            if (unit_04->owner_0c->f16c5 > rand_5FCA45() * 100 / 0x7fff)
                break;
        }
        if (field_30 == 0x258 || n->type_8 == 0x1fe) {
            float r;
            int f;
            if (n->type_8 == 0x1fe) {
                r = unit_04->Range_12C();
                f = 1;
            } else {
                r = unit_04->Range_128();
                f = 0;
            }
            int id = n->p1_c;
            if (id == -1 || n->type_8 != 0x1fe)
                id = field_34;
            if (F_419B20(id, r, f) == 1)
                return 3;
        }
        return 2;
    case 0x20f: {
        if (!unit_04->owner_0c->F_48F970())
            break;
        T62A544Obj* obj = unit_04->owner_0c->world_8c->Get_5EA420(n->caller_0);
        if (!obj)
            break;
        short c = obj->type_08->class_16;
        if (c != 0xd && c != 0x36)
            break;
        if (field_30 == -1)
            break;
        if (field_28 != -1)
            V_10(unit_04->id_04, field_28, field_34, -1, field_3c, field_40, field_44, field_48, 0, 0, field_2c);
        T62A544U* u = unit_04;
        float x = (float)(rand_5FCA45() % 8) + (u->x_38 - 4.0f);
        if (x == u->x_38) {
            if (x > 10.0f)
                x -= 2.0f;
            else
                x += 2.0f;
        }
        u = unit_04;
        float y = (float)(rand_5FCA45() % 8) + (u->y_3c - 4.0f);
        if (y == u->y_3c) {
            if (y > 10.0f)
                y -= 2.0f;
            else
                y += 2.0f;
        }
        if (V_9C(x, y, u->z_40, 1, 1) == 1) {
            g_6642E0 = 1;
            return 3;
        }
        break;
    }
    }
    return Notify_417A40(n, t);
}

// 0x588090 — slot 54 (update). Mode 3 holds position (slot +0x20); class
// 0x2C2 idles; otherwise pick a target from the unit's surroundings
// (slot +0x23C -> 0x413810) and attack it (slot +0x58). Units of a
// non-0x48F970 owner fall back to 0x419810/0x419850 or re-home (0x4174F0);
// the others, when allowed, pick a target through slot +0x3C and step 3x
// the unit's range away from it (slot +0x98).
MATCH_FUNC(0x588090)
int C_vt62A544::Update_588090(int a1)
{
    if (a1 == 1 && V_E0() == 8)
        return 6;
    if (unit_04->owner_0c->id_9c) {
        if (f169 == 3) {
            V_20(unit_04->x_38, unit_04->y_3c, 1);
            if (field_28 != 0x2c7)
                F_4174F0();
            if (f178 > 0)
                f17c = V_CC();
        } else if (unit_04->type_08->id_10 != 0x2c2) {
            int id = F_413810(unit_04->Pos_23C(0, 1, 1, 0, 0, 1, 0));
            if (id != -1) {
                if (field_28 == 0x2c7)
                    F_419820();
                if (V_58(id, 1) == 1) {
                    if (field_28 != 0x2bd)
                        field_28 = -1;
                    return 6;
                }
                if (field_28 == 0x2c7)
                    F_419980();
            }
            if (field_28 != 0x2c7) {
                if (f178 > 0)
                    f17c = V_CC();
                if (!unit_04->owner_0c->F_48F970()) {
                    if (unit_04->field_78 == -1) {
                        if (F_419810() == 1 && F_419850() == 1)
                            return 6;
                        if (f169 == 1 || f169 == 2) {
                            F_4174F0();
                            return 5;
                        }
                    }
                } else if ((g_6645c4->Get9A9_4217B0() != 1 || g_664520->field_1610->field_524 == 1
                            || unit_04->owner_0c->f1028) && field_28 != 0x2bd) {
                    int tgt = V_3C(-1, 3, -1, -1, -1, 0);
                    if (tgt != -1) {
                        T62A544Obj* obj = unit_04->owner_0c->world_8c->Get_5EA420(tgt);
                        if (obj) {
                            float r = (float)unit_04->Get_118() * 3.0f;
                            float dx = obj->x_38 - unit_04->x_38;
                            float dy = obj->y_3c - unit_04->y_3c;
                            float len = (float)sqrt(dy * dy + dx * dx);
                            float sx = -(dx / len * r);   // a named step keeps fchs; fadd
                            float sy = -(dy / len * r);
                            V_98(sx + unit_04->x_38, sy + unit_04->y_3c, unit_04->z_40, 1);
                            return 6;
                        }
                    }
                }
            }
        }
    }
    return 5;
}
#endif
