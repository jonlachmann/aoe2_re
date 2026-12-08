// C_vt629FD8 — AI expert-family class (vtable 0x629FD8, base C_cluster_411D20).
#include "C_cluster_411D20.hpp"

#ifndef MATCHED_NATIVE
class C_vt629FD8_584870 : public C_cluster_411D20 {
public:
    C_vt629FD8_584870(int a, int b);
    virtual void vslot_00();
};

// 0x584870 — C_vt629FD8 constructor: 18-entry type table.
MATCH_FUNC(0x584870)
C_vt629FD8_584870::C_vt629FD8_584870(int a, int b) : C_cluster_411D20(a, b)
{
    count_164 = 0x12;
    types_160 = new int[0x12];
    if (types_160) {
        types_160[0] = 4;
        types_160[1] = 0;
        types_160[2] = 0x1a;
        types_160[3] = 0x18;
        types_160[4] = 6;
        types_160[5] = 0x19;
        types_160[6] = 0xc;
        types_160[7] = 0x23;
        types_160[8] = 0x17;
        types_160[9] = 0x24;
        types_160[10] = 0x1c;
        types_160[11] = 0x2c;
        types_160[12] = 0x2e;
        types_160[13] = 0x2d;
        types_160[14] = 0x32;
        types_160[15] = 0x38;
        types_160[16] = 0x39;
        types_160[17] = 9;
    }
    f169 = 0;
    period_13c = 0x1770;
    ResetTimer_416E60();
    f1a0 = 0;
}
#endif

// 0x584B90 — slot 54: re-arm the 6 s timer, then pick a target of type 4
// (any type when none) through slot +0x3C; the allowed range is the unit
// type's +0x2C scaled by game mode (3: 1/2, 4 / fallback: 1/3;
// negative = unlimited). In range: order it (slot +0x58), keep +0x1A0, 6;
// else 5.
#ifndef MATCHED_NATIVE
#include "app/C_vt61CE24.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
struct T584B90Type { char pad_00[0x2c]; float f2c; };
class C_vt629FD8 {
public:
    virtual void m_00(); virtual void m_04(); virtual void m_08(); virtual void m_0C();
    virtual void m_10(); virtual void m_14(); virtual void m_18(); virtual void m_1C();
    virtual void m_20(); virtual void m_24(); virtual void m_28(); virtual void m_2C();
    virtual void m_30(); virtual void m_34(); virtual void m_38();
    virtual int V_3C(int a, int b, int c, int d, int e, int f);   // +0x3C
    virtual void m_40(); virtual void m_44(); virtual void m_48(); virtual void m_4C();
    virtual void m_50(); virtual void m_54();
    virtual int V_58(int id, int f);   // +0x58

    C_vt61CE24* unit_04;             // +0x04
    char pad_08[0x13c - 8];
    int period_13c;                  // +0x13C
    char pad_140[0x1a0 - 0x140];
    int f1a0;                        // +0x1A0

    void ResetTimer_416E60();
    void* Lookup_419790(int id);
    int Update_584B90(int a1);
};
MATCH_FUNC(0x584B90)
int C_vt629FD8::Update_584B90(int a1)
{
    period_13c = 0x1770;
    ResetTimer_416E60();
    int saved = f1a0;
    float range = -1.0f;
    int id = V_3C(4, 2, 2, -1, -1, 0);
    switch (g_6645c4->Get9BE_4219E0()) {
    case 4:
        range = ((T584B90Type*)unit_04->field_08)->f2c * 0.33333334f;
        break;
    case 3:
        range = ((T584B90Type*)unit_04->field_08)->f2c * 0.5f;
        break;
    }
    if (id < 0) {
        id = V_3C(-1, 2, 2, -1, -1, 0);
        range = ((T584B90Type*)unit_04->field_08)->f2c * 0.33333334f;
    }
    void* obj = Lookup_419790(id);
    if (id != -1 && obj) {
        if (range < 0.0f || unit_04->Dist_52B460(obj) <= range) {
            V_58(id, 0);
            f1a0 = saved;
            return 6;
        }
    }
    return 5;
}
#endif
