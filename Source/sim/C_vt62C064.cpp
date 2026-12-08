// C_vt62C064 — the 0x62C064 screen: its small methods 0x5AD410..0x5AED60 and
// the record helpers 0x5B0800..0x5B08F0, moved out of free_sim.cpp. Layout and
// notes: sim/C_vt62C064.hpp.
#include "Function.hpp"
#include "sim/C_vt62C064.hpp"

// ---- 0x5AD410-0x5AED60: methods of the screen itself (formerly sim/free_sim.cpp).
extern void __cdecl sub_5F90B0(void* p);
class Td5ad430 {
public:
    void Other_5ad430();
};
class Sd5AD410 {
public:
    Sd5AD410* D_5AD410(int flags);
};
MATCH_FUNC(0x5AD410)
Sd5AD410* Sd5AD410::D_5AD410(int flags)
{
    ((Td5ad430*)this)->Other_5ad430();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class S5ADE20 {
public:
    char pad_00[0x180];
    void Set_5ADE20(int a, unsigned char b, unsigned char c,
                    unsigned char d, unsigned char e, unsigned char f,
                    unsigned char g);
};
MATCH_FUNC(0x5ADE20)
void S5ADE20::Set_5ADE20(int a, unsigned char b, unsigned char c,
                          unsigned char d, unsigned char e, unsigned char f,
                          unsigned char g)
{
    *(int*)((char*)this + 0x180) = a;
    *(unsigned char*)((char*)this + 0x184) = b;
    *(unsigned char*)((char*)this + 0x185) = c;
    *(unsigned char*)((char*)this + 0x186) = d;
    *(unsigned char*)((char*)this + 0x187) = e;
    *(unsigned char*)((char*)this + 0x188) = f;
    *(unsigned char*)((char*)this + 0x189) = g;
}

// Family 0x5AE440/70/A0/D0: four setters writing three consecutive dwords in the
// block at +0x100 (+0x10c, +0x118, +0x124), each then calling virtual slot 0x20
// with 1.
class S5AE440 {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vt_7();
    virtual void Vat_20(int v);
    char pad_04[0x100 - 0x04];
    int f100;
    int f104;
    int f108;
    int f10c;
    int f110;
    int f114;
    int f118;
    int f11c;
    int f120;
    int f124;
    int f128;
    int f12c;

    void M_5AE440(int a, int b, int c);
    void M_5AE470(int a, int b, int c);
    void M_5AE4A0(int a, int b, int c);
    void M_5AE4D0(int a, int b, int c);
};

MATCH_FUNC(0x5AE440)
void S5AE440::M_5AE440(int a, int b, int c)
{
    f100 = a;
    f104 = b;
    f108 = c;
    Vat_20(1);
}

MATCH_FUNC(0x5AE470)
void S5AE440::M_5AE470(int a, int b, int c)
{
    f10c = a;
    f110 = b;
    f114 = c;
    Vat_20(1);
}

MATCH_FUNC(0x5AE4A0)
void S5AE440::M_5AE4A0(int a, int b, int c)
{
    f118 = a;
    f11c = b;
    f120 = c;
    Vat_20(1);
}

MATCH_FUNC(0x5AE4D0)
void S5AE440::M_5AE4D0(int a, int b, int c)
{
    f124 = a;
    f128 = b;
    f12c = c;
    Vat_20(1);
}

class S5AE500 {
public:
    char pad_00[0x16c];
    int field_16c;
    unsigned char field_170;
    void Set_5AE500(int a, unsigned char b);
};

MATCH_FUNC(0x5AE500)
void S5AE500::Set_5AE500(int a, unsigned char b)
{
    field_16c = a;
    field_170 = b;
}

#include "sim/S5AGetBulk.hpp"

class S5ASetBulk {
public:
    void SetInt_5AED50(int v);
    void SetInt_5AED60(int v);
};

MATCH_FUNC(0x5AED50)
void S5ASetBulk::SetInt_5AED50(int v)
{
    *(int*)((char*)this + 0x14c) = v;
}

MATCH_FUNC(0x5AED60)
void S5ASetBulk::SetInt_5AED60(int v)
{
    *(int*)((char*)this + 0x150) = v;
}

MATCH_FUNC(0x5B0800)
S5B0800* S5B0800::Init_5B0800()
{
    int negative = -1;
    *(int*)((char*)this + 4) = negative;
    *(int*)((char*)this + 8) = negative;
    *(int*)((char*)this + 0xc) = negative;
    *(unsigned char*)((char*)this) = 0xff;
    *(int*)((char*)this + 0x10) = 0xbf800000;
    *(int*)((char*)this + 0x14) = 0xbf800000;
    *(int*)((char*)this + 0x18) = 0xbf800000;
    return this;
}

MATCH_FUNC(0x5B0820)
S5B0800* S5B0800::Init_5B0820(char* src)
{
    int negative = -1;
    *(int*)((char*)this + 4) = negative;
    *(int*)((char*)this + 8) = negative;
    *(int*)((char*)this + 0xc) = negative;
    *(int*)((char*)this + 0x10) = 0xbf800000;
    *(int*)((char*)this + 0x14) = 0xbf800000;
    *(int*)((char*)this + 0x18) = 0xbf800000;
    *(unsigned char*)((char*)this) = 0xff;
    *(unsigned char*)((char*)this) = *(unsigned char*)src;
    *(int*)((char*)this + 4) = *(int*)(src + 4);
    *(int*)((char*)this + 0xc) = *(int*)(src + 0xc);
    *(int*)((char*)this + 0x10) = *(int*)(src + 0x10);
    *(int*)((char*)this + 0x14) = *(int*)(src + 0x14);
    *(int*)((char*)this + 0x18) = *(int*)(src + 0x18);
    return this;
}

MATCH_FUNC(0x5B0870)
S5B0870* S5B0870::Init_5B0870()
{
    int zero = 0;
    *(int*)((char*)this) = zero;
    *(int*)((char*)this + 4) = -1;
    *(int*)((char*)this + 8) = zero;
    *(int*)((char*)this + 0xc) = zero;
    *(int*)((char*)this + 0x10) = zero;
    *(unsigned char*)((char*)this + 0x14) = zero;
    *(unsigned char*)((char*)this + 0x15) = zero;
    *(int*)((char*)this + 0x18) = zero;
    *(int*)((char*)this + 0x1c) = zero;
    *(int*)((char*)this + 0x20) = zero;
    *(int*)((char*)this + 0x24) = zero;
    *(int*)((char*)this + 0x28) = zero;
    *(int*)((char*)this + 0x2c) = zero;
    *(int*)((char*)this + 0x30) = zero;
    *(int*)((char*)this + 0x34) = zero;
    *(int*)((char*)this + 0x38) = zero;
    *(int*)((char*)this + 0x3c) = zero;
    *(int*)((char*)this + 0x74) = zero;
    *(int*)((char*)this + 0xac) = zero;
    *(unsigned char*)((char*)this + 0x40) = zero;
    *(unsigned char*)((char*)this + 0x78) = zero;
    return this;
}

MATCH_FUNC(0x5B08F0)
S5B08F0* S5B08F0::Fill_5B08F0()
{
    field_0 = -1;
    field_4 = -1;
    field_8 = -1;
    field_c = -1;
    field_10 = -1;
    return this;
}

// 0x5B08C0..0x5B09E0 — the 0x5B0910 container (two -1 key pairs, a 0x14
// S5B08F0 at +0x20 and a growable S5B0800* list +0x24 cap / +0x28 count /
// +0x2C items) and the holder slot that owns one. Allocation goes through
// operator new (0x5F8F60) + the record init methods (no EH frame).
extern void* __cdecl sub_5F8F60(int size);        // operator new
class S4378C0 { public: void D_4378C0(); };       // folded empty destructor
class S5B0910 {
public:
    int key_00;                    // +0x00 = -1
    int key_04;                    // +0x04 = -1
    int field_08;                  // +0x08
    int key_0c;                    // +0x0C = -1
    int key_10;                    // +0x10 = -1
    int field_14;                  // +0x14
    int field_18;                  // +0x18
    int field_1c;                  // +0x1C
    S5B08F0* rec_20;               // +0x20
    int cap_24;                    // +0x24
    int count_28;                  // +0x28
    S5B0800** items_2c;            // +0x2C

    S5B0910* Init_5B0910();
    void Free_5B0970();
    int Add_5B09E0(S5B0800* src);
};
class S5B08C0 {
public:
    S4378C0* obj_00;               // +0x00 owned object
    void Free_5B08C0();
};

// Guest-only bodies (folded 0x4378C0 dtor, guest heap).
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B08C0)
void S5B08C0::Free_5B08C0()
{
    S4378C0* p = obj_00;
    if (p) {
        p->D_4378C0();
        sub_5F90B0(p);
        obj_00 = 0;
    }
}

MATCH_FUNC(0x5B0910)
S5B0910* S5B0910::Init_5B0910()
{
    key_00 = -1;
    key_04 = -1;
    field_08 = 0;
    key_0c = -1;
    key_10 = -1;
    field_14 = 0;
    field_18 = 0;
    field_1c = 0;
    rec_20 = 0;
    cap_24 = 0;
    count_28 = 0;
    items_2c = 0;
    S5B08F0* r = (S5B08F0*)sub_5F8F60(0x14);
    if (r)
        rec_20 = r->Fill_5B08F0();
    else
        rec_20 = 0;
    return this;
}

MATCH_FUNC(0x5B0970)
void S5B0910::Free_5B0970()
{
    S4378C0* r = (S4378C0*)rec_20;
    if (r) {
        r->D_4378C0();
        sub_5F90B0(r);
        rec_20 = 0;
    }
    for (int i = 0; i < count_28; i++) {
        S4378C0* p = (S4378C0*)items_2c[i];
        if (p) {
            p->D_4378C0();
            sub_5F90B0(p);
            items_2c[i] = 0;
        }
    }
    if (count_28 > 0)
        sub_5F90B0(items_2c);
}

MATCH_FUNC(0x5B09E0)
int S5B0910::Add_5B09E0(S5B0800* src)
{
    if (src == 0)
        return 0;
    S5B0800* r = (S5B0800*)sub_5F8F60(0x1c);
    if (r)
        r = r->Init_5B0820((char*)src);
    else
        r = 0;
    if (count_28 >= cap_24) {
        S5B0800** n = (S5B0800**)sub_5F8F60((cap_24 + 10) * 4);
        memcpy(n, items_2c, cap_24 * 4);
        sub_5F90B0(items_2c);
        items_2c = n;
        cap_24 += 10;
    }
    items_2c[count_28] = r;
    count_28++;
    return 1;
}
#endif // !MATCHED_NATIVE
