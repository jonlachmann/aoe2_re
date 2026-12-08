// C_vt62C47C — bodies moved out of free_sim.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "sim/C_vt61C9D4.hpp"
#include <math.h>


// 0x5C0BA0 — tail-call forwarder to 0x4CE010.
extern void sub_4CE010();

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td5c0ba0 {
public:
    void Other_5c0ba0();
};
class Sd5C0B80 {
public:
    Sd5C0B80* D_5C0B80(int flags);
};
MATCH_FUNC(0x5C0B80)
Sd5C0B80* Sd5C0B80::D_5C0B80(int flags)
{
    ((Td5c0ba0*)this)->Other_5c0ba0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x5C0BA0)
void __cdecl sub_5C0BA0()
{
    sub_4CE010();
}

// The 0x62C47C object (ctor 0x5C0AA0 over base 0x4CD4D0): per-player tables
// for 16 players, reset by the helpers below. Raw-offset view.
// Player view for 0x5C2100 / 0x5C21F0 (TRIBE player C_vt62B5A0 fields).
class T5C2100Tech { public: void M_591290(); };
struct T5C21F0Obj { char pad_00[0x5a]; char b_5a; char b_5b; };
struct T5C21F0Attr { char pad_00[0xc0]; float f_c0; };
class T5C2100Player {
public:
    char pad_00[0x70];
    int count_70;                 // +0x70
    T5C21F0Obj** objs_74;         // +0x74
    char pad_78[0x9c - 0x78];
    int id_9c;                    // +0x9C
    char pad_a0[8];
    T5C21F0Attr* attr_a8;         // +0xA8
    char pad_ac[0x102c - 0xac];
    T5C2100Tech* tech_102c;       // +0x102C
    void Tech_59FAD0(int a1, char flag);
    void M_59FB00(int a);
};
class T5C2100World {
public:
    char pad_00[0x48];
    short count_48;               // +0x48
    char pad_4a[2];
    T5C2100Player** players_4c;   // +0x4C
    void* GetObject_5EA420(int id);
};

class C_vt62C47C_Tables {
public:
    char pad_0000[8];
    T5C2100World* world_08;       // +0x08
    char pad_000c[0x18f0 - 0xc];
    int kind_18f0[16];            // +0x18F0
    int flag_1930[16];            // +0x1930
    int id_1970[16];              // +0x1970
    int f19b0[16];                // +0x19B0
    char pad_19f0[4];
    int limits_19f4[16][6];       // +0x19F4
    int f1b74;                    // +0x1B74
    int f1b78[5];                 // +0x1B78
    int f1b8c[0xb40];             // +0x1B8C
    int f488c[16][16];            // +0x488C
    int f4c8c[16];                // +0x4C8C
    int f4ccc;                    // +0x4CCC 0/1 flag (0x5C1360 / 0x5C1390)
    char pad_4cd0[0x4cd8 - 0x4cd0];
    int f4cd8[16][20];            // +0x4CD8
    int f51d8[3];                 // +0x51D8 (0x5C1810)
    int f51e4[16];                // +0x51E4
    int f5224;                    // +0x5224 (0x5C13A0 / 0x5C13C0)
    int f5228;                    // +0x5228 (0x5C13D0 / 0x5C13E0)
    int f522c;                    // +0x522C (0x5C13F0 / 0x5C1400)
    int f5230[16];                // +0x5230
    int f5270[16][30];            // +0x5270
    int f59f0[16];                // +0x59F0
    int f5a30[16][30];            // +0x5A30
    int f61b0[16];                // +0x61B0

    void* GetObject_5C20E0(int id);
    void Init_5C1270();
    void Clear_5C12F0();
    void Reset_5C1440();
    void Set_5C14A0(int a, int b, int v);
    int Add_5C1630(int p, int v);
    int Add_5C1680(int p, int v);
    int Add_5C16D0(int p, int v);
    void Clr_5C1720(int p);
    void Clr_5C1770(int p);
    void Clr_5C17C0(int p);
    int Get_5C1850(int p, int i);
    int Get_5C1890(int p, int i);
    int Get_5C18D0(int p, int i);
    void Set_5C1610(int index, int v);
    void Set_5C1810(int index, int v);
    void Set_5C1830(int index, int v);
    void M_5C2100();
    void M_5C21F0(T5C2100Player* p);
    // raw-offset accessors (0x5C1360..0x5C1A40)
    int Set_5C1360(int value);
    void M_5C13A0(int v);
    void Init_5C1480();
    int Get_5C14E0(int a2, int a3);
    void Set_5C1510(int index, int value);
    void Set_5C1530(int index, int value);
    void Set_5C1550(int index, int value);
    void Set_5C1570(int index, int value);
    void SetFlag_5C1590(int on);
    int Get_5C1910(int index);
    int Get_5C1930(int index);
    int Get_5C1950(int index);
    int Get_5C1970(int index);
    int Get_5C1990(int index);
    int Get_5C19B0(int index);
    int Get_5C1A20(int index);
    int Get_5C1A30(int index);
    int Get_5C1A40(int index);
};

// 0x5C1270 — per-player defaults (limits 100/200/200/200/100, ids 1..16).
MATCH_FUNC(0x5C1270)
void C_vt62C47C_Tables::Init_5C1270()
{
    for (int i = 0; i < 16; i++) {
        int* l = limits_19f4[i];
        for (int j = 0; j < 6; j++)
            l[j] = 0;
        f19b0[i] = 0;
        l[0] = 100;
        l[1] = 200;
        l[2] = 200;
        l[3] = 200;
        l[4] = 100;
        l[5] = 0;
        flag_1930[i] = 0;
        id_1970[i] = i + 1;
        kind_18f0[i] = 4;
        f4c8c[i] = 0;
        f51e4[i] = 0;
    }
    flag_1930[0] = 1;
}

// 0x5C12F0 — clear the per-player id tables to -1.
MATCH_FUNC(0x5C12F0)
void C_vt62C47C_Tables::Clear_5C12F0()
{
    for (int i = 0; i < 16; i++) {
        f5230[i] = 0;
        f59f0[i] = 0;
        f61b0[i] = 0;
        int j;
        for (j = 0; j < 30; j++)
            f5270[i][j] = -1;
        for (j = 0; j < 30; j++)
            f5a30[i][j] = -1;
        for (j = 0; j < 20; j++)
            f4cd8[i][j] = -1;
    }
}

MATCH_FUNC(0x5C1360)
int C_vt62C47C_Tables::Set_5C1360(int value)
{
    int result = value;
    if (result < 0)
        result = 0;
    else if (result > 1)
        result = 1;
    return *(int*)((char*)this + 0x4ccc) = result;
}

#include "sim/S5CGetBulk.hpp"
MATCH_FUNC(0x5C1390)
int S5CGetBulk::Get_5C1390()
{
    return *(int*)((char*)this + 0x4ccc);
}

// sub_5C13A0 (VA 0x5C13A0) - member: +0x5224 = arg; also sets the +0xc
// byte to 1 unless the arg is 4.

MATCH_FUNC(0x5C13A0)
void C_vt62C47C_Tables::M_5C13A0(int v)
{
    *(int*)((char*)this + 0x5224) = v;
    if (v != 4)
        *(unsigned char*)((char*)this + 0xc) = 1;
}

MATCH_FUNC(0x5C13C0)
int S5CGetBulk::Get_5C13C0()
{
    return *(int*)((char*)this + 0x5224);
}

#include "sim/S5CSetBulk.hpp"
MATCH_FUNC(0x5C13D0)
void S5CSetBulk::SetInt_5C13D0(int v)
{
    *(int*)((char*)this + 0x5228) = v;
}

MATCH_FUNC(0x5C13E0)
int S5CGetBulk::Get_5C13E0()
{
    return *(int*)((char*)this + 0x5228);
}

MATCH_FUNC(0x5C13F0)
void S5CSetBulk::SetInt_5C13F0(int v)
{
    *(int*)((char*)this + 0x522c) = v;
}

MATCH_FUNC(0x5C1400)
int S5CGetBulk::Get_5C1400()
{
    return *(int*)((char*)this + 0x522c);
}

// 0x5C1440 — reset the 0xB40-entry table at +0x1B8C.
MATCH_FUNC(0x5C1440)
void C_vt62C47C_Tables::Reset_5C1440()
{
    f1b74 = 1;
    f1b78[0] = 0;
    f1b78[1] = 0;
    f1b78[2] = 0;
    f1b78[3] = 0;
    f1b78[4] = 0;
    for (int i = 0; i < 0xb40; i++)
        f1b8c[i] = 0;
}


MATCH_FUNC(0x5C1480)
void C_vt62C47C_Tables::Init_5C1480()
{
    for (int i = 0; i < 0x100; ++i)
        ((int*)this)[(0x488c / 4) + i] = 3;
}

// 0x5C14A0 — set the +0x488C 16x16 relation cell (values 0/1/3 only).
MATCH_FUNC(0x5C14A0)
void C_vt62C47C_Tables::Set_5C14A0(int a, int b, int v)
{
    if (v == 1 || v == 3 || v == 0) {
        if (a >= 0 && a < 16 && b >= 0 && b < 16)
            f488c[a][b] = v;
    }
}
// 0x5C14E0 — 16x16 bounded table, row-major.

MATCH_FUNC(0x5C14E0)
int C_vt62C47C_Tables::Get_5C14E0(int a2, int a3)
{
    if (a2 < 0 || a2 >= 0x10 || a3 < 0 || a3 >= 0x10)
        return -1;
    else
        return ((int*)((char*)this + 0x488c))[16 * a2 + a3];
}

MATCH_FUNC(0x5C1510)
void C_vt62C47C_Tables::Set_5C1510(int index, int value)
{
    if (index >= 0 && index < 0x10)
        *(int*)((char*)this + 0x19f4 + index * 24) = value;
}

MATCH_FUNC(0x5C1530)
void C_vt62C47C_Tables::Set_5C1530(int index, int value)
{
    if (index >= 0 && index < 0x10)
        *(int*)((char*)this + 0x19f8 + index * 24) = value;
}

MATCH_FUNC(0x5C1550)
void C_vt62C47C_Tables::Set_5C1550(int index, int value)
{
    if (index >= 0 && index < 0x10)
        *(int*)((char*)this + 0x19fc + index * 24) = value;
}

MATCH_FUNC(0x5C1570)
void C_vt62C47C_Tables::Set_5C1570(int index, int value)
{
    if (index >= 0 && index < 0x10)
        *(int*)((char*)this + 0x1a00 + index * 24) = value;
}

// 0x5C1590 — set the +0x1B74 flag to 0/1 and mirror it into the +0x0C byte
// (folded setter 0x54ADD0).
MATCH_FUNC(0x5C1590)
void C_vt62C47C_Tables::SetFlag_5C1590(int on)
{
    if (on) {
        f1b74 = 1;
        ((C_vt61C9D4*)this)->SetByte_54ADD0(1);
    } else {
        f1b74 = 0;
        ((C_vt61C9D4*)this)->SetByte_54ADD0(0);
    }
}

MATCH_FUNC(0x5C15C0)
void S5CSetBulk::SetInt_5C15C0(int v)
{
    *(int*)((char*)this + 0x1b78) = v;
}

MATCH_FUNC(0x5C15D0)
void S5CSetBulk::SetInt_5C15D0(int v)
{
    *(int*)((char*)this + 0x1b7c) = v;
}

MATCH_FUNC(0x5C15E0)
void S5CSetBulk::SetInt_5C15E0(int v)
{
    *(int*)((char*)this + 0x1b80) = v;
}

MATCH_FUNC(0x5C15F0)
void S5CSetBulk::SetInt_5C15F0(int v)
{
    *(int*)((char*)this + 0x1b84) = v;
}

MATCH_FUNC(0x5C1600)
void S5CSetBulk::SetInt_5C1600(int v)
{
    *(int*)((char*)this + 0x1b88) = v;
}

// 0x5C1610 / 0x5C1810 / 0x5C1830 — per-player setters on the +0x4C8C /
// +0x51D8 / +0x51E4 tables.
MATCH_FUNC(0x5C1610)
void C_vt62C47C_Tables::Set_5C1610(int index, int v)
{
    f4c8c[index] = v;
}

// 0x5C1630..0x5C18D0 — append / clear / get on the three per-player id lists.
MATCH_FUNC(0x5C1630)
int C_vt62C47C_Tables::Add_5C1630(int p, int v)
{
    if (p >= 0 && p < 16 && f5230[p] < 30) {
        f5270[p][f5230[p]] = v;
        f5230[p]++;
        return 1;
    }
    return 0;
}
MATCH_FUNC(0x5C1680)
int C_vt62C47C_Tables::Add_5C1680(int p, int v)
{
    if (p >= 0 && p < 16 && f59f0[p] < 30) {
        f5a30[p][f59f0[p]] = v;
        f59f0[p]++;
        return 1;
    }
    return 0;
}
MATCH_FUNC(0x5C16D0)
int C_vt62C47C_Tables::Add_5C16D0(int p, int v)
{
    if (p >= 0 && p < 16 && f61b0[p] < 20) {
        f4cd8[p][f61b0[p]] = v;
        f61b0[p]++;
        return 1;
    }
    return 0;
}
MATCH_FUNC(0x5C1720)
void C_vt62C47C_Tables::Clr_5C1720(int p)
{
    if (p >= 0 && p < 16) {
        for (int i = 0; i < f5230[p]; i++)
            f5270[p][i] = -1;
        f5230[p] = 0;
    }
}
MATCH_FUNC(0x5C1770)
void C_vt62C47C_Tables::Clr_5C1770(int p)
{
    if (p >= 0 && p < 16) {
        for (int i = 0; i < f59f0[p]; i++)
            f5a30[p][i] = -1;
        f59f0[p] = 0;
    }
}
MATCH_FUNC(0x5C17C0)
void C_vt62C47C_Tables::Clr_5C17C0(int p)
{
    if (p >= 0 && p < 16) {
        for (int i = 0; i < f61b0[p]; i++)
            f4cd8[p][i] = -1;
        f61b0[p] = 0;
    }
}
MATCH_FUNC(0x5C1810)
void C_vt62C47C_Tables::Set_5C1810(int index, int v)
{
    f51d8[index] = v;
}

MATCH_FUNC(0x5C1830)
void C_vt62C47C_Tables::Set_5C1830(int index, int v)
{
    f51e4[index] = v;
}

MATCH_FUNC(0x5C1850)
int C_vt62C47C_Tables::Get_5C1850(int p, int i)
{
    if (p >= 0 && p < 16 && i < f5230[p])
        return f5270[p][i];
    return -1;
}
MATCH_FUNC(0x5C1890)
int C_vt62C47C_Tables::Get_5C1890(int p, int i)
{
    if (p >= 0 && p < 16 && i < f59f0[p])
        return f5a30[p][i];
    return -1;
}
MATCH_FUNC(0x5C18D0)
int C_vt62C47C_Tables::Get_5C18D0(int p, int i)
{
    if (p >= 0 && p < 16 && i < f61b0[p])
        return f4cd8[p][i];
    return -1;
}
MATCH_FUNC(0x5C1910)
int C_vt62C47C_Tables::Get_5C1910(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x1a08 + index * 24);
}

MATCH_FUNC(0x5C1930)
int C_vt62C47C_Tables::Get_5C1930(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x1a04 + index * 24);
}

MATCH_FUNC(0x5C1950)
int C_vt62C47C_Tables::Get_5C1950(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x19f4 + index * 24);
}

MATCH_FUNC(0x5C1970)
int C_vt62C47C_Tables::Get_5C1970(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x19f8 + index * 24);
}

MATCH_FUNC(0x5C1990)
int C_vt62C47C_Tables::Get_5C1990(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x19fc + index * 24);
}

MATCH_FUNC(0x5C19B0)
int C_vt62C47C_Tables::Get_5C19B0(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x1a00 + index * 24);
}

#include "sim/S5CGetBulk.hpp"
MATCH_FUNC(0x5C19D0)
int S5CGetBulk::Get_5C19D0()
{
    return *(int*)((char*)this + 0x1b74);
}

MATCH_FUNC(0x5C19E0)
int S5CGetBulk::Get_5C19E0()
{
    return *(int*)((char*)this + 0x1b7c);
}

MATCH_FUNC(0x5C19F0)
int S5CGetBulk::Get_5C19F0()
{
    return *(int*)((char*)this + 0x1b84);
}

MATCH_FUNC(0x5C1A20)
int C_vt62C47C_Tables::Get_5C1A20(int index)
{
    return *(int*)((char*)this + 0x4c8c + index * 4);
}

MATCH_FUNC(0x5C1A30)
int C_vt62C47C_Tables::Get_5C1A30(int index)
{
    return *(int*)((char*)this + 0x51d8 + index * 4);
}

MATCH_FUNC(0x5C1A40)
int C_vt62C47C_Tables::Get_5C1A40(int index)
{
    return *(int*)((char*)this + 0x51e4 + index * 4);
}

// 0x5C20E0 — world object by 1-based id (0 = none).
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5C20E0)
void* C_vt62C47C_Tables::GetObject_5C20E0(int id)
{
    void* r = 0;
    if (id > 0)
        r = world_08->GetObject_5EA420(id - 1);
    return r;
}
#endif

// 0x5C2100 — apply the +0x5270 lists to every player (tech 0x59FAD0, off).
MATCH_FUNC(0x5C2100)
void C_vt62C47C_Tables::M_5C2100()
{
    if (!world_08)
        return;
    for (int i = 1; i < world_08->count_48; i++) {
        T5C2100Player* p = world_08->players_4c[i];
        int k = i - 1;
        if (p) {
            for (int j = 0; j < f5230[k]; j++)
                p->Tech_59FAD0(f5270[k][j], 0);
        }
    }
}
// 0x5C21F0 — apply one player's lists: techs, then +0x5A30/+0x4CD8 object
// types enabled (+0x5B=1, +0x5A=0; type 0x6D sets attr +0xC0 = 1.0), the
// tech refresh 0x591290 and the civ-style 0x59FB00 unless game mode 7.
MATCH_FUNC(0x5C21F0)
void C_vt62C47C_Tables::M_5C21F0(T5C2100Player* p)
{
    int flag = 0;
    if (!p)
        return;
    int idx = p->id_9c - 1;
    if (idx < 0)
        return;
    int i;
    for (i = 0; i < f5230[idx]; i++)
        p->Tech_59FAD0(f5270[idx][i], 0);
    for (i = 0; i < f59f0[idx]; i++) {
        int t = f5a30[idx][i];
        if (t >= 0 && t < p->count_70 && p->objs_74[t]) {
            p->objs_74[t]->b_5b = 1;
            p->objs_74[t]->b_5a = 0;
        }
    }
    for (i = 0; i < f61b0[idx]; i++) {
        int t = f4cd8[idx][i];
        if (t >= 0 && t < p->count_70 && p->objs_74[t]) {
            if (t == 0x6d)
                flag = 1;
            p->objs_74[t]->b_5b = 1;
            p->objs_74[t]->b_5a = 0;
        }
    }
    p->tech_102c->M_591290();
    if (g_6645c4->field_1D8 != 7) {
        switch (f51e4[idx]) {
        case 1: p->M_59FB00(0x19); break;
        case 2: p->M_59FB00(0x17); break;
        case 3: p->M_59FB00(0x18); break;
        case 4: p->M_59FB00(0x27); break;
        }
    }
    if (flag == 1)
        p->attr_a8->f_c0 = 1.0f;
}

// 0x5C0AA0 — ctor: base 0x4CD4D0, vptr 0x62C47C, then the table resets.
#ifndef MATCHED_NATIVE
class T4CD4D0Base {
public:
    T4CD4D0Base(int a1);
    T4CD4D0Base(int fd, int a2);  // 0x4CD5C0 load ctor
    ~T4CD4D0Base();
    virtual void V0();
    char pad_04[8];
    unsigned char b_0c;           // +0x0C
    char names_0d[16][0x100];     // +0x0D
    char pad_100d[0x18ec - 0x100d];
    float version_18ec;           // +0x18EC
};
class C_vt62C47C_5C0AA0 : public T4CD4D0Base {
public:
    C_vt62C47C_5C0AA0(int a1);
    int kind_18f0[16];            // +0x18F0
    int flag_1930[16];            // +0x1930
    int id_1970[16];              // +0x1970
    int f19b0[16];                // +0x19B0
    char pad_19f0[4];
    int limits_19f4[16][6];       // +0x19F4
    char pad_1b74[0x4ccc - 0x1b74];
    int f4ccc;                    // +0x4CCC
    int pad_4cd0;
    int f4cd4;                    // +0x4CD4
    char pad_4cd8[0x51d8 - 0x4cd8];
    int f51d8[3];                 // +0x51D8
    int f51e4[16];                // +0x51E4
    int f5224;                    // +0x5224
    int f5228;                    // +0x5228
    int f522c;                    // +0x522C
    char pad_5230[0x61f0 - 0x5230];
    int f61f0;                    // +0x61F0
    int f61f4;                    // +0x61F4
    void M_5C1480();
};
MATCH_FUNC(0x5C0AA0)
C_vt62C47C_5C0AA0::C_vt62C47C_5C0AA0(int a1) : T4CD4D0Base(a1)
{
    ((C_vt62C47C_Tables*)this)->Init_5C1270();
    ((C_vt62C47C_Tables*)this)->Reset_5C1440();
    M_5C1480();
    f5224 = 0;
    f5228 = 900;
    f522c = 9000;
    f4ccc = 0;
    f4cd4 = 0;
    int i;
    for (i = 0; i < 3; i++)
        f51d8[i] = 0;
    for (i = 0; i < 16; i++) {
        int* l = limits_19f4[i];
        for (int j = 0; j < 6; j++)
            l[j] = 0;
        f51e4[i] = -1;
    }
    ((C_vt62C47C_Tables*)this)->Clear_5C12F0();
    f61f0 = -1;
    f61f4 = -1;
}

// Same object, load-ctor view (full per-player table layout).
class C_vt62C47C_5C0BB0 : public T4CD4D0Base {
public:
    C_vt62C47C_5C0BB0(int fd, int a2);
    int kind_18f0[16];            // +0x18F0
    int flag_1930[16];            // +0x1930
    int id_1970[16];              // +0x1970
    int f19b0[16];                // +0x19B0
    char pad_19f0[4];
    int limits_19f4[16][6];       // +0x19F4
    int f1b74;                    // +0x1B74
    int f1b78[5];                 // +0x1B78
    int f1b8c[16][0xb4];          // +0x1B8C
    int f488c[16][16];            // +0x488C
    int f4c8c[16];                // +0x4C8C
    int f4ccc;                    // +0x4CCC
    int pad_4cd0;
    int f4cd4;                    // +0x4CD4
    int f4cd8[16][20];            // +0x4CD8
    int f51d8[3];                 // +0x51D8
    int f51e4[16];                // +0x51E4
    int f5224;                    // +0x5224
    int f5228;                    // +0x5228
    int f522c;                    // +0x522C
    int f5230[16];                // +0x5230
    int f5270[16][30];            // +0x5270
    int f59f0[16];                // +0x59F0
    int f5a30[16][30];            // +0x5A30
    int f61b0[16];                // +0x61B0
    int f61f0;                    // +0x61F0
    int f61f4;                    // +0x61F4
    void M_5C1480();
};

// 0x5C0BB0 — load ctor: base 0x4CD5C0(fd, a2), vptr 0x62C47C, table resets,
// then the per-version scenario fields from fd (0x4BE980). 0x5C0D80 is its tail.
extern void __cdecl sub_4BE980(int fd, char* buf, int n);
MATCH_FUNC(0x5C0BB0)
C_vt62C47C_5C0BB0::C_vt62C47C_5C0BB0(int fd, int a2) : T4CD4D0Base(fd, a2)
{
    int tmp = 0;
    int i;
    ((C_vt62C47C_Tables*)this)->Reset_5C1440();
    M_5C1480();
    ((C_vt62C47C_Tables*)this)->Clear_5C12F0();
    f5224 = 0;
    f5228 = 900;
    f522c = 9000;
    f4ccc = 0;
    f4cd4 = 0;
    if (version_18ec <= 1.13f) {
        for (i = 0; i < 16; i++)
            sub_4BE980(fd, names_0d[i], 0x100);
    }
    if (version_18ec > 1.13f) {
        for (i = 0; i < 16; i++) {
            sub_4BE980(fd, (char*)&limits_19f4[i][0], 4);
            sub_4BE980(fd, (char*)&limits_19f4[i][1], 4);
            sub_4BE980(fd, (char*)&limits_19f4[i][2], 4);
            sub_4BE980(fd, (char*)&limits_19f4[i][3], 4);
            if (version_18ec >= 1.17f) {
                sub_4BE980(fd, (char*)&limits_19f4[i][4], 4);
                sub_4BE980(fd, (char*)&limits_19f4[i][5], 4);
            } else {
                limits_19f4[i][4] = 100;
                limits_19f4[i][5] = 0;
            }
        }
    } else {
        for (i = 0; i < 16; i++) {
            sub_4BE980(fd, (char*)&f19b0[i], 4);
            sub_4BE980(fd, (char*)&limits_19f4[i][0], 4);
            sub_4BE980(fd, (char*)&limits_19f4[i][1], 4);
            sub_4BE980(fd, (char*)&limits_19f4[i][2], 4);
            sub_4BE980(fd, (char*)&limits_19f4[i][3], 4);
            sub_4BE980(fd, (char*)&flag_1930[i], 4);
            sub_4BE980(fd, (char*)&id_1970[i], 4);
            sub_4BE980(fd, (char*)&kind_18f0[i], 4);
        }
    }
    if (version_18ec > 1.02f)
        sub_4BE980(fd, (char*)&tmp, 4);
    sub_4BE980(fd, (char*)&f1b74, 0x18);
    sub_4BE980(fd, (char*)&f4ccc, 4);
    if (version_18ec >= 1.13f) {
        sub_4BE980(fd, (char*)&f5224, 4);
        sub_4BE980(fd, (char*)&f5228, 4);
        sub_4BE980(fd, (char*)&f522c, 4);
    } else {
        f5224 = 4;
        f5228 = 900;
        f522c = 9000;
    }
    sub_4BE980(fd, (char*)f488c, 0x400);
    for (i = 0; i < 16; i++)
        sub_4BE980(fd, (char*)f1b8c[i], 0x2d0);
    if (version_18ec > 1.02f)
        sub_4BE980(fd, (char*)&tmp, 4);
    if (version_18ec == 1.01f) {
        for (i = 0; i < 16; i++)
            sub_4BE980(fd, (char*)f4c8c, 0x40);
    }
    if (version_18ec >= 1.02f)
        sub_4BE980(fd, (char*)f4c8c, 0x40);
    if (version_18ec >= 1.18f) {
        sub_4BE980(fd, (char*)f5230, 0x40);
        sub_4BE980(fd, (char*)f5270, 0x780);
        sub_4BE980(fd, (char*)f59f0, 0x40);
        sub_4BE980(fd, (char*)f5a30, 0x780);
        sub_4BE980(fd, (char*)f61b0, 0x40);
        sub_4BE980(fd, (char*)f4cd8, 0x500);
    } else if (version_18ec > 1.03f) {
        sub_4BE980(fd, (char*)f5270, 0x500);
    }
    if (version_18ec > 1.04f) {
        if (version_18ec < 1.12f) {
            sub_4BE980(fd, (char*)f51d8, 4);
            f51d8[1] = 0;
            f51d8[2] = 0;
        } else {
            sub_4BE980(fd, (char*)f51d8, 0xc);
        }
    }
    if (version_18ec > 1.05f)
        sub_4BE980(fd, (char*)f51e4, 0x40);
    if (version_18ec > 1.02f)
        sub_4BE980(fd, (char*)&tmp, 4);
    if (version_18ec >= 1.19f) {
        sub_4BE980(fd, (char*)&f61f0, 4);
        sub_4BE980(fd, (char*)&f61f4, 4);
    } else {
        f61f0 = -1;
        f61f4 = -1;
    }
    f1b74 = b_0c;
}
#endif

