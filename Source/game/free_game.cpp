// free_game — game-region free functions migrated from Source/simple.
// Sections keep per-file order; preambles are carried only when the file's
// first marker lives in another module.
#include "Function.hpp"
#include "matched_mem.h"
extern "C" void* cv_s47_15e8;
extern "C" void* cv_s47_15f8;
extern "C" void* cv_s47_15fc;
extern "C" void* cv_s47_1604;
extern "C" void* cv_s47_1610;
extern "C" void* cv_config_ptr;
extern "C" int cv_ui_425650;
extern "C" int cv_ui_425680;
extern "C" int cv_ui_4256a0;


extern int g_66d4b0;
extern int g_66d4b4;
extern int g_66d4b8;

extern int g_66e3e8;
extern int g_66e3ec;
extern int g_66e3f0;

class S41EB30 {
public:
    char pad_00[0x564];
    void Init_41EB30();
};

class S437710 {
public:
    char pad_00[0x980];
    void Get_437710(int* a, int* b, int* c);
};
MATCH_FUNC(0x437710)
void S437710::Get_437710(int* a, int* b, int* c)
{
    *a = *(int*)((char*)this + 0x980);
    *b = *(int*)((char*)this + 0x984);
    *c = *(int*)((char*)this + 0x988);
}

class S40A0D0 {
public:
    S40A0D0* Ref_40A0D0();
};

// 0x426070 — ten-dword clear constructor, returns this.
class S426070 {
public:
    int field_0;                  // +0x00
    int field_4;                  // +0x04
    int field_8;                  // +0x08
    int field_c;                  // +0x0C
    int array_10[10];             // +0x10
    S426070* Init_426070();
};
MATCH_FUNC(0x426070)
S426070* S426070::Init_426070()
{
    field_0 = 0;
    field_8 = 0;
    field_4 = 0;
    field_c = 0;
    for (int i = 0; i < 10; ++i)
        array_10[i] = 0;
    return this;
}

class S4228E0 {
public:
    S4228E0* Ref_4228E0();
};
MATCH_FUNC(0x4228E0)
S4228E0* S4228E0::Ref_4228E0()
{
    return (S4228E0*)((char*)this + 4);
}

class S46A900 {
public:
    S46A900* Ref_46A900();
};

class S46A940 {
public:
    S46A940* Ref_46A940();
};

class S46A950 {
public:
    S46A950* Ref_46A950();
};

class S46A960 {
public:
    S46A960* Ref_46A960();
};

class S46A970 {
public:
    S46A970* Ref_46A970();
};

class S46AA10 {
public:
    S46AA10* Ref_46AA10();
};

extern int* g_6645c4;
MATCH_FUNC(0x439610)
int* Ref_439610()
{
    return (int*)((char*)*(int**)(((char*)ADDR(g_6645c4)) + 0x24) + 0xc3f);
}

class S407BF0 {
public:
    void M_407BF0(int, int, int, int, int, int);
};

class S407C50 {
public:
    void M_407C50(int);
};

class S408050 {
public:
    void M_408050(int, int);
};

class S408650 {
public:
    void M_408650(int);
};

class S409CB0 {
public:
    void M_409CB0(int, int, int);
};

class S41A030 {
public:
    void M_41A030(int, int, int, int);
};

class S41BC10 {
public:
    void M_41BC10(int, int, int, int, int);
};

class S43A080 {
public:
    void M_43A080(int, int, int, int, int, int, int, int, int);
};

MATCH_FUNC(0x43A080)
void S43A080::M_43A080(int, int, int, int, int, int, int, int, int)
{
}









class S4060A0 {
public:
    char pad_00[8];
    int field_8;
    bool Check_4060A0();
};

class S40F4A0 {
public:
    char pad_00[0xea4];
    int field_ea4;
    bool Check_40F4A0();
};

class S40F4B0 {
public:
    char pad_00[0xea4];
    int field_ea4;
    bool Check_40F4B0();
};

class S419810 {
public:
    char pad_00[0x180];
    int field_180;
    bool Check_419810();
};

class S42D210 {
public:
    char pad_00[0x1e38];
    int field_1e38;
    bool Check_42D210();
};
MATCH_FUNC(0x42D210)
bool S42D210::Check_42D210()
{
    return field_1e38 == 4;
}

class S431740 {
public:
    char pad_00[0x17e4];
    int field_17e4;
    bool Check_431740();
};
MATCH_FUNC(0x431740)
bool S431740::Check_431740()
{
    return field_17e4 != -1;
}

class S431750 {
public:
    char pad_00[0x1a50];
    int field_1a50;
    bool Check_431750();
};
MATCH_FUNC(0x431750)
bool S431750::Check_431750()
{
    return field_1a50 != -1;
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


// 0x41A0D0 / 0x41A110 — stack-built zero triples, returned through an out
// parameter. WIP: the original keeps an explicit 12-byte stack temporary
// (zero stores interleaved with the copy); VC6 /O2 folds every equivalent.
// 41F880 likewise differs: the original is a 31-byte loop with the next
// compare repeated at the top; VC6 emits a duplicated bottom compare.
struct S41A0D0Triple {
    int field_00;
    int field_04;
    int field_08;
};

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


// 0x41B610 — list head present, local flag set, and head->field70 bit 0.
class S41B610 {
public:
    char pad_00[4];
    int field_04;                // 0x04
    char pad_08[0x24 - 0x08];
    unsigned char field_24;      // 0x24

    bool Check_41B610();
};

// 0x41C800 — per-slot 32-byte stats block, accumulate and update high-water.
struct S41C800Stats {
    char pad_00[0x554];
    unsigned accumulated;        // 0x554
    char pad_558[0x568 - 0x558];
    unsigned last;               // 0x568
    unsigned high_water;         // 0x56c
};

class S41C800Table {
public:
    S41C800Stats* Add_41C800(int index, unsigned value);
};


// 0x41F6A0 — 12-byte record table lookup.
class S41F6A0Table {
public:
    char pad_00[0x20c];
    int records;                 // 0x20c

    void* Entry_41F6A0(int index);
};


// 0x41F840 — validated short index into a record's pointer array.
class S41F840Lookup {
public:
    char pad_00[0x41c];
    int records;                 // 0x41c

    int Entry_41F840();
};


// 0x41F880 — search a fixed nine-entry integer slot set.
class S41F880Slots {
public:
    char pad_00[0x9e4];
    int slots[9];                // 0x9e4

    int Find_41F880(int value);
};


// 0x42AF40 — count occupied 56-byte records under a base pointer.
class S42AF40 {
public:
    char pad_00[0x1dd8];
    int table;                   // 0x1dd8

    int Count_42AF40();
};

MATCH_FUNC(0x42AF40)
int S42AF40::Count_42AF40()
{
    int result = 0;
    int* v2 = (int*)(*(int*)((char*)this + 0x1dd8) + 4);
    int v3 = 502;
    do {
        if (*v2)
            ++result;
        v2 += 14;
        --v3;
    } while (v3);
    return result;
}

// 0x42DB70 — select an indexed record, with a special zero-length case.
class S42DB70Table {
public:
    char pad_00[0x10e0];
    int special_index;           // 0x10e0
    char pad_10e4[0x10f8 - 0x10e4];
    void* special_record;        // 0x10f8
    char pad_10fc[0x12c8 - 0x10fc];
    int records;                 // 0x12c8, stride 0x80
    char pad_12cc[0x12d8 - 0x12cc];
    unsigned short count;        // 0x12d8

    int Record_42DB70(unsigned index);
};

MATCH_FUNC(0x42DB70)
int S42DB70Table::Record_42DB70(unsigned index)
{
    if (index > *(unsigned short*)((char*)this + 0x12d8))
        return 0;
    if (index == *(int*)((char*)this + 0x10e0))
        return (int)((char*)this + 0x10f8);
    return (int)(*(int*)((char*)this + 0x12c8) + (index << 7));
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


// 0x410700 — when the first field is 2, clear the second.
class S410700 {
public:
    int field_00;                 // 0x00
    int field_04;                 // 0x04

    void Clear_410700();
};


// 0x41A410 — decrementing byte counter at +79. A member of the vtable class
// C_vt61CE24 (slot); the class itself remains address-labelled.
class S41A410 {
public:
    char pad_00[79];
    char field_4f;                // +79

    char Dec_41A410(int a2);
};

// 0x433E70 — report an object's two fields through out params when live.
class S433E70 {
public:
    char pad_00[0x14];
    int* field_14;                // 0x14
    unsigned char field_18;       // 0x18

    char Get_433E70(int* a2, int* a3);
};

MATCH_FUNC(0x433E70)
char S433E70::Get_433E70(int* a2, int* a3)
{
    if (!this->field_18)
        return 0;
    *a2 = *(int*)((char*)*(int*)((char*)this->field_14 + 0xc) + 8);
    *a3 = *(int*)((char*)*(int*)((char*)this->field_14 + 0xc) + 0xc);
    return 1;
}

// 0x437970 — record array indexed by dword stride 24.
class S437970 {
public:
    char pad_00[0x2580];
    int field_2580;                // count, self[2400]
    char pad_2584[0x2588 - 0x2584];

    int* Get_437970(int a2);
};

MATCH_FUNC(0x437970)
int* S437970::Get_437970(int a2)
{
    if (a2 < 0 || a2 > this->field_2580)
        return 0;
    else
        return (int*)((char*)this + 4 * 24 * a2);
}

// 0x4385F0 — lazy three-field initialisation guarded by the fourth.
class S4385F0 {
public:
    char pad_00[72*4];
    int field_120;                // self[72]
    char pad_124[80*4 - 72*4 - 4];
    int field_140;                // self[80]

    int Init_4385F0(int a2, int a3, int a4);
};

MATCH_FUNC(0x4385F0)
int S4385F0::Init_4385F0(int a2, int a3, int a4)
{
    int result = this->field_140;
    if (!result) {
        this->field_120 = a2;
        result = a4;
        *(int*)((char*)this + 76 * 4) = a3;
        this->field_140 = a4;
    }
    return result;
}

// 0x438840 — append into a 20-stride ring, wrapping the count at 20.
class S438840 {
public:
    char pad_00[144*4];
    unsigned count;               // self[144]
    int values[20][20];           // self[145...]

    void Append_438840(int a2, int a3);
};

MATCH_FUNC(0x438840)
void S438840::Append_438840(int a2, int a3)
{
    values[a2][count] = a3;
    if (++count >= 20)
        count = 0;
}

// 0x4388F0 — 1-based table read for indices 1..9.
class S4388F0 {
public:
    char pad_00[81*4];
    int values[10];               // self[81...]

    int Get_4388F0(unsigned a2);
};

MATCH_FUNC(0x4388F0)
int S4388F0::Get_4388F0(unsigned a2)
{
    if (a2 >= 1 && a2 <= 9)
        return this->values[a2];
    else
        return 0;
}

// 0x439D40 — clear 55 records of nine dwords, return the end pointer.
class S439D40 {
public:
    char pad_00[16*4];
    int records[55 * 9];          // self[16...]

    int* Clear_439D40();
};

MATCH_FUNC(0x439D40)
int* S439D40::Clear_439D40()
{
    int* result = ((int*)this) + 16;
    int v2 = 55;
    do {
        *(result - 1) = 0;
        *result = 0;
        result[1] = 0;
        result[2] = 0;
        result[3] = 0;
        result[4] = 0;
        result[5] = 0;
        result[6] = 0;
        *(result - 2) = 0;
        result += 9;
        --v2;
    } while (v2);
    return result;
}

// 0x43E7D0 — clear 0x200 records of three dwords (stride 12) at 0x667958.
struct S43E7D0 {
public:
    int field_00;                 // +0
    int field_04;                 // +4
    int field_08;                 // +8
};
extern S43E7D0 g_667958[0x200];

void sub_43E7D0();

// 0x43E7C0 — tail-call forwarder to the array clear.
MATCH_FUNC(0x43E7C0)
void sub_43E7C0()
{
    sub_43E7D0();
}

MATCH_FUNC(0x43E7D0)
void sub_43E7D0()
{
    int n = 0x200;
    S43E7D0* p = &g_667958[0];
    do {
        p->field_00 = 0;
        p->field_04 = 0;
        p->field_08 = 0;
        ++p;
    } while (--n);
}

// 0x43EBB0 — bounded 1-based dword table, -1 for invalid.
class S43EBB0 {
public:
    int field_00;
    int field_04;                 // self[1], count
    int values[0x100];            // self[2...]

    int Get_43EBB0(int a2);
};

MATCH_FUNC(0x43EBB0)
int S43EBB0::Get_43EBB0(int a2)
{
    if (a2 < 0 || a2 >= this->field_04)
        return -1;
    else
        return this->values[a2];
}

// 0x43EC00 — bounded table returning a dword value.
class S43EC00 {
public:
    char pad_00[42*4];
    int count;                    // self[42]
    int values[0x100];            // self[43...]

    int Get_43EC00(int a2);
};

MATCH_FUNC(0x43EC00)
int S43EC00::Get_43EC00(int a2)
{
    if (a2 < 0 || a2 >= this->count)
        return 0;
    else
        return this->values[a2];
}

// 0x43EC20 — bounded record address, dword stride 40.
class S43EC20 {
public:
    char pad_00[42*4];
    int count;                    // self[42]
    char pad_ac[83*4 - 42*4 - 4];
    int records[0x100];           // self[83...]

    int Get_43EC20(int a2);
};

MATCH_FUNC(0x43EC20)
int S43EC20::Get_43EC20(int a2)
{
    if (a2 < 0 || a2 >= this->count)
        return 0;
    else
        return (int)&this->records[40 * a2];
}

class S406220 {
public:
    void Clear_406220(char* p);
};

class S41AF50 {
public:
    char pad_00[0x14];
    void Set_41AF50(unsigned short v);
};

class S4BCE90 {
public:
    char pad_00[0x102];
    void Set_4BCE90(unsigned short v);
};

class S525870 {
public:
    char pad_14[0x14];
    unsigned char field_14;
    char pad_15[7];
    int field_1c;
    void Set_525870(int unused);
};

class S437960 {
public:
    char pad_00[0x2580];
    int field_2580;
    int Inc_437960();
};
MATCH_FUNC(0x437960)
int S437960::Inc_437960()
{
    int value = field_2580;
    ++value;
    field_2580 = value;
    return value;
}

class S438690 {
public:
    char pad_00[0x210];
    int field_210;
    int Inc_438690();
};
MATCH_FUNC(0x438690)
int S438690::Inc_438690()
{
    int value = field_210;
    ++value;
    field_210 = value;
    return value;
}

class S4118B0 {
public:
    void Init_4118B0();
};

class S41ADA0 {
public:
    void Init_41ADA0();
};

class S43F8B0 {
public:
    S43F8B0* Reset_43F8B0();
};
MATCH_FUNC(0x43F8B0)
S43F8B0* S43F8B0::Reset_43F8B0()
{
    *(int*)((char*)this) = 0;
    *(int*)((char*)this + 4) = 0;
    *(int*)((char*)this + 8) = 0;
    return this;
}

class S410680 {
public:
    S410680* Init_410680();
};

class S4373F0 {
public:
    S4373F0* Init_4373F0();
};
MATCH_FUNC(0x4373F0)
S4373F0* S4373F0::Init_4373F0()
{
    int zero = 0;
    *(int*)((char*)this) = zero;
    *(int*)((char*)this + 4) = zero;
    *(unsigned char*)((char*)this + 8) = zero;
    *(int*)((char*)this + 0x10) = zero;
    *(int*)((char*)this + 0x14) = zero;
    *(int*)((char*)this + 0x18) = zero;
    *(int*)((char*)this + 0x1c) = -1;
    *(int*)((char*)this + 0xc) = zero;
    return this;
}

class S423A70 {
public:
    int field_0;
    int field_4;
    int field_8;
    char pad_0c[0x14 - 0x0c];
    unsigned char field_14;
    char pad_15[0x1c - 0x15];
    int field_1c;
    char pad_20[0x420 - 0x20];
    unsigned char field_420;
    char pad_421[0x524 - 0x421];
    int field_524;
    int field_528;
    int field_52c;
    int field_530;
    char pad_534[0x53c - 0x534];
    int field_53c;
    int field_540;
    char pad_544[0x548 - 0x544];
    int field_548;
    S423A70* Init_423A70();
};
MATCH_FUNC(0x423A70)
S423A70* S423A70::Init_423A70()
{
    field_4 = 0;
    field_0 = 0;
    field_8 = -1;
    field_14 = 0;
    field_1c = -1;
    field_524 = 0;
    field_420 = 0;
    field_540 = 0;
    field_52c = 1;
    field_53c = 1;
    field_528 = 1;
    field_530 = 0;
    field_548 = 0;
    return this;
}

class S407BD0 {
public:
    bool M_407BD0(int unused);
};



class S411C20 {
public:
    int M_411C20(int unused);
};

class S415750 {
public:
    int M_415750(int unused);
};

class S41AF90 {
public:
    bool M_41AF90(int unused);
};

class S41BC30 {
public:
    int M_41BC30(int a, int b, int c, int d, int e, int f);
};

class S41BC40 {
public:
    int M_41BC40(int a, int b, int c, int d, int e);
};

class S41BC50 {
public:
    int M_41BC50(int a, int b);
};

class S4FA920 {
public:
    int M_4FA920(int a, int b);
};

class S589AE0 {
public:
    int M_589AE0(int unused);
};

class S5A4A60 {
public:
    int M_5A4A60(int a, int b, int c, int d, int e);
};

MATCH_FUNC(0x422E00)
int M_422E00()
{
    return 0x32;
}




class S43FAB0 {
public:
    S43FAB0* Self_43FAB0();
};
MATCH_FUNC(0x43FAB0)
S43FAB0* S43FAB0::Self_43FAB0()
{
    return this;
}

class S412BC0 {
public:
    char pad_00[4];
    int* field_4;
    int Get_412BC0();
};

class S421FB0 {
public:
    char pad_00[0x24];
    int* field_24;
    int Get_421FB0();
};
MATCH_FUNC(0x421FB0)
int S421FB0::Get_421FB0()
{
    return *(short*)((char*)field_24 + 0x8f8);
}

class S408BC0 {
public:
    char pad_00[8];
    float* field_8;
    float Get_408BC0();
};

class S436B40 {
public:
    char pad_00[8];
    float* field_8;
    float Get_436B40();
};

class S436C50 {
public:
    char pad_00[8];
    float* field_8;
    float Get_436C50();
};

class S436C60 {
public:
    char pad_00[8];
    float* field_8;
    float Get_436C60();
};

class S52C610 {
public:
    char pad_00[8];
    float* field_8;
    float Get_52C610();
};

extern int g_665340;
MATCH_FUNC(0x42F0A0)
int Get_42F0A0()
{
    return g_665340;
}

// Family 0x421AD0/0x421AF0: two setters over the byte pair +0x9a9/+0x9aa;
// the first writes +0x9a9 then stores the (arg == 0) result at +0x9aa, the
// second swaps which byte gets what.
class S421AD0 {
public:
    char pad_00[0x9a9];
    unsigned char field_9a9;
    unsigned char field_9aa;

    void M_421AD0(int v);
    void M_421AF0(int v);
};

MATCH_FUNC(0x421AF0)
void S421AD0::M_421AF0(int v)
{
    field_9aa = (unsigned char)v;
    field_9a9 = (v == 0);
}

class S421Accessors {
public:
    char pad_00[0x924];
    float field_924;
    unsigned char field_928;
    char gap_929[0x9a9 - 0x929];
    unsigned char field_9a9;
    unsigned char field_9aa;
    unsigned char field_9ab;
    unsigned char field_9ac;
    unsigned char field_9ad;
    unsigned char field_9ae;
    unsigned char field_9af;
    unsigned char field_9b0;
    unsigned char field_9b1;
    unsigned char field_9b2;
    unsigned char field_9b3;
    unsigned char field_9b4;
    unsigned char array_9b5[0x9be - 0x9b5];
    unsigned char field_9be;
    unsigned char field_9bf;
    unsigned char array_9c0[0x9d0 - 0x9c0];
    unsigned char field_9d0;
    char gap_9d1[0x9d4 - 0x9d1];
    int field_9d4;
    int field_9d8;
    char pad_dc[0xb44 - 0x9dc];
    int field_b44;
    char pad_b48[0x1094 - 0xb48];
    unsigned char field_1094;

    void Set9BF_421710(unsigned char v);
    void Set9AE_421B40(unsigned char v);
    void Set9B0_421B50(unsigned char v);
    void Set9D0_421B60(unsigned char v);
    void Set9B1_421B70(unsigned char v);
    void Set9B2_421B80(unsigned char v);
    void Set9B3_421B90(unsigned char v);
    void Clear9B4_421BA0(unsigned char unused);
    void SetBit_421BB0(int index, unsigned char v);
    void Set9BE_421C20(unsigned char v);
    void Set1094_421C50(unsigned char v);
    void SetB44_421720(int v);
    int GetB44_421730();
    unsigned char Get9BF_421740();
    float Get924_421750();
    int Get928_421760();
    bool IsZero928_421770();
    int Get9D4_421780();
    int Get9D8_421790();
    char* Ptr9A9_4217A0();
    int Get9A9_4217B0();
    int Get9AA_4217C0();
    int Get9AB_4217D0();
    int Get9AC_4217E0();
    int Get9AD_4217F0();
    int Get9AE_421800();
    int Get9B0_421810();
    int Get9D0_421820();
    int Get9B1_421830();
    int Get9B2_421840();
    int Get9B4_421850();
    unsigned char GetIndexed9B5_4219D0(int index);
    int Get9BE_4219E0();
    int Get9B3_4219F0();
    int GetIndexed9C0_421A00(int index);
    unsigned char Get1094_421A20();
    unsigned char Get9AF_421A30();
    void Set928_421A60(unsigned char v);
    void Set924Raw_421A70(int v);
    void Set9D4_421AB0(int v);
    void Set9D8_421AC0(int v);
};

MATCH_FUNC(0x421710)
void S421Accessors::Set9BF_421710(unsigned char v) { field_9bf = v; }

MATCH_FUNC(0x421720)
void S421Accessors::SetB44_421720(int v) { field_b44 = v; }

MATCH_FUNC(0x421730)
int S421Accessors::GetB44_421730() { return field_b44; }

MATCH_FUNC(0x421740)
unsigned char S421Accessors::Get9BF_421740() { return field_9bf; }

MATCH_FUNC(0x421770)
bool S421Accessors::IsZero928_421770() { return field_928 == 0; }

MATCH_FUNC(0x421790)
int S421Accessors::Get9D8_421790() { return field_9d8; }

MATCH_FUNC(0x4217D0)
int S421Accessors::Get9AB_4217D0() { return field_9ab; }

MATCH_FUNC(0x4217E0)
int S421Accessors::Get9AC_4217E0() { return field_9ac; }

MATCH_FUNC(0x4217F0)
int S421Accessors::Get9AD_4217F0() { return field_9ad; }

MATCH_FUNC(0x421800)
int S421Accessors::Get9AE_421800() { return field_9ae; }

MATCH_FUNC(0x421810)
int S421Accessors::Get9B0_421810() { return field_9b0; }

MATCH_FUNC(0x421830)
int S421Accessors::Get9B1_421830() { return field_9b1; }

MATCH_FUNC(0x421840)
int S421Accessors::Get9B2_421840() { return field_9b2; }

MATCH_FUNC(0x421850)
int S421Accessors::Get9B4_421850() { return field_9b4; }

MATCH_FUNC(0x4219D0)
unsigned char S421Accessors::GetIndexed9B5_4219D0(int index) { return array_9b5[index]; }

MATCH_FUNC(0x4219E0)
int S421Accessors::Get9BE_4219E0() { return field_9be; }

MATCH_FUNC(0x4219F0)
int S421Accessors::Get9B3_4219F0() { return field_9b3; }

MATCH_FUNC(0x421A00)
int S421Accessors::GetIndexed9C0_421A00(int index)
{
    if (index >= 9)
        return 1;
    return array_9c0[index];
}

MATCH_FUNC(0x421A20)
unsigned char S421Accessors::Get1094_421A20() { return field_1094; }

MATCH_FUNC(0x421A30)
unsigned char S421Accessors::Get9AF_421A30() { return field_9af; }

extern unsigned char g_6642f0;

MATCH_FUNC(0x421B50)
void S421Accessors::Set9B0_421B50(unsigned char v) { field_9b0 = v; }

MATCH_FUNC(0x421B60)
void S421Accessors::Set9D0_421B60(unsigned char v) { field_9d0 = v; }

MATCH_FUNC(0x421B80)
void S421Accessors::Set9B2_421B80(unsigned char v) { field_9b2 = v; }

MATCH_FUNC(0x421B90)
void S421Accessors::Set9B3_421B90(unsigned char v) { field_9b3 = v; }

MATCH_FUNC(0x421BA0)
void S421Accessors::Clear9B4_421BA0(unsigned char unused) { (void)unused; field_9b4 = 0; }

MATCH_FUNC(0x421BB0)
void S421Accessors::SetBit_421BB0(int index, unsigned char v)
{
    unsigned char* p = (unsigned char*)this + 0x9b5 + index;
    *p = (*p & 0xfe) | v;
}

MATCH_FUNC(0x421C50)
void S421Accessors::Set1094_421C50(unsigned char v) { field_1094 = v; }

class S421C00 {
public:
    char pad_00[0x9af];
    unsigned char field_9af;
    char pad_9b0[0x9b5 - 0x9b0];
    unsigned char array_9b5[0xb];
    unsigned char array_9c0[0x9e4 - 0x9c0];
    int array_9e4[(0xa10 - 0x9e4) / 4];
    int array_a10[0x40];

    int Get_421880(int index);
    void Set_421C00(int index, unsigned char v);
    void Set_421C30(int index, unsigned char v);
    void Set_421C60(unsigned char v);
    void Set_422220(int index, int v);
    void Clear_422240(int index);
    int Get_422210(int index);
    void GetBounds_422290(int index, int* out);
};

MATCH_FUNC(0x421C00)
void S421C00::Set_421C00(int index, unsigned char v)
{
    array_9b5[index] = v;
}

MATCH_FUNC(0x421C30)
void S421C00::Set_421C30(int index, unsigned char v)
{
    array_9c0[index] = v;
}

MATCH_FUNC(0x421C60)
void S421C00::Set_421C60(unsigned char v)
{
    field_9af = v;
}

MATCH_FUNC(0x422220)
void S421C00::Set_422220(int index, int v)
{
    array_9e4[index] = v;
}

MATCH_FUNC(0x422240)
void S421C00::Clear_422240(int index)
{
    array_a10[index] = -1;
}

MATCH_FUNC(0x422210)
int S421C00::Get_422210(int index)
{
    return array_9e4[index];
}

MATCH_FUNC(0x422290)
void S421C00::GetBounds_422290(int index, int* out)
{
    if (index < 0 || index >= 9)
        *out = 0;
    else
        *out = array_a10[index];
}

class S421CF0 {
public:
    char pad_00[0x9c9];
    unsigned char field_9c9;
    unsigned char field_9ca;
    char gap_9cb[0x9cc - 0x9cb];
    int field_9cc;
    char pad_9d0[0x108c - 0x9d0];
    int field_108c;

    void SetC9_421CF0();
    void SetCA_421D00();
    float Get108C_421D10();
    float Get9CC_421D20();
    void ClearC9_421D30();
    void ClearCA_421D40();
    unsigned char GetC9_421D50();
    unsigned char GetCA_421D60();
    void Set9CC_421CD0(int v);
    void Set108C_421CE0(int v);
    void ConditionC9_421D70(unsigned char v);
    void ConditionCA_421D90(unsigned char v);
};

MATCH_FUNC(0x421CD0)
void S421CF0::Set9CC_421CD0(int v) { field_9cc = v; }

MATCH_FUNC(0x421CE0)
void S421CF0::Set108C_421CE0(int v) { field_108c = v; }

MATCH_FUNC(0x421D10)
float S421CF0::Get108C_421D10() { return *(float*)&field_108c; }

MATCH_FUNC(0x421D20)
float S421CF0::Get9CC_421D20() { return *(float*)&field_9cc; }

MATCH_FUNC(0x421D50)
unsigned char S421CF0::GetC9_421D50() { return field_9c9; }

MATCH_FUNC(0x421D60)
unsigned char S421CF0::GetCA_421D60() { return field_9ca; }

class S421FSub {
public:
    char pad_00[0x8ec];
    int field_8ec;
    int field_8f0;
    int field_8f4;
    int unused_8f8;
    int field_8fc;
};

class S421F20 {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vt_7();
    virtual void Vt_8();
    virtual void Vt_9();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual void Vt_18();
    virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();
    virtual void Vat_58(int a, int b);
    char pad_04[0x24 - 4];
    S421FSub* field_24;
    char pad_28[0x5c - 0x28];
    int field_5c;
    void M_421F20();
    void M_421F40();
    void M_421F60(int a, int b);
};

MATCH_FUNC(0x421F20)
void S421F20::M_421F20()
{
    S421FSub* s = field_24;
    field_5c = 1;
    Vat_58(s->field_8f4, s->field_8fc);
}

MATCH_FUNC(0x421F40)
void S421F20::M_421F40()
{
    S421FSub* s = field_24;
    field_5c = 0;
    Vat_58(s->field_8ec, s->field_8f0);
}

MATCH_FUNC(0x421F60)
void S421F20::M_421F60(int a, int b)
{
    field_24->field_8f4 = a;
    field_24->field_8fc = b;
    if (field_5c != 0)
        Vat_58(a, b);
}

class S422320 {
public:
    char pad_00[0x1090];
    int field_1090;
    int Get_422320();
    void Set_422330(int v);
};

MATCH_FUNC(0x422330)
void S422320::Set_422330(int v) { field_1090 = v; }

// Family 0x422D*: three int arrays in one object:
//   +0x04 : 10 entries (indices 1..9 used by the setters/getters)
//   +0x2C : 10 entries (indices 1..9)
//   +0x54 : 51 entries (indices 0..0x32)
// Setters check i in [1,9]; getters check [0,9] / [0,0x32] and return 0 out of
// range.
class S422D50 {
public:
    char pad_00[4];
    int arr_04[10];           // +0x04
    int arr_2c[10];           // +0x2C
    int arr_54[51];           // +0x54

    void M_422D50(int i, int v);
    void M_422D90(int i, int v);
    int M_422D70(int i);
    int M_422DB0(int i);
    int M_422CE0(int i);
};

// 0x422980 — initialize the S422D50-derived grid object: zero the two 10-entry
// arrays, `new` a 0x198 name object through the matched 0x58A780 initializer
// (argument is g_6645C4+0x80), store it at +0x128, set +0 to the caller's
// context pointer, zero +0x120, clear the 51-entry +0x54 array, zero +0x124 and
// run the matched 0x422D50(0..9, 0) seed loop. Returns this.
class TG6645L {
public:
    char pad_00[0x80];
    int field_80;
    int Get_80() const { return field_80; }   // inline getter: needed for the arg register
};
class S422980Name {
public:
    char pad_00[0x198];
    S422980Name(int a1);
};
class S422980 : public S422D50 {
public:
    int field_120;                // +0x120
    int field_124;                // +0x124
    void* field_128;              // +0x128
    S422980* Init_422980(int a1);
};
// The 0x58A780 ctor argument must come through an inline const getter: a plain
// ->field_80 read makes VC6 load it into edx instead of the original's ecx.
#pragma intrinsic(memset)
MATCH_FUNC(0x422980)
S422980* S422980::Init_422980(int a1)
{
    memset(arr_04, 0, sizeof(arr_04));
    memset(arr_2c, 0, sizeof(arr_2c));
    S422980Name* p = new S422980Name(((TG6645L*)g_6645c4)->Get_80());
    *(int*)((char*)this) = a1;
    field_128 = (void*)p;
    field_120 = 0;
    for (int i3 = 0; i3 < 51; i3++)
        arr_54[i3] = 0;
    field_124 = 0;
    for (int i4 = 0; i4 <= 9; i4++)
        M_422D50(i4, 0);
    return this;
}
#pragma function(memset)

MATCH_FUNC(0x422D50)
void S422D50::M_422D50(int i, int v)
{
    if (i > 0 && i <= 9)
        arr_04[i] = v;
}

MATCH_FUNC(0x422D90)
void S422D50::M_422D90(int i, int v)
{
    if (i > 0 && i <= 9)
        arr_2c[i] = v;
}

MATCH_FUNC(0x422D70)
int S422D50::M_422D70(int i)
{
    if (i >= 0 && i <= 9)
        return arr_04[i];
    return 0;
}

MATCH_FUNC(0x422DB0)
int S422D50::M_422DB0(int i)
{
    if (i >= 0 && i <= 9)
        return arr_2c[i];
    return 0;
}

MATCH_FUNC(0x422CE0)
int S422D50::M_422CE0(int i)
{
    if (i >= 0 && i <= 0x32)
        return arr_54[i];
    return 0;
}

class S424BC0 {
public:
    int field_0;
    int field_4;
    S424BC0* Init_424BC0(int v);
};

MATCH_FUNC(0x424BC0)
S424BC0* S424BC0::Init_424BC0(int v)
{
    field_0 = v;
    field_4 = 0;
    return this;
}

class S4260C0 {
public:
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    S4260C0* Clear_4260C0();
};

MATCH_FUNC(0x4260C0)
S4260C0* S4260C0::Clear_4260C0()
{
    field_0 = 0;
    field_4 = 0;
    field_8 = 0;
    field_c = 0;
    field_10 = 0;
    return this;
}

class S42C270 {
public:
    char pad_00[0x13c0];
    void Clear_42C270();
};

MATCH_FUNC(0x42C270)
void S42C270::Clear_42C270()
{
    for (int i = 0; i < 9; ++i)
        ((int*)this)[(0x13c0 / 4) + i] = 0;
}

class T4ED280Global {
public:
    int M_422A70();
    int Get_422E10();
    int Get_42FBC0();
};

MATCH_FUNC(0x422A70)
int T4ED280Global::M_422A70()
{
    return *(int*)((char*)this + 0x128);
}

MATCH_FUNC(0x422E10)
int T4ED280Global::Get_422E10()
{
    return *(int*)((char*)this + 0x120);
}

// 0x422FF0 — timed palette fade (cdecl; callers in 0x4B9Cxx). Start from
// `src` (or the draw area's current palette via 0x461C70), then loop on
// timeGetTime: percent = elapsed^2 / duration^2 * 100, ramping up when
// fade_in == 1 and down from `duration` otherwise; 0x422E20 blends the
// 256-entry palette toward `target` and 0x461CA0 applies it. Stops after
// the frame that clamps to 100 / 0 (or a non-positive / overrun duration).
struct PalEntry422FF0 {
    unsigned char r, g, b, f;
};
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
class TDrawArea {
public:
    void CopyPalette_461C70(int* dest);
};
class S461CA0 {
public:
    void M_461CA0(char* a1);
};
extern void __cdecl Blend_422E20(PalEntry422FF0* from, PalEntry422FF0* out, int target,
                                 int percent, int a5, int a6);

// 0x422E20 — blend each palette entry toward the `target` colour (passed as a
// packed r,g,b,f dword) by `percent`: sort r/g/b descending, lightness =
// (mid+min)*(255-max)/512 + max, new channel = from + (target*light/255 -
// from) * percent / 100. Entries a5/a6 are copied unchanged.
MATCH_FUNC(0x422E20)
void __cdecl Blend_422E20(PalEntry422FF0* from, PalEntry422FF0* out, int target,
                          int percent, int a5, int a6)
{
    int c[3];
    int i, j, k, t, lum;
    for (i = 0; i < 256; i++)
    {
        if (i == a5 || i == a6)
        {
            out[i].r = from[i].r;
            out[i].g = from[i].g;
            out[i].b = from[i].b;
            out[i].f = from[i].f;
        }
        else
        {
            c[0] = from[i].r;
            c[1] = from[i].g;
            c[2] = from[i].b;
            for (k = 0; k < 2; k++)
                for (j = 0; j < 2; j++)
                    if (c[j] < c[j + 1])
                    {
                        t = c[j];
                        c[j] = c[j + 1];
                        c[j + 1] = t;
                    }
            lum = (c[1] + c[2]) * (255 - c[0]) / 512 + c[0];
            out[i].r = from[i].r + ((((unsigned char*)&target)[0] * lum / 255 - from[i].r) * percent / 100);
            out[i].g = from[i].g + ((((unsigned char*)&target)[1] * lum / 255 - from[i].g) * percent / 100);
            out[i].b = from[i].b + ((((unsigned char*)&target)[2] * lum / 255 - from[i].b) * percent / 100);
            out[i].f = from[i].f;
        }
    }
}

MATCH_FUNC(0x422FF0)
void __cdecl FadePalette_422FF0(S461CA0* area, int target, float duration, char fade_in,
                                PalEntry422FF0* src, int a5, int a6)
{
    char done = 0;
    PalEntry422FF0 from[256];
    PalEntry422FF0 out[256];
    int i;

    for (i = 0; i < 256; i++)
    {
        from[i].r = 0;
        out[i].r = 0;
        from[i].b = 0;
        out[i].b = 0;
        from[i].g = 0;
        out[i].g = 0;
        from[i].f = 0;
        out[i].f = 0;
    }
    if (src == 0)
    {
        ((TDrawArea*)area)->CopyPalette_461C70((int*)from);
    }
    else
    {
        for (i = 0; i < 256; i++)
        {
            from[i].r = src[i].r;
            from[i].b = src[i].b;
            from[i].g = src[i].g;
            from[i].f = src[i].f;
        }
    }

    int start = timeGetTime();
    float dur2 = duration * duration;
    int percent;
    float t;
    if (fade_in == 1)
    {
        do
        {
            t = (float)(int)(timeGetTime() - start) * 0.001f;
            if (duration <= 0.0 || t > duration || t < 0.0f ||
                (percent = (int)(t * t / dur2 * 100.0f)) >= 100)
            {
                percent = 100;
                done = 1;
            }
            Blend_422E20(from, out, target, percent, a5, a6);
            area->M_461CA0((char*)out);
        } while (!done);
    }
    else
    {
        do
        {
            t = duration - (float)(int)(timeGetTime() - start) * 0.001f;
            if (duration <= 0.0 || t > duration || t < 0.0f ||
                (percent = (int)(t * t / dur2 * 100.0f)) <= 0)
            {
                percent = 0;
                done = 1;
            }
            Blend_422E20(from, out, target, percent, a5, a6);
            area->M_461CA0((char*)out);
        } while (!done);
    }
}

class S42SetImmBulk {
public:
    void Set_428C10();
};

MATCH_FUNC(0x428C10)
void S42SetImmBulk::Set_428C10()
{
    *(unsigned char*)((char*)this + 0x1e30) = 0x0;
}

class S42SetBulk {
public:
    void SetInt_422D40(int v);
    void SetInt_42E3D0(int v);
};

MATCH_FUNC(0x422D40)
void S42SetBulk::SetInt_422D40(int v)
{
    *(int*)((char*)this + 0x0) = v;
}

MATCH_FUNC(0x42E3D0)
void S42SetBulk::SetInt_42E3D0(int v)
{
    *(int*)((char*)this + 0x130c) = v;
}

class S430000 {
public:
    char pad_00[4];
    int field_4;
    char pad_08[0x10c8 - 0x08];
    unsigned int field_10c8;
    char pad_10cc[0x2010 - 0x10cc];
    int field_2010;
    char pad_2014[0x267c - 0x2014];
    int array_267c[0x40];

    int Cmp_42F620();
    int Get_42FB70(int* out);
    void Set_432B30(int index, int v);
};

MATCH_FUNC(0x42F620)
int S430000::Cmp_42F620()
{
    return field_10c8 > 6;
}

MATCH_FUNC(0x42FB70)
int S430000::Get_42FB70(int* out)
{
    *out = field_2010;
    return field_4;
}

class S432Accessors {
public:
    char pad_00[0x1c68];
    int field_1c68;
    char pad_1c6c[0x1e31 - 0x1c6c];
    unsigned char field_1e31;
    char pad_1e32[0x26a4 - 0x1e32];
    int field_26a4;
    char pad_26a8[0x2c44 - 0x26a8];
    int field_2c44;
    char pad_2c48[0x352c - 0x2c48];
    int field_352c;
    char text_3530[0x100];        // +0x3530 copied name buffer

    void Set1C68_4329B0(int v);
    int Get1E31_432100();
    int Get26A4_432B50();
    void Set26A4_432B60(int v);
    int Get2C44_432060();
    int Get352C_432CB0();
    void M_432C50(int a1, char* a2);
};

MATCH_FUNC(0x432060)
int S432Accessors::Get2C44_432060() { return field_2c44; }

MATCH_FUNC(0x432100)
int S432Accessors::Get1E31_432100() { return field_1e31; }

MATCH_FUNC(0x4329B0)
void S432Accessors::Set1C68_4329B0(int v) { field_1c68 = v; }

MATCH_FUNC(0x432B50)
int S432Accessors::Get26A4_432B50() { return field_26a4; }

MATCH_FUNC(0x432CB0)
int S432Accessors::Get352C_432CB0() { return field_352c; }

extern void __cdecl sub_4316A0();
class C_global_66451C {
public:
    void Init_42FD60();
    void Init_42FD20();
    void Hook_4308C0();
    void Hook_4316A0();
};
#pragma intrinsic(strcpy)

// 0x432C50 — when the first argument is zero, run 0x4316A0 and clear the
// +0x352C marker; otherwise, when a name is supplied, set the marker and copy
// the name into the +0x3530 buffer.
MATCH_FUNC(0x432C50)
void S432Accessors::M_432C50(int a1, char* a2)
{
    if (a1 == 0)
    {
        ((C_global_66451C*)this)->Hook_4316A0();
        field_352c = 0;
        return;
    }
    if (a2 != 0)
    {
        field_352c = 1;
        strcpy(text_3530, a2);
    }
}

// Family 0x437A40/0x437AA0: a table of 96-byte entries from +0x50 with two dword
// fields (entry+0 -> +0x50, entry+0xC -> +0x5C). Bounded by field_2580.
struct E437A40 {
    int field_0;
    char pad_04[0xc - 0x04];
    int field_c;
    char pad_10[0x60 - 0x10];
};
class S437A40 {
public:
    char pad_00[0x50];
    E437A40 entries[1];
    char pad_b0[0x2580 - 0xb0];
    int field_2580;

    void M_437A40(int i, int v);
    void M_437AA0(int i, int v);
};

MATCH_FUNC(0x437A40)
void S437A40::M_437A40(int i, int v)
{
    if (i >= 0 && i <= field_2580)
        entries[i].field_0 = v;
}

MATCH_FUNC(0x437AA0)
void S437A40::M_437AA0(int i, int v)
{
    if (i >= 0 && i <= field_2580)
        entries[i].field_c = v;
}

class S437CA0 {
public:
    char pad_00[0x204];
    int Get_437CA0(int index);
    int Get_437CC0(int index);
    char* Get_437CE0(int index);
};

MATCH_FUNC(0x437CA0)
int S437CA0::Get_437CA0(int index)
{
    return *(int*)((char*)this + 0x204 + index * 616);
}

MATCH_FUNC(0x437CC0)
int S437CA0::Get_437CC0(int index)
{
    return *(int*)((char*)this + 0x208 + index * 616);
}

MATCH_FUNC(0x437CE0)
char* S437CA0::Get_437CE0(int index)
{
    return (char*)this + 0x22c + index * 616;
}

class S43A420Tail {
public:
    int field_0;
    int field_4;
    unsigned char field_8;
};

class S43A420 {
public:
    char pad_00[0x28];
    unsigned short field_28;
    int field_2c;
    char pad_30[0xd0 - 0x30];
    S43A420Tail tail_d0;
    int Init_43A420();
};

// The tail clear is an inlined memset intrinsic (own zero register, not CSE'd
// with the field_28/2c zero); the TU otherwise forces the memset call.
#pragma intrinsic(memset)
MATCH_FUNC(0x43A420)
int S43A420::Init_43A420()
{
    field_28 = 0;
    field_2c = 0;
    S43A420Tail* t = &tail_d0;
    return (int)memset(t, 0, 9);
}
#pragma function(memset)

class S43GetBulk {
public:
    int Get_437950();
    int Get_438630();
    int Get_438680();
};

MATCH_FUNC(0x437950)
int S43GetBulk::Get_437950()
{
    return *(int*)((char*)this + 0x2580);
}

MATCH_FUNC(0x438630)
int S43GetBulk::Get_438630()
{
    return *(int*)((char*)this + 0x238);
}

MATCH_FUNC(0x438680)
int S43GetBulk::Get_438680()
{
    return *(int*)((char*)this + 0x124);
}

class S43SetImmBulk {
public:
    void Set_431D90();
    void Set_43A440();
    void Set_43F9B0();
};

MATCH_FUNC(0x431D90)
void S43SetImmBulk::Set_431D90()
{
    *(int*)((char*)this + 0x206c) = 0x0;
}

MATCH_FUNC(0x43A440)
void S43SetImmBulk::Set_43A440()
{
    *(int*)((char*)this + 0x25bc) = 0x0;
}

MATCH_FUNC(0x43F9B0)
void S43SetImmBulk::Set_43F9B0()
{
    *(int*)((char*)this + 0x0) = 0x0;
}

class T43A410 {
public:
    void SetInt_438620(int v);
    void SetInt_43A070(int v);
    void SetInt_43A090(int v);
    void SetInt_43A0A0(int v);
    void SetInt_43A0B0(int v);
    void Other_43A410(int v);
};

MATCH_FUNC(0x438620)
void T43A410::SetInt_438620(int v)
{
    *(int*)((char*)this + 0x118) = v;
}

MATCH_FUNC(0x43A070)
void T43A410::SetInt_43A070(int v)
{
    *(int*)((char*)this + 0x28) = v;
}

MATCH_FUNC(0x43A090)
void T43A410::SetInt_43A090(int v)
{
    *(int*)((char*)this + 0xc) = v;
}

MATCH_FUNC(0x43A0B0)
void T43A410::SetInt_43A0B0(int v)
{
    *(int*)((char*)this + 0x14) = v;
}

MATCH_FUNC(0x43A410)
void T43A410::Other_43A410(int v)
{
    *(int*)((char*)this + 0x25c0) = v;
}
class S428AE0 {
public:
    char pad_00[0x13bc];
    int Get_428AE0(int index);
};
class S431CD0 {
public:
    char pad_00[0x1bf0];
    int Get_431CD0(int index);
};
class S4334F0 {
public:
    char pad_00[0x46bc];
    int Get_4334F0(int index);
};
class S4CED70 {
public:
    char pad_00[0x1010];
    int Get_4CED70(int index);
};
class S5508F0 {
public:
    char pad_00[0x5c4];
    int Get_5508F0(int index);
};
class S567BC0 {
public:
    char pad_00[0x1ff4];
    int Get_567BC0(int index);
};
class S567BD0 {
public:
    char pad_00[0x2014];
    int Get_567BD0(int index);
};
class S567BE0 {
public:
    char pad_00[0x2034];
    int Get_567BE0(int index);
};
class S5C1A20 {
public:
    char pad_00[0x4c8c];
    int Get_5C1A20(int index);
};
class S5C1A30 {
public:
    char pad_00[0x51d8];
    int Get_5C1A30(int index);
};
class S5C1A40 {
public:
    char pad_00[0x51e4];
    int Get_5C1A40(int index);
};
class S5E68C0 {
public:
    char pad_00[0xd4];
    int Get_5E68C0(int index);
};
MATCH_FUNC(0x428AE0)
int S428AE0::Get_428AE0(int index)
{
    return *(int*)((char*)this + 0x13bc + index * 4);
}
MATCH_FUNC(0x431CD0)
int S431CD0::Get_431CD0(int index)
{
    return *(int*)((char*)this + 0x1bf0 + index * 4);
}
MATCH_FUNC(0x4334F0)
int S4334F0::Get_4334F0(int index)
{
    return *(int*)((char*)this + 0x46bc + index * 4);
}

// sub_421860 (VA 0x421860, 0x11 bytes) - member: low bit of the byte at
// 0x9b5 + index.
class S421860 {
public:
    int M_421860(int index);
};

MATCH_FUNC(0x421860)
int S421860::M_421860(int index)
{
    return ((unsigned char*)this)[0x9b5 + index] & 1;
}

// sub_421BD0 (VA 0x421BD0) - member: sets bit 1 of the byte field at
// 0x9b5 + index to arg<<1, preserving bit 0.
class S421BD0 {
public:
    void M_421BD0(int index, unsigned char v);
};

MATCH_FUNC(0x421BD0)
void S421BD0::M_421BD0(int index, unsigned char v)
{
    unsigned char* p = (unsigned char*)this + 0x9b5 + index;
    *p = (*p & 1) | (v << 1);
}

// sub_421CC0 (VA 0x421CC0, 0xC bytes) - member: tail-calls the object at +0x1c.
class T465070 {
public:
    void Other_465070();
};
class S421CC0 {
public:
    void M_421CC0();
};

MATCH_FUNC(0x421CC0)
void S421CC0::M_421CC0()
{
    ((T465070*)*(char**)((char*)this + 0x1c))->Other_465070();
}

// sub_421F90 (VA 0x421F90) - member: stores the arg in global 0x65E3C0 and
// as a word at [field_24 + 0x8f8].
extern int g_65E3C0;
class S421F90 {
public:
    char pad_00[0x24];
    char* field_24;
    void M_421F90(int v);
};

MATCH_FUNC(0x421F90)
void S421F90::M_421F90(int v)
{
    g_65E3C0 = v;
    *(short*)(field_24 + 0x8f8) = v;
}

class S422420Global {
public:
    void Mark_4A00B0();
};

class S422420 {
public:
    char pad_00[0x420];
    int field_420;
    void Mark_422420();
};

MATCH_FUNC(0x422420)
void S422420::Mark_422420()
{
    field_420 = 1;
    ((S422420Global*)0x66ea48)->Mark_4A00B0();
}

// sub_422440 (VA 0x422440, 0x15 bytes) - member getter: dword at
// [+0x1b0]->+0x10e0, or -1 when null.
class S422440 {
public:
    int M_422440();
};

MATCH_FUNC(0x422440)
int S422440::M_422440()
{
    char* p = *(char**)((char*)this + 0x1b0);
    if (p == 0)
        return -1;
    return *(int*)(p + 0x10e0);
}

// sub_422960 (VA 0x422960) - member: pointer to entry index of a 520-byte
// table based at the pointer in +0x108.
class S422960 {
public:
    char pad_00[0x108];
    char* field_108;
    char* M_422960(int index);
};

MATCH_FUNC(0x422960)
char* S422960::M_422960(int index)
{
    return field_108 + (index * 65) * 8 + 8;
}

// sub_422DD0 (VA 0x422DD0, 0xB bytes) - member: tail-calls the object at +0x128
// when present, otherwise returns void.
class T58A9A0 {
public:
    void Other_58A9A0();
};
class S422DD0 {
public:
    void M_422DD0();
};

MATCH_FUNC(0x422DD0)
void S422DD0::M_422DD0()
{
    char* a = *(char**)((char*)this + 0x128);
    if (a != 0)
        ((T58A9A0*)a)->Other_58A9A0();
}

// sub_423810 (VA 0x423810) - member: fills 0x80 bytes at +0x194 (stdcall
// helper 0x6087EC) and returns that buffer pointer.
extern "C" void __stdcall sub_6087EC(char* buf, int len);
class S423810 {
public:
    char* M_423810();
};

MATCH_FUNC(0x423810)
char* S423810::M_423810()
{
    char* p = (char*)this + 0x194;
    sub_6087EC(p, 0x80);
    return p;
}

// sub_4238D0 (VA 0x4238D0) - member: pointer to entry index (160-byte stride)
// of the table based at +0x220; out of range/null returns global 0x64DB20.
extern char g_64DB20;
class S4238D0 {
public:
    char pad_00[0x218];
    unsigned int count_218;
    char pad_21c[0x220 - 0x21c];
    char* base_220;               // 160-byte entries
    char* Entry(unsigned i) { return base_220 + 160 * i; }
    char* M_4238D0(unsigned a2);
};

// The original recomputes the entry address for the return (inline getter
// called twice); a single local folds the null test into the add's flags.
MATCH_FUNC(0x4238D0)
char* S4238D0::M_4238D0(unsigned a2)
{
    if (Entry(a2) == 0 || a2 > count_218)
        return &g_64DB20;
    return Entry(a2);
}

// sub_4254D0 (VA 0x4254D0, 0x15 bytes) - member: field_1528 defaults to 1.
class S4254D0 {
public:
    void M_4254D0();
};

MATCH_FUNC(0x4254D0)
void S4254D0::M_4254D0()
{
    if (*(int*)((char*)this + 0x1528) == 0)
        *(int*)((char*)this + 0x1528) = 1;
}

// sub_42C290 (VA 0x42C290, 0x10 bytes) - member: field_12d4 <- result of the
// method at 0x42D0D0 (called on this).
class S42C290 {
public:
    int Method_42D0D0();
    char pad_00[0x12d4];
    int field_12d4;           // +0x12d4

    void M_42C290();
};

MATCH_FUNC(0x42C290)
void S42C290::M_42C290()
{
    field_12d4 = Method_42D0D0();
}

// sub_42D490 (VA 0x42D490, 0x14 bytes) - member: field_1c when field_10e4 is
// set, otherwise 1.
class S42D490 {
public:
    int M_42D490();
};

MATCH_FUNC(0x42D490)
int S42D490::M_42D490()
{
    if (*(int*)((char*)this + 0x10e4) != 0)
        return *(int*)((char*)this + 0x1c);
    return 1;
}

// sub_42DBB0 (VA 0x42DBB0, 0xC bytes) - member: tail-calls the object at +0x15f0.
class T4337C0 {
public:
    void Other_4337C0();
};
class S42DBB0 {
public:
    void M_42DBB0();
};

MATCH_FUNC(0x42DBB0)
void S42DBB0::M_42DBB0()
{
    ((T4337C0*)*(char**)((char*)this + 0x15f0))->Other_4337C0();
}

// The four "int" args are one 16-byte struct passed by value; the body is a
// struct assignment (`add ecx, 0x12dc` then [ecx], [ecx+4], ...).
struct S42F0B0Rect {
    int a, b, c, d;
};

class S42F0B0 {
public:
    char pad_00[0x12dc];
    S42F0B0Rect rect_12dc;
    void Set_42F0B0(S42F0B0Rect r);
};

MATCH_FUNC(0x42F0B0)
void S42F0B0::Set_42F0B0(S42F0B0Rect r)
{
    rect_12dc = r;
}

// sub_432040 (VA 0x432040, 0x14 bytes) - member: 0 when field_10e8 is set,
// otherwise field_10e4.
class S432040 {
public:
    int M_432040();
};

MATCH_FUNC(0x432040)
int S432040::M_432040()
{
    if (*(int*)((char*)this + 0x10e8) != 0)
        return 0;
    return *(int*)((char*)this + 0x10e4);
}

// sub_4320E0 (VA 0x4320E0, 0x15 bytes) - member: stores the arg byte at +0x1e31
// when field_1c is set.
class S4320E0 {
public:
    void M_4320E0(unsigned char v);
};

MATCH_FUNC(0x4320E0)
void S4320E0::M_4320E0(unsigned char v)
{
    if (*(int*)((char*)this + 0x1c) != 0)
        *(unsigned char*)((char*)this + 0x1e31) = v;
}

class S433E50 {
public:
    char pad_00[0x14];
    char* field_14;
    unsigned char field_18;
    unsigned char GetBit_433E50();
};

MATCH_FUNC(0x433E50)
unsigned char S433E50::GetBit_433E50()
{
    if (field_18 == 0)
        return 0;
    int w = *(int*)(field_14 + 4);
    unsigned char v = (unsigned char)w;
    v = v >> 1;
    v = v & 1;
    return v;
}

// sub_435830 (VA 0x435830, 0xF bytes) - member: copies the float at
// [+8]->+0x140 into this +0x168.
class S435830 {
public:
    void M_435830();
};

MATCH_FUNC(0x435830)
void S435830::M_435830()
{
    float* src = *(float**)((char*)this + 8);
    float t = *(float*)((char*)src + 0x140);
    *(float*)((char*)this + 0x168) = t;
}

// sub_438FA0 (VA 0x438FA0) - stdcall: copies a 16-byte (four dword) struct.
struct P438FA0 {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
};
MATCH_FUNC(0x438FA0)
extern "C" void __stdcall sub_438FA0(P438FA0* dst, P438FA0* src)
{
    *dst = *src;
}

// sub_43EBD0 (VA 0x43EBD0) - member: appends the arg to the array at +8 while
// the count at +4 is below 0x28; returns 1 on success, 0 when full.
class S43EBD0 {
public:
    char pad_00[4];
    int count_4;
    int arr_8[1];
    int M_43EBD0(int v);
};

MATCH_FUNC(0x43EBD0)
int S43EBD0::M_43EBD0(int v)
{
    if (count_4 >= 0x28)
        return 0;
    arr_8[count_4] = v;
    count_4++;
    return 1;
}

// Game-region wrapper members that forward an int arg to a field-owned object.
class S425680 {
public:
    char pad_00[0x15fc];
    T43A410* field_15fc;

    void M_425680(int a1);
};
extern "C" int cv_ui_425680;
MATCH_FUNC(0x425680)
void S425680::M_425680(int a1)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_425680;
    ((T43A410*)cv_s47_15fc)->SetInt_43A0B0(a1);
#else
    field_15fc->SetInt_43A0B0(a1);
#endif
}

class S4256A0 {
public:
    char pad_00[0x15f8];
    T43A410* field_15f8;

    void M_4256A0(int a1);
};
extern "C" void* cv_s47_15f8;
extern "C" int cv_ui_4256a0;
MATCH_FUNC(0x4256A0)
void S4256A0::M_4256A0(int a1)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_4256a0;
    ((T43A410*)cv_s47_15f8)->SetInt_438620(a1);
#else
    field_15f8->SetInt_438620(a1);
#endif
}

class S4266B0 {
public:
    char pad_00[0x15fc];
    T43A410* field_15fc;

    void M_4266B0(int a1);
};
MATCH_FUNC(0x4266B0)
void S4266B0::M_4266B0(int a1)
{
    field_15fc->SetInt_43A0B0(a1);
}

extern int g_669558;
extern void __cdecl sub_4378C0(int a1, ...);
typedef void (__cdecl *Log2Fn_426740)(int, int);
typedef void (__cdecl *Log4Fn_426740)(int, int, int, int);
typedef void (__cdecl *Log6Fn_426740)(int, int, int, int, int, int);

class T426740Panel;
class T426740Com {
public:
    T426740Com(T426740Panel* w, int a, int b, int c);
    char pad_00[0xa50];
    void M_45C100();
    int M_45BEE0(unsigned int i);
    int M_45C790();
    int M_45C4E0();
    void M_45C880();
    int M_45C6E0(char* buf, int* n);
};
class T426740Q {
public:
    unsigned char M_438880();
    unsigned char M_438C00();
    void M_438550(unsigned int id, unsigned char a, unsigned char b);
    int M_438680();
    int M_438730(unsigned int t);
    void M_438690();
    void M_438820();
    void M_438700();
    void M_438C50(int* a, int* b, int c);
    int M_438640();
};
class T426740Q2 { public: void M_439F40(unsigned int t); };
class T426740Panel { public: void M_4DB790(int a, int b); };
struct T426740Opt { char pad[0x29]; char byte_29; };
struct T426740Pl { char pad[0xa2]; char byte_a2; };
class T426740App {
public:
    char pad_00[0x41c];
    T426740Opt* field_41c;
    char pad_420[0x1095 - 0x420];
    char flags_1095[0x149c - 0x1095];
    T426740Panel* field_149c;
    void M_5B1560(int a);
    char M_422180(int s);
    T426740Pl* M_41F840();
};
class T426740Msg { public: void M_49F770(int s, int a); };
#define APP_426740 ((T426740App*)g_6645c4)
extern unsigned long g_665354;
extern unsigned long g_772a80;
extern int g_75ff38;
extern char g_66ea48;

struct T426740Pkt { char type; int v; unsigned char a; unsigned char b; short pad; };

class S426740 {
public:
    char pad_00[0x1c];
    int field_1c;
    char pad_20[0x10c8 - 0x20];
    unsigned int field_10c8;      // turn
    char pad_10cc[0x10e0 - 0x10cc];
    unsigned int field_10e0;
    int field_10e4;
    int field_10e8;
    unsigned int field_10ec;
    char pad_10f0[0x12d0 - 0x10f0];
    unsigned long field_12d0;
    char pad_12d4[0x12d8 - 0x12d4];
    unsigned short field_12d8;
    char pad_12da[0x1344 - 0x12da];
    unsigned long field_1344[1];
    char pad_1348[0x15f8 - 0x1348];
    T426740Q* field_15f8;
    T426740Q2* field_15fc;
    char pad_1600[0x160c - 0x1600];
    int field_160c;
    char pad_1610[0x1e38 - 0x1610];
    int field_1e38;
    char pad_1e3c[0x1e70 - 0x1e3c];
    unsigned char field_1e70;
    char pad_1e71[0x203c - 0x1e71];
    unsigned int field_203c[1];
    char pad_2040[0x206c - 0x2040];
    T426740Com* field_206c;
    unsigned long field_2070;
    char pad_2074[0x20bc - 0x2074];
    int field_20bc;
    char pad_20c0[0x20f0 - 0x20c0];
    unsigned long field_20f0;
    unsigned int field_20f4;
    int field_20f8;
    char pad_20fc[0x26c8 - 0x20fc];
    int field_26c8;
    char field_26cc[0x46b8 - 0x26cc];
    int field_46b8;
    char pad_46bc[0x4700 - 0x46bc];
    T426740Panel* field_4700;
    char pad_4704[0x4760 - 0x4704];
    int field_4760;
    int field_4764;
    unsigned int field_4768[20];
    unsigned int field_47b8;
    unsigned long field_47bc;
    unsigned int field_47c0;

    int M_42D6C0(int k);
    void M_427120();
    void M_433350();
    void M_431CE0();
    void M_42BAF0(int a, int b, void* p, int n, int c);
    int M_42AAF0();
    int M_42D610(unsigned int i);
    void M_42F940(unsigned int i);
    void M_427410(int a);
    int M_42D470();
    void M_4262E0();
    void M_431F50(char* buf, int n);
    void M_426F50(char* buf, int a, int b);
    void M_432A60(char* buf, int a);
    void M_4256A0(int a);
    void M_428AF0(unsigned int t);
    int M_426740(unsigned int arg);
};

// 0x426740 — per-turn multiplayer sync tick (catalog size 704 is wrong: the body
// runs to 0x426F08, 1992 bytes; 0x426A00/0x426A22 are interior labels).
// Remaining diff: temp-register rotation from the first statement on
// (orig reuses eax for the 0x149C load and does not sink the 0x4700 store),
// a [ecx+eax] vs [eax+ecx] operand order, and the new() temp slot.
WIP_FUNC(0x426740)
int S426740::M_426740(unsigned int arg)
{
#ifndef MATCHED_NATIVE
    unsigned long now;
    int flag = 0;
    if (field_206c)
        field_206c->M_45C100();
    field_4700 = APP_426740->field_149c;
    if (field_10e4 == 0)
        return field_1e38 == 4 ? 0 : -1;
    if (field_10e0 > field_12d8)
        return 0;
    now = timeGetTime();
    if (now - g_665354 >= 5000) {
        ((Log2Fn_426740)sub_4378C0)(g_669558, M_42D6C0(6));
        ((Log2Fn_426740)sub_4378C0)(g_669558, M_42D6C0(5));
        ((Log2Fn_426740)sub_4378C0)(g_669558, M_42D6C0(4));
        ((Log2Fn_426740)sub_4378C0)(g_669558, M_42D6C0(3));
        ((Log2Fn_426740)sub_4378C0)(g_669558, M_42D6C0(2));
        ((Log2Fn_426740)sub_4378C0)(g_669558, M_42D6C0(1));
        g_665354 = now;
    }
    M_427120();
    field_1344[field_10e0] = now;
    if (field_10c8 < 6) {
        field_2070 = 0;
        field_46b8 = 0;
        field_4760 = 0;
    }
    if (field_10c8 == 7 && field_4760 == 0) {
        field_4760 = 1;
        ((Log4Fn_426740)sub_4378C0)(field_160c, 6, 0x64e368, ++field_20f8);
    }
    M_433350();
    M_431CE0();
    int v = field_1e70 + field_10c8;
    if (field_10e4 != 0 && field_1e38 != 3 && field_203c[field_10e0] != field_10c8) {
        field_203c[field_10e0] = field_10c8;
        T426740Pkt pkt;
        if (field_10c8 > 6) {
            pkt.a = field_15f8->M_438880();
            pkt.b = field_15f8->M_438C00();
            field_47c0 = 0;
            for (int i = 0; i < 20; i++)
                field_47c0 = field_47c0 > field_4768[i] ? field_47c0 : field_4768[i];
            field_47c0 = field_47c0 > 0 ? field_47c0 : 0;
            field_47c0 = field_47c0 < 200 ? field_47c0 : 200;
            field_47c0 = (field_47c0 + 5) / 10;
            pkt.a += (unsigned char)field_47c0;
            if (field_20f4 == 0)
                field_15f8->M_438550(field_10e0, pkt.b, pkt.a);
        }
        g_772a80 = timeGetTime();
        pkt.type = 0x44;
        pkt.v = v;
        M_42BAF0(0, 0x44, &pkt, 12, 0);
    }
    field_15fc->M_439F40(field_10c8);
    if (field_10e8 == 1 && arg >= field_10ec)
        return 0;
    if (field_15f8->M_438680() && field_10c8 > 6)
        return field_15f8->M_438730(field_10c8);
    if (field_47bc == 0)
        field_47bc = timeGetTime();
    unsigned long last = 0;
    if (!M_42AAF0()) {
        if (field_1e38 < 5)
            return 0;
        field_15f8->M_438690();
        unsigned long now2 = timeGetTime();
        for (unsigned int i = 1; i <= field_12d8; i++) {
            if (M_42D610(i) && i != field_10e0) {
                if (last <= field_1344[i])
                    last = field_1344[i];
                unsigned long d = now2 - field_1344[i];
                if (d > 40000 && field_10c8 > 7)
                    flag = 1;
                if (field_10c8 <= 7 && d > 120000) {
                    ((Log4Fn_426740)sub_4378C0)(g_669558, 0x64e3c8, field_10c8, d);
                    if (field_1c)
                        M_42F940(i);
                }
                if (field_206c && field_206c->M_45BEE0(i) && field_206c->M_45C790())
                    M_42F940(i);
            }
        }
        unsigned long t = field_12d0;
        if (last > t)
            t = last;
        if (now2 - t > 40000) {
            M_427410(1);
            field_12d0 = timeGetTime();
        }
        field_15f8->M_438820();
        if (field_2070 && !field_206c && field_10c8 > 7
            && (now2 - field_2070 > 60000 || flag) && !g_75ff38) {
            if (!APP_426740->flags_1095[M_42D470()] && APP_426740->field_41c && !APP_426740->field_41c->byte_29) {
                T426740Panel* w = APP_426740->field_149c;
                if (w && !field_4764) {
                    field_4764 = 1;
                    APP_426740->M_5B1560(0);
                    ((T426740Msg*)&g_66ea48)->M_49F770(0x64e3bc, 0);
                    field_206c = new T426740Com(w, 1, 0, 0);
                    field_4764 = 0;
                }
            }
        }
        return 0;
    }
    field_2070 = now;
    if (field_206c) {
        if (field_206c->M_45C4E0()) {
            field_206c->M_45C880();
            M_4262E0();
        } else {
            char buf[260];
            if (!field_206c->M_45C6E0(buf, &flag))
                return 0;
            if (flag == 0)
                flag = field_20f8 + field_10c8;
            M_431F50(buf, flag);
        }
    }
    if (field_1e38 != 5)
        return 0;
    field_15f8->M_438700();
    int a = 0, b = 0;
    if (field_1c)
        field_15f8->M_438C50(&a, &b, 1);
    field_20bc = 0;
    field_10c8++;
    field_4768[field_47b8] = timeGetTime() - field_47bc;
    if (++field_47b8 > 19)
        field_47b8 = 0;
    field_47bc = 0;
    if ((field_20f0 == 0 || now >= field_20f0) && field_10c8 > 7) {
        if (field_20f0 && field_1c && !field_10e8 && APP_426740->M_422180(0x64e3b0)
            && !APP_426740->M_41F840()->byte_a2) {
            if (field_26c8) {
                M_432A60(field_26cc, 0);
            } else {
                char name[260];
                M_426F50(name, 0, 1);
                M_432A60(name, 0);
            }
        }
        field_20f0 = now + 300000;
    }
    if (field_10c8 >= field_20f4 + 2 && field_20f4 > 0) {
        if (field_4700)
            field_4700->M_4DB790(0, 0);
        field_20f4 = 0;
        if (field_1c)
            M_4256A0(1);
    }
    ((Log6Fn_426740)sub_4378C0)(g_669558, 0x64e384, field_10c8, arg, a, b);
    M_428AF0(field_10c8);
    return field_15f8->M_438640();
#else
    (void)arg;
    return 0;
#endif
}

// 0x438EB0 takes its arg through a member-call ABI at the field-owned object.
class T438EB0 {
public:
    void Other_438EB0(int a1);
};

class S42FD00 {
public:
    char pad_00[0x15f8];
    T438EB0* field_15f8;

    void M_42FD00(int a1);
};
MATCH_FUNC(0x42FD00)
void S42FD00::M_42FD00(int a1)
{
    field_15f8->Other_438EB0(a1);
}

// 0x421A50 — tail-forward through the pointer at +0x1c.
class T464AF0 {
public:
    int Other_464AF0();
};

class S421A50 {
public:
    char pad_00[0x1c];
    T464AF0* field_1c;

    int M_421A50();
};
MATCH_FUNC(0x421A50)
int S421A50::M_421A50()
{
    return field_1c->Other_464AF0();
}

// 0x437BF0 — call a two-argument app helper with the global and a constant.
extern int g_669558;
extern void __cdecl sub_4378C0(int a1, ...);

class S437BF0 {
public:
    void M_437BF0();
};
MATCH_FUNC(0x437BF0)
void S437BF0::M_437BF0()
{
    sub_4378C0(g_669558, 0x650EE0);
}

// 0x436E60 — free __cdecl call with a zero argument.
extern int __stdcall sub_436E70(int a1);
MATCH_FUNC(0x436E60)
int __cdecl sub_436E60()
{
    return sub_436E70(0);
}

// 0x437410 — free __cdecl call with two zero arguments.
extern int __stdcall sub_437420(int a1, int a2);
MATCH_FUNC(0x437410)
int __cdecl sub_437410()
{
    return sub_437420(0, 0);
}

// 0x438C00 — forward 50 through the object at +0x104.
class T4BEFD0 {
public:
    int Other_4BEFD0(int a1);
};
class S438C00 {
public:
    char pad_00[0x104];
    T4BEFD0* field_104;

    int M_438C00();
};
MATCH_FUNC(0x438C00)
int S438C00::M_438C00()
{
    return field_104->Other_4BEFD0(50);
}

// 0x439C90 — free __cdecl forwarding call with two arguments.
class T439840 {
public:
    int Other_439840(void* dst, char* str);
};
class S439C90 {
public:
    int M_439C90(void* dst, char* str);
};
MATCH_FUNC(0x439C90)
int S439C90::M_439C90(void* dst, char* str)
{
    return ((T439840*)this)->Other_439840(dst, str);
}

// 0x43E7B0 — install the vtable pointer and forward through the same object.
class T440B30 {
public:
    void Other_440B30();
};
class S43E7B0 {
public:
    void M_43E7B0();
};
MATCH_FUNC(0x43E7B0)
void S43E7B0::M_43E7B0()
{
    *(void**)this = (void*)0x61E8C0;
    ((T440B30*)this)->Other_440B30();
}

// 0x43EB40 — forward through the global object at 0x665660.
extern char g_665660;
class T43EB70 {
public:
    int Other_43EB70();
    void Other_43EB90();
};
MATCH_FUNC(0x43EB40)
int __cdecl sub_43EB40()
{
    return ((T43EB70*)&g_665660)->Other_43EB70();
}

// 0x43EB50 — register the thunk at 0x43EB60 with the CRT callback helper.
extern void sub_43EB60();
extern void __cdecl sub_5FD62D(void* fn);
MATCH_FUNC(0x43EB50)
void __cdecl sub_43EB50()
{
    sub_5FD62D((void*)&sub_43EB60);
}

// 0x43EB70 — clear the object through its init helper and return itself.
MATCH_FUNC(0x43EB70)
int T43EB70::Other_43EB70()
{
    Other_43EB90();
    return (int)this;
}

// 0x438F00 — tail-call forwarder to 0x438F10.
extern void sub_438F10();
MATCH_FUNC(0x438F00)
void __cdecl sub_438F00()
{
    sub_438F10();
}

// 0x43EB30 — call 0x43EB40 and tail-jump to 0x43EB50.
MATCH_FUNC(0x43EB30)
void __cdecl sub_43EB30()
{
    sub_43EB40();
    sub_43EB50();
}

// Global game/app object at 0x669558: the +0x130C window handle is reported
// through PostMessageA and the 0x4378C0 logger by the two wrappers below.
extern int (__stdcall *g_61C32C)(int a1, int a2, int a3, int a4);
class T669558 {
public:
    char pad_00[0x130c];
    int field_130c;               // +0x130C window handle
    void M_428460(int a1);
    void M_428470(int a1, int a2);
};
MATCH_FUNC(0x428460)
void T669558::M_428460(int a1)
{
    M_428470(a1, 0);
}

// 0x428470 — post a 0x400 (WM_USER) message to the +0x130C window with the
// two arguments, then log the same pair through 0x4378C0.
MATCH_FUNC(0x428470)
void T669558::M_428470(int a1, int a2)
{
    int hwnd = field_130c;
    g_61C32C(hwnd, 0x400, a1, a2);
    sub_4378C0(g_669558, 0x64db80, a1, a2);
}

// 0x434530 — when the +0x178 marker is set, log (+0xC, 8, 0x650DC8) and
// copy the 0x56 dwords at +0x20 into the caller buffer; return 1, else 0.
class S434530 {
public:
    char pad_00[0xc];
    int field_0c;                 // +0x0C
    char pad_10[0x20 - 0x10];
    int array_20[0x56];           // +0x20..+0x178
    int field_178;                // +0x178 marker
    int M_434530(int* out);
};
MATCH_FUNC(0x434530)
int S434530::M_434530(int* out)
{
    if (field_178 == 0)
        return 0;
    sub_4378C0(field_0c, 8, 0x650dc8);
    memcpy(out, array_20, 0x158);
    return 1;
}

// 0x431680 — two chained helper calls.
class T431710 {
public:
    void Other_431710();
};
class S431680 {
public:
    void M_431680();
};
MATCH_FUNC(0x431680)
void S431680::M_431680()
{
    ((C_global_66451C*)this)->Hook_4316A0();
    ((T431710*)this)->Other_431710();
}

// 0x421CB0 — tail-call through the vtable slot at +0xc8 of the field at +0x41c.
// Slot 0xc8/4 = 50 is the method tail-called by 0x421CB0.
class T421CB0 {
public:
    virtual void Slot_00();
    virtual void Slot_04();
    virtual void Slot_08();
    virtual void Slot_0c();
    virtual void Slot_10();
    virtual void Slot_14();
    virtual void Slot_18();
    virtual void Slot_1c();
    virtual void Slot_20();
    virtual void Slot_24();
    virtual void Slot_28();
    virtual void Slot_2c();
    virtual void Slot_30();
    virtual void Slot_34();
    virtual void Slot_38();
    virtual void Slot_3c();
    virtual void Slot_40();
    virtual void Slot_44();
    virtual void Slot_48();
    virtual void Slot_4c();
    virtual void Slot_50();
    virtual void Slot_54();
    virtual void Slot_58();
    virtual void Slot_5c();
    virtual void Slot_60();
    virtual void Slot_64();
    virtual void Slot_68();
    virtual void Slot_6c();
    virtual void Slot_70();
    virtual void Slot_74();
    virtual void Slot_78();
    virtual void Slot_7c();
    virtual void Slot_80();
    virtual void Slot_84();
    virtual void Slot_88();
    virtual void Slot_8c();
    virtual void Slot_90();
    virtual void Slot_94();
    virtual void Slot_98();
    virtual void Slot_9c();
    virtual void Slot_a0();
    virtual void Slot_a4();
    virtual void Slot_a8();
    virtual void Slot_ac();
    virtual void Slot_b0();
    virtual void Slot_b4();
    virtual void Slot_b8();
    virtual void Slot_bc();
    virtual void Slot_c0();
    virtual void Slot_c4();
    virtual void Slot_c8();
};
class S421CB0 {
public:
    char pad_00[0x41c];
    T421CB0* field_41c;           // +0x41c
    void M_421CB0();
};
MATCH_FUNC(0x421CB0)
void S421CB0::M_421CB0()
{
    field_41c->Slot_c8();
}

// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td4235c0 {
public:
    int field_00;                 // +0x00 vtable word
    char pad_04[4];
    void* field_08;               // +0x08 palette map
    void Other_4235c0();
};
class Sd423360 {
public:
    Sd423360* D_423360(int flags);
};
// 0x4235C0 — reset the palette-map object: reinstall the 0x61E15C vtable and
// release the +0x08 table when present.
MATCH_FUNC(0x4235C0)
void Td4235c0::Other_4235c0()
{
    void* p = field_08;
    field_00 = 0x61e15c;
    if (p)
    {
        sub_5F90B0((int)p);
        field_08 = 0;
    }
}
MATCH_FUNC(0x423360)
Sd423360* Sd423360::D_423360(int flags)
{
    ((Td4235c0*)this)->Other_4235c0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

// 0x4233E0 — ctor of the vtable-0x61E15C colour-remap object (dtor 0x423360):
// take the palette from `src` (or the draw area via 0x461C70), blend it toward
// `tint` by `percent` through 0x422E20, then for every blended entry store the
// index of the nearest original colour (squared RGB distance) in the 256-byte
// table at +0x08.
extern void* __cdecl sub_5F8F60(int a1);
class TPalMap4233E0 {
public:
    virtual void slot_000();
    int field_04;               // +0x04
    unsigned char* map_08;      // +0x08, 256-entry nearest-colour table
    int f_0C, f_10, f_14, f_18, f_1C, f_20, f_24, f_28, f_2C, f_30;
    unsigned char b34, b35, b36, b37;
    TPalMap4233E0* Init_4233E0(TDrawArea* area, int percent, PalEntry422FF0* tint,
                               PalEntry422FF0* src);
};
MATCH_FUNC(0x4233E0)
TPalMap4233E0* TPalMap4233E0::Init_4233E0(TDrawArea* area, int percent, PalEntry422FF0* tint,
                                          PalEntry422FF0* src)
{
    PalEntry422FF0 target;
    PalEntry422FF0 pal[256];
    PalEntry422FF0 blended[256];
    int i, k, best, bestd, d, r, g, b, dr, dg, db;

    *(int*)this = 0x61e15c;
    if (src == 0)
    {
        area->CopyPalette_461C70((int*)pal);
    }
    else
    {
        for (i = 0; i < 256; i++)
        {
            pal[i].r = src[i].r;
            pal[i].g = src[i].g;
            pal[i].b = src[i].b;
            pal[i].f = src[i].f;
        }
    }
    if (tint == 0)
    {
        target.r = 0;
        target.b = 0;
        target.g = 0;
        target.f = 0;
    }
    else
    {
        target.r = tint->r;
        target.b = tint->b;
        target.g = tint->g;
        target.f = tint->f;
    }
    field_04 = -1;
    f_0C = -1;
    f_10 = -1;
    f_14 = -1;
    f_18 = -1;
    f_1C = -1;
    f_20 = -1;
    f_24 = -1;
    f_28 = -1;
    f_2C = -1;
    f_30 = -1;
    b34 = 0xff;
    b35 = 0xff;
    b36 = 0xff;
    b37 = 0xff;
    map_08 = (unsigned char*)sub_5F8F60(0x100);
    Blend_422E20(pal, blended, *(int*)&target, percent, -1, -1);
    for (i = 0; i <= 255; i++)
    {
        best = 0;
        bestd = 20000;
        k = 0;
        r = blended[i].r;
        g = blended[i].g;
        b = blended[i].b;
        for (; k <= 255; k++)
        {
            dr = r - pal[k].r;
            dg = g - pal[k].g;
            db = b - pal[k].b;
            d = db * db + dg * dg + dr * dr;
            if (d < bestd)
            {
                bestd = d;
                best = k;
            }
        }
        map_08[i] = (unsigned char)best;
    }
    return this;
}

class Td434860 {
public:
    void Other_434860();
};
class Sd4347D0 {
public:
    Sd4347D0* D_4347D0(int flags);
};
MATCH_FUNC(0x4347D0)
Sd4347D0* Sd4347D0::D_4347D0(int flags)
{
    ((Td434860*)this)->Other_434860();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td43a3f0 {
public:
    void Other_43a3f0();
};
class Sd43A3D0 {
public:
    Sd43A3D0* D_43A3D0(int flags);
};
MATCH_FUNC(0x43A3D0)
Sd43A3D0* Sd43A3D0::D_43A3D0(int flags)
{
    ((Td43a3f0*)this)->Other_43a3f0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td43e7b0 {
public:
    void Other_43e7b0();
};
class Sd43E790 {
public:
    Sd43E790* D_43E790(int flags);
};
MATCH_FUNC(0x43E790)
Sd43E790* Sd43E790::D_43E790(int flags)
{
    ((Td43e7b0*)this)->Other_43e7b0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

// 0x422D00 — release the 51 pointer slots at +0x54, then clear +0x124.
class Sr422D00 {
public:
    char pad_00[0x54];
    void* array_54[0x33];         // +0x54..+0x11F
    char pad_120[0x124 - 0x120];
    int field_124;                // +0x124
    void M_422D00();
};
MATCH_FUNC(0x422D00)
void Sr422D00::M_422D00()
{
    for (int i = 0; i < 0x33; ++i) {
        void* p = array_54[i];
        if (p)
            sub_5F90B0((int)p);
        array_54[i] = 0;
    }
    field_124 = 0;
}

// 0x422A40 — helper call then release the pointer field at +0x128.
class Tr422D00 {
public:
    void Other_422D00();
};
class Tr58A7E0 {
public:
    void Other_58A7E0();
};
class Sr422A40 {
public:
    char pad_00[0x128];
    Tr58A7E0* field_128;          // +0x128
    void M_422A40();
};
extern int __cdecl sub_5F90B0(int a1);
MATCH_FUNC(0x422A40)
void Sr422A40::M_422A40()
{
    ((Tr422D00*)this)->Other_422D00();
    Tr58A7E0* p = this->field_128;
    if (p) {
        p->Other_58A7E0();
        sub_5F90B0((int)p);
    }
}

// 0x433550 — constructor of the object 0x433750 tears down: +0 = a1, +0xC = a2,
// +0x1C = new 0x424BC0 node(a1), +0x17C = 1, the rest zeroed; the +0x20 block
// (0x158 bytes) is an inline-constructed options record (two 0x01-filled byte
// runs, an empty 260-byte name, defaults 2/2/3/100/0xE/1). Written as byte
// loops: VC6 folds them into the same dword stores as the original, while
// memset() would compute a lea'd destination for the second run.
class T433550Node {
public:
    int field_0;
    int field_4;
    T433550Node(int v);           // 0x424BC0 (matched as S424BC0::Init_424BC0)
};
struct T433550Opts {
    unsigned char f0[15];         // +0x00 all 1
    unsigned char f_f, f_10, f_11;
    char name[260];               // +0x12
    unsigned char f116[16];       // +0x116 all 1
    unsigned char f126, f127, f128, f129, f12a, f12b, f12c;
    char pad_12d[3];
    int f130;                     // +0x130 = 100
    unsigned char f134, f135, f136, f137, f138, f139, f13a;
    char pad_13b;
    int f13c;
    unsigned char f140, f141, f142, f143, f144, f145, f146, f147;
    unsigned char f148, f149, f14a, f14b, f14c, f14d, f14e, f14f;
    unsigned char f150, f151, f152, f153, f154, f155, f156, f157;
    T433550Opts()
    {
        int i;
        for (i = 0; i < 15; i++)
            f0[i] = 1;
        f_f = 0; f_10 = 0; f_11 = 0;
        strcpy(name, (char*)ADDR(0x662be0));
        for (i = 0; i < 16; i++)
            f116[i] = 1;
        f126 = 0; f127 = 2; f128 = 0; f157 = 3; f155 = 1; f156 = 0; f129 = 2;
        f12a = 0; f12b = 0; f12c = 0; f130 = 100; f134 = 0; f135 = 1;
        f136 = 0; f137 = 0; f138 = 0; f139 = 0; f13a = 0; f13c = 0;
        f140 = 0; f141 = 0; f142 = 0; f143 = 0; f144 = 0; f147 = 0; f148 = 0; f145 = 0; f146 = 0;
        f149 = 0; f14a = 0; f14b = 0; f14c = 0; f14d = 0; f14e = 0; f14f = 0xe;
        f150 = 0; f151 = 1; f152 = 0; f153 = 1; f154 = 0;
    }
};
class T433550_433550 {
public:
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    unsigned char field_18;
    char pad_19[3];
    T433550Node* field_1c;        // +0x1C (released by 0x433750)
    T433550Opts opts;             // +0x20
    int field_178;
    int field_17c;
    int field_180;
    int field_184;
    int field_188;
    T433550_433550(int a1, int a2);
};
MATCH_FUNC(0x433550)
T433550_433550::T433550_433550(int a1, int a2)
{
    field_0 = a1;
    field_1c = new T433550Node(a1);
    field_10 = 0;
    field_14 = 0;
    field_4 = 0;
    field_8 = 0;
    field_18 = 0;
    field_178 = 0;
    field_c = a2;
    field_188 = 0;
    field_184 = 0;
    field_180 = 0;
    field_17c = 1;
}

// 0x433750 — helper call then release the pointer field at +0x1c.
class Tr433780 {
public:
    void Other_433780();
};
class Tr4378C0 {
public:
    void Other_4378C0();
};
class Sr433750 {
public:
    char pad_00[0x1c];
    Tr4378C0* field_1c;           // +0x1c
    void M_433750();
};
MATCH_FUNC(0x433750)
void Sr433750::M_433750()
{
    ((Tr433780*)this)->Other_433780();
    Tr4378C0* p = this->field_1c;
    if (p) {
        p->Other_4378C0();
        sub_5F90B0((int)p);
    }
}

// 0x421C70 — conditional one-argument thiscall on the field at +0x41c.
class Tc5E3100 {
public:
    void Other_5E3100(int a1);
};
class Sc421C70 {
public:
    char pad_00[0x41c];
    Tc5E3100* field_41c;          // +0x41c
    void M_421C70(int a1);
};
MATCH_FUNC(0x421C70)
void Sc421C70::M_421C70(int a1)
{
    if (this->field_41c)
        this->field_41c->Other_5E3100(a1);
}

// 0x421C90 — conditional one-argument thiscall on the field at +0x41c.
class Tc5E3120 {
public:
    void Other_5E3120(int a1);
};
class Sc421C90 {
public:
    char pad_00[0x41c];
    Tc5E3120* field_41c;          // +0x41c
    void M_421C90(int a1);
};
MATCH_FUNC(0x421C90)
void Sc421C90::M_421C90(int a1)
{
    if (this->field_41c)
        this->field_41c->Other_5E3120(a1);
}

// 0x423900 — 160-byte record index with a fallback object.
extern char g_64db20;
class Sc423900 {
public:
    char pad_00[0x21c];
    unsigned int field_21c;       // +0x21C
    int field_220;                // +0x220
    void* Get_423900(unsigned int a1);
};
MATCH_FUNC(0x423900)
void* Sc423900::Get_423900(unsigned int a1)
{
    if (a1 > this->field_21c)
        return (void*)&g_64db20;
    int base = this->field_220;
    void* p = (void*)(base + (int)(a1 * 160 + 0x20));
    if (p != 0)
        return p;
    return (void*)&g_64db20;
}

// 0x425650 — two one-argument stores through the +0x15fc subobject.
class T425650Sub {
public:
    void Hook_43A0A0(int a1);
    void Hook_43A090(int a1);
};
class Sc425650 {
public:
    char pad_00[0x15fc];
    T425650Sub* field_15fc;       // +0x15FC
    void M_425650(int a1);
};
extern "C" void* cv_s47_15fc;
extern "C" int cv_ui_425650;
MATCH_FUNC(0x425650)
void Sc425650::M_425650(int a1)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_425650;
    ((T425650Sub*)cv_s47_15fc)->Hook_43A0A0(a1);
    ((T425650Sub*)cv_s47_15fc)->Hook_43A090(a1);
#else
    this->field_15fc->Hook_43A0A0(a1);
    this->field_15fc->Hook_43A090(a1);
#endif
}

// 0x422180 — compare a trimmed +0x518 string of the basegame object with a1.
extern int (__stdcall *g_61C2D8)(char* a1);
extern void __cdecl sub_5FCB40(char* dst, char* src, int n);
extern int __cdecl sub_5FCC80(char* a1, int a2);
class Sc422180 {
public:
    char pad_00[0x24];
    void* field_24;               // +0x24 basegame object
    bool M_422180(int a1);
};
MATCH_FUNC(0x422180)
bool Sc422180::M_422180(int a1)
{
    char buf[0x100];
    sub_5FCB40(buf, (char*)this->field_24 + 0x518, 0xff);
    buf[0xff] = 0;
    g_61C2D8(buf);
    if (sub_5FCC80(buf, a1))
        return 1;
    return 0;
}

// 0x439410 — clear the ten 0xA0-stride records and the four head fields.
// The four head fields are cleared by an inlined memset intrinsic: its own
// zero register (ecx after the call) instead of a zero kept in edi across it.
extern void __cdecl Hook_5FCE14_439410(void* a1, int a2);
struct R439410 {
    int field_0;
    char pad_04[0xa0 - 4];
};
class T439410 {
public:
    int field_0;                  // +0x00
    int field_4;                  // +0x04
    int field_8;                  // +0x08
    int field_c;                  // +0x0C
    int field_10;                 // +0x10
    int field_14;                 // +0x14
    int field_18;                 // +0x18
    char name_1c[0x5c4 - 0x1c];   // +0x1C
    R439410 recs[10];             // +0x5C4
};
#pragma intrinsic(memset)
MATCH_FUNC(0x439410)
void __stdcall sub_439410(T439410* a1)
{
    a1->field_10 = 0x11;
    a1->field_14 = 0;
    a1->field_18 = 0;
    for (int i = 0; i < 10; i++)
        a1->recs[i].field_0 = 0;
    Hook_5FCE14_439410(a1->name_1c, 0x662be0);
    memset(a1, 0, 16);
}
#pragma function(memset)

// 0x439CB0 — constructor seeding the 0x37 0x24-stride records.
extern void __cdecl Hook_439CB0_log(int a1, int a2, int a3);
class Sc439CB0 {
public:
    int field_0;                  // +0x00
    int field_4;                  // +0x04
    int field_8;                  // +0x08
    int field_c;                  // +0x0C
    int field_10;                 // +0x10
    int field_14;                 // +0x14
    int field_18;                 // +0x18
    int field_1c;                 // +0x1C
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    int field_2c;                 // +0x2C
    int field_30;                 // +0x30
    int field_34;                 // +0x34
    Sc439CB0* Init_439CB0(int a1);
};
MATCH_FUNC(0x439CB0)
Sc439CB0* Sc439CB0::Init_439CB0(int a1)
{
    field_0 = a1;
    field_4 = 0x3e8;
    field_8 = 0xa;
    Hook_439CB0_log(g_669558, 0x651134, 0xa);
    int v = 1;
    field_c = v;
    field_24 = v;
    field_1c = v;
    field_18 = 0;
    field_20 = 0;
    field_28 = 0;
    field_2c = 0;
    field_14 = 0;
    field_10 = 0;
    int* rec = (int*)((char*)this + 0x40);
    for (int i = 0; i < 0x37; i++) {
        rec[-1] = 0;
        rec[0] = 0;
        rec[1] = 0;
        rec[2] = 0;
        rec[3] = 0;
        rec[4] = 0;
        rec[5] = 0;
        rec[6] = 0;
        rec[-2] = 0;
        rec += 0x24 / 4;
    }
    field_34 = 0x28;
    return this;
}

// 0x42D1D0 — broadcast one clock value into two 0x50-byte parallel arrays at
// +0x1348/+0x1398 for indices 1..the word count at +0x12D8.
extern int (__cdecl *g_61C3C8)();
class S42D1D0 {
public:
    char pad_00[0x12d8];          // 0x00..0x12D8
    unsigned short count_12d8;    // +0x12D8
    char pad_12da[0x1348 - 0x12da]; // 0x12DA..0x1348
    int arr_1348[20];             // +0x1348..0x1398
    int arr_1398[19];             // +0x1398..0x13E4 (next table starts at +0x13E4)
    int a_13e4[10];               // +0x13E4, cleared per slot by 0x42AE00
    int a_140c[10];               // +0x140C
    int a_1434[10];               // +0x1434
    char pad_145c[0x14b0 - 0x145c]; // 0x145C..0x14B0
    int a_14b0[10];               // +0x14B0
    char pad_14d8[0x1de0 - 0x14d8]; // 0x14D8..0x1DE0
    int a_1de0[10];               // +0x1DE0
    void M_42D1D0();
    void M_42AE00();
};

MATCH_FUNC(0x42D1D0)
void S42D1D0::M_42D1D0()
{
    int v = g_61C3C8();
    for (int i = 1; i <= count_12d8; i++)
    {
        ((int*)((char*)this + 0x1348))[i - 1] = v;
        ((int*)((char*)this + 0x1398))[i - 1] = v;
    }
}

// 0x42AE00 — reset the five +0x13E4 record fields for every count slot, after
// the two-argument 0x4378C0 screen helper.
// Real int-array fields indexed by an unsigned counter; the manual pointer walk
// scheduled the `xor edi,edi` zero-extend too early.
MATCH_FUNC(0x42AE00)
void S42D1D0::M_42AE00()
{
    sub_4378C0(g_669558, 0x64f114);
    for (unsigned int i = 0; i <= count_12d8; i++)
    {
        a_1de0[i] = 0;
        a_13e4[i] = 0;
        a_140c[i] = 0;
        a_1434[i] = 0;
        a_14b0[i] = 0;
    }
}

// 0x43E740 — base-constructor call, own 0x61E8C0 vtable, then zero the nine
// +0x10D4..+0x10F8 state slots.
class T440A90 {
public:
    void Other_440A90();
};
class S43E740 {
public:
    void* vtbl_00;                // +0x00 vtable 0x61E8C0
    char pad_04[0x10d4 - 0x04];
    int field_10d4;               // +0x10D4
    int field_10d8;               // +0x10D8
    int field_10dc;               // +0x10DC
    int field_10e0;               // +0x10E0
    int field_10e4;               // +0x10E4
    int field_10e8;               // +0x10E8
    int field_10ec;               // +0x10EC
    char pad_10f0[4];             // 0x10F0..0x10F4
    int field_10f4;               // +0x10F4
    int field_10f8;               // +0x10F8
    S43E740* M_43E740();
};

MATCH_FUNC(0x43E740)
S43E740* S43E740::M_43E740()
{
    ((T440A90*)this)->Other_440A90();
    *(void**)this = (void*)0x61E8C0;
    field_10d4 = 0;
    field_10d8 = 0;
    field_10dc = 0;
    field_10e0 = 0;
    field_10e4 = 0;
    field_10e8 = 0;
    field_10ec = 0;
    field_10f4 = 0;
    field_10f8 = 0;
    return this;
}

// 0x421EC0 — early-exit cleanup: run the two 0x61C3xx callbacks when the
// +0x204 flag is set, dispatch the 0x66EA48 object's 0x49FFB0 method, mark
// +0x200 active, then forward the 0x61C308(0,0x7F00) result to +0x1F4.
extern int (__stdcall *g_61c324)();
extern int (__stdcall *g_61c320)();
extern int (__stdcall *g_61c308)(int a1, int a2);
extern int (__stdcall *g_61c31c)(int a1);
class T66EA48_421EC0 {
public:
    void Other_49FFB0();
    void Set_49FFC0();
};
extern char g_66ea48;
class T41FA40_421EC0 {
public:
    void Other_41FA40(int a1);
};
class C_vt62C1E0 {
public:
    char pad_00[0x1f4];
    void* field_1f4;              // +0x1F4 optional target
    char pad_1f8[0x200 - 0x1f8];  // +0x1F8..+0x200
    int field_200;                // +0x200 active flag
    int field_204;                // +0x204 early-exit flag
    void Hook_421E60();
    void Hook_421EC0();
};

// 0x421E60 — restore the +0x1F4 cursor through 0x41FA40 with the 0x7F02
// cursor id, clear the +0x200 active flag and the 0x66EA48 manager through
// 0x49FFC0, then run the 0x61C3xx callbacks and 0x61C31C when +0x204 is set.
MATCH_FUNC(0x421E60)
void C_vt62C1E0::Hook_421E60()
{
    if (field_1f4)
        ((T41FA40_421EC0*)this)->Other_41FA40(g_61c308(0, 0x7f02));
    ((T66EA48_421EC0*)&g_66ea48)->Set_49FFC0();
    int v = field_204;
    field_200 = 0;
    if (v != 0)
    {
        if (g_61c324())
            g_61c320();
        g_61c31c(field_204);
    }
}

MATCH_FUNC(0x421EC0)
void C_vt62C1E0::Hook_421EC0()
{
    if (field_204)
    {
        if (g_61c324())
            g_61c320();
    }
    ((T66EA48_421EC0*)&g_66ea48)->Other_49FFB0();
    field_200 = 1;
    if (field_1f4)
        ((T41FA40_421EC0*)this)->Other_41FA40(g_61c308(0, 0x7f00));
}


// 0x437420 — filtered stride-0x24 scan over the +0x114 table: count entries
// whose +0x04 value lies in [a1,a2] (or a1/a2 are both zero) and, for entries
// whose +0x14 is positive, dispatch the +0x740 callback with the index.
class T437420Entry {
public:
    char pad_00[4];
    unsigned int field_04;          // +0x04 value
    char pad_08[0x14 - 0x08];
    unsigned int field_14;          // +0x14
};
class S437420 {
public:
    char pad_00[4];
    unsigned int field_04;          // +0x04 entry count
    char pad_08[0x114 - 0x08];
    T437420Entry* field_114;        // +0x114 table base
    void M_437740(unsigned int a1);
    int M_437420(unsigned int a1, unsigned int a2);
};

MATCH_FUNC(0x437420)
int S437420::M_437420(unsigned int a1, unsigned int a2)
{
    int n = 0;
    for (unsigned int i = 0; i <= field_04; i++)
    {
        unsigned int v = ((T437420Entry*)((char*)field_114 + i * 0x24))->field_04;
        if ((v >= a1 && v <= a2) || (a1 == 0 && a2 == 0))
        {
            n++;
            if (((T437420Entry*)((char*)field_114 + i * 0x24))->field_14 > 0)
                M_437740(i);
        }
    }
    return n;
}

// 0x4378D0 — clear the +0x2580 field and initialise the 100-record table in
// place: each 0x60-byte record starts with the 0x662BE0 string copied through
// inline strlen/memcpy and four zero header ints at +0x50..+0x5C, then register
// the table with 0x437AD0 and return the object.
class T4378D0Entry {
public:
    char text[0x50];                // +0x00
    int field_50;                   // +0x50
    int field_54;                   // +0x54
    int field_58;                   // +0x58
    int field_5c;                   // +0x5C
};
class S4378D0 {
public:
    T4378D0Entry records[100];      // +0x00..+0x2580
    int field_2580;                 // +0x2580
    S4378D0* M_4378D0();
};
extern char g_662be0[];
extern void __stdcall sub_5ECE50(void* a1, void* a2);

#pragma intrinsic(strcpy)
MATCH_FUNC(0x4378D0)
S4378D0* S4378D0::M_4378D0()
{
    field_2580 = 0;
    T4378D0Entry* e = records;
    int n = 100;
    do
    {
        strcpy(e->text, g_662be0);
        e->field_50 = 0;
        e->field_5c = 0;
        e->field_58 = 0;
        e->field_54 = 0;
        e++;
    } while (--n);
    sub_5ECE50((void*)0x437ad0, this);
    return this;
}
#pragma function(strcpy)


// ---------------------------------------------------------------------------
// Main-menu screen construction (0x425750/0x438120) — reconstructed owner
// bodies. They stay WIP (byte layout is many hundreds of bytes and several
// sub-allocations are still lifted), but they are hand-written C++ and feed
// the byte-exact 0x425650/425680/426A0 setters fresh, populated subobjects.

extern "C" void* cv_s47_15e8;
extern "C" void* cv_s47_15f8;
extern "C" void* cv_s47_15fc;
extern "C" void* cv_s47_1604;
extern "C" void* cv_s47_1610;
extern "C" void* cv_config_ptr;
extern void* __cdecl sub_5F8F60(int a1);
extern void __cdecl sub_4378C0(int a1, ...);
extern int __cdecl sub_437410();

class S4BEF50 {
public:
    char pad_00[0x2bc];
    S4BEF50();                    // 0x4BEF50 (out-of-line ctor; EH state per new)
    S4BEF50* M_4BEF50();
};
class C_cluster_437740 {
public:
    char pad_00[0x8];
    unsigned count;
    char pad_0c[0x114 - 0x0c];
    C_cluster_437740* Init_437100(int a1);
    void M_437490(int key);
};
class C_cluster_42AEE0 {
public:
    void M_42AE50();
};
#ifndef MATCHED_NATIVE
#pragma intrinsic(strcpy)   // Name80's inline ctor (0x425750); reset after it
extern int __cdecl sub_5FCFDC(char* s);
extern unsigned long (__stdcall *g_61c3c8)();
extern void (__stdcall *g_61c404)(void* cs);
struct R16 { int a, b, c, d; void Set(int x, int y, int w, int h) { a = x; b = y; c = w; d = h; } };
class C43E740 { public: char pad[0x10fc]; C43E740(); };
class C437100 { public: char pad[0x990]; C437100(int n); void M_437410(); };
class C426070 { public: char pad[0x38]; C426070(); ~C426070(); };
class C4260C0 { public: char pad[0x18]; C4260C0(); ~C4260C0(); };
class C424BC0 { public: char pad[8]; C424BC0(int hwnd); };
class C433550 { public: char pad[0x190]; C433550(int hwnd, C43E740* p); };
class C438120 { public: char pad[0x1168]; C438120(void* owner); };
class C439CB0 { public: char pad[0x7f4]; C439CB0(void* owner); };
class C423A70 { public: char pad[0x54c]; C423A70(); };
class C440C40 { public: void M_440C40(); };
extern C440C40* g_669558o;
struct Name80 { char s[0x80]; Name80() { strcpy(s, ""); } };
#endif
class S47C4Screen {
public:
#ifdef MATCHED_NATIVE
    int M_425750(int hwnd, int cfg, int obj664524,
                 int b0, int b1, int b2, int b3);
#else
    S47C4Screen* M_425750(int hwnd, unsigned char nplayers, int obj664524, R16 rect);
    void M_430A70();
    void M_42DEC0(unsigned int a1, int a2, char* a3, char* a4);
    void M_42AE00();
    void M_42AE50();
    void Init_42FD60();
    void Init_42FD20();
    void M_42D1D0();
    void Hook_4308C0();
#endif
};
class S438120 {
public:
    char pad_00[0x100];
    S4BEF50* field_100;           // +0x100
    S4BEF50* field_104;           // +0x104
    int field_108;                // +0x108
    char pad_10c[0x118 - 0x10c];
    int field_118;                // +0x118
    int field_11c;                // +0x11C
    int field_120;                // +0x120
    int field_124;                // +0x124
    int field_128;                // +0x128
    int field_12c;                // +0x12C
    int field_130;                // +0x130
    int field_134;                // +0x134
    int field_138;                // +0x138
    int pad_13c;
    int field_140;                // +0x140
    int arr_144[10];              // +0x144
    int arr_16c[10];              // +0x16C
    short arr_194[10];            // +0x194 ?
    short arr_1a8[10];            // +0x1A8
    int arr_1bc[10];              // +0x1BC
    int arr_1e4[10];              // +0x1E4
    int field_20c;                // +0x20C
    int pad_210;
    int field_214;                // +0x214
    int field_218;                // +0x218
    int pad_21c[2];
    int field_224;                // +0x224
    int field_228;
    int field_22c;
    int field_230;
    int field_234;
    int field_238;
    int field_23c;
    int field_240;                // +0x240
    int arr_244[10][20];          // +0x244
    S438120* Init_438120(int a1);
};

// 0x438120 — constructor of the 0x1168 object stored at screen +0x15F8.
// Seeds the 0x108 parent pointer and the +0x118..+0x240 counters, fills the
// five 10-entry per-slot arrays and the 10x20 +0x244 table (0x1E), then `new`s
// two 0x2BC 0x4BEF50 panels into +0x104/+0x100 (EH states 0/1 -> the 0x4BEF50
// call is an out-of-line constructor).
MATCH_FUNC(0x438120)
S438120* S438120::Init_438120(int a1)
{
    field_108 = a1;
    field_11c = 10;
    field_214 = 10;
    field_118 = 1;
    field_134 = 0;
    field_224 = 0;
    field_238 = 0;
    field_23c = 0;
    field_124 = 0;
    field_12c = 0x5a;
    field_218 = 0x5a;
    field_138 = 0;
    field_128 = 0x1f4;
    field_228 = 0;
    field_22c = 0;
    field_230 = 0;
    field_234 = 0;
    field_140 = 0;
    field_120 = 0;
    field_130 = 0;
    for (int i = 0; i < 10; i++)
    {
        arr_144[i] = 0x1e;
        arr_16c[i] = 0;
        arr_1a8[i] = 0;
        arr_1bc[i] = 0;
        arr_1e4[i] = 0;
        for (int j = 0; j < 20; j++)
            arr_244[i][j] = 0x1e;
    }
    field_240 = 0;
    field_20c = 0x1f4;
    field_104 = new S4BEF50;
    field_100 = new S4BEF50;
    return this;
}

// 0x425750 — main-menu screen constructor (2322 bytes). Faithful body (non-
// MATCHED_NATIVE): clears the record arrays, copies the rect arg to +0x12EC and
// the zeroed +0x1318 rect to +0x12FC/+0x12DC, builds the version number from
// the 0x64E258 string (':' -> '0', atoi 0x5FCFDC -> +0x12A4), per-player seeds
// (note the original indexes +0x1C40 with the stale string index), then `new`s
// 0x43E740/+0x160C, two Name80[n+1] tables (+0x12C8/+0x12CC), 0x437100(0x7D0)/
// +0x15E8, two 0x1F6-element vectors (+0x1DD8 elt 0x38 ctor 0x426070 dtor
// 0x426090; +0x1DDC elt 0x18 ctor 0x4260C0 dtor 0x4260E0), 0x424BC0/+0x1604,
// 0x433550/+0x15F0, 0x438120/+0x15F8, 0x439CB0/+0x15FC, 0x423A70/+0x1610
// (EH states 0..8 => all callees are out-of-line constructors).
// Matching needed: the two 0x4378C0 log calls through fixed-arity function
// pointer typedefs (merged `add esp,0x1c`), and the +0x14AC=0 store written
// after the +0x2004 copy (VC6 then hoists the +0x12D8 load above it).
// The +0x1318 zeroing must be an intrinsic memset (xor ecx + 4 stores).
// MATCHED_NATIVE keeps the previous boot-proof body (7-int signature, cv_s47_*
// bookkeeping) because the faithful one needs ctor symbols the boot lacks.
#ifdef MATCHED_NATIVE
int S47C4Screen::M_425750(int hwnd, int cfg, int obj664524,
                          int b0, int b1, int b2, int b3)
{
    char* self = (char*)this;
    int i;
    for (i = 0; i < 0x83; i++)
        *(int*)(self + 0x1e30 + i * 4) = 0;
    for (i = 0; i < 8; i++)
        *(int*)(self + 0x473c + i * 4) = 1;
    for (i = 0; i < 0x14; i++)
        *(int*)(self + 0x4768 + i * 4) = 0;
    for (i = 0; i < 0x10; i++)
        *(int*)(self + 0x1318 + i * 4) = 0;
    *(int*)(self + 0x1528) = 0;
    *(int*)(self + 0x15e8) = 0;
    *(int*)(self + 0x15ec) = 0;
    *(int*)(self + 0x47b8) = 0;
    *(int*)(self + 0x47bc) = 0;
    *(int*)(self + 0x47c0) = 0;
    *(int*)(self + 0x470c) = 0;
    *(int*)(self + 0x1608) = 0;
    *(int*)(self + 0x26c4) = 0;
    *(int*)(self + 0x1bec) = 0;
    *(int*)(self + 0x20ec) = 0;
    *(int*)(self + 0x1be8) = 0;
    *(int*)(self + 0x1d9c) = 0;
    *(int*)(self + 0x12d4) = 1;
    *(int*)(self + 0x12ec) = b0;
    *(int*)(self + 0x12f0) = b1;
    *(int*)(self + 0x12f4) = b2;
    *(int*)(self + 0x12f8) = b3;
    *(int*)(self + 0x12fc) = 0;
    *(int*)(self + 0x1300) = 0;
    *(int*)(self + 0x1304) = 0;
    *(int*)(self + 0x1308) = 0;
    *(int*)(self + 0x12dc) = 0;
    *(int*)(self + 0x12e0) = 0;
    *(int*)(self + 0x12e4) = 0;
    *(int*)(self + 0x12e8) = 0;
    unsigned char opt = 0;
#ifdef MATCHED_NATIVE
    if (cv_config_ptr != 0)
        opt = ((unsigned char*)cv_config_ptr)[0x878];
#else
    opt = (unsigned char)(cfg & 0xff);
#endif
    *(unsigned short*)(self + 0x12d8) = opt;
    *(int*)(self + 0x130c) = hwnd;
    *(int*)(self + 0x18) = obj664524;
    *(int*)(self + 0x2068) = 0;
    *(int*)(self + 0x14ac) = 0;
    *(int*)(self + 0x475c) = 0;
    *(int*)(self + 0x46ec) = 0;

    void* a = sub_5F8F60(0x7d0);
    void* o7d0 = 0;
    if (a != 0)
        o7d0 = ((C_cluster_437740*)a)->Init_437100(0x7d0);
    *(int*)(self + 0x15e8) = (int)(size_t)o7d0;
#ifdef MATCHED_NATIVE
    cv_s47_15e8 = o7d0;
#endif
    void* b = sub_5F8F60(8);
    void* o8 = 0;
    if (b != 0)
        o8 = ((S424BC0*)b)->Init_424BC0(hwnd);
    *(int*)(self + 0x1604) = (int)(size_t)o8;
#ifdef MATCHED_NATIVE
    cv_s47_1604 = o8;
#endif
    void* c = sub_5F8F60(0x1168);
    void* o1168 = 0;
    if (c != 0)
        o1168 = ((S438120*)c)->Init_438120((int)(size_t)self);
    *(int*)(self + 0x15f8) = (int)(size_t)o1168;
#ifdef MATCHED_NATIVE
    cv_s47_15f8 = o1168;
#endif
    void* d = sub_5F8F60(0x7f4);
    void* o7f4 = 0;
    if (d != 0)
        o7f4 = ((Sc439CB0*)d)->Init_439CB0((int)(size_t)self);
    *(int*)(self + 0x15fc) = (int)(size_t)o7f4;
#ifdef MATCHED_NATIVE
    cv_s47_15fc = o7f4;
#endif
    void* e = sub_5F8F60(0x54c);
    void* o54c = 0;
    if (e != 0)
        o54c = ((S423A70*)e)->Init_423A70();
    *(int*)(self + 0x1610) = (int)(size_t)o54c;
#ifdef MATCHED_NATIVE
    cv_s47_1610 = o54c;
#endif

    *(unsigned char*)(self + 0x1618) = 0;
    *(int*)(self + 0x2100) = 0;
    *(int*)(self + 0x10e0) = 0;
    *(int*)(self + 0x1340) = 0;
    *(int*)(self + 0x1338) = 0;
    *(int*)(self + 0x1334) = 0;
    *(unsigned char*)(self + 0x1dcc) = 0;
    *(int*)(self + 0x1328) = 0;
    *(int*)(self + 0x132c) = 0;
    *(int*)(self + 0x1330) = 0;
    *(int*)(self + 0x1310) = 0;
    *(int*)(self + 0x1d9c) = 0;
    *(int*)(self + 0x10ec) = 0;
    *(int*)(self + 0x10e8) = 0;
    *(int*)(self + 0x1298) = 0;
    *(int*)(self + 0x12a0) = 0;
    *(int*)(self + 0x1288) = 0;
    *(int*)(self + 0x1dd0) = 0;
    *(int*)(self + 0x14ac) = 0;
    *(int*)(self + 0x0c) = 0;
    *(int*)(self + 0x10) = 0;
    *(int*)(self + 0x12d0) = 0;
    *(unsigned short*)(self + 0x2006) = 1;
    *(unsigned short*)(self + 0x2004) = (unsigned short)opt;
    *(int*)(self + 0x200c) = 0;
    *(int*)(self + 0x1e38) = 3;
    *(unsigned char*)(self + 0x1e31) = 0;
    *(int*)(self + 0x1c) = 0;
    *(int*)(self + 0x20) = 0;
    *(unsigned char*)(self + 0x1e70) = 2;
    *(int*)(self + 0x10c8) = 4;
    *(int*)(self + 0x1e3c) = 4;
    *(unsigned char*)(self + 0x1e30) = 0;
    *(int*)(self + 0x20bc) = 0;
    *(int*)(self + 0x20f4) = 0;
    *(int*)(self + 0x10dc) = 0x32;
    *(int*)(self + 0x10e0) = 0;
    *(int*)(self + 0x10e4) = 0;
    *(int*)(self + 0x128c) = 0;
    *(int*)(self + 0x1294) = 0;

    ((S42D1D0*)self)->M_42AE00();
    // The original 0x42AE50 walks the two row arrays owned by pointers at
    // +0x1DDC/+0x1DD8; those allocations are lifted 0x5FCE66 bodies, so the
    // reconstructed constructor leaves them null and skips the walk rather than
    // dereferencing null in the native host.
    if (*(int*)(self + 0x1ddc) != 0 && *(int*)(self + 0x1dd8) != 0)
        ((C_cluster_42AEE0*)self)->M_42AE50();
    for (i = 0; i < 8; i++)
        *(int*)(self + 0x46c0 + i * 4) = 5;
    for (i = 0; i < 9; i++)
        *(int*)(self + 0x13c0 + i * 4) = 0;
    *(int*)(self + 0x34f8) = 0;
    ((C_global_66451C*)self)->Init_42FD60();
    ((C_global_66451C*)self)->Init_42FD20();
    *(int*)(self + 0x8) = 1;
    ((S42D1D0*)self)->M_42D1D0();
    *(int*)(self + 0x1dd4) = 0;
    *(int*)(self + 0x12a8) = 0;
    *(int*)(self + 0x1ba8) = 0;
    *(int*)(self + 0x1bac) = 0;
    *(int*)(self + 0x26a4) = 0;
    *(int*)(self + 0x1c68) = 0;
    if (*(int*)(self + 0x15e8) != 0)
        sub_437410();
    if (*(int*)(self + 0x15ec) != 0)
        sub_437410();
    *(int*)(self + 0x3524) = 1;
    ((C_global_66451C*)self)->Hook_4308C0();
    *(int*)(self + 0x12b0) = *(int*)(self + 0x12b8);
    *(int*)(self + 0x12bc) = *(int*)(self + 0x12c0);
    *(int*)(self + 0x12b8) = 0;
    *(int*)(self + 0x12b4) = *(int*)(self + 0x12c0);
    *(int*)(self + 0x12c0) = 0;
    *(int*)(self + 0x2010) = 0;
    *(int*)(self + 0x4) = 0;
    *(int*)(self + 0x1650) = 0;
    *(int*)(self + 0x472c) = 0;
    *(int*)(self + 0x4728) = 0;
    return 1;
}
#else
#pragma intrinsic(strcpy, memset)
#define I32(o) (*(int*)((char*)this + (o)))
#define U16(o) (*(unsigned short*)((char*)this + (o)))
#define U8(o) (*(unsigned char*)((char*)this + (o)))
#define A32(o) ((int*)((char*)this + (o)))
MATCH_FUNC(0x425750)
S47C4Screen* S47C4Screen::M_425750(int hwnd, unsigned char nplayers, int obj664524, R16 rect)
{
    char buf[0x20];
    int i;
    I32(0x1528) = 0;
    for (i = 0; i < 0x83; i++)
        A32(0x1e30)[i] = 0;
    I32(0x4764) = 0;
    for (i = 0; i < 8; i++)
        A32(0x473c)[i] = 1;
    I32(0x15e8) = 0;
    I32(0x15ec) = 0;
    for (i = 0; i < 0x14; i++)
        A32(0x4768)[i] = 0;
    I32(0x47b8) = 0;
    I32(0x47bc) = 0;
    I32(0x47c0) = 0;
    I32(0x470c) = 0;
    I32(0x1608) = 0;
    I32(0x26c4) = 0;
    I32(0x1bec) = 0;
    I32(0x20ec) = 0;
    I32(0x1be8) = 0;
    I32(0x1d9c) = 0;
    R16* z = (R16*)((char*)this + 0x1318);
    memset((char*)this + 0x1318, 0, 0x10);
    I32(0x12d4) = 1;
    *(R16*)((char*)this + 0x12ec) = rect;
    *(R16*)((char*)this + 0x12fc) = *z;
    *(R16*)((char*)this + 0x12dc) = *z;
    I32(0x130c) = hwnd;
    I32(0x18) = obj664524;
    U16(0x12d8) = nplayers;
    I32(0x2068) = 0;
    I32(0x14ac) = 0;
    I32(0x475c) = 0;
    I32(0x46ec) = 0;
    // fixed-arity typedefs: the variadic prototype flushes the first call's pop
    typedef void (__cdecl *L3)(int, int, int);
    typedef void (__cdecl *L4)(int, int, int, int);
    ((L3)sub_4378C0)(g_669558, 0x64e29c, 0x64e2d0);
    ((L4)sub_4378C0)(g_669558, 0x64e264, 0x64e2d0, 0x64e280);
    strcpy(buf, (char*)ADDR(0x64e258));
    for (i = 0; buf[i] != 0; i++)
        if (buf[i] == ':')
            buf[i] = '0';
    for (unsigned int j = 1; j <= U16(0x12d8); j++)
    {
        A32(0x157c)[j] = 0x44;
        A32(0x1c18)[j] = 0;
        A32(0x1c40)[i] = 0;
        A32(0x1d70)[j] = 0;
        A32(0x152c)[j] = 0;
        A32(0x1554)[j] = 0;
        A32(0x15a4)[j] = 0;
    }
    I32(0x12a4) = sub_5FCFDC(buf);
    *(C43E740**)((char*)this + 0x160c) = new C43E740;
    *(Name80**)((char*)this + 0x12c8) = new Name80[nplayers + 1];
    *(Name80**)((char*)this + 0x12cc) = new Name80[nplayers + 1];
    *(C437100**)((char*)this + 0x15e8) = new C437100(0x7d0);
    *(C426070**)((char*)this + 0x1dd8) = new C426070[0x1f6];
    *(C4260C0**)((char*)this + 0x1ddc) = new C4260C0[0x1f6];
    M_430A70();
    *(C424BC0**)((char*)this + 0x1604) = new C424BC0(hwnd);
    *(C433550**)((char*)this + 0x15f0) = new C433550(hwnd, *(C43E740**)((char*)this + 0x160c));
    *(C438120**)((char*)this + 0x15f8) = new C438120(this);
    *(C439CB0**)((char*)this + 0x15fc) = new C439CB0(this);
    unsigned long t = g_61c3c8();
    I32(0x34fc) = 0;
    I32(0x4704) = 0;
    I32(0x4708) = 0;
    I32(0x1614) = 0;
    I32(0x3528) = 0;
    I32(0x352c) = 0;
    I32(0x20f0) = 0;
    U16(0x46fc) = 0;
    I32(0x26c4) = 0;
    I32(0x2070) = 0;
    I32(0x206c) = 0;
    I32(0x12b8) = 0;
    I32(0x12bc) = 0;
    I32(0x12c0) = 0;
    I32(0x12c4) = 0;
    I32(0x10f0) = 0;
    I32(0x10f4) = 0;
    I32(0x2064) = 0;
    I32(0x15cc) = 0;
    U8(0x1618) = 0;
    I32(0x2100) = 0;
    I32(0x10e0) = 0;
    I32(0x1340) = 0;
    I32(0x1338) = 0;
    I32(0x1334) = 0;
    U8(0x1dcc) = 0;
    I32(0x1328) = 0;
    I32(0x132c) = 0;
    I32(0x1330) = 0;
    I32(0x1310) = 0;
    I32(0x1d9c) = 0;
    I32(0x10ec) = 0;
    I32(0x10e8) = 0;
    g_669558o->M_440C40();
    I32(0x1e34) = t;
    I32(0x1298) = 0;
    I32(0x12a0) = 0;
    I32(0x1288) = 0;
    I32(0x1dd0) = 0;
    strcpy((char*)this + 0x11fa, (char*)ADDR(0x64db20));
    strcpy((char*)this + 0x10f8, (char*)ADDR(0x64db20));
    strcpy((char*)this + 0x1179, (char*)ADDR(0x64db20));
    I32(0x0c) = 0;
    I32(0x10) = 0;
    I32(0x12d0) = 0;
    U16(0x2006) = 1;
    U16(0x2004) = U16(0x12d8);
    I32(0x14ac) = 0;   // after 2004: lets VC6 hoist the +0x12D8 load above it
    I32(0x200c) = 0;
    I32(0x1e38) = 3;
    U8(0x1e31) = 0;
    I32(0x1c) = 0;
    I32(0x20) = 0;
    U8(0x1e70) = 2;
    I32(0x10c8) = 4;
    I32(0x1e3c) = 4;
    U8(0x1e30) = 0;
    I32(0x20bc) = 0;
    I32(0x20f4) = 0;
    I32(0x10dc) = 0x32;
    I32(0x10e0) = 0;
    I32(0x10e4) = 0;
    I32(0x128c) = 0;
    I32(0x1294) = 0;
    sub_4378C0(g_669558, 0x64e240);
    for (int k = 1; k <= U16(0x12d8); k++)
        M_42DEC0(k, 0, (char*)ADDR(0x64db20), (char*)ADDR(0x64db20));
    U8(0x1e30) = 0;
    I32(0x1e34) = 0;
    for (i = 0; i < 8; i++)
        A32(0x46c0)[i] = 5;
    M_42AE00();
    M_42AE50();
    for (i = 0; i < 9; i++)
        A32(0x13c0)[i] = 0;
    I32(0x34f8) = 0;
    Init_42FD60();
    Init_42FD20();
    I32(0x8) = 1;
    M_42D1D0();
    I32(0x1dd4) = 0;
    I32(0x12a8) = 0;
    for (i = 0; i < 10; i++)
    {
        A32(0x136c)[i] = 0;
        A32(0x2014)[i] = 0xe;
        *(int*)((char*)this + 0x2184 + i * 0x8c) = -1;
        A32(0x34fc)[i] = 0;
        A32(0x1bf0)[i] = -1;
        A32(0x1c40)[i] = 0;
        A32(0x1ab4)[i] = 4;
        A32(0x267c)[i] = 0;
        A32(0x1adc)[i] = 0xc800;
        A32(0x1870)[i] = 0xc800;
    }
    I32(0x1ba8) = 0;
    I32(0x1bac) = 0;
    I32(0x26a4) = 0;
    I32(0x1c68) = 0;
    if (*(C437100**)((char*)this + 0x15e8) != 0)
        (*(C437100**)((char*)this + 0x15e8))->M_437410();
    if (*(C437100**)((char*)this + 0x15ec) != 0)
        (*(C437100**)((char*)this + 0x15ec))->M_437410();
    I32(0x3524) = 1;
    g_61c404((char*)this + 0x1ff0);
    Hook_4308C0();
    I32(0x12b0) = I32(0x12b8);
    I32(0x12bc) = (unsigned)I32(0x12b8) > (unsigned)I32(0x12bc) ? I32(0x12b8) : I32(0x12bc);
    I32(0x12b8) = 0;
    I32(0x12b4) = I32(0x12c0);
    I32(0x12c4) = (unsigned)I32(0x12c0) > (unsigned)I32(0x12c4) ? I32(0x12c0) : I32(0x12c4);
    I32(0x12c0) = 0;
    I32(0x2010) = 0;
    I32(0x4) = 0;
    I32(0x1650) = 0;
    *(C423A70**)((char*)this + 0x1610) = new C423A70;
    I32(0x472c) = 0;
    I32(0x4728) = 0;
    return this;
}
#undef I32
#undef U16
#undef U8
#undef A32
#pragma function(strcpy, memset)
#endif

// 0x430A70 — guarded registry setup through the 0x66451C request object: the
// first 0x4BE010(0, 0x64FD8C) request must succeed, the second is returned to
// 0x5FCC80 as the string to compare against 0x64FD9C, then a third request is
// closed through 0x5FCC68 and the four-argument 0x4BDFB0 update runs.
class S4BE010 {
public:
    char pad_00[4];
    void* field_04;                 // +0x04
    void* field_08;                 // +0x08
    void* field_10;                 // +0x10
    void* M_4BE010(int a1, int a2);
    void M_4BDFB0(int a1, int a2, int a3, int a4);
};
extern int g_66451c;
extern int __cdecl sub_5FCC80(char* a1, int a2);
extern int __cdecl sub_5FCC68(int a1);

MATCH_FUNC(0x430A70)
void sub_430A70()
{
    if (g_66451c != 0)
    {
        void* p = ((S4BE010*)g_66451c)->M_4BE010(0, 0x64fd8c);
        if (p != 0)
        {
            int rc = sub_5FCC80((char*)((S4BE010*)g_66451c)->M_4BE010(0, 0x64fd8c),
                                (int)0x64fd9c);
            if (rc == 0)
            {
                void* r = ((S4BE010*)g_66451c)->M_4BE010(rc, 0x64fd8c);
                sub_5FCC68((int)r);
                ((S4BE010*)g_66451c)->M_4BDFB0(0, 0x64fd8c, 0x64fd9c, 2);
            }
        }
    }
}


// 0x42DEC0 — four-argument player-slot reset: reject a1 outside [1, +0x12D8],
// zero the per-player array slots at the 0x1DD0..0x203C block, seed +0x2014
// with 0xE and +0x1E44 with a2, zero the +0x15D0..+0x15E4 counters, then run
// the +0x15E8 object's matched M_437490(a1) and log through the empty 0x4378C0
// variadic helper with the 0x64F860 format.
class S_42DEC0 {
public:
    char pad_00[0x1c];
    int field_1c;                 // +0x1C
    char pad_20[0x12d8 - 0x20];
    unsigned short count_12d8;    // +0x12D8
    char pad_12da[0x1e30 - 0x12da];
    unsigned char field_1e30;     // +0x1E30
    char pad_1e31[0x1e38 - 0x1e31];
    int field_1e38;               // +0x1E38
    void M_42DEC0(unsigned int a1, int a2, int a3, int a4);
    void M_42D5B0(unsigned int a1, int a2);
    void M_42F130(int a1, int a2);
};
MATCH_FUNC(0x42DEC0)
void S_42DEC0::M_42DEC0(unsigned int a1, int a2, int a3, int a4)
{
    if (a1 < 1)
        return;
    if (a1 > count_12d8)
        return;
    *(int*)((char*)this + a1 * 4 + 0x1e74) = 0;
    *(int*)((char*)this + a1 * 4 + 0x1e9c) = 0;
    *(int*)((char*)this + a1 * 4 + 0x1ec4) = 0;
    *(int*)((char*)this + a1 * 4 + 0x1eec) = 0;
    *(int*)((char*)this + a1 * 4 + 0x1f14) = 0;
    *(int*)((char*)this + a1 * 4 + 0x1f3c) = 0;
    *(int*)((char*)this + a1 * 4 + 0x1f64) = 0;
    *(int*)((char*)this + a1 * 4 + 0x1f8c) = 0;
    *(int*)((char*)this + a1 * 4 + 0x1d70) = 0;
    *(int*)((char*)this + a1 * 4 + 0x2014) = 0xe;
    *(char*)((char*)this + a1 + 0x1fdc) = 0;
    *(int*)((char*)this + a1 * 4 + 0x203c) = 0;
    *(int*)((char*)this + a1 * 4 + 0x1fb4) = 0;
    *(int*)((char*)this + a1 * 4 + 0x1e44) = a2;
    *(int*)((char*)this + a1 * 4 + 0x1de0) = 0;
    *(int*)((char*)this + 0x15d0) = 0;
    *(int*)((char*)this + 0x15d4) = 0;
    *(int*)((char*)this + 0x15d8) = 0;
    *(int*)((char*)this + 0x15dc) = 0;
    *(int*)((char*)this + 0x15e0) = 0;
    *(int*)((char*)this + 0x15e4) = 0;
    ((C_cluster_437740*)*(int*)((char*)this + 0x15e8))->M_437490((int)a1);
    sub_4378C0(g_669558, 0x64f860, (int)a1, a2, a3, a4);
}

class C_cluster_428C20 {
public:
    void M_428C20(int a1, int a2);
};

// 0x42D5B0 — set entry a1 of the +0x1FB4 table to a2 when a1 is 1..+0x12D8,
// then reconfigure through 0x42F130(a1, 1), post 0x17AE through 0x428460, and,
// when +0x1C is non-zero and +0x1E38 is 3, mark +0x1E30 and run 0x428C20(0, 1).
MATCH_FUNC(0x42D5B0)
void S_42DEC0::M_42D5B0(unsigned int a1, int a2)
{
    if (a1 < 1)
        return;
    if (a1 > count_12d8)
        return;
    *(int*)((char*)this + a1 * 4 + 0x1fb4) = a2;
    M_42F130(a1, 1);
    ((T669558*)this)->M_428460(0x17ae);
    if (field_1c == 0)
        return;
    if (field_1e38 != 3)
        return;
    field_1e30 = 1;
    ((C_cluster_428C20*)this)->M_428C20(0, 1);
}
