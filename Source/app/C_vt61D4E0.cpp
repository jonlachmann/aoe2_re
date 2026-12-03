// C_vt61D4E0 — bodies moved out of free_app.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td40dd20 {
public:
    void Other_40dd20();
};
class Sd40D9E0 {
public:
    Sd40D9E0* D_40D9E0(int flags);
};
MATCH_FUNC(0x40D9E0)
Sd40D9E0* Sd40D9E0::D_40D9E0(int flags)
{
    ((Td40dd20*)this)->Other_40dd20();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// --- C_vt61D4E0 proper: an AI rule table (ctor 0x40D830). Three capped arrays
// (strings, 24-byte entries, 12-byte entries) plus +0x1C groups of 400-byte
// items with per-group short link tables at +0x24.
#include <string.h>
extern "C" void* __cdecl sub_5F8F80(unsigned int n);

class E61D4E0_24 {
public:
    E61D4E0_24();                 // 0x410680
    ~E61D4E0_24();                // 0x4106A0
    void Init_4106B0(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    void M_4106F0();
    char pad_00[0x18];
};
class E61D4E0_12 {
public:
    E61D4E0_12();                 // 0x409E60
    ~E61D4E0_12();                // 0x409E80
    void Set_409E90(unsigned char a, int b, unsigned char c, unsigned char d,
                    unsigned char e, unsigned char f);
    char pad_00[0xc];
};
struct I61D4E0 {
    int field_00;                 // +0x00
    int field_04;                 // +0x04
    short field_08;               // +0x08
    short field_0a;               // +0x0A
    int rest_0c[0x61];            // +0x0C .. 0x190
};
struct G61D4E0 {
    int field_00;                 // +0x00
    int field_04;                 // +0x04
    short cap_08;                 // +0x08
    short count_0a;               // +0x0A
    I61D4E0* items_0c;            // +0x0C
};
struct L61D4E0 {
    short field_00;
    short field_02;
    short* links_04;              // +0x04
};

class C_vt61D4E0 {
public:
    void* vtbl_00;                // +0x00
    short cap_04;                 // +0x04
    short count_06;               // +0x06
    char** strings_08;            // +0x08
    short cap_0c;                 // +0x0C
    short count_0e;               // +0x0E
    E61D4E0_24* entries_10;       // +0x10
    short cap_14;                 // +0x14
    short count_16;               // +0x16
    E61D4E0_12* entries_18;       // +0x18
    short groups_1c;              // +0x1C
    short pad_1e;
    G61D4E0* groups_20;           // +0x20
    L61D4E0* links_24;            // +0x24
    int field_28;                 // +0x28
    int field_2c;                 // +0x2C
    int field_30;                 // +0x30

    C_vt61D4E0* Init_40D830(short a1, short a2, short a3, short a4);
    int AddString_40DFE0(char* s);
    int AddEntry_40E060(int a1, int a2, int a3);
    int AddEntry_40E0B0(unsigned char a1, int a2);
    int AddItem_40E100(int g, int link, I61D4E0* src);
    void M_40E2B0();
};

MATCH_FUNC(0x40D830)
C_vt61D4E0* C_vt61D4E0::Init_40D830(short a1, short a2, short a3, short a4)
{
#ifndef MATCHED_NATIVE
    int i;
    this->groups_1c = a4;
    this->field_28 = 0;
    this->field_2c = 0;
    this->field_30 = 0;
    this->vtbl_00 = (void*)0x61d4e0;
    this->cap_04 = a1;
    this->count_06 = 0;
    this->strings_08 = (char**)operator new(a1 * 4);
    this->cap_0c = a2;
    this->count_0e = 0;
    this->entries_10 = new E61D4E0_24[a2];
    this->cap_14 = a3;
    this->count_16 = 0;
    this->entries_18 = new E61D4E0_12[a3];
    this->groups_20 = (G61D4E0*)operator new(this->groups_1c * 16);
    for (i = 0; i < this->groups_1c; i++)
    {
        this->groups_20[i].field_00 = 0;
        this->groups_20[i].field_04 = -1;
        this->groups_20[i].cap_08 = 0;
        this->groups_20[i].count_0a = 0;
        this->groups_20[i].items_0c = 0;
    }
    this->links_24 = (L61D4E0*)operator new(this->groups_1c * 8);
    for (i = 0; i < this->groups_1c; i++)
    {
        this->links_24[i].field_00 = 0;
        this->links_24[i].field_02 = 0;
        this->links_24[i].links_04 = 0;
    }
#endif
    return this;
}

MATCH_FUNC(0x40DFE0)
int C_vt61D4E0::AddString_40DFE0(char* s)
{
    if (this->count_06 >= this->cap_04)
        return -1;
    this->strings_08[this->count_06] = (char*)sub_5F8F80(strlen(s) + 1);
    strcpy(this->strings_08[this->count_06], s);
    return this->count_06++;
}

MATCH_FUNC(0x40E060)
int C_vt61D4E0::AddEntry_40E060(int a1, int a2, int a3)
{
    if (this->count_0e >= this->cap_0c)
        return -1;
    this->entries_10[this->count_0e].Init_4106B0(a1, a2, a3, 0, 0, 0, 0);
    return this->count_0e++;
}

MATCH_FUNC(0x40E0B0)
int C_vt61D4E0::AddEntry_40E0B0(unsigned char a1, int a2)
{
    if (this->count_16 >= this->cap_14)
        return -1;
    this->entries_18[this->count_16].Set_409E90(a1, a2, 0, 0, 0, 0);
    return this->count_16++;
}

MATCH_FUNC(0x40E100)
int C_vt61D4E0::AddItem_40E100(int g, int link, I61D4E0* src)
{
    G61D4E0* gr = &this->groups_20[g];
    if (gr->count_0a >= gr->cap_08)
        return -1;
    gr->items_0c[gr->count_0a] = *src;
    gr->items_0c[gr->count_0a].field_00 = 1;
    gr->items_0c[gr->count_0a].field_08 = gr->count_0a;
    if (link != -1)
    {
        short* p = &this->links_24[g].links_04[link];
        gr->items_0c[gr->count_0a].field_0a = *p;
        *p = gr->count_0a;
    }
    return gr->count_0a++;
}

MATCH_FUNC(0x40E2B0)
void C_vt61D4E0::M_40E2B0()
{
    for (int i = 0; i < this->count_0e; i++)
        this->entries_10[i].M_4106F0();
}
