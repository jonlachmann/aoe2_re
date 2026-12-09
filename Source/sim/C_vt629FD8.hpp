// C_vt629FD8 — vtable class 0x629FD8; layout promoted from the TU-local view C_vt629FD8
// (sim/C_vt629FD8.cpp) by the S6 structure pass.
#pragma once

#include "Function.hpp"

class C_vt61CE24;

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
