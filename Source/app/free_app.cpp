// free_app — app-region free functions migrated from Source/simple.
// Sections keep their per-file order so shared class declarations stay ahead
// of every body in the same file. Preambles are carried only when the file's
// first marker lives in another module.
#include "Function.hpp"
#include "matched_mem.h"
#include "app/C_vt61DF78.hpp"   // basegame object at 0x6645C4


class S409E90 {
public:
    void Set_409E90(unsigned char a, int b, unsigned char c,
                    unsigned char d, unsigned char e, unsigned char f);
};
MATCH_FUNC(0x409E90)
void S409E90::Set_409E90(unsigned char a, int b, unsigned char c,
                         unsigned char d, unsigned char e, unsigned char f)
{
    *(unsigned char*)((char*)this) = a;
    *(int*)((char*)this + 4) = b;
    *(unsigned char*)((char*)this + 8) = c;
    *(unsigned char*)((char*)this + 9) = d;
    *(unsigned char*)((char*)this + 0xa) = e;
    *(unsigned char*)((char*)this + 0xb) = f;
}

class S410530 {
public:
    char pad_00[0x3fc];
    int* field_3fc;
    void Init_410530();
};
MATCH_FUNC(0x410530)
void S410530::Init_410530()
{
    int* p1 = *(int**)((char*)this + 0x3fc);
    *(unsigned char*)p1 = 0;
    int* p2 = *(int**)((char*)this + 0x3fc);
    *(int*)((char*)p2 + 0x104) = -1;
    int* p3 = *(int**)((char*)this + 0x3fc);
    *(unsigned char*)((char*)p3 + 0x108) = 0;
    int* p4 = *(int**)((char*)this + 0x3fc);
    *(int*)((char*)p4 + 0x188) = 0x19;
}

class S40A0D0 {
public:
    S40A0D0* Ref_40A0D0();
};
MATCH_FUNC(0x40A0D0)
S40A0D0* S40A0D0::Ref_40A0D0()
{
    return (S40A0D0*)((char*)this + 0x10);
}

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
class S40A0E0 {
public:
    char pad_00[0x50];
    float Get_40A0E0();
};

MATCH_FUNC(0x40A0E0)
float S40A0E0::Get_40A0E0()
{
    return *(float*)((char*)this + 0x50);
}
class S40A0F0 {
public:
    char pad_00[0x54];
    float Get_40A0F0();
};

MATCH_FUNC(0x40A0F0)
float S40A0F0::Get_40A0F0()
{
    return *(float*)((char*)this + 0x54);
}
class S40A100 {
public:
    char pad_00[0x58];
    float Get_40A100();
};

MATCH_FUNC(0x40A100)
float S40A100::Get_40A100()
{
    return *(float*)((char*)this + 0x58);
}
class S40A110 {
public:
    char pad_00[0x5c];
    float Get_40A110();
};

MATCH_FUNC(0x40A110)
float S40A110::Get_40A110()
{
    return *(float*)((char*)this + 0x5c);
}
class S40A120 {
public:
    char pad_00[0x60];
    float Get_40A120();
};

MATCH_FUNC(0x40A120)
float S40A120::Get_40A120()
{
    return *(float*)((char*)this + 0x60);
}
class S40A130 {
public:
    char pad_00[0x64];
    float Get_40A130();
};

MATCH_FUNC(0x40A130)
float S40A130::Get_40A130()
{
    return *(float*)((char*)this + 0x64);
}

class S40F4C0 {
public:
    char pad_00[0xea4];
    int Get_40F4C0();
};
MATCH_FUNC(0x40F4C0)
int S40F4C0::Get_40F4C0()
{
    int index = *(int*)((char*)this + 0xea4);
    return *(int*)((char*)this + 0xea4 + index * 4);
}

MATCH_FUNC(0x414300)
void M_414300()
{
}




class S4060A0 {
public:
    char pad_00[8];
    int field_8;
    bool Check_4060A0();
};
// `? true : false` keeps the value in eax (mov/test/setne, no xor eax);
// `!= 0` gives the xor-first form of 0x419810.
MATCH_FUNC(0x4060A0)
bool S4060A0::Check_4060A0()
{
    return this->field_8 ? true : false;
}

class S40F4A0 {
public:
    char pad_00[0xea4];
    int field_ea4;
    bool Check_40F4A0();
};
MATCH_FUNC(0x40F4A0)
bool S40F4A0::Check_40F4A0()
{
    return field_ea4 == 0;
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

// 0x40CFB0 — indexed byte field guarded by a related table's entry count.
class S40CFB0Indexed {
public:
    char pad_00[0xf0];
    int field_f0;                // 0xf0 pointer to the owning table
    char pad_f4[0x144 - 0xf4];
    unsigned char entries[0x100]; // 0x144 indexed byte table

    int Set_40CFB0(int index, unsigned char value);
};

MATCH_FUNC(0x40CFB0)
int S40CFB0Indexed::Set_40CFB0(int index, unsigned char value)
{
    int result = index;
    if (index > 0 &&
        index < *(short*)(*(int*)(*(int*)(this->field_f0 + 0xf0) + 0x8c) + 0x48))
        this->entries[index] = value;
    return result;
}

// 0x411940 — clears a 16-entry, 24-byte record table and returns its end.
struct S411940Entry {
    short tag;                   // +0
    int field_04;                // +4
    int field_08;                // +8
    int field_0c;                // +0c
    int field_10;                // +10
};

class S411940Table {
public:
    int field_00;                // 0x00
    int field_04;                // 0x04
    short field_08;              // 0x08
    short field_0a;              // 0x0a
    unsigned char field_0c;      // 0x0c
    unsigned char field_0d;      // 0x0d
    char pad_0e[0x10 - 0x0e];
    int lead_zero;              // 0x10, also the prior record's last field
    S411940Entry entries[16];   // 0x14, stride 0x18

    char* Init_411940();
};

MATCH_FUNC(0x411940)
char* S411940Table::Init_411940()
{
    this->field_08 = -1;
    this->field_00 = 0;
    this->field_04 = 0;
    this->field_0a = -1;
    this->field_0c = 0;
    this->field_0d = 0;
    char* result = (char*)this + 0x14;
    int count = 16;
    do {
        *(int*)(result - 4) = 0;
        *(short*)result = -1;
        *(int*)(result + 4) = 0;
        *(int*)(result + 8) = 0;
        *(int*)(result + 0xc) = 0;
        *(int*)(result + 0x10) = 0;
        result += 0x18;
        --count;
    } while (count);
    return result;
}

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

// 0x41C800 — per-slot 32-byte stats block, accumulate and update high-water.
struct S41C800Stats {
    char pad_00[0x554];
    unsigned accumulated;        // 0x554
    char pad_558[0x568 - 0x558];
    unsigned last;               // 0x568
    unsigned high_water;         // 0x56c
};


MATCH_FUNC(0x41C800)
void* C_vt61DF78::Add_41C800(int index, unsigned value)
{
    S41C800Stats* result = (S41C800Stats*)((char*)this + 32 * index);
    result->accumulated += value;
    *(volatile unsigned*)&result->last = value;
    if (value > result->high_water)
        result->high_water = value;
    return result;
}

// 0x41F6A0 — 12-byte record table lookup.

MATCH_FUNC(0x41F6A0)
void* C_vt61DF78::Entry_41F6A0(int index)
{
    int v2 = *(int*)((char*)this + 0x20c);
    if (!v2)
        return 0;
    return (void*)(v2 + 12 * index);
}

// 0x41F840 — validated short index into a record's pointer array.

MATCH_FUNC(0x41F840)
T41F840Player* C_vt61DF78::M_41F840()
{
    int v1 = *(int*)((char*)this + 0x41c);
    if (v1) {
        short count = *(short*)(v1 + 0x48);
        if (count >= 1) {
            short index = *(short*)(v1 + 0x94);
            if (index < count && index >= 0)
                return *(T41F840Player**)(*(int*)(v1 + 0x4c) + 4 * index);
        }
    }
    return 0;
}

// 0x41F880 — search a fixed nine-entry integer slot set.

MATCH_FUNC(0x41F880)
int C_vt61DF78::Find_41F880(int value)
{
    for (int i = 0; i < 9; ++i) {
        if (value == this->array_9E4[i])
            return i;
    }
    return -1;
}
// Batch 19: verified leaf helpers written manually as class methods.
// Each body is a direct translation of Source/autopilot/auto_*.c, keeping the
// decompiler's arithmetic, operand order and control flow, with `self[N]`
// replaced by declared fields at the same byte offsets.

// 0x406170 — dereference a member pointer if present.
class S406170 {
public:
    char pad_00[8];
    int* field_08;                // 0x08

    int Get_406170();
};

MATCH_FUNC(0x406170)
int S406170::Get_406170()
{
    int* v1 = this->field_08;
    if (v1)
        return *v1;
    else
        return 0;
}

// 0x410700 — when the first field is 2, clear the second.
class S410700 {
public:
    int field_00;                 // 0x00
    int field_04;                 // 0x04

    void Clear_410700();
};

MATCH_FUNC(0x410700)
void S410700::Clear_410700()
{
    if (this->field_00 == 2)
        this->field_04 = 0;
}

class S410410 {
public:
    char pad_00[0xea4];
    int field_ea4;
    int array_ea8[0x100];
    int field_1e0;
    void Pop_410410();
};
MATCH_FUNC(0x410410)
void S410410::Pop_410410()
{
    int i = field_ea4 - 1;
    field_ea4 = i;
    *(int*)((char*)this + 0x1e0) = array_ea8[i];
}

class S410680 {
public:
    S410680* Init_410680();
};
MATCH_FUNC(0x410680)
S410680* S410680::Init_410680()
{
    int zero = 0;
    *(int*)((char*)this) = zero;
    *(int*)((char*)this + 4) = zero;
    *(int*)((char*)this + 8) = zero;
    *(unsigned char*)((char*)this + 0xc) = zero;
    *(int*)((char*)this + 0x10) = zero;
    *(unsigned char*)((char*)this + 0x14) = zero;
    *(unsigned char*)((char*)this + 0x15) = zero;
    *(unsigned char*)((char*)this + 0x16) = zero;
    *(unsigned char*)((char*)this + 0x17) = zero;
    return this;
}

struct S411900Entry {
    int field_0;
    unsigned short field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
};

class S411900 {
public:
    int field_0;
    int field_4;
    unsigned short field_8;
    unsigned short field_a;
    unsigned char field_c;
    unsigned char field_d;
    S411900Entry entries_10[16];
    S411900* Init_411900();
};
MATCH_FUNC(0x411900)
S411900* S411900::Init_411900()
{
    field_0 = 0;
    field_4 = 0;
    field_8 = 0xffff;
    field_a = 0xffff;
    field_c = 0;
    field_d = 0;
    for (int i = 0; i < 16; i++) {
        entries_10[i].field_0 = 0;
        entries_10[i].field_4 = 0xffff;
        entries_10[i].field_8 = 0;
        entries_10[i].field_c = 0;
        entries_10[i].field_10 = 0;
        entries_10[i].field_14 = 0;
    }
    return this;
}

class S409E60 {
public:
    unsigned char field_0;
    char pad_01[3];
    void* field_4;
    unsigned char field_8;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    S409E60* Init_409E60();
};

MATCH_FUNC(0x409E60)
S409E60* S409E60::Init_409E60()
{
    field_0 = 0;
    field_4 = 0;
    field_8 = 0;
    field_9 = 0;
    field_a = 0;
    field_b = 0;
    return this;
}

class S40SetImmBulk {
public:
    void Set_407C90();
    void Set_409E80();
    void Set_40A0C0();
};

MATCH_FUNC(0x409E80)
void S40SetImmBulk::Set_409E80()
{
    *(int*)((char*)this + 0x4) = 0x0;
}
#include "app/S40SetBulk.hpp"

MATCH_FUNC(0x409E10)
void S40SetBulk::SetByte_409E10(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x3c) = v;
}

MATCH_FUNC(0x40A150)
void S40SetBulk::SetInt_40A150(int v)
{
    *(int*)((char*)this + 0x50) = v;
}

MATCH_FUNC(0x40A160)
void S40SetBulk::SetInt_40A160(int v)
{
    *(int*)((char*)this + 0x54) = v;
}

MATCH_FUNC(0x40A170)
void S40SetBulk::SetInt_40A170(int v)
{
    *(int*)((char*)this + 0x58) = v;
}

MATCH_FUNC(0x40A180)
void S40SetBulk::SetInt_40A180(int v)
{
    *(int*)((char*)this + 0x68) = v;
}

MATCH_FUNC(0x40A3A0)
void S40SetBulk::SetInt_40A3A0(int v)
{
    *(int*)((char*)this + 0x80) = v;
}

MATCH_FUNC(0x40A3B0)
void S40SetBulk::SetInt_40A3B0(int v)
{
    *(int*)((char*)this + 0x84) = v;
}

MATCH_FUNC(0x40A3C0)
void S40SetBulk::SetInt_40A3C0(int v)
{
    *(int*)((char*)this + 0x88) = v;
}

MATCH_FUNC(0x40A420)
void S40SetBulk::SetInt_40A420(int v)
{
    *(int*)((char*)this + 0xa0) = v;
}

MATCH_FUNC(0x40A440)
void S40SetBulk::SetInt_40A440(int v)
{
    *(int*)((char*)this + 0xa4) = v;
}

MATCH_FUNC(0x40A450)
void S40SetBulk::SetInt_40A450(int v)
{
    *(int*)((char*)this + 0xa8) = v;
}

MATCH_FUNC(0x40A470)
void S40SetBulk::SetByte_40A470(unsigned char v)
{
    *(unsigned char*)((char*)this + 0xac) = v;
}

MATCH_FUNC(0x40B650)
void S40SetBulk::SetInt_40B650(int v)
{
    *(int*)((char*)this + 0x74) = v;
}

MATCH_FUNC(0x40B660)
void S40SetBulk::SetInt_40B660(int v)
{
    *(int*)((char*)this + 0x78) = v;
}

MATCH_FUNC(0x40B6A0)
void S40SetBulk::SetInt_40B6A0(int v)
{
    *(int*)((char*)this + 0x7c) = v;
}

class S4118C0 {
public:
    char pad_00[0xc];
    int array_c[(0x6c - 0xc) / 4];
    int count_6c;
    int Get_4118C0(int index);
};

MATCH_FUNC(0x4118C0)
int S4118C0::Get_4118C0(int index)
{
    if (index < 0 || index >= count_6c)
        return -1;
    return array_c[index];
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

class S41A420 {
public:
    void* vtbl_0;
    int field_4;
    int field_8;
    S41A420* Init_41A420(int v);
};

MATCH_FUNC(0x41A420)
S41A420* S41A420::Init_41A420(int v)
{
    vtbl_0 = (void*)0x61ddb0;
    field_4 = 0;
    field_8 = v;
    return this;
}

// Family at 0x41C860: a table of 32-byte entries starting at +0x554. The
// three dword getters and the setter all index the same entry array:
//   entry+0x00 -> this+0x554 (M_41C8C0)
//   entry+0x04 -> this+0x558 (M_41C880)
//   entry+0x14 -> this+0x568 (M_41C8A0, written by M_41C860)
struct Entry32_554 {
    int field_0;              // +0x00
    int field_4;              // +0x04
    char pad_08[0x14 - 0x08];
    int field_14;             // +0x14
    char pad_18[0x20 - 0x18];
};


MATCH_FUNC(0x41C8C0)
unsigned C_vt61DF78::M_41C8C0(int index)
{
    return stats_554[index].total_00;
}

MATCH_FUNC(0x41C880)
unsigned C_vt61DF78::M_41C880(int index)
{
    return stats_554[index].field_04;
}

MATCH_FUNC(0x41C8A0)
unsigned C_vt61DF78::M_41C8A0(int index)
{
    return stats_554[index].last_14;
}

MATCH_FUNC(0x41C860)
void C_vt61DF78::M_41C860(int index, int value)
{
    stats_554[index].last_14 = value;
}

class S41GetBulk {
public:
    int Get_411590();
    int Get_41A060(int a,int b,int c,int d);
};

MATCH_FUNC(0x41C8E0)
unsigned C_vt61DF78::Get_41C8E0()
{
    return *(unsigned*)((char*)this + 0x540);
}

class S41SetImmBulk {
public:
    void Set_4106A0();
    void Set_411420();
};

MATCH_FUNC(0x4106A0)
void S41SetImmBulk::Set_4106A0()
{
    *(int*)((char*)this + 0x10) = 0x0;
}
class S40A140 {
public:
    char pad_00[0x68];
    int Get_40A140();
};
class S40A310 {
public:
    char pad_00[0x74];
    int Get_40A310();
};
class S40B630 {
public:
    char pad_00[0x78];
    int Get_40B630();
};
class S40B640 {
public:
    char pad_00[0x7c];
    int Get_40B640();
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
class S409F40 {
public:
    char pad_00[0x0];
    int Get_409F40();
};
class S4107E0 {
public:
    char pad_00[0xc];
    int Get_4107E0();
};
MATCH_FUNC(0x40A140)
int S40A140::Get_40A140()
{
    return *(int*)((char*)this + 0x68);
}
MATCH_FUNC(0x40A310)
int S40A310::Get_40A310()
{
    return *(int*)((char*)this + 0x74);
}
MATCH_FUNC(0x40B630)
int S40B630::Get_40B630()
{
    return *(int*)((char*)this + 0x78);
}
MATCH_FUNC(0x40B640)
int S40B640::Get_40B640()
{
    return *(int*)((char*)this + 0x7c);
}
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
MATCH_FUNC(0x409F40)
int S409F40::Get_409F40()
{
    return *(unsigned char*)((char*)this + 0x0);
}
MATCH_FUNC(0x4107E0)
int S4107E0::Get_4107E0()
{
    return *(unsigned char*)((char*)this + 0xc);
}

// sub_405860 (VA 0x405860) - member: walks the list at +8 and calls virtual
// slot 0x10 on each node's object at +0.
struct N405860 {
    char* obj_0;
    N405860* next_4;
};
class T405860 {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vat_10();
};
class T4058C0Target {
public:
    char pad_00[8];
    N405860* field_8;
    void Clear_405860();
};

MATCH_FUNC(0x405860)
void T4058C0Target::Clear_405860()
{
    N405860* n = field_8;
    while (n != 0) {
        ((T405860*)n->obj_0)->Vat_10();
        n = n->next_4;
    }
}

// sub_4061B0 (VA 0x4061B0, 0xB bytes) - member getter: reads the pointer at
// +8, then the pointer in its first dword, then its +0x30 dword; 0 if null.
class S4061B0 {
public:
    int M_4061B0();
};

MATCH_FUNC(0x4061B0)
int S4061B0::M_4061B0()
{
    char* obj = *(char**)((char*)this + 8);
    if (obj != 0)
        return *(int*)(*(char**)obj + 0x30);
    return 0;
}

// sub_40B680 (VA 0x40B680, 0xF bytes) - member: decrements field_7c, clamped
// at 0.
class S40B680 {
public:
    void M_40B680();
};

MATCH_FUNC(0x40B680)
void S40B680::M_40B680()
{
    int* f = (int*)this;
    if (--f[0x7c / 4] < 0)
        f[0x7c / 4] = 0;
}

// sub_40E270 (VA 0x40E270) - member: element index of the pointer array at
// +8, bounded by the signed word count at +6; out of range returns the global
// object 0x662BE4.
extern char g_662BE4;
class S40E270 {
public:
    char pad_00[6];
    short count_6;
    char** items_8;
    char* M_40E270(int index);
};

MATCH_FUNC(0x40E270)
char* S40E270::M_40E270(int index)
{
    if (index < 0 || index >= count_6)
        return (char*)&g_662BE4;
    return items_8[index];
}

// sub_40E2A0 (VA 0x40E2A0, 0xB bytes) - member getter: signed word at
// [+0x28]->+8, or -1 when the +0x28 pointer is null.
class S40E2A0 {
public:
    int M_40E2A0();
};

MATCH_FUNC(0x40E2A0)
int S40E2A0::M_40E2A0()
{
    char* p = *(char**)((char*)this + 0x28);
    if (p == 0)
        return -1;
    return (int)*(short*)(p + 8);
}

// sub_410500 (VA 0x410500) - member: appends field_1e0 to the array at +0xea8
// using the count at +0xea4, then bumps the count.
class S410500 {
public:
    char pad_00[0x1e0];
    int field_1e0;
    char pad_1e4[0xea4 - 0x1e4];
    int count_ea4;
    int arr_ea8[1];

    void M_410500();
};

MATCH_FUNC(0x410500)
void S410500::M_410500()
{
    arr_ea8[count_ea4] = field_1e0;
    count_ea4++;
}

// sub_4106F0 (VA 0x4106F0, 0xF bytes) - member: when state at +0 is 3, calls
// the member-function pointer at +0x10 and stores its result at +8.
class S4106F0 {
public:
    int state_0;              // +0x00
    char pad_04[0x08 - 0x04];
    int field_8;              // +0x08
    char pad_0C[0x10 - 0x0C];
    int (S4106F0::*fn_10)();  // +0x10

    void M_4106F0();
};

MATCH_FUNC(0x4106F0)
void S4106F0::M_4106F0()
{
    if (state_0 == 3)
        field_8 = (this->*fn_10)();
}

// sub_411AF0 (VA 0x411AF0) - member: writes -1 into entry (b + 10*a) of an
// int table that starts one entry before +0x00 (-0x28 bytes).
class S411AF0 {
public:
    void M_411AF0(int a, int b);
    void M_411B10(int a, int b, int c);
    int M_411B40(int a, int b);
};
struct T411B40 { char pad_00[0x10]; unsigned int field_10; };

MATCH_FUNC(0x411AF0)
void S411AF0::M_411AF0(int a, int b)
{
    int idx = b + a * 10;
    *(int*)((char*)this + idx * 4 - 0x28) = -1;
}

// 0x411B10 — stamp entry (b + 10*a) with the owner's +0x10 counter plus
// c * 1000 (the table M_411B40 tests against).
MATCH_FUNC(0x411B10)
void S411AF0::M_411B10(int a, int b, int c)
{
    *(int*)((char*)this + (b + a * 10) * 4 - 0x28) = (*(T411B40**)this)->field_10 + c * 1000;
}

// 0x411B40 — entry (b + 10*a) of the same table: 0 if unset (-1), else
// whether the owner's +0x10 counter has reached it.
MATCH_FUNC(0x411B40)
int S411AF0::M_411B40(int a, int b)
{
    unsigned int v = *(unsigned int*)((char*)this + (b + a * 10) * 4 - 0x28);
    if (v == (unsigned int)-1)
        return 0;
    return (*(T411B40**)this)->field_10 >= v;
}

// sub_41F5F0 (VA 0x41F5F0, 0x11 bytes) - member: calls the global function
// pointer 0x61C2F4 with (field_28, 0x10, 0, 0).
extern void (__stdcall *g_61C2F4)(int, int, int, int);

MATCH_FUNC(0x41F5F0)
void C_vt61DF78::M_41F5F0()
{
    g_61C2F4(*(int*)((char*)this + 0x28), 0x10, 0, 0);
}


MATCH_FUNC(0x41F6C0)
int C_vt61DF78::M_41F6C0(int index)
{
    int* p = *(int**)((char*)this + 0x7c);
    if (p == 0) { return 0; }
    return p[index];
}

// sub_41F6E0 (VA 0x41F6E0) - member getter over the int array at +0x8c, bounded
// by the signed word count at +0x88; 0 when null/out of range.

MATCH_FUNC(0x41F6E0)
int C_vt61DF78::Hook_41F6E0(int i)
{
    if (field_8c == 0 || i < 0 || i >= field_88)
        return 0;
    return ((int*)field_8c)[i];
}

// Small app-region increment members.
class S40A3D0 {
public:
    char pad_00[0x88];
    int count_88;

    void Inc_40A3D0();
};
MATCH_FUNC(0x40A3D0)
void S40A3D0::Inc_40A3D0()
{
    ++count_88;
}

class S40A410 {
public:
    char pad_00[0xa0];
    int count_a0;

    void Inc_40A410();
};
MATCH_FUNC(0x40A410)
void S40A410::Inc_40A410()
{
    ++count_a0;
}

class S40B670 {
public:
    char pad_00[0x7c];
    int count_7c;

    void Inc_40B670();
};
MATCH_FUNC(0x40B670)
void S40B670::Inc_40B670()
{
    ++count_7c;
}

MATCH_FUNC(0x41C840)
void C_vt61DF78::Inc_41C840()
{
    ++field_534;
}

MATCH_FUNC(0x41C850)
void C_vt61DF78::Inc_41C850()
{
    ++field_538;
}

// 0x41CF60 — tail-forward through the pointer at +0x1c.
class T465010 {
public:
    void Other_465010();
};

MATCH_FUNC(0x41CF60)
void C_vt61DF78::M_41CF60()
{
    ((T465010*)field_1C)->Other_465010();
}

// 0x40EB90 — free __cdecl forwarding call with one argument.
class T40DE50 {
public:
    int Other_40DE50(int a2);
};
class S40EB90 {
public:
    int M_40EB90(int a2);
};
MATCH_FUNC(0x40EB90)
int S40EB90::M_40EB90(int a2)
{
    return ((T40DE50*)this)->Other_40DE50(a2);
}

// 0x41F8A0 — pass the window handle at +0x28 to the global API slot.
extern int (__stdcall *g_61C2CC)(void* hwnd);
MATCH_FUNC(0x41F8A0)
int C_vt61DF78::M_41F8A0()
{
    return g_61C2CC(*(void**)((char*)this + 0x28));
}

// 0x41FAA0 — forward an int through the object at +0x1e8.
class T48B3C0 {
public:
    int Other_48B3C0(int a1);
};
MATCH_FUNC(0x41FAA0)
int C_vt61DF78::M_41FAA0(int a1)
{
    return ((T48B3C0*)field_1E8)->Other_48B3C0(a1);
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

class Td4057d0 {
public:
    void Other_4057d0();
};
class Sd4057B0 {
public:
    Sd4057B0* D_4057B0(int flags);
};
MATCH_FUNC(0x4057B0)
Sd4057B0* Sd4057B0::D_4057B0(int flags)
{
    ((Td4057d0*)this)->Other_4057d0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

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

class Td41c330 {
public:
    void Other_41c330();
};
class Sd41BC60 {
public:
    Sd41BC60* D_41BC60(int flags);
};
MATCH_FUNC(0x41BC60)
Sd41BC60* Sd41BC60::D_41BC60(int flags)
{
    ((Td41c330*)this)->Other_41c330();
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

// 0x402990 — three-argument constructor wrapper with type word 0xa.
extern char g_vt_61C62C;
#include "app/Tc4095A0.hpp"
class Sc402990 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    Sc402990* Init_402990(int a1, int a2);
};
MATCH_FUNC(0x402990)
Sc402990* Sc402990::Init_402990(int a1, int a2)
{
    ((Tc4095A0*)this)->Other_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_61C62C;
    this->type_04 = 0xa;
    return this;
}

// 0x405680 — three-argument constructor wrapper with type word 0xd.
extern char g_vt_61C9D4;
class Sc405680 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    Sc405680* Init_405680(int a1, int a2);
};
MATCH_FUNC(0x405680)
Sc405680* Sc405680::Init_405680(int a1, int a2)
{
    ((Tc4095A0*)this)->Other_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_61C9D4;
    this->type_04 = 0xd;
    return this;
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

// 0x408ED0 — three-argument constructor wrapper with type word 0xc.
extern char g_vt_61D1D8;
class Sc408ED0 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    Sc408ED0* Init_408ED0(int a1, int a2);
};
MATCH_FUNC(0x408ED0)
Sc408ED0* Sc408ED0::Init_408ED0(int a1, int a2)
{
    ((Tc4095A0*)this)->Other_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_61D1D8;
    this->type_04 = 0xc;
    return this;
}

// 0x4039B0 — two-argument constructor wrapper with type word 4.
extern char g_vt_61C800f;
class Sc4039B0 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    Sc4039B0* Init_4039B0(int a1, int a2);
};
MATCH_FUNC(0x4039B0)
Sc4039B0* Sc4039B0::Init_4039B0(int a1, int a2)
{
    ((Tc4095A0*)this)->Other_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_61C800f;
    this->type_04 = 4;
    return this;
}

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

extern void __stdcall sub_4098D0(void* a1);

// 0x403F50 — clear six sub-fields then the +0x51 byte.
class Sc403F50 {
public:
    char pad_00[0x40];
    int field_40;                 // +0x40
    char field_44;                // +0x44
    char field_45;                // +0x45
    char pad_46[2];
    int field_48;                 // +0x48
    int field_4c;                 // +0x4C
    char field_50;                // +0x50
    char field_51;                // +0x51
    void M_403F50(void* a1);
};
MATCH_FUNC(0x403F50)
void Sc403F50::M_403F50(void* a1)
{
    sub_4098D0(a1);
    sub_4BEBD0((int)a1, &this->field_40, 4);
    sub_4BEBD0((int)a1, &this->field_44, 1);
    sub_4BEBD0((int)a1, &this->field_45, 1);
    sub_4BEBD0((int)a1, &this->field_48, 4);
    sub_4BEBD0((int)a1, &this->field_4c, 4);
    sub_4BEBD0((int)a1, &this->field_50, 1);
    sub_4BEBD0((int)a1, &this->field_51, 1);
}

extern float g_61c584;
// Node at [this+0x30] used by the 0x4053A0/0x4053F0 guards.
class T4053A0Node {
public:
    char pad_00[0x14];
    unsigned short field_14;      // +0x14
    char pad_16[0x1e];
    int field_34;                 // +0x34
    char pad_38[8];
    int field_40;                 // +0x40
};
// Data at [this+0x08] used by the same guards.
class T4053A0Data {
public:
    char pad_00[0x44];
    float field_44;               // +0x44
    char pad_48[4];
    unsigned short field_4c;      // +0x4C
};

// 0x4053A0 — guard on the +0x30 node id, then float threshold lookup.
class Sc4053A0 {
public:
    char pad_00[8];
    T4053A0Data* field_08;        // +0x08
    char pad_0c[0x24];
    T4053A0Node* field_30;        // +0x30
    int field_34;                 // +0x34
    char pad_38[8];
    int field_40;                 // +0x40
    int M_4053A0();
};
MATCH_FUNC(0x4053A0)
int Sc4053A0::M_4053A0()
{
    T4053A0Node* node = this->field_30;
    unsigned short id = node->field_14;
    if (id != 0xffff)
    {
        T4053A0Data* data = this->field_08;
        if (data->field_4c == id)
        {
            int value = (int)data->field_44;
            if (value > g_61c584)
            {
                if (node->field_40 != 0)
                    return node->field_40;
            }
        }
    }
    return node->field_34;
}

// 0x4053F0 — same id/threshold guard, default value from the nested pointers.
class T4053F0Inner {
public:
    char pad_00[0x18];
    int field_18;                 // +0x18
};
class Sc4053F0 {
public:
    char pad_00[8];
    void* field_08;               // +0x08
    char pad_0c[0x24];
    T4053A0Node* field_30;        // +0x30
    int M_4053F0();
};
MATCH_FUNC(0x4053F0)
int Sc4053F0::M_4053F0()
{
    T4053A0Node* node = this->field_30;
    unsigned short id = node->field_14;
    if (id != 0xffff)
    {
        void* data = this->field_08;
        if (id == *(unsigned short*)((char*)data + 0x4c))
        {
            int value = (int)*(float*)((char*)data + 0x44);
            if (value > g_61c584)
            {
                if (node->field_40 != 0)
                    return node->field_40;
            }
        }
    }
    return ((T4053F0Inner*)*(int*)((char*)this->field_08 + 8))->field_18;
}

// 0x40A370 — bounded index lookup into the +0x90 slot array.
class Sc40A370 {
public:
    char pad_00[0x90];
    int field_90[2];              // +0x90, indices 1..2 used
    int Get_40A370(int a1);
};
MATCH_FUNC(0x40A370)
int Sc40A370::Get_40A370(int a1)
{
    if (a1 < 1 || a1 > 2)
        return -1;
    return this->field_90[a1];
}

// 0x4029C0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_61C62Cf;
extern void __stdcall sub_409600(int a1, int a2);
class Sc4029C0 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x1a];
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    char pad_2c[4];
    int field_30;                 // +0x30
    Sc4029C0* Init_4029C0(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x4029C0)
Sc4029C0* Sc4029C0::Init_4029C0(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    *(void**)this = &g_vt_61C62Cf;
    this->type_04 = 0xa;
    this->field_20 = a3;
    this->field_24 = a4;
    this->field_28 = a5;
    return this;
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

// 0x4062D0 — two-argument constructor wrapper, fields +0x30 and +0x40.
extern char g_vt_61CB58f;
class Sc4062D0 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x2a];
    int field_30;                 // +0x30
    char pad_34[0xc];
    float field_40;               // +0x40
    Sc4062D0* Init_4062D0(int a1, int a2);
};
MATCH_FUNC(0x4062D0)
Sc4062D0* Sc4062D0::Init_4062D0(int a1, int a2)
{
    sub_409600(a1, 1);
    *(void**)this = &g_vt_61CB58f;
    this->type_04 = 0x15;
    this->field_30 = a2;
    this->field_40 = 120.0f;
    return this;
}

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

// 0x403EF0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_61C8E4f;
class Sc403EF0 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x1a];
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    char pad_2c[4];
    int field_30;                 // +0x30
    char pad_34[0xc];
    int field_40;                 // +0x40
    char byte_44;                 // +0x44
    char byte_45;                 // +0x45
    char pad_46[2];
    int field_48;                 // +0x48
    int field_4c;                 // +0x4c
    char byte_50;                 // +0x50
    char byte_51;                 // +0x51
    Sc403EF0* Init_403EF0(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x403EF0)
Sc403EF0* Sc403EF0::Init_403EF0(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    *(void**)this = &g_vt_61C8E4f;
    this->type_04 = 5;
    this->field_20 = a3;
    this->field_24 = a4;
    this->byte_45 = 0;
    this->field_48 = 0;
    this->field_4c = 0;
    this->byte_50 = 0;
    this->byte_51 = 0;
    this->field_28 = a5;
    this->field_40 = -1;
    this->byte_44 = 1;
    return this;
}

// 0x4039E0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_61C800f;
class Sc4039E0 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x1a];
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    char pad_2c[4];
    int field_30;                 // +0x30
    Sc4039E0* Init_4039E0(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x4039E0)
Sc4039E0* Sc4039E0::Init_4039E0(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    *(void**)this = &g_vt_61C800f;
    this->type_04 = 4;
    this->field_20 = a3;
    this->field_24 = a4;
    this->field_28 = a5;
    return this;
}

// 0x408F00 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_61D1D8f;
class Sc408F00 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x1a];
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    char pad_2c[4];
    int field_30;                 // +0x30
    Sc408F00* Init_408F00(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x408F00)
Sc408F00* Sc408F00::Init_408F00(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    *(void**)this = &g_vt_61D1D8f;
    this->type_04 = 0xc;
    this->field_20 = a3;
    this->field_24 = a4;
    this->field_28 = a5;
    return this;
}

// 0x41D670 — dispatch four args plus the global object through the +0x8 slot.
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
typedef int (__stdcall* T41D670Fn)(void* obj, int a1, int a2, int a3, int a4);
class T41D670Target {
public:
    char pad_00[8];
    T41D670Fn slot_08;            // +0x08 dispatch slot
};
class T41D670Obj {
public:
    T41D670Target* field_0;       // +0x00 slot table
};
MATCH_FUNC(0x41D670)
int __stdcall sub_41D670(int a1, int a2, int a3, int a4)
{
    T41D670Obj* p = ((T41D670Obj*)ADDR(g_6645c4));
    if (p != 0)
        return p->field_0->slot_08(p, a1, a2, a3, a4);
    return 0;
}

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


// 0x41F8B0 — one-shot latch: if +0x1F4 is unset, either run 0x48B4F0 on the
// +0x1E8 object or publish +0x28/-0xC/+0x1FC through the two global calls,
// then mark +0x1F4.
class T41F8B0Obj48B4F0 {
public:
    void M_48B4F0();
};
extern void (__stdcall *g_61C284)(int a1);
extern void (__stdcall *g_61C288)(int a1, int a2, int a3);

MATCH_FUNC(0x41F8B0)
void C_vt61DF78::M_41F8B0()
{
    if (field_1f4 != 0)
        return;
    if (field_74 != 0 && field_1f8 == 0)
        ((T41F8B0Obj48B4F0*)field_1E8)->M_48B4F0();
    else
    {
        g_61C284(field_1fc);
        g_61C288((int)field_28, -0xc, field_1fc);
    }
    field_1f4 = 1;
}

// 0x41EFE0 — six-argument dialog font setup. Retrieve the dialog text into
// buf[0x100] through vtable slot +0x24 (0x65,buf,0x100), convert its charset
// byte via the matched 0x5FD067, build the 0x3C-byte LOGFONT-like font
// (height = -g_61c1a4(a3,0x60,0x48); width/escapement/orientation 0; weight
// a4; italic a6; underline 0; strikeout a5; charset the converted byte;
// out/clip precision 0; quality/pitch 2; facename copied from a2), then pass
// &font to g_61c03c.
class T41EFE0Font {
public:
    int lfHeight;                 // +0x00
    int lfWidth;                  // +0x04
    int lfEscapement;             // +0x08
    int lfOrientation;            // +0x0C
    int lfWeight;                 // +0x10
    unsigned char lfItalic;       // +0x14
    unsigned char lfUnderline;    // +0x15
    unsigned char lfStrikeOut;    // +0x16
    unsigned char lfCharSet;      // +0x17
    unsigned char lfOutPrecision; // +0x18
    unsigned char lfClipPrecision;// +0x19
    unsigned char lfQuality;      // +0x1A
    unsigned char lfPitchAndFamily; // +0x1B
    char lfFaceName[0x20];        // +0x1C
};
extern int __cdecl sub_5FD067(char* a1);
extern int (__stdcall *g_61c1a4)(int a1, int a2, int a3);
extern int (__stdcall *g_61c03c)(T41EFE0Font* a1);

#pragma intrinsic(memset, strcpy)
MATCH_FUNC(0x41EFE0)
int C_vt61DF78::M_41EFE0(int a1, char* a2, int a3, int a4, int a5, int a6)
{
    T41EFE0Font font;
    char buf[0x100];
    slot09_41C920(0x65, buf, 0x100);
    unsigned char charset = (unsigned char)sub_5FD067(buf);
    memset(&font, 0, 0x3c);
    font.lfHeight = -g_61c1a4(a3, 0x60, 0x48);
    font.lfWidth = 0;
    font.lfEscapement = 0;
    font.lfOrientation = 0;
    font.lfWeight = a4;
    font.lfItalic = (unsigned char)a6;
    font.lfUnderline = 0;
    font.lfStrikeOut = (unsigned char)a5;
    font.lfCharSet = charset;
    font.lfOutPrecision = 0;
    font.lfClipPrecision = 0;
    font.lfQuality = 2;
    font.lfPitchAndFamily = 2;
    strcpy(font.lfFaceName, a2);
    return g_61c03c(&font);
}

// 0x41EEE0 — dialog font options parser: read the first text field (0x100) via
// vtable slot +0x24; when empty return 0. Read a 0xA byte field at a2+1 and
// convert it through the matched 0x5FD067, read the 0xA field at a2+2, choose
// the size 0x2BC when the text contains "B"/"b" else 0x190, set italic when it
// contains "I"/"i", then run the 0x41EFE0 font setup with
// (a1, firstfield, converted, size, a3, italic).
extern char* __cdecl sub_5FCC80(char* a1, char* a2);
MATCH_FUNC(0x41EEE0)
int C_vt61DF78::M_41EEE0(int a1, int a2, int a3)
{
    char field3[0xc];
    char field2[0xc];
    char field1[0x100];
    slot09_41C920(a2, field1, 0x100);
    if (field1[0] == 0)
        return 0;
    slot09_41C920(a2 + 1, field2, 0xa);
    int converted = (int)sub_5FD067(field2);
    slot09_41C920(a2 + 2, field3, 0xa);
    int size = (sub_5FCC80(field3, (char*)ADDR(0x64d8e4)) != 0 ||
                sub_5FCC80(field3, (char*)ADDR(0x64d8e0)) != 0) ? 0x2bc : 0x190;
    int italic = (sub_5FCC80(field3, (char*)ADDR(0x64d8dc)) != 0 ||
                  sub_5FCC80(field3, (char*)ADDR(0x64d8d8)) != 0) ? 1 : 0;
    return M_41EFE0(a1, field1, converted, size, a3, italic);
}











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

// 0x411A40 — initialise an 0x50-word slot table: the argument goes into the
// first word and the remaining 80 slots are filled with -1.
class S411A40 {
public:
    int field_0;                  // +0x00
    int array_4[0x50];            // +0x04..+0x143
    S411A40* Init_411A40(int v);
    S411A40* Load_411A60(int fd, int owner);
    int Save_411AB0(int fd);
};
MATCH_FUNC(0x411A40)
S411A40* S411A40::Init_411A40(int v)
{
    field_0 = v;
    for (int i = 0; i < 0x50; i++)
        array_4[i] = -1;
    return this;
}

// 0x411A60 — load form of the slot table: owner into +0x00, then the 8x10
// slots read one word at a time (2-D indexing gives the original's
// spilled-this / counter-register shape).
MATCH_FUNC(0x411A60)
S411A40* S411A40::Load_411A60(int fd, int owner)
{
    field_0 = owner;
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 10; j++)
            sub_4BE980(fd, (char*)&((int (*)[10])array_4)[i][j], 4);
    return this;
}

// 0x411AB0 — save the 8x10 slots (owner word not written).
MATCH_FUNC(0x411AB0)
int S411A40::Save_411AB0(int fd)
{
    int* p = array_4;
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 10; j++) {
            sub_4BEBD0(fd, p, 4);
            p++;
        }
    return 1;
}

#pragma function(memset, strcpy)
