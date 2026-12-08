// free_app — app-region free functions migrated from Source/simple.
// Sections keep their per-file order so shared class declarations stay ahead
// of every body in the same file. Preambles are carried only when the file's
// first marker lives in another module.
#include "Function.hpp"
#include "matched_mem.h"
#include "app/C_vt61DF78.hpp"   // basegame object at 0x6645C4


class S409DE0 {
public:
    char pad_00[0x20];
    float Get_409DE0();
};

MATCH_FUNC(0x409DE0)
float S409DE0::Get_409DE0()
{
    return *(float*)((char*)this + 0x20);
}

MATCH_FUNC(0x414300)
void M_414300()
{
}




class S419810 {
public:
    char pad_00[0x180];
    int field_180;
    bool Check_419810();
};
MATCH_FUNC(0x419810)
bool S419810::Check_419810()
{
    return field_180 != 0;
}
// Batch 18: verified leaf helpers promoted into readable classes.
// Each body starts from Source/autopilot/auto_*.c and is checked byte-for-byte
// against the reference executable with Scripts/match.py.

// 0x4175B0 — single-state predicate over three fields.
class S4175B0 {
public:
    char pad_00[0x30];
    int field_30;                // 0x30
    char pad_34[0xa0 - 0x34];
    int field_a0;                // 0xa0
    char pad_a4[0x178 - 0xa4];
    unsigned char field_178;     // 0x178

    int Check_4175B0();
};

MATCH_FUNC(0x4175B0)
int S4175B0::Check_4175B0()
{
    if (this->field_178 != 1 || this->field_a0 != 0 || this->field_30 != -1)
        return 0;
    return 1;
}

// 0x41AC00 — find a node by key in a singly linked list and set its byte flag.
struct S41AC00Node {
    char pad_00[4];
    int key;                     // +4
    S41AC00Node* next;           // +8
    unsigned char flag;          // +5? overlaps pad in the original layout
};

class S41AC00List {
public:
    char pad_00[4];
    S41AC00Node* head;           // +4, actually [this+4]

    S41AC00Node* Set_41AC00(int key, unsigned char value);
};

MATCH_FUNC(0x41AC00)
S41AC00Node* S41AC00List::Set_41AC00(int key, unsigned char value)
{
    S41AC00Node* result = this->head;
    while (result) {
        if (*(int*)(*(int*)result + 4) == key) {
            *(unsigned char*)((char*)result + 5) = value;
            break;
        }
        result = *(S41AC00Node**)((char*)result + 8);
    }
    return result;
}

// Batch 19: verified leaf helpers written manually as class methods.
// Each body is a direct translation of Source/autopilot/auto_*.c, keeping the
// decompiler's arithmetic, operand order and control flow, with `self[N]`
// replaced by declared fields at the same byte offsets.

#include "app/S40SetBulk.hpp"

MATCH_FUNC(0x409E10)
void S40SetBulk::SetByte_409E10(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x3c) = v;
}

// Family at 0x412BE0: a pair of "active" fields at +0x28/+0x30 with a saved
// copy at +0x50/+0x54. Each setter first snapshots the active value into the
// saved slot, then stores the new value.
class S412BE0 {
public:
    char pad_00[0x28 - 0x00];
    int field_28;             // +0x28
    int field_2c;             // +0x2c (unused here)
    int field_30;             // +0x30
    char pad_34[0x50 - 0x34];
    int field_50;             // +0x50 saved copy of field_28
    int field_54;             // +0x54 saved copy of field_30

    void M_412BE0(int v);
    void M_412BF0(int v);
};

MATCH_FUNC(0x412BE0)
void S412BE0::M_412BE0(int v)
{
    field_50 = field_28;
    field_28 = v;
}

MATCH_FUNC(0x412BF0)
void S412BE0::M_412BF0(int v)
{
    field_54 = field_30;
    field_30 = v;
}

class S41GetBulk {
public:
    int Get_411590();
    int Get_41A060(int a,int b,int c,int d);
};

class S412BD0 {
public:
    char pad_00[0x28];
    int Get_412BD0();
};
class S412C00 {
public:
    char pad_00[0x34];
    int Get_412C00();
};
class S412C10 {
public:
    char pad_00[0x38];
    int Get_412C10();
};
class S412C20 {
public:
    char pad_00[0x5c];
    int Get_412C20();
};
MATCH_FUNC(0x412BD0)
int S412BD0::Get_412BD0()
{
    return *(int*)((char*)this + 0x28);
}
MATCH_FUNC(0x412C00)
int S412C00::Get_412C00()
{
    return *(int*)((char*)this + 0x34);
}
MATCH_FUNC(0x412C10)
int S412C10::Get_412C10()
{
    return *(int*)((char*)this + 0x38);
}
MATCH_FUNC(0x412C20)
int S412C20::Get_412C20()
{
    return *(int*)((char*)this + 0x5c);
}



// 0x41B000 — char accessor on the pointer at +4, 20 when absent.
class T526430 {
public:
    char Other_526430();
};
class S41B000 {
public:
    char pad_00[4];
    T526430* field_4;

    char M_41B000();
};
MATCH_FUNC(0x41B000)
char S41B000::M_41B000()
{
    if (field_4)
        return field_4->Other_526430();
    return 20;
}

// 0x41B010 — int accessor on the pointer at +4, 0 when absent.
class T5267D0 {
public:
    int Other_5267D0();
};
class S41B010 {
public:
    char pad_00[4];
    T5267D0* field_4;

    int M_41B010();
};
MATCH_FUNC(0x41B010)
int S41B010::M_41B010()
{
    if (field_4)
        return field_4->Other_5267D0();
    return 0;
}

// 0x41A3E0 — thiscall forwarder to 0x52A7A0 with one stacked argument.
class T52A7A0 {
public:
    void Other_52A7A0(int a1);
};
class S41A3E0 {
public:
    void M_41A3E0(int a1);
};
MATCH_FUNC(0x41A3E0)
void S41A3E0::M_41A3E0(int a1)
{
    ((T52A7A0*)this)->Other_52A7A0(a1);
}

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td411f80 {
public:
    void Other_411f80();
};
class Sd411F60 {
public:
    Sd411F60* D_411F60(int flags);
};
MATCH_FUNC(0x411F60)
Sd411F60* Sd411F60::D_411F60(int flags)
{
    ((Td411f80*)this)->Other_411f80();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x41A3B0 — helper call then three-argument call on the subobject at +0xa4.
class Ta529B90 {
public:
    void Other_529B90(int a1);
};
class Sb41A3B0 {
public:
    void M_41A3B0(int a1);
};
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);
MATCH_FUNC(0x41A3B0)
void Sb41A3B0::M_41A3B0(int a1)
{
    ((Ta529B90*)this)->Other_529B90(a1);
    sub_4BEBD0(a1, (char*)this + 0xa4, 4);
}

#ifndef MATCHED_NATIVE
void __cdecl sub_4BE980(int fd, char* buf, int n);
extern float g_6611fc;
// Action base: 0x4095A0 load ctor, 0x409600 ctor, 0x409630 dtor.
class BActApp {
public:
    BActApp(int fd, int a2, int a3);  // 0x4095A0
    BActApp(void* unit, int a2);      // 0x409600
    ~BActApp();
    virtual void V0();
};
// 0x4056B0 — type-0xD action ctor: base 0x409600(unit, 1), target a2.
class T_4056B0 : public BActApp {
public:
    short type_04;                // +0x04
    T_4056B0(void* unit, int a2);
    void Hook_409AD0(int t);
};
MATCH_FUNC(0x4056B0)
T_4056B0::T_4056B0(void* unit, int a2) : BActApp(unit, 1)
{
    this->type_04 = 0xd;
    Hook_409AD0(a2);
}
#endif

// 0x409600 — base constructor: default fields, vtable, optional hook.
extern char g_vt_61D2C0f;
extern void __cdecl sub_4BE980(int fd, char* buf, int n);
extern float g_61c718;
extern float g_6611fc;
// Nested lookup behind the +0x08 unit: unit->field_08->field_f8->field_04[idx].
class W409600C {
public:
    char pad_00[4];
    int* field_04;                // +0x04
};
class W409600B {
public:
    char pad_00[0xf8];
    W409600C* field_f8;           // +0xf8
};
class W409600 {
public:
    char pad_00[8];
    W409600B* field_08;           // +0x08
    int Get_529B60(short id);     // 0x529B60
};
// The +0x34 object built by virtual slot +0x0C (its load at 0x4057F0).
class L409600 {
public:
    void Load_4057F0(int fd);     // 0x4057F0
};
// S409600 vtable: slot +0x0C returns the loader object.
class VS409600 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual L409600* V3(int a2);
};
class S409600 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[2];
    W409600* field_08;            // +0x08
    char byte_0c;                 // +0x0c
    char pad_0d[3];
    int field_10;                 // +0x10
    int field_14;                 // +0x14
    int field_18;                 // +0x18
    int field_1c;                 // +0x1c
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    int field_2c;                 // +0x2c
    int field_30;                 // +0x30
    L409600* field_34;            // +0x34
    int field_38;                 // +0x38
    char byte_3c;                 // +0x3c
    char byte_3d;                 // +0x3d
    void Hook_4097C0(int a1);     // unresolved callee at 0x4097C0
    int Hook_409660(int a1, int a2);
    S409600* Init_409600(int a1, int a2);
    S409600* Init_4095A0(int fd, int a2, int a3);
};
MATCH_FUNC(0x4095A0)
S409600* S409600::Init_4095A0(int a1, int a2, int a3)
{
    this->field_18 = -1;
    this->field_1c = -1;
    this->byte_3d = 0;
    *(void**)this = &g_vt_61D2C0f;
    if (a3 != 0)
        this->Hook_409660(a1, a2);
    return this;
}
MATCH_FUNC(0x409600)
S409600* S409600::Init_409600(int a1, int a2)
{
    this->field_18 = -1;
    this->field_1c = -1;
    this->byte_3d = 0;
    *(void**)this = &g_vt_61D2C0f;
    if (a2 != 0)
        this->Hook_4097C0(a1);
    return this;
}
MATCH_FUNC(0x409660)
int S409600::Hook_409660(int fd, int a2)
{
    short idx;
    this->type_04 = 0;
    this->field_08 = (W409600*)a2;
    this->field_34 = ((VS409600*)this)->V3(a2);
    sub_4BE980(fd, &this->byte_0c, 1);
    sub_4BE980(fd, (char*)&a2, 4);
    if (a2 == -1)
        this->field_10 = 0;
    else
        this->field_10 = a2;
    sub_4BE980(fd, (char*)&a2, 4);
    if (a2 == -1)
        this->field_14 = 0;
    else
        this->field_14 = a2;
    sub_4BE980(fd, (char*)&this->field_18, 4);
    sub_4BE980(fd, (char*)&this->field_1c, 4);
    sub_4BE980(fd, (char*)&this->field_20, 4);
    sub_4BE980(fd, (char*)&this->field_24, 4);
    sub_4BE980(fd, (char*)&this->field_28, 4);
    sub_4BE980(fd, (char*)&this->field_2c, 4);
    if (g_6611fc >= g_61c718)
        sub_4BE980(fd, &this->byte_3d, 1);
    else
        this->byte_3d = 0;
    sub_4BE980(fd, (char*)&idx, 2);
    if (idx == -1)
        this->field_30 = 0;
    else
        this->field_30 = this->field_08->field_08->field_f8->field_04[idx];
    sub_4BE980(fd, &this->byte_3c, 1);
    this->field_34->Load_4057F0(fd);
    sub_4BE980(fd, (char*)&idx, 2);
    this->field_38 = this->field_08->Get_529B60(idx);
    return 1;
}

#ifndef MATCHED_NATIVE
// 0x406230 — type-0x15 action load ctor: +0x40 saved from data version 9.41
// on, else 120.0. Only diff: the original gives the read branch its own EH
// epilogue (same as 0x402D50).
class T_406230 : public BActApp {
public:
    short type_04;                // +0x04
    char pad_06[0x40 - 6];
    float field_40;               // +0x40
    T_406230(int fd, int a2);
};
WIP_FUNC(0x406230)
T_406230::T_406230(int fd, int a2) : BActApp(fd, a2, 1)
{
    this->type_04 = 0x15;
    if (g_6611fc >= 9.41f)
        sub_4BE980(fd, (char*)&this->field_40, 4);
    else
        this->field_40 = 120.0f;
}
#endif

#ifndef MATCHED_NATIVE
struct M403DE0 {
    char pad_00[0x84];
    short field_84;               // +0x84
    char pad_86[0x104 - 0x86];
    float field_104;              // +0x104
};
struct P403DE0 { char pad_00[0xa8]; float* field_a8; };     // owner player
struct O403DE0 {                  // target object
    char pad_00[8];
    struct { char pad_00[0x16]; short field_16; }* master_08;   // +0x08
    char pad_0c[0x38 - 0x0c];
    float field_38;               // +0x38
    float field_3c;               // +0x3C
    float field_40;               // +0x40
};
struct D403DE0 { char pad_00[0x16]; short field_16; char pad_18[4]; float field_1c; };
struct U403DE0 { char pad_00[8]; M403DE0* master_08; P403DE0* owner_0c; };
// 0x61C8E4 action (type 5) fields after the action base.
#define T5_FIELDS \
    short type_04;                /* +0x04 */ \
    char pad_06[2]; \
    U403DE0* unit_08;             /* +0x08 */ \
    char pad_0c[0x20 - 0x0c]; \
    float field_20;               /* +0x20 */ \
    float field_24;               /* +0x24 */ \
    float field_28;               /* +0x28 */ \
    char pad_2c[0x30 - 0x2c]; \
    D403DE0* field_30;            /* +0x30 */ \
    char pad_34[0x40 - 0x34]; \
    int field_40;                 /* +0x40 */ \
    unsigned char field_44;       /* +0x44 */ \
    unsigned char field_45;       /* +0x45 */ \
    char pad_46[2]; \
    float field_48;               /* +0x48 */ \
    int field_4c;                 /* +0x4C */ \
    unsigned char field_50;       /* +0x50 */ \
    unsigned char field_51;       /* +0x51 */
// 0x403CF0 — type-5 action load ctor; the +0x44..+0x51 state is saved from
// data version 9.01 on.
class T_403CF0 : public BActApp {
public:
    T5_FIELDS
    T_403CF0(int fd, int a2);
};
MATCH_FUNC(0x403CF0)
T_403CF0::T_403CF0(int fd, int a2) : BActApp(fd, a2, 1)
{
    this->type_04 = 5;
    sub_4BE980(fd, (char*)&this->field_40, 4);
    if (g_6611fc >= 9.01f)
    {
        sub_4BE980(fd, (char*)&this->field_44, 1);
        sub_4BE980(fd, (char*)&this->field_45, 1);
        sub_4BE980(fd, (char*)&this->field_48, 4);
        sub_4BE980(fd, (char*)&this->field_4c, 4);
        sub_4BE980(fd, (char*)&this->field_50, 1);
        sub_4BE980(fd, (char*)&this->field_51, 1);
    }
}
// 0x403DE0 — type-5 action ctor: data a2, target (its point and master
// +0x16 id); master id 0x31 with data starts in state 4 with the computed
// +0x48 rate.
class T_403DE0 : public BActApp {
public:
    T5_FIELDS
    T_403DE0(U403DE0* unit, D403DE0* a2, O403DE0* target);
    void Hook_409AD0(O403DE0* t);
};
MATCH_FUNC(0x403DE0)
T_403DE0::T_403DE0(U403DE0* unit, D403DE0* a2, O403DE0* target)
    : BActApp(unit, 1), field_40(-1)
{
    this->type_04 = 5;
    this->field_30 = a2;
    Hook_409AD0(target);
    if (target != 0)
    {
        this->field_20 = target->field_38;
        this->field_24 = target->field_3c;
        this->field_28 = target->field_40;
        this->field_40 = target->master_08->field_16;
    }
    this->field_44 = 1;
    this->field_45 = 0;
    this->field_48 = 0;
    this->field_4c = 0;
    this->field_50 = 0;
    this->field_51 = 0;
    if (this->field_30 != 0 && this->field_40 == 0x31)
    {
        float f = 1.0f;
        this->field_44 = 4;
        this->field_45 = 0;
        if (this->field_30->field_16 != -1)
            f = this->unit_08->owner_0c->field_a8[this->field_30->field_16];
        this->field_48 = (this->unit_08->master_08->field_84 * f) /
                         (this->unit_08->master_08->field_104 * this->field_30->field_1c) * 0.25f;
        this->field_4c = 0;
    }
}
#endif

// 0x41B700 — copy a string while expanding each 0x41..0x5F byte through the
// 0x64D3F4 word table until the destination count reaches the limit.
extern int g_64d3f4[];
MATCH_FUNC(0x41B700)
int __cdecl sub_41B700(char* a1, char* a2, int a3)
{
    char* sp = a1;
    char* dp = a2;
    char c = *sp;
    sp++;
    int n = 0;
    while (c != 0 && n < a3) {
        if (c >= 'A' && c <= '_') {
            int v = g_64d3f4[c];
            *dp++ = (char)(v >> 8);
            *dp++ = (char)v;
            n += 2;
        } else {
            *dp++ = c;
            n++;
        }
        c = *sp++;
    }
    *dp = 0;
    return (int)dp;
}


#pragma intrinsic(memset, strcpy)










// 0x4116E0 / 0x411760 — 0x1C8-byte record the unit AI loads on the stack
// (50 8-byte slots, two ids, a point, five ids, flags). Constructor: ids
// and the point (ctor 0x4BD7C0) as member initialisers, then the defaults.
#ifdef MATCHED_NATIVE
void __cdecl sub_4BE980(int fd, char* buf, int n);   // read (VC6 decl above)
#endif
struct P4116E0 {
    int x, y, z;
    P4116E0(int a, int b, int c);   // 0x4BD7C0
};
struct R4116E0 {
    int id_0;                     // +0
    unsigned char b_4;            // +4
    unsigned char b_5;            // +5
    char pad_6[2];
};
class S4116E0_4116E0 {
public:
    R4116E0 recs_0[0x32];         // +0x000
    int field_190;                // +0x190
    int field_194;                // +0x194
    P4116E0 pt_198;               // +0x198
    int field_1a4[5];             // +0x1A4
    unsigned char field_1b8;      // +0x1B8
    char pad_1b9[3];
    int field_1bc;                // +0x1BC
    int field_1c0;                // +0x1C0
    unsigned char field_1c4;      // +0x1C4

    S4116E0_4116E0();
    void Load_411760(int fd);
};
MATCH_FUNC(0x4116E0)
S4116E0_4116E0::S4116E0_4116E0() : field_190(-1), field_194(-1), pt_198(0, 0, 0)
{
    field_1b8 = 0xfd;
    field_1bc = -1;
    field_1c0 = 0;
    field_1c4 = 0;
    for (int i = 0; i < 0x32; i++) {
        recs_0[i].id_0 = -1;
        recs_0[i].b_4 = 0xff;
        recs_0[i].b_5 = 0xff;
    }
    for (int j = 0; j < 5; j++)
        field_1a4[j] = -1;
}

// Load: the point's three words go through one local (the dead fd home).
MATCH_FUNC(0x411760)
void S4116E0_4116E0::Load_411760(int fd)
{
    int t;
    sub_4BE980(fd, (char*)&field_190, 4);
    sub_4BE980(fd, (char*)&field_194, 4);
    sub_4BE980(fd, (char*)&t, 4);
    pt_198.x = t;
    sub_4BE980(fd, (char*)&t, 4);
    pt_198.y = t;
    sub_4BE980(fd, (char*)&t, 4);
    pt_198.z = t;
    sub_4BE980(fd, (char*)field_1a4, 0x14);
    sub_4BE980(fd, (char*)&field_1b8, 1);
    sub_4BE980(fd, (char*)recs_0, 0x190);
    sub_4BE980(fd, (char*)&field_1bc, 4);
    sub_4BE980(fd, (char*)&field_1c0, 4);
}

#pragma function(memset, strcpy)
