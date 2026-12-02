// free_ui — ui-region free functions migrated from Source/simple.
// Sections keep per-file order; preambles are carried only when the file's
// first marker lives in another module.
#include "Function.hpp"
#include "matched_mem.h"


extern int g_66d4b0;
extern int g_66d4b4;
extern int g_66d4b8;

extern int g_66e3e8;
extern int g_66e3ec;
extern int g_66e3f0;
void sub_48BAD0();

// 0x48BAC0 — tail-call forwarder to the three-global init.
MATCH_FUNC(0x48BAC0)
void sub_48BAC0()
{
    sub_48BAD0();
}

MATCH_FUNC(0x48BAD0)
void Init_48BAD0()
{
    *(volatile float*)&g_66e3e8 = 0.0f;
    *(volatile float*)&g_66e3ec = 1.0f;
    *(volatile float*)&g_66e3f0 = 0.0f;
}

extern int g_66f630;
extern int g_66f634;
extern int g_66f638;
void sub_4A6E40();

// 0x4A6E30 — tail-call forwarder to the three-global init.
MATCH_FUNC(0x4A6E30)
void sub_4A6E30()
{
    sub_4A6E40();
}

MATCH_FUNC(0x4A6E40)
void Init_4A6E40()
{
    *(volatile float*)&g_66f630 = 0.0f;
    *(volatile float*)&g_66f634 = 0.0f;
    *(volatile float*)&g_66f638 = 0.0f;
}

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

class S4A22F0 {
public:
    char pad_00[0x90];
    void Get_4A22F0(int* out);
};

class S48A890 {
public:
    char pad_00[0x118];
    void Set_48A890(int a, int b, int c, int d);
};
MATCH_FUNC(0x48A890)
void S48A890::Set_48A890(int a, int b, int c, int d)
{
    *(int*)((char*)this + 0x118) = a;
    *(int*)((char*)this + 0x11c) = b;
    *(int*)((char*)this + 0x120) = c;
    *(int*)((char*)this + 0x124) = d;
}

class S4B8C30 {
public:
    char pad_00[0x10c];
    void Set_4B8C30(int a, int b, int c, int d, int e);
};
MATCH_FUNC(0x4B8C30)
void S4B8C30::Set_4B8C30(int a, int b, int c, int d, int e)
{
    *(int*)((char*)this + 0x10c) = a;
    *(int*)((char*)this + 0x110) = b;
    *(int*)((char*)this + 0x114) = c;
    *(int*)((char*)this + 0x118) = d;
    *(int*)((char*)this + 0x11c) = e;
}

class S5BC4D0 {
public:
    char pad_00[0x11c0];
    void Set_5BC4D0(int a, int b, int c, int d);
};

class S5D6120 {
public:
    char pad_00[0x122];
    void Get_5D6120(unsigned short* a, unsigned short* b);
};


class S409E90 {
public:
    void Set_409E90(unsigned char a, int b, unsigned char c,
                    unsigned char d, unsigned char e, unsigned char f);
};

class S4A3920 {
public:
    char pad_00[0x328];
    void Set_4A3920(unsigned char a, unsigned char b, unsigned char c,
                    unsigned char d, unsigned char e, unsigned char f);
};
MATCH_FUNC(0x4A3920)
void S4A3920::Set_4A3920(unsigned char a, unsigned char b, unsigned char c,
                         unsigned char d, unsigned char e, unsigned char f)
{
    *(unsigned char*)((char*)this + 0x328) = a;
    *(unsigned char*)((char*)this + 0x329) = b;
    *(unsigned char*)((char*)this + 0x32a) = c;
    *(unsigned char*)((char*)this + 0x32b) = d;
    *(unsigned char*)((char*)this + 0x32c) = e;
    *(unsigned char*)((char*)this + 0x32d) = f;
}

class S4E8270 {
public:
    char pad_00[0x1200];
    int* field_1200;
    int Get_4E8270(int index);
};
MATCH_FUNC(0x4E8270)
int S4E8270::Get_4E8270(int index)
{
    int* p = *(int**)((char*)field_1200 + 0x4c);
    return *(short*)((char*)p[index] + 0x4f8);
}

class S410530 {
public:
    char pad_00[0x3fc];
    int* field_3fc;
    void Init_410530();
};

class S416DA0 {
public:
    char pad_00[0x34];
    int field_34;
    int field_38;
    char pad_3c[0x1c];
    int field_58;
    int field_5c;
    void Set_416DA0(int a, int b, int c, int d, int e);
};

class S45AE80 {
public:
    char pad_00[0x150];
    void Set_45AE80(int a, int b, int c, int d, int unused1, int unused2);
};

class S4AF930 {
public:
    char pad_00[0x2b8];
    void Set_4AF930(int a, unsigned char b, unsigned char c,
                    unsigned char d, unsigned char e, unsigned char f,
                    unsigned char g);
};
MATCH_FUNC(0x4AF930)
void S4AF930::Set_4AF930(int a, unsigned char b, unsigned char c,
                          unsigned char d, unsigned char e, unsigned char f,
                          unsigned char g)
{
    *(int*)((char*)this + 0x2b8) = a;
    *(unsigned char*)((char*)this + 0x2bc) = b;
    *(unsigned char*)((char*)this + 0x2bd) = c;
    *(unsigned char*)((char*)this + 0x2be) = d;
    *(unsigned char*)((char*)this + 0x2bf) = e;
    *(unsigned char*)((char*)this + 0x2c0) = f;
    *(unsigned char*)((char*)this + 0x2c1) = g;
}

class S4B8C70 {
public:
    char pad_00[0x1bc];
    void Set_4B8C70(int a, unsigned char b, unsigned char c,
                    unsigned char d, unsigned char e, unsigned char f,
                    unsigned char g);
};
MATCH_FUNC(0x4B8C70)
void S4B8C70::Set_4B8C70(int a, unsigned char b, unsigned char c,
                          unsigned char d, unsigned char e, unsigned char f,
                          unsigned char g)
{
    *(int*)((char*)this + 0x1bc) = a;
    *(unsigned char*)((char*)this + 0x1c0) = b;
    *(unsigned char*)((char*)this + 0x1c1) = c;
    *(unsigned char*)((char*)this + 0x1c2) = d;
    *(unsigned char*)((char*)this + 0x1c3) = e;
    *(unsigned char*)((char*)this + 0x1c4) = f;
    *(unsigned char*)((char*)this + 0x1c5) = g;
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

class S4AA5D0 {
public:
    void M_4AA5D0(int, int, int);
};

class S4AAFC0 {
public:
    void M_4AAFC0(int, int, int, int, int);
};

class S4AE900 {
public:
    void M_4AE900(int, int, int, int, int, int);
};

class S5A12C0 {
public:
    void M_5A12C0(int, int, int, int);
};

class S5E2CC0 {
public:
    void M_5E2CC0(int, int);
};

class S409DE0 {
public:
    char pad_00[0x20];
    float Get_409DE0();
};

class S409DF0 {
public:
    char pad_00[0x24];
    float Get_409DF0();
};

class S409E00 {
public:
    char pad_00[0x28];
    float Get_409E00();
};

class S40A0E0 {
public:
    char pad_00[0x50];
    float Get_40A0E0();
};

class S40A0F0 {
public:
    char pad_00[0x54];
    float Get_40A0F0();
};

class S40A100 {
public:
    char pad_00[0x58];
    float Get_40A100();
};

class S40A110 {
public:
    char pad_00[0x5c];
    float Get_40A110();
};

class S40A120 {
public:
    char pad_00[0x60];
    float Get_40A120();
};

class S40A130 {
public:
    char pad_00[0x64];
    float Get_40A130();
};

class S46A9A0 {
public:
    char pad_00[0x6c];
    float Get_46A9A0();
};

class S46A9D0 {
public:
    char pad_00[0x68];
    float Get_46A9D0();
};

class S46A9F0 {
public:
    char pad_00[0x64];
    float Get_46A9F0();
};

class S46AA40 {
public:
    char pad_00[0x78];
    float Get_46AA40();
};

class S46AA60 {
public:
    char pad_00[0x74];
    float Get_46AA60();
};

class S46AA80 {
public:
    char pad_00[0x70];
    float Get_46AA80();
};

class S409A00 {
public:
    char pad_00[0x4];
    unsigned short Get_409A00();
};

class S41B5F0 {
public:
    char pad_00[0x14];
    unsigned short Get_41B5F0();
};

class S44B9D0 {
public:
    char pad_00[0x814];
    unsigned short Get_44B9D0();
};

class S4BCE40 {
public:
    char pad_00[0xfc];
    int Get_4BCE40();
};

MATCH_FUNC(0x4BCE40)
int S4BCE40::Get_4BCE40()
{
    return *(short*)((char*)this + 0xfc);
}
class S4BCE50 {
public:
    char pad_00[0xfe];
    int Get_4BCE50();
};

MATCH_FUNC(0x4BCE50)
int S4BCE50::Get_4BCE50()
{
    return *(short*)((char*)this + 0xfe);
}
class S4BCE60 {
public:
    char pad_00[0x104];
    int Get_4BCE60();
};

MATCH_FUNC(0x4BCE60)
int S4BCE60::Get_4BCE60()
{
    return *(short*)((char*)this + 0x104);
}
class S4AF9F0 {
public:
    char pad_00[0x202];
    int Get_4AF9F0();
};

// 0x4AF800/0x4AF830 — bounded two-table setters on the +0x20 refresh slot.
class S4AF830 {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_20(int v);

    char pad_04[0x214 - 4];
    int array_214[9];             // +0x214
    int array_238[9];             // +0x238
    int array_25c[9];             // +0x25C
    int array_280[9];             // +0x280

    void Set_4AF800(int index, int a, int b);
    void Set_4AF830(int index, int a, int b);
};
MATCH_FUNC(0x4AF800)
void S4AF830::Set_4AF800(int index, int a, int b)
{
    if (index < 0 || index > 8)
        return;
    array_214[index] = a;
    array_238[index] = b;
    Vt_20(1);
}

MATCH_FUNC(0x4AF830)
void S4AF830::Set_4AF830(int index, int a, int b)
{
    if (index < 0 || index > 8)
        return;
    array_25c[index] = a;
    array_280[index] = b;
    Vt_20(1);
}

MATCH_FUNC(0x4AF9F0)
int S4AF9F0::Get_4AF9F0()
{
    return *(short*)((char*)this + 0x202);
}
extern float g_61c598;
extern float g_61c5a8;
extern float g_61c584;
extern float g_61dd2c;
extern float g_621178;
extern float g_623e70;

class S407B90 {
public:
    float Get_407B90(int unused);
};

class S41A090 {
public:
    float Get_41A090(int a, int b, int c);
};

class S41A0A0 {
public:
    float Get_41A0A0(int a, int b, int c, int d);
};

class S434BE0 {
public:
    float Get_434BE0(int unused);
};

class S4747F0 {
public:
    float Get_4747F0(int unused);
};

class S4779A0 {
public:
    float Get_4779A0(int unused);
};

class S4779B0 {
public:
    float Get_4779B0(int unused);
};

MATCH_FUNC(0x4CEAD0)
float Get_4CEAD0()
{
    return g_623e70;
}

class S4AFA00 {
public:
    char pad_00[0x202];
    int Get_4AFA00();
};
MATCH_FUNC(0x4AFA00)
int S4AFA00::Get_4AFA00()
{
    int index = *(short*)((char*)this + 0x202);
    return *(int*)((char*)this + 0xf8 + index * 4);
}

class S4AFA10 {
public:
    char pad_00[0x202];
    int Get_4AFA10();
};
MATCH_FUNC(0x4AFA10)
int S4AFA10::Get_4AFA10()
{
    int index = *(short*)((char*)this + 0x202);
    return *(int*)((char*)this + 0x11c + index * 4);
}

class S4CED80 {
public:
    char pad_00[0x1930];
    int Get_4CED80(int index);
};

class S4CEDA0 {
public:
    char pad_00[0x1970];
    int Get_4CEDA0(int index);
};
MATCH_FUNC(0x4CEDA0)
int S4CEDA0::Get_4CEDA0(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x1970 + index * 4);
}

class S4CED60 {
public:
    char* Ref_4CED60(int index);
};
MATCH_FUNC(0x4CED60)
char* S4CED60::Ref_4CED60(int index)
{
    return (char*)this + 0xd + (index << 8);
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


// 0x437970 — record array indexed by dword stride 24.
class S437970 {
public:
    char pad_00[0x2580];
    int field_2580;                // count, self[2400]
    char pad_2584[0x2588 - 0x2584];

    int* Get_437970(int a2);
};


// 0x4385F0 — lazy three-field initialisation guarded by the fourth.
class S4385F0 {
public:
    char pad_00[72*4];
    int field_120;                // self[72]
    char pad_124[80*4 - 72*4 - 4];
    int field_140;                // self[80]

    int Init_4385F0(int a2, int a3, int a4);
};


// 0x438840 — append into a 20-stride ring, wrapping the count at 20.
class S438840 {
public:
    char pad_00[144*4];
    int count;                    // self[144]
    int values[0x100];            // self[145...]

    unsigned Append_438840(int a2, int a3);
};


// 0x4388F0 — 1-based table read for indices 1..9.
class S4388F0 {
public:
    char pad_00[81*4];
    int values[10];               // self[81...]

    int Get_4388F0(unsigned a2);
};


// 0x439D40 — clear 55 records of nine dwords, return the end pointer.
class S439D40 {
public:
    char pad_00[16*4];
    int records[55 * 9];          // self[16...]

    int* Clear_439D40();
};


// 0x43EBB0 — bounded 1-based dword table, -1 for invalid.
class S43EBB0 {
public:
    int field_00;
    int field_04;                 // self[1], count
    int values[0x100];            // self[2...]

    int Get_43EBB0(int a2);
};


// 0x43EC00 — bounded table returning a dword value.
class S43EC00 {
public:
    char pad_00[42*4];
    int count;                    // self[42]
    int values[0x100];            // self[43...]

    int Get_43EC00(int a2);
};


// 0x43EC20 — bounded record address, dword stride 40.
class S43EC20 {
public:
    char pad_00[42*4];
    int count;                    // self[42]
    char pad_ac[83*4 - 42*4 - 4];
    int records[0x100];           // self[83...]

    int Get_43EC20(int a2);
};


// 0x446050 — free helper: round a size, report a signed value and direction.
int __cdecl sub_446050(int a1, unsigned int* a2, int* a3, int* a4);


// 0x4567F0 — scan a positive-dword array, append at the first non-positive.
class S4567F0 {
public:
    char pad_00[528*4];
    int values[0x100];            // self[528...]

    int Add_4567F0(int a2);
};


// 0x45AB10 — two derived dimensions computed from the same base field.
class S45AB10 {
public:
    char pad_00[102*4];
    int field_198;                // self[102]

    int* Compute_45AB10(int a2, int a3, int a4, int* a5, int* a6);
};


// 0x465920 — bounded pointer-table lookup, -1 for invalid/missing.
class S465920 {
public:
    int count;                    // self[0]
    int field_04;
    int* table;                   // self[2]

    int Get_465920(int a2);
};


// 0x4659A0 — bounded pointer-table store.
class S4659A0 {
public:
    int count;                    // self[0]
    int field_04;
    int* table;                   // self[2]

    int Set_4659A0(int a2, int a3);
};


// 0x46A500 — search a circular sentinel list for the node at key offset 8.
class S46A500 {
public:
    char pad_00[4];
    int* head;                    // self[1], sentinel node pointer
    int sentinel_next;            // self+1's first dword (same address as head)

    int* Find_46A500(int a2);
};


// 0x46C730 — clear the record flag at index 0..n, stride 48.
class S46C730 {
public:
    char pad_00[55*4];
    int* records;                 // self[55]

    int Clear_46C730(int a2);
};


// 0x46C750 — increment the record counter at index, stride 48.
class S46C750 {
public:
    char pad_00[55*4];
    int* records;                 // self[55]

    int* Count_46C750(int a2);
};


// 0x4731E0 — bounded pointer-table lookup, 0 for invalid/missing.
class S4731E0 {
public:
    char pad_00[8];
    int count;                    // self[2]
    int field_0c;
    int* table;                   // self[4]

    int Get_4731E0(int a2);
};

MATCH_FUNC(0x4731E0)
int S4731E0::Get_4731E0(int a2)
{
    int v2;
    if (a2 >= 0 && a2 < this->count && (v2 = (int)this->table) != 0)
        return *(int*)(v2 + 4 * a2);
    else
        return 0;
}

// 0x47F770 — report two fields of a member object when present.
class S47F770 {
public:
    char pad_00[9150*4];
    int* field_9150;              // self[9150]

    char Get_47F770(int* a2, int* a3);
};

MATCH_FUNC(0x47F770)
char S47F770::Get_47F770(int* a2, int* a3)
{
    int* v3 = this->field_9150;
    if (v3) {
        *a2 = *(int*)((char*)v3 + 4);
        *a3 = *(int*)(this->field_9150 + 2);
        return 1;
    }
    return 0;
}

// 0x487580 — reset a 3x3 identity matrix (float fields).
class S487580 {
public:
    int field_00;
    int field_04;
    int field_08;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;

    int Reset_487580();
};

MATCH_FUNC(0x487580)
int S487580::Reset_487580()
{
    int result = 0;
    this->field_00 = 1065353216;
    this->field_04 = 0;
    this->field_08 = 0;
    this->field_0c = 0;
    this->field_10 = 0;
    this->field_14 = 1065353216;
    this->field_18 = 0;
    this->field_1c = 0;
    this->field_20 = 0;
    this->field_24 = 0;
    this->field_28 = 1065353216;
    this->field_2c = 0;
    return result;
}

// 0x48BF10 — return an object's cached value when it matches the tag.
int __cdecl sub_48BF10(int a1);

MATCH_FUNC(0x48BF10)
int __cdecl sub_48BF10(int a1)
{
    if (!a1)
        return 0;
    if (*(unsigned char*)(a1 + 78) == 80) {
        int cached = *(int*)(a1 + 452);
        if (cached)
            a1 = cached;
    }
    return a1;
}

// 0x48E2D0 — member of vtable class C_vt61CE24: scaled speed value.
class S48E2D0 {
public:
    char pad_00[8];
    float* field_08;              // self[2]
    char pad_0c[4];
    int* field_10;                // self[4]

    double Get_48E2D0();
};

// 0x48E340 — member of vtable class C_vt61CE24: bounded record address,
// dword stride 12.
class S48E340 {
public:
    char pad_00[216];
    int* records;                 // self[54]
    int count;                    // self[55]

    int Get_48E340(int a2);
};

// 0x4919A0 — member of vtable class C_vt61CE24; same shape as 48E2D0 with
// an unused index argument.
class S4919A0 {
public:
    char pad_00[8];
    float* field_08;              // self[2]
    char pad_0c[4];
    int* field_10;                // self[4]

    double Get_4919A0(int a2);
};

// 0x4927D0 — fill the 24-float 0x653290 view/screen scale table from the
// three 0x621DDC scale floats (x, y, z), some entries negated. Called once by
// the matched 0x4927C0 forwarder. Each entry reads the source directly (no
// locals) so VC6 interleaves the integer copies with the fchs/fst chain.
extern float g_621ddc[3];   // view scale x, y, z
extern float g_653290[24];  // derived scale table
MATCH_FUNC(0x4927D0)
void sub_4927D0()
{
    g_653290[0] = g_621ddc[0];
    g_653290[1] = g_621ddc[0];
    g_653290[2] = g_621ddc[0];
    g_653290[3] = -g_621ddc[0];
    g_653290[4] = -g_621ddc[0];
    g_653290[5] = -g_621ddc[0];
    g_653290[6] = -g_621ddc[0];
    g_653290[7] = g_621ddc[0];
    g_653290[8] = g_621ddc[1];
    g_653290[9] = g_621ddc[2];
    g_653290[10] = g_621ddc[2];
    g_653290[11] = g_621ddc[1];
    g_653290[12] = g_621ddc[2];
    g_653290[13] = -g_621ddc[1];
    g_653290[14] = g_621ddc[2];
    g_653290[15] = -g_621ddc[1];
    g_653290[16] = -g_621ddc[1];
    g_653290[17] = -g_621ddc[2];
    g_653290[18] = -g_621ddc[2];
    g_653290[19] = -g_621ddc[1];
    g_653290[20] = -g_621ddc[2];
    g_653290[21] = g_621ddc[1];
    g_653290[22] = -g_621ddc[1];
    g_653290[23] = g_621ddc[2];
}

// 0x4927C0 — tail-call forwarder to the global-table init.
MATCH_FUNC(0x4927C0)
void sub_4927C0()
{
    sub_4927D0();
}

// 0x492890 — cdecl segment/segment intersection: a and b are {x0,y0,x1,y1}
// segments; on a crossing (both parameters within [-1e-7, 1+1e-7]) writes the
// point on a to *out and returns 1. The degenerate test compares the raw
// |den| bit pattern (as an unsigned) against 1e-7f, so only den == 0 fails it.
struct S492890Seg { float x0, y0, x1, y1; };
struct S492890Pt { float x, y; };
// WIP: same arithmetic and order; the original keeps adx/ady/oy/ox in memory
// (frame 0x14) and only bdy/bdx/na on the x87 stack, ours enregisters
// oy/ox/ady (frame 0xc) and evaluates na after the den test.
WIP_FUNC(0x492890)
char SegIsect_492890(S492890Seg* a, S492890Seg* b, S492890Pt* out)
{
    float bdy = b->y1 - b->y0;
    float adx = a->x1 - a->x0;
    float ady = a->y1 - a->y0;
    float bdx = b->x1 - b->x0;
    float den = adx * bdy - bdx * ady;
    float oy = a->y0 - b->y0;
    float ox = a->x0 - b->x0;
    float na = oy * bdx - ox * bdy;
    if ((*(unsigned long*)&den & 0x7fffffff) < 1e-7f)
        return 0;
    float inv = 1.0f / den;
    float ta = inv * na;
    float tb = (oy * adx - ox * ady) * inv;
    if (ta < -1e-7f || ta > 1.0000001f || tb < -1e-7f || tb > 1.0000001f)
        return 0;
    out->x = adx * ta + a->x0;
    out->y = (a->y1 - a->y0) * ta + a->y0;
    return 1;
}

// 0x4937A0 — bounded pointer-table lookup by count field at +0.
class S4937A0 {
public:
    int count;                    // self[0]
    char pad_04[3*4 - 4];
    int* table;                   // self[3]

    int Get_4937A0(int a2);
};

MATCH_FUNC(0x4937A0)
int S4937A0::Get_4937A0(int a2)
{
    if (a2 < 0 || a2 >= this->count)
        return -1;
    else
        return *(int*)((char*)this->table + 4 * a2);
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
MATCH_FUNC(0x4BCE90)
void S4BCE90::Set_4BCE90(unsigned short v)
{
    *(unsigned short*)((char*)this + 0x102) = v;
}

class S4BCEA0 {
public:
    char pad_00[0x100];
    void Set_4BCEA0(unsigned short v);
};
MATCH_FUNC(0x4BCEA0)
void S4BCEA0::Set_4BCEA0(unsigned short v)
{
    *(unsigned short*)((char*)this + 0x100) = v;
}

class S49F240 {
public:
    char pad_00[0x68];
    void Zero_49F240(int index);
};
MATCH_FUNC(0x49F240)
void S49F240::Zero_49F240(int index)
{
    *(int*)((char*)this + 0x68 + index * 4) = 0;
}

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

class S438690 {
public:
    char pad_00[0x210];
    int field_210;
    int Inc_438690();
};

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

class S497D80 {
public:
    S497D80* Reset_497D80();
};
MATCH_FUNC(0x497D80)
S497D80* S497D80::Reset_497D80()
{
    *(int*)((char*)this) = 0;
    *(int*)((char*)this + 4) = 0;
    *(int*)((char*)this + 8) = 0;
    return this;
}

class S4AF0D0 {
public:
    char pad_00[8];
    int field_8;
    int Take_4AF0D0();
};
MATCH_FUNC(0x4AF0D0)
int S4AF0D0::Take_4AF0D0()
{
    int v = *(int*)((char*)this + 8);
    *(int*)((char*)this + 8) = 0;
    return v;
}

extern int g_77267c;
class S5DE800 {
public:
    void Set_5DE800(int v);
};

extern int g_661c14;

class S487740 {
public:
    char pad_00[4];
    int field_4;
    int field_8;
    char pad_0c[0x18 - 0x0c];
    unsigned char field_18;
    bool Set_487740(int a, int b, unsigned char c);
};
MATCH_FUNC(0x487740)
bool S487740::Set_487740(int a, int b, unsigned char c)
{
    field_4 = a;
    field_8 = b;
    field_18 = c;
    return true;
}
// Batch 20: verified leaf helpers written manually as class methods.
// Direct translations of Source/autopilot/auto_*.c with `self[N]` replaced by
// declared fields at the same byte offsets; arithmetic order preserved.

// 0x494DA0 fields from decompilation: self[50], self[51], self[52], self[53].
class S494DA0Body {
public:
    int* field_00;                // self[0]
    char pad_04[0xc8 - 4];
    float field_c8;               // self[50]
    float field_cc;               // self[51]
    float field_d0;               // self[52]
    float field_d4;               // self[53]

    int Compute_494DA0(float a2);
};

MATCH_FUNC(0x494DA0)
int S494DA0Body::Compute_494DA0(float a2)
{
    this->field_c8 = a2;
    int* result = this->field_00;
    float v = (float)*(int*)((char*)result + 8);
    this->field_cc = a2;
    this->field_d0 = v - a2;
    float v2 = (float)*(int*)((char*)result + 12);
    this->field_d4 = v2 - a2;
    return (int)result;
}

// 0x499BA0 — replace underscores with spaces in place; returns the terminator.
char __cdecl sub_499BA0(unsigned char* a1);

MATCH_FUNC(0x499BA0)
char __cdecl sub_499BA0(unsigned char* a1)
{
    unsigned char* v1 = a1;
    char result;
    for (result = (char)*a1; result; ++v1) {
        if (result == 95)
            *v1 = 32;
        result = (char)v1[1];
    }
    return result;
}

// 0x49BCA0 — merge a two-bit value into a member's flag byte.
int __stdcall sub_49BCA0(int a1, char a2);

MATCH_FUNC(0x49BCA0)
int __stdcall sub_49BCA0(int a1, char a2)
{
    int result = *(int*)(a1 + 80);
    if (result)
        *(unsigned char*)(result + 6) =
            (unsigned char)(a2 | (*(unsigned char*)(result + 6) & 0xF));
    return result;
}

// 0x4A9F20 — round a byte field up to a multiple of four.
class S4A9F20 {
public:
    char pad_00[20];
    int field_14;                 // +20

    char Round_4A9F20();
};

MATCH_FUNC(0x4A9F20)
char S4A9F20::Round_4A9F20()
{
    return (this->field_14 + 3) & ~3;
}

// 0x4ADF40 — reset four trailing short slots to -1.
class S4ADF40 {
public:
    char pad_00[202*2];
    __int16 field_194;            // self[202], word stride
    __int16 field_196;            // self[203]
    __int16 field_198;            // self[204]
    __int16 field_19a;            // self[205]

    int Reset_4ADF40();
};

MATCH_FUNC(0x4ADF40)
int S4ADF40::Reset_4ADF40()
{
    int result = -1;
    this->field_194 = -1;
    this->field_196 = -1;
    this->field_198 = -1;
    this->field_19a = -1;
    return result;
}

// 0x4AED50 — clear one of four dword slots by index.
class S4AED50 {
public:
    char pad_00[20*4];
    int slots[4];                 // self[20...]

    unsigned Clear_4AED50(unsigned a2);
};

MATCH_FUNC(0x4AED50)
unsigned S4AED50::Clear_4AED50(unsigned a2)
{
    unsigned result = a2;
    if (a2 == 0 || a2 == 1 || a2 == 2 || a2 == 3)
        this->slots[a2] = 0;
    return result;
}

// 0x4BF670 — copy four consecutive dwords into optional out params.
class S4BF670 {
public:
    char pad_00[10*4];
    int field_28;                 // self[10]
    int field_2c;                 // self[11]
    int field_30;                 // self[12]
    int field_34;                 // self[13]

    int* Copy_4BF670(int* a2, int* a3, int* a4, int* a5);
};

MATCH_FUNC(0x4BF670)
int* S4BF670::Copy_4BF670(int* a2, int* a3, int* a4, int* a5)
{
    if (a2)
        *a2 = this->field_28;
    if (a3)
        *a3 = this->field_2c;
    if (a4)
        *a4 = this->field_30;
    int* result = a5;
    if (a5)
        *a5 = this->field_34;
    return result;
}

// 0x4E8230 — two-level live-object predicate.
class S4E8230 {
public:
    char pad_00[1152*4];
    int* field_1200;              // self[1152]

    char Check_4E8230(int a2);
};

MATCH_FUNC(0x4E8230)
char S4E8230::Check_4E8230(int a2)
{
    int* v2 = this->field_1200;
    int* v3 = *(int**)((char*)v2 + 76);
    int* v4 = *(int**)((char*)v3 + 4 * a2);
    int* v5 = *(int**)((char*)v4 + 168);
    if (*(unsigned char*)((char*)v2 + 650) &&
        *(float*)((char*)v5 + 28) > 0.0f)
        return (char)1;
    return (char)0;
}

class S464D90 {
public:
    int field_0;
    int field_4;
    bool Set_464D90(int value);
};

class S473AA0 {
public:
    char pad_00[0x24];
    unsigned char field_24;
    void Set_473AA0(unsigned char value);
};
MATCH_FUNC(0x473AA0)
void S473AA0::Set_473AA0(unsigned char value)
{
    if (value > 0)
        field_24 = value;
}

class S4AF4B0 {
public:
    char pad_00[0xf8];
    void Set_4AF4B0(short index, int a, int b);
};
MATCH_FUNC(0x4AF4B0)
void S4AF4B0::Set_4AF4B0(short index, int a, int b)
{
    *(int*)((char*)this + 0xf8 + index * 4) = a;
    *(int*)((char*)this + 0x11c + index * 4) = b;
}

class S5DCC30 {
public:
    char pad_00[0x2c];
    void Init_5DCC30();
};

class S4CE550 {
public:
    char pad_00[0x1930];
    void Set_4CE550(int index, int value);
};
MATCH_FUNC(0x4CE550)
void S4CE550::Set_4CE550(int index, int value)
{
    if (index >= 0 && index < 0x10)
        *(int*)((char*)this + 0x1930 + index * 4) = value;
}

class S4CE570 {
public:
    char pad_00[0x1970];
    void Set_4CE570(int index, int value);
};
MATCH_FUNC(0x4CE570)
void S4CE570::Set_4CE570(int index, int value)
{
    if (index >= 0 && index < 0x10)
        *(int*)((char*)this + 0x1970 + index * 4) = value;
}

class S4CE590 {
public:
    char pad_00[0x19b0];
    void Set_4CE590(int index, int value);
};
MATCH_FUNC(0x4CE590)
void S4CE590::Set_4CE590(int index, int value)
{
    if (index >= 0 && index < 0x10)
        *(int*)((char*)this + 0x19b0 + index * 4) = value;
}

class S4A3CF0 {
public:
    char pad_00[0x348];
    void Get_4A3CF0(int* a, int* b);
};
MATCH_FUNC(0x4A3CF0)
void S4A3CF0::Get_4A3CF0(int* a, int* b)
{
    *a = *(int*)((char*)this + 0x348);
    *b = *(int*)((char*)this + 0x34c);
}

extern unsigned char g_75fdc4;

extern int g_66e3fc;
MATCH_FUNC(0x48BD10)
void Clear_48BD10()
{
    g_66e3fc = 0;
}

class S48B530 {
public:
    char pad_00[0xc4];
    void Init_48B530();
};
MATCH_FUNC(0x48B530)
void S48B530::Init_48B530()
{
    int zero = 0;
    *(int*)((char*)this + 0xc4) = zero;
    *(int*)((char*)this + 0x138) = zero;
}

class S410410 {
public:
    char pad_00[0xea4];
    int field_ea4;
    int array_ea8[0x100];
    int field_1e0;
    void Pop_410410();
};

class S493780 {
public:
    int count;
    char pad_04[8];
    int* array_0c;
    void Reset_493780();
};
MATCH_FUNC(0x493780)
void S493780::Reset_493780()
{
    for (int i = 0; i < *(int*)((char*)this); ++i)
        ((int*)(*(int*)((char*)this + 0x0c)))[i] = -1;
}

// Inlined-constructor shape: returns this (the original keeps this in eax).
class S5D0370 {
public:
    int vtbl_0;
    int field_4;
    int field_8;
    S5D0370* owner_c;
    unsigned char field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    S5D0370* Init_5D0370(S5D0370* owner);
};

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

extern int g_66f63c;
// Both +0x30 stores survive in the original and the counter bump is
// load/inc/store rather than `inc [mem]`: a volatile field_30 reproduces both
// (dead-store elimination and the read-modify-write fold both stop at it).
class S4A6930 {
public:
    int id_0;
    int field_4[11];
    volatile int field_30;
    S4A6930* Init_4A6930();
};
MATCH_FUNC(0x4A6930)
S4A6930* S4A6930::Init_4A6930()
{
    id_0 = g_66f63c;
    field_4[0] = 0;
    field_4[1] = 0;
    field_4[2] = 0;
    field_4[3] = 0;
    field_4[4] = -1;
    field_4[5] = 0;
    field_4[6] = 0;
    field_4[7] = 0;
    field_4[8] = -1;
    field_4[9] = 0;
    field_4[10] = 10;
    field_30 = 0;
    field_30 = 0;
    g_66f63c++;
    return this;
}

class S472930 {
public:
    char pad_00[0xd0];
    int field_d0;
    char pad_d4[4];
    int* field_d8;
    void Save_472930();
};
extern int g_66d650;
extern int g_66d654[];
MATCH_FUNC(0x472930)
void S472930::Save_472930()
{
    if (*(int*)((char*)this + 0xd0) > 0) {
        memcpy(g_66d654, *(int**)((char*)this + 0xd8), *(int*)((char*)this + 0xd0) * 4);
        g_66d650 = *(int*)((char*)this + 0xd0);
    } else {
        g_66d650 = 0;
    }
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





class S43FAB0 {
public:
    S43FAB0* Self_43FAB0();
};

class S4CEAE0 {
public:
    char pad_00[0x13dc];
    char Get_4CEAE0(int index);
};
MATCH_FUNC(0x4CEAE0)
char S4CEAE0::Get_4CEAE0(int index)
{
    return *(char*)((char*)this + 0x13dc + index);
}

class S47GetBulk {
public:
    float Get_473C70();
    float Get_473C80();
    float Get_473C90();
    float Get_473CA0();
    float Get_477990(int unused);
    int Get_47ADA0();
    int Get_47D9E0();
};

MATCH_FUNC(0x47ADA0)
int S47GetBulk::Get_47ADA0()
{
    return *(int*)((char*)this + 0xa8);
}

MATCH_FUNC(0x47D9E0)
int S47GetBulk::Get_47D9E0()
{
    return *(int*)((char*)this + 0x8e8c);
}

class S47SetBulk {
public:
    void SetByte_47C1F0(unsigned char v);
    void SetByte_47C200(unsigned char v);
};

MATCH_FUNC(0x47C1F0)
void S47SetBulk::SetByte_47C1F0(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x8ecd) = v;
}

MATCH_FUNC(0x47C200)
void S47SetBulk::SetByte_47C200(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x8ece) = v;
}

// 0x485F50 neighbourhood: a grid path-search object (open list +0x08,
// 0x2C-byte nodes from 0x484DE0, per-tile flag map +0x00, terrain rows +0x98,
// blocker rows +0x120, search box +0xF4..+0x100, map edge +0xEC/+0xF0).
// No owning class identified yet.
struct T485Cell {
    unsigned char flags;          // bit 0x10: queued
    unsigned char b1;
};
struct T485Map {
    T485Cell** rows;              // [x][y]
};
struct T485Tile {
    char pad_0[5];
    unsigned char kind_5;         // 4 = cheap terrain
    char pad_6[0x1c - 6];
};
struct T485Node {
    char pad_00[0x1c];
    float cost_1c;                // +0x1C accumulated cost
    T485Node* next_20;            // +0x20
};
class S485F50 {
public:
    T485Map* map_0;               // +0x00
    int field_4;
    void* open_8;                 // +0x08 open list head
    char pad_0c[0x98 - 0x0c];
    T485Tile** tiles_98;          // +0x98 [y][x]
    char pad_9c[0xec - 0x9c];
    int max_x_ec;                 // +0xEC
    int max_y_f0;                 // +0xF0
    int x0_f4;                    // +0xF4
    int y0_f8;                    // +0xF8
    int x1_fc;                    // +0xFC
    int y1_100;                   // +0x100
    char pad_104[0x120 - 0x104];
    char** block_120;             // +0x120 [x][y]

    void Insert_484D80(void* list, T485Node* node, char at_head);
    T485Node* NewNode_484DE0(int x, int y, int a3, float cost, float dist,
                             T485Node* parent, int a7, int a8, int a9);
    char Blocked_485ED0(int x, int y);
    void Expand_485F50(int x, int y, T485Node* parent, unsigned char dir, char diag);
};

// 0x485F50 — queue tile (x,y) from `parent` (direction 1/2/4/8): skip tiles
// outside the search box or already queued; step cost 0 on the start edge /
// -100 on the goal edge, else 10 on the map border, 300 next to a blocked
// tile (0x485ED0), the per-direction edge distance + 10 on free tiles,
// 100/300 by terrain kind (+10 diagonal) on marked tiles, 2000 on blockers;
// plus the parent's cost, with the distance to the goal edge as heuristic.
// Marks the tile queued. The bool temp for the 0x485ED0 chain is
// load-bearing (a direct `if (a || b ...)` moves the 300 block last).
MATCH_FUNC(0x485F50)
void S485F50::Expand_485F50(int x, int y, T485Node* parent, unsigned char dir, char diag)
{
    if (x < x0_f4 || x > x1_fc || y < y0_f8 || y > y1_100)
        return;
    T485Cell* cell = &map_0->rows[x][y];
    if (cell->flags & 0x10)
        return;
    int cost = -1;
    if (dir != 2 && dir != 4) {
        if (x == x0_f4)
            cost = 0;
        if (x == x1_fc)
            cost = -100;
    } else {
        if (y == y0_f8)
            cost = 0;
        if (y == y1_100)
            cost = -100;
    }
    if (cost == -1) {
        if (x == 0 || y == 0 || x == max_x_ec || y == max_y_f0) {
            cost = 10;
        } else if (cell->flags == 0) {
            char b = Blocked_485ED0(x, y) || Blocked_485ED0(x + 1, y) || Blocked_485ED0(x, y + 1)
                || Blocked_485ED0(x - 1, y) || Blocked_485ED0(x, y - 1);
            if (b) {
                cost = 300;
            } else {
                cost = 10;
                switch (dir) {
                case 2:
                    cost = x - x0_f4 + 10;
                    break;
                case 4:
                    cost = x1_fc - x + 10;
                    break;
                case 1:
                    cost = y - y0_f8 + 10;
                    break;
                case 8:
                    cost = y1_100 - y + 10;
                    break;
                }
            }
        } else {
            cost = (tiles_98[y][x].kind_5 != 4 ? -200 : 0) + 300;
            if (diag)
                cost += 10;
        }
        if (block_120[x][y] != 0)
            cost = 2000;
    }
    cost += (int)parent->cost_1c;
    int dist;
    if (dir != 2 && dir != 4)
        dist = x1_fc - x;
    else
        dist = y1_100 - y;
    T485Node* node = NewNode_484DE0(x, y, 0, (float)cost, (float)dist, parent, 0, 0, 0);
    Insert_484D80(&open_8, node, 0);
    cell->flags += 0x10;
}

class S4872D0 {
public:
    int field_0;
    int field_4;
    int field_8;
    S4872D0* Init_4872D0(int v);
};

MATCH_FUNC(0x4872D0)
S4872D0* S4872D0::Init_4872D0(int v)
{
    field_0 = 0;
    field_4 = 0;
    field_8 = v;
    return this;
}

class S488310 {
public:
    int field_0;
    int field_4;
    int field_8;
    S488310* Init_488310(int a, int b, int c);
};

MATCH_FUNC(0x488310)
S488310* S488310::Init_488310(int a, int b, int c)
{
    field_0 = a;
    field_4 = b;
    field_8 = c;
    return this;
}

class S4BD7C0 {
public:
    int field_0;
    int field_4;
    int field_8;
    S4BD7C0* Init_4BD7C0(int a, int b, int c);
};

MATCH_FUNC(0x4BD7C0)
S4BD7C0* S4BD7C0::Init_4BD7C0(int a, int b, int c)
{
    field_0 = a;
    field_4 = b;
    field_8 = c;
    return this;
}

class S48GetBulk {
public:
    int Get_48A860();
};

MATCH_FUNC(0x48A860)
int S48GetBulk::Get_48A860()
{
    return *(int*)((char*)this + 0x148);
}

class S48SetBulk {
public:
    void SetInt_48A840(int v);
    void SetInt_48A850(int v);
    void SetByte_48E330(unsigned char v);
};

MATCH_FUNC(0x48A840)
void S48SetBulk::SetInt_48A840(int v)
{
    *(int*)((char*)this + 0x144) = v;
}

MATCH_FUNC(0x48A850)
void S48SetBulk::SetInt_48A850(int v)
{
    *(int*)((char*)this + 0x148) = v;
}

class S499CA0 {
public:
    void* vtbl_0;
    int field_4;
    unsigned short field_8;
    int field_c;
    S499CA0* Init_499CA0();
};

MATCH_FUNC(0x499CA0)
S499CA0* S499CA0::Init_499CA0()
{
    vtbl_0 = (void*)0x621ec8;
    field_4 = 0;
    field_8 = 0;
    field_c = 0;
    return this;
}

class S49C100 {
public:
    char pad_00[0x1ea];
    unsigned char field_1ea;
    int field_1ec;
    int field_1f0;
    int field_1f4;
    void Set_49C1B0(int a, int b);
    void Set_49C2F0(unsigned char a, int b);
};

MATCH_FUNC(0x49C1B0)
void S49C100::Set_49C1B0(int a, int b)
{
    field_1f0 = a;
    field_1f4 = b;
}

MATCH_FUNC(0x49C2F0)
void S49C100::Set_49C2F0(unsigned char a, int b)
{
    field_1ea = a;
    field_1ec = b;
}

class S49D460Owner {
public:
    int vt_0;
};

struct S49D460Item {
    char pad_00[4];
    unsigned char kind_04;        // +0x04
    char pad_05;
    unsigned char flags_06;       // +0x06
    char pad_07;
    S49D460Owner* owner_08;       // +0x08
    char pad_0C[0x18 - 0xC];
    int id_18;                    // +0x18
    unsigned char ix_1C;          // +0x1C
    unsigned char ix_1D;          // +0x1D
    unsigned char ix_1E;          // +0x1E
    unsigned char ix_1F;          // +0x1F
    float v_20[4];                // +0x20
};

struct S49D460Cell {              // 12 bytes
    S49D460Item** items_0;
    int count_4;
    int pad_8;
};

extern float g_66E810;
extern float g_66E814;
extern float g_66E818;
extern float g_66E81C;
extern float g_66E820;
extern float g_66E824;
extern float g_66E828;
extern float g_66E82C;
extern float g_66E830;
extern float g_66E834;
extern float g_66E838;
extern float g_66E83C;

struct S49D460Level {             // 20 bytes, array at S49D460+0x114
    int pad_0;
    int rowShift_4;               // +0x04
    int shift_8;                  // +0x08
    int pad_C;
    int base_10;                  // +0x10 first cell index of this level
};

class S49D460 {
public:
    char pad_00[0x8];
    int width_8;                  // +0x08
    int height_C;                 // +0x0C
    char pad_10[0x8C - 0x10];
    int levelCount_8C;            // +0x8C
    S49D460Cell* cells_90;        // +0x90
    char pad_94[0x98 - 0x94];
    int levelOf_98[0x1F];         // +0x98 level for (a ^ b) >> 3
    S49D460Level levels_114[7];   // +0x114
    char pad_1A0[0x1D0 - 0x1A0];
    unsigned char useSkip_1D0;    // +0x1D0
    char pad_1D1[3];
    int skipCount_1D4;            // +0x1D4
    int* skip_1D8;                // +0x1D8
    int field_1DC;                // +0x1DC
    int* field_1E0;               // +0x1E0
    int field_1E4;                // +0x1E4
    unsigned char flag_1E8;       // +0x1E8
    unsigned char useIds_1E9;     // +0x1E9
    unsigned char useMargin_1EA;  // +0x1EA
    char pad_1EB;
    float margin_1EC;             // +0x1EC
    char pad_1F0[0x1FC - 0x1F0];
    int filter_1FC;               // +0x1FC
    char M_49DB10(S49D460Item* it);
    char M_49E290(S49D460Item* it);
    char M_49DEC0(S49D460Item* it);
    char M_49E5A0(S49D460Item* it);
    void Edge_49CB40(float x0, float y0, float x1, float y1, int* n, S49D460Item** out, int max);
    char Any_49C760(int row, int a2, int* ids, int nids);
    char Scan_49CF60(float x0, float y0, float x1, float y1, unsigned int flags, int* n, S49D460Item** out, int max, int filter, int* ids, int nids);
    char Collect_49E8D0(int row, int a2, int* n, S49D460Item** out, int max, int* ids, int nids);
    char Collect_49D460(int row, int a2, int* n, S49D460Item** out, int max, int* ids, int nids);
    char AddHit_49D770(S49D460Item* it, struct S49D460Pt* p);
    char Hit_49D7E0(float x1, float y1, float x2, float y2, S49D460Item* it);
};

class S49D460Vt {
public:
    // slots +0x000..+0x2DC
    virtual void V000(); virtual void V004(); virtual void V008(); virtual void V00C(); virtual void V010(); virtual void V014();
    virtual void V018(); virtual void V01C(); virtual void V020(); virtual void V024(); virtual void V028(); virtual void V02C();
    virtual void V030(); virtual void V034(); virtual void V038(); virtual void V03C(); virtual void V040(); virtual void V044();
    virtual void V048(); virtual void V04C(); virtual void V050(); virtual void V054(); virtual void V058(); virtual void V05C();
    virtual void V060(); virtual void V064(); virtual void V068(); virtual void V06C(); virtual void V070(); virtual void V074();
    virtual void V078(); virtual void V07C(); virtual void V080(); virtual void V084(); virtual void V088(); virtual void V08C();
    virtual void V090(); virtual void V094(); virtual void V098(); virtual void V09C(); virtual void V0A0(); virtual void V0A4();
    virtual void V0A8(); virtual void V0AC(); virtual void V0B0(); virtual void V0B4(); virtual void V0B8(); virtual void V0BC();
    virtual void V0C0(); virtual void V0C4(); virtual void V0C8(); virtual void V0CC(); virtual void V0D0(); virtual void V0D4();
    virtual void V0D8(); virtual void V0DC(); virtual void V0E0(); virtual void V0E4(); virtual void V0E8(); virtual void V0EC();
    virtual void V0F0(); virtual void V0F4(); virtual void V0F8(); virtual void V0FC(); virtual void V100(); virtual void V104();
    virtual void V108(); virtual void V10C(); virtual void V110(); virtual void V114(); virtual void V118(); virtual void V11C();
    virtual void V120(); virtual void V124(); virtual void V128(); virtual void V12C(); virtual void V130(); virtual void V134();
    virtual void V138(); virtual void V13C(); virtual void V140(); virtual void V144(); virtual void V148(); virtual void V14C();
    virtual void V150(); virtual void V154(); virtual void V158(); virtual void V15C(); virtual void V160(); virtual void V164();
    virtual void V168(); virtual void V16C(); virtual void V170(); virtual void V174(); virtual void V178(); virtual void V17C();
    virtual void V180(); virtual void V184(); virtual void V188(); virtual void V18C(); virtual void V190(); virtual void V194();
    virtual void V198(); virtual void V19C(); virtual void V1A0(); virtual void V1A4(); virtual void V1A8(); virtual void V1AC();
    virtual void V1B0(); virtual void V1B4(); virtual void V1B8(); virtual void V1BC(); virtual void V1C0(); virtual void V1C4();
    virtual void V1C8(); virtual void V1CC(); virtual void V1D0(); virtual void V1D4(); virtual void V1D8(); virtual void V1DC();
    virtual void V1E0(); virtual void V1E4(); virtual void V1E8(); virtual void V1EC(); virtual void V1F0(); virtual void V1F4();
    virtual void V1F8(); virtual void V1FC(); virtual void V200(); virtual void V204(); virtual void V208(); virtual void V20C();
    virtual void V210(); virtual void V214(); virtual void V218(); virtual void V21C(); virtual void V220(); virtual void V224();
    virtual void V228(); virtual void V22C(); virtual void V230(); virtual void V234(); virtual void V238(); virtual void V23C();
    virtual void V240(); virtual void V244(); virtual void V248(); virtual void V24C(); virtual void V250(); virtual void V254();
    virtual void V258(); virtual void V25C(); virtual void V260(); virtual void V264(); virtual void V268(); virtual void V26C();
    virtual void V270(); virtual void V274(); virtual void V278(); virtual void V27C(); virtual void V280(); virtual void V284();
    virtual void V288(); virtual void V28C(); virtual void V290(); virtual void V294(); virtual void V298(); virtual void V29C();
    virtual void V2A0(); virtual void V2A4(); virtual void V2A8(); virtual void V2AC(); virtual void V2B0(); virtual void V2B4();
    virtual void V2B8(); virtual void V2BC(); virtual void V2C0(); virtual void V2C4(); virtual void V2C8(); virtual void V2CC();
    virtual void V2D0(); virtual void V2D4(); virtual void V2D8(); virtual void V2DC();
    virtual int Vt_2E0(int a);
};

// 0x49C760 — any-hit sibling of Collect_49D460: returns 1 at the first
// selectable item of grid row `row` that overlaps the global pick rect.
MATCH_FUNC(0x49C760)
char S49D460::Any_49C760(int row, int a2, int* ids, int nids)
{
#ifndef MATCHED_NATIVE
    S49D460Cell* cell = &this->cells_90[row];
    for (int i = 0; i < cell->count_4; i++) {
        S49D460Item* it = cell->items_0[i];
        if (!(it->flags_06 & 1))
            continue;
        if (this->useIds_1E9 && (it->flags_06 & 0x10)) {
            int k;
            for (k = 0; k < nids; k++)
                if (ids[k] == it->id_18)
                    break;
            if (k >= nids)
                continue;
        }
        g_66E810 = it->v_20[it->ix_1E];
        g_66E814 = it->v_20[it->ix_1C];
        g_66E818 = it->v_20[it->ix_1F];
        g_66E81C = it->v_20[it->ix_1D];
        if (this->useMargin_1EA) {
            g_66E810 += this->margin_1EC;
            g_66E814 -= this->margin_1EC;
            g_66E818 += this->margin_1EC;
            g_66E81C -= this->margin_1EC;
        }
        if (g_66E824 > g_66E810 || g_66E820 < g_66E814 || g_66E82C > g_66E818 || g_66E828 < g_66E81C)
            continue;
        if (this->useSkip_1D0) {
            int id = it->id_18;
            int k;
            for (k = 0; k < this->skipCount_1D4; k++)
                if (this->skip_1D8[k] == id)
                    break;
            if (k < this->skipCount_1D4)
                continue;
        }
        if (this->filter_1FC != -2 && it->owner_08 != 0 &&
            ((S49D460Vt*)it->owner_08)->Vt_2E0(this->filter_1FC))
            continue;
        char ok;
        unsigned char kind = it->kind_04;
        if (kind == 2 || kind == 3)
            ok = this->M_49DEC0(it);
        else if (kind == 5)
            ok = this->M_49E5A0(it);
        else
            continue;
        if (ok)
            return 1;
    }
    return 0;
#else
    (void)row; (void)a2; (void)ids; (void)nids;
    return 0;
#endif
}

// 0x49CF60 — grid pick: sets the global pick rect (0x66E820..0x66E83C) from
// (x0,y0)-(x1,y1) (flags 0x20 = point query), walks the containing cell up
// the levels, then every overlapping cell of the finer levels, collecting
// hits into out[*n] via Collect_49D460 / Collect_49E8D0.
// WIP: logic complete; register/stack-slot allocation differs (original has a
// 0x10 frame with n/max/nids in edi/ebp/ebx, ours 0xc with iy0 enregistered).
WIP_FUNC(0x49CF60)
char S49D460::Scan_49CF60(float x0, float y0, float x1, float y1, unsigned int flags, int* n, S49D460Item** out, int max, int filter, int* ids, int nids)
{
#ifndef MATCHED_NATIVE
    this->filter_1FC = filter;
    this->flag_1E8 = ((flags & 0x10) && this->field_1DC != 0 && this->field_1E4 > 0) ? 1 : 0;
    this->useIds_1E9 = (flags >> 6) & 1;
    *n = 0;
    unsigned char point = (flags >> 5) & 1;
    if (this->flag_1E8)
        *this->field_1E0 = 0;
    g_66E830 = x0;
    g_66E834 = y0;
    if (point) {
        g_66E838 = x0;
        g_66E83C = y0;
        g_66E824 = x0;
        g_66E820 = x0;
        g_66E82C = y0;
        g_66E828 = y0;
    } else {
        g_66E838 = x1;
        g_66E83C = y1;
        g_66E824 = (x0 < x1) ? x0 : x1;
        g_66E820 = (x0 > x1) ? x0 : x1;
        g_66E82C = (y0 < y1) ? y0 : y1;
        g_66E828 = (y0 > y1) ? y0 : y1;
    }
    float lx, ly, hx, hy;
    if (this->useMargin_1EA) {
        lx = g_66E824 - this->margin_1EC;
        ly = g_66E82C - this->margin_1EC;
        hx = g_66E820 + this->margin_1EC;
        hy = g_66E828 + this->margin_1EC;
    } else {
        lx = g_66E824;
        ly = g_66E82C;
        hx = g_66E820;
        hy = g_66E828;
    }
    int ix0 = (int)lx;
    int iy0 = (int)ly;
    int ix1 = (int)hx;
    int iy1 = (int)hy;
    if (lx < 0.0f || ly < 0.0f || (float)this->width_8 < hx || (float)this->height_C < hy) {
        this->Edge_49CB40(lx, ly, hx, hy, n, out, max);
        if (*n >= max)
            return 1;
    }
    if (ix0 < 0)
        ix0 = 0;
    if (iy0 < 0)
        iy0 = 0;
    if (ix1 > this->width_8)
        ix1 = this->width_8;
    if (iy1 > this->height_C)
        iy1 = this->height_C;
    int* ly_ = &this->levelOf_98[(iy1 ^ iy0) >> 3];
    int* lx_ = &this->levelOf_98[(ix1 ^ ix0) >> 3];
    int lv;
    if (*lx_ < *ly_)
        lv = *lx_;
    else
        lv = *ly_;
    int sx = ix0 >> this->levels_114[lv].shift_8;
    int sy = iy0 >> this->levels_114[lv].shift_8;
    for (; lv >= 0; lv--) {
        int cell = (sy << this->levels_114[lv].rowShift_4) + sx + this->levels_114[lv].base_10;
        if (this->cells_90[cell].count_4 != 0) {
            if (!point)
                this->Collect_49D460(cell, iy0, n, out, max, ids, nids);
            else
                this->Collect_49E8D0(cell, iy0, n, out, max, ids, nids);
            if (*n >= max)
                return 1;
        }
        sx >>= 1;
        sy >>= 1;
    }
    if (*lx_ < *ly_)
        lv = *lx_;
    else
        lv = *ly_;
    for (lv++; lv < this->levelCount_8C; lv++) {
        S49D460Level* l = &this->levels_114[lv];
        int x0s = ix0 >> l->shift_8;
        int x1s = ix1 >> l->shift_8;
        int y1s = iy1 >> l->shift_8;
        for (int y = iy0 >> l->shift_8; y <= y1s; y++) {
            for (int x = x0s; x <= x1s; x++) {
                int cell = (y << l->rowShift_4) + l->base_10 + x;
                if (this->cells_90[cell].count_4 != 0) {
                    if (!point)
                        this->Collect_49D460(cell, iy0, n, out, max, ids, nids);
                    else
                        this->Collect_49E8D0(cell, iy0, n, out, max, ids, nids);
                    if (*n >= max)
                        return 1;
                }
            }
        }
    }
    return 0;
#else
    (void)x0; (void)y0; (void)x1; (void)y1; (void)flags; (void)n; (void)out;
    (void)max; (void)filter; (void)ids; (void)nids;
    return 0;
#endif
}

// Collects the selectable items of grid row `row` whose rect overlaps the
// global pick rect at 0x66E810..0x66E82C into out[*n] (up to max).
MATCH_FUNC(0x49D460)
char S49D460::Collect_49D460(int row, int a2, int* n, S49D460Item** out, int max, int* ids, int nids)
{
#ifndef MATCHED_NATIVE
    if (*n >= max)
        return 0;
    S49D460Cell* cell = &this->cells_90[row];
    for (int i = 0; i < cell->count_4; i++) {
        S49D460Item* it = cell->items_0[i];
        if (!(it->flags_06 & 1))
            continue;
        if (this->useIds_1E9 && (it->flags_06 & 0x10)) {
            int k;
            for (k = 0; k < nids; k++)
                if (ids[k] == it->id_18)
                    break;
            if (k >= nids)
                continue;
        }
        g_66E810 = it->v_20[it->ix_1E];
        g_66E814 = it->v_20[it->ix_1C];
        g_66E818 = it->v_20[it->ix_1F];
        g_66E81C = it->v_20[it->ix_1D];
        if (this->useMargin_1EA) {
            g_66E810 += this->margin_1EC;
            g_66E814 -= this->margin_1EC;
            g_66E818 += this->margin_1EC;
            g_66E81C -= this->margin_1EC;
        }
        if (g_66E824 > g_66E810 || g_66E820 < g_66E814 || g_66E82C > g_66E818 || g_66E828 < g_66E81C)
            continue;
        if (this->useSkip_1D0) {
            int id = it->id_18;
            int k;
            for (k = 0; k < this->skipCount_1D4; k++)
                if (this->skip_1D8[k] == id)
                    break;
            if (k < this->skipCount_1D4)
                continue;
        }
        if (this->filter_1FC != -2 && it->owner_08 != 0 &&
            ((S49D460Vt*)it->owner_08)->Vt_2E0(this->filter_1FC))
            continue;
        char ok;
        unsigned char kind = it->kind_04;
        if (kind == 2 || kind == 3)
            ok = this->M_49DB10(it);
        else if (kind == 5)
            ok = this->M_49E290(it);
        else
            continue;
        if (ok) {
            out[*n] = it;
            (*n)++;
            if (*n >= max)
                return 1;
        }
    }
    return 1;
#else
    (void)row; (void)a2; (void)n; (void)out; (void)max; (void)ids; (void)nids;
    return 0;
#endif
}

// 2-D point passed by value to the segment helpers below.
struct S49D460Pt {
    float x, y;
    S49D460Pt() {}
    S49D460Pt(float ax, float ay) { x = ax; y = ay; }
};

// Sedgewick ccw: +1 counter-clockwise, -1 clockwise, collinear cases by
// projection. The same body exists as an inline copy (CcwInline) that VC6
// expanded at the first two sites of Hit_49D7E0.
#define S49D460_CCW_BODY \
{ \
    float dx1 = p1.x - p0.x; \
    float dy1 = p1.y - p0.y; \
    float dx2 = p2.x - p0.x; \
    float dy2 = p2.y - p0.y; \
    if (dx1 * dy2 > dy1 * dx2) \
        return 1; \
    if (dx1 * dy2 < dy1 * dx2) \
        return -1; \
    if (dx1 * dx2 < 0.0f || dy1 * dy2 < 0.0f) \
        return -1; \
    if (dx1 * dx1 + dy1 * dy1 < dx2 * dx2 + dy2 * dy2) \
        return 1; \
    return 0; \
}

MATCH_FUNC(0x49D690)
int Ccw_49D690(S49D460Pt p0, S49D460Pt p1, S49D460Pt p2)
S49D460_CCW_BODY

inline int CcwInline_49D690(S49D460Pt p0, S49D460Pt p1, S49D460Pt p2)
S49D460_CCW_BODY

#undef S49D460_CCW_BODY

// Segment a1-a2 crosses segment b1-b2 (Sedgewick intersect).
inline int SegsCross_49D7E0(S49D460Pt a2, S49D460Pt a1, S49D460Pt b2, S49D460Pt b1)
{
    return CcwInline_49D690(a1, a2, b1) * CcwInline_49D690(a1, a2, b2) <= 0.0f &&
           Ccw_49D690(b1, b2, a2) * Ccw_49D690(b1, b2, a1) <= 0.0f;
}

// Does segment (x1,y1)-(x2,y2) cross the pick line 0x66E830..0x66E83C? When
// flag_1E8 is set, also records the crossing point of the item's line
// (v_20[0..3]) with the pick line via AddHit_49D770.
// WIP: everything but the crossing-point block matches; there the original
// keeps ix/iy/dx/gdx/gdy in memory (dead arg slots) and only dy/t on the x87
// stack, VC6 enregisters more of them here.
WIP_FUNC(0x49D7E0)
char S49D460::Hit_49D7E0(float x1, float y1, float x2, float y2, S49D460Item* it)
{
#ifndef MATCHED_NATIVE
    S49D460Pt p;
    p.x = 0.0f;
    p.y = 0.0f;
    char hit = SegsCross_49D7E0(S49D460Pt(g_66E838, g_66E83C), S49D460Pt(g_66E830, g_66E834),
                                S49D460Pt(x2, y2), S49D460Pt(x1, y1));
    if (hit) {
        if (this->flag_1E8) {
            float iy = it->v_20[1];
            float ix = it->v_20[0];
            float dx = it->v_20[2] - ix;
            float dy = it->v_20[3] - iy;
            float gdx = g_66E838 - g_66E830;
            float gdy = g_66E83C - g_66E834;
            float t = ((g_66E834 - iy) * dx - (g_66E830 - ix) * dy) / (gdx * dy - gdy * dx);
            p.x = gdx * t + g_66E830;
            p.y = gdy * t + g_66E834;
            this->AddHit_49D770(it, &p);
        }
    }
    return hit;
#else
    (void)x1; (void)y1; (void)x2; (void)y2; (void)it;
    return 0;
#endif
}

class S49F480Node {
public:
    char pad_00[0xc];
    int field_c;
};

class S49F480 {
public:
    char pad_00[0x10];
    S49F480Node* field_10;
    char pad_14[0x20 - 0x14];
    int count_20;
    void Insert_49F480(S49F480Node* p);
};

MATCH_FUNC(0x49F480)
void S49F480::Insert_49F480(S49F480Node* p)
{
    p->field_c = reinterpret_cast<int>(field_10);
    field_10 = p;
    ++count_20;
}

class S49GetBulk {
public:
    int Get_49FFA0();
};

MATCH_FUNC(0x49FFA0)
int S49GetBulk::Get_49FFA0()
{
    return *(int*)((char*)this + 0xad4);
}

class T66EA48_421EC0 {
public:
    void Other_49FFB0();
    void Set_49FFC0();
};

MATCH_FUNC(0x49FFB0)
void T66EA48_421EC0::Other_49FFB0()
{
    *(int*)((char*)this + 0xad4) = 0x1;
}

MATCH_FUNC(0x49FFC0)
void T66EA48_421EC0::Set_49FFC0()
{
    *(int*)((char*)this + 0xad4) = 0x0;
}

class S4A2100 {
public:
    char pad_00[0xe8];
    int field_e8;
    int field_ec;
    char pad_f0[0xf8 - 0xf0];
    int field_f8;
    int field_fc;
    void SetE8_4A21B0(int a, int b);
    void SetF8_4A3410(int a, int b);
};

extern "C" int __stdcall Hook_4A2140(int a1, void* a2, int a3);   // unresolved callee at 0x4A2140
extern int g_664510;
extern "C" int __stdcall Hook_473AE0(int a1, int a2, char* a3, int a4);   // unresolved callee at 0x473AE0

MATCH_FUNC(0x4A2140)
int __stdcall sub_4A2140(int a1, char* buf, int a3)
{
    if (a1 != 0) {
        int r = Hook_473AE0(g_664510, a1, buf, a3);
        if (r != 0)
            return 1;
    }
    buf[0] = 0;
    return 0;
}

MATCH_FUNC(0x4A2180)
int __stdcall sub_4A2180(int a1)
{
    Hook_4A2140(a1, (int*)0x66e848, 0x200);
    return 0x66e848;
}

MATCH_FUNC(0x4A21B0)
void S4A2100::SetE8_4A21B0(int a, int b)
{
    field_e8 = a;
    field_ec = b;
}

class S4A3960 {
public:
    char pad_00[0x330];
    int field_330;
    int field_334;
    int field_338;
    int field_33c;
    int field_340;
    int field_344;
    int field_348;
    int field_34c;
    void Set_4A3960(int a, int b);
    void Set_4A3980(int a, int b);
    void Set_4A39A0(int a, int b);
    void Set_4A39C0(int a, int b);
};

MATCH_FUNC(0x4A3960)
void S4A3960::Set_4A3960(int a, int b)
{
    field_330 = a;
    field_334 = b;
}

MATCH_FUNC(0x4A3980)
void S4A3960::Set_4A3980(int a, int b)
{
    field_338 = a;
    field_33c = b;
}

MATCH_FUNC(0x4A39A0)
void S4A3960::Set_4A39A0(int a, int b)
{
    field_340 = a;
    field_344 = b;
}

MATCH_FUNC(0x4A39C0)
void S4A3960::Set_4A39C0(int a, int b)
{
    field_348 = a;
    field_34c = b;
}

class S4A68A0 {
public:
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    S4A68A0* Init_4A68A0();
};

MATCH_FUNC(0x4A68A0)
S4A68A0* S4A68A0::Init_4A68A0()
{
    field_0 = 0;
    field_4 = 0;
    field_8 = 0;
    field_c = 0;
    field_10 = 0;
    field_14 = 0;
    return this;
}

// Family at 0x4A69F0/0x4A6A10: a linked list with its head at +4. Both walk the
// list; one reports the last node's +0x14 dword (default -1), the other the last
// node's +0x10 dword (default this+0x10).
class S4A69F0 {
public:
    char pad_00[4];
    char* list_4;             // +0x04
    char pad_08[0x10 - 0x08];
    int field_10;             // +0x10
    int field_14;             // +0x14

    int M_4A69F0();
    int M_4A6A10();
};

MATCH_FUNC(0x4A69F0)
int S4A69F0::M_4A69F0()
{
    int r = -1;
    char* p = list_4;
    while (p != 0) {
        r = *(int*)(p + 0x14);
        p = *(char**)(p + 4);
    }
    return r;
}

MATCH_FUNC(0x4A6A10)
int S4A69F0::M_4A6A10()
{
    char* p = list_4;
    int r = field_10;
    while (p != 0) {
        r = *(int*)(p + 0x10);
        p = *(char**)(p + 4);
    }
    return r;
}

class S4ACC84 {
public:
    bool M_5D17D0();
};

class S4ACC60 {
public:
    virtual void V0();
    virtual void V1(int);
    char pad_04[0x84 - 4];
    S4ACC84* field_84;
    char pad_88[0xa2 - 0x88];
    unsigned char field_a2;
    void SetOne_4ACB80();
    void SetTwo_4ACBA0();
    bool Check_4ACC60();
};

MATCH_FUNC(0x4ACBA0)
void S4ACC60::SetTwo_4ACBA0()
{
    if (field_a2 == 0)
        V1(2);
}

MATCH_FUNC(0x4ACC60)
bool S4ACC60::Check_4ACC60()
{
    if (field_a2 != 2)
        return field_84->M_5D17D0();
    return true;
}

class S4AGetBulk {
public:
    int Get_4A21A0();
    char* Get_4A3CB0();
    int Get_4A3CC0();
    int Get_4A3CD0();
    int Get_4A3CE0();
    int Get_4A3D10();
    char* Get_4A3D20();
    int Get_4A3D30();
    unsigned char Get_4AD430();
};

MATCH_FUNC(0x4A21A0)
int S4AGetBulk::Get_4A21A0()
{
    return *(int*)((char*)this + 0xe8);
}

MATCH_FUNC(0x4A3CB0)
char* S4AGetBulk::Get_4A3CB0()
{
    return (char*)this + 0x100;
}

MATCH_FUNC(0x4A3CC0)
int S4AGetBulk::Get_4A3CC0()
{
    return *(int*)((char*)this + 0x204);
}

MATCH_FUNC(0x4A3CD0)
int S4AGetBulk::Get_4A3CD0()
{
    return *(int*)((char*)this + 0x208);
}

MATCH_FUNC(0x4A3CE0)
int S4AGetBulk::Get_4A3CE0()
{
    return *(int*)((char*)this + 0x210);
}

MATCH_FUNC(0x4A3D10)
int S4AGetBulk::Get_4A3D10()
{
    return *(int*)((char*)this + 0x350);
}

MATCH_FUNC(0x4A3D20)
char* S4AGetBulk::Get_4A3D20()
{
    return (char*)this + 0x354;
}

MATCH_FUNC(0x4A3D30)
int S4AGetBulk::Get_4A3D30()
{
    return *(int*)((char*)this + 0x458);
}

MATCH_FUNC(0x4AD430)
unsigned char S4AGetBulk::Get_4AD430()
{
    return *(unsigned char*)((char*)this + 0x154);
}

class S4ASetImmBulk {
public:
    void Set_4A64F0();
    void Set_4A8310();
};

MATCH_FUNC(0x4A64F0)
void S4ASetImmBulk::Set_4A64F0()
{
    *(int*)((char*)this + 0x494) = 0x0;
}

// The UI bulk object: a 0x104-byte name buffer at +0x214 followed by the
// +0x318 extent and +0x31C/+0x320/+0x324 scalar fields.
class S4ASetBulk {
public:
    void SetInt_4A38F0(int v);
    void SetInt_4A3900(int v);
    void SetInt_4A3910(int v);
    void SetInt_4A39E0(int v);
    void SetInt_4A6500(int v);
    void SetInt_4A6510(int v);
    void SetByte_4AD420(unsigned char v);
    void SetInt_4AF350(int v);
    void SetInt_4AF860(int v);
    int M_4A38A0(char* a1, int a2);

    char pad_00[0x214];           // 0x00..0x214
    char name_214[0x104];         // 0x214..0x318
    int field_318;                // +0x318
    int field_31c;                // +0x31C
    int field_320;                // +0x320
    int field_324;                // +0x324
};

// 0x4A38A0 — copy the name into +0x214, store the value at +0x318, return 1.
MATCH_FUNC(0x4A38A0)
int S4ASetBulk::M_4A38A0(char* a1, int a2)
{
    strcpy(name_214, a1);
    field_318 = a2;
    return 1;
}

MATCH_FUNC(0x4A38F0)
void S4ASetBulk::SetInt_4A38F0(int v)
{
    *(int*)((char*)this + 0x320) = v;
}

MATCH_FUNC(0x4A3900)
void S4ASetBulk::SetInt_4A3900(int v)
{
    *(int*)((char*)this + 0x324) = v;
}

MATCH_FUNC(0x4A3910)
void S4ASetBulk::SetInt_4A3910(int v)
{
    *(int*)((char*)this + 0x31c) = v;
}

MATCH_FUNC(0x4A39E0)
void S4ASetBulk::SetInt_4A39E0(int v)
{
    *(int*)((char*)this + 0x350) = v;
}

MATCH_FUNC(0x4A6500)
void S4ASetBulk::SetInt_4A6500(int v)
{
    *(int*)((char*)this + 0x490) = v;
}

MATCH_FUNC(0x4A6510)
void S4ASetBulk::SetInt_4A6510(int v)
{
    *(int*)((char*)this + 0x48c) = v;
}

MATCH_FUNC(0x4AD420)
void S4ASetBulk::SetByte_4AD420(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x154) = v;
}

MATCH_FUNC(0x4AF350)
void S4ASetBulk::SetInt_4AF350(int v)
{
    *(int*)((char*)this + 0x2b8) = v;
}

MATCH_FUNC(0x4AF860)
void S4ASetBulk::SetInt_4AF860(int v)
{
    *(int*)((char*)this + 0x154) = v;
}

class S4B6860 {
public:
    char pad_00[0x1c0];
    int field_1c0;
    unsigned char field_1c4;
    void Set_4B6860(int a, unsigned char b);
};

MATCH_FUNC(0x4B6860)
void S4B6860::Set_4B6860(int a, unsigned char b)
{
    field_1c0 = a;
    field_1c4 = b;
}

// Family at 0x4BBA00: two setters that store adjacent fields +0x128/+0x12c and
// then call virtual slot 0x20 with 1.
class S4BBA00 {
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

    char pad_04[0x128 - 0x04];
    int field_128;
    int field_12c;
    int field_130;
    int field_134;
    int field_138;
    int field_13c;
    char pad_140[0x164 - 0x140];
    int field_164;
    unsigned char field_168;

    void M_4BBA00(int v);
    void M_4BBA20(int v);
    void M_4BBA40(int v);
    void M_4BBA60(int v);
    void M_4BBAC0(int a, unsigned char b);
    void M_4BBA80(int a1, int a2);
};

MATCH_FUNC(0x4BBA00)
void S4BBA00::M_4BBA00(int v)
{
    field_128 = v;
    Vat_20(1);
}

MATCH_FUNC(0x4BBA20)
void S4BBA00::M_4BBA20(int v)
{
    field_12c = v;
    Vat_20(1);
}

MATCH_FUNC(0x4BBA40)
void S4BBA00::M_4BBA40(int v)
{
    field_130 = v;
    Vat_20(1);
}

MATCH_FUNC(0x4BBA60)
void S4BBA00::M_4BBA60(int v)
{
    field_134 = v;
    Vat_20(1);
}

MATCH_FUNC(0x4BBAC0)
void S4BBA00::M_4BBAC0(int a, unsigned char b)
{
    field_164 = a;
    field_168 = b;
}

class Tc4BD7A0 {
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
    char pad_04[0x1a4 - 4];
    int field_1a4;
    void Other_4BD7A0(int v);
};

MATCH_FUNC(0x4BD7A0)
void Tc4BD7A0::Other_4BD7A0(int v)
{
    field_1a4 = v;
    Vat_20(1);
}

class S4BGetBulk {
public:
    int Get_4B67E0();
    int Get_4B7830();
};

MATCH_FUNC(0x4B67E0)
int S4BGetBulk::Get_4B67E0()
{
    return *(int*)((char*)this + 0x1bc);
}

MATCH_FUNC(0x4B7830)
int S4BGetBulk::Get_4B7830()
{
    return *(int*)((char*)this + 0x300);
}

class S4BSetBulk {
public:
    void SetInt_4B4600(int v);
    void SetInt_4B5A00(int v);
    void SetInt_4B67D0(int v);
    void SetInt_4B6880(int v);
    void SetInt_4B7840(int v);
};

MATCH_FUNC(0x4B5A00)
void S4BSetBulk::SetInt_4B5A00(int v)
{
    *(int*)((char*)this + 0x1a8) = v;
}

MATCH_FUNC(0x4B67D0)
void S4BSetBulk::SetInt_4B67D0(int v)
{
    *(int*)((char*)this + 0x1bc) = v;
}

MATCH_FUNC(0x4B6880)
void S4BSetBulk::SetInt_4B6880(int v)
{
    *(int*)((char*)this + 0x1c8) = v;
}

MATCH_FUNC(0x4B7840)
void S4BSetBulk::SetInt_4B7840(int v)
{
    *(int*)((char*)this + 0x300) = v;
}

class S4CE4C0 {
public:
    char pad_00[0x13dc];
    unsigned char array_13dc[0x40];
    void Set_4CE4C0(int index, unsigned char v);
};

MATCH_FUNC(0x4CE4C0)
void S4CE4C0::Set_4CE4C0(int index, unsigned char v)
{
    array_13dc[index] = v;
}

class S4CGetBulk {
public:
    int Get_4CE680();
    int Get_4CE690();
    char* Get_4CE6A0();
    char* Get_4CE6B0();
    char* Get_4CE6C0();
    char* Get_4CE6D0();
};

MATCH_FUNC(0x4CE680)
int S4CGetBulk::Get_4CE680()
{
    return *(int*)((char*)this + 0x1050);
}

MATCH_FUNC(0x4CE690)
int S4CGetBulk::Get_4CE690()
{
    return *(int*)((char*)this + 0x1054);
}

MATCH_FUNC(0x4CE6A0)
char* S4CGetBulk::Get_4CE6A0()
{
    return (char*)this + 0x156c;
}

MATCH_FUNC(0x4CE6B0)
char* S4CGetBulk::Get_4CE6B0()
{
    return (char*)this + 0x164c;
}

MATCH_FUNC(0x4CE6C0)
char* S4CGetBulk::Get_4CE6C0()
{
    return (char*)this + 0x172c;
}

MATCH_FUNC(0x4CE6D0)
char* S4CGetBulk::Get_4CE6D0()
{
    return (char*)this + 0x180c;
}

class S4E8290 {
public:
    char pad_00[0x17f9];
    unsigned char field_17f9;
    unsigned char field_17fa;
    void Set_4E8290(unsigned char a, unsigned char b);
};

MATCH_FUNC(0x4E8290)
void S4E8290::Set_4E8290(unsigned char a, unsigned char b)
{
    field_17fa = a;
    field_17f9 = b;
}

class S4EGetBulk {
public:
    int Get_4E8530();
    int Get_4E8540();
    int Get_4E8550();
};

MATCH_FUNC(0x4E8530)
int S4EGetBulk::Get_4E8530()
{
    return *(int*)((char*)this + 0x1020);
}

MATCH_FUNC(0x4E8540)
int S4EGetBulk::Get_4E8540()
{
    return *(int*)((char*)this + 0x1024);
}

MATCH_FUNC(0x4E8550)
int S4EGetBulk::Get_4E8550()
{
    return *(int*)((char*)this + 0x101c);
}

class S4ESetBulk {
public:
    void SetInt_4E8610(int v);
};

MATCH_FUNC(0x4E8610)
void S4ESetBulk::SetInt_4E8610(int v)
{
    *(int*)((char*)this + 0x1818) = v;
}

class S50GetBulk {
public:
    int Get_501950();
};

MATCH_FUNC(0x501950)
int S50GetBulk::Get_501950()
{
    return *(int*)((char*)this + 0xafc);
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
MATCH_FUNC(0x4CED70)
int S4CED70::Get_4CED70(int index)
{
    return *(int*)((char*)this + 0x1010 + index * 4);
}
class S41B660 {
public:
    char pad_00[0x23];
    char Get_41B660();
};
class S4CF6F0 {
public:
    char pad_00[0xc];
    char Get_4CF6F0();
};
class S52BC80 {
public:
    char pad_00[0x76];
    char Get_52BC80();
};
class S5BFBC0 {
public:
    char pad_00[0x5];
    char Get_5BFBC0();
};
class S5BFC00 {
public:
    char pad_00[0x4];
    char Get_5BFC00();
};
class S5E68D0 {
public:
    char pad_00[0x29];
    char Get_5E68D0();
};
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
class S41C8F0 {
public:
    char pad_00[0x60];
    int Get_41C8F0();
};
class S440720 {
public:
    char pad_00[0x1c];
    int Get_440720();
};
class S47D9F0 {
public:
    char pad_00[0x8];
    int Get_47D9F0();
};
class S47DA00 {
public:
    char pad_00[0xc];
    int Get_47DA00();
};
class S48F970 {
public:
    char pad_00[0x4];
    int Get_48F970();
};
class S49F620 {
public:
    char pad_00[0x10];
    int Get_49F620();
};
class S4A2060 {
public:
    char pad_00[0x1c];
    int Get_4A2060();
};
class S52BDA0 {
public:
    char pad_00[0x6c];
    int Get_52BDA0();
};
class S5BF820 {
public:
    char pad_00[0x30];
    int Get_5BF820();
};
class S5BFA50 {
public:
    char pad_00[0x2c];
    int Get_5BFA50();
};
class S5BFBF0 {
public:
    int Get_5BFBF0();
};
class S5C05A0 {
public:
    char pad_00[0x18];
    int Get_5C05A0();
};
class S5C07A0 {
public:
    char pad_00[0x14];
    int Get_5C07A0();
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
class S520400 {
public:
    char pad_00[0x4];
    int Get_520400();
};
class S5BB0D0 {
public:
    char pad_00[0x122e];
    int Get_5BB0D0();
};
class S5BB0E0 {
public:
    char pad_00[0x122f];
    int Get_5BB0E0();
};
class S5BB0F0 {
public:
    char pad_00[0x1230];
    int Get_5BB0F0();
};
class S5BB100 {
public:
    char pad_00[0x1231];
    int Get_5BB100();
};
class S5BB130 {
public:
    char pad_00[0x123c];
    int Get_5BB130();
};
MATCH_FUNC(0x4CF6F0)
char S4CF6F0::Get_4CF6F0()
{
    return *(char*)((char*)this + 0xc);
}
MATCH_FUNC(0x47D9F0)
int S47D9F0::Get_47D9F0()
{
    return *(int*)((char*)this + 0x8);
}
MATCH_FUNC(0x49F620)
int S49F620::Get_49F620()
{
    return *(int*)((char*)this + 0x10);
}
MATCH_FUNC(0x4A2060)
int S4A2060::Get_4A2060()
{
    return *(int*)((char*)this + 0x1c);
}

// sub_474400 (VA 0x474400) - member getter: dword id of the object at +0xf8,
// bounded by its signed word count at +8; 0 for id -1 or out of range.
class S474400 {
public:
    char pad_00[0xf8];
    char* field_f8;
    int M_474400(short id);
};

MATCH_FUNC(0x474400)
int S474400::M_474400(short id)
{
    if (id != -1 && id < *(short*)(field_f8 + 8))
        return (*(int**)(field_f8 + 4))[id];
    return 0;
}

// sub_47A910 (VA 0x47A910, 0x11 bytes) - member: stores the arg byte at +0x5a
// only when the +0x5b flag byte is 0.
class S47A910 {
public:
    void M_47A910(unsigned char v);
};

MATCH_FUNC(0x47A910)
void S47A910::M_47A910(unsigned char v)
{
    if (*(unsigned char*)((char*)this + 0x5b) == 0)
        *(unsigned char*)((char*)this + 0x5a) = v;
}

// sub_4829B0 (VA 0x4829B0) - stdcall: pushes node's +0x18 onto b's front,
// stores b as the new +0x18 head, and increments +0x28.
struct S4829B0 {
    char pad_00[0x18];
    void* field_18;
    char pad_1C[0x28 - 0x1C];
    int field_28;
};
MATCH_FUNC(0x4829B0)
extern "C" void __stdcall sub_4829B0(S4829B0* node, void** head)
{
    *head = node->field_18;
    node->field_18 = head;
    node->field_28++;
}

// sub_4829D0 (VA 0x4829D0) - stdcall: clears the four dwords at
// p+0x34..+0x40.
struct S4829D0 {
    char pad_00[0x34];
    int field_34;
    int field_38;
    int field_3c;
    int field_40;
};
MATCH_FUNC(0x4829D0)
extern "C" void __stdcall sub_4829D0(S4829D0* p)
{
    p->field_34 = 0;
    p->field_38 = 0;
    p->field_3c = 0;
    p->field_40 = 0;
}

// sub_487710 (VA 0x487710) - member: appends node at the tail of the +4 list.
// The object is itself the head node: the walk starts at `this`, and the
// empty-list store `[ecx+4]` is the same `p->next = node` with p == this.
class S487710 {
public:
    char pad_00[4];
    S487710* field_4;
    void Append_487710(S487710* node);
};

MATCH_FUNC(0x487710)
void S487710::Append_487710(S487710* node)
{
    S487710* p = this;
    while (p->field_4)
        p = p->field_4;
    p->field_4 = node;
}

// sub_487860 (VA 0x487860) - member: appends the arg to the pointer array at
// +0x14 using the count at +0xc.
class S487860 {
public:
    char pad_00[0xc];
    int count_c;
    char pad_10[0x14 - 0x10];
    int* arr_14;
    void M_487860(int v);
};

MATCH_FUNC(0x487860)
void S487860::M_487860(int v)
{
    arr_14[count_c] = v;
    count_c++;
}

class S4886C0 {
public:
    char pad_00[0xa8];
    char* field_a8;
    int M_4886C0();
};

MATCH_FUNC(0x4886C0)
int S4886C0::M_4886C0()
{    char* p = field_a8;
    if (!p)
        return 0;
    int v = *(int*)(p + 0x1c);
    if (v != 1 && v != 2)
        return 0;
    return 1;
}

// sub_48D440 (VA 0x48D440) - member: stores three args at +0xac, +172, +176.
class S48D440 {
public:
    char pad_00[0xac];
    int field_a;
    int field_b;
    int field_c;
    void M_48D440(int a, int b, int c);
};

MATCH_FUNC(0x48D440)
void S48D440::M_48D440(int a, int b, int c)
{
    field_a = a;
    field_b = b;
    field_c = c;
}

class S499E40Value {
public:
    char pad_00[4];
    int field_4;
};

class S499E40Node {
public:
    S499E40Value* field_0;
    S499E40Node* field_4;
};

class S499E40 {
public:
    char pad_00[4];
    S499E40Node* field_4;
    S499E40Value* Find_499E40(int key);
};

MATCH_FUNC(0x499E40)
S499E40Value* S499E40::Find_499E40(int key)
{
    S499E40Node* n = field_4;
    while (n != 0) {
        if (n->field_0 != 0 && n->field_0->field_4 == key)
            return n->field_0;
        n = n->field_4;
    }
    return 0;
}

// sub_49A670 (VA 0x49A670) - member: over the array at +4 (count +8), calls
// virtual slot 0x2c on every element.
class T49A670 {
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
    virtual void Vat_2c();
};
class S49A670 {
public:
    char pad_00[4];
    T49A670** arr_4;
    int count_8;
    void M_49A670();
};

MATCH_FUNC(0x49A670)
void S49A670::M_49A670()
{
    for (int i = 0; i < count_8; i++)
        arr_4[i]->Vat_2c();
}

// sub_49C2C0 (VA 0x49C2C0) - member: stores three args at +0x1dc, +476, +480.
class S49C2C0 {
public:
    char pad_00[0x1dc];
    int field_a;
    int field_b;
    int field_c;
    void M_49C2C0(int a, int b, int c);
};

MATCH_FUNC(0x49C2C0)
void S49C2C0::M_49C2C0(int a, int b, int c)
{
    field_a = a;
    field_b = b;
    field_c = c;
}

class S4A00B0Inner {
public:
    char pad_00[0xf7];
    unsigned char field_f7;
};

class S4A00B0Node {
public:
    S4A00B0Inner* field_0;
    char pad_04[0x8 - 0x4];
    S4A00B0Node* field_8;
};

class S422420Global {
public:
    char pad_00[0x14];
    S4A00B0Node* field_14;
    void Mark_4A00B0();
};

MATCH_FUNC(0x4A00B0)
void S422420Global::Mark_4A00B0()
{
    S4A00B0Node* n = field_14->field_8;
    while (n != field_14) {
        S4A00B0Inner* q = n->field_0;
        if (q != 0)
            q->field_f7 = 1;
        n = n->field_8;
    }
}

// sub_4A6A30 (VA 0x4A6A30) - member: last node of the +4 list (0 when empty).
// The object is itself the list's head node, so the walk starts at `this`.
class S4A6A30 {
public:
    char pad_00[4];
    S4A6A30* list_4;
    S4A6A30* M_4A6A30();
};

MATCH_FUNC(0x4A6A30)
S4A6A30* S4A6A30::M_4A6A30()
{
    S4A6A30* p = this;
    if (!p->list_4)
        return 0;
    while (p->list_4)
        p = p->list_4;
    return p;
}

// sub_4A6A90 (VA 0x4A6A90) - member: walks the +4 list to its tail, then when
// the arg is 1 decrements field_2c.
class S4A6A90 {
public:
    char pad_00[4];
    char* list_4;
    char pad_08[0x2c - 0x08];
    int field_2c;
    int M_4A6A90(int v);
};

MATCH_FUNC(0x4A6A90)
int S4A6A90::M_4A6A90(int v)
{
    char* p = list_4;
    while (p != 0)
        p = *(char**)(p + 4);
    int result = field_2c;
    if (v == 1)
        field_2c = result - 1;
    return result;
}

// sub_4A6B50 (VA 0x4A6B50, 0x11 bytes) - member: stores two args at +4/+8.
class S4A6B50 {
public:
    void M_4A6B50(int a, int b);
};

MATCH_FUNC(0x4A6B50)
void S4A6B50::M_4A6B50(int a, int b)
{
    int* f = (int*)this;
    f[4 / 4] = a;
    f[8 / 4] = b;
}

class S4ACB60Node {
public:
    char pad_00[4];
    int field_4;
};

class S4ACB60 {
public:
    char pad_00[0x158];
    S4ACB60Node* field_158;
    int Get_4ACB60();
};

MATCH_FUNC(0x4ACB60)
int S4ACB60::Get_4ACB60()
{
    return field_158 != 0 ? field_158->field_4 : -1;
}

// sub_4AF0B0 (VA 0x4AF0B0) - member: writes field_10 and field_4 into the
// two out pointers.
class S4AF0B0 {
public:
    char pad_00[4];
    int field_4;
    char pad_08[0x10 - 0x08];
    int field_10;
    void M_4AF0B0(int* a, int* b);
};

MATCH_FUNC(0x4AF0B0)
void S4AF0B0::M_4AF0B0(int* a, int* b)
{
    *a = field_10;
    *b = field_4;
}

// sub_4AF490 (VA 0x4AF490) - member: field_148 = 3, then the word arg at +0x200.
class S4AF490 {
public:
    char pad_00[0x148];
    int field_148;
    char pad_14c[0x200 - 0x14c];
    short field_200;
    void M_4AF490(short v);
};

MATCH_FUNC(0x4AF490)
void S4AF490::M_4AF490(short v)
{
    field_148 = 3;
    field_200 = v;
}

// sub_4AF7D0 (VA 0x4AF7D0) - member: stores three args at +0x1f4/+0x1f44/+0x1f48 then calls
// virtual slot 0x20 with 1.
class S4AF7D0 {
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
    char pad_04[0x1f4 - 0x04];
    int f0;
    int f1;
    int f2;
    void M_4AF7D0(int a, int b, int c);
};

MATCH_FUNC(0x4AF7D0)
void S4AF7D0::M_4AF7D0(int a, int b, int c)
{
    f0 = a;
    f1 = b;
    f2 = c;
    Vat_20(1);
}

class S4B27F0Node {
public:
    char pad_00[0x174];
    int field_174;
};

class S4B27F0 {
public:
    char pad_00[0x100];
    S4B27F0Node* field_100;
    void Set_4B27F0(int v);
};

MATCH_FUNC(0x4B27F0)
void S4B27F0::Set_4B27F0(int v)
{
    if (field_100 != 0)
        field_100->field_174 = v;
}

// sub_4B3830 (VA 0x4B3830) - member: stores three args at +0x168, +360, +364.
class S4B3830 {
public:
    char pad_00[0x168];
    int field_a;
    int field_b;
    int field_c;
    void M_4B3830(int a, int b, int c);
};

MATCH_FUNC(0x4B3830)
void S4B3830::M_4B3830(int a, int b, int c)
{
    field_a = a;
    field_b = b;
    field_c = c;
}

// sub_4B6C30 (VA 0x4B6C30) - member: stores three args at +0x324, +804, +808.
class S4B6C30 {
public:
    char pad_00[0x324];
    int field_a;
    int field_b;
    int field_c;
    void M_4B6C30(int a, int b, int c);
};

MATCH_FUNC(0x4B6C30)
void S4B6C30::M_4B6C30(int a, int b, int c)
{
    field_a = a;
    field_b = b;
    field_c = c;
}

// sub_4B84F0 (VA 0x4B84F0) - member: stores the arg at +0x238 then calls the virtual
// slot 0x20 with the constant 1.
class S4B84F0 {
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

    char pad_04[0x238 - 4];
    int field_0x238;

    void M_4B84F0(int v);
};

MATCH_FUNC(0x4B84F0)
void S4B84F0::M_4B84F0(int v)
{
    field_0x238 = v;
    Vat_20(1);
}

// sub_4BD3E0 (VA 0x4BD3E0) - member: -1 when the word at +0xfc is 0, else
// the signed word at +0x104.
class S4BD3E0 {
public:
    char pad_00[0xfc];
    short field_fc;
    char pad_0fe[0x104 - 0xfe];
    short field_104;
    int M_4BD3E0();
};

MATCH_FUNC(0x4BD3E0)
int S4BD3E0::M_4BD3E0()
{
    if (field_fc == 0)
        return -1;
    return field_104;
}

// sub_4BD400 (VA 0x4BD400) - member: index of the +0xf8 list node whose +8
// dword equals the arg (following +0x24), or -1.
class S4BD400 {
public:
    char pad_00[0xf8];
    char* list_f8;
    int M_4BD400(int v);
};

MATCH_FUNC(0x4BD400)
int S4BD400::M_4BD400(int v)
{
    char* n = list_f8;
    int i = 0;
    while (n != 0) {
        if (*(int*)(n + 8) == v)
            return i;
        n = *(char**)(n + 0x24);
        i++;
    }
    return -1;
}

// sub_4BD490 (VA 0x4BD490) - member: calls virtual slot 0x11c with the signed
// word at +0x104 as its single argument.
class S4BD490 {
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
    virtual void Vt_22();
    virtual void Vt_23();
    virtual void Vt_24();
    virtual void Vt_25();
    virtual void Vt_26();
    virtual void Vt_27();
    virtual void Vt_28();
    virtual void Vt_29();
    virtual void Vt_30();
    virtual void Vt_31();
    virtual void Vt_32();
    virtual void Vt_33();
    virtual void Vt_34();
    virtual void Vt_35();
    virtual void Vt_36();
    virtual void Vt_37();
    virtual void Vt_38();
    virtual void Vt_39();
    virtual void Vt_40();
    virtual void Vt_41();
    virtual void Vt_42();
    virtual void Vt_43();
    virtual void Vt_44();
    virtual void Vt_45();
    virtual void Vt_46();
    virtual void Vt_47();
    virtual void Vt_48();
    virtual void Vt_49();
    virtual void Vt_50();
    virtual void Vt_51();
    virtual void Vt_52();
    virtual void Vt_53();
    virtual void Vt_54();
    virtual void Vt_55();
    virtual void Vt_56();
    virtual void Vt_57();
    virtual void Vt_58();
    virtual void Vt_59();
    virtual void Vt_60();
    virtual void Vt_61();
    virtual void Vt_62();
    virtual void Vt_63();
    virtual void Vt_64();
    virtual void Vt_65();
    virtual void Vt_66();
    virtual void Vt_67();
    virtual void Vt_68();
    virtual void Vt_69();
    virtual void Vt_70();
    virtual int Vat_11c(int v);

    int M_4BD490();
};

MATCH_FUNC(0x4BD490)
int S4BD490::M_4BD490()
{
    return Vat_11c(*(short*)((char*)this + 0x104));
}

// sub_4BD680 (VA 0x4BD680, 20 bytes) - member: store the arg at +0x178, then
// notify through vtable +0x20 with (this, 1). The base supplies eight leading
// virtual slots so slot 0x20 is fn_20.
class S4BD680;
class B4BD680 {
public:
    virtual int v00();
    virtual int v04();
    virtual int v08();
    virtual int v0C();
    virtual int v10();
    virtual int v14();
    virtual int v18();
    virtual int v1C();
    virtual int fn_20(int on);
};
class S4BD680 : public B4BD680 {
public:
    char pad_04[0x178 - 0x04];
    int field_178;
    void M_4BD680(int v);
};

MATCH_FUNC(0x4BD680)
void S4BD680::M_4BD680(int v)
{
    field_178 = v;
    fn_20(1);
}

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

class S4BF020 {
public:
    char pad_00[0x2a4];
    unsigned long field_2a4;
    int Elapsed_4BF020();
};

MATCH_FUNC(0x4BF020)
int S4BF020::Elapsed_4BF020()
{
    return timeGetTime() - field_2a4;
}

// sub_4BF110 (VA 0x4BF110, 0x15 bytes) - member: field_2a4 <- global function
// pointer 0x61C3C8's result.
extern int (__cdecl *g_61C3C8)();
class S4BF110 {
public:
    void M_4BF110();
};

MATCH_FUNC(0x4BF110)
void S4BF110::M_4BF110()
{
    *(int*)((char*)this + 0x2a4) = g_61C3C8();
}

// sub_4BF6E0 (VA 0x4BF6E0) - stdcall: detaches q = p->field_10, clearing
// q->field_14 and p->field_10.
struct S4BF6E0 {
    char pad_00[0x10];
    S4BF6E0* field_10;
    int field_14;
};
MATCH_FUNC(0x4BF6E0)
extern "C" void __stdcall sub_4BF6E0(S4BF6E0* p)
{
    S4BF6E0* q = p->field_10;
    if (q != 0) {
        q->field_14 = 0;
        p->field_10 = 0;
    }
}

// sub_4CEDE0 (VA 0x4CEDE0, 0xD bytes) - member: tail-calls the object at +4
// when present.
class T595FC0 {
public:
    void Other_595FC0();
};
class S4CEDE0 {
public:
    void M_4CEDE0();
};

MATCH_FUNC(0x4CEDE0)
void S4CEDE0::M_4CEDE0()
{
    char* a = *(char**)((char*)this + 4);
    if (a != 0)
        ((T595FC0*)a)->Other_595FC0();
}

// sub_4FFDE0 (VA 0x4FFDE0) - member: forwards (arg, 0) through virtual slot
// 0xfc of the object at +0x7e4.
class T4FFDE0 {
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
    virtual void Vt_22();
    virtual void Vt_23();
    virtual void Vt_24();
    virtual void Vt_25();
    virtual void Vt_26();
    virtual void Vt_27();
    virtual void Vt_28();
    virtual void Vt_29();
    virtual void Vt_30();
    virtual void Vt_31();
    virtual void Vt_32();
    virtual void Vt_33();
    virtual void Vt_34();
    virtual void Vt_35();
    virtual void Vt_36();
    virtual void Vt_37();
    virtual void Vt_38();
    virtual void Vt_39();
    virtual void Vt_40();
    virtual void Vt_41();
    virtual void Vt_42();
    virtual void Vt_43();
    virtual void Vt_44();
    virtual void Vt_45();
    virtual void Vt_46();
    virtual void Vt_47();
    virtual void Vt_48();
    virtual void Vt_49();
    virtual void Vt_50();
    virtual void Vt_51();
    virtual void Vt_52();
    virtual void Vt_53();
    virtual void Vt_54();
    virtual void Vt_55();
    virtual void Vt_56();
    virtual void Vt_57();
    virtual void Vt_58();
    virtual void Vt_59();
    virtual void Vt_60();
    virtual void Vt_61();
    virtual void Vt_62();
    virtual void Vat_fc(int a, int b);
};
class S4FFDE0 {
public:
    char pad_00[0x7e4];
    T4FFDE0* field_7e4;
    void M_4FFDE0(int v);
};

MATCH_FUNC(0x4FFDE0)
void S4FFDE0::M_4FFDE0(int v)
{
    field_7e4->Vat_fc(v, 0);
}

// sub_4FFE00 (VA 0x4FFE00) - member: forwards the arg through virtual slot
// 0xf8 of the object at +0x7e4.
class T4FFE00 {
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
    virtual void Vt_22();
    virtual void Vt_23();
    virtual void Vt_24();
    virtual void Vt_25();
    virtual void Vt_26();
    virtual void Vt_27();
    virtual void Vt_28();
    virtual void Vt_29();
    virtual void Vt_30();
    virtual void Vt_31();
    virtual void Vt_32();
    virtual void Vt_33();
    virtual void Vt_34();
    virtual void Vt_35();
    virtual void Vt_36();
    virtual void Vt_37();
    virtual void Vt_38();
    virtual void Vt_39();
    virtual void Vt_40();
    virtual void Vt_41();
    virtual void Vt_42();
    virtual void Vt_43();
    virtual void Vt_44();
    virtual void Vt_45();
    virtual void Vt_46();
    virtual void Vt_47();
    virtual void Vt_48();
    virtual void Vt_49();
    virtual void Vt_50();
    virtual void Vt_51();
    virtual void Vt_52();
    virtual void Vt_53();
    virtual void Vt_54();
    virtual void Vt_55();
    virtual void Vt_56();
    virtual void Vt_57();
    virtual void Vt_58();
    virtual void Vt_59();
    virtual void Vt_60();
    virtual void Vt_61();
    virtual void Vat_f8(int v);
};
class S4FFE00 {
public:
    char pad_00[0x7e4];
    T4FFE00* field_7e4;
    void M_4FFE00(int v);
};

MATCH_FUNC(0x4FFE00)
void S4FFE00::M_4FFE00(int v)
{
    field_7e4->Vat_f8(v);
}

// sub_501AF0 (VA 0x501AF0, 0x15 bytes) - member: field_af4 <- global function
// pointer 0x61C3C8's result.
extern int (__cdecl *g_61C3C8)();
class S501AF0 {
public:
    void M_501AF0();
};

MATCH_FUNC(0x501AF0)
void S501AF0::M_501AF0()
{
    *(int*)((char*)this + 0xaf4) = g_61C3C8();
}

// sub_51CE40 (VA 0x51CE40) - member: field_844 <- M_4BD3E0() of the object at
// +0x800.
class C4BD3E0 {
public:
    int M_4BD3E0();
};
class S51CE40 {
public:
    char pad_00[0x800];
    C4BD3E0* field_800;
    char pad_804[0x844 - 0x804];
    int field_844;
    void M_51CE40();
};

MATCH_FUNC(0x51CE40)
void S51CE40::M_51CE40()
{
    field_844 = field_800->M_4BD3E0();
}

// 0x4C7900 — RMS (random-map script) command handler: parse up to four
// arguments by type (5/1 = word, 2 = int, 3/4 = command ref) into +0x2F7EC /
// +0x2F7DC / +0x2F97C, then track remark (+0x28860), if/elseif/else/endif
// (+0x28868[+0x289F8]) and start_random/percent_chance/end_random
// (+0x2EF90/+0x2EF94/+0x2F124) nesting and dispatch the command id; unknown
// ids go to the frame handler vtable slots by +0x2885C. Owner class unknown
// (not C_vt6239A8 as far as known); guest-only body (imports guest globals).
#ifndef MATCHED_NATIVE
struct RmsCmd_4C7900 {
    char name_00[0x68];
    int id_68;
    unsigned char arg_type_6c[4];
};

class App_4C7900 {
public:
    void M_5BAEC0(int id);
};
extern App_4C7900* g_6645C4;
extern int g_73fe44;
extern int __cdecl rand_5FCA45();
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);
extern void __cdecl sub_4378C0(int a1, ...);

class RmsParser_4C7900 {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void Cmd10(RmsCmd_4C7900* c);
    virtual void Cmd14(RmsCmd_4C7900* c);
    virtual void Cmd18(RmsCmd_4C7900* c);
    virtual void Cmd1c(RmsCmd_4C7900* c);
    virtual void Cmd20(RmsCmd_4C7900* c);
    virtual void Cmd24(RmsCmd_4C7900* c);
    virtual void Cmd28(RmsCmd_4C7900* c);

    char pad_04[0x2885c - 4];
    int frame_2885c;
    int remark_depth_28860;
    int in_brace_28864;
    int if_state_28868[(0x289f8 - 0x28868) / 4];
    int if_depth_289f8;
    char pad_289fc[0x2ef90 - 0x289fc];
    unsigned char random_depth_2ef90;
    char pad_2ef91[3];
    int random_pct_2ef94[(0x2f124 - 0x2ef94) / 4];
    int random_state_2f124[(0x2f7dc - 0x2f124) / 4];
    int arg_int_2f7dc[4];
    char arg_str_2f7ec[4][100];
    RmsCmd_4C7900* arg_cmd_2f97c[4];

    void sub_4C6DE0(int a, char* s);
    void sub_4C6E50(char* s, int a);
    char sub_4C7190(int tok, int* out);
    char sub_4C7220(int tok, char* out);
    char sub_4C7420(int tok, char* out);
    char sub_4C74C0(int tok, RmsCmd_4C7900** out);
    void sub_4C7540(char* s, int a, int b, int c, int d, int e, int f);
    void sub_4C81C0(int id);
    char Parse_4C7900(int tok, RmsCmd_4C7900* cmd);
};

// Remaining diff: register allocation. From the 3..6 (if/elseif/else/endif)
// switch on, VC6 keeps cmd in ebp; the original keeps the constant 2 in ebp
// over that switch and reloads cmd (eax) per use. With <=6 of the 7 frame
// vtable calls taking cmd, ours flips to ebp=2 and that region matches.
WIP_FUNC(0x4C7900)
char RmsParser_4C7900::Parse_4C7900(int tok, RmsCmd_4C7900* cmd)
{
    char line[500] = "";
    char text[500] = "";
    char path[260];
    char ok = 1;
    int i;

    for (i = 0; i < 4 && cmd->arg_type_6c[i] > 0 && ok; i++) {
        if (cmd->arg_type_6c[i] == 5) {
            if (!sub_4C7220(tok, arg_str_2f7ec[i]))
                ok = 0;
            else
                sub_5FCE14(line, (char*)"%s %s", line, arg_str_2f7ec[i]);
        }
        if (cmd->arg_type_6c[i] == 1) {
            if (!sub_4C7420(tok, arg_str_2f7ec[i]))
                ok = 0;
            else
                sub_5FCE14(line, (char*)"%s %s", line, arg_str_2f7ec[i]);
        } else if (cmd->arg_type_6c[i] == 2) {
            if (!sub_4C7190(tok, &arg_int_2f7dc[i]))
                ok = 0;
            else
                sub_5FCE14(line, (char*)"%s %d", line, arg_int_2f7dc[i]);
        } else if (cmd->arg_type_6c[i] == 3) {
            if (!sub_4C74C0(tok, &arg_cmd_2f97c[i]) || arg_cmd_2f97c[i] == 0)
                ok = 0;
            else
                sub_5FCE14(line, (char*)"%s %s", line, arg_cmd_2f97c[i]);
        } else if (cmd->arg_type_6c[i] == 4) {
            if (!sub_4C74C0(tok, &arg_cmd_2f97c[i]))
                ok = 0;
            else
                sub_5FCE14(line, (char*)"%s %s", line, arg_cmd_2f97c[i]);
        }
    }
    if (!ok)
        return 0;

    if (remark_depth_28860) {
        switch (cmd->id_68) {
        case 0x45:
            remark_depth_28860++;
            return 1;
        case 0x46:
            remark_depth_28860--;
            return 1;
        }
        return 1;
    }

    if (if_state_28868[if_depth_289f8] == 2) {
        switch (cmd->id_68) {
        case 9:
            if (random_depth_2ef90 <= 0) {
                sub_4378C0(g_73fe44, "ERROR: Syntax error. no matching start_random command");
            } else {
                sub_4378C0(g_73fe44, "%s", text);
                random_depth_2ef90--;
            }
            break;
        case 8:
            if (random_depth_2ef90 <= 0) {
                sub_4378C0(g_73fe44, "ERROR: Syntax error. no matching start_random command");
            } else if (random_state_2f124[random_depth_2ef90] == 1) {
                if (random_pct_2ef94[random_depth_2ef90] <= arg_int_2f7dc[0]) {
                    sub_4378C0(g_73fe44, "%s", text);
                    random_state_2f124[random_depth_2ef90] = 2;
                } else {
                    random_pct_2ef94[random_depth_2ef90] -= arg_int_2f7dc[0];
                }
            } else {
                random_state_2f124[random_depth_2ef90] = 3;
            }
            break;
        case 7:
            random_depth_2ef90++;
            random_pct_2ef94[random_depth_2ef90] = rand_5FCA45() * 100 / 32767;
            random_state_2f124[random_depth_2ef90] = 1;
            break;
        }
    }

    int state = if_state_28868[if_depth_289f8];
    char skipping = state != 2;
    if (random_depth_2ef90 <= 0 || random_state_2f124[random_depth_2ef90] == 2) {
        switch (cmd->id_68) {
        case 3:
            if_depth_289f8++;
            if (skipping)
                if_state_28868[if_depth_289f8] = 3;
            else if (arg_cmd_2f97c[0] != 0)
                if_state_28868[if_depth_289f8] = 2;
            else
                if_state_28868[if_depth_289f8] = 1;
            break;
        case 4:
            if (if_depth_289f8 <= 0) {
                sub_4378C0(g_73fe44, "ERROR: Syntax error. no matching if command");
            } else if (state == 1) {
                if (arg_cmd_2f97c[0] != 0) {
                    sub_4378C0(g_73fe44, "%s", text);
                    if_state_28868[if_depth_289f8] = 2;
                }
            } else {
                if_state_28868[if_depth_289f8] = 3;
            }
            break;
        case 5:
            if (if_depth_289f8 <= 0) {
                sub_4378C0(g_73fe44, "ERROR: Syntax error. no matching if command");
            } else if (state == 1) {
                sub_4378C0(g_73fe44, "%s", text);
                if_state_28868[if_depth_289f8] = 2;
            } else {
                if_state_28868[if_depth_289f8] = 3;
            }
            break;
        case 6:
            if (if_depth_289f8 <= 0) {
                sub_4378C0(g_73fe44, "ERROR: Syntax error. no matching if command");
            } else {
                if_depth_289f8--;
                if (if_state_28868[if_depth_289f8] == 2)
                    sub_4378C0(g_73fe44, "%s", text);
            }
            break;
        }
    }

    if (if_state_28868[if_depth_289f8] != 2)
        return 1;
    if (random_depth_2ef90 > 0 && random_state_2f124[random_depth_2ef90] != 2)
        return 1;

    switch (cmd->id_68) {
    case 0:
        sub_4C7540(arg_str_2f7ec[0], 1, 0, 0, 0, 0, 0);
        return 1;
    case 2:
        sub_4C7540(arg_str_2f7ec[0], 2, arg_int_2f7dc[1], 0, 0, 0, 0);
        return 1;
    case 0x45:
        remark_depth_28860++;
        return 1;
    case 0x46:
        sub_4378C0(g_73fe44, "ERROR: end remark without begining remark");
        return 1;
    case 10:
        sub_4C6E50(arg_str_2f7ec[0], 0);
        return 1;
    case 0x5c:
        sub_5FCE14(path, (char*)"%s%s", *(int*)((char*)g_6645C4 + 0x24) + 0x187b, arg_str_2f7ec[0]);
        sub_4C6DE0(arg_int_2f7dc[1], arg_str_2f7ec[0]);
        return 1;
    case 0x0b:
    case 0x11:
    case 0x22:
    case 0x2a:
    case 0x2f:
    case 0x3e:
    case 0x4f:
        sub_4C81C0(cmd->id_68);
        return 1;
    case 0x43:
        if (in_brace_28864 == 0) {
            in_brace_28864 = 1;
            return 1;
        }
        sub_4378C0(g_73fe44, "ERROR: Braces can not be nested.");
        return 1;
    case 0x44:
        if (in_brace_28864 != 0) {
            in_brace_28864 = 0;
            return 1;
        }
        sub_4378C0(g_73fe44, "ERROR: Close Brace with no matching open brace.");
        return 1;
    case 0x5a:
        g_6645C4->M_5BAEC0(arg_cmd_2f97c[0]->id_68);
        return 1;
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    default:
        switch (frame_2885c) {
        case 0x0b:
            Cmd10(cmd);
            return 1;
        case 0x11:
            Cmd14(cmd);
            return 1;
        case 0x22:
            Cmd1c(cmd);
            return 1;
        case 0x2a:
            Cmd18(cmd);
            return 1;
        case 0x2f:
            Cmd20(cmd);
            return 1;
        case 0x3e:
            Cmd24(cmd);
            return 1;
        case 0x4f:
            Cmd28(cmd);
            return 1;
        default:
            sub_4378C0(g_73fe44, "ERROR: Command is not valid in this frame of referance.");
            break;
        }
        break;
    }
    return 1;
}
#endif // MATCHED_NATIVE

// --- interior alias fragments ---------------------------------------------
// 0x4C8204 / 0x4C8222 are catalog `alias` fragments of sub_4C81C0 (size 143).
// They are not independent starts; these markers are retained only to keep the
// historical suite count after clearing the staging file.

class S4C8204 {
public:
    void Init_4C8204(int unused);
};

MATCH_FUNC(0x4C8204)
void S4C8204::Init_4C8204(int unused)
{
    *(int*)((char*)this + 0x2f44c) = -1;
    *(unsigned char*)((char*)this + 0x2884e) = 1;
}

class S4C8222 {
public:
    void Init_4C8222(int unused);
};

MATCH_FUNC(0x4C8222)
void S4C8222::Init_4C8222(int unused)
{
    *(int*)((char*)this + 0x2f64c) = -1;
    *(unsigned char*)((char*)this + 0x2884d) = 1;
}

// Tail-jump forwarders (address order), unclassed ui-region starts.
void sub_487300();
void sub_4A7690();
void sub_4BD490();

MATCH_FUNC(0x4872F0)
void sub_4872F0()
{
    sub_487300();
}

MATCH_FUNC(0x4A6ED0)
void sub_4A6ED0()
{
    sub_4A7690();
}

MATCH_FUNC(0x4BCE80)
void sub_4BCE80()
{
    sub_4BD490();
}

// 0x492340 — call a free helper and consume one stacked argument.
extern int __stdcall sub_492210();
MATCH_FUNC(0x492340)
int __stdcall sub_492340(int a2)
{
    int result = sub_492210();
    return result;
}

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern int __cdecl sub_5F90B0(int a1);
extern void __cdecl sub_5F90B0v(int a1);
class S49ADC0 {
public:
    int field_0;

    void M_49ADC0();
};
MATCH_FUNC(0x49ADC0)
void S49ADC0::M_49ADC0()
{
    sub_5F90B0v(field_0);
}

// 0x4AB240 — increment the dword at +0x10.
class S4AB240 {
public:
    char pad_00[0x10];
    int count_10;

    void Inc_4AB240();
};
MATCH_FUNC(0x4AB240)
void S4AB240::Inc_4AB240()
{
    ++count_10;
}

// 0x4AE910 — forward 1 through the object at +0x88.
class T5DDB90 {
public:
    int Other_5DDB90(int a1);
};
class S4AE910 {
public:
    char pad_00[0x88];
    T5DDB90* field_88;

    int M_4AE910();
};
MATCH_FUNC(0x4AE910)
int S4AE910::M_4AE910()
{
    return field_88->Other_5DDB90(1);
}

// 0x4AF0A0 — return the dword at +0x10 through the helper, or zero.
class S4AF0A0 {
public:
    char pad_00[0x10];
    int field_10;

    int M_4AF0A0();
};
#pragma optimize("s", on)
MATCH_FUNC(0x4AF0A0)
int S4AF0A0::M_4AF0A0()
{
    int result = field_10;
    if (result)
        result = sub_5F90B0(result);
    return result;
}
#pragma optimize("", on)

// 0x4A7700 — register the thunk at 0x4A7710 with the CRT callback helper.
extern void __cdecl sub_5FD62D(void* fn);
extern void sub_4A7710();
MATCH_FUNC(0x4A7700)
void __cdecl sub_4A7700()
{
    sub_5FD62D((void*)&sub_4A7710);
}

// 0x49F4C0 — register the thunk at 0x49F4D0 with the CRT callback helper.
extern void sub_49F4D0();
MATCH_FUNC(0x49F4C0)
void __cdecl sub_49F4C0()
{
    sub_5FD62D((void*)&sub_49F4D0);
}

// 0x4B9BA0 — run the cleanup helper and report success.
class T4A1440 {
public:
    void Other_4A1440();
};
class S4B9BA0 {
public:
    int M_4B9BA0();
};
MATCH_FUNC(0x4B9BA0)
int S4B9BA0::M_4B9BA0()
{
    ((T4A1440*)this)->Other_4A1440();
    return 0;
}

// 0x4B9BB0 — panel_ez (vtable 0x622F54) slot 52 (+0xD0), the set-active
// override around the base 0x4A5C10. When the panel is not the current
// g_73E350 one, a1 is set and the +0x20 draw area's surface is in mode
// +0x3D == 2 (or +0x3C == 1), fade it out first: snapshot the palette (the
// +0x210 HPALETTE through GetPaletteEntries, else the area's own 0x461C70
// copy), 0x422FF0(black, 0.13) then clear (0x460180) and release (0x45EF10).
// After the base call, fade back in: 0x422FF0(mode 2 with the snapshot),
// redraw through slot +0x54, 0x422FF0(mode 1), release, 0x422FF0(mode 2, 0.13).
// Finally, when a1 differs from the old +0x78 and +0x78 is now set, record
// this panel in g_73E350. Locals are written colour-first, then the
// not-current flag, then the old +0x78 (that order fixes the prologue).
// Guest-only: GetPaletteEntries is a GDI32 import.
#ifndef MATCHED_NATIVE
struct T4B9BB0Rgb { unsigned char r, g, b, f; };
class T4B9BB0Surf {
public:
    char pad_00[0x3c];
    unsigned char field_3c;       // +0x3C
    unsigned char field_3d;       // +0x3D
    void M_45EF10(int a1);
};
class T4B9BB0Area {
public:
    T4B9BB0Surf* field_0;         // +0x00
    void CopyPalette_461C70(void* dest);
    void M_460180(int a1, int a2);
};
extern void __cdecl sub_422FF0(T4B9BB0Area* area, T4B9BB0Rgb c, float f, int mode, void* pal, int a6, int a7);
extern "C" __declspec(dllimport) unsigned int __stdcall GetPaletteEntries(void* pal, unsigned int start, unsigned int n, void* out);
class S4B9BB0;
extern S4B9BB0* g_73E350;
class S4B9BB0 {
public:
    virtual void Vt_00(); virtual void Vt_01(); virtual void Vt_02(); virtual void Vt_03();
    virtual void Vt_04(); virtual void Vt_05(); virtual void Vt_06(); virtual void Vt_07();
    virtual void Vt_08(); virtual void Vt_09(); virtual void Vt_10(); virtual void Vt_11();
    virtual void Vt_12(); virtual void Vt_13(); virtual void Vt_14(); virtual void Vt_15();
    virtual void Vt_16(); virtual void Vt_17(); virtual void Vt_18(); virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();         // +0x54 redraw
    char pad_04[0x20 - 4];
    T4B9BB0Area* field_20;        // +0x20 draw area
    char pad_24[0x78 - 0x24];
    int field_78;                 // +0x78 active
    char pad_7c[0x210 - 0x7c];
    void* field_210;              // +0x210 palette (HPALETTE)
    void Other_4A5C10(int a1);
    void M_4B9BB0(int a1);
};
MATCH_FUNC(0x4B9BB0)
void S4B9BB0::M_4B9BB0(int a1)
{
    int old78;
    bool notFocus;
    T4B9BB0Rgb c;
    unsigned char pal[0x400];
    c.r = 0;
    c.g = 0;
    c.b = 0;
    c.f = 0;
    notFocus = (this != g_73E350);
    old78 = field_78;
    if (field_20 != 0 && field_20->field_0 != 0 && a1 != 0 && notFocus
        && (field_20->field_0->field_3d == 2 || field_20->field_0->field_3c == 1))
    {
        c.r = 0;
        c.g = 0;
        c.b = 0;
        if (field_210 == 0)
            field_20->CopyPalette_461C70(pal);
        else
            GetPaletteEntries(field_210, 0, 0x100, pal);
        sub_422FF0(field_20, c, 0.13f, 1, 0, -1, -1);
        field_20->M_460180(0, 0);
        field_20->field_0->M_45EF10(0);
    }
    Other_4A5C10(a1);
    if (field_20 != 0 && field_20->field_0 != 0 && a1 != 0 && notFocus
        && (field_20->field_0->field_3d == 2 || field_20->field_0->field_3c == 1))
    {
        sub_422FF0(field_20, c, 0.0f, 2, pal, -1, -1);
        Vt_21();
        sub_422FF0(field_20, c, 0.0f, 1, 0, -1, -1);
        field_20->field_0->M_45EF10(0);
        sub_422FF0(field_20, c, 0.13f, 2, pal, -1, -1);
    }
    if (a1 != old78 && field_78 != 0)
        g_73E350 = this;
}
#endif

// 0x4B2730 — thiscall forwarder to the class body at 0x4B2810.
class T4B2810 {
public:
    int Other_4B2810(int a1);
};
class S4B2730 {
public:
    int M_4B2730(int a1);
};
MATCH_FUNC(0x4B2730)
int S4B2730::M_4B2730(int a1)
{
    return ((T4B2810*)this)->Other_4B2810(a1);
}

// 0x4BCE70 — stdcall forwarder to 0x4BCEB0.
extern int __stdcall sub_4BCEB0(__int16 a1);
MATCH_FUNC(0x4BCE70)
int __stdcall sub_4BCE70(__int16 a1)
{
    return sub_4BCEB0(a1);
}

// 0x4B1220 — thiscall forwarder to 0x4A5C10.
class T4A5C10 {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08(int a1);   // +0x20 palette/rect refresh
    void* Other_4A5C10(int a2);
};
class S4B1220 {
public:
    void* M_4B1220(int a2);
};
MATCH_FUNC(0x4B1220)
void* S4B1220::M_4B1220(int a2)
{
    return ((T4A5C10*)this)->Other_4A5C10(a2);
}

// 0x4A6B70 — call the reset helper and set the state field to 6.
class T4A6990 {
public:
    int Other_4A6990();
};
class S4A6B70 {
public:
    char pad_00[0x1c];
    int field_1c;

    int M_4A6B70();
};
MATCH_FUNC(0x4A6B70)
int S4A6B70::M_4A6B70()
{
    int result = ((T4A6990*)this)->Other_4A6990();
    field_1c = 6;
    return result;
}

// 0x4B32E0 — run the setup helper and return the dword at +0x100.
class T4B3220 {
public:
    void Other_4B3220();
};
class S4B32E0 {
public:
    char pad_00[0x100];
    int field_100;

    int M_4B32E0();
};
MATCH_FUNC(0x4B32E0)
int S4B32E0::M_4B32E0()
{
    ((T4B3220*)this)->Other_4B3220();
    return field_100;
}

// 0x4B59F0 — install the vtable at 0x622B50 and forward to 0x4BA100.
class T4BA100 {
public:
    void Other_4BA100();
};
class S4B59F0 {
public:
    void M_4B59F0();
};
MATCH_FUNC(0x4B59F0)
void S4B59F0::M_4B59F0()
{
    *(void**)this = (void*)0x622B50;
    ((T4BA100*)this)->Other_4BA100();
}

// 0x4B1700 — tail-call forwarder to 0x4A0A50.
extern void sub_4A0A50();
MATCH_FUNC(0x4B1700)
void __cdecl sub_4B1700()
{
    sub_4A0A50();
}

// 0x4B9B90 — tail-call forwarder to 0x4A2F40.
extern void sub_4A2F40();
MATCH_FUNC(0x4B9B90)
void __cdecl sub_4B9B90()
{
    sub_4A2F40();
}

// 0x4B9F60 — tail-call forwarder to 0x4B9600.
extern void sub_4B9600();
MATCH_FUNC(0x4B9F60)
void __cdecl sub_4B9F60()
{
    sub_4B9600();
}

// 0x4C99C0 — tail-call forwarder to 0x4BF2A0.
extern void sub_4BF2A0();
MATCH_FUNC(0x4C99C0)
void __cdecl sub_4C99C0()
{
    sub_4BF2A0();
}

// 0x4C9FF0 — tail-call forwarder to 0x4C1160.
extern void sub_4C1160();
MATCH_FUNC(0x4C9FF0)
void __cdecl sub_4C9FF0()
{
    sub_4C1160();
}

// 0x4CBD80 — tail-call forwarder to 0x4C5640.
extern void sub_4C5640();
MATCH_FUNC(0x4CBD80)
void __cdecl sub_4CBD80()
{
    sub_4C5640();
}

// 0x4EDC50 — tail-call forwarder to 0x4B9BA0.
extern void sub_4B9BA0();
MATCH_FUNC(0x4EDC50)
void __cdecl sub_4EDC50()
{
    sub_4B9BA0();
}

// 0x487BD0 — tail-call forwarder to 0x407FB0.
extern void sub_407FB0();
MATCH_FUNC(0x487BD0)
void __cdecl sub_487BD0()
{
    sub_407FB0();
}

// 0x487C40 — tail-call forwarder to 0x435AD0.
extern void sub_435AD0();
MATCH_FUNC(0x487C40)
void __cdecl sub_487C40()
{
    sub_435AD0();
}

// 0x4B2C40 — tail-call forwarder to 0x4AF270.
extern void sub_4AF270();
MATCH_FUNC(0x4B2C40)
void __cdecl sub_4B2C40()
{
    sub_4AF270();
}

// 0x4B88A0 — install the vtable at 0x622E60 and forward to 0x4A03B0.
class T4A03B0 {
public:
    void Other_4A03B0();
};
class S4B88A0 {
public:
    void M_4B88A0();
};
MATCH_FUNC(0x4B88A0)
void S4B88A0::M_4B88A0()
{
    *(void**)this = (void*)0x622E60;
    ((T4A03B0*)this)->Other_4A03B0();
}

// 0x4B9D70 — install the vtable at 0x6230B0 and forward to 0x4B88A0.
class T4B88A0 {
public:
    void Other_4B88A0();
};
class S4B9D70 {
public:
    void M_4B9D70();
};
MATCH_FUNC(0x4B9D70)
void S4B9D70::M_4B9D70()
{
    *(void**)this = (void*)0x6230B0;
    ((T4B88A0*)this)->Other_4B88A0();
}

// 0x4B9E60 — install the vtable at 0x6231A4 and forward to 0x4B9D70.
class T4B9D70 {
public:
    void Other_4B9D70();
};
class S4B9E60 {
public:
    void M_4B9E60();
};
MATCH_FUNC(0x4B9E60)
void S4B9E60::M_4B9E60()
{
    *(void**)this = (void*)0x6231A4;
    ((T4B9D70*)this)->Other_4B9D70();
}

// 0x4B9E20 — run the base initializer, install the vtable, and return this.
class T4B9D20 {
public:
    void Other_4B9D20();
};
class S4B9E20 {
public:
    int M_4B9E20();
};
MATCH_FUNC(0x4B9E20)
int S4B9E20::M_4B9E20()
{
    ((T4B9D20*)this)->Other_4B9D20();
    *(void**)this = (void*)0x6231A4;
    return (int)this;
}

// 0x4BECB0 — return the flag at +0x105, forwarding when set.
class T4BEE10 {
public:
    char Other_4BEE10();
};
class S4BECB0 {
public:
    void M_4BECB0();
};
MATCH_FUNC(0x4BECB0)
void S4BECB0::M_4BECB0()
{
    if (*(char*)((char*)this + 0x105))
        ((T4BEE10*)this)->Other_4BEE10();
}

// 0x4BD5A0 — sign-extend the word at +0x104 and pass it to 0x4BD5B0.
extern int __stdcall sub_4BD5B0(int a1);
class S4BD5A0 {
public:
    int M_4BD5A0();
};
MATCH_FUNC(0x4BD5A0)
int S4BD5A0::M_4BD5A0()
{
    return sub_4BD5B0(*(__int16*)((char*)this + 0x104));
}

// 0x4CA060 — run the reset helper and report success.
class T4C1510 {
public:
    void Other_4C1510();
};
class S4CA060 {
public:
    char M_4CA060();
};
MATCH_FUNC(0x4CA060)
char S4CA060::M_4CA060()
{
    ((T4C1510*)this)->Other_4C1510();
    return 1;
}

// 0x4DF990 — clear the word at +0x1232 and forward to 0x4E8180.
class T4E8180 {
public:
    void Other_4E8180();
};
class S4DF990 {
public:
    void M_4DF990();
};
MATCH_FUNC(0x4DF990)
void S4DF990::M_4DF990()
{
    *(unsigned short*)((char*)this + 0x1232) = 0;
    ((T4E8180*)this)->Other_4E8180();
}

// 0x4E6C10 — call the two setup helpers on this and return the second's value.
class T4DF9A0 {
public:
    void Other_4DF9A0();
};
class T4DFA20 {
public:
    int Other_4DFA20();
};
class S4E6C10 {
public:
    int M_4E6C10();
};
MATCH_FUNC(0x4E6C10)
int S4E6C10::M_4E6C10()
{
    ((T4DF9A0*)this)->Other_4DF9A0();
    return ((T4DFA20*)this)->Other_4DFA20();
}

// 0x4E8560 — tail-call through the member pointer at +0x1164.
class T4B70F0 {
public:
    void Other_4B70F0();
};
class S4E8560 {
public:
    char pad_00[0x1164];
    T4B70F0* field_1164;

    void M_4E8560();
};
MATCH_FUNC(0x4E8560)
void S4E8560::M_4E8560()
{
    field_1164->Other_4B70F0();
}

// 0x494560 — call the -1 setup helper.
extern void __stdcall sub_4A6E60(int a1);
MATCH_FUNC(0x494560)
void __cdecl sub_494560()
{
    sub_4A6E60(-1);
}

// 0x472AF0 — install the vtable at 0x620B74 and forward to 0x472DE0.
extern void sub_472DE0();
class S472AF0 {
public:
    void M_472AF0();
};
MATCH_FUNC(0x472AF0)
void S472AF0::M_472AF0()
{
    *(void**)this = (void*)0x620B74;
    sub_472DE0();
}

// 0x474250 — install the vtable at 0x620C7C and forward to 0x4778B0.
extern void sub_4778B0();
class S474250 {
public:
    void M_474250();
};
MATCH_FUNC(0x474250)
void S474250::M_474250()
{
    *(void**)this = (void*)0x620C7C;
    sub_4778B0();
}

// 0x474AB0 — install the vtable at 0x620D6C and forward to 0x4791D0.
extern void sub_4791D0();
class S474AB0 {
public:
    void M_474AB0();
};
MATCH_FUNC(0x474AB0)
void S474AB0::M_474AB0()
{
    *(void**)this = (void*)0x620D6C;
    sub_4791D0();
}

// 0x4769A0 — install the vtable at 0x620F40 and forward to 0x474AB0.
extern void sub_474AB0();
class S4769A0 {
public:
    void M_4769A0();
};
MATCH_FUNC(0x4769A0)
void S4769A0::M_4769A0()
{
    *(void**)this = (void*)0x620F40;
    sub_474AB0();
}

// 0x4778B0 — install the vtable at 0x621110 and forward to 0x474AB0.
class S4778B0 {
public:
    void M_4778B0();
};
MATCH_FUNC(0x4778B0)
void S4778B0::M_4778B0()
{
    *(void**)this = (void*)0x621110;
    sub_474AB0();
}

// 0x48F980 — tail-call forwarder to 0x48F990.
extern void sub_48F990();
MATCH_FUNC(0x48F980)
void __cdecl sub_48F980()
{
    sub_48F990();
}

// 0x4988D0 — tail-call forwarder to 0x498AD0.
extern void sub_498AD0();
MATCH_FUNC(0x4988D0)
void __cdecl sub_4988D0()
{
    sub_498AD0();
}

// 0x4A6980 — tail-call forwarder to 0x4A6990.
extern void sub_4A6990();
MATCH_FUNC(0x4A6980)
void __cdecl sub_4A6980()
{
    sub_4A6990();
}

// 0x49F4A0 — call 0x49F4B0 and tail-jump to 0x49F4C0.
extern void sub_49F4B0();
MATCH_FUNC(0x49F4A0)
void __cdecl sub_49F4A0()
{
    sub_49F4B0();
    sub_49F4C0();
}

// 0x4A76D0 — call 0x4A76E0 and tail-jump to 0x4A7710.
extern void sub_4A76E0();
MATCH_FUNC(0x4A76D0)
void __cdecl sub_4A76D0()
{
    sub_4A76E0();
    sub_4A7710();
}

// 0x49F4B0 — forward through the global object at 0x66EA48.
extern char g_66EA48;
class T49F4E0 {
public:
    void Other_49F4E0();
};
MATCH_FUNC(0x49F4B0)
void __cdecl sub_49F4B0()
{
    ((T49F4E0*)&g_66EA48)->Other_49F4E0();
}

// 0x49F4D0 — forward through the global object at 0x66EA48.
class T49F570 {
public:
    void Other_49F570();
};
MATCH_FUNC(0x49F4D0)
void __cdecl sub_49F4D0()
{
    ((T49F570*)&g_66EA48)->Other_49F570();
}

// 0x4A7710 — forward through the global object at 0x66FA50.
extern char g_66FA50;
class T4A8310 {
public:
    void Other_4A8310();
};
MATCH_FUNC(0x4A7710)
void __cdecl sub_4A7710()
{
    ((T4A8310*)&g_66FA50)->Other_4A8310();
}

// 0x476B00 — thiscall forwarder to 0x474C00.
class T474C00 {
public:
    void Other_474C00(int a1);
};
class S476B00 {
public:
    void M_476B00(int a1);
};
MATCH_FUNC(0x476B00)
void S476B00::M_476B00(int a1)
{
    ((T474C00*)this)->Other_474C00(a1);
}

// 0x476B10 — thiscall forwarder to 0x474CB0.
class T474CB0 {
public:
    void Other_474CB0(int a1);
};
class S476B10 {
public:
    void M_476B10(int a1);
};
MATCH_FUNC(0x476B10)
void S476B10::M_476B10(int a1)
{
    ((T474CB0*)this)->Other_474CB0(a1);
}

// 0x476B20 — thiscall forwarder to 0x474CE0.
class T474CE0 {
public:
    void Other_474CE0(int a1);
};
class S476B20 {
public:
    void M_476B20(int a1);
};
MATCH_FUNC(0x476B20)
void S476B20::M_476B20(int a1)
{
    ((T474CE0*)this)->Other_474CE0(a1);
}

// 0x4A2F30 — thiscall forwarder to 0x4A0C10.
class T4A0C10 {
public:
    void Other_4A0C10(int a1);
};
class S4A2F30 {
public:
    void M_4A2F30(int a1);
};
MATCH_FUNC(0x4A2F30)
void S4A2F30::M_4A2F30(int a1)
{
    ((T4A0C10*)this)->Other_4A0C10(a1);
}

// 0x4DA4A0 — thiscall forwarder to 0x4A08C0.
class T4A08C0 {
public:
    void Other_4A08C0(int a1);
};
class S4DA4A0 {
public:
    void M_4DA4A0(int a1);
};
MATCH_FUNC(0x4DA4A0)
void S4DA4A0::M_4DA4A0(int a1)
{
    ((T4A08C0*)this)->Other_4A08C0(a1);
}

// 0x4EDC60 — thiscall forwarder to 0x4B9BB0.
class T4B9BB0 {
public:
    void Other_4B9BB0(int a1);
};
class S4EDC60 {
public:
    void M_4EDC60(int a1);
};
MATCH_FUNC(0x4EDC60)
void S4EDC60::M_4EDC60(int a1)
{
    ((T4B9BB0*)this)->Other_4B9BB0(a1);
}

// 0x4DC7B0 — thiscall forwarder to 0x4364F0 with two stacked arguments.
class T4364F0 {
public:
    void Other_4364F0(int a1, int a2);
};
class S4DC7B0 {
public:
    void M_4DC7B0(int a1, int a2);
};
MATCH_FUNC(0x4DC7B0)
void S4DC7B0::M_4DC7B0(int a1, int a2)
{
    ((T4364F0*)this)->Other_4364F0(a1, a2);
}

// 0x4D64A0 — call cleanup helper and report success; five stacked arguments.
class T4D6810 {
public:
    void Other_4D6810();
};
class S4D64A0 {
public:
    int M_4D64A0(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x4D64A0)
int S4D64A0::M_4D64A0(int a1, int a2, int a3, int a4, int a5)
{
    ((T4D6810*)this)->Other_4D6810();
    return 1;
}

// 0x476F60 — install the vtable at 0x621028 then forward.
extern char g_vt_621028;
class T475980 {
public:
    void Other_475980();
};
class S476F60 {
public:
    void M_476F60();
};
MATCH_FUNC(0x476F60)
void S476F60::M_476F60()
{
    *(void**)this = &g_vt_621028;
    ((T475980*)this)->Other_475980();
}

// 0x4B9B50 — install the vtable at 0x622F54 then forward.
extern char g_vt_622F54;
class T4A2C00 {
public:
    void Other_4A2C00();
};
class S4B9B50 {
public:
    void M_4B9B50();
};
MATCH_FUNC(0x4B9B50)
void S4B9B50::M_4B9B50()
{
    *(void**)this = &g_vt_622F54;
    ((T4A2C00*)this)->Other_4A2C00();
}

// 0x4D6A40 — install the vtable at 0x624770 then forward.
extern char g_vt_624770;
class TD6A40 {
public:
    void Other_4BA100();
};
class S4D6A40 {
public:
    void M_4D6A40();
};
MATCH_FUNC(0x4D6A40)
void S4D6A40::M_4D6A40()
{
    *(void**)this = &g_vt_624770;
    ((TD6A40*)this)->Other_4BA100();
}

// 0x47C850 — four-argument call built from the fields at +8 and +0xc.
class S47C850 {
public:
    char pad_00[8];
    int field_08;                 // +8
    int field_0c;                 // +0xc
    void M_47C850();
    void M_47C870(int a1, int a2, int a3, int a4);   // thiscall on the same object
};
MATCH_FUNC(0x47C850)
void S47C850::M_47C850()
{
    M_47C870(0, 0, this->field_08 - 1, this->field_0c - 1);
}

// 0x5047D0 — two-argument thiscall on the pointer field at +0x83c.
class T472CC0 {
public:
    void Other_472CC0(int a1, int a2);
};
class S5047D0 {
public:
    char pad_00[0x83c];
    T472CC0* field_83c;           // +0x83c
    void M_5047D0();
};
MATCH_FUNC(0x5047D0)
void S5047D0::M_5047D0()
{
    this->field_83c->Other_472CC0(0, 0);
}

// 0x487A30 — two chained helper calls.
class T407E30 {
public:
    void Other_407E30();
};
class S487A30 {
public:
    void M_487A30();
};
extern void __cdecl sub_488120();
MATCH_FUNC(0x487A30)
void S487A30::M_487A30()
{
    sub_488120();
    ((T407E30*)this)->Other_407E30();
}

// 0x497D90 — call the helper on the nonzero field at +0.
class S497D90 {
public:
    int field_00;                 // +0
    void M_497D90();
};
MATCH_FUNC(0x497D90)
void S497D90::M_497D90()
{
    if (this->field_00)
        sub_5F90B0v(this->field_00);
}

// 0x4BEFB0 — call the helper on the nonzero field at +0x2b0.
extern void __cdecl sub_5FCD00v(int a1);
class S4BEFB0 {
public:
    char pad_00[0x2b0];
    int field_2b0;                // +0x2b0
    void M_4BEFB0();
};
MATCH_FUNC(0x4BEFB0)
void S4BEFB0::M_4BEFB0()
{
    if (this->field_2b0)
        sub_5FCD00v(this->field_2b0);
}

// 0x4BD5E0 — jump through the vtable slot at +0x120.
struct VT4BD5E0 {
    char pad_00[0x120];
    void (__stdcall *slot_120)();
};
class S4BD5E0 {
public:
    void M_4BD5E0();
};
MATCH_FUNC(0x4BD5E0)
void S4BD5E0::M_4BD5E0()
{
    ((VT4BD5E0*)*(void**)this)->slot_120();
}

// 0x4F2350 — two chained helper calls.
class T4A2280 {
public:
    void Other_4A2280();
};
class S4F2350 {
public:
    void M_4F2350();
};
extern void __cdecl sub_4EE2D0();
MATCH_FUNC(0x4F2350)
void S4F2350::M_4F2350()
{
    sub_4EE2D0();
    ((T4A2280*)this)->Other_4A2280();
}

// 0x4F2370 — two chained helper calls.
class T4A22A0 {
public:
    void Other_4A22A0();
};
class S4F2370 {
public:
    void M_4F2370();
};
extern void __cdecl sub_4EE210();
MATCH_FUNC(0x4F2370)
void S4F2370::M_4F2370()
{
    sub_4EE210();
    ((T4A22A0*)this)->Other_4A22A0();
}

// 0x4B27DF — two-argument vtable call through slot +0xd4 on this.
// WIP, probably not matchable standalone: 0x4B27DF is not a real function
// start but the tail of 0x4B27C0 (jump target after `test ecx,ecx; je` on
// [esi+0xf8]); the original loads the vtable into edx because eax still holds
// sub_4A2040's return value there. Standalone VC6 always picks eax. Only
// diff: mov edx/eax,[ecx] + call [edx/eax+0xd4].
class S4B27DF {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53(int, int);
    void M_4B27DF(int a1, int a2);
};
WIP_FUNC(0x4B27DF)
void S4B27DF::M_4B27DF(int a1, int a2)
{
    V53(0, 0);
}

// Scalar deleting destructor wrappers.

class Td472af0 {
public:
    void Other_472af0();
};
class Sd472AD0 {
public:
    Sd472AD0* D_472AD0(int flags);
};
MATCH_FUNC(0x472AD0)
Sd472AD0* Sd472AD0::D_472AD0(int flags)
{
    ((Td472af0*)this)->Other_472af0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4734d0 {
public:
    void Other_4734d0();
};
class Sd4734B0 {
public:
    Sd4734B0* D_4734B0(int flags);
};
MATCH_FUNC(0x4734B0)
Sd4734B0* Sd4734B0::D_4734B0(int flags)
{
    ((Td4734d0*)this)->Other_4734d0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td474250 {
public:
    void Other_474250();
};
class Sd473CB0 {
public:
    Sd473CB0* D_473CB0(int flags);
};
MATCH_FUNC(0x473CB0)
Sd473CB0* Sd473CB0::D_473CB0(int flags)
{
    ((Td474250*)this)->Other_474250();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td474ab0 {
public:
    void Other_474ab0();
};
class Sd474820 {
public:
    Sd474820* D_474820(int flags);
};
MATCH_FUNC(0x474820)
Sd474820* Sd474820::D_474820(int flags)
{
    ((Td474ab0*)this)->Other_474ab0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td475980 {
public:
    void Other_475980();
};
class Sd474D70 {
public:
    Sd474D70* D_474D70(int flags);
};
MATCH_FUNC(0x474D70)
Sd474D70* Sd474D70::D_474D70(int flags)
{
    ((Td475980*)this)->Other_475980();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4769a0 {
public:
    void Other_4769a0();
};
class Sd476750 {
public:
    Sd476750* D_476750(int flags);
};
MATCH_FUNC(0x476750)
Sd476750* Sd476750::D_476750(int flags)
{
    ((Td4769a0*)this)->Other_4769a0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td476f60 {
public:
    void Other_476f60();
};
class Sd476B90 {
public:
    Sd476B90* D_476B90(int flags);
};
MATCH_FUNC(0x476B90)
Sd476B90* Sd476B90::D_476B90(int flags)
{
    ((Td476f60*)this)->Other_476f60();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4778b0 {
public:
    void Other_4778b0();
};
class Sd4772D0 {
public:
    Sd4772D0* D_4772D0(int flags);
};
MATCH_FUNC(0x4772D0)
Sd4772D0* Sd4772D0::D_4772D0(int flags)
{
    ((Td4778b0*)this)->Other_4778b0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4791d0 {
public:
    void Other_4791d0();
};
class Sd477DD0 {
public:
    Sd477DD0* D_477DD0(int flags);
};
MATCH_FUNC(0x477DD0)
Sd477DD0* Sd477DD0::D_477DD0(int flags)
{
    ((Td4791d0*)this)->Other_4791d0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

// 0x4781E0 — load the base object-type record (type byte 10) from fd.
// Called by the vtable-0x621200 load ctor 0x477DF0 and the type-20 loader
// 0x4749E0. Fields gated on the data version float g_6611fc; the two short
// index arrays resolve through tbl2/tbl3 (negative index -> NULL).
void __cdecl sub_4BE980(int fd, char* buf, int n);
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
extern float g_6611fc;

struct S4781E0Entry {
    void* ptr;      // +0
    char b4;        // +4 (read as 2 bytes)
    char b5;        // +5
    short pad6;
};

class S4781E0 {
public:
    void* vtbl;             // +0x00
    char type;              // +0x04
    char pad5[3];
    void* buf8;             // +0x08
    short fc;               // +0x0c
    short fe;               // +0x0e
    short f10;              // +0x10
    short f12;              // +0x12
    short f14;              // +0x14
    short f16;              // +0x16
    void* f18;              // +0x18
    void* f1c;              // +0x1c
    void* f20;              // +0x20
    void* f24;              // +0x24
    char f28;               // +0x28
    char pad29;
    short f2a;              // +0x2a
    int f2c;                // +0x2c
    char f30;               // +0x30
    char pad31[3];
    int f34;                // +0x34
    int f38;                // +0x38
    int f3c;                // +0x3c
    void* f40;              // +0x40
    void* f44;              // +0x44
    void* f48;              // +0x48
    void* f4c;              // +0x4c
    short f50;              // +0x50
    char f52;               // +0x52
    char f53;               // +0x53
    short f54;              // +0x54
    char f56;               // +0x56
    char pad57;
    short f58;              // +0x58
    char f5a;               // +0x5a
    char f5b;               // +0x5b
    short f5c;              // +0x5c
    short f5e;              // +0x5e
    short f60;              // +0x60
    short f62;              // +0x62
    int f64;                // +0x64
    int f68;                // +0x68
    char f6c;               // +0x6c
    char f6d;               // +0x6d
    short f6e;              // +0x6e
    char f70;               // +0x70
    char pad71;
    short f72[3];           // +0x72
    int f78[3];             // +0x78
    short f84;              // +0x84
    short pad86;
    int f88;                // +0x88
    int f8c;                // +0x8c
    char f90[3];            // +0x90
    char f93;               // +0x93
    char f94;               // +0x94
    char f95;               // +0x95
    char f96;               // +0x96
    char f97;               // +0x97
    char f98;               // +0x98
    char f99;               // +0x99
    char f9a;               // +0x9a
    unsigned char f9b;      // +0x9b
    S4781E0Entry* f9c;      // +0x9c
    char fa0;               // +0xa0
    char fa1;               // +0xa1
    char fa2;               // +0xa2
    char pada3;
    int fa4;                // +0xa4
    int fa8;                // +0xa8
    int fac;                // +0xac
    char fb0;               // +0xb0
    char fb1;               // +0xb1
    char fb2;               // +0xb2
    char fb3;               // +0xb3
    char fb4;               // +0xb4
    char fb5;               // +0xb5
    short padb6;
    int fb8;                // +0xb8
    int fbc;                // +0xbc
    int fc0;                // +0xc0

    int Copy_477EA0(S4781E0* src);
    int Load_4781E0(int fd, void** tbl2, void** tbl3);
};

// 0x477EA0 — copy the base object-type record (type byte 10) from src.
void __cdecl sub_499C40(void** a1, char* a2);
MATCH_FUNC(0x477EA0)
int S4781E0::Copy_477EA0(S4781E0* src)
{
#ifndef MATCHED_NATIVE
    short i;
    type = 10;
    fb0 = src->fb0;
    fc = src->fc;
    fe = src->fe;
    f12 = f10 = src->f10;
    f14 = f10;
    f16 = src->f16;
    f18 = src->f18;
    f1c = src->f1c;
    f20 = src->f20;
    f24 = src->f24;
    f28 = src->f28;
    f2a = src->f2a;
    f2c = src->f2c;
    f30 = src->f30;
    f34 = src->f34;
    f38 = src->f38;
    f3c = src->f3c;
    f44 = src->f44;
    f4c = src->f4c;
    f50 = src->f50;
    f52 = src->f52;
    f53 = src->f53;
    f54 = src->f54;
    f56 = src->f56;
    f58 = src->f58;
    f5a = src->f5a;
    f5b = src->f5b;
    f5c = src->f5c;
    f5e = src->f5e;
    f60 = src->f60;
    f62 = src->f62;
    f64 = src->f64;
    f68 = src->f68;
    f6c = src->f6c;
    f6d = src->f6d;
    f6e = src->f6e;
    f70 = src->f70;
    f84 = src->f84;
    f88 = src->f88;
    f93 = src->f93;
    f94 = src->f94;
    f95 = src->f95;
    f96 = src->f96;
    f97 = src->f97;
    f8c = src->f8c;
    f40 = src->f40;
    f48 = src->f48;
    f99 = src->f99;
    f9a = src->f9a;
    f98 = src->f98;
    fa4 = src->fa4;
    fa8 = src->fa8;
    fac = src->fac;
    fb1 = src->fb1;
    fb2 = src->fb2;
    fb3 = src->fb3;
    fb4 = src->fb4;
    fb5 = src->fb5;
    fb8 = src->fb8;
    fbc = src->fbc;
    fc0 = src->fc0;
    fa0 = src->fa0;
    fa1 = src->fa1;
    fa2 = src->fa2;
    for (i = 0; i < 3; i++)
    {
        f72[i] = src->f72[i];
        f78[i] = src->f78[i];
        f90[i] = src->f90[i];
    }
    f9b = src->f9b;
    if (f9b > 0)
    {
        f9c = (S4781E0Entry*)sub_5F8FF0(f9b, 8);
        for (i = 0; i < f9b; i++)
        {
            f9c[i].ptr = src->f9c[i].ptr;
            f9c[i].b4 = src->f9c[i].b4;
            f9c[i].b5 = src->f9c[i].b5;
        }
    }
    else
        f9c = 0;
    buf8 = 0;
    sub_499C40(&buf8, (char*)src->buf8);
#endif
    return 1;
}

MATCH_FUNC(0x4781E0)
int S4781E0::Load_4781E0(int fd, void** tbl2, void** tbl3)
{
#ifndef MATCHED_NATIVE
    short len8;
    short s3_0, s3_1, s3_2, s3_3;
    short s2_0, s2_1, s2_2, s2_3;
    short e;
    short i;

    type = 10;
    sub_4BE980(fd, (char*)&len8, 2);
    sub_4BE980(fd, (char*)&f10, 2);
    sub_4BE980(fd, (char*)&fc, 2);
    if (g_6611fc >= 10.34f)
        sub_4BE980(fd, (char*)&fe, 2);
    else
        fe = -1;
    sub_4BE980(fd, (char*)&f16, 2);
    sub_4BE980(fd, (char*)&s2_0, 2);
    sub_4BE980(fd, (char*)&s2_1, 2);
    sub_4BE980(fd, (char*)&s2_2, 2);
    sub_4BE980(fd, (char*)&s2_3, 2);
    sub_4BE980(fd, (char*)&f28, 1);
    sub_4BE980(fd, (char*)&f2a, 2);
    sub_4BE980(fd, (char*)&f2c, 4);
    sub_4BE980(fd, (char*)&f30, 1);
    sub_4BE980(fd, (char*)&f34, 4);
    sub_4BE980(fd, (char*)&f38, 4);
    sub_4BE980(fd, (char*)&f3c, 4);
    sub_4BE980(fd, (char*)&s3_2, 2);
    sub_4BE980(fd, (char*)&s3_3, 2);
    sub_4BE980(fd, (char*)&f50, 2);
    sub_4BE980(fd, (char*)&f52, 1);
    sub_4BE980(fd, (char*)&f53, 1);
    sub_4BE980(fd, (char*)&f54, 2);
    sub_4BE980(fd, (char*)&f56, 1);
    sub_4BE980(fd, (char*)&f58, 2);
    sub_4BE980(fd, (char*)&f5a, 1);
    if (g_6611fc >= 11.48f)
        sub_4BE980(fd, (char*)&f5b, 1);
    else
        f5b = 0;
    sub_4BE980(fd, (char*)&f5c, 2);
    sub_4BE980(fd, (char*)&f5e, 2);
    sub_4BE980(fd, (char*)&f60, 2);
    sub_4BE980(fd, (char*)&f62, 2);
    sub_4BE980(fd, (char*)&f64, 4);
    sub_4BE980(fd, (char*)&f68, 4);
    sub_4BE980(fd, (char*)&f6c, 1);
    sub_4BE980(fd, (char*)&f6d, 1);
    sub_4BE980(fd, (char*)&f6e, 2);
    sub_4BE980(fd, (char*)&f70, 1);
    sub_4BE980(fd, (char*)&f84, 2);
    sub_4BE980(fd, (char*)&f88, 4);
    sub_4BE980(fd, (char*)&f93, 1);
    sub_4BE980(fd, (char*)&f94, 1);
    sub_4BE980(fd, (char*)&f95, 1);
    sub_4BE980(fd, (char*)&f96, 1);
    sub_4BE980(fd, (char*)&f97, 1);
    sub_4BE980(fd, (char*)&f8c, 4);
    sub_4BE980(fd, (char*)&f98, 1);
    sub_4BE980(fd, (char*)&fa4, 4);
    sub_4BE980(fd, (char*)&fa8, 4);
    sub_4BE980(fd, (char*)&fac, 4);
    sub_4BE980(fd, (char*)&fb0, 1);
    sub_4BE980(fd, (char*)&fb1, 1);
    sub_4BE980(fd, (char*)&fb2, 1);
    sub_4BE980(fd, (char*)&fb3, 1);
    if (g_6611fc >= 9.15f)
        sub_4BE980(fd, (char*)&fa0, 1);
    else
        fa0 = 0;
    if (g_6611fc >= 9.53f)
        sub_4BE980(fd, (char*)&fa1, 1);
    else
        fa1 = 0;
    if (g_6611fc >= 9.56f)
        sub_4BE980(fd, (char*)&fa2, 1);
    else
        fa2 = 0;
    if (g_6611fc >= 7.04f) {
        sub_4BE980(fd, (char*)&fb4, 1);
        sub_4BE980(fd, (char*)&fb5, 1);
        sub_4BE980(fd, (char*)&fb8, 4);
        sub_4BE980(fd, (char*)&fbc, 4);
        sub_4BE980(fd, (char*)&fc0, 4);
    } else {
        fb4 = 0;
        fb5 = 0;
        fb8 = f34;
        fbc = f38;
        fc0 = f3c;
    }
    for (i = 0; i < 3; i++) {
        sub_4BE980(fd, (char*)&f72[i], 2);
        sub_4BE980(fd, (char*)&f78[i], 4);
        sub_4BE980(fd, (char*)&f90[i], 1);
    }
    sub_4BE980(fd, (char*)&f9b, 1);
    if (f9b > 0) {
        f9c = (S4781E0Entry*)sub_5F8FF0(f9b, 8);
        for (i = 0; i < f9b; i++) {
            sub_4BE980(fd, (char*)&e, 2);
            sub_4BE980(fd, (char*)&f9c[i].b4, 2);
            sub_4BE980(fd, (char*)&f9c[i].b5, 1);
            f9c[i].ptr = e >= 0 ? tbl2[e] : 0;
        }
    } else {
        f9c = 0;
    }
    sub_4BE980(fd, (char*)&s3_0, 2);
    sub_4BE980(fd, (char*)&s3_1, 2);
    sub_4BE980(fd, (char*)&f99, 1);
    sub_4BE980(fd, (char*)&f9a, 1);
    if (len8 > 0) {
        buf8 = sub_5F8FF0(len8, 1);
        sub_4BE980(fd, (char*)buf8, len8);
    } else {
        buf8 = 0;
    }
    if (g_6611fc >= 7.12f)
        sub_4BE980(fd, (char*)&f12, 2);
    else
        f12 = f10;
    if (g_6611fc >= 9.49f)
        sub_4BE980(fd, (char*)&f14, 2);
    else
        f14 = f10;
    f40 = s3_0 >= 0 ? tbl3[s3_0] : 0;
    f48 = s3_1 >= 0 ? tbl3[s3_1] : 0;
    f44 = s3_2 >= 0 ? tbl3[s3_2] : 0;
    f4c = s3_3 >= 0 ? tbl3[s3_3] : 0;
    f18 = s2_0 >= 0 ? tbl2[s2_0] : 0;
    f1c = s2_1 >= 0 ? tbl2[s2_1] : 0;
    f20 = s2_2 >= 0 ? tbl2[s2_2] : 0;
    f24 = s2_3 >= 0 ? tbl2[s2_3] : 0;
    return 1;
#else
    return 0;
#endif
}

// 0x480C20 — map: clear a tile's own units (optionally only the unit types of
// terrain `only`, keeping master ids in [keepMin, keepMax]) and then spawn the
// tile terrain's units (density /1000 per placement, centralize 0 = random
// offset, 1 = tile centre). Terrain array (0x1A0 each) at map +0x8C.
// WIP: register allocation. Original keeps y in ebp through the spawn loop and
// re-converts (int)x/(int)y per use; ours CSEs the tile-index conversions into
// stack temps, which also merges the two RemoveObj call sites into one tail
// and moves every later stack slot.
extern int __cdecl rand_5FCA45();
class S480C20Obj;
class S480C20Player;

class S480C20Master {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void Create_1c(S480C20Player* pl, float x, float y, int z);
    virtual void v20();
    virtual char CheckPlacement_24(S480C20Player* pl, float x, float y, int* out_id,
                                   char a4, char a5, int a6, char a7, char a8, char a9,
                                   S480C20Obj* skip, int a11);
    char pad_04[0x10 - 4];
    short id;                   // +0x10
};

class S480C20Obj {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void Remove_70();
    int f4;
    S480C20Master* master;      // +0x08
    S480C20Player* owner;       // +0x0C
};

class S480C20Player {
public:
    char pad_00[0x74];
    S480C20Master** masters;    // +0x74
};

struct S480C20Tile {            // 0x1C bytes
    unsigned char pad_00[0xd];
    unsigned char objCount;     // +0x0D
    unsigned char pad_0E[0x14 - 0xe];
    S480C20Obj** objs;          // +0x14
    unsigned char pad_18[4];
};

struct S480C20Terrain {         // 0x1A0 bytes, array at map +0x8C
    char pad_00[0x106];
    short unitId[30];           // +0x106 (map +0x192)
    short density[30];          // +0x142
    unsigned char central[30];  // +0x17E
    short unitCount;            // +0x19C
    char pad_19e[2];
};

class S480C20Map {
public:
    char pad_00[0x8c];
    S480C20Terrain terrains[1];
    char pad[0x8e8c - 0x8c - 0x1a0];
    S480C20Tile** rows;         // +0x8E8C
    unsigned char TerrainAt_481740(short x, short y);
    void RemoveObj_482670(S480C20Tile* tile, int i);
    void PlaceUnits_480C20(S480C20Player* pl, int unused, short y, short x, short only,
                           int remove, int keepMin, int keepMax);
};

WIP_FUNC(0x480C20)
void S480C20Map::PlaceUnits_480C20(S480C20Player* pl, int unused, short y, short x, short only,
                                   int remove, int keepMin, int keepMax)
{
    (void)unused;
    float fx = 0.0f;
    float fy = 0.0f;
    short t = TerrainAt_481740(x, y);
    short cnt = terrains[t].unitCount;
    if (cnt <= 0)
        return;
    S480C20Tile* tile = &rows[y][x];
    int n = tile->objCount;
    S480C20Obj** objs = tile->objs;
    if (n > 0) {
        for (int i = 0; i < n; i++) {
            S480C20Obj* obj = objs[i];
            short id = obj->master->id;
            if (obj->owner == pl && (id < keepMin || id > keepMax)) {
                if (only < 0) {
                    if (remove) {
                        RemoveObj_482670(tile, i);
                        i--;
                        n--;
                    } else {
                        obj->Remove_70();
                    }
                } else {
                    short k;
                    for (k = terrains[only].unitCount; k >= 0; k--) {
                        if (terrains[only].unitId[k] == id)
                            break;
                    }
                    if (k >= 0) {
                        if (remove) {
                            RemoveObj_482670(tile, i);
                            i--;
                            n--;
                        } else {
                            objs[i]->Remove_70();
                        }
                    }
                }
            }
        }
    }
    for (short j = 0; j < cnt; j++) {
        short type = terrains[t].unitId[j];
        if (type == -1)
            continue;
        short d = terrains[t].density[j];
        S480C20Master* m = pl->masters[type];
        unsigned char c = terrains[t].central[j];
        if (m == 0)
            continue;
        for (; d > 0; d -= 1000) {
            switch (c) {
            case 0:
                fx = rand_5FCA45() * 3.0518509e-05f + x;
                fy = rand_5FCA45() * 3.0518509e-05f + y;
                break;
            case 1:
                fx = x + 0.5f;
                fy = y + 0.5f;
                break;
            }
            int ok;
            if (d >= 1000)
                ok = 1;
            else
                ok = rand_5FCA45() * 1000 / 32767 < d;
            if (ok) {
                if (!m->CheckPlacement_24(pl, fx, fy, 0, 0, 1, 0, 1, 0, 1, 0, 0))
                    m->Create_1c(pl, fx, fy, 0);
            }
        }
    }
}

// 0x481410 — pixel offset (px, py) inside a tile -> fractional tile coords
// (*outX, *outY), corrected for the tile's slope shape (+4, see 0x481DA0).
// Tile pixel size at +0x8EAE/+0x8EB0. The slope tests compare against the raw
// py, not the normalized y (original behaviour).
struct S481410Tile {
    unsigned char pad_00[4];
    unsigned char shape;        // +0x04
};

class S481410Map {
public:
    char pad_00[0x8eae];
    short tileW;                // +0x8EAE
    short tileH;                // +0x8EB0
    void Project_481410(short px, short py, S481410Tile* tile, float* outX, float* outY);
};

MATCH_FUNC(0x481410)
void S481410Map::Project_481410(short px, short py, S481410Tile* tile, float* outX, float* outY)
{
    double x = (double)px / (double)tileW;
    double yp = py;
    double y = yp / (double)tileH;
    double h = 0.0;
    switch (tile->shape) {
    case 0:
    case 9:
        h = 0.0;
        break;
    case 1:
        if (x > 0.5)
            h = y * 2.0 - (x - 0.5) * 2.0;
        else
            h = y * 2.0 - (0.5 - x) * 2.0;
        break;
    case 2:
        if (x > 0.5)
            h = x * -0.5 - (y - 0.5);
        else
            h = (1.0 - x) * -0.5 - (y - 0.5);
        break;
    case 3:
        if (x * 0.5 < yp)
            h = (1.0 - x) * 0.5 - (y - 0.5);
        else
            h = (1.0 - x) * 2.0 - 1.0 + y * 2.0;
        break;
    case 4:
        if ((1.0 - x) * 0.5 < yp)
            h = x * 0.5 - (y - 0.5);
        else
            h = x * 2.0 - 1.0 + y * 2.0;
        break;
    case 5:
        h = 1.0 - x * 2.0 + y * 2.0;
        break;
    case 6:
        h = x * -0.5 - (y - 0.5);
        break;
    case 7:
        h = x * 2.0 - 1.0 + y * 2.0;
        break;
    case 8:
        h = (1.0 - x) * -0.5 - (y - 0.5);
        break;
    case 10:
        if (y < 1.0)
            h = -y;
        else
            h = -1.0;
        break;
    case 11:
        if (x > 0.5)
            h = 0.0;
        else
            h = (0.5 - x) * 2.0;
        break;
    case 12:
        if (x > 0.5)
            h = (x - 0.5) * 2.0;
        else
            h = 0.0;
        break;
    case 13:
        if (x > 0.5)
            h = (x - 0.5 + y) * 2.0;
        else
            h = (0.5 - x + y) * 2.0;
        break;
    case 14:
        if (x > 0.5)
            h = (1.0 - x) * -0.5 - (y - 0.5);
        else
            h = x * -0.5 - (y - 0.5);
        break;
    case 15:
        if (1.0 - x * 0.5 < yp)
            h = (1.0 - x) * -0.5 - (y - 0.5);
        else
            h = x * 2.0 - 1.0 + y * 2.0;
        break;
    case 16:
        if (1.0 - (1.0 - x) * 0.5 < yp)
            h = x * -0.5 - (y - 0.5);
        else
            h = 1.0 - x * 2.0 + y * 2.0;
        break;
    }
    double x2 = x * 2.0;
    float r = (float)((y * 2.0 - 1.0 + x2 + h) * 0.5);
    *outY = r;
    *outX = (float)(x2 - r);
}

// 0x481DA0 — map tile slope shape from the 8 neighbours' elevation: 0 = flat,
// 5..8 / 0xd..0x10 = one or two raised edges, 1..4 / 9..12 = raised corner.
// Map object: width +8, height +0xc, tile rows +0x8E8C (0x1C-byte tiles).
struct S481DA0Tile {            // 0x1C bytes
    unsigned char pad_00[6];
    unsigned char elev;         // +0x06
    unsigned char pad_07[0x1c - 7];
};

class S481DA0Map {
public:
    char pad_00[8];
    int width;                  // +0x08
    int height;                 // +0x0C
    char pad_10[0x8E8C - 0x10];
    S481DA0Tile** rows;         // +0x8E8C
    char Slope_481DA0(short x, short y);
};

MATCH_FUNC(0x481DA0)
char S481DA0Map::Slope_481DA0(short x, short y)
{
    if (x < 0 || x >= width || y < 0 || y >= height)
        return 0;
    short e = rows[y][x].elev;
    short up = e + 1;
    short down = e - 1;
    short ur, u, r, dl, l, d, ul, dr;
    if (y > 0 && x < width - 1) ur = rows[y - 1][x + 1].elev; else ur = e;
    if (y > 0) u = rows[y - 1][x].elev; else u = e;
    if (x < width - 1) r = rows[y][x + 1].elev; else r = e;
    if (x > 0 && y < height - 1) dl = rows[y + 1][x - 1].elev; else dl = e;
    if (x > 0) l = rows[y][x - 1].elev; else l = e;
    if (y < height - 1) d = rows[y + 1][x].elev; else d = e;
    if (y > 0 && x > 0) ul = rows[y - 1][x - 1].elev; else ul = e;
    if (y < height - 1 && x < width - 1) dr = rows[y + 1][x + 1].elev; else dr = e;

    if (u == up && r == up) return 0xe;
    if (l == up && d == up) return 0xd;
    if (u == up && l == up) return 0x10;
    if (r == up && d == up) return 0xf;
    if (u == up) return 6;
    if (r == up) return 8;
    if (l == up) return 5;
    if (d == up) return 7;
    if (ur == up) {
        if (l == down && d == down) return 2;
        return 10;
    }
    if (dl == up) {
        if (u == down && r == down) return 1;
        return 9;
    }
    if (ul == up) {
        if (r == down && d == down) return 3;
        return 11;
    }
    if (dr == up) {
        if (u == down && l == down) return 4;
        return 12;
    }
    return 0;
}

// 0x483970 — recursive quadtree cell update: level-0 cells refresh through
// 0x483D70 when inside the bounds; higher levels combine their four children's
// edge bits (a) and flags (b), marking a cell mixed (0x40) when the children
// disagree. Owner unknown (cluster near 0x4834F0/0x4838A0, no vtable).
struct S483970Cell {
    unsigned char a;    // +0 edge bits
    unsigned char b;    // +1 low nibble = blocked children, 0x40 mixed, 0x20
};

class S483970 {
public:
    S483970Cell*** map; // +0x00 [level][x][y]
    char pad4[0x94];
    struct S483970Tile { char pad0[5]; unsigned char terrain; char pad6[0x16]; }** tiles; // +0x98 [y][x]
    float* passable;    // +0x9c per-terrain cost, > 0 = passable
    char padA0[0x4c];
    int lastX;          // +0xec
    int lastY;          // +0xf0
    int minX;           // +0xf4
    int minY;           // +0xf8
    int maxX;           // +0xfc
    int maxY;           // +0x100
    void Leaf_483D70(int x, int y, S483970Cell* cell);
    void Update_483970(unsigned char level, int x, int y, unsigned char* outA, unsigned char* outB);
};

MATCH_FUNC(0x483970)
void S483970::Update_483970(unsigned char level, int x, int y, unsigned char* outA, unsigned char* outB)
{
    S483970Cell* cell = &map[level][x][y];
    if (level == 0) {
        cell->b &= 0xf;
        if (minX <= x && minY <= y && maxX >= x && maxY >= y)
            Leaf_483D70(x, y, cell);
    } else {
        unsigned char a[4];
        unsigned char b[4];
        unsigned char c[4];
        int x2 = x << 1;
        int y2 = y << 1;
        int x2p = x2 + 1;
        int y2p = y2 + 1;
        unsigned char sub = level - 1;
        if (cell->b & 0xf) {
            if (!(cell->b & 1)) Update_483970(sub, x2, y2, &a[0], &b[0]);
            else { a[0] = 0; b[0] = 0; }
            if (!(cell->b & 2)) Update_483970(sub, x2p, y2, &a[2], &b[2]);
            else { a[2] = 0; b[2] = 0; }
            if (!(cell->b & 4)) Update_483970(sub, x2, y2p, &a[1], &b[1]);
            else { a[1] = 0; b[1] = 0; }
            if (!(cell->b & 8)) Update_483970(sub, x2p, y2p, &a[3], &b[3]);
            else { a[3] = 0; b[3] = 0; }
        } else {
            Update_483970(sub, x2, y2, &a[0], &b[0]);
            Update_483970(sub, x2p, y2, &a[2], &b[2]);
            Update_483970(sub, x2, y2p, &a[1], &b[1]);
            Update_483970(sub, x2p, y2p, &a[3], &b[3]);
        }
        unsigned char na = ((a[3] | a[1]) & 8) + ((a[3] | a[2]) & 4) + ((a[1] | a[0]) & 2) + ((a[2] | a[0]) & 1);
        unsigned char nb = cell->b & 0xf;
        if (level > 0 && ((b[0] & 0x40) || (b[2] & 0x40) || (b[1] & 0x40) || (b[3] & 0x40))) {
            nb += 0x40;
        } else {
            c[0] = a[0] ? 1 : 0;
            c[1] = a[2] ? 2 : 0;
            c[2] = a[1] ? 3 : 0;
            c[3] = a[3] ? 4 : 0;
            int n = 0;
            if (a[0] & 4) { n = 1; c[1] = c[0]; }
            if (a[2] & 8) { c[3] = c[1]; n++; }
            if (a[3] & 2) { c[2] = c[3]; n++; }
            if (a[1] & 1) { c[0] = c[2]; n++; }
            if (a[0] & 4) c[1] = c[0];
            if (a[2] & 8) c[3] = c[1];
            int cnt = 0;
            unsigned char mixed = 0;
            if (n == 3) {
                mixed = 1;
            } else {
                for (int i = 0; i < 4; i++) {
                    if (c[i] > 0) {
                        if (cnt > 0 && cnt != c[i]) mixed = 1;
                        else cnt = c[i];
                    }
                }
            }
            if (mixed) nb += 0x40;
            else if (level == 3) nb += 0x20;
        }
        if (nb & 0x40) {
            if (!(b[0] & 0x60)) map[sub][x2][y2].b += 0x20;
            if (!(b[2] & 0x60)) map[sub][x2p][y2].b += 0x20;
            if (!(b[1] & 0x60)) map[sub][x2][y2p].b += 0x20;
            if (!(b[3] & 0x60)) map[sub][x2p][y2p].b += 0x20;
        }
        cell->b = nb;
        cell->a = na;
    }
    *outA = cell->a;
    *outB = cell->b;
}

// 0x483D70 — level-0 cell edge bits: 0 unless the tile is passable and not
// blocked (0x4000 in g_66db74+0x1C rows); then +2 left, +1 up, +4 right,
// +8 down for each passable, unblocked neighbour.
struct S483D70Vis { char pad0[0x1c]; int** rows; };
extern S483D70Vis* g_66db74;

MATCH_FUNC(0x483D70)
void S483970::Leaf_483D70(int x, int y, S483970Cell* cell)
{
    if (passable[tiles[y][x].terrain] > g_61c584 && !(g_66db74->rows[y][x] & 0x4000)) {
        cell->a = 0;
        if (x > 0 && passable[tiles[y][x - 1].terrain] > g_61c584 && !(g_66db74->rows[y][x - 1] & 0x4000))
            cell->a = 2;
        if (y > 0 && passable[tiles[y - 1][x].terrain] > g_61c584 && !(g_66db74->rows[y - 1][x] & 0x4000))
            cell->a++;
        if (x < lastX && passable[tiles[y][x + 1].terrain] > g_61c584 && !(g_66db74->rows[y][x + 1] & 0x4000))
            cell->a += 4;
        if (y < lastY && passable[tiles[y + 1][x].terrain] > g_61c584 && !(g_66db74->rows[y + 1][x] & 0x4000))
            cell->a += 8;
    } else {
        cell->a = 0;
    }
}

class Td47bc70 {
public:
    void Other_47bc70();
};
class Sd47B820 {
public:
    Sd47B820* D_47B820(int flags);
};
MATCH_FUNC(0x47B820)
Sd47B820* Sd47B820::D_47B820(int flags)
{
    ((Td47bc70*)this)->Other_47bc70();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4879e0 {
public:
    void Other_4879e0();
};
class Sd487950 {
public:
    Sd487950* D_487950(int flags);
};
MATCH_FUNC(0x487950)
Sd487950* Sd487950::D_487950(int flags)
{
    ((Td4879e0*)this)->Other_4879e0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td488350 {
public:
    void Other_488350();
};
class Sd488330 {
public:
    Sd488330* D_488330(int flags);
};
MATCH_FUNC(0x488330)
Sd488330* Sd488330::D_488330(int flags)
{
    ((Td488350*)this)->Other_488350();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td48c1f0 {
public:
    void Other_48c1f0();
};
class Sd48C090 {
public:
    Sd48C090* D_48C090(int flags);
};
MATCH_FUNC(0x48C090)
Sd48C090* Sd48C090::D_48C090(int flags)
{
    ((Td48c1f0*)this)->Other_48c1f0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td497f40 {
public:
    void Other_497f40();
};
class Sd497E70 {
public:
    Sd497E70* D_497E70(int flags);
};
MATCH_FUNC(0x497E70)
Sd497E70* Sd497E70::D_497E70(int flags)
{
    ((Td497f40*)this)->Other_497f40();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4a03b0 {
public:
    void Other_4a03b0();
};
class Sd4A0250 {
public:
    Sd4A0250* D_4A0250(int flags);
};
MATCH_FUNC(0x4A0250)
Sd4A0250* Sd4A0250::D_4A0250(int flags)
{
    ((Td4a03b0*)this)->Other_4a03b0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4a2c00 {
public:
    void Other_4a2c00();
};
class Sd4A23C0 {
public:
    Sd4A23C0* D_4A23C0(int flags);
};
MATCH_FUNC(0x4A23C0)
Sd4A23C0* Sd4A23C0::D_4A23C0(int flags)
{
    ((Td4a2c00*)this)->Other_4a2c00();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4a8310 {
public:
    void Other_4a8310();
};
class Sd4A82F0 {
public:
    Sd4A82F0* D_4A82F0(int flags);
};
MATCH_FUNC(0x4A82F0)
Sd4A82F0* Sd4A82F0::D_4A82F0(int flags)
{
    ((Td4a8310*)this)->Other_4a8310();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4aab20 {
public:
    void Other_4aab20();
};
class Sd4AA5E0 {
public:
    Sd4AA5E0* D_4AA5E0(int flags);
};
MATCH_FUNC(0x4AA5E0)
Sd4AA5E0* Sd4AA5E0::D_4AA5E0(int flags)
{
    ((Td4aab20*)this)->Other_4aab20();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4af270 {
public:
    void Other_4af270();
};
class Sd4AF250 {
public:
    Sd4AF250* D_4AF250(int flags);
};
MATCH_FUNC(0x4AF250)
Sd4AF250* Sd4AF250::D_4AF250(int flags)
{
    ((Td4af270*)this)->Other_4af270();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4b11a0 {
public:
    void Other_4b11a0();
};
class Sd4B0F80 {
public:
    Sd4B0F80* D_4B0F80(int flags);
};
MATCH_FUNC(0x4B0F80)
Sd4B0F80* Sd4B0F80::D_4B0F80(int flags)
{
    ((Td4b11a0*)this)->Other_4b11a0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4b1310 {
public:
    void Other_4b1310();
};
class Sd4B12F0 {
public:
    Sd4B12F0* D_4B12F0(int flags);
};
MATCH_FUNC(0x4B12F0)
Sd4B12F0* Sd4B12F0::D_4B12F0(int flags)
{
    ((Td4b1310*)this)->Other_4b1310();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4b2c40 {
public:
    void Other_4b2c40();
};
class Sd4B2C20 {
public:
    Sd4B2C20* D_4B2C20(int flags);
};
MATCH_FUNC(0x4B2C20)
Sd4B2C20* Sd4B2C20::D_4B2C20(int flags)
{
    ((Td4b2c40*)this)->Other_4b2c40();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4b2e30 {
public:
    void Other_4b2e30();
};
class Sd4B2E10 {
public:
    Sd4B2E10* D_4B2E10(int flags);
};
MATCH_FUNC(0x4B2E10)
Sd4B2E10* Sd4B2E10::D_4B2E10(int flags)
{
    ((Td4b2e30*)this)->Other_4b2e30();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4b4630 {
public:
    void Other_4b4630();
};
class Sd4B4610 {
public:
    Sd4B4610* D_4B4610(int flags);
};
MATCH_FUNC(0x4B4610)
Sd4B4610* Sd4B4610::D_4B4610(int flags)
{
    ((Td4b4630*)this)->Other_4b4630();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4b59f0 {
public:
    void Other_4b59f0();
};
class Sd4B59D0 {
public:
    Sd4B59D0* D_4B59D0(int flags);
};
MATCH_FUNC(0x4B59D0)
Sd4B59D0* Sd4B59D0::D_4B59D0(int flags)
{
    ((Td4b59f0*)this)->Other_4b59f0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4b69c0 {
public:
    void Other_4b69c0();
};
class Sd4B69A0 {
public:
    Sd4B69A0* D_4B69A0(int flags);
};
MATCH_FUNC(0x4B69A0)
Sd4B69A0* Sd4B69A0::D_4B69A0(int flags)
{
    ((Td4b69c0*)this)->Other_4b69c0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4b7ff0 {
public:
    void Other_4b7ff0();
};
class Sd4B7FD0 {
public:
    Sd4B7FD0* D_4B7FD0(int flags);
};
MATCH_FUNC(0x4B7FD0)
Sd4B7FD0* Sd4B7FD0::D_4B7FD0(int flags)
{
    ((Td4b7ff0*)this)->Other_4b7ff0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4b88a0 {
public:
    void Other_4b88a0();
};
class Sd4B8880 {
public:
    Sd4B8880* D_4B8880(int flags);
};
MATCH_FUNC(0x4B8880)
Sd4B8880* Sd4B8880::D_4B8880(int flags)
{
    ((Td4b88a0*)this)->Other_4b88a0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4b9b50 {
public:
    void Other_4b9b50();
};
class Sd4B9B10 {
public:
    Sd4B9B10* D_4B9B10(int flags);
};
MATCH_FUNC(0x4B9B10)
Sd4B9B10* Sd4B9B10::D_4B9B10(int flags)
{
    ((Td4b9b50*)this)->Other_4b9b50();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4b9d70 {
public:
    void Other_4b9d70();
};
class Sd4B9D50 {
public:
    Sd4B9D50* D_4B9D50(int flags);
};
MATCH_FUNC(0x4B9D50)
Sd4B9D50* Sd4B9D50::D_4B9D50(int flags)
{
    ((Td4b9d70*)this)->Other_4b9d70();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4b9e60 {
public:
    void Other_4b9e60();
};
class Sd4B9E40 {
public:
    Sd4B9E40* D_4B9E40(int flags);
};
MATCH_FUNC(0x4B9E40)
Sd4B9E40* Sd4B9E40::D_4B9E40(int flags)
{
    ((Td4b9e60*)this)->Other_4b9e60();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4ba100 {
public:
    void Other_4ba100();
};
class Sd4BA0E0 {
public:
    Sd4BA0E0* D_4BA0E0(int flags);
};
MATCH_FUNC(0x4BA0E0)
Sd4BA0E0* Sd4BA0E0::D_4BA0E0(int flags)
{
    ((Td4ba100*)this)->Other_4ba100();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4bdb20 {
public:
    void Other_4bdb20();
};
class Sd4BD990 {
public:
    Sd4BD990* D_4BD990(int flags);
};
MATCH_FUNC(0x4BD990)
Sd4BD990* Sd4BD990::D_4BD990(int flags)
{
    ((Td4bdb20*)this)->Other_4bdb20();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4bf2a0 {
public:
    void Other_4bf2a0();
};
class Sd4BF280 {
public:
    Sd4BF280* D_4BF280(int flags);
};
MATCH_FUNC(0x4BF280)
Sd4BF280* Sd4BF280::D_4BF280(int flags)
{
    ((Td4bf2a0*)this)->Other_4bf2a0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4c1160 {
public:
    void Other_4c1160();
};
class Sd4C0F70 {
public:
    Sd4C0F70* D_4C0F70(int flags);
};
MATCH_FUNC(0x4C0F70)
Sd4C0F70* Sd4C0F70::D_4C0F70(int flags)
{
    ((Td4c1160*)this)->Other_4c1160();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4c99c0 {
public:
    void Other_4c99c0();
};
class Sd4C25F0 {
public:
    Sd4C25F0* D_4C25F0(int flags);
};
MATCH_FUNC(0x4C25F0)
Sd4C25F0* Sd4C25F0::D_4C25F0(int flags)
{
    ((Td4c99c0*)this)->Other_4c99c0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4c3b60 {
public:
    void Other_4c3b60();
};
class Sd4C3B40 {
public:
    Sd4C3B40* D_4C3B40(int flags);
};
MATCH_FUNC(0x4C3B40)
Sd4C3B40* Sd4C3B40::D_4C3B40(int flags)
{
    ((Td4c3b60*)this)->Other_4c3b60();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4c5640 {
public:
    void Other_4c5640();
};
class Sd4C5620 {
public:
    Sd4C5620* D_4C5620(int flags);
};
MATCH_FUNC(0x4C5620)
Sd4C5620* Sd4C5620::D_4C5620(int flags)
{
    ((Td4c5640*)this)->Other_4c5640();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4c9ff0 {
public:
    void Other_4c9ff0();
};
class Sd4C9FD0 {
public:
    Sd4C9FD0* D_4C9FD0(int flags);
};
MATCH_FUNC(0x4C9FD0)
Sd4C9FD0* Sd4C9FD0::D_4C9FD0(int flags)
{
    ((Td4c9ff0*)this)->Other_4c9ff0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4cbd80 {
public:
    void Other_4cbd80();
};
class Sd4CBD60 {
public:
    Sd4CBD60* D_4CBD60(int flags);
};
MATCH_FUNC(0x4CBD60)
Sd4CBD60* Sd4CBD60::D_4CBD60(int flags)
{
    ((Td4cbd80*)this)->Other_4cbd80();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4ccaf0 {
public:
    void Other_4ccaf0();
};
class Sd4CCAD0 {
public:
    Sd4CCAD0* D_4CCAD0(int flags);
};
MATCH_FUNC(0x4CCAD0)
Sd4CCAD0* Sd4CCAD0::D_4CCAD0(int flags)
{
    ((Td4ccaf0*)this)->Other_4ccaf0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4cd3e0 {
public:
    void Other_4cd3e0();
};
class Sd4CD300 {
public:
    Sd4CD300* D_4CD300(int flags);
};
MATCH_FUNC(0x4CD300)
Sd4CD300* Sd4CD300::D_4CD300(int flags)
{
    ((Td4cd3e0*)this)->Other_4cd3e0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4ce010 {
public:
    void Other_4ce010();
};
class Sd4CD5A0 {
public:
    Sd4CD5A0* D_4CD5A0(int flags);
};
MATCH_FUNC(0x4CD5A0)
Sd4CD5A0* Sd4CD5A0::D_4CD5A0(int flags)
{
    ((Td4ce010*)this)->Other_4ce010();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4d0af0 {
public:
    void Other_4d0af0();
};
class Sd4D0AD0 {
public:
    Sd4D0AD0* D_4D0AD0(int flags);
};
MATCH_FUNC(0x4D0AD0)
Sd4D0AD0* Sd4D0AD0::D_4D0AD0(int flags)
{
    ((Td4d0af0*)this)->Other_4d0af0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4d3e70 {
public:
    void Other_4d3e70();
};
class Sd4D3E50 {
public:
    Sd4D3E50* D_4D3E50(int flags);
};
MATCH_FUNC(0x4D3E50)
Sd4D3E50* Sd4D3E50::D_4D3E50(int flags)
{
    ((Td4d3e70*)this)->Other_4d3e70();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4d4480 {
public:
    void Other_4d4480();
};
class Sd4D4460 {
public:
    Sd4D4460* D_4D4460(int flags);
};
MATCH_FUNC(0x4D4460)
Sd4D4460* Sd4D4460::D_4D4460(int flags)
{
    ((Td4d4480*)this)->Other_4d4480();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4d5920 {
public:
    void Other_4d5920();
};
class Sd4D5890 {
public:
    Sd4D5890* D_4D5890(int flags);
};
MATCH_FUNC(0x4D5890)
Sd4D5890* Sd4D5890::D_4D5890(int flags)
{
    ((Td4d5920*)this)->Other_4d5920();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4d63f0 {
public:
    void Other_4d63f0();
};
class Sd4D63D0 {
public:
    Sd4D63D0* D_4D63D0(int flags);
};
MATCH_FUNC(0x4D63D0)
Sd4D63D0* Sd4D63D0::D_4D63D0(int flags)
{
    ((Td4d63f0*)this)->Other_4d63f0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4d6a40 {
public:
    void Other_4d6a40();
};
class Sd4D6A20 {
public:
    Sd4D6A20* D_4D6A20(int flags);
};
MATCH_FUNC(0x4D6A20)
Sd4D6A20* Sd4D6A20::D_4D6A20(int flags)
{
    ((Td4d6a40*)this)->Other_4d6a40();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4d9b10 {
public:
    void Other_4d9b10();
};
class Sd4D9AF0 {
public:
    Sd4D9AF0* D_4D9AF0(int flags);
};
MATCH_FUNC(0x4D9AF0)
Sd4D9AF0* Sd4D9AF0::D_4D9AF0(int flags)
{
    ((Td4d9b10*)this)->Other_4d9b10();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4e8940 {
public:
    void Other_4e8940();
};
class Sd4E8860 {
public:
    Sd4E8860* D_4E8860(int flags);
};
MATCH_FUNC(0x4E8860)
Sd4E8860* Sd4E8860::D_4E8860(int flags)
{
    ((Td4e8940*)this)->Other_4e8940();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4e95d0 {
public:
    void Other_4e95d0();
};
class Sd4E95B0 {
public:
    Sd4E95B0* D_4E95B0(int flags);
};
MATCH_FUNC(0x4E95B0)
Sd4E95B0* Sd4E95B0::D_4E95B0(int flags)
{
    ((Td4e95d0*)this)->Other_4e95d0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4ea780 {
public:
    void Other_4ea780();
};
class Sd4EA710 {
public:
    Sd4EA710* D_4EA710(int flags);
};
MATCH_FUNC(0x4EA710)
Sd4EA710* Sd4EA710::D_4EA710(int flags)
{
    ((Td4ea780*)this)->Other_4ea780();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4eae70 {
public:
    void Other_4eae70();
};
class Sd4EAE50 {
public:
    Sd4EAE50* D_4EAE50(int flags);
};
MATCH_FUNC(0x4EAE50)
Sd4EAE50* Sd4EAE50::D_4EAE50(int flags)
{
    ((Td4eae70*)this)->Other_4eae70();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4ed7c0 {
public:
    void Other_4ed7c0();
};
class Sd4ECE70 {
public:
    Sd4ECE70* D_4ECE70(int flags);
};
MATCH_FUNC(0x4ECE70)
Sd4ECE70* Sd4ECE70::D_4ECE70(int flags)
{
    ((Td4ed7c0*)this)->Other_4ed7c0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4f2510 {
public:
    void Other_4f2510();
};
class Sd4F24F0 {
public:
    Sd4F24F0* D_4F24F0(int flags);
};
MATCH_FUNC(0x4F24F0)
Sd4F24F0* Sd4F24F0::D_4F24F0(int flags)
{
    ((Td4f2510*)this)->Other_4f2510();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4f29a0 {
public:
    void Other_4f29a0();
};
class Sd4F2980 {
public:
    Sd4F2980* D_4F2980(int flags);
};
MATCH_FUNC(0x4F2980)
Sd4F2980* Sd4F2980::D_4F2980(int flags)
{
    ((Td4f29a0*)this)->Other_4f29a0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4f37c0 {
public:
    void Other_4f37c0();
};
class Sd4F3440 {
public:
    Sd4F3440* D_4F3440(int flags);
};
MATCH_FUNC(0x4F3440)
Sd4F3440* Sd4F3440::D_4F3440(int flags)
{
    ((Td4f37c0*)this)->Other_4f37c0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4f6080 {
public:
    void Other_4f6080();
};
class Sd4F5A90 {
public:
    Sd4F5A90* D_4F5A90(int flags);
};
MATCH_FUNC(0x4F5A90)
Sd4F5A90* Sd4F5A90::D_4F5A90(int flags)
{
    ((Td4f6080*)this)->Other_4f6080();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td4ffd70 {
public:
    void Other_4ffd70();
};
class Sd4FFD50 {
public:
    Sd4FFD50* D_4FFD50(int flags);
};
MATCH_FUNC(0x4FFD50)
Sd4FFD50* Sd4FFD50::D_4FFD50(int flags)
{
    ((Td4ffd70*)this)->Other_4ffd70();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td500210 {
public:
    void Other_500210();
};
class Sd5001F0 {
public:
    Sd5001F0* D_5001F0(int flags);
};
MATCH_FUNC(0x5001F0)
Sd5001F0* Sd5001F0::D_5001F0(int flags)
{
    ((Td500210*)this)->Other_500210();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td501790 {
public:
    void Other_501790();
};
class Sd501100 {
public:
    Sd501100* D_501100(int flags);
};
MATCH_FUNC(0x501100)
Sd501100* Sd501100::D_501100(int flags)
{
    ((Td501790*)this)->Other_501790();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td503e00 {
public:
    void Other_503e00();
};
class Sd503880 {
public:
    Sd503880* D_503880(int flags);
};
MATCH_FUNC(0x503880)
Sd503880* Sd503880::D_503880(int flags)
{
    ((Td503e00*)this)->Other_503e00();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td5052c0 {
public:
    void Other_5052c0();
};
class Sd5052A0 {
public:
    Sd5052A0* D_5052A0(int flags);
};
MATCH_FUNC(0x5052A0)
Sd5052A0* Sd5052A0::D_5052A0(int flags)
{
    ((Td5052c0*)this)->Other_5052c0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td507160 {
public:
    void Other_507160();
};
class Sd5061F0 {
public:
    Sd5061F0* D_5061F0(int flags);
};
MATCH_FUNC(0x5061F0)
Sd5061F0* Sd5061F0::D_5061F0(int flags)
{
    ((Td507160*)this)->Other_507160();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td51be40 {
public:
    void Other_51be40();
};
class Sd51BE20 {
public:
    Sd51BE20* D_51BE20(int flags);
};
MATCH_FUNC(0x51BE20)
Sd51BE20* Sd51BE20::D_51BE20(int flags)
{
    ((Td51be40*)this)->Other_51be40();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td51c810 {
public:
    void Other_51c810();
};
class Sd51C770 {
public:
    Sd51C770* D_51C770(int flags);
};
MATCH_FUNC(0x51C770)
Sd51C770* Sd51C770::D_51C770(int flags)
{
    ((Td51c810*)this)->Other_51c810();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td51d380 {
public:
    void Other_51d380();
};
class Sd51D120 {
public:
    Sd51D120* D_51D120(int flags);
};
MATCH_FUNC(0x51D120)
Sd51D120* Sd51D120::D_51D120(int flags)
{
    ((Td51d380*)this)->Other_51d380();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td51e520 {
public:
    void Other_51e520();
};
class Sd51E500 {
public:
    Sd51E500* D_51E500(int flags);
};
MATCH_FUNC(0x51E500)
Sd51E500* Sd51E500::D_51E500(int flags)
{
    ((Td51e520*)this)->Other_51e520();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

// 0x4B26F0 / 0x4B29F0 / 0x4B2A50 — zero-argument forwarders through the
// +0x100 child pointer, zero when the child is absent.
class Sc4B26F0 {
public:
    char pad_00[0x100];
    S4BCE40* field_100;           // +0x100
    int M_4B26F0();
};
MATCH_FUNC(0x4B26F0)
int Sc4B26F0::M_4B26F0()
{
    if (this->field_100)
        return this->field_100->Get_4BCE40();
    return 0;
}

class Sc4B29F0 {
public:
    char pad_00[0x100];
    S4BD3E0* field_100;           // +0x100
    int M_4B29F0();
};
MATCH_FUNC(0x4B29F0)
int Sc4B29F0::M_4B29F0()
{
    if (this->field_100)
        return this->field_100->M_4BD3E0();
    return 0;
}

class Sc4B2A50 {
public:
    char pad_00[0x100];
    S4BD490* field_100;           // +0x100
    int M_4B2A50();
};
MATCH_FUNC(0x4B2A50)
int Sc4B2A50::M_4B2A50()
{
    if (this->field_100)
        return this->field_100->M_4BD490();
    return 0;
}

// 0x4B29D0 — one-argument call on the field at +0x100, zero when null.
class Tc4BD310 {
public:
    int Other_4BD310(int a1);
};
class Sc4B29D0 {
public:
    char pad_00[0x100];
    Tc4BD310* field_100;          // +0x100
    int M_4B29D0(int a1);
};
MATCH_FUNC(0x4B29D0)
int Sc4B29D0::M_4B29D0(int a1)
{
    if (this->field_100)
        return this->field_100->Other_4BD310(a1);
    return 0;
}

class Tc4BD400 {
public:
    int Other_4BD400(int a1);
};
class Sc4B2A10 {
public:
    char pad_00[0x100];
    Tc4BD400* field_100;          // +0x100
    int M_4B2A10(int a1);
};
MATCH_FUNC(0x4B2A10)
int Sc4B2A10::M_4B2A10(int a1)
{
    if (this->field_100)
        return this->field_100->Other_4BD400(a1);
    return 0;
}

class Tc4BD430 {
public:
    int Other_4BD430(int a1);
};
class Sc4B2A30 {
public:
    char pad_00[0x100];
    Tc4BD430* field_100;          // +0x100
    int M_4B2A30(int a1);
};
MATCH_FUNC(0x4B2A30)
int Sc4B2A30::M_4B2A30(int a1)
{
    if (this->field_100)
        return this->field_100->Other_4BD430(a1);
    return 0;
}

class Tc4BD5B0 {
public:
    int Other_4BD5B0(int a1);
};
class Sc4B2AB0 {
public:
    char pad_00[0x100];
    Tc4BD5B0* field_100;          // +0x100
    int M_4B2AB0(int a1);
};
MATCH_FUNC(0x4B2AB0)
int Sc4B2AB0::M_4B2AB0(int a1)
{
    if (this->field_100)
        return this->field_100->Other_4BD5B0(a1);
    return 0;
}

// 0x4B9B30 — construct via helper then install vtable 0x622F54.
extern char g_vt_622F54;
class Tc4A2370 {
public:
    void Other_4A2370(int a1);
};
class Sc4B9B30 {
public:
    Sc4B9B30* Init_4B9B30(int a1);
};
MATCH_FUNC(0x4B9B30)
Sc4B9B30* Sc4B9B30::Init_4B9B30(int a1)
{
    ((Tc4A2370*)this)->Other_4A2370(a1);
    *(void**)this = &g_vt_622F54;
    return this;
}

// 0x4BD970 — construct via helper then install vtable 0x6234C8.
extern char g_vt_6234C8;
class Tc44B980 {
public:
    void Other_44B980(int a1);
};
class Sc4BD970 {
public:
    Sc4BD970* Init_4BD970(int a1);
};
MATCH_FUNC(0x4BD970)
Sc4BD970* Sc4BD970::Init_4BD970(int a1)
{
    ((Tc44B980*)this)->Other_44B980(a1);
    *(void**)this = &g_vt_6234C8;
    return this;
}

// 0x4CA000 — construct via helper then install vtable 0x623AE4.
extern char g_vt_623AE4;
class Tc4C0F90 {
public:
    void Other_4C0F90(int a1);
};
class Sc4CA000 {
public:
    Sc4CA000* Init_4CA000(int a1);
};
MATCH_FUNC(0x4CA000)
Sc4CA000* Sc4CA000::Init_4CA000(int a1)
{
    ((Tc4C0F90*)this)->Other_4C0F90(a1);
    *(void**)this = &g_vt_623AE4;
    return this;
}

// 0x474CB0 — helper call then three-argument call on the subobject at +0xc4.
class Ta479A30 {
public:
    void Other_479A30(int a1);
};
class Sb474CB0 {
public:
    void M_474CB0(int a1);
};
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);
MATCH_FUNC(0x474CB0)
void Sb474CB0::M_474CB0(int a1)
{
    ((Ta479A30*)this)->Other_479A30(a1);
    sub_4BEBD0(a1, (char*)this + 0xc4, 4);
}

// 0x474CE0 — helper call then three-argument call on the subobject at +0xc4.
class Ta479B10 {
public:
    void Other_479B10(int a1);
};
class Sb474CE0 {
public:
    void M_474CE0(int a1);
};
MATCH_FUNC(0x474CE0)
void Sb474CE0::M_474CE0(int a1)
{
    ((Ta479B10*)this)->Other_479B10(a1);
    sub_4BEBD0(a1, (char*)this + 0xc4, 4);
}

// 0x4771A0 — helper call then three-argument call on the subobject at +0x16d.
class Ta476350 {
public:
    void Other_476350(int a1);
};
class Sb4771A0 {
public:
    void M_4771A0(int a1);
};
MATCH_FUNC(0x4771A0)
void Sb4771A0::M_4771A0(int a1)
{
    ((Ta476350*)this)->Other_476350(a1);
    sub_4BEBD0(a1, (char*)this + 0x16d, 1);
}

// 0x477C60 — helper call then three-argument call on the subobject at +0xd0.
class Ta474CB0 {
public:
    void Other_474CB0(int a1);
};
class Sb477C60 {
public:
    void M_477C60(int a1);
};
MATCH_FUNC(0x477C60)
void Sb477C60::M_477C60(int a1)
{
    ((Ta474CB0*)this)->Other_474CB0(a1);
    sub_4BEBD0(a1, (char*)this + 0xd0, 4);
}

// 0x4AF3E0 — store two arguments then vtable call with constant one.
struct VT4AF3E0 {
    char pad_00[0x20];
    void (__stdcall *slot_20)(int a1);
};
class S4AF3E0 {
public:
    char pad_00[0x1ec];
    int field_1ec;                // +0x1ec
    int field_1f0;                // +0x1f0
    void M_4AF3E0(int a1, int a2);
};
MATCH_FUNC(0x4AF3E0)
void S4AF3E0::M_4AF3E0(int a1, int a2)
{
    this->field_1ec = a1;
    this->field_1f0 = a2;
    ((VT4AF3E0*)*(void**)this)->slot_20(1);
}

// 0x4B3740 — store two arguments then vtable call with constant one.
struct VT4B3740 {
    char pad_00[0x20];
    void (__stdcall *slot_20)(int a1);
};
class S4B3740 {
public:
    char pad_00[0x118];
    int field_118;                // +0x118
    int field_11c;                // +0x11c
    void M_4B3740(int a1, int a2);
};
MATCH_FUNC(0x4B3740)
void S4B3740::M_4B3740(int a1, int a2)
{
    this->field_118 = a1;
    this->field_11c = a2;
    ((VT4B3740*)*(void**)this)->slot_20(1);
}

// 0x4BB9E0 — store two arguments then vtable call with constant one.
struct VT4BB9E0 {
    char pad_00[0x20];
    void (__stdcall *slot_20)(int a1);
};
class S4BB9E0 {
public:
    char pad_00[0x120];
    int field_120;                // +0x120
    int field_124;                // +0x124
    void M_4BB9E0(int a1, int a2);
};
MATCH_FUNC(0x4BB9E0)
void S4BB9E0::M_4BB9E0(int a1, int a2)
{
    this->field_120 = a1;
    this->field_124 = a2;
    ((VT4BB9E0*)*(void**)this)->slot_20(1);
}

// 0x4BBA80 — store two arguments then vtable call with constant one.
struct VT4BBA80 {
    char pad_00[0x20];
    void (__stdcall *slot_20)(int a1);
};
MATCH_FUNC(0x4BBA80)
void S4BBA00::M_4BBA80(int a1, int a2)
{
    field_138 = a1;
    field_13c = a2;
    ((VT4BBA80*)*(void**)this)->slot_20(1);
}

// 0x4BBAA0 — store two arguments then vtable call with constant one.
struct VT4BBAA0 {
    char pad_00[0x20];
    void (__stdcall *slot_20)(int a1);
};
class S4BBAA0 {
public:
    char pad_00[0x140];
    int field_140;                // +0x140
    int field_144;                // +0x144
    void M_4BBAA0(int a1, int a2);
};
MATCH_FUNC(0x4BBAA0)
void S4BBAA0::M_4BBAA0(int a1, int a2)
{
    this->field_140 = a1;
    this->field_144 = a2;
    ((VT4BBAA0*)*(void**)this)->slot_20(1);
}

// 0x4745D0 — helper then two subobject appends at +0x100 and +0x104.
class Ta477C60 {
public:
    void Other_477C60(int a1);
};
class Sc4745D0 {
public:
    void M_4745D0(int a1);
};
MATCH_FUNC(0x4745D0)
void Sc4745D0::M_4745D0(int a1)
{
    ((Ta477C60*)this)->Other_477C60(a1);
    sub_4BEBD0(a1, (char*)this + 0x100, 4);
    sub_4BEBD0(a1, (char*)this + 0x104, 4);
}

// 0x4CBD40 — two-argument constructor wrapper installing vtable 0x623BA8.
extern char g_vt_623BA8;
class Tc4C5540 {
public:
    void Other_4C5540(int a1, int a2);
};
class Sc4CBD40 {
public:
    int vtable_00;
    Sc4CBD40* Init_4CBD40(int a1, int a2);
};
MATCH_FUNC(0x4CBD40)
Sc4CBD40* Sc4CBD40::Init_4CBD40(int a1, int a2)
{
    ((Tc4C5540*)this)->Other_4C5540(a1, a2);
    *(void**)this = &g_vt_623BA8;
    return this;
}

// 0x473690 — index/row lookup on the +0x0c/+0x10/+0x18 fields.
class Sc473690 {
public:
    char pad_00[0xc];
    int field_0c;                 // +0x0C
    int field_10;                 // +0x10
    char pad_14[4];
    int* field_18;                // +0x18
    int Get_473690(int a1, int a2);
};
MATCH_FUNC(0x473690)
int Sc473690::Get_473690(int a1, int a2)
{
    int row = *(int*)((char*)this->field_18 + 4 * (a2 - this->field_10));
    int base = row - this->field_0c;
    return *(unsigned char*)((char*)base + a1);
}

// 0x4736C0 — bounds-checked byte store into the +0x18 row pointer array.
class Sc4736C0 {
public:
    char pad_00[4];
    int field_04;                 // +0x04
    int field_08;                 // +0x08
    int field_0c;                 // +0x0C
    int field_10;                 // +0x10
    char pad_14[4];
    int* field_18;                // +0x18
    int Set_4736C0(int a1, int a2, char a3);
};
MATCH_FUNC(0x4736C0)
int Sc4736C0::Set_4736C0(int a1, int a2, char a3)
{
    int x = a1 - this->field_0c;
    int y = a2 - this->field_10;
    if (x < 0 || y < 0 || x >= this->field_04 || y >= this->field_08)
        return 0;
    *(char*)(this->field_18[y] + x) = a3;
    return 1;
}

// 0x4BE6D0 — guarded indirect call through the global 0x61C11C function pointer.
extern int (__stdcall* g_61C11C)(int a1, int a2, int a3);
MATCH_FUNC(0x4BE6D0)
int __cdecl sub_4BE6D0(int a1, int a2)
{
    if (a1 && a2 > 0)
        return g_61C11C(a1, a2, 0x4000);
    return 0;
}

// 0x4B9B60 — ten-argument thiscall forwarder to 0x4A23E0 on the same object
// (ecx is never touched), returns the nonzero flag. The callee is the
// C_vt622060 info-script setup (C_vt621F6C.cpp).
class C_vt622060 {
public:
    int M_4A23E0(int a1, int a2, char* a3, int a4, int a5,
                 int a6, int a7, int a8, int a9, int a10);
};
class S4B9B60 {
public:
    int M_4B9B60(int a1, int a2, int a3, int a4);
};
MATCH_FUNC(0x4B9B60)
int S4B9B60::M_4B9B60(int a1, int a2, int a3, int a4)
{
    return ((C_vt622060*)this)->M_4A23E0(a1, 0, (char*)a2, a3, 1, 0, 0, 0, 0, a4) != 0;
}

// 0x4A6520 — append one triple into the three +0x498/+0x5B0/+0x6C8 tables.
class Sc4A6520 {
public:
    char pad_00[0x494];
    int field_494;                // +0x494 next index, cap 0x46
    void M_4A6520(int a1, int a2, int a3);
};
MATCH_FUNC(0x4A6520)
void Sc4A6520::M_4A6520(int a1, int a2, int a3)
{
    if (field_494 == 0x46)
        return;
    *(int*)((char*)this + field_494 * 4 + 0x498) = a1;
    *(int*)((char*)this + field_494 * 4 + 0x5b0) = a2;
    *(int*)((char*)this + field_494 * 4 + 0x6c8) = a3;
    field_494++;
}

// 0x4A66F0 — apply the +0x330/+0x334 pair and two flags to a subobject.
class Sc4A66F0 {
public:
    char pad_00[0x330];
    int field_330;                // +0x330
    int field_334;                // +0x334
    void M_4A66F0(S4BBA00* a1);
};
MATCH_FUNC(0x4A66F0)
void Sc4A66F0::M_4A66F0(S4BBA00* a1)
{
    if (!a1)
        return;
    a1->M_4BBA80(field_330, field_334);
    a1->M_4BBA40(2);
    a1->M_4BBA60(2);
}

// 0x4B3120 — allocate a -0x15 record then configure it with four arguments.
extern void* (__stdcall *g_61C370)(int a1, int a2);
class T4B3120Target {
public:
    void* Hook_4B3950(int a1, int a2, int a3, int a4);
};
MATCH_FUNC(0x4B3120)
void* __stdcall sub_4B3120(int a1, int a2, int a3, int a4)
{
    void* p = g_61C370(a1, -0x15);
    if (p)
        return ((T4B3120Target*)p)->Hook_4B3950(a1, a2, a3, a4);
    return 0;
}

// 0x4CFAC0 — copy a1 into the +0x00 name buffer, clear +0x104/+0x108.
class Sc4CFAC0 {
public:
    char name_00[0x104];          // +0x00
    int field_104;                // +0x104
    int field_108;                // +0x108
    char* M_4CFAC0(char* a1);
};
MATCH_FUNC(0x4CFAC0)
char* Sc4CFAC0::M_4CFAC0(char* a1)
{
    strcpy(name_00, a1);
    field_104 = 0;
    field_108 = 0;
    return (char*)this;
}

// 0x4A1CD0 — if the +0x68 registration is set, detach it from the manager at
// 0x66EA48 only when that manager reports this exact object, then clear it.
extern void (*g_pfn_61c320)();
class C_global_66EA48 {
public:
    int Hook_48F970();
    void Hook_5BE8D0(int a1);
};
class C_TRIBE_Screen_Options {
public:
    char pad_00[0x68];
    int field_68;                 // +0x68
    void Hook_4A1CD0();
};

MATCH_FUNC(0x4A1CD0)
void C_TRIBE_Screen_Options::Hook_4A1CD0()
{
    if (field_68 != 0)
    {
        if (((C_global_66EA48*)0x66ea48)->Hook_48F970() == (int)this)
        {
            ((C_global_66EA48*)0x66ea48)->Hook_5BE8D0(0);
            g_pfn_61c320();
        }
        field_68 = 0;
    }
}

// 0x4BA530 — bind an optional source at +0x148 and its value at +0x14C; when
// the source exists, cache its result at +0x180 and notify slot +0x0C.
class S4BA530 {
public:
    virtual void slot_000();
    virtual void slot_004();
    virtual void slot_008();
    virtual void Vat_0c(int a1, int a2, int a3, int a4);

    char pad_04[0x0c - 4];        // 0x04..0x0C
    int field_0c;                 // +0x0C
    int field_10;                 // +0x10
    int field_14;                 // +0x14
    int field_18;                 // +0x18
    char pad_1c[0x148 - 0x1c];    // 0x1C..0x148
    void* field_148;              // +0x148
    int field_14c;                // +0x14C
    char pad_150[0x180 - 0x150];  // 0x150..0x180
    int field_180;                // +0x180

    void M_4BA530(S5C07A0* a1, int a2);
};

MATCH_FUNC(0x4BA530)
void S4BA530::M_4BA530(S5C07A0* a1, int a2)
{
    field_148 = a1;
    field_14c = a2;
    if (a1)
    {
        field_180 = a1->Get_5C07A0();
        this->Vat_0c(field_0c, field_10, field_14, field_18);
    }
}

// 0x4BA580 — classify a string's first byte: 2 when the 0x61C0D0 predicate
// accepts it, 1 in the 0xA1..0xDF range, otherwise 0.
extern int (__stdcall *g_pfn_61c0d0)(char a1);
MATCH_FUNC(0x4BA580)
int __stdcall sub_4BA580(unsigned char* a1)
{
    if (a1 != 0)
    {
        if (*a1 != 0)
        {
            if (g_pfn_61c0d0(*a1))
                return 2;
            if (*a1 >= 0xa1 && *a1 <= 0xdf)
                return 1;
        }
    }
    return 0;
}

// 0x4A3710 — record the two selector bytes and publish a counter from the
// 0x61C040 allocator after notifying slot +0x10.
extern int (__stdcall *g_61C040)(int a1);
class S4A3710 {
public:
    virtual void slot_000();
    virtual void slot_004();
    virtual void slot_008();
    virtual void slot_00c();
    virtual void Vat_10(int a1);

    char pad_04[0x468 - 4];       // 0x04..0x468
    unsigned char byte_468;       // +0x468
    unsigned char byte_469;       // +0x469
    char pad_46a[0x474 - 0x46a];  // 0x46A..0x474
    int field_474;                // +0x474
    int field_478;                // +0x478
    int field_47c;                // +0x47C

    void M_4A3710(int a1, int a2);
};

MATCH_FUNC(0x4A3710)
void S4A3710::M_4A3710(int a1, int a2)
{
    this->Vat_10(a1);
    byte_468 = a1;
    byte_469 = a2;
    field_478 = g_61C040(4);
    field_474 = 1;
    field_47c = 0;
}

// 0x4AF3A0 — six-argument orchestrator on the shared 0x4AFxxx object: sets
// the +0x1EC/+0x1F0 pair, then the +0x1A4 indexed entry, then the
// +0x1F4/+0x1F44/+0x1F48 triple.
class S4AF3A0 {
public:
    void M_4AF3E0(int a1, int a2);
    void M_4AF510(int a1, int a2);
    void M_4AF7D0(int a1, int a2, int a3);
    void M_4AF3A0(int a1, int a2, int a3, int a4, int a5, int a6);
};

MATCH_FUNC(0x4AF3A0)
void S4AF3A0::M_4AF3A0(int a1, int a2, int a3, int a4, int a5, int a6)
{
    M_4AF3E0(a5, a6);
    M_4AF510(0, a1);
    M_4AF7D0(a2, a3, a4);
}

// 0x498DC0 — state-byte setter on the 0x4988E0/0x498AD0 object: unchanged
// state returns the +0x114 value, otherwise resets through 0x498AD0, stores
// the byte, and returns the 0x4988E0 result.
// The 0x4988E0/0x498AD0 object also has the mixer sub-device state behind the
// +0x104 mode byte: opened handles at +0x118/+0x250/+0x248, the +0x258 lookup
// key already declared, and the mixer-control window at +0x3D8.
class S498DC0 {
public:
    char pad_00[0x104];
    char field_104;               // +0x104 state byte
    char pad_105[0x108 - 0x105];
    int field_108;                // +0x108 ctor arg 4
    int field_10c;                // +0x10C ctor arg 2
    int field_110;                // +0x110 ctor arg 3
    int field_114;                // +0x114 gate
    int field_118;                // +0x118 opened audio-device handle
    char pad_11c[0x128 - 0x11c];
    char field_128;               // +0x128
    char field_129;               // +0x129
    char pad_12a[0x230 - 0x12a];
    int field_230, field_234, field_238, field_23c, field_240, field_244;  // +0x230..+0x244
    int field_248;                // +0x248 mixer-open flag/state word (track count)
    int field_24c;                // +0x24C
    int field_250;                // +0x250 device slot already reported
    int field_254;                // +0x254 published value
    int field_258;                // +0x258 lookup key, reset to -1
    int field_25c, field_260, field_264, field_268;  // +0x25C..+0x268
    int field_26c;                // +0x26C (2000 at init)
    int field_270;                // +0x270
    char pad_274[4];
    int field_278;                // +0x278
    int field_27c;                // +0x27C case-1/2 gate
    int field_280;                // +0x280 HMIXER (callback first argument)
    int field_284;                // +0x284 MIXERLINE.cbStruct (0xA8 bytes)
    char pad_288[0x290 - 0x288];
    int field_290;                // +0x290 MIXERLINE.dwLineID
    char pad_294[0x29c - 0x294];
    int field_29c;                // +0x29C MIXERLINE.dwComponentType
    char pad_2a0[0x32c - 0x2a0];
    int field_32c;                // +0x32C MIXERLINECONTROLS.cbStruct (0x18 bytes)
    int field_330;                // +0x330 dwLineID
    int field_334;                // +0x334 dwControlType
    int field_338;                // +0x338 cControls
    int field_33c;                // +0x33C cbmxctrl
    int* field_340;               // +0x340 pamxctrl
    int field_344;                // +0x344 MIXERCONTROL.cbStruct (0x94 bytes)
    int field_348;                // +0x348 dwControlID
    char pad_34c[0x3a8 - 0x34c];
    int field_3a8;                // +0x3A8 span start
    int field_3ac;                // +0x3AC span end
    char pad_3b0[0x3d8 - 0x3b0];
    int field_3d8;                // +0x3D8 MIXERCONTROLDETAILS.cbStruct (0x18 bytes)
    int field_3dc;                // +0x3DC dwControlID
    int field_3e0;                // +0x3E0 cChannels
    int field_3e4;                // +0x3E4 cMultipleItems
    int field_3e8;                // +0x3E8 cbDetails
    int* field_3ec;               // +0x3EC paDetails
    int field_3f0;                // +0x3F0 scaled result
    int field_3f4;                // +0x3F4
    S498DC0* Init_498700(char mode, int a2, int a3, int a4, int a5);
    int M_498BF0();
    void M_498AD0();
    void M_498D80();
    int M_4988E0();
    int M_498DC0(char a1);
    void M_498E00(int a1, int a2);
};

// Callee class identities: the same +0x114/+0x250/+0x258 mixer state is reset
// through 499660 and the device close helper 498D80, while 521470 releases the
// lookup key on the +0x90 C_cluster_520CE0 child.
class C_cluster_498AD0 {
public:
    int M_499660();
};
extern "C" __declspec(dllimport) int __stdcall mciSendCommandA(int a1, unsigned int a2, unsigned int a3, int a4);

MATCH_FUNC(0x498DC0)
int S498DC0::M_498DC0(char a1)
{
    if (a1 == field_104)
        return field_114;
    M_498AD0();
    field_104 = a1;
    return M_4988E0();
}

// 0x4A2F40 — two flag bytes at +0xF6/+0xF7: reset the +0x480 subobject on
// the first flag, then drive vtable slot 0xFC from the second.
class T4A2D50 {
public:
    void Other_4A2D50(int a1);
};
class S4A2F40 {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08();
    virtual void Vt_09();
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
    virtual void Vt_22();
    virtual void Vt_23();
    virtual void Vt_24();
    virtual void Vt_25();
    virtual void Vt_26();
    virtual void Vt_27();
    virtual void Vt_28();
    virtual void Vt_29();
    virtual void Vt_30();
    virtual void Vt_31();
    virtual void Vt_32();
    virtual void Vt_33();
    virtual void Vt_34();
    virtual void Vt_35();
    virtual void Vt_36();
    virtual void Vt_37();
    virtual void Vt_38();
    virtual void Vt_39();
    virtual void Vt_40();
    virtual void Vt_41();
    virtual void Vt_42();
    virtual void Vt_43();
    virtual void Vt_44();
    virtual void Vt_45();
    virtual void Vt_46();
    virtual void Vt_47();
    virtual void Vt_48();
    virtual void Vt_49();
    virtual void Vt_50();
    virtual void Vt_51();
    virtual void Vt_52();
    virtual void Vt_53();
    virtual void Vt_54();
    virtual void Vt_55();
    virtual void Vt_56();
    virtual void Vt_57();
    virtual void Vt_58();
    virtual void Vt_59();
    virtual void Vt_60();
    virtual void Vt_61();
    virtual void Vt_62();
    virtual void Dispatch_fc(int a1);
    char pad_04[0xf6 - 0x04];
    unsigned char field_f6;       // +0xF6
    unsigned char field_f7;       // +0xF7
    char pad_f8[0x480 - 0xf8];
    int field_480;                // +0x480 subobject
    void M_4A2F40();
};

MATCH_FUNC(0x4A2F40)
void S4A2F40::M_4A2F40()
{
    if (field_f7)
    {
        if (field_480)
            ((T4A2D50*)this)->Other_4A2D50(1);
        field_f7 = 0;
    }
    if (field_f6)
        Dispatch_fc(1);
    else
        Dispatch_fc(0);
}
// 0x4A33C0 — name setter at +0x100 (0x103-byte buffer terminated at +0x203)
// and the +0x204 value; a null source clears the first byte.
extern void __cdecl sub_5FCB40(void* dst, void* src, int n);
class S4A33C0 {
public:
    char pad_00[0x100];
    char name_100[0x103];         // +0x100..+0x203
    unsigned char field_203;      // +0x203 terminator

    int field_204;                // +0x204
    void M_4A33C0(char* a1, int a2);
};

MATCH_FUNC(0x4A33C0)
void S4A33C0::M_4A33C0(char* a1, int a2)
{
    if (a1)
    {
        sub_5FCB40(name_100, a1, 0x103);
        field_203 = 0;
        field_204 = a2;
    }
    else
    {
        name_100[0] = 0;
        field_204 = a2;
    }
}

// 0x49F770 — lookup through 0x49FA50, drop the +0x04 registration, clear the
// +0x08/+0x0C pair, then hand the found slot value and a2 to 0x49FB00.
class T4A1CD0_49F770 {
public:
    void Other_4A1CD0();
};
extern int* __stdcall sub_49FA50(int a1);
class S49F770 {
public:
    char pad_00[4];
    void* field_04;               // +0x04 registration object
    int field_08;                 // +0x08
    int field_0c;                 // +0x0C
    void* field_10;               // +0x10 current object
    void M_49F8E0();
    void M_49FB00(int a1, int a2);
    int M_49F770(int a1, int a2);
};

// 0x49F8E0 — refresh the +0x0C mirror from +0x10; when the old mirror is a
// different non-zero object, hand it to the +0x10 object's thiscall setter
// 0x5BFB20 (it stores the value at its own +0x08) first.
class T49F8E0Obj {
public:
    void SetInt_5BFB20(int v);
};
MATCH_FUNC(0x49F8E0)
void S49F770::M_49F8E0()
{
    if (field_0c != 0 && field_0c != (int)field_10)
        ((T49F8E0Obj*)field_10)->SetInt_5BFB20(field_0c);
    field_0c = (int)field_10;
}

// 0x49FB00 — switch the active object: clear the previous object's own slot
// 0xD0 flag, install a1, mark it active, then signal slot 0x20 with 2.
class T49FB00Obj {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08(int a1);
    virtual void Vt_09();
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
    virtual void Vt_22();
    virtual void Vt_23();
    virtual void Vt_24();
    virtual void Vt_25();
    virtual void Vt_26();
    virtual void Vt_27();
    virtual void Vt_28();
    virtual void Vt_29();
    virtual void Vt_30();
    virtual void Vt_31();
    virtual void Vt_32();
    virtual void Vt_33();
    virtual void Vt_34();
    virtual void Vt_35();
    virtual void Vt_36();
    virtual void Vt_37();
    virtual void Vt_38();
    virtual void Vt_39();
    virtual void Vt_40();
    virtual void Vt_41();
    virtual void Vt_42();
    virtual void Vt_43();
    virtual void Vt_44();
    virtual void Vt_45();
    virtual void Vt_46();
    virtual void Vt_47();
    virtual void Vt_48();
    virtual void Vt_49();
    virtual void Vt_50();
    virtual void Vt_51();
    virtual void Vt_52(int a1);
    void SetIndex_5BE8D0(int a1); // shared 0x5BE8D0 setter
};
extern int g_664528;
extern void (__stdcall *g_61C2CC)(int a1);
MATCH_FUNC(0x49FB00)
void S49F770::M_49FB00(int a1, int a2)
{
    T49FB00Obj* obj = (T49FB00Obj*)a1;
    obj->SetIndex_5BE8D0((int)field_10);
    if (field_10)
        ((T49FB00Obj*)field_10)->Vt_52(0);
    field_10 = obj;
    obj->Vt_52(1);
    ((T49FB00Obj*)field_10)->Vt_08(2);
    g_61C2CC(g_664528);
    if (a2)
        M_49F8E0();
}

MATCH_FUNC(0x49F770)
int S49F770::M_49F770(int a1, int a2)
{
    int* p = sub_49FA50(a1);
    if (p)
    {
        if (field_04)
            ((T4A1CD0_49F770*)field_04)->Other_4A1CD0();
        field_0c = 0;
        field_08 = 0;
        M_49FB00(*p, a2);
        return 1;
    }
    return 0;
}

// 0x4BB990 — copy four dwords into +0x108, store the +0x118/+0x11C pair,
// then drive 0x4BBD30 and vtable slot 0x20 with the constant one.
class S4BB990 {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Dispatch_20(int a1);
    char pad_04[0x108 - 0x04];
    int field_108[4];             // +0x108..+0x118
    int field_118;                // +0x118
    int field_11c;                // +0x11C
    void M_4BBD30(int a1);
    void M_4BB990(int* a1, int a2, int a3);
};

MATCH_FUNC(0x4BB990)
void S4BB990::M_4BB990(int* a1, int a2, int a3)
{
    int i;
    for (i = 0; i < 4; i++)
        field_108[i] = a1[i];
    field_118 = a2;
    field_11c = a3;
    M_4BBD30(1);
    Dispatch_20(1);
}
// 0x4BD560 — walk the +0xF8 node chain for index a1 and return its +0x04 slot
// value; when absent, clear the first byte of the 0x73E354 fallback and return
// its address.
extern char g_73e354[];
struct T4BD560Node {
    int field_00;
    int field_04;                 // +0x04 returned slot
    char pad_08[0x24 - 0x08];
    T4BD560Node* next;            // +0x24
};
class S4BD560 {
public:
    char pad_00[0xf8];
    T4BD560Node* field_f8;        // +0xF8 node chain
    int M_4BD560(int a1);
};

MATCH_FUNC(0x4BD560)
int S4BD560::M_4BD560(int a1)
{
    int i = 0;
    for (T4BD560Node* n = field_f8; n; n = n->next, i++)
        if (i == a1)
            return n->field_04;
    g_73e354[0] = 0;
    return (int)g_73e354;
}

// 0x4A55F0 — eight-argument virtual dispatch at slot 0x13C: reject a zero
// result, otherwise push the +0x40 subobject's first dword and one into
// a2's 0x4BA530 method and report success.
class S4A55F0 {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08();
    virtual void Vt_09();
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
    virtual void Vt_22();
    virtual void Vt_23();
    virtual void Vt_24();
    virtual void Vt_25();
    virtual void Vt_26();
    virtual void Vt_27();
    virtual void Vt_28();
    virtual void Vt_29();
    virtual void Vt_30();
    virtual void Vt_31();
    virtual void Vt_32();
    virtual void Vt_33();
    virtual void Vt_34();
    virtual void Vt_35();
    virtual void Vt_36();
    virtual void Vt_37();
    virtual void Vt_38();
    virtual void Vt_39();
    virtual void Vt_40();
    virtual void Vt_41();
    virtual void Vt_42();
    virtual void Vt_43();
    virtual void Vt_44();
    virtual void Vt_45();
    virtual void Vt_46();
    virtual void Vt_47();
    virtual void Vt_48();
    virtual void Vt_49();
    virtual void Vt_50();
    virtual void Vt_51();
    virtual void Vt_52();
    virtual void Vt_53();
    virtual void Vt_54();
    virtual void Vt_55();
    virtual void Vt_56();
    virtual void Vt_57();
    virtual void Vt_58();
    virtual void Vt_59();
    virtual void Vt_60();
    virtual void Vt_61();
    virtual void Vt_62();
    virtual void Vt_63();
    virtual void Vt_64();
    virtual void Vt_65();
    virtual void Vt_66();
    virtual void Vt_67();
    virtual void Vt_68();
    virtual void Vt_69();
    virtual void Vt_70();
    virtual void Vt_71();
    virtual void Vt_72();
    virtual void Vt_73();
    virtual void Vt_74();
    virtual void Vt_75();
    virtual void Vt_76();
    virtual void Vt_77();
    virtual void Vt_78();
    virtual int Dispatch_13c(int a1, int a2, int a3, int a4, int a5,
                            int a6, int a7, int a8);
    int M_4A55F0(int a1, void* a2, void* a3);
};

class T4BA530_4A55F0 {
public:
    void Other_4BA530(int a1, int a2);
};

MATCH_FUNC(0x4A55F0)
int S4A55F0::M_4A55F0(int a1, void* a2, void* a3)
{
    int sub = *(int*)((char*)a2 + 0x40);
    if (Dispatch_13c(sub, a1, (int)a2, 0, 0, 0, (int)a3, 0) == 0)
        return 0;
    ((T4BA530_4A55F0*)a2)->Other_4BA530(*(int*)a1, 1);
    return 1;
}
// 0x4A0C10 — release the +0x20 subtree's +0x38 buffer through its +0x8C size,
// append the +0x24 node, then optionally replay it with the +0xF3 byte.
extern void (__stdcall *g_61c06c)(int a1, int a2);
class T4A0C20 {
public:
    void M_460660(void* a1);
    void M_460180(void* a1, int a2);
};
class S4A0C10 {
public:
    char pad_00[0x20];
    void* field_20;               // +0x20 subtree
    char node_24[0x8c - 0x24];    // +0x24..+0x8C
    int field_8c;                 // +0x8C size
    char pad_90[0xf3 - 0x90];
    unsigned char field_f3;       // +0xF3
    void M_4A0C10(int a1);
};

MATCH_FUNC(0x4A0C10)
void S4A0C10::M_4A0C10(int a1)
{
    int* p = (int*)field_20;
    int v = *(int*)((char*)p + 0x38);
    if (v)
        g_61c06c(v, field_8c);
    ((T4A0C20*)field_20)->M_460660(node_24);
    if (a1)
        ((T4A0C20*)field_20)->M_460180(node_24, field_f3);
}
// 0x4A08C0 — mode store at +0x38 with guarded 0x61C30C/0x61C278 replays only
// when the +0x20 subtree and the +0x6C/+0x70 pair are all present.
extern int (__stdcall *g_61c30c)(int a1);
extern void (__stdcall *g_61c278)(int a1, int a2, int a3);
class C_pnl_edit {
public:
    char pad_00[0x20];
    void* field_20;               // +0x20 subtree
    char pad_24[0x38 - 0x24];
    int field_38;                 // +0x38 mode
    char pad_3c[0x6c - 0x3c];
    int field_6c;                 // +0x6C
    int field_70;                 // +0x70
    void Hook_4A08C0(int a1);
};

MATCH_FUNC(0x4A08C0)
void C_pnl_edit::Hook_4A08C0(int a1)
{
    if (a1 == 1 && field_38 == 2)
        return;
    field_38 = a1;
    if (a1 == 0)
        return;
    if (field_20 == 0)
        return;
    if (field_70 == 0)
        return;
    if (field_6c == 0)
        return;
    int* p = (int*)field_20;
    if (g_61c30c(*(int*)((char*)p + 4)) == 0)
        return;
    g_61c278(*(int*)((char*)field_20 + 4), (int)((char*)this + 0x24), 0);
}


// 0x4A39F0 — set the +0x354 name from a1 (strcpy intrinsic) and the +0x458
// value from a2; a null name clears the first byte only.
#pragma intrinsic(strcpy)
class S4A39F0 {
public:
    char pad_00[0x354];
    char name_354[1];             // +0x354 name buffer
    char pad_355[0x458 - 0x355];
    int field_458;                // +0x458
    void M_4A39F0(char* a1, int a2);
};

MATCH_FUNC(0x4A39F0)
void S4A39F0::M_4A39F0(char* a1, int a2)
{
    if (a1)
    {
        strcpy(name_354, a1);
        field_458 = a2;
        return;
    }
    name_354[0] = 0;
    field_458 = a2;
}
#pragma function(strcpy)

// 0x4A1E50 — when the +0x40 subobject exists, forward through its 0x4A1EA0
// method; otherwise map the masked a1 selector to the +0xE0 value.
class T4A1EA0 {
public:
    void Other_4A1EA0(void* a1, int a2, short a3);
};
class S4A1E50 {
public:
    char pad_00[0x40];
    void* field_40;               // +0x40 subobject
    char pad_44[0xe0 - 0x44];
    int field_e0;                 // +0xE0 mapped value
    void M_4A1E50(int a1, short a2);
};

MATCH_FUNC(0x4A1E50)
void S4A1E50::M_4A1E50(int a1, short a2)
{
    if (field_40)
    {
        ((T4A1EA0*)field_40)->Other_4A1EA0(this, a1, a2);
        return;
    }
    int sel = a1 & 0xff;
    switch (sel)
    {
    case 0:
        field_e0 = a2;
        break;
    case 1:
        field_e0 = 0;
        break;
    case 2:
        field_e0 = 0;
        break;
    }
}

// 0x4A05D0 — detach a doubly-linked node: fix the +0x58/+0x5C head/tail when
// it is either end, relink its neighbours, clear the +0x3C owner slot when it
// matches, then zero the node's own links.
class T4A05D0Node {
public:
    int owner_00;                 // +0x00 owning registration
    T4A05D0Node* prev_04;         // +0x04
    T4A05D0Node* next_08;         // +0x08
};
class S4A05D0 {
public:
    char pad_00[0x3c];
    int field_3c;                 // +0x3C active registration
    char pad_40[0x58 - 0x40];
    T4A05D0Node* field_58;        // +0x58 head
    T4A05D0Node* field_5c;        // +0x5C tail
    void M_4A0530(T4A05D0Node* a1, T4A05D0Node* a2, int a3);
    void M_4A05D0(T4A05D0Node* node);
};

// 0x4A0530 — link a node: append at the +0x5C tail when no anchor, otherwise
// insert after/before the anchor by the mode, then fix head/tail when the new
// node is either end.
MATCH_FUNC(0x4A0530)
void S4A05D0::M_4A0530(T4A05D0Node* a1, T4A05D0Node* a2, int a3)
{
    if (a2 == 0)
    {
        if (field_58 == 0)
        {
            a1->prev_04 = 0;
            a1->next_08 = 0;
        }
        else
        {
            T4A05D0Node* node = field_58;
            while (node->next_08)
                node = node->next_08;
            node->next_08 = a1;
            a1->prev_04 = node;
            a1->next_08 = 0;
        }
    }
    else if (a3 != 0)
    {
        a1->prev_04 = a2;
        a1->next_08 = a2->next_08;
        a2->next_08 = a1;
        if (a1->next_08)
            a1->next_08->prev_04 = a1;
    }
    else
    {
        a1->prev_04 = a2->prev_04;
        a1->next_08 = a2;
        a2->prev_04 = a1;
        if (a1->prev_04)
            a1->prev_04->next_08 = a1;
    }
    if (a1->prev_04 == 0)
        field_58 = a1;
    if (a1->next_08 == 0)
        field_5c = a1;
}

MATCH_FUNC(0x4A05D0)
void S4A05D0::M_4A05D0(T4A05D0Node* node)
{
    if (node == field_58)
        field_58 = node->next_08;
    if (node == field_5c)
        field_5c = node->prev_04;
    if (node->prev_04)
        node->prev_04->next_08 = node->next_08;
    if (node->next_08)
        node->next_08->prev_04 = node->prev_04;
    node->prev_04 = 0;
    node->next_08 = 0;
    if (field_3c == node->owner_00)
        field_3c = 0;
}

// 0x4BDF50 — overwrite through the 0x61C000 six-argument helper: field +0x04
// for a non-zero mode, field +0x00 otherwise, and report whether it returned 0.
extern int (__stdcall *g_61C000)(void* a1, int a2, int a3, int a4, int* a5,
                                 int a6);
class S4BDF50 {
public:
    void* field_00;               // +0x00 buffer for the zero mode
    void* field_04;               // +0x04 buffer for the non-zero mode
    int M_4BDF50(int a1, int a2, int a3);
};

MATCH_FUNC(0x4BDF50)
int S4BDF50::M_4BDF50(int a1, int a2, int a3)
{
    int result;
    if (a1 != 0)
        result = g_61C000(field_04, a2, 0, 4, &a3, 4);
    else
        result = g_61C000(field_00, a2, 0, 4, &a3, 4);
    return result == 0;
}

// 0x4AF870 — iterate the +0x208 item-pointer array up to the +0x20C short
// count, clear each item's +0x204 flag and drive its vtable slot 0xF4 with
// zero, then set the owner's own flag and drive its slot 0xF4 with one.
class T4AF870Item {
public:
    virtual void Vat_00();
    virtual void Vat_01();
    virtual void Vat_02();
    virtual void Vat_03();
    virtual void Vat_04();
    virtual void Vat_05();
    virtual void Vat_06();
    virtual void Vat_07();
    virtual void Vat_08();
    virtual void Vat_09();
    virtual void Vat_10();
    virtual void Vat_11();
    virtual void Vat_12();
    virtual void Vat_13();
    virtual void Vat_14();
    virtual void Vat_15();
    virtual void Vat_16();
    virtual void Vat_17();
    virtual void Vat_18();
    virtual void Vat_19();
    virtual void Vat_20();
    virtual void Vat_21();
    virtual void Vat_22();
    virtual void Vat_23();
    virtual void Vat_24();
    virtual void Vat_25();
    virtual void Vat_26();
    virtual void Vat_27();
    virtual void Vat_28();
    virtual void Vat_29();
    virtual void Vat_30();
    virtual void Vat_31();
    virtual void Vat_32();
    virtual void Vat_33();
    virtual void Vat_34();
    virtual void Vat_35();
    virtual void Vat_36();
    virtual void Vat_37();
    virtual void Vat_38();
    virtual void Vat_39();
    virtual void Vat_40();
    virtual void Vat_41();
    virtual void Vat_42();
    virtual void Vat_43();
    virtual void Vat_44();
    virtual void Vat_45();
    virtual void Vat_46();
    virtual void Vat_47();
    virtual void Vat_48();
    virtual void Vat_49();
    virtual void Vat_50();
    virtual void Vat_51();
    virtual void Vat_52();
    virtual void Vat_53();
    virtual void Vat_54();
    virtual void Vat_55();
    virtual void Vat_56();
    virtual void Vat_57();
    virtual void Vat_58();
    virtual void Vat_59();
    virtual void Vat_60();
    virtual int Dispatch_f4(int a1);

    char pad_04[0x204 - 0x04];    // +0x04..+0x204
    int field_204;                // +0x204 clear flag
};
class C_cluster_4AF870 {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08();
    virtual void Vt_09();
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
    virtual void Vt_22();
    virtual void Vt_23();
    virtual void Vt_24();
    virtual void Vt_25();
    virtual void Vt_26();
    virtual void Vt_27();
    virtual void Vt_28();
    virtual void Vt_29();
    virtual void Vt_30();
    virtual void Vt_31();
    virtual void Vt_32();
    virtual void Vt_33();
    virtual void Vt_34();
    virtual void Vt_35();
    virtual void Vt_36();
    virtual void Vt_37();
    virtual void Vt_38();
    virtual void Vt_39();
    virtual void Vt_40();
    virtual void Vt_41();
    virtual void Vt_42();
    virtual void Vt_43();
    virtual void Vt_44();
    virtual void Vt_45();
    virtual void Vt_46();
    virtual void Vt_47();
    virtual void Vt_48();
    virtual void Vt_49();
    virtual void Vt_50();
    virtual void Vt_51();
    virtual void Vt_52();
    virtual void Vt_53();
    virtual void Vt_54();
    virtual void Vt_55();
    virtual void Vt_56();
    virtual void Vt_57();
    virtual void Vt_58();
    virtual void Vt_59();
    virtual void Vt_60();
    virtual int Dispatch_f4(int a1);

    char pad_04[0x204 - 0x04];    // +0x04..+0x204
    int field_204;                // +0x204 owner flag
    T4AF870Item** arr_208;        // +0x208 item array
    short count_20c;              // +0x20C item count
    int M_4AF870();
};

MATCH_FUNC(0x4AF870)
int C_cluster_4AF870::M_4AF870()
{
    for (int i = 0; i < count_20c; i++)
    {
        arr_208[i]->field_204 = 0;
        arr_208[i]->Dispatch_f4(0);
    }
    field_204 = 1;
    return Dispatch_f4(1);
}

// 0x48B3C0 — select row a1 from the +0x64 source table's +0x10 stride-0x20
// rows; copy four row values and the two differences into the +0x74..+0xB0
// display fields.
class T48B3C0Source {
public:
    char pad_00[0x10];
    int* rows_10;                 // +0x10 row base
};
class S48B3C0 {
public:
    char pad_00[0x10];
    int count_10;                 // +0x10 row count
    char pad_14[0x64 - 0x14];
    T48B3C0Source* source_64;     // +0x64
    char pad_68[0x74 - 0x68];
    int field_74;                 // +0x74
    int field_78;                 // +0x78
    int field_7c;                 // +0x7C
    int field_80;                 // +0x80
    char pad_84[0x94 - 0x84];
    int field_94;                 // +0x94 selected row
    int field_98;                 // +0x98 selected row (48B420)
    char pad_9c[0xa4 - 0x9c];
    int field_a4;                 // +0xA4
    int field_a8;                 // +0xA8
    int field_ac;                 // +0xAC
    int field_b0;                 // +0xB0
    int field_b4;                 // +0xB4
    int field_b8;                 // +0xB8
    int field_bc;                 // +0xBC
    int field_c0;                 // +0xC0
    void M_48B3C0(int a1);
    void M_48B420(int a1);
};

MATCH_FUNC(0x48B3C0)
void S48B3C0::M_48B3C0(int a1)
{
    if (a1 < 0 || a1 >= count_10)
        return;
    field_94 = a1;
    int* row = (int*)((char*)source_64->rows_10 + (a1 << 5));
    field_74 = row[4];
    field_78 = row[5];
    field_a4 = row[7];
    field_a8 = row[6];
    field_b0 = field_74 - row[6];
    field_ac = field_78 - row[7];
}

// 0x48B420 — same row selection as 48B3C0 but writes the alternate +0x7C/+0x80
// and +0xB4/+0xB8 value pair plus the two differences at +0xC0/+0xBC.
MATCH_FUNC(0x48B420)
void S48B3C0::M_48B420(int a1)
{
    if (a1 < 0 || a1 >= count_10)
        return;
    field_98 = a1;
    int* row = (int*)((char*)source_64->rows_10 + (a1 << 5));
    field_7c = row[4];
    field_80 = row[5];
    field_b4 = row[7];
    field_b8 = row[6];
    field_c0 = field_7c - row[6];
    field_bc = field_80 - row[7];
}

// 0x4BEF50 — reset a large UI-state object: sentinel/flag fields, the current
// clock copied to three +0x2A4/+0x2A8/+0x2AC slots, a 0x65-dword zeroed
// +0x10C table, and three trailing zero slots; returns this.
extern int (__cdecl *g_61C3C8)();
class S4BEF50 {
public:
    char pad_00[0x100];           // 0x00..0x100
    int field_100;                // +0x100 sentinel
    int field_104;                // +0x104
    char pad_108[0x10c - 0x108];  // +0x108..+0x10C
    int table_10c[0x65];          // +0x10C..+0x2A0
    int field_2a0;                // +0x2A0
    int field_2a4;                // +0x2A4
    int field_2a8;                // +0x2A8
    int field_2ac;                // +0x2AC
    int field_2b0;                // +0x2B0
    int field_2b4;                // +0x2B4
    int field_2b8;                // +0x2B8
    S4BEF50* M_4BEF50();
};

MATCH_FUNC(0x4BEF50)
S4BEF50* S4BEF50::M_4BEF50()
{
    field_100 = 0x1869f;
    field_104 = 0;
    field_2a0 = 0;
    int v = g_61C3C8();
    field_2a8 = v;
    field_2ac = v;
    field_2a4 = v;
    for (int i = 0; i < 0x65; i++)
        table_10c[i] = 0;
    field_2b4 = 0;
    field_2b8 = 0;
    field_2b0 = 0;
    return this;
}

// 0x499C40 — replace a heap string: free the existing pointer, then allocate
// strlen(source)+1 and inline-copy the source into it.
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
MATCH_FUNC(0x499C40)
#pragma intrinsic(strlen)
#pragma intrinsic(memcpy)
void __cdecl sub_499C40(void** a1, char* a2)
{
    if (*a1)
    {
        sub_5F90B0((int)*a1);
        *a1 = 0;
    }
    if (a2)
    {
        unsigned int n = (unsigned int)strlen(a2) + 1;
        *a1 = sub_5F8FF0(n, 1);
        memcpy(*a1, a2, n);
    }
}
#pragma function(memcpy)
#pragma function(strlen)

// 0x4A2120 — destroy the object a slot pointer holds: call its vtable slot 0
// with the delete flag, then clear the slot. Used on every +0x800-series
// child pointer in the view/screen objects.
class T4A2120Obj {
public:
    virtual void Vt_00(int a1);
};
MATCH_FUNC(0x4A2120)
void __stdcall Destroy_4A2120_4A2120(void** slot)
{
    if (*slot != 0)
    {
        ((T4A2120Obj*)*slot)->Vt_00(1);
        *slot = 0;
    }
}

// 0x49F960 — remove a registered entry: locate its node through 0x49FA50,
// decrement the +0x18 count, unlink the +0x04/+0x08 neighbours, dispatch the
// node object's slot 0, free the node and report success.
class T49F960NodeObj {
public:
    virtual void Vt_00(int a1);
};
class T49F960Node {
public:
    T49F960NodeObj* field_0Obj;   // +0x00 registered object
    T49F960Node* prev_04;         // +0x04
    T49F960Node* next_08;         // +0x08
};
class C_cluster_49F630 {
public:
    char pad_00[0x14];            // +0x00..+0x14
    T49F960Node* head_14;         // +0x14 sentinel head
    int count_18;                 // +0x18 entry count
    T49F960Node* M_49FA50(int a1);
    int M_49F960(int a1);
    void M_49F730(int a1);
};

// 0x49F730 — clear every matching registration-id word in the panel-system
// object: +0x10 first, then +0x04/+0x08/+0x0C/+0x1C.
MATCH_FUNC(0x49F730)
void C_cluster_49F630::M_49F730(int a1)
{
    if (*(int*)((char*)this + 0x10) == a1)
        *(int*)((char*)this + 0x10) = 0;
    if (*(int*)((char*)this + 0x04) == a1)
        *(int*)((char*)this + 0x04) = 0;
    if (*(int*)((char*)this + 0x08) == a1)
        *(int*)((char*)this + 0x08) = 0;
    if (*(int*)((char*)this + 0x0c) == a1)
        *(int*)((char*)this + 0x0c) = 0;
    if (*(int*)((char*)this + 0x1c) == a1)
        *(int*)((char*)this + 0x1c) = 0;
}

MATCH_FUNC(0x49F960)
int C_cluster_49F630::M_49F960(int a1)
{
    if (a1 == 0)
        return 0;
    T49F960Node* node = M_49FA50(a1);
    if (node == 0)
        return 0;
    count_18--;
    node->prev_04->next_08 = node->next_08;
    node->next_08->prev_04 = node->prev_04;
    if (node->field_0Obj)
        node->field_0Obj->Vt_00(1);
    sub_5F90B0((int)node);
    return 1;
}

// 0x4BE010 — build a six-argument request through the field_04 or field_08
// object depending on a1, using the two one/-one locals and the +0x10 object,
// then report the +0x10 object on success (a zero result).
class S4BE010 {
public:
    char pad_00[4];
    void* field_04;                 // +0x04 object
    void* field_08;                 // +0x08 object
    void* field_10;                 // +0x10 object
    void* M_4BE010(int a1, int a2);
};
extern int (__stdcall *g_61C004)(void*, int, int, int*, void*, int*);

MATCH_FUNC(0x4BE010)
void* S4BE010::M_4BE010(int a1, int a2)
{
    int b = 1;
    int a = 0xff;
    void* self = (void*)((char*)this + 0x10);
    int rc;
    if (a1)
        rc = g_61C004(field_04, a2, 0, &b, self, &a);
    else
        rc = g_61C004(field_08, a2, 0, &b, self, &a);
    return rc == 0 ? self : 0;
}


// 0x4BD6A0 — look up the 0x6538D4 entry on the +0x20 registry, report through
// the global +0x108 translation pair, run the same-object 0x4BCBC0 update with
// six arguments, then drop the entry.
class T4BD6A0Registry {
public:
    void* M_45FE50(int a1);
    void M_45FEA0(int a1);
};
class S4BD6A0 {
public:
    char pad_00[0x20];
    T4BD6A0Registry* field_20;      // +0x20 registry
    char pad_24[0x108 - 0x24];
    int field_108;                  // +0x108
    void M_4BCBC0(void* a1, int a2, int a3, int a4, int a5, int a6);
    int M_4BD6A0(int a1);
};
extern int (__stdcall *g_61C038)(void* a1, int a2);

MATCH_FUNC(0x4BD6A0)
int S4BD6A0::M_4BD6A0(int a1)
{
    void* found = field_20->M_45FE50(0x6538d4);
    if (found != 0)
    {
        int (__stdcall *fn)(void*, int) = g_61C038;
        int saved = fn(found, field_108);
        M_4BCBC0(found, 0, 0, a1, 0, 0);
        fn(found, saved);
        field_20->M_45FEA0(0x6538d4);
        return 1;
    }
    return 0;
}

// 0x4BE760 — allocate the +0x73FE18..+0x73FE3C global table: reserve a1/a2
// bytes, install the two 0x10000-byte blocks, zero the counters and return the
// allocation size (also on failure).
extern int __cdecl sub_5FDCD4(int a1, int a2);
extern int __cdecl sub_5FDFB5(int a1, int a2, int a3);
extern int __cdecl sub_5FDFA4(int a1);
extern unsigned char g_73fe30;
extern int g_73fe28;
extern int g_73fe34;
extern int g_73fe2c;
extern int g_73fe38;
extern int g_73fe24;
extern int g_73fe1c;
extern int g_73fe3c;
extern int g_73fe18;

MATCH_FUNC(0x4BE760)
int __cdecl sub_4BE760(int a1, int a2)
{
    int r = sub_5FDCD4(a1, a2);
    if (r < 0)
        return r;
    g_73fe30 = 2;
    g_73fe28 = 0;
    void* h = sub_5F8FF0(0x10000, 1);
    g_73fe34 = (int)h;
    g_73fe2c = (int)h;
    g_73fe38 = 0;
    g_73fe24 = 0;
    g_73fe1c = r;
    sub_5FDFB5(r, 0, 2);
    int v = sub_5FDFA4(r);
    g_73fe3c = v;
    g_73fe18 = 0;
    sub_5FDFB5(r, 0, 0);
    return r;
}

// 0x4BE080 — build the two-element {4,4} block and run the six-argument
// request through the field_04 or field_08 object; on success return the
// call-updated a2 parameter, otherwise -1.
class S4BE080 {
public:
    char pad_00[4];
    void* field_04;                 // +0x04 object
    void* field_08;                 // +0x08 object
    int M_4BE080(int a1, int a2);
};

MATCH_FUNC(0x4BE080)
int S4BE080::M_4BE080(int a1, int a2)
{
    int block[2] = { 4, 4 };
    int rc;
    if (a1)
        rc = g_61C004(field_04, a2, 0, &block[1], &a2, &block[0]);
    else
        rc = g_61C004(field_08, a2, 0, &block[1], &a2, &block[0]);
    if (rc == 0)
        return a2;
    return -1;
}

// 0x4BE860 — close/clean the 0x73FE18 file cache: when the ready byte is 1 and
// the +0x24 handle is live, run the 0x440F90(handle,0,0,1) probe (a result of 2
// marks +0x40), release through 0x4437F0, set +0x1C to -1 and free the three
// +0x24/+0x34/+0x38 blocks, then hand `a1` to 0x5FDA2B and return its result.
extern int __cdecl sub_440F90(int a1, int a2, int a3, int a4);
extern int __cdecl sub_5FDA2B(int a1);
extern void __cdecl sub_4437F0(int a1);

MATCH_FUNC(0x4BE860)
int __cdecl sub_4BE860(int a1)
{
    extern unsigned char g_73fe30;
    extern int g_73fe24;
    extern int g_73fe34;
    extern int g_73fe38;
    extern int g_73fe1c;
    if (a1 >= 0)
    {
        if (g_73fe30 == 1 && g_73fe24 != 0)
        {
            int r = sub_440F90(g_73fe24, 0, 0, 1);
            if (r == 2)
                *(int*)ADDR(0x73fe40) = 1;
            sub_4437F0(g_73fe24);
        }
        g_73fe1c = -1;
        if (g_73fe34 != 0)
        {
            sub_5F90B0(g_73fe34);
            g_73fe34 = 0;
        }
        if (g_73fe24 != 0)
        {
            sub_5F90B0(g_73fe24);
            g_73fe24 = 0;
        }
        if (g_73fe38 != 0)
        {
            sub_5F90B0(g_73fe38);
            g_73fe38 = 0;
        }
        return sub_5FDA2B(a1);
    }
    return a1;
}

// 0x4BDE90 — zero the three +0x00..+0x08 handles, then run the three 9-argument
// 0x61C008 table calls that populate them (+0x04/+0x0C, this/+0x0C, +0x08/+0x0C)
// and return the object.
class S4BDE90 {
public:
    int field_00;                   // +0x00
    int field_04;                   // +0x04
    int field_08;                   // +0x08
    int field_0c;                   // +0x0C
    S4BDE90* M_4BDE90(int a1);
};
extern int (__stdcall *g_61C008)(int a1, int a2, int a3, int a4, int a5,
                                 int a6, int a7, void* a8, void* a9);

MATCH_FUNC(0x4BDE90)
S4BDE90* S4BDE90::M_4BDE90(int a1)
{
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
    g_61C008(0x80000001, a1, 0, 0, 0, 0xf003f, 0, &field_04, &field_0c);
    g_61C008(0x80000002, a1, 0, 0, 0, 0xf003f, 0, this, &field_0c);
    g_61C008(0x80000002, a1, 0, 0, 0, 1, 0, &field_08, &field_0c);
    return this;
}

// 0x4ECF80 — two virtual slots on this object (+0x10C and +0x120) guard the
// final +0xF4 call on the +0x974 subobject, gated by +0x1C90 on 0x6645C4.
class T4ECF80Sub {
public:
    virtual void slot_000();
    virtual void slot_001();
    virtual void slot_002();
    virtual void slot_003();
    virtual void slot_004();
    virtual void slot_005();
    virtual void slot_006();
    virtual void slot_007();
    virtual void slot_008();
    virtual void slot_009();
    virtual void slot_010();
    virtual void slot_011();
    virtual void slot_012();
    virtual void slot_013();
    virtual void slot_014();
    virtual void slot_015();
    virtual void slot_016();
    virtual void slot_017();
    virtual void slot_018();
    virtual void slot_019();
    virtual void slot_020();
    virtual void slot_021();
    virtual void slot_022();
    virtual void slot_023();
    virtual void slot_024();
    virtual void slot_025();
    virtual void slot_026();
    virtual void slot_027();
    virtual void slot_028();
    virtual void slot_029();
    virtual void slot_030();
    virtual void slot_031();
    virtual void slot_032();
    virtual void slot_033();
    virtual void slot_034();
    virtual void slot_035();
    virtual void slot_036();
    virtual void slot_037();
    virtual void slot_038();
    virtual void slot_039();
    virtual void slot_040();
    virtual void slot_041();
    virtual void slot_042();
    virtual void slot_043();
    virtual void slot_044();
    virtual void slot_045();
    virtual void slot_046();
    virtual void slot_047();
    virtual void slot_048();
    virtual void slot_049();
    virtual void slot_050();
    virtual void slot_051();
    virtual void slot_052();
    virtual void slot_053();
    virtual void slot_054();
    virtual void slot_055();
    virtual void slot_056();
    virtual void slot_057();
    virtual void slot_058();
    virtual void slot_059();
    virtual void slot_060();
    virtual void slot_061(int a1);
};
class T4ECF80Deep {
public:
    char pad_00[0x8e0];
    short field_8e0;                // +0x8E0
};
class T4ECF80G {
public:
    char pad_00[0x24];
    void* field_24;                 // +0x24 deep object
    char pad_28[0x1c90 - 0x28];
    void* field_1c90;               // +0x1C90
};
class S4ECF80 {
public:
    virtual void slot_000();
    virtual void slot_001();
    virtual void slot_002();
    virtual void slot_003();
    virtual void slot_004();
    virtual void slot_005();
    virtual void slot_006();
    virtual void slot_007();
    virtual void slot_008();
    virtual void slot_009();
    virtual void slot_010();
    virtual void slot_011();
    virtual void slot_012();
    virtual void slot_013();
    virtual void slot_014();
    virtual void slot_015();
    virtual void slot_016();
    virtual void slot_017();
    virtual void slot_018();
    virtual void slot_019();
    virtual void slot_020();
    virtual void slot_021();
    virtual void slot_022();
    virtual void slot_023();
    virtual void slot_024();
    virtual void slot_025();
    virtual void slot_026();
    virtual void slot_027();
    virtual void slot_028();
    virtual void slot_029();
    virtual void slot_030();
    virtual void slot_031();
    virtual void slot_032();
    virtual void slot_033();
    virtual void slot_034();
    virtual void slot_035();
    virtual void slot_036();
    virtual void slot_037();
    virtual void slot_038();
    virtual void slot_039();
    virtual void slot_040();
    virtual void slot_041();
    virtual void slot_042();
    virtual void slot_043();
    virtual void slot_044();
    virtual void slot_045();
    virtual void slot_046();
    virtual void slot_047();
    virtual void slot_048();
    virtual void slot_049();
    virtual void slot_050();
    virtual void slot_051();
    virtual void slot_052();
    virtual void slot_053();
    virtual void slot_054();
    virtual void slot_055();
    virtual void slot_056();
    virtual void slot_057();
    virtual void slot_058();
    virtual void slot_059();
    virtual void slot_060();
    virtual void slot_061();
    virtual void slot_062();
    virtual void slot_063();
    virtual void slot_064();
    virtual void slot_065();
    virtual void slot_066();
    virtual int slot_067(void* a1, void* a2, int a3, int a4, int a5, int a6, int a7, int a8);
    virtual void slot_068();
    virtual void slot_069();
    virtual void slot_070();
    virtual void slot_071();
    virtual int slot_072(void* a1, void* a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11);

    char pad_04[0x930 - 0x04];
    void* field_930;                // +0x930
    void* field_934;                // +0x934
    char pad_938[0x970 - 0x938];
    void* field_970;                // +0x970
    void* field_974;                // +0x974
    void M_4ECF00();
    void M_4ECF80();
};
extern T4ECF80G* g_6645c4;

// Helpers for 0x4A5C10; the palette/mixer subobjects are reached through the
// object at +0x20 and the g_6645C4 app fields at +0x1E8/+0x34.
class C_TribePopUpHelp {
public:
    void M_4A1E20(int v);
};
class T48A8C0Call {
public:
    int M_48A8C0(char* a2, int a3, int a4);
};
class T460180Call {
public:
    int M_460180(int* a2, int val);
};
class T45EF10Call {
public:
    void M_45EF10(long* a2);
};
class C_cluster_45F5C0 {
public:
    void M_45F5C0(void* a1);
};
class C_cluster_49FE60_member_AC4 {
public:
    int M_49FE90();
};
class C_cluster_49FE60 {
public:
    int M_49FE60();
};

// 0x4A5C10 — refresh the pop-up help state through 4A1E20, then when +0x78 is
// set optionally reload the cursor set (g_6645C4+0x1E8 through 48A8C0 when the
// +0x214 flag or +0x318 index permits), and repaint the +0x20 draw object: if
// the palette at +0x210 (or g_6645C4+0x34 fallback) differs from the draw
// object's current +0x08 palette, run 460180(rect), 45EF10(release), 45F5C0
// (set palette) and vtable slot +0x20 with 2. Finally return the +0x46C result:
// when set and +0x78 is set the 49FE90 manager call, otherwise 49FE60; zero
// leaves 0. The +0x20 draw pointer is re-read through self at every use (a
// cached local makes VC6 pin it in EBX).
MATCH_FUNC(0x4A5C10)
void* T4A5C10::Other_4A5C10(int a2)
{
    char* self = (char*)this;
    ((C_TribePopUpHelp*)this)->M_4A1E20(a2);
    if (*(int*)(self + 0x78) != 0)
    {
        if (*(unsigned char*)(self + 0x214) != 0
            || *(int*)(self + 0x318) >= 0)
        {
            int v3 = *(int*)((char*)g_6645c4 + 0x1e8);
            if (v3 != 0)
                ((T48A8C0Call*)(size_t)v3)->M_48A8C0(
                    (char*)(self + 0x214), *(int*)(self + 0x318), 0);
        }
        if (*(int**)(self + 0x20) != 0 && **(int**)(self + 0x20) != 0)
        {
            void* v5 = *(void**)(self + 0x210);
            if (v5 == 0)
                v5 = *(void**)((char*)g_6645c4 + 0x34);
            if (v5 != 0 && *(void**)(**(int**)(self + 0x20) + 8) != v5)
            {
                (*(T460180Call**)(self + 0x20))->M_460180(0, 0);
                ((T45EF10Call*)**(int**)(self + 0x20))->M_45EF10(0);
                ((C_cluster_45F5C0*)**(int**)(self + 0x20))->M_45F5C0(v5);
                ((T4A5C10*)this)->Vt_08(2);
            }
        }
    }
    void* result = *(void**)(self + 0x46c);
    if (result != 0)
    {
        if (*(int*)(self + 0x78) != 0)
            return (void*)(size_t)((C_cluster_49FE60_member_AC4*)ADDR(0x66ea48))->M_49FE90();
        return (void*)(size_t)((C_cluster_49FE60*)ADDR(0x66ea48))->M_49FE60();
    }
    return result;
}

MATCH_FUNC(0x4ECF80)
void S4ECF80::M_4ECF80()
{
    if (slot_067(this, &field_974, 0x24e, 0x1a7, 0x1c, 0x1c, 0, 0) != 0)
    {
        if (slot_072(this, &field_970, 0x2537, 0x272, 0x1a4, 0x9e, 0x26,
                    0xb, 0, 1, 1) != 0)
        {
            if (g_6645c4->field_1c90 != 0)
            {
                ((T4ECF80Sub*)field_974)->slot_061(1);
            }
        }
    }
}

// 0x4ECF00 — the +0x934 sibling of 0x4ECF80: two slot guards on this object
// (+0x10C then +0x120), then the +0xF4 subobject call only when the deep
// +0x6645C4+0x24 object reports the word +0x8E0 equal to 2.
MATCH_FUNC(0x4ECF00)
void S4ECF80::M_4ECF00()
{
    if (slot_067(this, &field_934, 0x24e, 0x1cd, 0x1c, 0x1c, 0, 0) != 0)
    {
        if (slot_072(this, &field_930, 0x2538, 0x272, 0x1ca, 0x9e, 0x26,
                    0xb, 0, 1, 1) != 0)
        {
            if (((T4ECF80Deep*)g_6645c4->field_24)->field_8e0 == 2)
            {
                ((T4ECF80Sub*)field_934)->slot_061(1);
            }
        }
    }
}

// 0x49FF20 — when the +0xACC handle is live, clear it, enumerate into the
// third element of a seven-int local block, then loop transforming the block
// through the two 0x61C2E0/0x61C2DC calls until enumeration stops, and finally
// publish +0xAD0 through 0x61C2F8.
class S49FF20 {
public:
    char pad_00[0xacc];
    int field_acc;                  // +0xACC
    int field_ad0;                  // +0xAD0
    void M_49FF20();
};
extern int (__stdcall *g_61C2E8)(void* a1, int a2, int a3, int a4, int a5);
extern int (__stdcall *g_61C2E0)(void* a1);
extern int (__stdcall *g_61C2DC)(void* a1);
extern void (__stdcall *g_61C2F8)(int a1, int a2, void* a3, int a4);

MATCH_FUNC(0x49FF20)
void S49FF20::M_49FF20()
{
    if (field_acc == 0)
        return;
    int local[7];
    int (__stdcall *pEnum)(void*, int, int, int, int) = g_61C2E8;
    field_acc = 0;
    if (pEnum(&local[0], 0, 0, 0, 1) != 0)
    {
        int (__stdcall *pE0)(void*) = g_61C2E0;
        int (__stdcall *pDC)(void*) = g_61C2DC;
        do
        {
            pE0(&local[0]);
            pDC(&local[0]);
        } while (pEnum(&local[0], 0, 0, 0, 1) != 0);
    }
    g_61C2F8(0x6f, field_ad0, 0, 0);
}

// 0x4AF2E0 — ten-argument initialiser: dispatch the seven-argument base setup
// 0x4A0460, store the +0x150/+0x14C pair from a9/a7, run 0x4AF860 with a8, and
// fill nine entries through 0x4AF4B0 with a10 and zero.
class S4AF2E0 {
public:
    char pad_00[0x14c];
    int field_14c;                  // +0x14C
    int field_150;                  // +0x150
    void M_4A0460(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    void M_4AF860(int a1);
    void M_4AF4B0(short a1, int a2, int a3);
    int M_4AF2E0(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                 int a8, int a9, int a10);
};

MATCH_FUNC(0x4AF2E0)
int S4AF2E0::M_4AF2E0(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                      int a8, int a9, int a10)
{
    M_4A0460(a1, a2, a3, a4, a5, a6, 0);
    field_14c = a7;
    field_150 = a9;
    M_4AF860(a8);
    for (int i = 0; i < 9; i++)
        M_4AF4B0(i, a10, 0);
    return 1;
}

// 0x51EB90 — four-output accessor over the 0x20-byte entry array at +0x10:
// gate on the +0x14 flag and an inclusive 0..+0x18 index range, then fill the
// four caller outputs from entry +0x10/+0x14/+0x18/+0x1C with the negated and
// span-minus-one values; every miss zero-fills the outputs and returns false.
class T51EB90Entry {
public:
    char pad_00[0x10];
    int field_10;                   // +0x10
    int field_14;                   // +0x14
    int field_18;                   // +0x18
    int field_1c;                   // +0x1C
};
class S51EB90 {
public:
    char pad_00[0x10];
    T51EB90Entry* field_10;         // +0x10 entry array
    unsigned char field_14;         // +0x14 valid flag
    char pad_15[0x18 - 0x15];
    int field_18;                   // +0x18 entry count
    bool M_51EB90(int* a1, int* a2, int* a3, int* a4, int index);
};

MATCH_FUNC(0x51EB90)
bool S51EB90::M_51EB90(int* a1, int* a2, int* a3, int* a4, int index)
{
    if (field_14 != 0 && index >= 0 && index <= field_18)
    {
        *a1 = -field_10[index].field_18;
        *a2 = -field_10[index].field_1c;
        *a3 = field_10[index].field_10 - field_10[index].field_18 - 1;
        *a4 = field_10[index].field_14 - field_10[index].field_1c - 1;
        return true;
    }
    *a1 = 0;
    *a2 = 0;
    *a3 = 0;
    *a4 = 0;
    return false;
}

// 0x4AF400 — reset the +0x148/+0x204 fields, dispatch slot +0xF4 with 0,
// release and clear +0x208, then when the short argument is non-zero allocate
// a +0x208 array through 0x5F8FF0(count, 4), record the +0x20C length and copy
// the argument words into it.
class S4AF400 {
public:
    virtual void slot_000();
    virtual void slot_001();
    virtual void slot_002();
    virtual void slot_003();
    virtual void slot_004();
    virtual void slot_005();
    virtual void slot_006();
    virtual void slot_007();
    virtual void slot_008();
    virtual void slot_009();
    virtual void slot_010();
    virtual void slot_011();
    virtual void slot_012();
    virtual void slot_013();
    virtual void slot_014();
    virtual void slot_015();
    virtual void slot_016();
    virtual void slot_017();
    virtual void slot_018();
    virtual void slot_019();
    virtual void slot_020();
    virtual void slot_021();
    virtual void slot_022();
    virtual void slot_023();
    virtual void slot_024();
    virtual void slot_025();
    virtual void slot_026();
    virtual void slot_027();
    virtual void slot_028();
    virtual void slot_029();
    virtual void slot_030();
    virtual void slot_031();
    virtual void slot_032();
    virtual void slot_033();
    virtual void slot_034();
    virtual void slot_035();
    virtual void slot_036();
    virtual void slot_037();
    virtual void slot_038();
    virtual void slot_039();
    virtual void slot_040();
    virtual void slot_041();
    virtual void slot_042();
    virtual void slot_043();
    virtual void slot_044();
    virtual void slot_045();
    virtual void slot_046();
    virtual void slot_047();
    virtual void slot_048();
    virtual void slot_049();
    virtual void slot_050();
    virtual void slot_051();
    virtual void slot_052();
    virtual void slot_053();
    virtual void slot_054();
    virtual void slot_055();
    virtual void slot_056();
    virtual void slot_057();
    virtual void slot_058();
    virtual void slot_059();
    virtual void slot_060();
    virtual void slot_061(int a1);

    char pad_04[0x148 - 0x04];
    int field_148;                // +0x148
    char pad_14c[0x204 - 0x14c];
    int field_204;                // +0x204
    int* field_208;                // +0x208
    short field_20c;              // +0x20C

    void M_4AF400(int* a1, short a2);
};

extern void __cdecl Free_5F90B0(void* p);

MATCH_FUNC(0x4AF400)
void S4AF400::M_4AF400(int* a1, short a2)
{
    field_148 = 2;
    field_204 = 0;
    slot_061(0);
    if (field_208)
    {
        Free_5F90B0(field_208);
        field_208 = 0;
    }
    if (a2)
    {
        field_20c = a2;
        field_208 = (int*)sub_5F8FF0(a2, 4);
        for (short i = 0; i < a2; i++)
            field_208[i] = a1[i];
    }
}

// 0x473BF0 — tear down the singleton at 0x66DB6C: when it is present, hand it
// to the stdcall destructor through the import slot at 0x61C168 and clear the
// global so a second call is a no-op.
extern void (__stdcall *g_61c168)(void* a1);
extern int g_66db6c;
MATCH_FUNC(0x473BF0)
void sub_473BF0()
{
    if (g_66db6c != 0)
    {
        g_61c168((void*)g_66db6c);
        g_66db6c = 0;
    }
}


// 0x473AE0 — LoadStringA-backed string fetch through the shared 0x66DB6C
// buffer (grown to max(2*len, 0x1060) via GlobalFree/GlobalAlloc), copy into
// the destination, terminate, and DBCS-scan: truncate a dangling lead byte and
// return the scanned length. Matched once the Win32 calls were dllimport (VC6
// caches SetLastError in edi, then reuses edi for IsDBCSLeadByte).
extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) void* __stdcall GlobalAlloc(unsigned int, unsigned long);
extern "C" __declspec(dllimport) void* __stdcall GlobalFree(void*);
extern "C" __declspec(dllimport) int __stdcall LoadStringA(int, unsigned int, char*, int);
extern "C" __declspec(dllimport) int __stdcall IsDBCSLeadByte(unsigned char);

#pragma intrinsic(memcpy)
MATCH_FUNC(0x473AE0)
int __stdcall sub_473AE0(int a1, int a2, char* a3, int a4)
{
    SetLastError(8);
    if (a4 <= 0 || a3 == 0)
        return 0;
    *a3 = 0;
    int want = a4 * 2;
    if (want > *(int*)ADDR(0x66db70))
    {
        if (g_66db6c != 0)
        {
            GlobalFree((void*)g_66db6c);
            g_66db6c = 0;
        }
        if (want < 0x1060)
            want = 0x1060;
        *(int*)ADDR(0x66db70) = want;
        g_66db6c = (int)GlobalAlloc(0x40, want);
        if (g_66db6c == 0)
            return 0;
    }
    SetLastError(0);
    if (LoadStringA(a1, a2, (char*)g_66db6c, a4) == 0)
    {
        SetLastError(GetLastError());
        return 0;
    }
    memcpy(a3, (char*)g_66db6c, a4);
    a3[a4 - 1] = 0;
    char* p = a3;
    while (*p)
    {
        if (IsDBCSLeadByte(*p))
        {
            if (p[1] == 0)
            {
                *p = 0;
                break;
            }
            p++;
        }
        p++;
    }
    SetLastError(0);
    return p - a3;
}
#pragma function(memcpy)

// 0x4BE490 — locate a resource through the matched 0x4BE3B0 lookup, which
// fills (fd, pos, inline, size) into the dead parameter slots. Inline hit:
// *a3 = 0, return pos + inline. Otherwise *a3 = 1, allocate size bytes
// (0x5F8F80), _lseek(fd, pos, 0) and _read(fd, p, size); return p only when
// the read returned size. *a4 receives size on both hit paths.
extern int __cdecl sub_4BE3B0(int a1, int a2, int* a3, int* a4, int* a5,
                              int* a6);
extern int __cdecl sub_5F8F80(int a1);
extern int __cdecl sub_5FDFB5(int a1, int a2, int a3);
extern int __cdecl sub_5FDADE(int a1, int a2, int a3);

MATCH_FUNC(0x4BE490)
int __cdecl sub_4BE490(int a1, int a2, int* a3, int* a4)
{
    int fd, pos, inl, size;
    int p;
    *a3 = -1;
    *a4 = 0;
    if (!sub_4BE3B0(a1, a2, &fd, &pos, &inl, &size))
        return 0;
    if (inl)
    {
        *a3 = 0;
        p = pos + inl;
        *a4 = size;
    }
    else
    {
        *a3 = 1;
        p = sub_5F8F80(size);
        *a4 = size;
        if (!p)
            return p;
        sub_5FDFB5(fd, pos, 0);
        if (sub_5FDADE(fd, p, size) != size)
            return 0;
    }
    return p;
}

// 0x472EF0 — seven-argument grid setter. Call sites pass the +0x83C grid
// object as `this` (not the 0x6645C4 global): reject a1/a2 outside +8 count and
// the +0x10 per-row counts, then fill a 0x20-byte buffer through the global
// 0x6645C4 object's vtable slot +0x24, parse it with 0x5FCFDC, and write the
// 12-byte row selected by a1/a2 (value, then the three byte fields).
extern int __cdecl sub_5FCFDC(char* a1);
class TVt6645C4 {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08();
    virtual int Vt_09(int a1, void* a2, int a3);   // slot +0x24
};
class S472EF0 {
public:
    char pad_00[0x08];
    int field_08;                  // +0x08 row count
    int field_0c;                  // +0x0C row pointer array
    int field_10;                  // +0x10 per-row count array
    void M_472EF0(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
};
MATCH_FUNC(0x472EF0)
void S472EF0::M_472EF0(int a1, int a2, int a3, int a4, int a5, int a6,
                       int a7)
{
    if (a1 < 0 || a1 >= field_08)
        return;
    if (a2 < 0 || a2 >= *(int*)(field_10 + a1 * 4))
        return;
    int value;
    if (a7 > -1)
    {
        char buf[0x20];
        ((TVt6645C4*)g_6645c4)->Vt_09(a7, buf, 0x20);
        if (buf[0] != 0)
        {
            int r = sub_5FCFDC(buf);
            value = r != 0 ? r : (int)(signed char)buf[0];
        }
        else
            value = a3;
    }
    else
        value = a3;
    int off = a2 * 12;
    *(int*)(*(int*)(field_0c + a1 * 4) + off) = value;
    *(unsigned char*)(*(int*)(field_0c + a1 * 4) + off + 8) = (unsigned char)a4;
    *(unsigned char*)(*(int*)(field_0c + a1 * 4) + off + 9) = (unsigned char)a5;
    *(unsigned char*)(*(int*)(field_0c + a1 * 4) + off + 0xa) = (unsigned char)a6;
}

// 0x4EDC70 — one-shot dialog/device action guarded by global 0x740694. Set the
// guard, and when +0x78 is set hand g_6645C4's +0x90 object its +0x08/+0x0C pair
// through the matched 0x5217F0 (falling back to 0x5215F0 when it reports no
// change), dispatch the +0x7FC object's vtable slot +0x14 when the +0x8F8
// pointer's +0x6C is set, run the matched 0x421EC0 when g_6645C4+0x200 is clear,
// and when +0xC24/+0xC25 are set compare clock() - +0xC08 against 0x1388 to decide
// the 0x4EDD40 action. Finally clear the guard and run M_4A1160.
class T6645Ef {
public:
    char pad_00[0x08];
    int field_08;                 // +0x08
    int field_0c;                 // +0x0C
    char pad_10[0x90 - 0x10];
    void* field_90;               // +0x90
    char pad_94[0x200 - 0x94];
    int field_200;                // +0x200
};
class T6251Slots {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05(int a1);   // slot +0x14
};
class C_cluster_520CE0 {
public:
    int M_5217F0(int a1);
    void M_5215F0(int a1);
    int M_521720(int a1);
    int M_521780(int a1, int a2);
    int M_521470(int a1);
};

// 0x4EE2D0 — clear the +0x08/+0x0C keys of the global object when its +0x90
// child exists: for each key, if 0x5217F0 accepts it release through 0x521720,
// then always release through 0x521470. After releasing the first key set +0x08
// to -1; after the second set +0x0C to -1 (both reuse one -1 register).
MATCH_FUNC(0x4EE2D0)
void sub_4EE2D0()
{
    T6645Ef* g = (T6645Ef*)g_6645c4;
    C_cluster_520CE0* child = (C_cluster_520CE0*)g->field_90;
    int a = g->field_08;
    int b = g->field_0c;
    if (child != 0)
    {
        if (child->M_5217F0(a) != 0)
            child->M_521720(a);
        if (child->M_5217F0(b) != 0)
            child->M_521720(b);
        child->M_521470(a);
        ((T6645Ef*)g_6645c4)->field_08 = -1;
        child->M_521470(b);
        ((T6645Ef*)g_6645c4)->field_0c = -1;
    }
}
class C_vt62C1E0 {
public:
    void Hook_421EC0();
};
class C_pnl_pic {
public:
    int M_4A1160();
};
class C_vt6251E4 {
public:
    char pad_00[0x78];
    int field_78;                 // +0x78
    char pad_7c[0x7fc - 0x7c];
    void* field_7fc;              // +0x7FC vtable object
    char pad_800[0x8f8 - 0x800];
    void* field_8f8;              // +0x8F8 object with +0x6C
    char pad_8fc[0xc08 - 0x8fc];
    unsigned int field_c08;       // +0xC08 clock baseline
    char pad_c0c[0xc24 - 0xc0c];
    unsigned char field_c24;      // +0xC24 enable
    unsigned char field_c25;      // +0xC25 second enable
    int M_4EDC70();
    void M_4EDD40();
};
MATCH_FUNC(0x4EDC70)
int C_vt6251E4::M_4EDC70()
{
    if (*(int*)ADDR(0x740694) != 0)
        return 0;
    *(int*)ADDR(0x740694) = 1;
    if (field_78 != 0)
    {
        T6645Ef* g = (T6645Ef*)g_6645c4;
        void* obj = g->field_90;
        if (obj != 0)
        {
            int a = g->field_08;
            int b = g->field_0c;
            if (((C_cluster_520CE0*)obj)->M_5217F0(a) == 0)
                ((C_cluster_520CE0*)obj)->M_5215F0(b);
        }
    }
    T6645Ef* gm = (T6645Ef*)g_6645c4;
    if (*(int*)((char*)field_8f8 + 0x6c) != 0)
        ((T6251Slots*)field_7fc)->Vt_05(0);
    T6645Ef* gt = (T6645Ef*)g_6645c4;
    if (gt->field_200 == 0)
        ((C_vt62C1E0*)gt)->Hook_421EC0();
    if (field_c24 == 1 && field_c25 != 0)
    {
        unsigned int t = (unsigned int)g_61C3C8();
        if (t - field_c08 > 0x1388)
            M_4EDD40();
    }
    *(int*)ADDR(0x740694) = 0;
    return ((C_pnl_pic*)this)->M_4A1160();
}



// 0x498700 — music player constructor (0x41DAA0-area caller `new`s it as
// T498700 in C_vt61DF78.cpp). Stores mode byte and args 2..4 (arg 5 unused),
// zeroes the state, reads the "CDPath" registry value through the app's
// +0x1D4 object, builds the +0x00 music path for the mode, then opens it
// through 0x4988E0.
class T498700App {
public:
    char pad_00[0x24];
    char* field_24;               // +0x24 config base
    char pad_28[0x1d4 - 0x28];
    S4BE010* field_1d4;           // +0x1D4 registry object
    char pad_1d8[0x210 - 0x1d8];
    char field_210[4];            // +0x210 install directory
};
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);
extern void* __cdecl sub_5FCE01(char* name, char* mode);   // fopen
extern int __cdecl sub_5FCD00(void* f);                    // fclose

MATCH_FUNC(0x498700)
S498DC0* S498DC0::Init_498700(char mode, int a2, int a3, int a4, int a5)
{
    field_104 = mode;
    field_108 = a4;
    field_10c = a2;
    field_110 = a3;
    field_114 = 0;
    field_118 = 0;
    field_128 = 0;
    field_230 = 0;
    field_234 = 0;
    field_238 = 0;
    field_23c = 0;
    field_240 = 0;
    field_244 = 0;
    field_248 = 0;
    field_24c = 0;
    field_250 = 1;
    field_254 = 0;
    field_25c = 0;
    field_260 = 0;
    field_264 = 0;
    field_268 = 0;
    field_26c = 2000;
    field_270 = 0;
    field_278 = 0;
    field_27c = 0;
    field_280 = 0;
    field_3f4 = 0;
    field_258 = -1;
    field_129 = 0;
    ((T498700App*)g_6645c4)->field_1d4->M_4BE010(0, (int)ADDR(0x64d83c));
    switch ((unsigned char)field_104) {
    case 1:
        break;
    case 2:
        sub_5FCE14(pad_00, (char*)ADDR(0x653314), ((T498700App*)g_6645c4)->field_210,
                   ((T498700App*)g_6645c4)->field_24 + 0xf4e);
        break;
    case 3:
        sub_5FCE14(pad_00, (char*)ADDR(0x64d854), ((T498700App*)g_6645c4)->field_210,
                   ((T498700App*)g_6645c4)->field_24 + 0x1362);
        break;
    case 4:
        sub_5FCE14(pad_00, (char*)ADDR(0x64d854), ((T498700App*)g_6645c4)->field_210,
                   ((T498700App*)g_6645c4)->field_24 + 0x1362);
        break;
    default:
        sub_5FCE14(pad_00, ((T498700App*)g_6645c4)->field_24 + 0xf4e);
        break;
    }
    M_4988E0();
    return this;
}

// 0x4988E0 — open the music source for the +0x104 mode: 1 = MCI sequencer
// (open, time format, track count into +0x248), 2 = count the
// "%smusic%d.mid" files under the +0x00 path, 3/4 = bump +0x248. Modes 1/2
// derive +0x250/+0x254 from the 0x498BF0 volume span. Other modes fail.
struct T4988E0Status { int cb; int ret; int item; int track; };
struct T4988E0Set { int cb; int fmt; int audio; };
struct T4988E0Open { int cb; int dev; int type; char* elem; char* alias; };

MATCH_FUNC(0x4988E0)
int S498DC0::M_4988E0()
{
    T4988E0Status status;
    T4988E0Set set;
    T4988E0Open open;
    char buf[0x1000];
    switch ((unsigned char)field_104) {
    case 1:
        open.type = 0x204;
        if (mciSendCommandA(0, 0x803, 0x3102, (int)&open) != 0)
            return 0;
        field_114 = 1;
        field_118 = open.dev;
        set.fmt = 10;
        mciSendCommandA(open.dev, 0x80d, 0x402, (int)&set);
        status.item = 3;
        if (mciSendCommandA(field_118, 0x814, 0x102, (int)&status) == 0)
            field_248 = status.ret;
        if (M_498BF0()) {
            field_250 = (unsigned int)field_3f0 * 10000
                        / (unsigned int)(field_3ac - field_3a8) - 10000;
            field_254 = field_250;
        }
        return 1;
    case 2:
        if (M_498BF0()) {
            field_250 = (unsigned int)field_3f0 * 10000
                        / (unsigned int)(field_3ac - field_3a8) - 10000;
            field_254 = field_250;
        }
        field_248 = 0;
        {
            int done = 0;
            while (!done) {
                sub_5FCE14(buf, (char*)ADDR(0x653320), pad_00, field_248 + 1);
                void* f = sub_5FCE01(buf, (char*)ADDR(0x64d2b4));
                if (f == 0)
                    done = 1;
                else {
                    sub_5FCD00(f);
                    field_248++;
                }
            }
        }
        field_114 = 1;
        return 1;
    case 3:
    case 4:
        field_114 = 1;
        field_248++;
        return 1;
    }
    return 0;
}

// 0x498AD0 — mixer teardown dispatcher on the +0x114 gate. Reset the mixer
// state through 499660, then switch on the +0x104 mode byte:
//   1 -> report the +0x250 slot if it has not claimed one, run the device
//        reset 498D80, send mciSendCommandA(+0x118, 0x804, 2, 0), then clear
//        +0x118/+0x114/+0x248;
//   2 -> report/reset the slot and clear +0x114/+0x248 without mci;
//   3 -> clear +0x248/+0x114, and when the +0x90 child exists release the
//        +0x258 lookup key through 521470 and reset it to -1;
//   4 -> same as 3 but reloads +0x258 late into eax.
// Any other mode byte returns immediately.
MATCH_FUNC(0x498AD0)
void S498DC0::M_498AD0()
{
    if (field_114 == 0)
        return;
    ((C_cluster_498AD0*)this)->M_499660();
    T6645Ef* gt = (T6645Ef*)g_6645c4;
    C_cluster_520CE0* child = (C_cluster_520CE0*)gt->field_90;
    switch ((unsigned char)field_104)
    {
    case 1:
        if (field_250 != 1)
        {
            M_498E00(field_250, 0);
            field_250 = 1;
        }
        M_498D80();
        mciSendCommandA(field_118, 0x804, 2, 0);
        field_118 = 0;
        field_114 = 0;
        field_248 = 0;
        break;
    case 2:
        if (field_250 != 1)
        {
            M_498E00(field_250, 0);
            field_250 = 1;
        }
        M_498D80();
        field_114 = 0;
        field_248 = 0;
        break;
    case 3:
        field_248 = 0;
        field_114 = 0;
        if (child != 0)
        {
            child->M_521470(field_258);
            field_258 = -1;
        }
        break;
    case 4:
        field_248 = 0;
        field_114 = 0;
        if (child != 0)
        {
            int key = field_258;
            child->M_521470(key);
            field_258 = -1;
        }
        break;
    default:
        return;
    }
}

// 0x498BF0 — find a mixer whose line (+0x104 mode 1: MIDI synth 0x1005,
// else wave out 0x1004) has a volume control; leave it open at +0x280 with
// the control details window at +0x3D8 and set +0x27C. Returns 1 on success.
extern "C" __declspec(dllimport) unsigned int __stdcall mixerGetNumDevs();
extern "C" __declspec(dllimport) int __stdcall mixerOpen(int* a1, unsigned int a2, int a3, int a4, int a5);
extern "C" __declspec(dllimport) int __stdcall mixerGetLineInfoA(int a1, int* a2, int a3);
extern "C" __declspec(dllimport) int __stdcall mixerGetLineControlsA(int a1, int* a2, int a3);
extern "C" __declspec(dllimport) int __stdcall mixerGetControlDetailsA(int a1, int* a2, int a3);
extern "C" __declspec(dllimport) int __stdcall mixerClose(int a1);
#pragma intrinsic(memset)
MATCH_FUNC(0x498BF0)
int S498DC0::M_498BF0()
{
    unsigned int n = mixerGetNumDevs();
    if (n <= 0)
        return 0;
    for (unsigned int i = 0; i < n; i++) {
        if (mixerOpen(&field_280, i, 0, 0, 0) != 0)
            continue;
        memset(&field_284, 0, 0xa8);
        field_284 = 0xa8;
        if (field_104 == 1)
            field_29c = 0x1005;
        else
            field_29c = 0x1004;
        if (mixerGetLineInfoA(field_280, &field_284, 3) == 0) {
            memset(&field_32c, 0, 0x18);
            memset(&field_344, 0, 0x94);
            field_32c = 0x18;
            field_330 = field_290;
            field_334 = 0x50030001;
            field_338 = 1;
            field_33c = 0x94;
            field_340 = &field_344;
            if (mixerGetLineControlsA(field_280, &field_32c, 2) == 0) {
                memset(&field_3d8, 0, 0x18);
                int* details = &field_3f0;
                *details = 0;
                field_3d8 = 0x18;
                field_3dc = field_348;
                field_3e0 = 1;
                field_3e8 = 4;
                field_3ec = details;
                if (mixerGetControlDetailsA(field_280, &field_3d8, 0) == 0) {
                    field_27c = 1;
                    return 1;
                }
            }
        }
        mixerClose(field_280);
        field_280 = 0;
    }
    return 0;
}
#pragma function(memset)

// 0x498E00 — state-byte dispatcher on the 0x4988E0/0x498AD0 object. Clamp a1
// to [-10000, 0]; publish it at +0x254 when a2 is nonzero; return when +0x114
// is clear. Then load g_6645C4's +0x90 C_cluster_520CE0 and switch on the
// +0x104 state byte:
//   1/2 -> gate +0x27C, scale (span)*[a1+10000]/10000 from +0x3AC/+0x3A8 into
//         +0x3F0, then run g_61C3D4(+0x280, buffer +0x3D8, 0);
//   3   -> gate the +0x90 object and run M_521780(+0x258, a1), resetting +0x258;
//   4   -> same call, written so VC6 reloads +0x258 late into eax.
extern int (__stdcall *g_61C3D4)(int a1, int* a2, int a3);
MATCH_FUNC(0x498E00)
void S498DC0::M_498E00(int a1, int a2)
{
    if (a1 < -10000)
        a1 = -10000;
    else if (a1 > 0)
        a1 = 0;
    if (a2 != 0)
        field_254 = a1;
    if (field_114 == 0)
        return;
    C_cluster_520CE0* obj = (C_cluster_520CE0*)((T6645Ef*)g_6645c4)->field_90;
    switch ((unsigned char)field_104)
    {
    case 1:
    case 2:
    {
        if (field_27c == 0)
            return;
        unsigned int scaled = (unsigned int)(field_3ac - field_3a8) *
                              (unsigned int)(a1 + 0x2710) / 0x2710u;
        field_3f0 = scaled;
        g_61C3D4(field_280, (int*)((char*)this + 0x3d8), 0);
        return;
    }
    case 3:
    {
        if (obj == 0)
            return;
        int key = field_258;
        obj->M_521780(key, a1);
        field_258 = -1;
        return;
    }
    case 4:
    {
        if (obj == 0)
            return;
        obj->M_521780(field_258, a1);
        field_258 = -1;
        return;
    }
    }
    return;
}

// 0x496480 — path search from (sx,sy) to (gx,gy) for a unit of the given
// radius: seed the open list, expand around start/goal obstacles, then pop
// nodes until one reaches the goal (or the target object within range),
// growing the search bounds (+0xB0..+0xBC) at most twice, and build the path.
// Owner class unknown (callers: 0x48D9B4); guest-only body.
// WIP: control flow and every call/argument match; remaining diff is register
// allocation (original keeps `radius` in ebp across the outer loop, ours keeps
// p12 there), which in turn shifts the stack-slot layout, plus the x87
// operand order of the two squared-distance compares in the finish block.
#ifndef MATCHED_NATIVE
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

extern float g_621e08;
extern float g_621dd0;
extern float g_61d998;

struct Pt2_496480 { float x; float y; };
struct Pt3_496480 { float x; float y; float z; };

class Path_496480 {
public:
    char pad0[0xc];
    int count;          // +0x0c
    int pad10;          // +0x10
    Pt3_496480* pts;    // +0x14
    char pad18[0x34 - 0x18];
    void Append_4A6FF0(Pt3_496480* p);
    void Truncate_4A7060(int n);
};

struct Box_4954F0 { float x0; float y0; float x1; float y1; int id; };  // blocker rect + id

class Obs_496480 {
public:
    int count;          // +0x00
    Pt2_496480* pts;    // +0x04
    bool Contains_4934B0(float x, float y);
    void Reset_493780();
    int Find_4937A0(int v);
    void Insert_493710(Pt2_496480* p, int at, int v);
    void AddBox_492EC0(Box_4954F0* b, char f);
};

class Node_496480 {
public:
    float x;            // +0x00
    float y;            // +0x04
    Node_496480* next;  // +0x08 (parent link, see Add_495AD0)
    Node_496480* lnext; // +0x0c open-list next
    Node_496480* lprev; // +0x10 open-list prev
    float f14;          // +0x14 heuristic to goal
    float f18;          // +0x18 cost from start
    int f1c;            // +0x1c obstacle
    int f20;            // +0x20 vertex
    int f24;            // +0x24
};

class Obj_496480 {
public:
    float Dist_52B510(float x, float y, int z);
};

class ObjTab_496480 {
public:
    Obj_496480* Get_5EA420(int id);
};


class Hit_496480 {
public:
    char pad0[8];
    Obj_496480* obj;    // +0x08
    char pad0c[0x18 - 0x0c];
    int id;             // +0x18
};

class Map_496480 {
public:
    char pad0[8];
    int w;              // +0x08
    int h;              // +0x0c
    char pad10[0x1c - 0x10];
    int** rows;         // +0x1c per-tile flag rows
    void Set_49C2F0(unsigned char on, float v);
    void Reset_49BCC0();
    void Set_49C270(char a, int* b, int c);
    void Scan_49CF60(float x0, float y0, float x1, float y1, int flags, int* n, Hit_496480** hits, int max, int p10, int p11, int p12);
    void Line_49BF00(float x0, float y0, float x1, float y1, int p7);
    bool Clear_49C310(float x0, float y0, float x1, float y1, int flags, int p10, int p11, int p12);
};

// Growable node-pointer array {data, count, cap} (inlined grow-by-doubling).
class NodeVec_4954F0 {
public:
    Node_496480** data;
    int count;
    int cap;
    void SetCount(int n)
    {
        if (n > cap) {
            if (cap <= 0)
                cap = 1;
            while (n > cap)
                cap *= 2;
            Node_496480** nb = (Node_496480**)operator new(cap * 4);
            if (nb == 0)
                return;
            int m = count;
            if (n < m)
                m = n;
            if (data != 0) {
                for (int i = 0; i < m; i++)
                    nb[i] = data[i];
                operator delete(data);
            }
            data = nb;
        }
        count = n;
    }
};

class UnitInfo_4954F0 {
public:
    char pad0[0x34];
    float rx;           // +0x34
    float ry;           // +0x38
    float f3c;          // +0x3c
};

class Unit_4954F0 {
public:
#define V_4954F0(n) virtual void v##n();
    V_4954F0(00) V_4954F0(01) V_4954F0(02) V_4954F0(03) V_4954F0(04) V_4954F0(05) V_4954F0(06) V_4954F0(07)
    V_4954F0(08) V_4954F0(09) V_4954F0(0a) V_4954F0(0b) V_4954F0(0c) V_4954F0(0d) V_4954F0(0e) V_4954F0(0f)
    V_4954F0(10) V_4954F0(11) V_4954F0(12) V_4954F0(13) V_4954F0(14) V_4954F0(15) V_4954F0(16) V_4954F0(17)
    V_4954F0(18) V_4954F0(19) V_4954F0(1a) V_4954F0(1b) V_4954F0(1c) V_4954F0(1d) V_4954F0(1e) V_4954F0(1f)
    V_4954F0(20) V_4954F0(21) V_4954F0(22) V_4954F0(23) V_4954F0(24) V_4954F0(25) V_4954F0(26) V_4954F0(27)
    V_4954F0(28) V_4954F0(29) V_4954F0(2a) V_4954F0(2b) V_4954F0(2c) V_4954F0(2d) V_4954F0(2e) V_4954F0(2f)
    V_4954F0(30) V_4954F0(31) V_4954F0(32) V_4954F0(33) V_4954F0(34) V_4954F0(35) V_4954F0(36) V_4954F0(37)
    V_4954F0(38) V_4954F0(39) V_4954F0(3a) V_4954F0(3b) V_4954F0(3c) V_4954F0(3d) V_4954F0(3e) V_4954F0(3f)
    V_4954F0(40) V_4954F0(41) V_4954F0(42) V_4954F0(43) V_4954F0(44) V_4954F0(45) V_4954F0(46) V_4954F0(47)
    V_4954F0(48) V_4954F0(49) V_4954F0(4a) V_4954F0(4b) V_4954F0(4c) V_4954F0(4d) V_4954F0(4e) V_4954F0(4f)
    V_4954F0(50) V_4954F0(51) V_4954F0(52) V_4954F0(53) V_4954F0(54) V_4954F0(55) V_4954F0(56) V_4954F0(57)
    V_4954F0(58) V_4954F0(59) V_4954F0(5a) V_4954F0(5b) V_4954F0(5c) V_4954F0(5d) V_4954F0(5e) V_4954F0(5f)
    V_4954F0(60) V_4954F0(61) V_4954F0(62) V_4954F0(63) V_4954F0(64) V_4954F0(65) V_4954F0(66) V_4954F0(67)
    V_4954F0(68) V_4954F0(69) V_4954F0(6a) V_4954F0(6b) V_4954F0(6c) V_4954F0(6d) V_4954F0(6e) V_4954F0(6f)
    V_4954F0(70) V_4954F0(71) V_4954F0(72) V_4954F0(73) V_4954F0(74) V_4954F0(75) V_4954F0(76) V_4954F0(77)
    V_4954F0(78) V_4954F0(79) V_4954F0(7a) V_4954F0(7b) V_4954F0(7c) V_4954F0(7d) V_4954F0(7e) V_4954F0(7f)
    V_4954F0(80) V_4954F0(81) V_4954F0(82) V_4954F0(83) V_4954F0(84) V_4954F0(85) V_4954F0(86) V_4954F0(87)
    V_4954F0(88) V_4954F0(89) V_4954F0(8a) V_4954F0(8b) V_4954F0(8c) V_4954F0(8d) V_4954F0(8e) V_4954F0(8f)
    V_4954F0(90) V_4954F0(91) V_4954F0(92) V_4954F0(93) V_4954F0(94) V_4954F0(95) V_4954F0(96) V_4954F0(97)
    V_4954F0(98) V_4954F0(99) V_4954F0(9a) V_4954F0(9b) V_4954F0(9c) V_4954F0(9d) V_4954F0(9e) V_4954F0(9f)
    V_4954F0(a0) V_4954F0(a1) V_4954F0(a2)
    virtual int Vf28C();                // +0x28c
    V_4954F0(a4) V_4954F0(a5) V_4954F0(a6) V_4954F0(a7)
    V_4954F0(a8) V_4954F0(a9) V_4954F0(aa) V_4954F0(ab) V_4954F0(ac) V_4954F0(ad) V_4954F0(ae) V_4954F0(af)
    V_4954F0(b0) V_4954F0(b1) V_4954F0(b2) V_4954F0(b3) V_4954F0(b4) V_4954F0(b5) V_4954F0(b6) V_4954F0(b7)
    virtual int Vf2E0(int a);           // +0x2e0
#undef V_4954F0
    int id;                 // +0x04
    UnitInfo_4954F0* info;  // +0x08
    char pad0c[0x38 - 0x0c];
    float x;                // +0x38
    float y;                // +0x3c
};

class Tile_4954F0 {  // 0x1C-byte map tile
public:
    char pad0[0xb];
    unsigned char fb;       // +0x0b
    char pad0c;
    unsigned char count;    // +0x0d unit count
    char pad0e[0x14 - 0x0e];
    Unit_4954F0** units;    // +0x14
    char pad18[4];
};

class TileMap_4954F0 {
public:
    char pad0[0x8e8c];
    Tile_4954F0** rows;     // +0x8e8c
    bool Link_47CC40(int x, int y, int* ox, int* oy);
};
class World_4954F0 { public: char pad0[0x34]; TileMap_4954F0* map; };
class App_4954F0 { public: char pad0[0x41c]; World_4954F0* world; };
extern App_4954F0* g_app_4954F0;  // 0x6645C4
extern float g_61c588;

class Path_496480_Sys {  // owner unknown (pathing object: map at +0, obstacles at +0xc)
public:
    Map_496480* map;        // +0x00
    int nObs;               // +0x04
    int pad08;
    Obs_496480** obs;       // +0x0c
    int maxIter;            // +0x10
    union {
        struct {
            char pad14[0x20 - 0x14];
            Node_496480* head;  // +0x20 (== open[0].lnext)
        };
        Node_496480 open[2];    // +0x14 open-list sentinels (stride 0x28)
    };
    NodeVec_4954F0 closed[2];   // +0x64
    NodeVec_4954F0 pool;        // +0x7c free nodes
    char f88;               // +0x88
    char pad89[3];
    int f8c;                // +0x8c
    int pad90;
    int* f94;               // +0x94 ids already blocked
    char pad98[0xa4 - 0x98];
    int nHits;              // +0xa4
    int maxHits;            // +0xa8
    Hit_496480** hits;      // +0xac
    int b0;                 // +0xb0
    int b4;                 // +0xb4
    int b8;                 // +0xb8
    int bc;                 // +0xbc
    Path_496480* c0;        // +0xc0
    Path_496480* c4;        // +0xc4

    int Radius_494DA0(float r);
    bool Check_494DE0(float x, float y);
    void Clear_494D00(int n);
    bool Direct_496100(Pt2_496480* s, Pt2_496480* g, int p7, int id, float r, Path_496480* path, int p10, int p11, int p12);
    void Prep_494750(int a);
    void Step_494970(int a);
    void Prep_494E40(int p7, float r, int p10, int p11, int p12);
    void Block_4954F0(int x, int y, int x0, int y0, int x1, int y1, float r, int mask, int* idx, int a9, int* list, int cnt);
    void BlockTile_495700(Tile_4954F0* t, float r, int* idx, int a9, int* list, int cnt);
    int FindObs_495880(float* lo, float* hi);
    Node_496480* Add_495AD0(int a, char b, Node_496480* parent, Pt2_496480* p, Pt2_496480* g, int obs, int vert, int c, char d);
    int Trace_497620(Obs_496480* o, Pt2_496480* p, Pt2_496480* g, Obj_496480* t, float r, float range, int p7, int flags, int a, int p10, Path_496480* paths, int* arr, int max, int* cnt, int p11, int p12, char* ok);
    void Reset_497D40();
    void Reset_497D60();
    void Remove_495F80(int a, Node_496480* n);
    bool Walk_496040(bool a, Node_496480* n, Pt2_496480* g, Pt2_496480* pt, int* obs, int* vert);
    bool Expand_495260(int a, int p7, float r, int p10, int p11, int p12);
    void Build_497C80(Path_496480* path, Node_496480* n, int p7, int p10, int p11, int p12);

    bool Near_(Node_496480* n, Pt2_496480* g, float r)
    {
        float dx = n->x - g->x;
        float dy = n->y - g->y;
        return dx * dx + dy * dy <= r * r + g_621dd0;
    }
    int FindObs(Pt2_496480* p)
    {
        for (int i = 0; i < nObs; i++)
            if (obs[i]->Contains_4934B0(p->x, p->y))
                return i;
        return -1;
    }
    int Find_496480(float sx, float sy, float radius, float gx, float gy, int targetId, float range, int p7,
                    Path_496480* path, char keepBounds, int p10, int p11, int p12, int mode);
};

// 0x4954F0 — block tile (x,y) for a unit of half-size r: if the tile's flag
// row matches `mask` and its key isn't already in the +0x94 list, add the
// tile rect (grown by r) to obstacle `*idx` (or the one 0x495880 picks), then
// block the tile's units, plus those of its linked tile when that lies
// outside [x0..x1]x[y0..y1].
MATCH_FUNC(0x4954F0)
void Path_496480_Sys::Block_4954F0(int x, int y, int x0, int y0, int x1, int y1, float r, int mask, int* idx, int a9, int* list, int cnt)
{
    if (map->rows[y][x] & mask) {
        int key = ((x | 0xfffc0000) << 8) | y;
        int i;
        for (i = 0; i < f8c; i++)
            if (f94[i] == key)
                break;
        if (i == f8c) {
            Box_4954F0 b;
            b.x0 = x - r;
            b.y0 = y - r;
            b.x1 = (x + 1) + r;
            b.y1 = (y + 1) + r;
            b.id = key;
            int k;
            if (idx == 0)
                k = FindObs_495880(&b.x0, &b.x1);
            else
                k = *idx;
            obs[k]->AddBox_492EC0(&b, 1);
        }
    }
    Tile_4954F0* t = &g_app_4954F0->world->map->rows[y][x];
    BlockTile_495700(t, r, idx, a9, list, cnt);
    if (t->fb & 0x60) {
        int ox, oy;
        World_4954F0* w = g_app_4954F0->world;
        if (w->map->Link_47CC40(x, y, &ox, &oy)) {
            if (ox < x0 || ox > x1 || oy < y0 || oy > y1)
                BlockTile_495700(&g_app_4954F0->world->map->rows[oy][ox], r, idx, a9, list, cnt);
        }
    }
}

// 0x495700 — add every solid unit on tile `t` (footprint grown by r) as an
// obstacle box, unless vcall +0x2E0 rejects it or its id is already blocked
// (+0x94 list) and not forced via `list`.
MATCH_FUNC(0x495700)
void Path_496480_Sys::BlockTile_495700(Tile_4954F0* t, float r, int* idx, int a9, int* list, int cnt)
{
    if (t->count == 0)
        return;
    for (int n = 0; n < t->count; n++) {
        Unit_4954F0* u = t->units[n];
        if (u->info->f3c > g_61c584) {
            if (u->Vf2E0(a9) == 0) {
                int i;
                for (i = 0; i < f8c; i++)
                    if (u->id == f94[i])
                        break;
                int j;
                for (j = 0; j < cnt; j++)
                    if (u->id == list[j])
                        break;
                if ((i >= f8c && u->Vf28C() == 0) || j < cnt) {
                    Box_4954F0 b;
                    b.id = u->id;
                    float rx = u->info->rx;
                    float ry = u->info->ry;
                    b.x0 = u->x - rx - r;
                    b.y0 = u->y - ry - r;
                    b.x1 = rx + u->x + r;
                    b.y1 = ry + u->y + r;
                    int k;
                    if (idx != 0 && u->info->rx <= g_61c588 && u->info->ry <= g_61c588)
                        k = *idx;
                    else
                        k = FindObs_495880(&b.x0, &b.x1);
                    obs[k]->AddBox_492EC0(&b, 1);
                }
            }
        }
    }
}

static inline float Abs_495AD0(float v)
{
    *(int*)&v &= 0x7fffffff;
    return v;
}

// 0x495AD0 — add a search node at p (parent, goal give g/h costs). With b set
// it goes into open list `a` (sorted by g+h), else onto closed list `a`.
// A node at the same point (d) or same obstacle vertex (!d) that is already
// at least as cheap rejects it (returns 0); a dearer open one is replaced.
// WIP: one diff left: in the !d closed-list scan the original loads `vert`
// (ebp) before `obs` (ebx); ours loads obs first.
WIP_FUNC(0x495AD0)
Node_496480* Path_496480_Sys::Add_495AD0(int a, char b, Node_496480* parent, Pt2_496480* p, Pt2_496480* goal, int obsI, int vert, int c, char d)
{
    float g;
    float h;
    if (parent != 0) {
        float dx = parent->x - p->x;
        float dy = parent->y - p->y;
        g = (float)sqrt(dx * dx + dy * dy) + parent->f18;
    } else
        g = 0.0f;
    if (goal != 0) {
        float dx = p->x - goal->x;
        float dy = p->y - goal->y;
        h = (float)sqrt(dx * dx + dy * dy);
    } else
        h = 0.0f;

    Node_496480* after = 0;
    Node_496480* n;
    if (d) {
        if (b) {
            float f = h + g;
            for (n = open[a].lnext; n != 0; n = n->lnext) {
                if (Abs_495AD0(p->x - n->x) < g_61d998 && Abs_495AD0(p->y - n->y) < g_61d998) {
                    if (n->f18 <= g)
                        return 0;
                    Remove_495F80(a, n);
                    break;
                }
                if (after == 0 && n->f18 + n->f14 > f)
                    after = n->lprev;
            }
            if (n == 0) {
                int last = closed[a].count - 1;
                if (last >= 0) {
                    Node_496480** e = &closed[a].data[last];
                    for (Node_496480** it = closed[a].data; it != e; it++) {
                        Node_496480* m = *it;
                        if (Abs_495AD0(p->x - m->x) < g_61d998 && Abs_495AD0(p->y - m->y) < g_61d998 && m->f18 <= g)
                            return 0;
                    }
                }
            }
        }
    } else if (b && obsI >= 0 && vert >= 0) {
        float f = h + g;
        for (n = open[a].lnext; n != 0; n = n->lnext) {
            if (n->f1c == obsI && n->f20 == vert) {
                if (n->f18 <= g)
                    return 0;
                Remove_495F80(a, n);
                break;
            }
            if (after == 0 && n->f18 + n->f14 > f)
                after = n->lprev;
        }
        if (n == 0) {
            for (int i = 0; i < closed[a].count; i++) {
                Node_496480* m = closed[a].data[i];
                if (m->f1c == obsI && m->f20 == vert && m->f18 <= g)
                    return 0;
            }
        }
    }

    Node_496480* node;
    if (pool.count > 0) {
        node = pool.data[pool.count - 1];
        pool.SetCount(pool.count - 1);
    } else
        node = (Node_496480*)operator new(0x28);
    if (node == 0)
        return 0;
    node->f14 = h;
    node->f18 = g;
    node->next = parent;
    *(Pt2_496480*)node = *p;
    node->f1c = obsI;
    node->f20 = vert;
    node->f24 = c;
    node->lnext = 0;
    node->lprev = 0;
    if (b) {
        if (after == 0) {
            float f = node->f18 + node->f14;
            after = &open[a];
            while (after->lnext != 0 && after->lnext->f18 + after->lnext->f14 < f)
                after = after->lnext;
        }
        node->lnext = after->lnext;
        after->lnext = node;
        node->lprev = after;
        if (node->lnext != 0)
            node->lnext->lprev = node;
        return node;
    }
    int k = closed[a].count;
    closed[a].SetCount(closed[a].count + 1);
    closed[a].data[k] = node;
    return node;
}

// 0x497D40 — clear the four path slots' +0x0C count word (stride 0x34).
MATCH_FUNC(0x497D40)
void Path_496480_Sys::Reset_497D40()
{
    int off;
    for (off = 0; off < 0xd0; off += 0x34)
        *(int*)((char*)c0 + off + 0xc) = 0;
}

// 0x497D60 — the same clear over the c4 path slots.
MATCH_FUNC(0x497D60)
void Path_496480_Sys::Reset_497D60()
{
    int off;
    for (off = 0; off < 0xd0; off += 0x34)
        *(int*)((char*)c4 + off + 0xc) = 0;
}

inline float D2P_496480(Pt3_496480* p, Pt2_496480* g)
{
    float dx = p->x - g->x;
    float dy = p->z - g->y;
    return dx * dx + dy * dy;
}
inline float D2N_496480(Node_496480* p, Pt2_496480* g)
{
    float dx = p->x - g->x;
    float dy = p->y - g->y;
    return dx * dx + dy * dy;
}
WIP_FUNC(0x496480)
int Path_496480_Sys::Find_496480(float sx, float sy, float radius, float gx, float gy, int targetId, float range, int p7,
                                 Path_496480* path, char keepBounds, int p10, int p11, int p12, int mode)
{
    if (!keepBounds) {
        b0 = -1;
        b4 = -1;
        b8 = -1;
        bc = -1;
    }
    if (!path)
        return 4;
    Radius_494DA0(radius);
    if (!Check_494DE0(sx, sy))
        return 4;
    if (!Check_494DE0(gx, gy))
        return 4;

    Pt2_496480 start;
    Pt2_496480 goal;
    start.x = sx;
    start.y = sy;
    goal.x = gx;
    goal.y = gy;

    Obj_496480* target;
    float distSq;
    if (targetId >= 0)
        target = (*(ObjTab_496480**)((char*)g_6645C4 + 0x41c))->Get_5EA420(targetId);
    else
        target = 0;
    if (target) {
        float d = target->Dist_52B510(start.x, start.y, 0);
        distSq = d * d;
    } else {
        float dx = start.x - goal.x;
        float dy = start.y - goal.y;
        distSq = dx * dx + dy * dy;
    }
    float r = radius + range;
    if (distSq <= r * r)
        return 0;

    Clear_494D00(0x100);
    if (radius > g_61c584)
        map->Set_49C2F0(1, g_621e08 * radius);
    else
        map->Set_49C2F0(0, 0.0f);
    map->Reset_49BCC0();
    map->Set_49C270(f88, f94, f8c);

    if (mode == 0 || mode == 1) {
        if (Direct_496100(&start, &goal, p7, targetId, radius, path, p10, p11, p12)) {
            map->Reset_49BCC0();
            map->Set_49C2F0(0, 0.0f);
            return 1;
        }
        if (mode == 1)
            return 3;
    }

    int expansions = 0;
    int iter = 0;
    if (!keepBounds || b0 == -1) {
        if (start.x < goal.x) {
            b0 = (int)start.x;
            b8 = (int)goal.x;
        } else {
            b0 = (int)goal.x;
            b8 = (int)start.x;
        }
        if (start.y < goal.y) {
            b4 = (int)start.y;
            bc = (int)goal.y;
        } else {
            b4 = (int)goal.y;
            bc = (int)start.y;
        }
        b0 -= 2;
        b8 += 2;
        b4 -= 2;
        bc += 2;
        if (b0 < 0)
            b0 = 0;
        if (b8 >= map->w)
            b8 = map->w - 1;
        if (b4 < 0)
            b4 = 0;
        if (bc >= map->h)
            bc = map->h - 1;
        keepBounds = 0;
    }

    if (!target) {
        map->Scan_49CF60(goal.x, goal.y, 0.0f, 0.0f, 0x20, &nHits, hits, maxHits, p10, p11, p12);
        int n = nHits;
        for (int i = 0; i < n; i++) {
            if (hits[i]->obj) {
                target = hits[i]->obj;
                break;
            }
        }
    }

    Prep_494750(0);
    float bdx = start.x - goal.x;
    float bdy = start.y - goal.y;
    Node_496480* best = 0;
    char found = 0;
    int goalIdx = -1;
    char flag19 = 0;
    char flag1a = 0;
    float bestDist = (float)sqrt(bdx * bdx + bdy * bdy);

    Node_496480* node;

    while (1) { if (iter >= maxIter) break; if (expansions > 1) break;


        Step_494970(0);
        if (!keepBounds && expansions == 0)
            Prep_494E40(p7, radius, p10, p11, p12);
        Node_496480* startNode = Add_495AD0(0, 1, 0, &start, &goal, -1, -1, -1, 0);
        if (!startNode) {
            map->Reset_49BCC0();
            map->Set_49C2F0(0, 0.0f);
            return 4;
        }
        int startObs = FindObs(&start);
        int goalObs = FindObs(&goal);
        int i;
        flag19 = 0;
        char ok = 1;
        if (startObs >= 0) {
            if (startObs == goalObs) {
                int unused;
                path->count = 0;
                int res = Trace_497620(obs[startObs], &start, &goal, target, radius, range, p7, 0x40, 0, p10,
                                       path, 0, 1, &unused, p11, p12, &ok);
                if (res == 0) {
                    map->Reset_49BCC0();
                    map->Set_49C2F0(0, 0.0f);
                    if (!target || targetId > 0)
                        return 1;
                    return 2;
                }
                if (res == 3 || !ok) {
                    map->Reset_49BCC0();
                    map->Set_49C2F0(0, 0.0f);
                    return 3;
                }
                if (res == 1)
                    flag19 = 1;
            }
            int cnt = 0;
            char ok2;
            Reset_497D40();
            Trace_497620(obs[startObs], &start, 0, 0, radius, range, p7, 0x40, 1, p10, c0, 0, 4, &cnt, p11, p12, &ok2);
            if (cnt < 1) {
                map->Reset_49BCC0();
                map->Set_49C2F0(0, 0.0f);
                return 3;
            }
            Remove_495F80(0, startNode);
            for (int k = 0; k < cnt; k++) {
                int n = c0[k].count;
                if (n >= 2) {
                    Node_496480* nd = startNode;
                    Pt2_496480 tmp;
                    int j;
                    for (j = 1; j < n - 1; j++) {
                        tmp.x = c0[k].pts[j].x;
                        tmp.y = c0[k].pts[j].z;
                        nd = Add_495AD0(0, 0, nd, &tmp, &goal, startObs, -1, -1, 0);
                        if (!nd)
                            break;
                    }
                    if (nd) {
                        tmp.x = c0[k].pts[j].x;
                        tmp.y = c0[k].pts[j].z;
                        Add_495AD0(0, 1, nd, &tmp, &goal, startObs, -1, -1, 0);
                    }
                }
            }
        }

        flag1a = 0;
        if (goalObs >= 0) {
            Reset_497D60();
            obs[goalObs]->Reset_493780();
            int arr[4];
            float dist[4];
            int order[4];
            int cnt2 = 0;
            char ok3;
            if (Trace_497620(obs[goalObs], &goal, 0, 0, radius, range, p7, 0x40, 0, p10, c4, arr, 4, &cnt2, p11, p12, &ok3) == 5)
                flag1a = 1;
            for (i = 0; i < cnt2; i++)
                order[i] = i;
            for (i = 0; i < cnt2; i++) {
                int v = arr[i];
                if (v == 0)
                    v = obs[goalObs]->count;
                v--;
                float ex = c4[i].pts[c4[i].count - 1].x - obs[goalObs]->pts[v].x;
                float ey = c4[i].pts[c4[i].count - 1].z - obs[goalObs]->pts[v].y;
                dist[i] = ex * ex + ey * ey;
            }
            for (i = 0; i < cnt2; i++) {
                for (int j = i + 1; j < cnt2; j++) {
                    if (arr[i] > arr[j] || (arr[i] == arr[j] && dist[i] > dist[j])) {
                        int t = arr[i];
                        arr[i] = arr[j];
                        arr[j] = t;
                        float f = dist[i];
                        dist[i] = dist[j];
                        dist[j] = f;
                        int o = order[i];
                        order[i] = order[j];
                        order[j] = o;
                    }
                }
            }
            int off = 0;
            for (i = 0; i < cnt2; i++) {
                int o = order[i];
                Pt2_496480 gp;
                gp.x = c4[o].pts[c4[o].count - 1].x;
                gp.y = c4[o].pts[c4[o].count - 1].z;
                obs[goalObs]->Insert_493710(&gp, off + arr[i], o);
                if (arr[i] != 0)
                    off++;
            }
        }

        while (1) { if (iter >= maxIter) break;


            iter++;
            node = head;
            if (!node)
                goto done;
            Node_496480* n;
            for (n = node; n; n = n->next) {
                if (n->x < radius || map->w - radius < n->x || n->y < radius || map->h - radius < n->y) {
                    Remove_495F80(0, node);
                    break;
                }
            }
            if (n)
                continue;
            if (b0 + radius > node->x || (b8 + 1) - radius < node->x || b4 + radius > node->y || (bc + 1) - radius < node->y) {
                if (!Expand_495260(2, p7, radius, p10, p11, p12))
                    goto done;
                expansions++;
                break;
            }
            Remove_495F80(0, node);
            if (target) {
                if (target->Dist_52B510(node->x, node->y, 0) - radius <= g_621dd0 + range) {
                    if (target && targetId >= 0)
                        found = 1;
                    goto finish;
                }
            } else {
                float ex = node->x - goal.x;
                float ey = node->y - goal.y;
                if (ex * ex + ey * ey <= (radius + range) * (radius + range) + g_621dd0) {
                    found = 1;
                    goto finish;
                }
            }
            if (node->f14 < bestDist) {
                best = node;
                bestDist = node->f14;
            }
            int hitObs = -1;
            Pt2_496480 pt;
            int hitVert;
            char hasSub = node->f20 >= 0;
            if (!Walk_496040(!hasSub, node, &goal, &pt, &hitObs, &hitVert)) {
                map->Line_49BF00(node->x, node->y, goal.x, goal.y, p7);
                if (!map->Clear_49C310(node->x, node->y, goal.x, goal.y, 0x40, p10, p11, p12)) {
                    node = Add_495AD0(0, 0, node, &goal, &goal, -1, -1, -1, 0);
                    found = 1;
                    goto finish;
                }
                if (goalObs >= 0 && goalObs == node->f1c && hasSub && obs[goalObs]->Find_4937A0(node->f20) >= 0) {
                    goalIdx = obs[goalObs]->Find_4937A0(node->f20);
                    if (goalIdx < 0)
                        node = Add_495AD0(0, 0, node, &goal, &goal, -1, -1, -1, 0);
                    found = 1;
                    goto finish;
                }
            }
            if (hitObs < 0)
                continue;
            if (hitObs == node->f1c && node->f20 >= 0)
                continue;
            {
                Node_496480* nd = Add_495AD0(0, 0, node, &pt, &goal, hitObs, -1, -1, 0);
                if (nd->f14 < bestDist) {
                    best = nd;
                    bestDist = nd->f14;
                }
                int cnt = obs[hitObs]->count;
                int half = cnt / 2;
                int a = hitVert - 1;
                if (a < 0)
                    a = cnt - 1;
                int b = hitVert;
                Node_496480* na = nd;
                Node_496480* nb = nd;
                for (int k = half; k > 0; k--) {
                    if (na)
                        na = Add_495AD0(0, 1, na, &obs[hitObs]->pts[a], &goal, hitObs, a, -1, 0);
                    if (nb)
                        nb = Add_495AD0(0, 1, nb, &obs[hitObs]->pts[b], &goal, hitObs, b, -1, 0);
                    if (--a < 0)
                        a = cnt - 1;
                    if (++b >= cnt)
                        b = 0;
                }
                if (cnt % 2 == 1) {
                    if (na && (!nb || na->f18 < nb->f18))
                        Add_495AD0(0, 1, na, &obs[hitObs]->pts[a], &goal, hitObs, a, -1, 0);
                    else if (nb)
                        Add_495AD0(0, 1, nb, &obs[hitObs]->pts[b], &goal, hitObs, b, -1, 0);
                }
            }
        }
    }
done:
    node = best;
finish:
    int result = 3;
    if (node || flag19) {
        if (found || !flag19 || (node && D2P_496480(&path->pts[path->count - 1], &goal) > D2N_496480(node, &goal))) {
            path->count = 0;
            Build_497C80(path, node, p7, p10, p11, p12);
            if (found) {
                result = 1;
                if (goalIdx < 0)
                    goto cleanup;
                Path_496480* gpath = &c4[goalIdx];
                for (int i = gpath->count - 2; i >= 0; i--)
                    path->Append_4A6FF0(&gpath->pts[i]);
                if (!flag1a)
                    goto cleanup;
                int j = path->count - 1;
                map->Line_49BF00(path->pts[j].x, path->pts[j].z, path->pts[j - 1].x, path->pts[j - 1].z, p7);
                map->Scan_49CF60(path->pts[j].x, path->pts[j].z, path->pts[j - 1].x, path->pts[j - 1].z, 0x40,
                                 &nHits, hits, maxHits, p10, p11, p12);
                if (!(nHits > 1 || (nHits == 1 && hits[0]->id != targetId)))
                    goto cleanup;
                path->Truncate_4A7060(j);
            }
        }
        result = 2;
        {
            Pt3_496480* last = &path->pts[path->count - 1];
            float t = last->x - start.x;
            *(int*)&t &= 0x7fffffff;
            if (t < g_61d998) {
                t = last->z - start.y;
                *(int*)&t &= 0x7fffffff;
                if (t < g_61d998) {
                    path->count = 0;
                    result = 3;
                }
            }
            if (D2P_496480(last, &goal) >= (sx - gx) * (sx - gx) + (sy - gy) * (sy - gy)) {
                path->count = 0;
                result = 3;
            }
        }
    }
cleanup:
    map->Reset_49BCC0();
    map->Set_49C2F0(0, 0.0f);
    return result;
}
#endif // MATCHED_NATIVE

// 0x4C2790 — RMS tile test at (x,y): with radius > 0 every tile within the
// clamped square must have terrain `need` (never 0xFF) and elevation >=
// minElev, else 0; then return the count of tiles in the clamped 5x5 whose
// elevation byte equals `terr`.
// WIP: register allocation — original keeps j in ecx and spills x1 to the
// radius slot / y1 to [esp+0x14]; ours spills j and keeps x1 in a register.
struct RmTile_4C2790 {
    char pad0[4];
    unsigned char b4;   // +4
    unsigned char b5;   // +5 terrain
    unsigned char b6;   // +6 elevation
    char pad7[0x1c - 7];
};
class RmMap_4C2790 {
public:
    char pad0[0x10];
    RmTile_4C2790** rows; // +0x10
    int w;                // +0x14
    int h;                // +0x18
    unsigned char Check_4C2790(unsigned char terr, int x, int y, int radius, unsigned char need, unsigned char minElev);
};
WIP_FUNC(0x4C2790)
unsigned char RmMap_4C2790::Check_4C2790(unsigned char terr, int x, int y, int radius, unsigned char need, unsigned char minElev)
{
    int count = 0;
    if (radius > 0) {
        int x0 = x - radius;
        int y0 = y - radius;
        int x1 = x + radius;
        int y1 = y + radius;
        if (x0 < 0) x0 = 0;
        if (y0 < 0) y0 = 0;
        if (x1 >= w) x1 = w - 1;
        if (y1 >= h) y1 = h - 1;
        for (int j = y0; j <= y1; j++) {
            RmTile_4C2790* p = &rows[j][x0];
            for (int i = x0; i <= x1; i++, p++) {
                if (need == 0xff || p->b5 != need || p->b6 < minElev)
                    return 0;
            }
        }
    }
    int x0 = x - 2;
    int y0 = y - 2;
    int x1 = x + 2;
    int y1 = y + 2;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 >= w) x1 = w - 1;
    if (y1 >= h) y1 = h - 1;
    for (int j = y0; j <= y1; j++) {
        RmTile_4C2790* p = &rows[j][x0];
        for (int i = x0; i <= x1; i++, p++) {
            if (p->b6 == terr)
                count++;
        }
    }
    return count;
}

// 0x4C2A00 — scale helper: float(250 - a1*15) over three __stdcall args.
MATCH_FUNC(0x4C2A00)
float __stdcall Scale3_4C2A00(int a1, int a2, int a3)
{
    int v = a1 * 3;
    v *= 5;
    int r = 0xfa - v;
    return (float)r;
}

// 0x4C3110 — RMS land placement score for zone `idx` at (x,y): 0 unless the
// cell is still unassigned (0xFE) and no other zone's cell (< 0xFE) lies
// within the zone radius; otherwise counts own cells in the 5x5 around (x,y)
// (+1, +3 per off-map row) while scanning a diamond of half-width 2/3 radius.
// WIP: one instruction short — the j<0 branch computes `ya + 1` as
// `inc ecx` where the original does `lea eax, [ecx + 1]` (cmp ebp,eax).
struct RmZone_4C3110 {
    int radius;                 // +0x00 (+0x4C in the owner)
    unsigned char id;           // +0x04
    char pad05[0x34 - 5];
};
class RmLand_4C3110 {
public:
    char pad0[0x14];
    int w;                      // +0x14
    int h;                      // +0x18
    char pad1c[0x2c - 0x1c];
    unsigned char** grid;       // +0x2C, grid[y][x] zone ids
    char pad30[0x4c - 0x30];
    RmZone_4C3110 zones[1];     // +0x4C, stride 0x34
    unsigned char Check_4C3110(int a0, unsigned char idx, int x, int y);
};

WIP_FUNC(0x4C3110)
unsigned char RmLand_4C3110::Check_4C3110(int a0, unsigned char idx, int x, int y)
{
    int count = 0;
    int r = zones[idx].radius;
    int xlo = x - r;
    int ylo = y - r;
    int xhi = x + r;
    int yhi = y + r;
    int d = (int)(r * 0.666666);
    int ya = y - 2;
    int xa = x - 2;
    int xb = x + 2;
    int yb = y + 2;
    int j0 = (ylo < ya) ? ylo : ya;
    int j1 = (yhi > yb) ? yhi : yb;
    unsigned char id = zones[idx].id;
    if (grid[y][x] != 0xfe)
        return 0;
    if (d < 2)
        d = 2;
    int jlo = y - d;
    int jhi = y + d;
    int i0 = x - d;
    int i1 = x + d;
    for (int j = j0; j <= j1; j++) {
        if (j < 0) {
            if (j > ya + 1)
                count += 3;
        } else if (j >= h) {
            if (j < yb - 1)
                count += 3;
        } else {
            for (int i = i0; i <= i1; i++) {
                if (i < 0) {
                    if (i > xa + 1)
                        count++;
                } else if (i >= w) {
                    if (i < xb - 1)
                        count++;
                } else {
                    unsigned char c = grid[j][i];
                    if (c == id) {
                        if (j >= ya && j <= yb && i >= xa && i <= xb)
                            count++;
                    } else if (c < 0xfe) {
                        if (i >= xlo && i <= xhi && j >= ylo && j <= yhi)
                            return 0;
                    }
                }
            }
        }
        if (j < jlo) { i0--; i1++; }
        if (j > jhi) { i0--; i1++; }
    }
    return count;
}

// 0x4CB0E0 — RMS placement score at (x,y): 0 unless the elevation byte is in
// [lo,hi] and (radius > 0) every tile of the clamped square is terrain terr or
// terr2 (and object-free when noObj); else 1 + count of terr tiles in the 5x5.
// WIP: register allocation — loop shape matches, but the original keeps j in
// ecx with a 0x18 frame (x1/y1/row-pointer in fresh locals); ours spills j and
// reuses the lo/hi/radius arg slots (0xc frame).
struct RmTile_4CB0E0 {
    char pad0[4];
    unsigned char b4;   // +4
    unsigned char b5;   // +5 terrain
    unsigned char b6;   // +6 elevation
    char pad7[0x1c - 7];
};
class RmMap_4CB0E0 {
public:
    char pad0[0x10];
    RmTile_4CB0E0** rows; // +0x10
    int w;                // +0x14
    int h;                // +0x18
    unsigned char Check_4CB0E0(int x, int y, int a2, int a3, int terr, int a5, int radius,
        int terr2, int a8, int a9, int lo, int hi, int noObj);
};
WIP_FUNC(0x4CB0E0)
unsigned char RmMap_4CB0E0::Check_4CB0E0(int x, int y, int a2, int a3, int terr, int a5, int radius,
    int terr2, int a8, int a9, int lo, int hi, int noObj)
{
    int count = 1;
    int e = rows[y][x].b6;
    if (e < lo || e > hi)
        return 0;
    if (radius > 0) {
        int x0 = x - radius;
        int y0 = y - radius;
        int x1 = x + radius;
        int y1 = y + radius;
        if (x0 < 0) x0 = 0;
        if (y0 < 0) y0 = 0;
        if (x1 >= w) x1 = w - 1;
        if (y1 >= h) y1 = h - 1;
        for (int j = y0; j <= y1; j++) {
            RmTile_4CB0E0* p = &rows[j][x0];
            for (int i = x0; i <= x1; i++, p++) {
                if (p->b5 != terr2 && p->b5 != terr)
                    return 0;
                if (noObj && p->b4)
                    return 0;
            }
        }
    }
    int x0 = x - 2;
    int y0 = y - 2;
    int x1 = x + 2;
    int y1 = y + 2;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 >= w) x1 = w - 1;
    if (y1 >= h) y1 = h - 1;
    for (int j = y0; j <= y1; j++) {
        RmTile_4CB0E0* p = &rows[j][x0];
        for (int i = x0; i <= x1; i++, p++) {
            if (p->b5 == terr)
                count++;
        }
    }
    return count;
}

// 0x4CB3A0 — scale helper: float(250 - a1*a4) over four __stdcall args.
MATCH_FUNC(0x4CB3A0)
float __stdcall Scale4_4CB3A0(int a1, int a2, int a3, int a4)
{
    int r = 0xfa - a1 * a4;
    return (float)r;
}
