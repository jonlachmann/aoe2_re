// TribePreyUnitAIModule — vtable class 0x629E10; layout promoted from the TU-local view TribePreyUnitAIModule
// (sim/C_vt629E10.cpp) by the S6 structure pass.
#pragma once

#include "Function.hpp"

class RGE_Action_Object;
struct S629E10Notify;   // sim/C_vt629E10.cpp

// vtable 0x629E10 (was C_vt629E10)
class TribePreyUnitAIModule {
public:
    virtual void m_00(); virtual void m_04(); virtual void m_08(); virtual void m_0C();
    virtual void m_10(); virtual void m_14(); virtual void m_18(); virtual void m_1C();
    virtual void m_20(); virtual void m_24(); virtual void m_28(); virtual void m_2C();
    virtual void m_30(); virtual void m_34(); virtual void m_38(); 
    virtual int V_3C(int a, int b, int c, int d, int e, int* f);   // +0x3C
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

    RGE_Action_Object* unit_04;             // +0x04
    char pad_08[PAD(0x28 - 8, 40)];
    int target_28;                    // +0x28 current target (-1 none)
    char pad_2c[PAD(0x9c - 0x2c, 124)];
    int* arr_9c;                     // +0x9C ids seen
    int num_a0;                      // +0xA0
    char pad_a4[4];
    int max_a8;                      // +0xA8
    char pad_ac[PAD(0x1a0 - 0xac, 260)];
    float home_x_1a0;                // +0x1A0 home point
    float home_y_1a4;                // +0x1A4
    char pad_1a8[0x1ac - 0x1a8];     // sizeof 0x1AC: new(0x1AC) before the ctor 0x583FA0 in 0x535EE0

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
