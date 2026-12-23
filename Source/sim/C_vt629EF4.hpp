// TribeBoarUnitAIModule — vtable class 0x629EF4; layout promoted from the TU-local view TribeBoarUnitAIModule
// (sim/C_vt629EF4.cpp) by the S6 structure pass.
#pragma once

#include "Function.hpp"

class RGE_Action_Object;
struct S629EF4Notify;   // sim/C_vt629EF4.cpp

// vtable 0x629EF4 (was C_vt629EF4)
class TribeBoarUnitAIModule {
public:
    virtual void m_00(); virtual void m_04(); virtual void m_08(); virtual void m_0C();
    virtual void m_10(); virtual void m_14(); virtual void m_18(); virtual void m_1C();
    virtual void m_20(); virtual void m_24(); virtual void m_28(); virtual void m_2C();
    virtual void m_30(); virtual void m_34();
    virtual int V_38(float* a);                                      // +0x38
    virtual void m_3C(); virtual void m_40(); virtual void m_44(); virtual void m_48(); virtual void m_4C();
    virtual void m_50(); virtual void m_54();
    virtual int V_58(int id, int f);                              // +0x58
    virtual void m_5C();
    virtual void m_60(); virtual void m_64(); virtual void m_68(); virtual void m_6C();
    virtual void m_70(); virtual void m_74(); virtual void m_78(); virtual void m_7C();
    virtual void m_80(); virtual void m_84(); virtual void m_88();
    virtual int V_8C(float x, float y, float z, float r, int a, int b);   // +0x8C

    RGE_Action_Object* unit_04;             // +0x04
    char pad_08[PAD(0x30 - 8, 48)];
    int field_30;                    // +0x30
    char pad_34[PAD(0x9c - 0x34, 116)];
    int* arr_9c;                     // +0x9C ids seen
    int num_a0;                      // +0xA0
    char pad_a4[4];
    int max_a8;                      // +0xA8
    char pad_ac[PAD(0x1a0 - 0xac, 260)];
    float home_x_1a0;                // +0x1A0 home point
    float home_y_1a4;                // +0x1A4
    char pad_1a8[0x1ac - 0x1a8];     // sizeof 0x1AC: new(0x1AC) before the ctor 0x584580 in 0x535EE0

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
