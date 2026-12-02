// C_tpnl_tim — in-game timer/clock panel (tpnl_tim). Idle tick at 0x5ACC70.
#include "Function.hpp"

#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
#endif

class C_tpnl_tim_Child {
public:
    virtual void v_000();
    virtual void v_004();
    virtual void v_008();
    virtual void v_00c();
    virtual void v_010();
    virtual void v_014();
    virtual void v_018();
    virtual void v_01c();
    virtual void v_020(int a);
};

struct C_tpnl_tim_Clock {
    char pad_00[0x10];
    unsigned long field_10;        // +0x10 elapsed game time (ms)
    char pad_14[0x210 - 0x14];
    float field_210;               // +0x210
};

struct C_tpnl_tim_Player {
    char pad_00[0x9c];
    int field_9c;                  // +0x9C
    char pad_a0[0x166c - 0xa0];
    float field_166c;              // +0x166C
    float field_1670;              // +0x1670
};

class C_tpnl_tim_App {
public:
    int M_422290(int a, int* out);
};
extern C_tpnl_tim_App* g_tpnl_tim_6645C4;

class C_tpnl_tim {
public:
    virtual void v_000();
    virtual void v_004();
    virtual void v_008();
    virtual void v_00c();
    virtual void v_010();
    virtual void v_014();
    virtual void v_018();
    virtual void v_01c();
    virtual void v_020(int a);
    char pad_04[0x40 - 0x04];
    C_tpnl_tim_Child* field_40;    // +0x40
    char pad_44[0x104 - 0x44];
    int field_104;                 // +0x104 display mode
    char pad_108[0x118 - 0x108];
    C_tpnl_tim_Clock* field_118;   // +0x118
    C_tpnl_tim_Player* field_11c;  // +0x11C
    unsigned long field_120;       // +0x120 start time
    int field_124;                 // +0x124 current value
    int field_128;                 // +0x128 shown value
    void Base_4A1160();
    int HandleIdle_5ACC70();
};
#include "sim/S5AGetBulk.hpp"

// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td5ac410 {
public:
    void Other_5ac410();
};
class Sd5AC3F0 {
public:
    Sd5AC3F0* D_5AC3F0(int flags);
};
MATCH_FUNC(0x5AC3F0)
Sd5AC3F0* Sd5AC3F0::D_5AC3F0(int flags)
{
    ((Td5ac410*)this)->Other_5ac410();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

MATCH_FUNC(0x5AC760)
int S5AGetBulk::Get_5AC760()
{
    return *(int*)((char*)this + 0x104);
}

// 0x5ACC70 — tpnl_tim idle tick: base idle, compute the value for the mode
// (+0x104) into +0x124, and redraw self and +0x40 when it changed.
MATCH_FUNC(0x5ACC70)
int C_tpnl_tim::HandleIdle_5ACC70()
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    Base_4A1160();
    switch (field_104)
    {
    case 0:
        return 0;
    case 1:
        field_124 = (timeGetTime() - field_120) / 1000;
        break;
    case 2:
        field_124 = field_118->field_10 / 1000;
        break;
    case 3:
        field_124 = (int)field_118->field_210;
        break;
    case 4:
        if (field_11c)
        {
            int v;
            g_tpnl_tim_6645C4->M_422290(field_11c->field_9c, &v);
            field_124 = v;
        }
        else
            field_124 = 0;
        break;
    case 5:
        if (field_11c && field_11c->field_1670 != -1.0f)
            field_124 = (int)field_11c->field_1670;
        else
            field_124 = 0;
        break;
    case 6:
        if (field_11c && field_11c->field_166c != -1.0f)
            field_124 = (int)field_11c->field_166c;
        else
            field_124 = 0;
        break;
    }
    if (field_124 != field_128)
    {
        v_020(1);
        field_40->v_020(1);
        field_128 = field_124;
    }
    return 0;
#endif
}
