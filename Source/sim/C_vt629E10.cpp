// C_vt629E10 — AI expert-family class (vtable 0x629E10): a unit AI (base
// vtable 0x61D890, S413AI in app/C_vt61D890.cpp) whose slots 53/54 are
// overridden here. VC6-only view of the AI object; the unit at +0x04 is the
// authoritative C_vt61CE24.
#include "C_cluster_411D20.hpp"
#include "app/C_vt61CE24.hpp"

// 0x583F60 — cdecl predicate on an object's master class word (+0x08 -> +0x16):
// true for classes 0x15, 2, 0x14, 0x16, 0x35 (caller: 0x587A20).
MATCH_FUNC(0x583F60)
int IsClass_583F60(char* p)
{
    short id = *(short*)(*(char**)(p + 8) + 0x16);
    if (id == 0x15 || id == 2 || id == 0x14 || id == 0x16 || id == 0x35)
        return 1;
    return 0;
}

#ifndef MATCHED_NATIVE
struct T583FA0Type { char pad_00[0x16]; short class_16; };
class C_vt629E10_583FA0 : public C_cluster_411D20 {
public:
    C_vt629E10_583FA0(C_vt61CE24* unit, int b);
    virtual void vslot_00();
    float home_y_1a4;    // +0x1A4 (f1a0 holds x)
    float home_z_1a8;    // +0x1A8
};

// 0x583FA0 — C_vt629E10 constructor: 28-entry type table, 4 s period,
// home point = the unit's position; class 0x3B units get +0x169 = 0.
MATCH_FUNC(0x583FA0)
C_vt629E10_583FA0::C_vt629E10_583FA0(C_vt61CE24* unit, int b) : C_cluster_411D20((int)unit, b)
{
    count_164 = 0x1c;
    types_160 = new int[0x1c];
    if (types_160) {
        types_160[0] = 0;
        types_160[1] = 4;
        types_160[2] = 0x1a;
        types_160[3] = 0x18;
        types_160[4] = 6;
        types_160[5] = 0x19;
        types_160[6] = 0x11;
        types_160[7] = 0xa;
        types_160[8] = 0xc;
        types_160[9] = 0x23;
        types_160[10] = 0x17;
        types_160[11] = 0x24;
        types_160[12] = 0x1c;
        types_160[13] = 0x12;
        types_160[14] = 0xd;
        types_160[15] = 0x2c;
        types_160[16] = 0x2e;
        types_160[17] = 0x2b;
        types_160[18] = 0x2d;
        types_160[19] = 0x2f;
        types_160[20] = 0x32;
        types_160[21] = 0x33;
        types_160[22] = 0x36;
        types_160[23] = 0x37;
        types_160[24] = 0x38;
        types_160[25] = 0x39;
        types_160[26] = 0x13;
        types_160[27] = 0x3b;
    }
    period_13c = 0xfa0;
    ResetTimer_416E60();
    *(float*)&f1a0 = unit->field_38;
    home_y_1a4 = unit->field_3C;
    home_z_1a8 = unit->field_40;
    if (((T583FA0Type*)unit->field_08)->class_16 == 0x3b)
        f169 = 0;
}

struct S629E10Notify { int caller_0; int recip_4; int type_8; int p1_c; int p2_10; int p3_14; };
class C_vt629E10 {
public:
    virtual void m_00(); virtual void m_04(); virtual void m_08(); virtual void m_0C();
    virtual void m_10(); virtual void m_14(); virtual void m_18(); virtual void m_1C();
    virtual void m_20(); virtual void m_24(); virtual void m_28(); virtual void m_2C();
    virtual void m_30(); virtual void m_34(); virtual void m_38(); 
    virtual int V_3C(int a, int b, int c, int d, int e, int f);   // +0x3C
    virtual void m_40(); virtual void m_44(); virtual void m_48(); virtual void m_4C();
    virtual void m_50(); virtual void m_54(); virtual void m_58(); virtual void m_5C();
    virtual void m_60(); virtual void m_64(); virtual void m_68(); virtual void m_6C();
    virtual void m_70(); virtual void m_74(); virtual void m_78(); virtual void m_7C();
    virtual void m_80(); virtual void m_84(); virtual void m_88(); 
    virtual int V_8C(float x, float y, float z, float r, int a, int b);   // +0x8C
    virtual void m_90(); virtual void m_94();
    virtual int V_98(float x, float y, float z, int a);   // +0x98
    virtual void m_9C();
    virtual int V_A0(int a, int b);   // +0xA0

    C_vt61CE24* unit_04;             // +0x04
    char pad_08[0x28 - 8];
    int field_28;                    // +0x28 current target (-1 none)
    char pad_2c[0x9c - 0x2c];
    int* arr_9c;                     // +0x9C ids seen
    int num_a0;                      // +0xA0
    char pad_a4[4];
    int max_a8;                      // +0xA8
    char pad_ac[0x1a0 - 0xac];
    float home_x_1a0;                // +0x1A0 home point
    float home_y_1a4;                // +0x1A4

    int Notify_417A40(S629E10Notify* n, unsigned long t);   // base slot 53
    void F_419700(unsigned long t);
    int Notify_5841C0(S629E10Notify* n, unsigned long t);
    int Update_584300(int a1);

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

// 0x5841C0 — slot 53 (notify): 0x1F4 with no count re-arms the timer
// (0x419700) and returns 4, else records the caller, flags the unit
// (slot +0x108) and re-runs slot +0xA0, returning 3; 0x20F returns 2; the
// rest go to the base handler 0x417A40.
MATCH_FUNC(0x5841C0)
int C_vt629E10::Notify_5841C0(S629E10Notify* n, unsigned long t)
{
    switch (n->type_8) {
    case 0x1f4:
        if (n->p2_10 <= 0) {
            F_419700(t);
            return 4;
        }
        AddUnique(n->caller_0);
        unit_04->SetByte_52BC90(1);
        V_A0(1, -1);
        return 3;
    case 0x20f:
        return 2;
    }
    return Notify_417A40(n, t);
}
// 0x584300 — slot 54 (update). Class 0x3B units (not type 0x2C0) that are
// idle with no target and whose owner passes 0x48F970 head for the nearest
// object of kind 0x52 / 0x6D / 0x34 (by the owner's counters at +0xA18 /
// +0xA4E / +0xFB8). Others pick a target through slot +0x3C and step 3x the
// unit's range away from it (slot +0x98); with none, 1 in 7 ticks wander
// back toward the home point (+0x1A0) or jitter around it (slot +0x8C).
// The step-away offset goes through named locals (sx/sy): inline -(a) + u
// folds into fsubr, the original keeps fchs; fadd.
struct T584300Found { char pad_00[0x38]; float x_38, y_3c, z_40; };
class T584300Finder {
public:
    T584300Found* Find_49A920(int kind, float x, float y, int a, int b, int c);
    T584300Found* Find_49AAD0(int kind, float x, float y, int a, int b, int c);
};
class T584300World { public: T584300Found* Get_5EA420(int id); };
class T584300Owner {
public:
    int F_48F970();
    char pad_00[0x78];
    T584300Finder* finder_78;        // +0x78
    char pad_7c[0x8c - 0x7c];
    T584300World* world_8c;          // +0x8C
    char pad_90[0xa18 - 0x90];
    short count_a18;                 // +0xA18
    char pad_a1a[0xa4e - 0xa1a];
    short count_a4e;                 // +0xA4E
    char pad_a50[0xfb8 - 0xa50];
    short count_fb8;                 // +0xFB8
};
struct T584300Type { char pad_00[0x10]; short id_10; char pad_12[4]; short class_16; };
extern "C" int __cdecl rand_5FCA45();
MATCH_FUNC(0x584300)
int C_vt629E10::Update_584300(int a1)
{
    if (((T584300Type*)unit_04->field_08)->class_16 == 0x3b) {
        if (((T584300Type*)unit_04->field_08)->id_10 != 0x2c0 && !unit_04->field_20 && field_28 == -1
            && ((T584300Owner*)unit_04->field_0C)->F_48F970()) {
            T584300Owner* o = (T584300Owner*)unit_04->field_0C;
            T584300Found* r;
            if (o->count_a18 > 0)
                r = o->finder_78->Find_49A920(0x52, unit_04->field_38, unit_04->field_3C, 1, 2, 0);
            else if (o->count_a4e > 0)
                r = o->finder_78->Find_49A920(0x6d, unit_04->field_38, unit_04->field_3C, 1, 2, 0);
            else if (o->count_fb8 > 0)
                r = o->finder_78->Find_49AAD0(0x34, unit_04->field_38, unit_04->field_3C, 1, 2, 0);
            else
                return 5;
            if (r)
                unit_04->Order_408370(r, r->x_38, r->y_3c, r->z_40, 0, 3);
        }
    } else {
        int id = V_3C(-1, -1, -1, -1, -1, 0);
        if (id != -1) {
            T584300Found* obj = ((T584300Owner*)unit_04->field_0C)->world_8c->Get_5EA420(id);
            if (obj) {
                float r = (float)unit_04->Get_48E2D0() * 3.0f;
                float dx = obj->x_38 - unit_04->field_38;
                float dy = obj->y_3c - unit_04->field_3C;
                float len = (float)sqrt(dy * dy + dx * dx);
                float sx = -(dx / len * r);   // a named step keeps fchs; fadd
                float sy = -(dy / len * r);
                V_98(sx + unit_04->field_38, sy + unit_04->field_3C, unit_04->field_40, 1);
                return 6;
            }
        } else if (rand_5FCA45() % 7 == 0) {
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
    }
    return 5;
}
#endif
