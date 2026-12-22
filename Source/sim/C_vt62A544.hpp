// TribeSoldierUnitAIModule — vtable class 0x62A544; layout promoted from the TU-local view TribeSoldierUnitAIModule
// (sim/C_vt629EF4.cpp) by the S6 structure pass.
#pragma once

#include "Function.hpp"

class T62A544U;   // sim/C_vt629EF4.cpp
class TPtList_4A6E60;   // ui/C_cluster_494560.hpp
struct S62A544Notify;   // sim/C_vt629EF4.cpp

#include "app/C_vt61CE24.hpp"   // folded: S4153Vec, S417A40Pt, S418930Pt, S62A544Pt, Pos55E710, Pt565B80, Int568DA0, T57C830Pt
// vtable 0x62A544 (was C_vt62A544)
class TribeSoldierUnitAIModule {
public:
    virtual void m_00(); virtual void m_04(); virtual void m_08(); virtual void m_0C();
    virtual void V_10(int a, int b, int c, int d, float e, float f, float g, float h, int i, int j, int k);   // +0x10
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
    int order_28;                    // +0x28 current order
    int field_2c;                    // +0x2C
    int field_30;                    // +0x30
    int field_34;                    // +0x34
    char pad_38[4];
    float field_3c, field_40, field_44, field_48; // +0x3C target x/y/z, range (UnitAIModule tx_3c..range_48; x87 in 0x4153F0, -1.0f/2.0f in ctor 0x411D20)
    char pad_4c[0x169 - 0x4c];
    char f169;                       // +0x169
    char pad_16a[2];
    float hx_16c, hy_170;            // +0x16C home point
    char pad_174[4];
    unsigned char f178;              // +0x178
    char pad_179[3];
    int f17c;                        // +0x17C
    TPtList_4A6E60* path_180;        // +0x180
    char pad_184[0x19c - 0x184];
    void* events_19C;                // +0x19C (UnitAIModule S413Ent*); sizeof 0x1A0: new(0x1A0) before the ctor in the 0x535EE0 unit-AI factory

    int Notify_417A40(S62A544Notify* n, unsigned long t);   // base slot 53
    int TargetType_412C10();
    int F_413810(Point3i p);
    void F_4174F0();
    int F_419810();
    void F_419820();
    int F_419850();
    void F_419980();
    int CanTarget_587A20(T62A544U* o);   // slot +0x4C
    int Nearest_587D20();
    int Notify_587DC0(S62A544Notify* n, unsigned long t);
    int Update_588090(int a1);
};
