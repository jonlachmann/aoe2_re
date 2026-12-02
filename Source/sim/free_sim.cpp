// free_sim — sim-region free functions migrated from Source/simple.
// Sections keep per-file order; preambles are carried only when the file's
// first marker lives in another module.
#include "Function.hpp"
#include "matched_mem.h"
#include "C_cluster_520720.hpp"
#include <math.h>
extern "C" int cv_ui_520410;
extern "C" int cv_ui_520cc0;
extern "C" int cv_ui_520dd0;
extern "C" int cv_ui_520e10;
extern "C" int cv_ui_520e50;
extern "C" int cv_ui_520e90;
extern "C" int cv_ui_520f50;
extern "C" int cv_ui_520ed0;
extern "C" int cv_ui_521090;


extern int g_66d4b0;
extern int g_66d4b4;
extern int g_66d4b8;

extern int g_66e3e8;
extern int g_66e3ec;
extern int g_66e3f0;

extern int g_66f630;
extern int g_66f634;
extern int g_66f638;

extern int g_7715f0;
extern int g_7715f4;
extern int g_7715f8;
void sub_5CFAF0();

// 0x5CFAE0 — tail-call forwarder to the three-global init.
MATCH_FUNC(0x5CFAE0)
void sub_5CFAE0()
{
    sub_5CFAF0();
}

MATCH_FUNC(0x5CFAF0)
void Init_5CFAF0()
{
    *(volatile float*)&g_7715f0 = 0.0f;
    *(volatile float*)&g_7715f4 = 0.0f;
    *(volatile float*)&g_7715f8 = 0.0f;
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

class S4B8C70 {
public:
    char pad_00[0x1bc];
    void Set_4B8C70(int a, unsigned char b, unsigned char c,
                    unsigned char d, unsigned char e, unsigned char f,
                    unsigned char g);
};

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





MATCH_FUNC(0x569C70)
void M_569C70()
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

class S431740 {
public:
    char pad_00[0x17e4];
    int field_17e4;
    bool Check_431740();
};

class S431750 {
public:
    char pad_00[0x1a50];
    int field_1a50;
    bool Check_431750();
};

class S5D17D0 {
public:
    char pad_00[0x10];
    bool field_10;
    bool Check_5D17D0();
};

extern unsigned char g_62ebf8;


extern int* g_741f68;
MATCH_FUNC(0x5542C0)
int Check_5542C0(int value)
{
    return *(unsigned char*)(((char*)ADDR(g_741f68)) + 0x155) == value;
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

class S4CEDC0 {
public:
    char pad_00[0x19b0];
    int Get_4CEDC0(int index);
};

class S562EE0 {
public:
    char pad_00[0x108];
    int Get_562EE0(int index);
};
MATCH_FUNC(0x562EE0)
int S562EE0::Get_562EE0(int index)
{
    if (index < 0 || index >= 0x28)
        return -1;
    return *(int*)((char*)this + 0x108 + index * 4);
}

class S5BF6B0 {
public:
    char pad_00[0x18];
    int* array_18;
    char pad_1c[4];
    int count_20;
    int Get_5BF6B0(int index);
};
MATCH_FUNC(0x5BF6B0)
int S5BF6B0::Get_5BF6B0(int index)
{
    if (index >= count_20 || index < 0)
        return 0;
    return array_18[index];
}

class S5BF970 {
public:
    char pad_00[0x28];
    int* array_28;
    char pad_2c[4];
    int count_30;
    int Get_5BF970(int index);
};
MATCH_FUNC(0x5BF970)
int S5BF970::Get_5BF970(int index)
{
    if (index >= count_30 || index < 0)
        return 0;
    return array_28[index];
}

class S5C06B0 {
public:
    char pad_00[0x10];
    int* array_10;
    char pad_14[4];
    int count_18;
    int Get_5C06B0(int index);
};
MATCH_FUNC(0x5C06B0)
int S5C06B0::Get_5C06B0(int index)
{
    if (index >= count_18 || index < 0)
        return 0;
    return array_10[index];
}

class S5C1910 {
public:
    char pad_00[0x1a08];
    int Get_5C1910(int index);
};
MATCH_FUNC(0x5C1910)
int S5C1910::Get_5C1910(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x1a08 + index * 24);
}

class S5C1930 {
public:
    char pad_00[0x1a04];
    int Get_5C1930(int index);
};
MATCH_FUNC(0x5C1930)
int S5C1930::Get_5C1930(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x1a04 + index * 24);
}

class S5C1950 {
public:
    char pad_00[0x19f4];
    int Get_5C1950(int index);
};
MATCH_FUNC(0x5C1950)
int S5C1950::Get_5C1950(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x19f4 + index * 24);
}

class S5C1970 {
public:
    char pad_00[0x19f8];
    int Get_5C1970(int index);
};
MATCH_FUNC(0x5C1970)
int S5C1970::Get_5C1970(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x19f8 + index * 24);
}

class S5C1990 {
public:
    char pad_00[0x19fc];
    int Get_5C1990(int index);
};
MATCH_FUNC(0x5C1990)
int S5C1990::Get_5C1990(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x19fc + index * 24);
}

class S5C19B0 {
public:
    char pad_00[0x1a00];
    int Get_5C19B0(int index);
};
MATCH_FUNC(0x5C19B0)
int S5C19B0::Get_5C19B0(int index)
{
    if (index < 0 || index >= 0x10)
        return 0;
    return *(int*)((char*)this + 0x1a00 + index * 24);
}

class S5CF980 {
public:
    char pad_00[0x28a];
    int Get_5CF980(int index);
};
MATCH_FUNC(0x5CF980)
int S5CF980::Get_5CF980(int index)
{
    if (index < 1 || index >= 9)
        return -1;
    return *(unsigned char*)((char*)this + 0x28a + index);
}

class S5CF950 {
public:
    char pad_00[0x28a];
    int Set_5CF950(int x, int y);
};
MATCH_FUNC(0x5CF950)
int S5CF950::Set_5CF950(int x, int y)
{
    if (x < 1 || x >= 9 || y < 1 || y > 5)
        return 0;
    *(unsigned char*)((char*)this + 0x28a + x) = (unsigned char)y;
    return 1;
}

class S5C1360 {
public:
    char pad_00[0x4ccc];
    int field_4ccc;
    int Set_5C1360(int value);
};
MATCH_FUNC(0x5C1360)
int S5C1360::Set_5C1360(int value)
{
    int result = value;
    if (result < 0)
        result = 0;
    else if (result > 1)
        result = 1;
    return field_4ccc = result;
}

class S5C1410 {
public:
    char pad_00[0x4cd4];
    int field_4cd4;
    int Set_5C1410(int value);
};

class S4BF6B0 {
public:
    void Set_4BF6B0(int* out);
};

class S5A3810 {
public:
    char pad_00[0x40];
    void Sub_5A3810(int index, float value);
};
MATCH_FUNC(0x5A3810)
void S5A3810::Sub_5A3810(int index, float value)
{
    unsigned idx = index & 0xff;
    float* p = (float*)((char*)this + 0x40 + idx * 4);
    *p -= value;
}

class S5A3760 {
public:
    char pad_00[0x40];
    void Add_5A3760(int index, float value);
};
MATCH_FUNC(0x5A3760)
void S5A3760::Add_5A3760(int index, float value)
{
    unsigned idx = index & 0xff;
    float* p = (float*)((char*)this + 0x40 + idx * 4);
    float t = value;
    t += *p;
    *p = t;
}

class T567BC0 {
public:
    int Get_567BC0(int index);
};
class S56ABD0 {
public:
    char pad_00[0x1658];
    void Wrap_56ABD0(int arg);
};

class T567BD0 {
public:
    int Get_567BD0(int index);
};
class S56ABF0 {
public:
    char pad_00[0x1658];
    void Wrap_56ABF0(int arg);
};

class T579640 {
public:
    int Get_579640(int index);
};
class S56ABB0 {
public:
    char pad_00[0x40e4];
    void Wrap_56ABB0(int arg);
};

class T579600 {
public:
    int Get_579600(int index);
};
class S56BC40 {
public:
    char pad_00[0x40e4];
    void Wrap_56BC40(int arg);
};
MATCH_FUNC(0x56BC40)
void S56BC40::Wrap_56BC40(int arg)
{
    ((T579600*)((char*)this + 0x40e4))->Get_579600(arg);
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

class S4BCEA0 {
public:
    char pad_00[0x100];
    void Set_4BCEA0(unsigned short v);
};

class S49F240 {
public:
    char pad_00[0x68];
    void Zero_49F240(int index);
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

class S4AF0D0 {
public:
    char pad_00[8];
    int field_8;
    int Take_4AF0D0();
};

class S4ACA10 {
public:
    char pad_00[0x170];
    void Set_4ACA10(unsigned short a, unsigned short b);
};

class S5BFBB0 {
public:
    char pad_00[0x14];
    int field_14;
    void Get_5BFBB0(int* out);
};
MATCH_FUNC(0x5BFBB0)
void S5BFBB0::Get_5BFBB0(int* out)
{
    *out = *(int*)((char*)this + 0x14);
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

class S5A5490 {
public:
    char pad_00[0x1bae];
    void Set_5A5490(int unused, int index);
};
MATCH_FUNC(0x5A5490)
void S5A5490::Set_5A5490(int unused, int index)
{
    *(unsigned char*)((char*)this + 0x1bae + index) = 1;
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


// 0x499BA0 — replace underscores with spaces in place; returns the terminator.
char __cdecl sub_499BA0(unsigned char* a1);


// 0x49BCA0 — merge a two-bit value into a member's flag byte.
int __stdcall sub_49BCA0(int a1, char a2);


// 0x4A9F20 — round a byte field up to a multiple of four.
class S4A9F20 {
public:
    char pad_00[20];
    char field_14;                // +20

    char Round_4A9F20();
};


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


// 0x4AED50 — clear one of four dword slots by index.
class S4AED50 {
public:
    char pad_00[20*4];
    int slots[4];                 // self[20...]

    unsigned Clear_4AED50(unsigned a2);
};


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


// 0x4E8230 — two-level live-object predicate.
class S4E8230 {
public:
    char pad_00[1152*4];
    int* field_1200;              // self[1152]

    char Check_4E8230(int a2);
};


// 0x501980 — member of vtable class C_vt625DA4: set a flag for two values.
class S501980 {
public:
    char pad_00[703*4];
    int field_afc;                // self[703]

    int Set_501980(int a2, int a3, int a4, int a5, int a6);
};

// 0x5219B0 — cluster C_cluster_520CE0. Search a singly linked node list.
class S5219B0 {
public:
    char pad_00[32*4];
    int* head;                    // self[32]

    int Find_5219B0(int a2);
};

// 0x5219E0 — same node search on the previous list head field.
class S5219E0 {
public:
    char pad_00[31*4];
    int* head;                    // self[31]

    int Find_5219E0(int a2);
};

// 0x524320 — first matching word pair in a small tag list.
class S524320 {
public:
    char pad_00[602*4];
    int* field_968;               // self[602]

    int Lookup_524320();
};

MATCH_FUNC(0x524320)
int S524320::Lookup_524320()
{
    int* v1 = this->field_968;
    if (!v1)
        return 0;
    if (*(unsigned char*)((char*)v1 + 4) != 70)
        return 0;
    __int16 v3 = *(__int16*)((char*)v1 + 290);
    int count = v3;
    int result = 0;
    if (count > 0) {
        __int16* v4 = *(__int16**)((char*)v1 + 292);
        do {
            if (*v4 == 3)
                result = v4[1];
            v4 += 2;
            --count;
        } while (count);
    }
    return result;
}

// 0x5247E0 — set or clear bit 4 of a member's byte flag.
int __stdcall sub_5247E0(int a1, int a2);

MATCH_FUNC(0x5247E0)
int __stdcall sub_5247E0(int a1, int a2)
{
    int result = a1;
    if (a1) {
        unsigned char* p = (unsigned char*)(a1 + 64);
        if (a2)
            *p &= 0xEF;
        else
            *p |= 0x10;
    }
    return result;
}

// 0x529B60 — word-indexed dword table through a member object.
class S529B60 {
public:
    char pad_00[3*4];
    int* field_0c;                // self[3]

    int Get_529B60(__int16 a2);
};

MATCH_FUNC(0x529B60)
int S529B60::Get_529B60(__int16 a2)
{
    if (a2 >= 0) {
        int* v2 = *(int**)((char*)this->field_0c + 140);
        if (a2 < *(__int16*)((char*)v2 + 64))
            return *(int*)((char*)*(int*)((char*)v2 + 68) + 4 * a2);
    }
    return 0;
}

// 0x52C430 — member of vtable class C_vt61DA40: copy three floats.
class S52C430 {
public:
    char pad_00[14*4];
    float field_38;               // self[14]
    float field_3c;               // self[15]
    float field_40;               // self[16]

    float* Copy_52C430(float* a2);
};

// 0x52C6A0 — member of vtable class C_vt61CE24: dereference a member pointer.
class S52C6A0 {
public:
    char pad_00[9*4];
    int* field_24;                // self[9]

    int Get_52C6A0();
};

// 0x531F00 — member of vtable class C_vt627428: bounded table read.
class S531F00 {
public:
    char pad_00[114*4];
    int* table[4];                // self[114...]

    int Get_531F00(int a2);
};

// 0x535E90 — member of vtable class C_vt627428: type predicate.
class S535E90 {
public:
    char pad_00[8];
    int* field_08;                // self[2]

    char Check_535E90(int a2);
};

// 0x539890 — find the Nth node at a fixed link offset, report through out.
class S539890 {
public:
    char pad_00[4];
    int* head;                    // self[1]

    char Find_539890(int a2, int* a3);
};

MATCH_FUNC(0x539890)
char S539890::Find_539890(int a2, int* a3)
{
    int* v3 = this->head;
    int v4 = 1;
    if (v3) {
        while (v3) {
            if (v4 == a2) {
                *a3 = (int)v3;
                return 1;
            }
            v3 = *(int**)((char*)v3 + 24);
            ++v4;
        }
    }
    *a3 = 0;
    return 0;
}

// 0x5398D0 — find a node by its key at offset 4, report through out.
class S5398D0 {
public:
    char pad_00[4];
    int* head;                    // self[1]

    char Find_5398D0(int a2, int* a3);
};

MATCH_FUNC(0x5398D0)
char S5398D0::Find_5398D0(int a2, int* a3)
{
    int* v3 = this->head;
    if (v3) {
        while (v3) {
            if (*(int*)((char*)v3 + 4) == a2) {
                *a3 = (int)v3;
                return 1;
            }
            v3 = *(int**)((char*)v3 + 24);
        }
    }
    *a3 = 0;
    return 0;
}

// 0x540BE0 — choose between a fallback and a table value using a signed index.
class S540BE0 {
public:
    char pad_00[8];
    int* field_08;                // self[2]

    int Get_540BE0();
};

MATCH_FUNC(0x540BE0)
int S540BE0::Get_540BE0()
{
    int* v1 = this->field_08;
    int* v2 = *(int**)((char*)v1 + 8);
    int v3 = *(int*)((char*)v2 + 428);
    if (v3 >= 0) {
        int* v4 = *(int**)((char*)*(int**)((char*)v1 + 12) + 140);
        int* v5 = *(int**)((char*)v4 + 68);
        return *(int*)((char*)v5 + 4 * v3);
    }
    return *(int*)((char*)v2 + 200);
}

// 0x54BDB0 — speed value with a zero-guarded fallback.
class S54BDB0 {
public:
    char pad_00[8];
    int* object;                  // self[2]
    char pad_0c[48 - 8 - 4];
    int* field_30;                // self[12]

    int Get_54BDB0();
};

MATCH_FUNC(0x54BDB0)
int S54BDB0::Get_54BDB0()
{
    if (*(float*)((char*)this->object + 68) > 0.0f) {
        int result = *(int*)((char*)*(int**)((char*)this + 48) + 64);
        if (result)
            return result;
    }
    return *(int*)((char*)*(int**)((char*)this + 48) + 52);
}

// 0x54BDE0 — same value choice through the object's own member.
class S54BDE0 {
public:
    char pad_00[8];
    int* object;                  // self[2]
    char pad_0c[48 - 8 - 4];
    int* field_30;                // self[12]

    int Get_54BDE0();
};

MATCH_FUNC(0x54BDE0)
int S54BDE0::Get_54BDE0()
{
    int* v1 = this->object;
    int* v2 = this->field_30;
    if (*(float*)((char*)v1 + 68) > 0.0f) {
        int result = *(int*)((char*)v2 + 64);
        if (result)
            return result;
    }
    return *(int*)((char*)*(int*)((char*)v1 + 8) + 24);
}

// 0x55F910 — lazily cache a value from a global-ish chain, field at 171.
class S55F910 {
public:
    char pad_00[64*4];
    int* base;                    // self[64]
    char pad_104[171*4 - 64*4 - 4];
    int field_2ac;                // self[171]

    int Get_55F910();
};

MATCH_FUNC(0x55F910)
int S55F910::Get_55F910()
{
    if (this->field_2ac == -1)
        this->field_2ac = *(int*)((char*)*(int*)((char*)*(int*)((char*)*(int*)((char*)this->base + 21112) + 140) + 52) + 8);
    return this->field_2ac;
}

// 0x55F940 — same lazy cache for the second chain value.
class S55F940 {
public:
    char pad_00[64*4];
    int* base;                    // self[64]
    char pad_104[172*4 - 64*4 - 4];
    int field_2b0;                // self[172]

    int Get_55F940();
};

MATCH_FUNC(0x55F940)
int S55F940::Get_55F940()
{
    if (this->field_2b0 == -1)
        this->field_2b0 = *(int*)((char*)*(int*)((char*)*(int*)((char*)*(int*)((char*)this->base + 21112) + 140) + 52) + 12);
    return this->field_2b0;
}

// 0x5716A0 — 20-entry bounded dword table.
class S5716A0 {
public:
    char pad_00[79*4];
    int values[20];               // self[79...]

    int Get_5716A0(int a2);
};

MATCH_FUNC(0x5716A0)
int S5716A0::Get_5716A0(int a2)
{
    if (a2 >= 0 && a2 < 0x14)
        return this->values[a2];
    return -1;
}

// 0x5716C0 — append into the same 20-entry table, bounded by its count.
class S5716C0 {
public:
    char pad_00[78*4];
    int count;                    // self[78]
    int values[20];               // self[79...]

    int Add_5716C0(int a2);
};

MATCH_FUNC(0x5716C0)
int S5716C0::Add_5716C0(int a2)
{
    int v2 = this->count;
    if (v2 < 19) {
        this->values[v2] = a2;
        ++this->count;
        return 1;
    }
    return 0;
}
// Batch 21: verified leaf helpers written manually as class methods.
// Direct translations of Source/autopilot/auto_*.c with declared fields at the
// same byte offsets. A catalog size that disagrees with the decompiled body is
// called out in the comment for that function.

// 0x579640 — 239-entry bounded dword table.
class S579640 {
public:
    char pad_00[106*4];
    int values[239];              // self[106...]

    int Get_579640(int a2);
};

MATCH_FUNC(0x579640)
int S579640::Get_579640(int a2)
{
    if (a2 < 0 || a2 >= 0xEF)
        return -1;
    return this->values[a2];
}

// 0x580AF0 — scan up to 50 records of stride 6 dwords for a match.
class S580AF0 {
public:
    char pad_00[345*4];
    int records[50 * 6];          // self[345...]

    int Contains_580AF0(int a2);
};

MATCH_FUNC(0x580AF0)
int S580AF0::Contains_580AF0(int a2)
{
    int result = 0;
    int* p = (int*)((char*)this + 0x564);
    while (result < 50) {
        if (*p == a2)
            return 1;
        ++result;
        p += 6;
    }
    return 0;
}

// 0x580E50 — four-entry bounded table at self[826].
class S580E50 {
public:
    char pad_00[826*4];
    int values[4];                // self[826...]

    int Get_580E50(int a2);
};

MATCH_FUNC(0x580E50)
int S580E50::Get_580E50(int a2)
{
    if (a2 < 0 || a2 > 3)
        return -1;
    return this->values[a2];
}

// 0x5812E0 — sum a record field over a linked list matching tag 100.
class S5812E0 {
public:
    char pad_00[647*4];
    int sentinel_next;            // address self+647 is the loop sentinel
    char pad_a1c[661*4 - 647*4 - 4];
    int* head;                    // self[661]

    int Sum_5812E0();
};

MATCH_FUNC(0x5812E0)
int S5812E0::Sum_5812E0()
{
    int* v1 = this->head;
    int* v2 = (int*)this + 647;
    int result;
    for (result = 0; v1 != v2; v1 = *(int**)((char*)v1 + 56)) {
        if (!v1)
            break;
        if (*(int*)((char*)v1 + 72) == 100)
            result += *(int*)((char*)v1 + 240);
    }
    return result;
}

// 0x581310 — same sum for tag 102.
class S581310 {
public:
    char pad_00[647*4];
    int sentinel_next;            // address self+647
    char pad_a1c[661*4 - 647*4 - 4];
    int* head;                    // self[661]

    int Sum_581310();
};

MATCH_FUNC(0x581310)
int S581310::Sum_581310()
{
    int* v1 = this->head;
    int* v2 = (int*)this + 647;
    int result;
    for (result = 0; v1 != v2; v1 = *(int**)((char*)v1 + 56)) {
        if (!v1)
            break;
        if (*(int*)((char*)v1 + 72) == 102)
            result += *(int*)((char*)v1 + 240);
    }
    return result;
}

// 0x583670 — search the same list for tag 108 and a matching value field.
class S583670 {
public:
    char pad_00[647*4];
    int sentinel_next;            // address self+647
    char pad_a1c[661*4 - 647*4 - 4];
    int* head;                    // self[661]

    char Contains_583670(int a2);
};

MATCH_FUNC(0x583670)
char S583670::Contains_583670(int a2)
{
    int* v2 = this->head;
    int* v3 = (int*)this + 647;
    while (v2 != v3 && v2) {
        if (*(int*)((char*)v2 + 72) == 108 &&
            *(int*)((char*)v2 + 252) == a2)
            return 1;
        v2 = *(int**)((char*)v2 + 56);
    }
    return 0;
}

// 0x5955C0 — first element of an optional array behind byte flag +32.
int __stdcall sub_5955C0(char* a1);

MATCH_FUNC(0x5955C0)
int __stdcall sub_5955C0(char* a1)
{
    int result = -1;
    if (!a1)
        return result;
    if (*(unsigned char*)(a1 + 32) > 0)
        result = **(int**)(a1 + 36);
    return result;
}

// 0x5955E0 — same pattern with byte flag +24 and array +28.
int __stdcall sub_5955E0(char* a1);

MATCH_FUNC(0x5955E0)
int __stdcall sub_5955E0(char* a1)
{
    int result = -1;
    if (!a1)
        return result;
    if (*(unsigned char*)(a1 + 24) > 0)
        result = **(int**)(a1 + 28);
    return result;
}

// 0x59ABF0 — small category predicate over a byte tag.
char __stdcall sub_59ABF0(char a1);

MATCH_FUNC(0x59ABF0)
char __stdcall sub_59ABF0(char a1)
{
    if (a1 == 1)
        return a1;
    if (a1 == 22)
        return 1;
    if (a1 == 4)
        return 1;
    if (a1 == 23)
        return 1;
    char result = (a1 == 26);
    return result;
}

// 0x5A5AD0 — sum signed floats from three word-tagged slots.
class S5A5AD0 {
public:
    char pad_00[29*4];
    int* records;                 // self[29]

    double Sum_5A5AD0(int a2);
};

MATCH_FUNC(0x5A5AD0)
double S5A5AD0::Sum_5A5AD0(int a2)
{
    float result = 0.0;
    int* v3 = *(int**)((char*)this->records + 4 * a2);
    if (v3) {
        float* v4 = (float*)((char*)v3 + 120);
        __int16* v5 = (__int16*)((char*)v3 + 114);
        int v6 = 3;
        do {
            if (*v5 == 4)
                result = result - *v4;
            ++v5;
            ++v4;
            --v6;
        } while (v6);
    }
    return result;
}

// 0x5A67D0 — branch between two cached values and stores a flag.
class S5A67D0 {
public:
    char pad_00[188*4];
    int field_2f0;                // self[188]
    char pad_2f4[384*4 - 188*4 - 4];
    int field_600;                // self[384]
    char pad_604[390*4 - 384*4 - 4];
    int field_618;                // self[390]
    char pad_61c[392*4 - 390*4 - 4];
    int field_620;                // self[392]

    int Switch_5A67D0(int a2);
};

MATCH_FUNC(0x5A67D0)
int S5A67D0::Switch_5A67D0(int a2)
{
    int result = a2;
    if (a2) {
        result = this->field_620;
        this->field_618 = 1;
        this->field_2f0 = result;
    } else {
        int v3 = this->field_600;
        this->field_618 = 0;
        this->field_2f0 = v3;
    }
    return result;
}

// 0x5BB000 — store a byte in one of two parallel byte arrays.
class S5BB000 {
public:
    char pad_00[4636];
    char values[2];               // self[4636...]

    int Set_5BB000(int a2, int a3);
};

// 0x5BDBF0 — store a dword indexed through a byte-row pointer table.
class S5BDBF0 {
public:
    int** table;                  // self[0]
    int count;                    // self[1]
    char pad_08[4];
    int field_0c[0x100];          // self[3...]

    char Set_5BDBF0(int a2, int a3);
};

MATCH_FUNC(0x5BDBF0)
char S5BDBF0::Set_5BDBF0(int a2, int a3)
{
    int* row = this->table[this->count];
    if (!*(unsigned char*)((char*)row + a2))
        return 0;
    this->field_0c[a2] = a3;
    return 1;
}

// 0x5C14E0 — 16x16 bounded table, row-major.
class S5C14E0 {
public:
    char pad_00[4643 * 4];
    int values[0x100];            // base self[4643]

    int Get_5C14E0(int a2, int a3);
};

MATCH_FUNC(0x5C14E0)
int S5C14E0::Get_5C14E0(int a2, int a3)
{
    if (a2 < 0 || a2 >= 0x10 || a3 < 0 || a3 >= 0x10)
        return -1;
    else
        return this->values[16 * a2 + a3];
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

class S4AF4B0 {
public:
    char pad_00[0xf8];
    void Set_4AF4B0(short index, int a, int b);
};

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

class S4CE570 {
public:
    char pad_00[0x1970];
    void Set_4CE570(int index, int value);
};

class S4CE590 {
public:
    char pad_00[0x19b0];
    void Set_4CE590(int index, int value);
};

class S562F00 {
public:
    char pad_00[0x108];
    void Set_562F00(int index, int value);
};
MATCH_FUNC(0x562F00)
void S562F00::Set_562F00(int index, int value)
{
    if (index >= 0 && index < 0x28)
        *(int*)((char*)this + 0x108 + index * 4) = value;
}

class S567770 {
public:
    char pad_00[0x130c];
    void Set_567770(int index, unsigned char value);
};
MATCH_FUNC(0x567770)
void S567770::Set_567770(int index, unsigned char value)
{
    if (index >= 0 && index < 9)
        *(unsigned char*)((char*)this + 0x130c + index) = value;
}

class S567790 {
public:
    char pad_00[0x1315];
    void Set_567790(int index, unsigned char value);
};
MATCH_FUNC(0x567790)
void S567790::Set_567790(int index, unsigned char value)
{
    if (index >= 0 && index < 9)
        *(unsigned char*)((char*)this + 0x1315 + index) = value;
}

class S5C1510 {
public:
    char pad_00[0x19f4];
    void Set_5C1510(int index, int value);
};
MATCH_FUNC(0x5C1510)
void S5C1510::Set_5C1510(int index, int value)
{
    if (index >= 0 && index < 0x10)
        *(int*)((char*)this + 0x19f4 + index * 24) = value;
}

class S5C1530 {
public:
    char pad_00[0x19f8];
    void Set_5C1530(int index, int value);
};
MATCH_FUNC(0x5C1530)
void S5C1530::Set_5C1530(int index, int value)
{
    if (index >= 0 && index < 0x10)
        *(int*)((char*)this + 0x19f8 + index * 24) = value;
}

class S5C1550 {
public:
    char pad_00[0x19fc];
    void Set_5C1550(int index, int value);
};
MATCH_FUNC(0x5C1550)
void S5C1550::Set_5C1550(int index, int value)
{
    if (index >= 0 && index < 0x10)
        *(int*)((char*)this + 0x19fc + index * 24) = value;
}

class S5C1570 {
public:
    char pad_00[0x1a00];
    void Set_5C1570(int index, int value);
};
MATCH_FUNC(0x5C1570)
void S5C1570::Set_5C1570(int index, int value)
{
    if (index >= 0 && index < 0x10)
        *(int*)((char*)this + 0x1a00 + index * 24) = value;
}

extern unsigned char g_75fdc4;

extern int g_66e3fc;

class S52BC00 {
public:
    S52BC00* Init_52BC00();
};
MATCH_FUNC(0x52BC00)
S52BC00* S52BC00::Init_52BC00()
{
    *(int*)((char*)this) = 0;
    return this;
}

extern int g_740b54[];
MATCH_FUNC(0x54F1C0)
void Set_54F1C0(int index, int value)
{
    if (index >= 1 && index <= 0x100)
        g_740b54[index] = value;
}

extern int g_741b58[];
MATCH_FUNC(0x54F1E0)
void Set_54F1E0(int index)
{
    if (index >= 0 && index < 0x100)
        g_741b58[index] = 1;
}

extern int g_741758[];
MATCH_FUNC(0x54DDE0)
void Zero_54DDE0(int unused, int index)
{
    if (index >= 0 && index < 0x100)
        g_741758[index] = 0;
}

class S48B530 {
public:
    char pad_00[0xc4];
    void Init_48B530();
};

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

class S522E10Node {
public:
    S522E10Node* next_0;
    S522E10Node* prev_4;
};

class S522E10 {
public:
    char pad_00[0x10];
    S522E10Node* head_10;
    char pad_14[0xc];
    int count_20;
    void Add_522E10(S522E10Node* node);
};
MATCH_FUNC(0x522E10)
void S522E10::Add_522E10(S522E10Node* node)
{
    node->next_0 = head_10;
    node->prev_4 = 0;
    head_10 = node;
    ++count_20;
}

class S410680 {
public:
    S410680* Init_410680();
};

class S4373F0 {
public:
    S4373F0* Init_4373F0();
};

class S465B10 {
public:
    S465B10* Init_465B10();
};

class S5B0800 {
public:
    S5B0800* Init_5B0800();
};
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

class S5B0820 {
public:
    char pad_00[1];
    S5B0820* Init_5B0820(char* src);
};
MATCH_FUNC(0x5B0820)
S5B0820* S5B0820::Init_5B0820(char* src)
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

class S5B0870 {
public:
    S5B0870* Init_5B0870();
};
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

class S469570 {
public:
    S469570* Init_469570();
};

// Inlined-constructor shape: returns this.
class S595DF0 {
public:
    int vtbl_0;
    S595DF0* owner_4;
    int field_8;
    short field_c;
    short field_e;
    float field_10;
    S595DF0* Init_595DF0(S595DF0* owner);
};
MATCH_FUNC(0x595DF0)
S595DF0* S595DF0::Init_595DF0(S595DF0* owner)
{
    owner_4 = owner;
    vtbl_0 = 0x62b024;
    field_8 = 0;
    field_c = 0;
    field_e = 0;
    field_10 = -1.0f;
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
MATCH_FUNC(0x5A4A60)
int S5A4A60::M_5A4A60(int a, int b, int c, int d, int e)
{
    return 1;
}





class S43FAB0 {
public:
    S43FAB0* Self_43FAB0();
};

class S4CEAE0 {
public:
    char pad_00[0x13dc];
    char Get_4CEAE0(int index);
};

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

class S53F060 {
public:
    char pad_00[8];
    int* field_8;
    int Get_53F060();
};
MATCH_FUNC(0x53F060)
int S53F060::Get_53F060()
{
    int* p = *(int**)((char*)field_8 + 8);
    return *(int*)((char*)p + 0x11c);
}

class S540BD0 {
public:
    char pad_00[8];
    int* field_8;
    int Get_540BD0();
};
MATCH_FUNC(0x540BD0)
int S540BD0::Get_540BD0()
{
    int* p = *(int**)((char*)field_8 + 8);
    return *(int*)((char*)p + 0xc8);
}

class S5477D0 {
public:
    char pad_00[0x30];
    int* field_30;
    int Get_5477D0();
};
MATCH_FUNC(0x5477D0)
int S5477D0::Get_5477D0()
{
    return *(int*)((char*)field_30 + 0x34);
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

extern int g_741f90;
MATCH_FUNC(0x5542B0)
int Get_5542B0()
{
    return g_741f90;
}

extern int g_741f78;
MATCH_FUNC(0x5546C0)
int Get_5546C0()
{
    return g_741f78;
}

extern int g_741f7c;
MATCH_FUNC(0x5561B0)
int Get_5561B0()
{
    return g_741f7c;
}

class S5549A0Global {
public:
    char pad_00[0x2064];
    int field_2064;
};

extern S5549A0Global* g_741f60;
MATCH_FUNC(0x5562D0)
int Get_5562D0()
{
    return *(int*)(((char*)ADDR(g_741f60)) + 0x1320);
}

extern int* g_741f5c;
MATCH_FUNC(0x5566F0)
int Get_5566F0()
{
    return *(int*)(((char*)ADDR(g_741f5c)) + 0x1074);
}

extern int g_741b58[];
MATCH_FUNC(0x55A0C0)
int Get_55A0C0(int index)
{
    return g_741b58[index];
}

class S424BC0 {
public:
    int field_0;
    int field_4;
    S424BC0* Init_424BC0(int v);
};


class S4260C0 {
public:
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    S4260C0* Clear_4260C0();
};


class S5B08F0 {
public:
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    S5B08F0* Fill_5B08F0();
};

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

class S52ADSub {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vat_1c(int a, int b);
};

class S52ADE0 {
public:
    char pad_00[0x10];
    int field_10;
    char pad_14[0x18 - 0x14];
    S52ADSub* field_18;
    void Call_52ADE0(int v);
};

MATCH_FUNC(0x52ADE0)
void S52ADE0::Call_52ADE0(int v)
{
    if (field_10 != 0 && field_18 != 0)
        field_18->Vat_1c(field_10, v);
}

class S52SetImmBulk {
public:
    void Set_520500();
    void Set_52C120();
};

MATCH_FUNC(0x520500)
void S52SetImmBulk::Set_520500()
{
    *(int*)((char*)this + 0x79c) = 0x0;
}

// The instance dereferenced from the caller's +0x90 field: setter at +0x70 and
// five 0x104-stride name buffers at +0x84..+0x494.
class S52SetBulk {
public:
    void SetInt_520F50(int v);
    void SetByte_52BC90(unsigned char v);
    void CopyName_520DD0(char* a1);
    void CopyName_520E10(char* a1);
    void CopyName_520E50(char* a1);
    void CopyName_520E90(char* a1);
    void CopyName_520ED0(char* a1);

    char pad_00[0x70];           // 0x00..0x70
    int field_70;                // 0x70
    char pad_74[0x10];           // 0x74..0x84
    char name_84[0x104];         // 0x84..0x188
    char name_188[0x104];        // 0x188..0x28c
    char name_28c[0x104];        // 0x28c..0x390
    char name_390[0x104];        // 0x390..0x494
    char name_494[0x104];        // 0x494..0x598
};

MATCH_FUNC(0x520F50)
void S52SetBulk::SetInt_520F50(int v)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_520f50;
#endif
    field_70 = v;
}

MATCH_FUNC(0x520DD0)
void S52SetBulk::CopyName_520DD0(char* a1)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_520dd0;
#endif
    if (a1)
        strcpy(name_84, a1);
}

MATCH_FUNC(0x520E10)
void S52SetBulk::CopyName_520E10(char* a1)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_520e10;
#endif
    if (a1)
        strcpy(name_188, a1);
}

MATCH_FUNC(0x520E50)
void S52SetBulk::CopyName_520E50(char* a1)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_520e50;
#endif
    if (a1)
        strcpy(name_28c, a1);
}

MATCH_FUNC(0x520E90)
void S52SetBulk::CopyName_520E90(char* a1)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_520e90;
#endif
    if (a1)
        strcpy(name_390, a1);
}

MATCH_FUNC(0x520ED0)
void S52SetBulk::CopyName_520ED0(char* a1)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_520ed0;
#endif
    if (a1)
        strcpy(name_494, a1);
}

class S54SetBulk {
public:
    void SetInt_548110(int v);
    void SetByte_54ADD0(unsigned char v);
    void SetInt_54FE60(int v);
};

MATCH_FUNC(0x548110)
void S54SetBulk::SetInt_548110(int v)
{
    *(int*)((char*)this + 0x40) = v;
}

MATCH_FUNC(0x54FE60)
void S54SetBulk::SetInt_54FE60(int v)
{
    *(int*)((char*)this + 0x5c0) = v;
}

class S55SetBulk {
public:
    void SetInt_550990(int v);
    void SetInt_55D910(int v);
};

MATCH_FUNC(0x550990)
void S55SetBulk::SetInt_550990(int v)
{
    *(int*)((char*)this + 0x314) = v;
}

MATCH_FUNC(0x55D910)
void S55SetBulk::SetInt_55D910(int v)
{
    *(int*)((char*)this + 0x100) = v;
}

class S56GetBulk {
public:
    char* Get_56F2D0();
};

MATCH_FUNC(0x56F2D0)
char* S56GetBulk::Get_56F2D0()
{
    return (char*)this + 0xf8;
}

class S56SetBulk {
public:
    void SetInt_565B70(int v);
};

MATCH_FUNC(0x565B70)
void S56SetBulk::SetInt_565B70(int v)
{
    *(int*)((char*)this + 0xf80) = v;
}

class S57GetBulk {
public:
    int Get_579580();
    int Get_579590();
    int Get_5795A0();
    int Get_5795B0();
    int Get_5795C0();
    int Get_5795D0();
    int Get_5795F0();
};

MATCH_FUNC(0x579580)
int S57GetBulk::Get_579580()
{
    return *(int*)((char*)this + 0xfc);
}

MATCH_FUNC(0x579590)
int S57GetBulk::Get_579590()
{
    return *(int*)((char*)this + 0x10c);
}

MATCH_FUNC(0x5795A0)
int S57GetBulk::Get_5795A0()
{
    return *(int*)((char*)this + 0xa14);
}

MATCH_FUNC(0x5795B0)
int S57GetBulk::Get_5795B0()
{
    return *(int*)((char*)this + 0x110);
}

MATCH_FUNC(0x5795C0)
int S57GetBulk::Get_5795C0()
{
    return *(int*)((char*)this + 0xa18);
}

MATCH_FUNC(0x5795D0)
int S57GetBulk::Get_5795D0()
{
    return *(int*)((char*)this + 0x11c);
}

MATCH_FUNC(0x5795F0)
int S57GetBulk::Get_5795F0()
{
    return *(int*)((char*)this + 0x14c);
}

class S57SetBulk {
public:
    void SetInt_573F50(int v);
};

MATCH_FUNC(0x573F50)
void S57SetBulk::SetInt_573F50(int v)
{
    *(int*)((char*)this + 0xf4) = v;
}

// 0x574CA0 — per-tick AI state machine (step +0xD0C, 20 states) run under a
// time slice; same object as S576120 below (0x576120 is state 2). Caller
// 0x573C78 (vt 0x629C5C class). Inline vector At(k - 1) with k = i + 1
// reproduces the original i/i+1 induction pair; the ternary grow shape and
// At returning by value are what make the global register split match.
// WIP: 1983/1983 bytes, one SIB byte off: inline At's data[i] read gives
// [edx+ecx] where the original has [ecx+edx] (0x574F98, case 11 loop).
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
#endif

struct S574CA0Clock {
    char pad_00[0x10];
    unsigned int ticks_10;
};
extern char* g_6645c4;

struct S574CA0World {
    char pad_00[0x10];
    int time_10;
    char pad_14[0x118 - 0x14];
    unsigned long slice_118;
    struct S574CA0Obj* Get_5EA420(int id);
    void Report_5EA290(unsigned long ms);
    void Set_5EA1F0(int v);
};
struct S574CA0Game {
    char pad_00[0x8c];
    S574CA0World* world_8c;
};
struct S574CA0Type {
    char pad_00[0x16];
    short kind_16;
};
struct S574CA0Obj {
    char pad_00[4];
    int id_4;
    S574CA0Type* type_8;
    char pad_0c[0x38 - 0x0c];
    float x_38;
    float y_3c;
    char pad_40[0x48 - 0x40];
    char state_48;
};
struct S574CA0Sub104 { int M_54FED0(int a1); };
struct S574CA0Sub1030 { int M_550C70(int a1, int a2, void* a3, unsigned long a4, int a5); };
struct S574CA0Sub1658 { void M_562790(); };
struct S574CA0IntVec {
    int* data;
    int count;
    int pad_08;
    int cap;
    int At(int i)
    {
        if (i > cap - 1) {
            int need = i + 1;
            int nc;
            if (need < cap)
                nc = need;
            else
                nc = (cap + 32 > need) ? cap + 32 : need;
            int* p = (int*)operator new(nc * 4);
            if (p) {
                for (int j = 0; j < cap && j < nc; j++)
                    p[j] = data[j];
                operator delete(data);
                data = p;
                cap = nc;
            }
        }
        return data[i];
    }
};
struct S574CA0Player {
    char pad_00[0xf0];
    S574CA0Game* game_f0;
    char pad_f4[0x104 - 0xf4];
    S574CA0Sub104 sub_104;
    char pad_105[0x1030 - 0x105];
    S574CA0Sub1030 sub_1030;
    char pad_1031[0x1658 - 0x1031];
    S574CA0Sub1658 sub_1658;
    char pad_1659[0x1990 - 0x1659];
    S574CA0IntVec ids_1990;
    int Count_410E10(int type);
    int Find_410F40(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10);
    S574CA0Obj* Find_4111E0(int a1, int a2, int a3);
};

struct S574CA0Pt { int x; int y; };

class S574CA0 {
public:
    char pad_00[0xf4];
    S574CA0Player* player_f4;          // 0xf4
    char pad_f8[4];
    int fc;                         // 0xfc
    char pad_100[0x11c - 0x100];
    int f11c;                       // 0x11c
    char pad_120[0x13c - 0x120];
    int f13c;                       // 0x13c
    char pad_140[0x19c - 0x140];
    int f19c;                       // 0x19c
    char pad_1a0[0x1b8 - 0x1a0];
    int limit_1b8;                  // 0x1b8
    char pad_1bc[0x548 - 0x1bc];
    int f548;                       // 0x548
    char pad_54c[0xd0c - 0x54c];
    int step_d0c;                   // 0xd0c
    char pad_d10[0xd30 - 0xd10];
    int fd30;                       // 0xd30
    int fd34;                       // 0xd34
    char d38[0xe40 - 0xd38];        // 0xd38
    int fe40;                       // 0xe40
    int fe44;                       // 0xe44
    char pad_e48[0xe5c - 0xe48];
    int fe5c;                       // 0xe5c
    char pad_e60[0xea0 - 0xe60];
    int fea0;                       // 0xea0
    int fea4;                       // 0xea4
    int fea8;                       // 0xea8
    char pad_eac[0xeb4 - 0xeac];
    int time_eb4;                   // 0xeb4
    char pad_eb8[0xf20 - 0xeb8];
    unsigned long last_f20;         // 0xf20
    int avg_f24;                    // 0xf24
    int n_f28;                      // 0xf28
    int sum_f2c;                    // 0xf2c

    int Update_574CA0();
    void M_575F30();
    void M_576120(unsigned long start, unsigned long slice);
    void M_5767F0();
    void M_576B40(unsigned long start, unsigned long slice);
    void M_576DB0(unsigned long start, unsigned long slice);
    void M_577D20();
    void M_577E20();
    void M_5787C0();
    void M_579070();
    int M_57B7B0(S574CA0Pt* pt);
    int M_57C4D0(int a1, int a2, int a3, unsigned long a4);
    int M_57C830(int idx, S574CA0Obj* obj);
    void M_57CB10(int idx, S574CA0Obj* obj);
    void M_57DE40();
    void M_57E250();
    void M_57E780();
    void M_57EDF0();
    int M_580BA0();
    void M_581070();
    void M_581F10();
    bool M_582250(unsigned long start, unsigned long slice);
    void M_582D30();
    int M_583510(int* out);
    void M_583930();
    char pad_f30[0x1084 - 0xf30];
    int f1084;
    int f1088;
    int f108c;
};

WIP_FUNC(0x574CA0)  // one SIB byte: [edx+ecx] vs original [ecx+edx] at +0x2F8
int S574CA0::Update_574CA0()
{
#ifdef MATCHED_NATIVE
    return 1;
#else
    unsigned long slice = player_f4->game_f0->world_8c->slice_118;
    unsigned long start = timeGetTime();
    unsigned long now = start;
    while (now - start < slice) {
        unsigned long t0 = timeGetTime();
        int advance = 1;
        switch (step_d0c) {
        case 0:
            M_57DE40();
            break;
        case 1:
            if (fc > 0)
                M_575F30();
            break;
        case 2:
            if ((*(S574CA0Clock**)(g_6645c4 + 0x41c))->ticks_10 > 5000) {
                M_576120(start, slice);
                if (fea0 != -1)
                    advance = 0;
            }
            break;
        case 3:
            if (f13c > 0)
                M_57E780();
            break;
        case 4:
            if (f13c > 0)
                M_57EDF0();
            break;
        case 5:
            if (f13c > 0)
                M_5787C0();
            break;
        case 6:
            if (f13c > 0 || f11c > 0 || f19c > 0)
                M_57E250();
            break;
        case 7:
            if (f13c > 0 || f11c > 0 || f19c > 0) {
                M_576B40(start, slice);
                if (fea4 != -1)
                    advance = 0;
            }
            break;
        case 8:
            if (f13c > 0 || f11c > 0 || f19c > 0) {
                M_576DB0(start, slice);
                if (fea8 != -1)
                    advance = 0;
            }
            break;
        case 9:
            if (f1084 == 0) {
                f1084 = 1;
                f1088 = 0;
                f108c = 0;
                M_582D30();
            }
            if (!M_582250(start, slice))
                advance = 0;
            else
                f1084 = 0;
            break;
        case 10:
            M_5767F0();
            break;
        case 11:
            if ((*(S574CA0Clock**)(g_6645c4 + 0x41c))->ticks_10 >= 90000 || M_580BA0()) {
                int n;
                int have = M_583510(&n);
                int count = player_f4->ids_1990.count;
                for (int i = 0; i < count; i++) {
                    int k = i + 1;
                    if (have >= limit_1b8)
                        break;
                    S574CA0Obj* obj = player_f4->game_f0->world_8c->Get_5EA420(player_f4->ids_1990.At(k - 1));
                    if (obj && obj->state_48 == 0) {
                        int busy = player_f4->Find_410F40(-1, -1, -1, 0x25a, -1, obj->id_4, -1, -1, -1, -1);
                        bool wall = obj->type_8->kind_16 == 0x1b;
                        if (!busy && (!wall || n < 2)) {
                            S574CA0Pt pt;
                            pt.x = (int)obj->x_38;
                            pt.y = (int)obj->y_3c;
                            int idx = M_57B7B0(&pt);
                            if (idx != -1 && M_57C830(idx, obj) == 1) {
                                time_eb4 = player_f4->game_f0->world_8c->time_10;
                                if (wall)
                                    n++;
                                break;
                            }
                        }
                    }
                }
            }
            break;
        case 12:
            if ((*(S574CA0Clock**)(g_6645c4 + 0x41c))->ticks_10 >= 90000 || M_580BA0()) {
                if (player_f4->Count_410E10(0x25a) < limit_1b8 || fd30 || fd34) {
                    S574CA0Obj* obj;
                    if (fd34 != 1 || (obj = player_f4->Find_4111E0(3, 0x114, 1)) == 0) {
                        obj = player_f4->Find_4111E0(3, 0x52, 0);
                        if (!obj)
                            obj = player_f4->Find_4111E0(3, 0x68, 0);
                        if (!obj)
                            break;
                    }
                    if (obj->state_48 == 2 &&
                        !player_f4->Find_410F40(-1, -1, -1, 0x26a, -1, obj->id_4, -1, -1, -1, -1)) {
                        S574CA0Pt pt;
                        pt.x = (int)obj->x_38;
                        pt.y = (int)obj->y_3c;
                        int idx = M_57B7B0(&pt);
                        if (idx != -1)
                            M_57CB10(idx, obj);
                    }
                }
            }
            break;
        case 13:
            if ((*(S574CA0Clock**)(g_6645c4 + 0x41c))->ticks_10 >= 90000 || M_580BA0()) {
                if (player_f4->Count_410E10(0x25a) < limit_1b8 || fd30 || fd34) {
                    if (!fd30) {
                        int r = player_f4->sub_104.M_54FED0(0);
                        if (r && M_57C4D0(-1, r, 0, start) == 1)
                            time_eb4 = player_f4->game_f0->world_8c->time_10;
                    }
                }
            }
            break;
        case 14:
            if (fe44 == 1) {
                int r = player_f4->sub_1030.M_550C70(fe5c, fe40, d38, start, 0);
                if (r && M_57C4D0(fe40, fe5c, r, start) == 1)
                    time_eb4 = player_f4->game_f0->world_8c->time_10;
                if (fe44 == 1)
                    advance = 0;
            }
            break;
        case 15:
            M_579070();
            M_581070();
            M_583930();
            break;
        case 16:
            M_577D20();
            M_577E20();
            break;
        case 17:
            if (f548 == 1)
                M_581F10();
            break;
        case 18:
            player_f4->sub_1658.M_562790();
            break;
        case 19: {
            unsigned long t = timeGetTime();
            player_f4->game_f0->world_8c->Report_5EA290(t - start);
            last_f20 = t - t0;
            sum_f2c += last_f20;
            if (++n_f28 >= 20) {
                avg_f24 = sum_f2c / n_f28;
                sum_f2c = 0;
                n_f28 = 0;
            }
            step_d0c = 0;
            player_f4->game_f0->world_8c->Set_5EA1F0(3);
            return 1;
        }
        }
        now = timeGetTime();
        last_f20 = now - t0;
        sum_f2c += last_f20;
        if (++n_f28 >= 20) {
            avg_f24 = sum_f2c / 20;
            sum_f2c = 0;
            n_f28 = 0;
        }
        if (advance)
            step_d0c++;
    }
    player_f4->game_f0->world_8c->Report_5EA290(timeGetTime() - start);
    return 1;
#endif
}

// 0x576120 — owner unknown (called only from 0x574CA0; same object as the
// S57GetBulk getters: +0xF8/+0x108 int arrays, +0xA14/+0xA18, +0xEA0 cursor).
// Catalog size 1579 is short: the body runs to 0x5767E1 (1729 bytes).
// WIP (fd: grow ternary + k=i+1/At(k-1) fixed the Contains ebp/edx swap). Remaining:
// (1) at +0x16C the original pushes ebx (id) for Add_580A20 after mov ecx,edi,
// ours pushes ecx (oid) before it; (2) at +0x390 the original builds k=i+1 in
// eax, spills it to [esp+0x10] and reloads ecx from there after result++; ours
// keeps it in ecx (4 bytes shorter, so everything after shifts).
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
#endif
void* __cdecl S576120_new_5F8F60(int);
void __cdecl S576120_delete_5F90B0(void*);

struct S576120Arr {
    int* data;   // +0
    int count;   // +4
    int limit;   // +8
    int cap;     // +C
    int Resize_440A20(int n);
    int Grow(int n) {
        int nc;
        if (n < cap)
            nc = n;
        else
            nc = (cap + 32 > n) ? cap + 32 : n;
        int* p = (int*)S576120_new_5F8F60(nc * 4);
        if (!p) return 0;
        for (int j = 0; j < cap && j < nc; j++) p[j] = data[j];
        S576120_delete_5F90B0(data);
        data = p;
        cap = nc;
        return 1;
    }
    int& operator[](int i) { if (i > cap - 1) Resize_440A20(i + 1); return data[i]; }
    int& At(int i) { if (i > cap - 1) Grow(i + 1); return data[i]; }
    int Contains(int v) {
        for (int k = 0; k < count && k < cap; k++)
            if (data[k] == v) return 1;
        return 0;
    }
    int ContainsRef(const int& v) {
        for (int k = 0; k < count && k < cap; k++)
            if (data[k] == v) return 1;
        return 0;
    }
    int AddUnique(int v) {
        if (Contains(v)) return 0;
        if (count > cap - 1) Resize_440A20(count + 1);
        data[count] = v;
        count++;
        return 1;
    }
    void Remove(int v) {
        int k;
        for (k = 0; k < cap; k++)
            if (data[k] == v) break;
        if (k < cap) {
            while (k < cap - 1) {
                data[k] = data[k + 1];
                k++;
            }
            count--;
            if (count < 0)
                count = 0;
        }
    }
};

struct S576120Obj {
    char pad_00[4];
    int f4;        // +4
    char pad_08[0x30];
    float f38, f3c; // +38
    char pad_40[4];
    float f44;     // +44
};

struct S576120Pt { int x, y; };

struct S576120Find {
    S576120Obj* Find_410F40(int, int, int, int, int, int, int, int, int, int);
};

class S576120 {
public:
    char pad_00[0xf4];
    S576120Find* f4_;      // +F4
    S576120Arr a;          // +F8
    S576120Arr b;          // +108
    char pad_118[0xa14 - 0x118];
    int a14;               // +A14
    int a18;               // +A18
    char pad_a1c[0xcd8 - 0xa1c];
    int types[4];          // +CD8
    char pad_ce8[0xea0 - 0xce8];
    int cur;               // +EA0

    int Pick_57B190(int);
    int PickNear_57B420(int, S576120Pt*, int);
    void Drop_57BE80(int, int);
    void Step_57BAC0();
    void Hit_57BF70(int, int);
    int Try_57C0D0(int, int);
    int Add_580950(int);
    void Add_580A20(int);
    int Update_576120(unsigned long t0, unsigned long limit);
};

WIP_FUNC(0x576120)
int S576120::Update_576120(unsigned long t0, unsigned long limit)
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    int id;
    int i;
    int result;
    S576120Obj* o;

    if (a.count <= 0) {
        cur = -1;
        return 0;
    }
    result = 0;
    if (cur == -1) {
        while (b.count < b.limit) {
            o = f4_->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
            if (o) {
                S576120Pt pt;
                pt.x = (int)o->f38;
                pt.y = (int)o->f3c;
                id = PickNear_57B420(-1, &pt, 0);
            } else
                id = Pick_57B190(-1);
            if (id == -1) {
                if (a18 >= a14)
                    break;
                for (int j = 3; j > -1; j--) {
                    if (id != -1)
                        break;
                    o = f4_->Find_410F40(-1, -1, -1, 0x261, 0x25d, -1, -1, types[j], -1, 0);
                    if (!o)
                        o = f4_->Find_410F40(-1, -1, -1, 0x265, 0x25d, -1, -1, types[j], -1, 0);
                    if (o && o->f44 == 0.0f) {
                        int oid = o->f4;
                        if (!b.Contains(oid)) {
                            id = oid;
                            Add_580A20(id);
                        }
                    }
                }
                if (id == -1)
                    break;
            }
            if (!b.AddUnique(id))
                break;
        }
        while (b.count > b.limit && b.count > 0) {
            int v = b[0];
            b.Remove(v);
            Drop_57BE80(v, 100);
        }
        while (a14 < a18) {
            o = f4_->Find_410F40(-1, 0x6d, -1, -1, -1, -1, -1, -1, -1, -1);
            if (o) {
                S576120Pt pt;
                pt.x = (int)o->f38;
                pt.y = (int)o->f3c;
                id = PickNear_57B420(-1, &pt, 0);
            } else
                id = Pick_57B190(-1);
            if (id == -1)
                break;
            if (!Add_580950(id))
                break;
        }
        cur = a[0];
        if (timeGetTime() - t0 >= limit)
            return 0;
    }
    for (i = 0; i < a.count; i++)
        if (cur == a[i])
            break;
    if (i < a.count) {
    do {
        int k = i + 1;
        result++;
        if (!b.ContainsRef(a.At(k - 1))) {
            if (!Try_57C0D0(a.At(i), t0)) {
                Add_580950(a[i]);
                i++;
                continue;
            }
        } else
            Hit_57BF70(a.At(i), 1);
        Step_57BAC0();
        i++;
        if (i >= a.count)
            break;
        cur = a.At(i);
        if (timeGetTime() - t0 >= limit)
            goto timeout;
    } while (i < a.count);
    }
    cur = -1;
    return result;
timeout:
    if (i > 0)
        a.At(i - 1);
    return result;
#endif
}


// Same object as S576120 / S574CA0 (Update_576120 calls Step_57BAC0 and
// Try_57C0D0 on its this). Kept as its own struct so the shared S576120 layout is
// not disturbed. ents[] at +0x564 is a table of (unit id, slot 0..3, ...);
// counts/want at +0xCE8/+0xCF8 are per-slot current and target totals.
struct S57BAC0Ord {
    int Kind_5BF820();
    int Val_412C00();
    int Get_412BD0();
    int Get_5BFA50();
};
struct S57BAC0Type { char pad_00[0x10]; short id_10; };
#define S57BAC0_V4(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
struct S57BAC0Obj {
    S57BAC0_V4(0) S57BAC0_V4(1) S57BAC0_V4(2) S57BAC0_V4(3) S57BAC0_V4(4) S57BAC0_V4(5) S57BAC0_V4(6)
    S57BAC0_V4(7) S57BAC0_V4(8) S57BAC0_V4(9) S57BAC0_V4(10) S57BAC0_V4(11) S57BAC0_V4(12)
    virtual void V13a(); virtual void V13b();
    virtual S57BAC0Obj* Target_d8();
    int f4;                 // +4
    S57BAC0Type* type_8;    // +8
    char pad_0c[0x44 - 0xc];
    float f44;              // +44
    S57BAC0Ord* Order_52BDA0();
    unsigned char Side_52BEA0();
};
#undef S57BAC0_V4
struct S57BAC0World { S57BAC0Obj* Get_5EA420(int id); };
struct S57BAC0Game { char pad_00[0x8c]; S57BAC0World* world_8c; };
struct S57BAC0Player { char pad_00[0xf0]; S57BAC0Game* game_f0; S57BAC0Obj* Get_410F20(int id); };
struct S57BAC0Pt { int x; int y; };
struct S57BAC0Node {
    char pad_00[0x38];
    S57BAC0Node* next;      // +38
    char pad_3c[4];
    int f40;                // +40
    char pad_44[4];
    int type_48;            // +48
    char pad_4c[0xf8 - 0x4c];
    int owner_f8;           // +F8
    char pad_fc[0x114 - 0xfc];
    float x_114;            // +114
    float y_118;            // +118
    char pad_11c[0x128 - 0x11c];
    int f128;               // +128
    int Id_570AA0(int a);
};
struct S57BAC0Ent { int id; int slot; int f8; int fc; int val; int f14; };
struct S57BAC0Arr {
    int* data; int count; int limit; int cap;
    int Contains(int v) {
        for (int k = 0; k < count && k < cap; k++)
            if (data[k] == v) return 1;
        return 0;
    }
    int ContainsRef(const int& v) {
        for (int k = 0; k < count && k < cap; k++)
            if (data[k] == v) return 1;
        return 0;
    }
};
struct S57BAC0Quad {
    int v[4];
    void Clear() { for (int k = 0; k < 4; k++) v[k] = 0; }
    int Sum() { int s = 0; for (int i = 0; i < 4; i++) s += v[i]; return s; }
};

class S57BAC0 {
public:
    char pad_00[0xf4];
    S57BAC0Player* player_f4;     // +F4
    char pad_f8[0x37c - 0xf8];
    int b37c, b380, b384, b388;   // +37C
    char pad_38c[0x418 - 0x38c];
    int a418, a41c, a420, a424;   // +418
    char pad_428[0x564 - 0x428];
    S57BAC0Ent ents[(0xa14 - 0x564) / 0x18]; // +564
    int a14;                      // +A14
    int a18;                      // +A18
    S57BAC0Node head;             // +A1C
    char pad_b48[0xcc8 - 0xb48];
    S57BAC0Arr known;             // +CC8
    int order[4];                 // +CD8
    S57BAC0Quad counts;                // +CE8
    S57BAC0Quad want;             // +CF8
    char pad_d08[0xec8 - 0xd08];
    int ec8;                      // +EC8
    void Step_57BAC0();
    int Try_57C0D0(int id, unsigned long t0);
    int Assign_57CCA0(int id, int slot, int a3, unsigned long t0, int* tried);
    S57BAC0Node* Near_57FE10(int type, int owner, int maxd, S57BAC0Pt* pt, int side);
    bool Keep_582CE0(S57BAC0Ent* e, int* tried, unsigned long t0);
};

MATCH_FUNC(0x57BAC0)
void S57BAC0::Step_57BAC0()
{
    int i;
    int total = 0;
    counts.Clear();
    for (i = 0; i < a14; i++) {
        S57BAC0Obj* o = player_f4->Get_410F20(ents[i].id);
        if (o && o->Order_52BDA0()) {
            int kind = o->Order_52BDA0()->Kind_5BF820();
            int slot = ents[i].slot;
            ents[i].val = o->Order_52BDA0()->Val_412C00();
            if (kind == 0x261 && (o->type_8->id_10 == 0x103 || o->type_8->id_10 == 0xd6) && slot != 0) {
                int id = o->f4;
                if (!known.Contains(id))
                    ents[i].slot = 0;
            }
            if (o->type_8->id_10 == 0x76 || o->type_8->id_10 == 0xd4) {
                S57BAC0Obj* t = o->Target_d8();
                if (t && t->type_8->id_10 == 0x32 && slot != 0)
                    ents[i].slot = 0;
            }
            if (slot >= 0 && slot <= 3) {
                total++;
                if (kind == 0x261 || kind == 0x265 || known.ContainsRef(ents[i].id))
                    counts.v[slot]++;
            }
        }
    }
    int* w = want.v;
    want.Clear();
    ec8 = 0;
    float ft = (float)total;
    int p2 = (a420 + b384);
    want.v[2] = (int)((float)p2 * ft * 0.01f + 0.5f);
    int p3 = (a424 + b380);
    want.v[3] = (int)((float)p3 * ft * 0.01f + 0.5f);
    int p1 = (a41c + b388);
    want.v[1] = (int)((float)p1 * ft * 0.01f + 0.5f);
    int p0 = (a418 + b37c);
    *w = (int)((float)p0 * ft * 0.01f + 0.5f);
    want.Sum();
    int rem = a18 - want.Sum();
    if (rem > 0) {
        float fr = (float)rem;
        want.v[2] += (int)((float)p2 * fr * 0.01f + 0.5f);
        want.v[3] += (int)((float)p3 * fr * 0.01f + 0.5f);
        want.v[1] += (int)((float)p1 * fr * 0.01f + 0.5f);
        *w += (int)((float)p0 * fr * 0.01f + 0.5f);
    }
    for (i = 0; i < 4; i++)
        order[i] = i;
    for (i = 0; i < 4; i++) {
        for (int j = i; j < 4; j++) {
            if (want.v[order[i]] < want.v[order[j]]) {
                int t = order[i];
                order[i] = order[j];
                order[j] = t;
            }
        }
    }
}

MATCH_FUNC(0x57C0D0)
int S57BAC0::Try_57C0D0(int id, unsigned long t0)
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    int tried[4];
    int score[4];
    int idx[4];
    int i;
    int k;
    int r;
    int n;
    int j;
    tried[0] = 0;
    tried[1] = 0;
    tried[2] = 0;
    tried[3] = 0;
    for (i = 0; i < a14; i++)
        if (ents[i].id == id)
            break;
    if (i >= a14)
        return 0;
    S57BAC0Obj* o = player_f4->game_f0->world_8c->Get_5EA420(id);
    ents[i].f14 = timeGetTime();
    if (!o || !o->Order_52BDA0())
        return 0;
    if (o->Order_52BDA0()->Kind_5BF820() == 0x258)
        return 1;
    if (o->Order_52BDA0()->Kind_5BF820() == 0x25a || o->Order_52BDA0()->Kind_5BF820() == 0x26a)
        goto done;
    if (o->f44 > 0.0f) {
        if (o->Order_52BDA0()->Kind_5BF820() != -1)
            goto done;
        if (Keep_582CE0(&ents[i], tried, t0))
            return 1;
        goto done;
    }
    if ((o->Order_52BDA0()->Get_412BD0() == 0x2c6 && o->Order_52BDA0()->Get_5BFA50() == 100)
        || o->Order_52BDA0()->Get_412BD0() == 0x2be)
        return 1;
    if (ents[i].slot != -1 && counts.v[ents[i].slot] <= want.v[ents[i].slot]) {
        if (o->Order_52BDA0()->Kind_5BF820() != -1)
            goto done;
        if (Keep_582CE0(&ents[i], tried, t0))
            return 1;
    }
    if (ents[i].f8 > ents[i].fc) {
        if (o->Order_52BDA0()->Kind_5BF820() != -1)
            return 1;
        tried[ents[i].slot] = 1;
        r = Assign_57CCA0(ents[i].id, ents[i].slot, 0, t0, 0);
        if (r == 1)
            return r;
        ents[i].slot = -1;
        ents[i].f8 = -1;
        ents[i].fc = -1;
    }
    r = 0;
    for (k = 0; k < 4; k++) {
        idx[k] = k;
        if (want.v[k] <= 0)
            score[k] = -100;
        else
            score[k] = (want.v[k] - counts.v[k]) * 100 / want.v[k];
    }
    for (n = 0; n < 3; n++) {
        for (j = 0; j < 3; j++) {
            if (score[j] < score[j + 1]) {
                int t = score[j];
                score[j] = score[j + 1];
                score[j + 1] = t;
                t = idx[j];
                idx[j] = idx[j + 1];
                idx[j + 1] = t;
            }
        }
    }
    for (k = 0; k < 4; k++) {
        int s = idx[k];
        if (tried[s] == 1)
            continue;
        if (counts.v[s] >= want.v[s])
            continue;
        if (ents[i].slot == s) {
            if (o->Order_52BDA0()->Kind_5BF820() == 0x265 || o->Order_52BDA0()->Kind_5BF820() == 0x261)
                goto done;
        }
        tried[s] = 1;
        r = Assign_57CCA0(ents[i].id, s, 0, t0, 0);
        if (r == 1)
            goto done;
    }
    if (r != 0)
        goto done;
    if (ents[i].slot != -1) {
        if (o->Order_52BDA0()->Kind_5BF820() == 0x265 || o->Order_52BDA0()->Kind_5BF820() == 0x261)
            return 1;
    }
    Assign_57CCA0(ents[i].id, -1, 1, t0, tried);
done:
    return 1;
#endif
}

MATCH_FUNC(0x57FE10)
S57BAC0Node* S57BAC0::Near_57FE10(int type, int owner, int maxd, S57BAC0Pt* pt, int side)
{
    S57BAC0Node* best = 0;
    int bestd = -1;
    for (S57BAC0Node* n = head.next; n != &head; n = n->next) {
        if (!n)
            break;
        if (type != -1 && n->type_48 != type)
            continue;
        if (owner != -1 && n->owner_f8 != owner)
            continue;
        if (type == 0x68) {
            int ok = 1;
            for (S57BAC0Node* m = head.next; m != &head && m && ok; m = m->next)
                if (m->f128 == n->f40)
                    ok = 0;
            if (!ok)
                continue;
        }
        if (side != -1) {
            S57BAC0Obj* o = player_f4->Get_410F20(n->Id_570AA0(0));
            if (!o)
                continue;
            if (o->Side_52BEA0() != side)
                continue;
        }
        int dy = pt->y - (int)n->y_118;
        int dx = pt->x - (int)n->x_114;
        int d = (int)sqrt((double)(dx * dx + dy * dy));
        if ((d < maxd && bestd == -1) || maxd == -1 || d < bestd) {
            best = n;
            bestd = d;
        }
    }
    return best;
}

class T4ED280Bulk {
public:
    int Get_580B20(int unused);
    int M_58A800();
};

MATCH_FUNC(0x580B20)
int T4ED280Bulk::Get_580B20(int unused)
{
    return *(int*)((char*)this + 0x3f8);
}

MATCH_FUNC(0x58A800)
int T4ED280Bulk::M_58A800()
{
    return *(int*)((char*)this + 0x194);
}

class S58SetBulk {
public:
    void SetInt_58A7F0(int v);
};

MATCH_FUNC(0x58A7F0)
void S58SetBulk::SetInt_58A7F0(int v)
{
    *(int*)((char*)this + 0x194) = v;
}

class S5A4800 {
public:
    char pad_00[0x16cf];
    unsigned char array_16cf[0x40];
    unsigned char array_16d8[0x40];
    void SetA_5A4800(short index, unsigned char v);
    void SetB_5A4820(short index, unsigned char v);
};

MATCH_FUNC(0x5A4800)
void S5A4800::SetA_5A4800(short index, unsigned char v)
{
    ((unsigned char*)this)[0x16cf + index] = v;
}

MATCH_FUNC(0x5A4820)
void S5A4800::SetB_5A4820(short index, unsigned char v)
{
    ((unsigned char*)this)[0x16d8 + index] = v;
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

class S5AGetBulk {
public:
    unsigned char Get_5A7940();
    int Get_5AC760();
};

MATCH_FUNC(0x5A7940)
unsigned char S5AGetBulk::Get_5A7940()
{
    return *(unsigned char*)((char*)this + 0x864);
}

MATCH_FUNC(0x5AC760)
int S5AGetBulk::Get_5AC760()
{
    return *(int*)((char*)this + 0x104);
}

class S5ASetImmBulk {
public:
    void Set_5A6780();
    void Set_5A6790();
    void Set_5A67A0();
};

MATCH_FUNC(0x5A6780)
void S5ASetImmBulk::Set_5A6780()
{
    *(unsigned char*)((char*)this + 0x2d4) = 0x0;
}

MATCH_FUNC(0x5A6790)
void S5ASetImmBulk::Set_5A6790()
{
    *(unsigned char*)((char*)this + 0x2d4) = 0x1;
}

MATCH_FUNC(0x5A67A0)
void S5ASetImmBulk::Set_5A67A0()
{
    *(int*)((char*)this + 0x61c) = 0x1;
}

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

class S5BAFA0 {
public:
    char pad_00[0x11e4];
    int field_11e4;
    int field_11e8;
    unsigned char array_11ec[0xc];
    int array_11f8[0xb];
    unsigned char gap_1224;
    unsigned char array_1225[0x4c8c - 0x1225];
    int array_4c8c[(0x51d8 - 0x4c8c) / 4];
    int array_51d8[(0x51e4 - 0x51d8) / 4];
    int array_51e4[0x40];

    void Set_5BAF70(int a, int b);
    int GetId_5BAF90(int index);
    int Get_5BAFF0(int index);
    int Get_5BB030(int index);
    int Get_5BAFC0(int index);
    void SetByte_5BAFA0(int index, unsigned char v);
    void SetInt_5BAFD0(int index, int v);
    void SetByte2_5BB040(int index, unsigned char v);
    void SetInt2_5C1610(int index, int v);
    void SetInt3_5C1810(int index, int v);
    void SetInt4_5C1830(int index, int v);
};

MATCH_FUNC(0x5C1610)
void S5BAFA0::SetInt2_5C1610(int index, int v)
{
    array_4c8c[index] = v;
}

MATCH_FUNC(0x5C1810)
void S5BAFA0::SetInt3_5C1810(int index, int v)
{
    array_51d8[index] = v;
}

MATCH_FUNC(0x5C1830)
void S5BAFA0::SetInt4_5C1830(int index, int v)
{
    array_51e4[index] = v;
}

MATCH_FUNC(0x5BAF90)
int S5BAFA0::GetId_5BAF90(int index)
{
    return *(unsigned char*)((char*)this + 0x11ec + index);
}

MATCH_FUNC(0x5BAFF0)
int S5BAFA0::Get_5BAFF0(int index)
{
    return *(unsigned char*)((char*)this + 0x121c + index);
}

MATCH_FUNC(0x5BB030)
int S5BAFA0::Get_5BB030(int index)
{
    return *(unsigned char*)((char*)this + 0x1225 + index);
}

MATCH_FUNC(0x5BAFC0)
int S5BAFA0::Get_5BAFC0(int index)
{
    return array_11f8[index];
}

class S5BDBD0 {
public:
    char pad_00[4];
    int field_4;
    int field_8;
    int field_c;
    char pad_10[0x10 - 0xc - 4];
    void Init_5BDBD0();
};

MATCH_FUNC(0x5BDBD0)
void S5BDBD0::Init_5BDBD0()
{
    field_4 = 0;
    for (int i = 0; i < 0x10; ++i)
        ((int*)this)[3 + i] = -1;
}

class S5BEItem {
public:
    char pad_00[4];
    unsigned char flag_4;
    char pad_05[0xa - 0x05];
    unsigned char flag_a;
    unsigned char flag_b;
    char pad_0c[0xe - 0xc];
    unsigned char flag_e;
    char pad_0f[0x10 - 0xf];
    unsigned char flag_10;
    unsigned char array_10[0x20];
};

class S5BE940 {
public:
    S5BEItem** array_0;
    int field_4;
    char pad_08[0x1c - 0x08];
    int field_1c;
    char pad_20[0x34 - 0x20];
    int field_34;
    int field_38;
    char gap_3c[4];
    int field_40;
    int field_44;
    int field_48;
    int field_4c;
    int field_50;
    int field_54;
    int field_58;
    char pad_5c[0x68 - 0x5c];
    int field_68;
    int field_6c;
    int field_70;

    void SetIndex_5BE8D0(int index);
    bool Set_5BE940(int a, int b);
    bool Read_5BEB10(int index, int* out);
    bool GetBoth_5BEB40(int* a, int* b);
    bool GetFlags_5BEBB0(int* a, int* b);
    bool GetFlag4_5BEC10(int* a, int* b);
    bool Set4_5BE970(int a, int b, int c, int d);
    bool Get4_5BEB70(int* a, int* b, int* c, int* d);
    bool Get2_5BEBE0(int* a, int* b);
    void Adjust_5BEC40(int limit);
};

MATCH_FUNC(0x5BE8D0)
void S5BE940::SetIndex_5BE8D0(int index)
{
    field_4 = index;
}

MATCH_FUNC(0x5BE940)
bool S5BE940::Set_5BE940(int a, int b)
{
    S5BEItem* item = array_0[field_4];
    if (item->flag_e == 0)
        return false;
    field_44 = a;
    field_48 = b;
    return true;
}

MATCH_FUNC(0x5BEB10)
bool S5BE940::Read_5BEB10(int index, int* out)
{
    S5BEItem* item = array_0[field_4];
    if (((unsigned char*)item)[index] == 0)
        return false;
    *out = ((int*)this)[(0xc / 4) + index];
    return true;
}

MATCH_FUNC(0x5BEB40)
bool S5BE940::GetBoth_5BEB40(int* a, int* b)
{
    S5BEItem* item = array_0[field_4];
    if (item->flag_e == 0)
        return false;
    *a = field_44;
    *b = field_48;
    return true;
}

MATCH_FUNC(0x5BEBB0)
bool S5BE940::GetFlags_5BEBB0(int* a, int* b)
{
    S5BEItem* item = array_0[field_4];
    if (item->flag_a == 0)
        return false;
    *a = field_6c;
    *b = field_34;
    return true;
}

MATCH_FUNC(0x5BEC10)
bool S5BE940::GetFlag4_5BEC10(int* a, int* b)
{
    S5BEItem* item = array_0[field_4];
    if (item->flag_4 == 0)
        return false;
    *a = field_68;
    *b = field_1c;
    return true;
}

MATCH_FUNC(0x5BE970)
bool S5BE940::Set4_5BE970(int a, int b, int c, int d)
{
    S5BEItem* item = array_0[field_4];
    if (item->flag_10 == 0)
        return false;
    field_4c = a;
    field_50 = b;
    field_54 = c;
    field_58 = d;
    return true;
}

MATCH_FUNC(0x5BEB70)
bool S5BE940::Get4_5BEB70(int* a, int* b, int* c, int* d)
{
    S5BEItem* item = array_0[field_4];
    if (item->flag_10 == 0)
        return false;
    *a = field_4c;
    *b = field_50;
    *c = field_54;
    *d = field_58;
    return true;
}

MATCH_FUNC(0x5BEBE0)
bool S5BE940::Get2_5BEBE0(int* a, int* b)
{
    S5BEItem* item = array_0[field_4];
    if (item->flag_b == 0)
        return false;
    *a = field_70;
    *b = field_38;
    return true;
}

MATCH_FUNC(0x5BEC40)
void S5BE940::Adjust_5BEC40(int limit)
{
    if (field_4 == 8 || field_4 == 9) {
        if (field_40 == limit)
            field_40 = -1;
        int value = field_40;
        if (value > limit)
            field_40 = value - 1;
    }
}

class S5BEF30 {
public:
    int field_0;
    unsigned char field_4;
    unsigned char field_5;
    char pad_06[0x8 - 0x06];
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    int field_3c;
    S5BEF30* Init_5BEF30(int v);
};

MATCH_FUNC(0x5BEF30)
S5BEF30* S5BEF30::Init_5BEF30(int v)
{
    field_4 = 0;
    field_5 = 0;
    field_8 = 0;
    field_c = 0;
    field_14 = 0;
    field_18 = 0;
    field_1c = 0;
    field_20 = 0;
    field_24 = 0;
    field_28 = 0;
    field_2c = 0;
    field_30 = 0;
    field_34 = 0;
    field_38 = 0;
    field_0 = 1;
    field_10 = -1;
    field_3c = v;
    return this;
}

class S5BGetBulk {
public:
    char* Get_5B42E0();
    int Get_5B4540();
    unsigned char Get_5B4560();
    unsigned char Get_5B4580();
    int Get_5BAD50();
    int Get_5BAD70();
    int Get_5BAEA0();
    char* Get_5BAEB0();
    int Get_5BAF10();
    int Get_5BAF30();
    int Get_5BAF50();
    int Get_5BAF60();
    int Get_5BB110();
    int Get_5BB120();
    unsigned char Get_5BB140();
    unsigned char Get_5BB150();
    unsigned char Get_5BB160();
    int Get_5BC9B0();
    unsigned char Get_5BCA00();
};

MATCH_FUNC(0x5B42E0)
char* S5BGetBulk::Get_5B42E0()
{
    return (char*)this + 0x17b0;
}

MATCH_FUNC(0x5B4560)
unsigned char S5BGetBulk::Get_5B4560()
{
    return *(unsigned char*)((char*)this + 0x145c);
}

MATCH_FUNC(0x5B4580)
unsigned char S5BGetBulk::Get_5B4580()
{
    return *(unsigned char*)((char*)this + 0x145d);
}

MATCH_FUNC(0x5BAF10)
int S5BGetBulk::Get_5BAF10()
{
    return *(int*)((char*)this + 0x11dc);
}

MATCH_FUNC(0x5BAF30)
int S5BGetBulk::Get_5BAF30()
{
    return *(int*)((char*)this + 0x11e0);
}

MATCH_FUNC(0x5BAF50)
int S5BGetBulk::Get_5BAF50()
{
    return *(int*)((char*)this + 0x11e4);
}

MATCH_FUNC(0x5BAF60)
int S5BGetBulk::Get_5BAF60()
{
    return *(int*)((char*)this + 0x11e8);
}

MATCH_FUNC(0x5BB110)
int S5BGetBulk::Get_5BB110()
{
    return *(int*)((char*)this + 0x1234);
}

MATCH_FUNC(0x5BB120)
int S5BGetBulk::Get_5BB120()
{
    return *(int*)((char*)this + 0x1238);
}

MATCH_FUNC(0x5BB140)
unsigned char S5BGetBulk::Get_5BB140()
{
    return *(unsigned char*)((char*)this + 0x123d);
}

MATCH_FUNC(0x5BB150)
unsigned char S5BGetBulk::Get_5BB150()
{
    return *(unsigned char*)((char*)this + 0x123e);
}

MATCH_FUNC(0x5BB160)
unsigned char S5BGetBulk::Get_5BB160()
{
    return *(unsigned char*)((char*)this + 0x123f);
}

MATCH_FUNC(0x5BC9B0)
int S5BGetBulk::Get_5BC9B0()
{
    return *(int*)((char*)this + 0x10a4);
}

MATCH_FUNC(0x5BCA00)
unsigned char S5BGetBulk::Get_5BCA00()
{
    return *(unsigned char*)((char*)this + 0x1ae4);
}

class S5BSetBulk {
public:
    void SetInt_5B4530(int v);
    void SetByte_5B4550(unsigned char v);
    void SetByte_5B4570(unsigned char v);
    void SetInt_5BAD60(int v);
    void SetInt_5BAF20(int v);
    void SetInt_5BAF40(int v);
    void SetByte_5BB170(unsigned char v);
    void SetByte_5BB180(unsigned char v);
    void SetByte_5BB190(unsigned char v);
    void SetByte_5BB1A0(unsigned char v);
    void SetInt_5BB1B0(int v);
    void SetInt_5BB1C0(int v);
    void SetByte_5BB1D0(unsigned char v);
    void SetByte_5BB1E0(unsigned char v);
    void SetByte_5BB1F0(unsigned char v);
    void SetByte_5BB200(unsigned char v);
    void SetByte_5BB210(unsigned char v);
    void SetInt_5BB220(int v);
    void SetByte_5BC9F0(unsigned char v);
    void SetByte_5BFB10(unsigned char v);
    void SetInt_5BFB20(int v);
    void SetByte_5BFBA0(unsigned char v);
};

MATCH_FUNC(0x5B4570)
void S5BSetBulk::SetByte_5B4570(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x145d) = v;
}

MATCH_FUNC(0x5BC9F0)
void S5BSetBulk::SetByte_5BC9F0(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x1ae4) = v;
}

MATCH_FUNC(0x5BFB10)
void S5BSetBulk::SetByte_5BFB10(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x5) = v;
}

MATCH_FUNC(0x5BFB20)
void S5BSetBulk::SetInt_5BFB20(int v)
{
    *(int*)((char*)this + 0x8) = v;
}

MATCH_FUNC(0x5BFBA0)
void S5BSetBulk::SetByte_5BFBA0(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x4) = v;
}

class S5C1480 {
public:
    char pad_00[0x488c];
    void Init_5C1480();
};

MATCH_FUNC(0x5C1480)
void S5C1480::Init_5C1480()
{
    for (int i = 0; i < 0x100; ++i)
        ((int*)this)[(0x488c / 4) + i] = 3;
}

class S5CGetBulk {
public:
    int Get_5C1390();
    int Get_5C13C0();
    int Get_5C13E0();
    int Get_5C1400();
    int Get_5C19D0();
    int Get_5C19E0();
    int Get_5C19F0();
    int Get_5C47D0();
};

MATCH_FUNC(0x5C1390)
int S5CGetBulk::Get_5C1390()
{
    return *(int*)((char*)this + 0x4ccc);
}

MATCH_FUNC(0x5C13C0)
int S5CGetBulk::Get_5C13C0()
{
    return *(int*)((char*)this + 0x5224);
}

MATCH_FUNC(0x5C13E0)
int S5CGetBulk::Get_5C13E0()
{
    return *(int*)((char*)this + 0x5228);
}

MATCH_FUNC(0x5C1400)
int S5CGetBulk::Get_5C1400()
{
    return *(int*)((char*)this + 0x522c);
}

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

MATCH_FUNC(0x5C47D0)
int S5CGetBulk::Get_5C47D0()
{
    return *(int*)((char*)this + 0x170);
}

class S5CSetBulk {
public:
    void SetInt_5C13D0(int v);
    void SetInt_5C13F0(int v);
    void SetInt_5C15C0(int v);
    void SetInt_5C15D0(int v);
    void SetInt_5C15E0(int v);
    void SetInt_5C15F0(int v);
    void SetInt_5C1600(int v);
    void SetInt_5C47C0(int v);
};

MATCH_FUNC(0x5C13D0)
void S5CSetBulk::SetInt_5C13D0(int v)
{
    *(int*)((char*)this + 0x5228) = v;
}

MATCH_FUNC(0x5C13F0)
void S5CSetBulk::SetInt_5C13F0(int v)
{
    *(int*)((char*)this + 0x522c) = v;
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

MATCH_FUNC(0x5C47C0)
void S5CSetBulk::SetInt_5C47C0(int v)
{
    *(int*)((char*)this + 0x170) = v;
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
MATCH_FUNC(0x5508F0)
int S5508F0::Get_5508F0(int index)
{
    return *(int*)((char*)this + 0x5c4 + index * 4);
}
MATCH_FUNC(0x567BC0)
int S567BC0::Get_567BC0(int index)
{
    return *(int*)((char*)this + 0x1ff4 + index * 4);
}
MATCH_FUNC(0x567BD0)
int S567BD0::Get_567BD0(int index)
{
    return *(int*)((char*)this + 0x2014 + index * 4);
}
MATCH_FUNC(0x567BE0)
int S567BE0::Get_567BE0(int index)
{
    return *(int*)((char*)this + 0x2034 + index * 4);
}
MATCH_FUNC(0x5C1A20)
int S5C1A20::Get_5C1A20(int index)
{
    return *(int*)((char*)this + 0x4c8c + index * 4);
}
MATCH_FUNC(0x5C1A30)
int S5C1A30::Get_5C1A30(int index)
{
    return *(int*)((char*)this + 0x51d8 + index * 4);
}
MATCH_FUNC(0x5C1A40)
int S5C1A40::Get_5C1A40(int index)
{
    return *(int*)((char*)this + 0x51e4 + index * 4);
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
MATCH_FUNC(0x5BFBC0)
char S5BFBC0::Get_5BFBC0()
{
    return *(char*)((char*)this + 0x5);
}
MATCH_FUNC(0x5BFC00)
char S5BFC00::Get_5BFC00()
{
    return *(char*)((char*)this + 0x4);
}
MATCH_FUNC(0x52BDA0)
int S52BDA0::Get_52BDA0()
{
    return *(int*)((char*)this + 0x6c);
}
MATCH_FUNC(0x5BF820)
int S5BF820::Get_5BF820()
{
    return *(int*)((char*)this + 0x30);
}
MATCH_FUNC(0x5BFA50)
int S5BFA50::Get_5BFA50()
{
    return *(int*)((char*)this + 0x2c);
}
MATCH_FUNC(0x5BFBF0)
int S5BFBF0::Get_5BFBF0()
{
    return *(int*)((char*)this + 0x0);
}
MATCH_FUNC(0x5C05A0)
int S5C05A0::Get_5C05A0()
{
    return *(int*)((char*)this + 0x18);
}
MATCH_FUNC(0x5C07A0)
int S5C07A0::Get_5C07A0()
{
    return *(int*)((char*)this + 0x14);
}
MATCH_FUNC(0x520400)
int S520400::Get_520400()
{
    return *(unsigned char*)((char*)this + 0x4);
}
MATCH_FUNC(0x5BB0D0)
int S5BB0D0::Get_5BB0D0()
{
    return *(unsigned char*)((char*)this + 0x122e);
}
MATCH_FUNC(0x5BB0E0)
int S5BB0E0::Get_5BB0E0()
{
    return *(unsigned char*)((char*)this + 0x122f);
}
MATCH_FUNC(0x5BB0F0)
int S5BB0F0::Get_5BB0F0()
{
    return *(unsigned char*)((char*)this + 0x1230);
}
MATCH_FUNC(0x5BB100)
int S5BB100::Get_5BB100()
{
    return *(unsigned char*)((char*)this + 0x1231);
}
MATCH_FUNC(0x5BB130)
int S5BB130::Get_5BB130()
{
    return *(unsigned char*)((char*)this + 0x123c);
}

// sub_520F60 (VA 0x520F60, 0xF bytes) - member: post-increments the dword at
// +0x59c and returns the old value.
class S520F60 {
public:
    int M_520F60();
};

MATCH_FUNC(0x520F60)
int S520F60::M_520F60()
{
    int* f = (int*)this;
    return f[0x59c / 4]++;
}

// sub_529B40 (VA 0x529B40) - member: two-hop pointer: field_c -> +0x8c object,
// called with the arg.
class T5EA420 {
public:
    void Other_5EA420(int v);
};
class S529B40 {
public:
    char pad_00[0xc];
    char* field_c;
    void M_529B40(int v);
};

MATCH_FUNC(0x529B40)
void S529B40::M_529B40(int v)
{
    ((T5EA420*)*(char**)(field_c + 0x8c))->Other_5EA420(v);
}

// sub_52AD50 (VA 0x52AD50, 0x13 bytes) - member: true unless the +0x48 byte is
// below 3 or equal to 6.
class S52AD50 {
public:
    bool M_52AD50();
};

MATCH_FUNC(0x52AD50)
bool S52AD50::M_52AD50()
{
    unsigned char c = *(unsigned char*)((char*)this + 0x48);
    if (c < 3 || c == 6)
        return false;
    return true;
}

// sub_52AE00 (VA 0x52AE00) - member: when both +0x10 and +0x18 are set, calls
// virtual slot 4 of the +0x18 object with field_10 and returns its short; else 0.
class T52AE00 {
public:
    virtual void Vt_0();
    virtual short Vat_4(int v);
};
class S52AE00 {
public:
    char pad_00[0x10];
    int field_10;
    char pad_14[0x18 - 0x14];
    T52AE00* field_18;
    short M_52AE00();
};

MATCH_FUNC(0x52AE00)
short S52AE00::M_52AE00()
{
    if (field_10 != 0 && field_18 != 0)
        return field_18->Vat_4(field_10);
    return 0;
}

// sub_52B820 (VA 0x52B820) - member: stores three args at +0x38/+0x3c/+0x40.
class S52B820 {
public:
    char pad_00[0x38];
    int field_38;
    int field_3c;
    int field_40;
    void M_52B820(int a, int b, int c);
};

MATCH_FUNC(0x52B820)
void S52B820::M_52B820(int a, int b, int c)
{
    field_38 = a;
    field_3c = b;
    field_40 = c;
}

class S539870Node {
public:
    unsigned char key_0;
    char pad_01[0x18 - 0x01];
    S539870Node* field_18;
};

class S539870 {
public:
    char pad_00[4];
    S539870Node* field_4;
    S539870Node* Find_539870(unsigned char key);
};

MATCH_FUNC(0x539870)
S539870Node* S539870::Find_539870(unsigned char key)
{
    S539870Node* p = field_4;
    for (;;) {
        if (p == 0)
            return 0;
        if (p->key_0 == key)
            return p;
        p = p->field_18;
    }
}

// sub_54F160 (VA 0x54F160, 0x11 bytes) - cdecl: stores the arg at
// [global 0x7409E4 + 0x104].
extern char* g_7409E4;

MATCH_FUNC(0x54F160)
extern "C" void __cdecl sub_54F160(int v)
{
    *(int*)(g_7409E4 + 0x104) = v;
}

// sub_5548B0 (VA 0x5548B0) - cdecl: whether the dword at [global 0x741F60 +
// 0x104] equals the arg.
extern char* g_741F60;
MATCH_FUNC(0x5548B0)
extern "C" bool __cdecl sub_5548B0(int v)
{
    return *(int*)(g_741F60 + 0x104) == v;
}

MATCH_FUNC(0x5549A0)
bool Has_5549A0()
{
    return g_741f60->field_2064 > 0;
}

extern int g_741f80;
extern int g_741f84;

MATCH_FUNC(0x554E50)
bool IsFirst_554E50(int value)
{
    return value == g_741f80;
}

MATCH_FUNC(0x554E70)
bool IsSecond_554E70(int value)
{
    return value == g_741f84;
}

// sub_555010 (VA 0x555010) - cdecl: whether the dword at [global 0x741F68 +
// 0x9c] equals the arg.
extern char* g_741F68;
MATCH_FUNC(0x555010)
extern "C" bool __cdecl sub_555010(int v)
{
    return *(int*)(g_741F68 + 0x9c) == v;
}

// sub_5562A0 (VA 0x5562A0) - cdecl: whether global table 0x740B54[id]
// equals the second arg, for id in [1,0x100].
extern int g_740B54[];
MATCH_FUNC(0x5562A0)
extern "C" int __cdecl sub_5562A0(int id, int v)
{
    if (id < 1 || id > 0x100)
        return 0;
    return g_740B54[id] == v;
}

// The 0x560660 trio (VA 0x560660/680/6A0, 20 bytes each): compare a word at
// +0x16 of the pointer held at the argument's +8 against three type markers,
// returning int 1/0. The arg arrives on the stack (stdcall, ret 4).
struct S5606 {
    char pad_00[8];
    char* field_8;
};
MATCH_FUNC(0x560660)
int __stdcall sub_560660(int* p)
{
    char* q = ((S5606*)p)->field_8;
    return *(unsigned short*)(q + 0x16) == 0x1B;
}

MATCH_FUNC(0x560680)
int __stdcall sub_560680(int* p)
{
    char* q = ((S5606*)p)->field_8;
    return *(unsigned short*)(q + 0x16) == 0x27;
}

MATCH_FUNC(0x5606A0)
int __stdcall sub_5606A0(int* p)
{
    char* q = ((S5606*)p)->field_8;
    return *(unsigned short*)(q + 0x16) == 4;
}

// sub_562550 (VA 0x562550) - member: dword +8 of entry i in the 44-byte table
// at +0xf20, when entry+0 is nonzero and entry+4 >= 1.
struct E562550 {
    int field_0;
    int field_4;
    int field_8;
    char pad_c[0x2c - 0xc];
};
class S562550 {
public:
    char pad_00[0xf20];
    E562550 entries[1];
    int M_562550(int i);
};

MATCH_FUNC(0x562550)
int S562550::M_562550(int i)
{
    E562550* e = &entries[i];
    if (e->field_0 == 0 || e->field_4 < 1)
        return 0;
    return e->field_8;
}

class S564E80 {
public:
    int Scale_564E80(int n);
};

MATCH_FUNC(0x564E80)
int S564E80::Scale_564E80(int n)
{
    if (n <= 1)
        return 2;
    return n * n;
}

class S58A130 {
public:
    void* vtbl_0;
    int field_4;
    unsigned short field_8;
    S58A130* Init_58A130();
};

MATCH_FUNC(0x58A130)
S58A130* S58A130::Init_58A130()
{
    vtbl_0 = (void*)0x62aa3c;
    field_8 = 0;
    field_4 = 0;
    return this;
}

class S59A3B0 {
public:
    int Wrap_59A3B0(int value);
};

MATCH_FUNC(0x59A3B0)
int S59A3B0::Wrap_59A3B0(int value)
{
    value += 2;
    if (value >= 4)
        value -= 4;
    return value;
}

class S5A02C0Row {
public:
    char pad_00[0x5a];
    unsigned char field_5a;
};

class S5A02C0 {
public:
    char pad_00[0x74];
    S5A02C0Row** array_74;
    int Check_5A02C0(int index);
};

MATCH_FUNC(0x5A02C0)
int S5A02C0::Check_5A02C0(int index)
{
    S5A02C0Row* row = array_74[index];
    if ((row != 0 && row->field_5a != 0) || index == 0x6d)
        return 1;
    return 0;
}

class S5A67B0 {
public:
    char pad_00[0x600];
    int field_600;
    char pad_604[0x620 - 0x604];
    int field_620;
    void Set_5A67B0(int v);
};

MATCH_FUNC(0x5A67B0)
void S5A67B0::Set_5A67B0(int v)
{
    if (v < 0)
        v = field_600;
    field_620 = v;
}

// sub_5BB060 (VA 0x5BB060) - member: pointer to entry index of a 31-byte
// table starting at +0x10a8.
class S5BB060 {
public:
    char* M_5BB060(int index);
};

MATCH_FUNC(0x5BB060)
char* S5BB060::M_5BB060(int index)
{
    return (char*)this + 0x10a8 + index * 31;
}

class S5BC460 {
public:
    void Clear_5BC460();
};

MATCH_FUNC(0x5BC460)
void S5BC460::Clear_5BC460()
{
    int* p = (int*)((char*)this + 0x1ae5);
    for (int i = 0; i < 0x5a; ++i)
        p[i] = 0;
}

// sub_5BFBD0 (VA 0x5BFBD0) - member: writes field_c and field_10 into the
// two out pointers.
class S5BFBD0 {
public:
    char pad_00[0xc];
    int field_c;
    int field_10;
    void M_5BFBD0(int* a, int* b);
};

MATCH_FUNC(0x5BFBD0)
void S5BFBD0::M_5BFBD0(int* a, int* b)
{
    *a = field_c;
    *b = field_10;
}

// sub_5C0840 (VA 0x5C0840, 0xF bytes) - member: field_2c = 999999,
// field_24 = field_28 = 0.
class S5C0840 {
public:
    void M_5C0840();
};

MATCH_FUNC(0x5C0840)
void S5C0840::M_5C0840()
{
    int* f = (int*)this;
    f[0x2c / 4] = 999999;
    f[0x24 / 4] = 0;
    f[0x28 / 4] = 0;
}

// sub_5C13A0 (VA 0x5C13A0) - member: field_5224 = arg; also sets the +0xc
// byte to 1 unless the arg is 4.
class S5C13A0 {
public:
    char pad_00[0xc];
    unsigned char field_c;
    char pad_0D[0x5224 - 0x0D];
    int field_5224;
    void M_5C13A0(int v);
};

MATCH_FUNC(0x5C13A0)
void S5C13A0::M_5C13A0(int v)
{
    field_5224 = v;
    if (v != 4)
        field_c = 1;
}

// Tail-jump forwarders (address order), unclassed sim-region starts.
void sub_520770();
void sub_58A9A0();
void sub_5BD510();

MATCH_FUNC(0x520740)
void sub_520740()
{
    sub_520770();
}

MATCH_FUNC(0x58A7E0)
void sub_58A7E0()
{
    sub_58A9A0();
}

MATCH_FUNC(0x5BD500)
void sub_5BD500()
{
    sub_5BD510();
}

// 0x538140 — tail-call forwarder to 0x48CB20.
extern void sub_48CB20();
MATCH_FUNC(0x538140)
void __cdecl sub_538140()
{
    sub_48CB20();
}

// 0x59D7F0 — tail-call forwarder to 0x4AC4B0.
extern void sub_4AC4B0();
MATCH_FUNC(0x59D7F0)
void __cdecl sub_59D7F0()
{
    sub_4AC4B0();
}

// 0x5C09D0 — tail-call forwarder to 0x4CD3E0.
extern void sub_4CD3E0();
MATCH_FUNC(0x5C09D0)
void __cdecl sub_5C09D0()
{
    sub_4CD3E0();
}

// 0x5C0BA0 — tail-call forwarder to 0x4CE010.
extern void sub_4CE010();
MATCH_FUNC(0x5C0BA0)
void __cdecl sub_5C0BA0()
{
    sub_4CE010();
}

// 0x523AC0 — install the vtable at 0x626E04 and forward to 0x5A77A0.
extern void sub_5A77A0();
class S523AC0 {
public:
    void M_523AC0();
};
MATCH_FUNC(0x523AC0)
void S523AC0::M_523AC0()
{
    *(void**)this = (void*)0x626E04;
    sub_5A77A0();
}

// 0x58A150 — install the vtable at 0x62AA3C and forward to 0x58A2F0.
extern void sub_58A2F0();
class S58A150 {
public:
    void M_58A150();
};
MATCH_FUNC(0x58A150)
void S58A150::M_58A150()
{
    *(void**)this = (void*)0x62AA3C;
    sub_58A2F0();
}

// 0x5C53A0 — tail-call forwarder to 0x5DEFD0.
extern void sub_5DEFD0();
MATCH_FUNC(0x5C53A0)
void __cdecl sub_5C53A0()
{
    sub_5DEFD0();
}

// 0x55A590 — call 0x55A5A0 and tail-jump to 0x55A5C0.
extern void sub_55A5A0();
extern void sub_55A5C0();
MATCH_FUNC(0x55A590)
void __cdecl sub_55A590()
{
    sub_55A5A0();
    sub_55A5C0();
}

// 0x55A5E0 — call 0x55A5F0 and tail-jump to 0x55A610.
extern void sub_55A5F0();
extern void sub_55A610();
MATCH_FUNC(0x55A5E0)
void __cdecl sub_55A5E0()
{
    sub_55A5F0();
    sub_55A610();
}

// 0x55A630 — call 0x55A640 and tail-jump to 0x55A660.
extern void sub_55A640();
extern void sub_55A660();
MATCH_FUNC(0x55A630)
void __cdecl sub_55A630()
{
    sub_55A640();
    sub_55A660();
}

// 0x55A5D0 — forward through the global object at 0x7519F0.
extern char g_7519F0;
class T4734D0 {
public:
    void Other_4734D0();
};
MATCH_FUNC(0x55A5D0)
void __cdecl sub_55A5D0()
{
    ((T4734D0*)&g_7519F0)->Other_4734D0();
}

// 0x55A620 — forward through the global object at 0x7519C8.
extern char g_7519C8;
MATCH_FUNC(0x55A620)
void __cdecl sub_55A620()
{
    ((T4734D0*)&g_7519C8)->Other_4734D0();
}

// 0x55A670 — forward through the global object at 0x7519A0.
extern char g_7519A0;
MATCH_FUNC(0x55A670)
void __cdecl sub_55A670()
{
    ((T4734D0*)&g_7519A0)->Other_4734D0();
}

// 0x5BD400 — rebuild the radian and degree trigonometric lookup tables on the
// 0x75FF58 object. The radian pass fills 4096 entries at +0x0000 (sin),
// +0x4000 (cos), +0x8000 (tan) and +0xC000 (atan) from angle = i * 2*pi/4096;
// tan is forced 0 at 1024/3072 and atan at 0/2048. The degree pass fills 360
// entries at +0x10000/+0x105A0/+0x10B40/+0x111C0 from angle = i * pi/180; tan
// is forced 0 at 90/270 and atan at 0/180. Returns this.
class T5BD400 {
public:
    T5BD400* Other_5BD400();
};
MATCH_FUNC(0x5BD400)
T5BD400* T5BD400::Other_5BD400()
{
    int i;
    float* p;
    for (i = 0, p = (float*)this + 0x2000; i < 4096; i++, p++)
    {
        double a = (double)i * 0.001533980788;
        p[-0x2000] = (float)sin(a);
        p[-0x1000] = (float)cos(a);
        if (i == 1024 || i == 3072)
            *p = 0.0f;
        else
            *p = (float)tan(a);
        if (i == 0 || i == 2048)
            p[0x1000] = 0.0f;
        else
            p[0x1000] = (float)atan(a);
    }
    p = (float*)this + 17104;
    for (i = 0; i < 360; i++, p++)
    {
        double a = (double)i * 0.01745329252;
        p[-720] = (float)sin(a);
        p[-360] = (float)cos(a);
        if (i == 90 || i == 270)
            *p = 0.0f;
        else
            *p = (float)tan(a);
        if (i == 0 || i == 180)
            p[360] = 0.0f;
        else
            p[360] = (float)atan(a);
    }
    return this;
}

// 0x5BD510 — forward through the global object at 0x75FF58.
extern char g_75FF58;
MATCH_FUNC(0x5BD510)
void __cdecl sub_5BD510()
{
    ((T5BD400*)&g_75FF58)->Other_5BD400();
}

// 0x55A5C0 — register the thunk at 0x55A5D0 with the CRT callback helper.
extern void __cdecl sub_5FD62D(void* fn);
MATCH_FUNC(0x55A5C0)
void __cdecl sub_55A5C0()
{
    sub_5FD62D((void*)&sub_55A5D0);
}

// 0x55A610 — register the thunk at 0x55A620 with the CRT callback helper.
MATCH_FUNC(0x55A610)
void __cdecl sub_55A610()
{
    sub_5FD62D((void*)&sub_55A620);
}

// 0x55A660 — register the thunk at 0x55A670 with the CRT callback helper.
MATCH_FUNC(0x55A660)
void __cdecl sub_55A660()
{
    sub_5FD62D((void*)&sub_55A670);
}

// 0x52F020 — thiscall forwarder to 0x533A60.
class T533A60 {
public:
    void Other_533A60(int a1);
};
class S52F020 {
public:
    void M_52F020(int a1);
};
MATCH_FUNC(0x52F020)
void S52F020::M_52F020(int a1)
{
    ((T533A60*)this)->Other_533A60(a1);
}

// 0x532CC0 — thiscall forwarder to 0x537710.
class T537710 {
public:
    void Other_537710(int a1);
};
class S532CC0 {
public:
    void M_532CC0(int a1);
};
MATCH_FUNC(0x532CC0)
void S532CC0::M_532CC0(int a1)
{
    ((T537710*)this)->Other_537710(a1);
}

// 0x53CC50 — thiscall forwarder to 0x52AC50.
class T52AC50 {
public:
    void Other_52AC50(int a1);
};
class S53CC50 {
public:
    void M_53CC50(int a1);
};
MATCH_FUNC(0x53CC50)
void S53CC50::M_53CC50(int a1)
{
    ((T52AC50*)this)->Other_52AC50(a1);
}

// 0x53CD40 — thiscall forwarder to 0x4098D0.
class T4098D0 {
public:
    void Other_4098D0(int a1);
};
class S53CD40 {
public:
    void M_53CD40(int a1);
};
MATCH_FUNC(0x53CD40)
void S53CD40::M_53CD40(int a1)
{
    ((T4098D0*)this)->Other_4098D0(a1);
}

// 0x596C30 — thiscall forwarder to 0x598700 with two stacked arguments.
class T598700 {
public:
    void Other_598700(int a1, int a2);
};
class S596C30 {
public:
    void M_596C30(int a1, int a2);
};
MATCH_FUNC(0x596C30)
void S596C30::M_596C30(int a1, int a2)
{
    ((T598700*)this)->Other_598700(a1, a2);
}

// 0x567C80 — stdcall call with a constant zero argument.
extern void __stdcall sub_566E60(int a1);
MATCH_FUNC(0x567C80)
void __cdecl sub_567C80()
{
    sub_566E60(0);
}

// 0x5795E0 — stdcall call with a constant 0x65 argument.
extern void __stdcall sub_580140(int a1);
MATCH_FUNC(0x5795E0)
void __cdecl sub_5795E0()
{
    sub_580140(0x65);
}

// 0x5A10E0 — thiscall wrapper around the cdecl helper at 0x55A0D0.
extern void __cdecl sub_55A0D0(int a1);
class S5A10E0 {
public:
    void M_5A10E0(int a1);
};
MATCH_FUNC(0x5A10E0)
void S5A10E0::M_5A10E0(int a1)
{
    sub_55A0D0(a1);
}

// 0x5B4520 — call the global object method with argument 1.
extern char g_66EA48;
class T49F7C0 {
public:
    void Other_49F7C0(int a1);
};
MATCH_FUNC(0x5B4520)
void __cdecl sub_5B4520()
{
    ((T49F7C0*)&g_66EA48)->Other_49F7C0(1);
}

// 0x5C0A60 — return the helper's value plus eight.
class T4CD410 {
public:
    int Other_4CD410();
};
class S5C0A60 {
public:
    int M_5C0A60();
};
MATCH_FUNC(0x5C0A60)
int S5C0A60::M_5C0A60()
{
    return ((T4CD410*)this)->Other_4CD410() + 8;
}

// 0x55A5F0 — three-argument global-object forwarder.
class T473410 {
public:
    void Other_473410(int a1, int a2, int a3);
};
MATCH_FUNC(0x55A5F0)
void __cdecl sub_55A5F0()
{
    ((T473410*)&g_7519C8)->Other_473410(0x32, 0x32, 0);
}

// 0x520CC0 — two-field constructor of the 0x520D20 cluster, returns this.
class S520CC0 {
public:
    int field_0;                  // +0x00
    int field_4;                  // +0x04
    char pad_08[0x0c - 0x08];
    int field_c;                  // +0x0C
    void Hook_520D20();           // unresolved callee at 0x520D20
    S520CC0* Init_520CC0(int a1, int a2);
};
MATCH_FUNC(0x520CC0)
S520CC0* S520CC0::Init_520CC0(int a1, int a2)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_520cc0;
#endif
    field_c = a1;
    field_4 = a2;
    this->Hook_520D20();
    return this;
}

// 0x55A5A0 — three-argument global-object forwarder.
MATCH_FUNC(0x55A5A0)
void __cdecl sub_55A5A0()
{
    ((T473410*)&g_7519F0)->Other_473410(0xff, 0xff, 0);
}

// 0x55A640 — three-argument global-object forwarder.
MATCH_FUNC(0x55A640)
void __cdecl sub_55A640()
{
    ((T473410*)&g_7519A0)->Other_473410(0x32, 0x32, 0);
}

// 0x54EF40 — global-object no-argument forwarder.
extern char* g_7409F0;
class T40E600 {
public:
    void Other_40E600();
};
MATCH_FUNC(0x54EF40)
void __cdecl sub_54EF40()
{
    (((T40E600*)ADDR(g_7409F0)))->Other_40E600();
}

// 0x54DF30 — global-object no-argument forwarder.
extern char* g_7409E0;
class T581340 {
public:
    void Other_581340();
};
MATCH_FUNC(0x54DF30)
void __cdecl sub_54DF30()
{
    (((T581340*)ADDR(g_7409E0)))->Other_581340();
}

// 0x54F050 — one-argument global-object forwarder.
extern char* g_7409EC;
class T4AED50 {
public:
    void Other_4AED50(int a1);
};
MATCH_FUNC(0x54F050)
void __cdecl sub_54F050(int a1)
{
    (((T4AED50*)ADDR(g_7409EC)))->Other_4AED50(a1);
}

// 0x520120 — call the helper then clear the global flag.
extern void __cdecl sub_520370();
extern int g_7407E0;
MATCH_FUNC(0x520120)
void __cdecl sub_520120()
{
    sub_520370();
    g_7407E0 = 0;
}

// 0x537770 — one-argument thiscall on the pointer field at +0x130.
class T4060B0 {
public:
    void Other_4060B0(int a1);
};
class S537770 {
public:
    char pad_00[0x130];
    T4060B0* field_130;           // +0x130
    void M_537770();
};
MATCH_FUNC(0x537770)
void S537770::M_537770()
{
    this->field_130->Other_4060B0(0x85);
}

// 0x53D4A0 — three-argument wrapper reading the field at +8.
class S53D4A0 {
public:
    char pad_00[8];
    int field_08;                 // +8
    int M_53D4A0(int a1);
    int M_53D4C0(int a1, int a2, int a3);   // thiscall callee (0x53D4C0 keeps ecx)
};
MATCH_FUNC(0x53D4A0)
int S53D4A0::M_53D4A0(int a1)
{
    return M_53D4C0(this->field_08, a1, 1);
}

// 0x580180 — nonzero test on the helper result.
extern int __stdcall sub_5800B0(int a1);
MATCH_FUNC(0x580180)
int __stdcall sub_580180(int a1)
{
    return sub_5800B0(a1) != 0;
}

// 0x5B1EA0 — nonzero test on the helper result.
extern int __cdecl sub_41DA70();
MATCH_FUNC(0x5B1EA0)
int __cdecl sub_5B1EA0()
{
    return sub_41DA70() != 0;
}

// 0x5BFAF0 — two-argument cdecl call with a this-derived first argument.
class S5BFAF0 {
public:
    void M_5BFAF0(int a1);
};
extern void __cdecl sub_499C40(void* a1, int a2);
MATCH_FUNC(0x5BFAF0)
void S5BFAF0::M_5BFAF0(int a1)
{
    sub_499C40((char*)this + 0x14, a1);
}

// 0x5872E0 — nested pointer call returning constant five.
class T48F970 {
public:
    void Other_48F970();
};
class A5872E0 {
public:
    char pad_00[0xc];
    T48F970* field_0c;            // +0xc
};
class S5872E0 {
public:
    char pad_00[4];
    A5872E0* field_04;            // +4
    int M_5872E0(int a1);
};
MATCH_FUNC(0x5872E0)
int S5872E0::M_5872E0(int a1)
{
    this->field_04->field_0c->Other_48F970();
    return 5;
}

// Scalar deleting destructor wrappers.
extern int __cdecl sub_5F90B0(int a1);

class Td523ac0 {
public:
    void Other_523ac0();
};
class Sd523AA0 {
public:
    Sd523AA0* D_523AA0(int flags);
};
MATCH_FUNC(0x523AA0)
Sd523AA0* Sd523AA0::D_523AA0(int flags)
{
    ((Td523ac0*)this)->Other_523ac0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td526980 {
public:
    void Other_526980();
};
class Sd526900 {
public:
    Sd526900* D_526900(int flags);
};
MATCH_FUNC(0x526900)
Sd526900* Sd526900::D_526900(int flags)
{
    ((Td526980*)this)->Other_526980();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td52cf70 {
public:
    void Other_52cf70();
};
class Sd52CB70 {
public:
    Sd52CB70* D_52CB70(int flags);
};
MATCH_FUNC(0x52CB70)
Sd52CB70* Sd52CB70::D_52CB70(int flags)
{
    ((Td52cf70*)this)->Other_52cf70();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td532eb0 {
public:
    void Other_532eb0();
};
class Sd532DC0 {
public:
    Sd532DC0* D_532DC0(int flags);
};
MATCH_FUNC(0x532DC0)
Sd532DC0* Sd532DC0::D_532DC0(int flags)
{
    ((Td532eb0*)this)->Other_532eb0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

// sub_5336C0 (VA 0x5336C0) - C_vt627844 slot +0x24 update: class-specific
// resource gain/decay on field_44, the +0x19d sprite overlay toggle, then the
// base update 0x435AD0 and hp regeneration for ids 0x2b4/0x2b6.
// master (prototype) object
class T5336C0Master {
public:
    char pad_00[0x10];
    short field_10;               // +0x10 id
    char pad_12[0x16 - 0x12];
    short field_16;               // +0x16 class
    char pad_18[0x2a - 0x18];
    short field_2a;               // +0x2a max hp
    char pad_2c[0x1ac - 0x2c];
    int field_1ac;                // +0x1ac
    unsigned char field_1b0;      // +0x1b0
};
class T5336C0World {
public:
    char pad_00[0x18];
    short field_18;               // +0x18
    char pad_1a[0x44 - 0x1a];
    int* field_44;                // +0x44
    char pad_48[0xa8 - 0x48];
    float field_a8;               // +0xa8
};
class T5336C0Attr {
public:
    char pad_00[0x8c];
    float field_8c;               // +0x8c
    char pad_90[0xa8 - 0x90];
    float field_a8;               // +0xa8
    char pad_ac[0x104 - 0xac];
    float field_104;              // +0x104
    char pad_108[0x14c - 0x108];
    float field_14c;              // +0x14c
    char pad_150[0x180 - 0x150];
    float field_180;              // +0x180
};
class T5336C0Player {
public:
    char pad_00[0x8c];
    T5336C0World* field_8c;       // +0x8c
    char pad_90[0xa8 - 0x90];
    T5336C0Attr* field_a8;        // +0xa8
};
class T5336C0Sprites {
public:
    void M_41A760(int id, int a, int b, int c, short d);
    void Other_41A820(int id);
    void Set_41AC00(int id, unsigned char v);
};
class T5336C0Check4175B0 { public: int Check_4175B0(); };
class T5336C0Check4060A0 { public: bool Check_4060A0(); };

class C_vt627844;
class T5336C0Vt {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01c(); virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c(); virtual void v040(); virtual void v044();
    virtual void v048(); virtual void v04c(); virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c(); virtual void v070(); virtual void v074();
    virtual void v078(); virtual void v07c(); virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08c();
    virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09c(); virtual void v0a0(); virtual void v0a4();
    virtual void v0a8(); virtual void v0ac(); virtual void v0b0(); virtual void v0b4(); virtual void v0b8(); virtual void v0bc();
    virtual void v0c0(); virtual void v0c4(); virtual void v0c8(); virtual void v0cc(); virtual void v0d0(); virtual void v0d4();
    virtual void v0d8(); virtual void v0dc(); virtual void v0e0(); virtual void v0e4(); virtual void v0e8(); virtual void v0ec();
    virtual void v0f0(); virtual void v0f4(); virtual void v0f8(); virtual void v0fc(); virtual void v100(); virtual void v104();
    virtual void v108(); virtual void v10c(); virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11c();
    virtual void v120(); virtual void v124(); virtual void v128(); virtual void v12c(); virtual void v130(); virtual void v134();
    virtual void v138(); virtual void v13c(); virtual void v140(); virtual void v144(); virtual void v148(); virtual void v14c();
    virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15c(); virtual void v160(); virtual void v164();
    virtual void v168(); virtual void v16c(); virtual void v170(); virtual void v174(); virtual void v178(); virtual void v17c();
    virtual void v180(); virtual void v184(); virtual void v188(); virtual void v18c(); virtual void v190(); virtual void v194();
    virtual void v198(); virtual void v19c(); virtual void v1a0(); virtual void v1a4(); virtual void v1a8(); virtual void v1ac();
    virtual void v1b0(); virtual void v1b4(); virtual void v1b8(); virtual void v1bc(); virtual void v1c0(); virtual void v1c4();
    virtual void v1c8(); virtual void v1cc(); virtual void v1d0(); virtual void v1d4(); virtual void v1d8(); virtual void v1dc();
    virtual void v1e0(); virtual void v1e4(); virtual void v1e8(); virtual void v1ec(); virtual void v1f0(); virtual void v1f4();
    virtual void v1f8(); virtual void v1fc(); virtual void v200(); virtual void v204(); virtual void v208(); virtual void v20c();
    virtual void v210(); virtual void v214(); virtual void v218(); virtual void v21c(); virtual void v220(); virtual void v224();
    virtual void v228(); virtual void v22c(); virtual void v230(); virtual void v234(); virtual void v238(); virtual void v23c();
    virtual void v240(); virtual void v244(); virtual void v248(); virtual void v24c(); virtual void v250(); virtual void v254();
    virtual void v258(); virtual void v25c(); virtual void v260(); virtual void v264(); virtual void v268(); virtual void v26c();
    virtual void v270(); virtual void v274(); virtual void v278(); virtual void v27c(); virtual void v280(); virtual void v284();
    virtual void v288(); virtual void v28c(); virtual void v290(); virtual void v294(); virtual void v298(); virtual void v29c();
    virtual void v2a0(); virtual void v2a4(); virtual void v2a8(); virtual void v2ac(); virtual void v2b0(); virtual void v2b4();
    virtual void v2b8(); virtual void v2bc(); virtual void v2c0(); virtual void v2c4(); virtual void v2c8(); virtual void v2cc();
    virtual void v2d0(); virtual void v2d4(); virtual void v2d8(); virtual void v2dc(); virtual void v2e0(); virtual void v2e4();
    virtual void v2e8(); virtual void v2ec(); virtual void v2f0(); virtual void v2f4(); virtual void v2f8(); virtual void v2fc();
    virtual void v300(); virtual void v304(); virtual void v308(); virtual void v30c(); virtual void v310(); virtual void v314();
    virtual void v318(); virtual void v31c(); virtual void v320(); virtual void v324(); virtual void v328(); virtual void v32c();
    virtual void V330(float x, float y, float z, C_vt627844* o, int a, int b);  // +0x330
};

class C5336C0Base {
public:
    unsigned char M_435AD0();
};

class C_vt627844 : public C5336C0Base {
public:
    void* vtbl;
    int field_04;
    T5336C0Master* field_08;      // +0x08
    T5336C0Player* field_0c;      // +0x0c
    char pad_10[0x18 - 0x10];
    T5336C0Sprites* field_18;     // +0x18
    char pad_1c[0x30 - 0x1c];
    float field_30;               // +0x30 hp
    char pad_34;
    unsigned char field_35;       // +0x35
    char pad_36[0x38 - 0x36];
    float field_38;               // +0x38
    float field_3c;               // +0x3c
    float field_40;               // +0x40
    float field_44;               // +0x44
    unsigned char field_48;       // +0x48
    char pad_49[0x4c - 0x49];
    short field_4c;               // +0x4c
    char pad_4e[0x6c - 0x4e];
    T5336C0Check4175B0* field_6c; // +0x6c
    char pad_70[0x130 - 0x70];
    T5336C0Check4060A0* field_130; // +0x130
    char pad_134[0x170 - 0x134];
    short field_170[6];           // +0x170
    short field_17c;              // +0x17c
    char pad_17e[0x19d - 0x17e];
    char field_19d;               // +0x19d
    char pad_19e[0x1a8 - 0x19e];
    float field_1a8;              // +0x1a8

    unsigned char Update_5336C0();
};

MATCH_FUNC(0x5336C0)
unsigned char C_vt627844::Update_5336C0()
{
    T5336C0Master* m = field_08;
    if (m->field_16 == 0x12 && field_48 == 2) {
        field_44 += field_0c->field_8c->field_a8 * field_0c->field_a8->field_8c;
        if (!(field_44 < 100.0f))
            field_44 = 100.0f;
        field_4c = 0x22;
    }
    if (m->field_16 == 0x35 && field_48 == 2) {
        field_44 += field_0c->field_a8->field_14c * field_0c->field_8c->field_a8;
        if (!(field_44 < 100.0f))
            field_44 = 100.0f;
        field_4c = 0x22;
    }
    if (m->field_16 == 0x28 && field_44 > 0.0f) {
        field_17c -= field_0c->field_8c->field_18;
        if (field_17c <= 0) {
            field_44 -= 1.0f;
            for (int i = 0; i < 6; i++)
                field_170[i]--;
            field_17c = (short)(field_0c->field_a8->field_104 * 1000.0f);
        }
    }
    if (field_08->field_1b0 == 2 && field_08->field_1ac > -1) {
        if (field_6c && field_6c->Check_4175B0() && !field_130->Check_4060A0()) {
            if (!field_19d) {
                int id = field_0c->field_8c->field_44[field_08->field_1ac];
                field_18->M_41A760(id, 0x3c, 0, 0, field_35);
                field_18->Set_41AC00(id, 2);
                field_19d = 1;
            }
        } else if (field_19d) {
            field_18->Other_41A820(field_0c->field_8c->field_44[field_08->field_1ac]);
            field_19d = 0;
        }
    }
    if (field_30 < 1.0f && field_48 == 2) {
        short id = field_08->field_10;
        if (id == 0x20f || id == 0x210 || id == 0x2c2)
            ((T5336C0Vt*)this)->V330(field_38, field_3c, field_40, this, 0, 0);
    }
    unsigned char r = M_435AD0();
    T5336C0Master* u = field_08;
    if ((u->field_10 == 0x2b4 || u->field_10 == 0x2b6) && field_30 >= 1.0f) {
        T5336C0Player* p = field_0c;
        if (p->field_a8->field_180 > 0.0f && u->field_2a > field_30) {
            field_1a8 += p->field_8c->field_a8;
            while (field_1a8 >= p->field_a8->field_180) {
                field_1a8 -= p->field_a8->field_180;
                field_30 += 1.0f;
                if (field_30 >= u->field_2a) {
                    field_30 = u->field_2a;
                    break;
                }
            }
        }
    }
    return r;
}

class Td539af0 {
public:
    void Other_539af0();
};
class Sd539AD0 {
public:
    Sd539AD0* D_539AD0(int flags);
};
MATCH_FUNC(0x539AD0)
Sd539AD0* Sd539AD0::D_539AD0(int flags)
{
    ((Td539af0*)this)->Other_539af0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td53d9f0 {
public:
    void Other_53d9f0();
};
class Sd53D8E0 {
public:
    Sd53D8E0* D_53D8E0(int flags);
};
MATCH_FUNC(0x53D8E0)
Sd53D8E0* Sd53D8E0::D_53D8E0(int flags)
{
    ((Td53d9f0*)this)->Other_53d9f0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td53e8d0 {
public:
    void Other_53e8d0();
};
class Sd53E850 {
public:
    Sd53E850* D_53E850(int flags);
};
MATCH_FUNC(0x53E850)
Sd53E850* Sd53E850::D_53E850(int flags)
{
    ((Td53e8d0*)this)->Other_53e8d0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td53f590 {
public:
    void Other_53f590();
};
class Sd53F450 {
public:
    Sd53F450* D_53F450(int flags);
};
MATCH_FUNC(0x53F450)
Sd53F450* Sd53F450::D_53F450(int flags)
{
    ((Td53f590*)this)->Other_53f590();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td5413b0 {
public:
    void Other_5413b0();
};
class Sd5412C0 {
public:
    Sd5412C0* D_5412C0(int flags);
};
MATCH_FUNC(0x5412C0)
Sd5412C0* Sd5412C0::D_5412C0(int flags)
{
    ((Td5413b0*)this)->Other_5413b0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td544db0 {
public:
    void Other_544db0();
};
class Sd544D60 {
public:
    Sd544D60* D_544D60(int flags);
};
MATCH_FUNC(0x544D60)
Sd544D60* Sd544D60::D_544D60(int flags)
{
    ((Td544db0*)this)->Other_544db0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td545090 {
public:
    void Other_545090();
};
class Sd545070 {
public:
    Sd545070* D_545070(int flags);
};
MATCH_FUNC(0x545070)
Sd545070* Sd545070::D_545070(int flags)
{
    ((Td545090*)this)->Other_545090();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td546350 {
public:
    void Other_546350();
};
class Sd546280 {
public:
    Sd546280* D_546280(int flags);
};
MATCH_FUNC(0x546280)
Sd546280* Sd546280::D_546280(int flags)
{
    ((Td546350*)this)->Other_546350();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td546900 {
public:
    void Other_546900();
};
class Sd546830 {
public:
    Sd546830* D_546830(int flags);
};
MATCH_FUNC(0x546830)
Sd546830* Sd546830::D_546830(int flags)
{
    ((Td546900*)this)->Other_546900();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td5472f0 {
public:
    void Other_5472f0();
};
class Sd547220 {
public:
    Sd547220* D_547220(int flags);
};
MATCH_FUNC(0x547220)
Sd547220* Sd547220::D_547220(int flags)
{
    ((Td5472f0*)this)->Other_5472f0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td5482b0 {
public:
    void Other_5482b0();
};
class Sd548200 {
public:
    Sd548200* D_548200(int flags);
};
MATCH_FUNC(0x548200)
Sd548200* Sd548200::D_548200(int flags)
{
    ((Td5482b0*)this)->Other_5482b0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td548720 {
public:
    void Other_548720();
};
class Sd548620 {
public:
    Sd548620* D_548620(int flags);
};
MATCH_FUNC(0x548620)
Sd548620* Sd548620::D_548620(int flags)
{
    ((Td548720*)this)->Other_548720();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td549400 {
public:
    void Other_549400();
};
class Sd549330 {
public:
    Sd549330* D_549330(int flags);
};
MATCH_FUNC(0x549330)
Sd549330* Sd549330::D_549330(int flags)
{
    ((Td549400*)this)->Other_549400();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td54ac20 {
public:
    void Other_54ac20();
};
class Sd54ABC0 {
public:
    Sd54ABC0* D_54ABC0(int flags);
};
MATCH_FUNC(0x54ABC0)
Sd54ABC0* Sd54ABC0::D_54ABC0(int flags)
{
    ((Td54ac20*)this)->Other_54ac20();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td54b1f0 {
public:
    void Other_54b1f0();
};
class Sd54B0D0 {
public:
    Sd54B0D0* D_54B0D0(int flags);
};
MATCH_FUNC(0x54B0D0)
Sd54B0D0* Sd54B0D0::D_54B0D0(int flags)
{
    ((Td54b1f0*)this)->Other_54b1f0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td54c110 {
public:
    void Other_54c110();
};
class Sd54C040 {
public:
    Sd54C040* D_54C040(int flags);
};
MATCH_FUNC(0x54C040)
Sd54C040* Sd54C040::D_54C040(int flags)
{
    ((Td54c110*)this)->Other_54c110();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td54c7d0 {
public:
    void Other_54c7d0();
};
class Sd54C720 {
public:
    Sd54C720* D_54C720(int flags);
};
MATCH_FUNC(0x54C720)
Sd54C720* Sd54C720::D_54C720(int flags)
{
    ((Td54c7d0*)this)->Other_54c7d0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td54cde0 {
public:
    void Other_54cde0();
};
class Sd54CD10 {
public:
    Sd54CD10* D_54CD10(int flags);
};
MATCH_FUNC(0x54CD10)
Sd54CD10* Sd54CD10::D_54CD10(int flags)
{
    ((Td54cde0*)this)->Other_54cde0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td54fe50 {
public:
    void Other_54fe50();
};
class Sd54FD90 {
public:
    Sd54FD90* D_54FD90(int flags);
};
MATCH_FUNC(0x54FD90)
Sd54FD90* Sd54FD90::D_54FD90(int flags)
{
    ((Td54fe50*)this)->Other_54fe50();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td550980 {
public:
    void Other_550980();
};
class Sd550930 {
public:
    Sd550930* D_550930(int flags);
};
MATCH_FUNC(0x550930)
Sd550930* Sd550930::D_550930(int flags)
{
    ((Td550980*)this)->Other_550980();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td55cd10 {
public:
    void Other_55cd10();
};
class Sd55B500 {
public:
    Sd55B500* D_55B500(int flags);
};
MATCH_FUNC(0x55B500)
Sd55B500* Sd55B500::D_55B500(int flags)
{
    ((Td55cd10*)this)->Other_55cd10();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td56afa0 {
public:
    void Other_56afa0();
};
class Sd56AC10 {
public:
    Sd56AC10* D_56AC10(int flags);
};
MATCH_FUNC(0x56AC10)
Sd56AC10* Sd56AC10::D_56AC10(int flags)
{
    ((Td56afa0*)this)->Other_56afa0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td56c4f0 {
public:
    void Other_56c4f0();
};
class Sd56C450 {
public:
    Sd56C450* D_56C450(int flags);
};
MATCH_FUNC(0x56C450)
Sd56C450* Sd56C450::D_56C450(int flags)
{
    ((Td56c4f0*)this)->Other_56c4f0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td56cb50 {
public:
    void Other_56cb50();
};
class Sd56CB30 {
public:
    Sd56CB30* D_56CB30(int flags);
};
MATCH_FUNC(0x56CB30)
Sd56CB30* Sd56CB30::D_56CB30(int flags)
{
    ((Td56cb50*)this)->Other_56cb50();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td56e4f0 {
public:
    void Other_56e4f0();
};
class Sd56E010 {
public:
    Sd56E010* D_56E010(int flags);
};
MATCH_FUNC(0x56E010)
Sd56E010* Sd56E010::D_56E010(int flags)
{
    ((Td56e4f0*)this)->Other_56e4f0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td56faf0 {
public:
    void Other_56faf0();
};
class Sd56FAD0 {
public:
    Sd56FAD0* D_56FAD0(int flags);
};
MATCH_FUNC(0x56FAD0)
Sd56FAD0* Sd56FAD0::D_56FAD0(int flags)
{
    ((Td56faf0*)this)->Other_56faf0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td573360 {
public:
    void Other_573360();
};
class Sd571B50 {
public:
    Sd571B50* D_571B50(int flags);
};
MATCH_FUNC(0x571B50)
Sd571B50* Sd571B50::D_571B50(int flags)
{
    ((Td573360*)this)->Other_573360();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td585ff0 {
public:
    void Other_585ff0();
};
class Sd587A00 {
public:
    Sd587A00* D_587A00(int flags);
};
MATCH_FUNC(0x587A00)
Sd587A00* Sd587A00::D_587A00(int flags)
{
    ((Td585ff0*)this)->Other_585ff0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td58aa90 {
public:
    void Other_58aa90();
};
class Sd58AA70 {
public:
    Sd58AA70* D_58AA70(int flags);
};
MATCH_FUNC(0x58AA70)
Sd58AA70* Sd58AA70::D_58AA70(int flags)
{
    ((Td58aa90*)this)->Other_58aa90();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td58ee60 {
public:
    void Other_58ee60();
};
class Sd58EE40 {
public:
    Sd58EE40* D_58EE40(int flags);
};
MATCH_FUNC(0x58EE40)
Sd58EE40* Sd58EE40::D_58EE40(int flags)
{
    ((Td58ee60*)this)->Other_58ee60();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td595ad0 {
public:
    void Other_595ad0();
};
class Sd595AB0 {
public:
    Sd595AB0* D_595AB0(int flags);
};
MATCH_FUNC(0x595AB0)
Sd595AB0* Sd595AB0::D_595AB0(int flags)
{
    ((Td595ad0*)this)->Other_595ad0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td595e20 {
public:
    void Other_595e20();
};
class Sd595DD0 {
public:
    Sd595DD0* D_595DD0(int flags);
};
MATCH_FUNC(0x595DD0)
Sd595DD0* Sd595DD0::D_595DD0(int flags)
{
    ((Td595e20*)this)->Other_595e20();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td596a60 {
public:
    void Other_596a60();
};
class Sd596190 {
public:
    Sd596190* D_596190(int flags);
};
MATCH_FUNC(0x596190)
Sd596190* Sd596190::D_596190(int flags)
{
    ((Td596a60*)this)->Other_596a60();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td598350 {
public:
    void Other_598350();
};
class Sd597A20 {
public:
    Sd597A20* D_597A20(int flags);
};
MATCH_FUNC(0x597A20)
Sd597A20* Sd597A20::D_597A20(int flags)
{
    ((Td598350*)this)->Other_598350();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

// 0x597CE0 — load the type-70 (0x46, creatable) object-type record from fd,
// after the base loader 0x4750D0. Called by the load ctor 0x597A40 (class
// built by 0x59B8A0 for type 0x46). Fields gated on the data version float
// g_6611fc; before 7.01 the +0x184 / +0x15C shorts come from the attribute
// list (types 3 / 4).
void __cdecl sub_4BE980(int fd, char* buf, int n);
extern float g_6611fc;

struct S7CE0Cost {          // 6 bytes
    short type;
    short amount;
    short flag;
};
struct S7CE0Attr {          // 4 bytes
    short type;
    short value;
};
class S7CE0 {
public:
    void* vtbl;             // +0x00
    char type_4;            // +0x04
    char pad5[0x120 - 5];
    unsigned char f120;     // +0x120
    char pad121;
    short attr_count_122;   // +0x122
    S7CE0Attr* attrs_124;   // +0x124
    char pad128[0x15c - 0x128];
    short f15c;             // +0x15c
    char pad15e[0x16c - 0x15e];
    S7CE0Cost costs_16c[3]; // +0x16c
    short f17e;             // +0x17e
    short f180;             // +0x180
    char f182;              // +0x182
    char pad183;
    short f184;             // +0x184
    short pad186;
    float f188;             // +0x188
    int f18c;               // +0x18c
    char f190;              // +0x190
    char pad191[3];
    float f194;             // +0x194
    char f198;              // +0x198
    char pad199[3];
    float f19c;             // +0x19c
    float f1a0;             // +0x1a0
    float f1a4;             // +0x1a4
    int f1a8;               // +0x1a8
    int f1ac;               // +0x1ac
    char f1b0;              // +0x1b0
    char f1b1;              // +0x1b1
    short pad1b2;
    void* f1b4;             // +0x1b4

    int CopyBase_474F00(S7CE0* src);
    int Copy_597BB0(S7CE0* src);
    int LoadBase_4750D0(int fd, void** tbl2, void** tbl3);
    int Load_597CE0(int fd, void** tbl2, void** tbl3);
};

// 0x597BB0 — copy the type-70 (creatable) record from src after the base copy
// 0x474F00.
MATCH_FUNC(0x597BB0)
int S7CE0::Copy_597BB0(S7CE0* src)
{
#ifndef MATCHED_NATIVE
    CopyBase_474F00(src);
    type_4 = 0x46;
    for (int i = 0; i < 3; i++)
        costs_16c[i] = src->costs_16c[i];
    f17e = src->f17e;
    f180 = src->f180;
    f182 = src->f182;
    f184 = src->f184;
    f188 = src->f188;
    f18c = src->f18c;
    f190 = src->f190;
    f194 = src->f194;
    f198 = src->f198;
    f19c = src->f19c;
    f1a0 = src->f1a0;
    f1a4 = src->f1a4;
    f1a8 = src->f1a8;
    f1ac = src->f1ac;
    f1b0 = src->f1b0;
    f1b1 = src->f1b1;
    f1b4 = src->f1b4;
#endif
    return 1;
}

MATCH_FUNC(0x597CE0)
int S7CE0::Load_597CE0(int fd, void** tbl2, void** tbl3)
{
#ifdef MATCHED_NATIVE
    return 1;
#else
    int idx;
    LoadBase_4750D0(fd, tbl2, tbl3);
    type_4 = 0x46;
    for (int i = 0; i < 3; i++)
        sub_4BE980(fd, (char*)&costs_16c[i], 6);
    sub_4BE980(fd, (char*)&f17e, 2);
    sub_4BE980(fd, (char*)&f180, 2);
    sub_4BE980(fd, (char*)&f182, 1);
    sub_4BE980(fd, (char*)&f188, 4);
    sub_4BE980(fd, (char*)&f18c, 4);
    sub_4BE980(fd, (char*)&f190, 1);
    if (g_6611fc >= 10.49f)
        sub_4BE980(fd, (char*)&f1b1, 1);
    else
        f1b1 = 0;
    if (g_6611fc >= 10.73f)
        sub_4BE980(fd, (char*)&idx, 4);
    else
        idx = -1;
    f1b4 = idx >= 0 ? tbl2[idx] : 0;
    if (g_6611fc >= 9.07f) {
        sub_4BE980(fd, (char*)&f194, 4);
        sub_4BE980(fd, (char*)&f198, 1);
        sub_4BE980(fd, (char*)&f19c, 4);
        sub_4BE980(fd, (char*)&f1a0, 4);
        sub_4BE980(fd, (char*)&f1a4, 4);
    } else {
        f194 = 1.0f;
        f198 = 10;
        f19c = 2.0f;
        f1a0 = 0.5f;
        f1a4 = 1.0f;
    }
    if (g_6611fc >= 9.08f)
        sub_4BE980(fd, (char*)&f1a8, 4);
    else
        f1a8 = -1;
    if (g_6611fc >= 9.2f) {
        sub_4BE980(fd, (char*)&f1ac, 4);
        sub_4BE980(fd, (char*)&f1b0, 1);
    } else {
        f1ac = -1;
        f1b0 = 0;
    }
    if (g_6611fc >= 7.01f) {
        sub_4BE980(fd, (char*)&f184, 2);
        return 1;
    }
    f184 = -1;
    if (attrs_124) {
        for (int j = 0; j < attr_count_122; j++) {
            if (attrs_124[j].type == 3 && attrs_124[j].value > f184)
                f184 = attrs_124[j].value;
        }
    }
    if (f184 == -1)
        f184 = f120;
    f15c = 0;
    if (attrs_124) {
        for (int j = 0; j < attr_count_122; j++) {
            if (attrs_124[j].type == 4 && attrs_124[j].value > f15c)
                f15c = attrs_124[j].value;
        }
    }
    return 1;
#endif
}

class Td598fa0 {
public:
    void Other_598fa0();
};
class Sd598F80 {
public:
    Sd598F80* D_598F80(int flags);
};
MATCH_FUNC(0x598F80)
Sd598F80* Sd598F80::D_598F80(int flags)
{
    ((Td598fa0*)this)->Other_598fa0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td5995b0 {
public:
    void Other_5995b0();
};
class Sd599550 {
public:
    Sd599550* D_599550(int flags);
};
MATCH_FUNC(0x599550)
Sd599550* Sd599550::D_599550(int flags)
{
    ((Td5995b0*)this)->Other_5995b0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td59b890 {
public:
    void Other_59b890();
};
class Sd59B850 {
public:
    Sd59B850* D_59B850(int flags);
};
MATCH_FUNC(0x59B850)
Sd59B850* Sd59B850::D_59B850(int flags)
{
    ((Td59b890*)this)->Other_59b890();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td59cbe0 {
public:
    void Other_59cbe0();
};
class Sd59C5E0 {
public:
    Sd59C5E0* D_59C5E0(int flags);
};
MATCH_FUNC(0x59C5E0)
Sd59C5E0* Sd59C5E0::D_59C5E0(int flags)
{
    ((Td59cbe0*)this)->Other_59cbe0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td5a44b0 {
public:
    void Other_5a44b0();
};
class Sd5A4330 {
public:
    Sd5A4330* D_5A4330(int flags);
};
MATCH_FUNC(0x5A4330)
Sd5A4330* Sd5A4330::D_5A4330(int flags)
{
    ((Td5a44b0*)this)->Other_5a44b0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td5a6ac0 {
public:
    void Other_5a6ac0();
};
class Sd5A6A80 {
public:
    Sd5A6A80* D_5A6A80(int flags);
};
MATCH_FUNC(0x5A6A80)
Sd5A6A80* Sd5A6A80::D_5A6A80(int flags)
{
    ((Td5a6ac0*)this)->Other_5a6ac0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td5a77a0 {
public:
    void Other_5a77a0();
};
class Sd5A7780 {
public:
    Sd5A7780* D_5A7780(int flags);
};
MATCH_FUNC(0x5A7780)
Sd5A7780* Sd5A7780::D_5A7780(int flags)
{
    ((Td5a77a0*)this)->Other_5a77a0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

// 0x5AAD10 — C_tpnl_obj (vtable 0x62BC64 slot 0x4C) idle tick: run the base
// tick, throttle on timeGetTime (+0x85C last / +0x860 interval). Mode 2 polls
// players 1..8 for a changed +0x92C value; otherwise sync the shown object
// (+0x854) with its owner's selection (+0x850 -> 0x5A78A0 / 0x4AD860), then
// compare the cached fields (+0x868..+0x964) and redraw (a) or rebuild (b).
class O5AADHit { public: char pad_0[0x2c]; float f2c; };
class O5AADSub130 { public: O5AADHit* Get_406170(); };
class O5AADOrd { public: char pad_0[0x169]; char b169; };
class O5AADType { public: char pad_0[4]; unsigned char b4; char pad_5[0xb]; short w10; char pad_12[4]; short w16; char pad_18[0x14]; float f2c; char pad_30[0x88]; float fb8; };
class O5AADMap { public: unsigned char Terrain_5DDB50(int x, int y); };
class O5AADWld { public: char pad_0[0x8ece]; char b8ece; };
class O5AADGm { public: char pad_0[0x34]; O5AADWld* f34; };
class O5AADAttr { public: char pad_0[0xc]; float fc; };
class O5AADObj;
class O5AADPlr {
public:
    char pad_0[0x88];
    O5AADMap* f88; // 0x88
    O5AADGm* f8c; // 0x8c
    char pad_90[0x18];
    O5AADAttr* fa8; // 0xa8
    char pad_ac[0xf8];
    O5AADObj* f1a4; // 0x1a4
    void Select_4AD860(O5AADObj* o);
};
class O5AADObj {
public:
    virtual void v_000();
    virtual void v_004();
    virtual void v_008();
    virtual void v_00c();
    virtual void v_010();
    virtual void v_014();
    virtual void v_018();
    virtual void v_01c();
    virtual void v_020();
    virtual void v_024();
    virtual void v_028();
    virtual void v_02c();
    virtual void v_030();
    virtual void v_034();
    virtual void v_038();
    virtual void v_03c();
    virtual void v_040();
    virtual void v_044();
    virtual void v_048();
    virtual void v_04c();
    virtual void v_050();
    virtual void v_054();
    virtual void v_058();
    virtual void v_05c();
    virtual void v_060();
    virtual void v_064();
    virtual void v_068();
    virtual void v_06c();
    virtual void v_070();
    virtual void v_074();
    virtual void v_078();
    virtual void v_07c();
    virtual void v_080();
    virtual void v_084();
    virtual void v_088();
    virtual void v_08c();
    virtual void v_090();
    virtual void v_094();
    virtual void v_098();
    virtual void v_09c();
    virtual void v_0a0();
    virtual void v_0a4();
    virtual void v_0a8();
    virtual void v_0ac();
    virtual void v_0b0();
    virtual void v_0b4();
    virtual void v_0b8();
    virtual void v_0bc();
    virtual void v_0c0();
    virtual void v_0c4();
    virtual void v_0c8();
    virtual void v_0cc();
    virtual void v_0d0();
    virtual void v_0d4();
    virtual void v_0d8();
    virtual void v_0dc();
    virtual void v_0e0();
    virtual void v_0e4();
    virtual void v_0e8();
    virtual void v_0ec();
    virtual void v_0f0();
    virtual void v_0f4();
    virtual void v_0f8();
    virtual void v_0fc();
    virtual void v_100();
    virtual void v_104();
    virtual void v_108();
    virtual void v_10c();
    virtual void v_110();
    virtual void v_114();
    virtual void v_118();
    virtual void v_11c();
    virtual void v_120();
    virtual void v_124();
    virtual void v_128();
    virtual void v_12c();
    virtual void v_130();
    virtual void v_134();
    virtual void v_138();
    virtual void v_13c();
    virtual void v_140();
    virtual void v_144();
    virtual void v_148();
    virtual void v_14c();
    virtual void v_150();
    virtual void v_154();
    virtual void v_158();
    virtual void v_15c();
    virtual void v_160();
    virtual unsigned char v_164();
    virtual void v_168();
    virtual void v_16c();
    virtual void v_170();
    virtual void v_174();
    virtual void v_178();
    virtual void v_17c();
    virtual void v_180();
    virtual void v_184();
    virtual void v_188();
    virtual void v_18c();
    virtual void v_190();
    virtual void v_194();
    virtual void v_198();
    virtual void v_19c();
    virtual void v_1a0();
    virtual void v_1a4();
    virtual void v_1a8();
    virtual void v_1ac();
    virtual void v_1b0();
    virtual void v_1b4();
    virtual void v_1b8();
    virtual void v_1bc();
    virtual void v_1c0();
    virtual void v_1c4();
    virtual void v_1c8();
    virtual void v_1cc();
    virtual void v_1d0();
    virtual void v_1d4();
    virtual void v_1d8();
    virtual void v_1dc();
    virtual void v_1e0();
    virtual void v_1e4();
    virtual void v_1e8();
    virtual void v_1ec();
    virtual void v_1f0();
    virtual void v_1f4();
    virtual void v_1f8();
    virtual void v_1fc();
    virtual void v_200();
    virtual void v_204();
    virtual void v_208();
    virtual void v_20c();
    virtual void v_210();
    virtual void v_214();
    virtual int v_218();
    virtual void v_21c();
    virtual void v_220();
    virtual void v_224();
    virtual void v_228();
    virtual void v_22c();
    virtual void v_230();
    virtual void v_234();
    virtual void v_238();
    virtual void v_23c();
    virtual void v_240();
    virtual void v_244();
    virtual void v_248();
    virtual void v_24c();
    virtual void v_250();
    virtual void v_254();
    virtual void v_258();
    virtual void v_25c();
    virtual void v_260();
    virtual void v_264();
    virtual void v_268();
    virtual void v_26c();
    virtual void v_270();
    virtual void v_274();
    virtual void v_278();
    virtual void v_27c();
    virtual void v_280();
    virtual void v_284();
    virtual void v_288();
    virtual void v_28c();
    virtual void v_290();
    virtual void v_294();
    virtual void v_298();
    virtual void v_29c();
    virtual void v_2a0();
    virtual void v_2a4();
    virtual void v_2a8();
    virtual void v_2ac();
    virtual void v_2b0();
    virtual void v_2b4();
    virtual void v_2b8();
    virtual void v_2bc();
    virtual void v_2c0();
    virtual void v_2c4();
    virtual void v_2c8();
    virtual void v_2cc();
    virtual void v_2d0();
    virtual void v_2d4();
    virtual void v_2d8();
    virtual void v_2dc();
    virtual void v_2e0();
    virtual void v_2e4();
    virtual void v_2e8();
    virtual void v_2ec();
    virtual void v_2f0();
    virtual void v_2f4();
    virtual void v_2f8();
    virtual void v_2fc();
    virtual void v_300();
    virtual void v_304();
    virtual void v_308();
    virtual void v_30c();
    virtual void v_310();
    virtual void v_314();
    virtual void v_318();
    virtual void v_31c();
    virtual void v_320();
    virtual void v_324();
    virtual void v_328();
    virtual void v_32c();
    virtual void v_330();
    virtual void v_334();
    virtual void v_338();
    virtual void v_33c();
    virtual void v_340(short* a, short* b);
    virtual void v_344(short* a, short* b);
    virtual void v_348(float* a, float* b);
    virtual void v_34c(float* a, float* b);
    virtual void v_350();
    virtual void v_354();
    virtual void v_358();
    virtual void v_35c(short* a, short* b);
    virtual void v_360();
    virtual void v_364();
    virtual void v_368();
    virtual void v_36c(short* a, short* b, short* c, int d, int e);
    char pad_4[0x4];
    O5AADType* f8; // 0x8
    O5AADPlr* fc; // 0xc
    char pad_10[0x20];
    float f30; // 0x30
    char pad_34[0x1];
    char b35; // 0x35
    char pad_36[0x1];
    char b37; // 0x37
    float f38; // 0x38
    float f3c; // 0x3c
    char pad_40[0x4];
    float f44; // 0x44
    char b48; // 0x48
    char pad_49[0x3];
    short w4c; // 0x4c
    char pad_4e[0x2a];
    int f78; // 0x78
    char pad_7c[0xb4];
    O5AADSub130* f130; // 0x130
    char pad_134[0x28];
    int f15c; // 0x15c
    char b160; // 0x160
    char pad_161[0x54];
    char b1b5; // 0x1b5
    char pad_1b6[0x36];
    char b1ec; // 0x1ec
    char pad_1ed[0x1];
    short w1ee; // 0x1ee
    O5AADOrd* Order_52BDA0();
    short Hp_52F7A0();
    int Busy_531380(short* a, short* b);
};
class O5AADPc { public: int Get_4A2060(); };
class O5AADPe { public: char pad_0[0x84]; O5AADPc* f84; };
class O5AADWs { public: char pad_0[0x4c]; O5AADPe** f4c; };
class O5AADG {
public:
    char pad_0[0x1d8];
    int f1d8; // 0x1d8
    int f1dc; // 0x1dc
    char pad_1e0[0x23c];
    O5AADWs* f41c; // 0x41c
    char pad_420[0x1078];
    int f1498; // 0x1498
    int Player_422210(int i);
};
class C_tpnl_obj_5AAD10;
class O5AADScr {
public:
    virtual void v_000();
    virtual void v_004();
    virtual void v_008();
    virtual void v_00c();
    virtual void v_010();
    virtual void v_014();
    virtual void v_018();
    virtual void v_01c();
    virtual void v_020();
    virtual void v_024();
    virtual void v_028();
    virtual void v_02c();
    virtual void v_030();
    virtual void v_034();
    virtual void v_038();
    virtual void v_03c();
    virtual void v_040();
    virtual void v_044();
    virtual void v_048();
    virtual void v_04c();
    virtual void v_050();
    virtual void v_054();
    virtual void v_058();
    virtual void v_05c();
    virtual void v_060();
    virtual void v_064();
    virtual void v_068();
    virtual void v_06c();
    virtual void v_070();
    virtual void v_074();
    virtual void v_078();
    virtual void v_07c();
    virtual void v_080();
    virtual void v_084();
    virtual void v_088();
    virtual void v_08c();
    virtual void v_090();
    virtual void v_094();
    virtual void v_098();
    virtual void v_09c();
    virtual void v_0a0();
    virtual void v_0a4();
    virtual void v_0a8();
    virtual void v_0ac();
    virtual void v_0b0();
    virtual void v_0b4();
    virtual void v_0b8();
    virtual void v_0bc();
    virtual void v_0c0();
    virtual void v_0c4(C_tpnl_obj_5AAD10* p, int a, int b, int c);
    char pad_4[0x12d4];
    int f12d8; // 0x12d8
    int f12dc; // 0x12dc
    void Redraw_4E00D0();
};
class C_tpnl_obj_5AAD10 {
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
    virtual void v_024();
    virtual void v_028();
    virtual void v_02c();
    virtual void v_030();
    virtual void v_034();
    virtual void v_038();
    virtual void v_03c();
    virtual void v_040();
    virtual void v_044();
    virtual void v_048();
    virtual void v_04c();
    virtual void v_050();
    virtual void v_054();
    virtual void v_058();
    virtual void v_05c();
    virtual void v_060();
    virtual void v_064();
    virtual void v_068();
    virtual void v_06c();
    virtual void v_070();
    virtual void v_074();
    virtual void v_078();
    virtual void v_07c();
    virtual void v_080();
    virtual void v_084();
    virtual void v_088();
    virtual void v_08c();
    virtual void v_090();
    virtual void v_094();
    virtual void v_098();
    virtual void v_09c();
    virtual void v_0a0();
    virtual void v_0a4();
    virtual void v_0a8();
    virtual void v_0ac();
    virtual void v_0b0();
    virtual void v_0b4();
    virtual void v_0b8();
    virtual void v_0bc();
    virtual void v_0c0();
    virtual void v_0c4();
    virtual void v_0c8();
    virtual int v_0cc(int a, int b);
    char pad_4[0x34];
    int f38; // 0x38
    char pad_3c[0x4];
    O5AADScr* f40; // 0x40
    char pad_44[0x28];
    int f6c; // 0x6c
    char pad_70[0x7e0];
    O5AADPlr* f850; // 0x850
    O5AADObj* f854; // 0x854
    char pad_858[0x4];
    unsigned long f85c; // 0x85c
    unsigned long f860; // 0x860
    char b864; // 0x864
    char pad_865[0x3];
    O5AADType* f868; // 0x868
    char pad_86c[0x4];
    short w870; // 0x870
    char pad_872[0x2];
    float f874; // 0x874
    char b878; // 0x878
    char pad_879[0x3];
    float f87c; // 0x87c
    short w880; // 0x880
    char pad_882[0xa];
    float f88c; // 0x88c
    short w890; // 0x890
    short w892; // 0x892
    short w894; // 0x894
    char pad_896[0x2];
    float f898; // 0x898
    float f89c; // 0x89c
    short w8a0; // 0x8a0
    short w8a2; // 0x8a2
    short w8a4; // 0x8a4
    char pad_8a6[0x64];
    char b90a; // 0x90a
    char pad_90b[0x1];
    float f90c; // 0x90c
    float f910; // 0x910
    char pad_914[0x8];
    char b91c; // 0x91c
    char pad_91d[0x3];
    O5AADPlr* f920; // 0x920
    char pad_924[0x4];
    unsigned char b928; // 0x928
    char pad_929[0x3];
    int f92c[9]; // 0x92c
    int f950; // 0x950
    char b954; // 0x954
    char b955; // 0x955
    char b956; // 0x956
    char pad_957[0x1];
    short w958; // 0x958
    char pad_95a[0x2];
    int f95c; // 0x95c
    float f960; // 0x960
    short w964; // 0x964
    void Base_4A1160();
    void SetObj_5A78A0(int o);
    void Refresh_5AB490();
    int HandleIdle_5AAD10();
};

#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
extern O5AADG* g_O5AAD_6645C4;   // 0x6645C4
extern int g_O5AAD_772210;       // 0x772210
#endif

// WIP: everything matches up to the unit (+0x854 type 0x50) section. There the
// original keeps `u = f854` as a separate variable (`mov edi,eax` after the
// type test) while VC6 here coalesces it into the load (`mov edi,[esi+0x854]`),
// which rotates the scratch registers of the rest of that section. Loading u
// through `O5AADObj*& ur = f854; u = ur;` fixes the whole phase except that one
// load (reload instead of the eax copy). Catalog size 1809 is short: the body
// runs to 0x5AB48D (aliases 0x5AB421/0x5AB483 are its tail).
WIP_FUNC(0x5AAD10)
int C_tpnl_obj_5AAD10::HandleIdle_5AAD10()
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    Base_4A1160();
    if (!f6c)
        return 0;
    if (timeGetTime() - f85c < f860)
        return 0;
    f85c = timeGetTime();

    if (b864 == 2) {
        for (int i = 1; i < 9; i++) {
            int p = g_O5AAD_6645C4->Player_422210(i);
            O5AADWs* ws;
            if (p > 0 && f92c[p] != (ws = g_O5AAD_6645C4->f41c, ws->f4c[p]->f84->Get_4A2060())) {
                if (!f38)
                    v_020(1);
                Refresh_5AB490();
                return 0;
            }
        }
        return 0;
    }

    if ((f850 == 0 && f854 != 0) || (f850 != 0 && f850->f1a4 != f854)) {
        if (f850)
            SetObj_5A78A0((int)f850->f1a4);
        else
            SetObj_5A78A0(0);
        return 0;
    }
    if (f850 && f854 && f854->fc != f850 && f854->f8->w10 != 0x2d && f854->f8->w10 != 0x54
        && f850->f8c->f34->b8ece
        && f850->f88->Terrain_5DDB50((int)f854->f38, (int)f854->f3c) != 0xf) {
        O5AADObj* o = f854;
        if (o->f8->b4 < 0x32 || !o->b160 || !(g_O5AAD_772210 & o->f15c)) {
            f850->Select_4AD860(o);
            return 0;
        }
    }

    {
    int a = 0;
    int b = 0;
    short s0, s1;
    short x, y;
    float r0;
    int act;
    float r1;
    if (f854) {
    if (f854->fc != f920) {
        a = 1; b = 1;
    } else if (f854->b37 != b91c) {
        a = 1; b = 1;
    } else if (f854->f8 != f868) {
        a = 1; b = 1;
    } else if (f854->v_218() != w880) {
        a = 1; b = 1;
    } else if (f854->f44 != f874) {
        a = 1;
        if (f854->f44 == 0.0f || f874 == 0.0f)
            b = 1;
    } else if (f854->w4c != w870 || f854->f30 != f88c || f854->f8->f2c != f910) {
        a = 1;
    }

    if (f854->f8->b4 >= 0x46 && f854->f8->b4 != 0xf) {
        if (!b && f854->v_164() != b928) {
            b = 1;
            goto tail;
        }
        if (!a) {
            f854->v_340(&s0, &s1);
            if (s0 != w890) a = 1;
            else {
                f854->v_35c(&s0, &s1);
                if (s0 != w892) a = 1;
                else {
                    f854->v_344(&s0, &s1);
                    if (s0 != w894) a = 1;
                    else {
                        f854->v_348(&r0, &r1);
                        if (r0 != f898) a = 1;
                        else {
                            f854->v_34c(&r0, &r1);
                            if (r0 != f89c) a = 1;
                            else if (f854->f8->b4 == 0x50 && f854->b1b5 != b955) a = 1;
                        }
                    }
                }
            }
        }
        if (!b) {
            O5AADObj* o = f854;
            if (o->f8->b4 == 0x50 && (o->b1ec != b956 || o->w1ee != w958)) {
                b = 1;
                goto tail;
            }
            if (o->fc == f850 && o->Order_52BDA0() && b954 != f854->Order_52BDA0()->b169) {
                b = 1;
                goto tail;
            }
            if (f854->f78 != f95c) {
                b = 1;
                goto tail;
            }
            if (f854->f8->w16 != w964) {
                b = 1;
                goto tail;
            }
        }
    }

    if (!a) {
        O5AADObj* o = f854;
        O5AADType* t = o->f8;
        if (t->b4 >= 0x1e && g_O5AAD_6645C4->f1dc == 0x14 && g_O5AAD_6645C4->f1498) {
            if (o->b35 != b90a || t->fb8 != f90c)
                a = 1;
        }
    }
    if (!a || !b) {
        if (f854->f8->b4 == 0x50) {
            O5AADObj* u = f854;
            if (u->b48 != b878) {
                b = 1;
                goto tail;
            }
            if (!a || !b) {
                short hp = u->Hp_52F7A0();
                if (hp != f87c) {
                    a = 1;
                    if (hp > 99.0f) {
                        b = 1;
                        goto tail;
                    }
                }
            }
            if (!a || !b) {
                u->v_36c((short*)&act, &x, &y, 0, 0);
                if ((short)act != 0x67 && (short)act != 0x66 && (short)act != 0x7b && (short)act != 0x7c && (short)act != 0x7d) {
                    if (u->Busy_531380(&x, &y))
                        act = 0x66;
                }
                if ((short)act != w8a0 || x != w8a2 || y != w8a4) {
                    a = 1;
                    if ((short)act != w8a0 || x != w8a2) {
                        b = 1;
                    }
                }
            }
            if (!a || !b) {
                O5AADObj* o = f854;
                if (o->fc == f850 && (o->f8->w10 == 0x32 || o->f8->w10 == 0xc7)) {
                    O5AADHit* h = u->f130->Get_406170();
                    if (h) {
                        float r = h->f2c;
                        if (f950 != (int)(r + f854->f44 + 0.5f))
                            a = 1;
                    }
                }
            }
            if (!a || !b) {
                O5AADObj* o = f854;
                if (o->f8->w10 == 0x52 && o->fc == f850) {
                    float v = f850->fa8->fc;
                    if ((f960 < 400.0f && v >= 400.0f) || (f960 >= 400.0f && v < 400.0f)) {
                        b = 1;
                        goto tail;
                    }
                }
            }
        }
    }
    if (a) {
tail:
    if (!f38)
        v_020(1);
    Refresh_5AB490();
    if (g_O5AAD_6645C4->f1d8 != 7 && v_0cc(f40->f12d8, f40->f12dc))
        f40->Redraw_4E00D0();
    if (b)
        f40->v_0c4(this, 1, 0, 0);
    }
    }
    return 0;
    }
#endif
}

class Td5ac1b0 {
public:
    void Other_5ac1b0();
};
class Sd5AC190 {
public:
    Sd5AC190* D_5AC190(int flags);
};
MATCH_FUNC(0x5AC190)
Sd5AC190* Sd5AC190::D_5AC190(int flags)
{
    ((Td5ac1b0*)this)->Other_5ac1b0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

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
        sub_5F90B0((int)this);
    return this;
}

class Td5b1190 {
public:
    void Other_5b1190();
};
class Sd5B1170 {
public:
    Sd5B1170* D_5B1170(int flags);
};
MATCH_FUNC(0x5B1170)
Sd5B1170* Sd5B1170::D_5B1170(int flags)
{
    ((Td5b1190*)this)->Other_5b1190();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

class Td5c09d0 {
public:
    void Other_5c09d0();
};
class Sd5C09B0 {
public:
    Sd5C09B0* D_5C09B0(int flags);
};
MATCH_FUNC(0x5C09B0)
Sd5C09B0* Sd5C09B0::D_5C09B0(int flags)
{
    ((Td5c09d0*)this)->Other_5c09d0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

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
        sub_5F90B0((int)this);
    return this;
}

class Td5c53a0 {
public:
    void Other_5c53a0();
};
class Sd5C5380 {
public:
    Sd5C5380* D_5C5380(int flags);
};
MATCH_FUNC(0x5C5380)
Sd5C5380* Sd5C5380::D_5C5380(int flags)
{
    ((Td5c53a0*)this)->Other_5c53a0();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

// 0x5C7AB0 — C_vt62C7CC (main view, a C_view): object near screen (x, y).
// Picks the tile under the cursor (Pick mode 0x28); if its terrain is one of
// 7/8/0x1D/0x1E/0x1F, scans the 5x5 tiles around it for an object of type
// 0x32 or 0x165 whose tile footprint covers the picked tile. Note `yy <= h`
// (original off-by-one).
// WIP: only diff is the tile address in the inner loop: original
// `mov eax,[rowp]; mov eax,[eax]; add eax,edx; mov cl,[eax+0xd]`, ours copies
// the offset first (`mov eax,edx; mov ebp,[ecx]; mov cl,[eax+ebp+0xd]; add eax,ebp`).
struct G7AB0Type { char pad0[0x10]; short id_10; };
struct G7AB0Obj {
    char pad0[8];
    G7AB0Type* type_8;      // +0x08
    char padc[0x38 - 0xc];
    float x_38;             // +0x38
    float y_3c;             // +0x3c
};
struct G7AB0Tile {          // 28 bytes
    char pad0[5];
    unsigned char terrain_5;   // +0x05
    char pad6[0xd - 6];
    unsigned char count_d;     // +0x0d
    char pade[0x14 - 0xe];
    G7AB0Obj** objs_14;        // +0x14
    char pad18[0x1c - 0x18];
};
struct G7AB0Map {
    char pad0[8];
    int width_8;            // +0x08
    int height_c;           // +0x0c
    char pad10[0x8e8c - 0x10];
    G7AB0Tile** rows_8e8c;  // +0x8e8c
};
struct G7AB0Pick { float x; float y; short sx; short sy; void* obj; int f10; };
class C_vt62C7CC_7AB0 {
public:
    char pad0[0x110];
    G7AB0Map* map_110;      // +0x110
    char Pick_5E1A50(unsigned char mode, unsigned char level, int x, int y, G7AB0Pick* out,
                     void* sel, int any);
    G7AB0Obj* FindNear_5C7AB0(int x, int y);
};

WIP_FUNC(0x5C7AB0)
G7AB0Obj* C_vt62C7CC_7AB0::FindNear_5C7AB0(int x, int y)
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    G7AB0Pick pick;
    if (Pick_5E1A50(0x28, 0, x, y, &pick, 0, 0) != 0x33)
        return 0;
    int tx = (int)pick.x;
    int ty = (int)pick.y;
    if (tx < 0)
        return 0;
    G7AB0Map* map = map_110;
    int w = map->width_8;
    if (tx >= w || ty < 0)
        return 0;
    int h = map->height_c;
    if (ty >= h)
        return 0;
    G7AB0Tile** rows = map->rows_8e8c;
    unsigned char t = rows[ty][tx].terrain_5;
    if (t != 7 && t != 8 && t != 0x1d && t != 0x1e && t != 0x1f)
        return 0;
    for (int yy = ty - 2; yy <= ty + 2; yy++) {
        for (int xx = tx - 2; xx <= tx + 2; xx++) {
            if (xx < 0 || xx >= w || yy < 0 || yy > h)
                continue;
            G7AB0Tile* tile = &rows[yy][xx];
            int n = tile->count_d;
            for (int i = 0; i < n; i++) {
                G7AB0Obj* o = tile->objs_14[i];
                short id = o->type_8->id_10;
                if (id == 0x32 || id == 0x165) {
                    int ox = (int)o->x_38;
                    int oy = (int)o->y_3c;
                    if (tx >= ox - 2 && tx <= ox + 1 && ty >= oy - 2 && ty <= oy + 1)
                        return o;
                }
            }
        }
    }
    return 0;
#endif
}

// 0x5C7E60 — C_vt62C7CC (main view): keyboard/edge map scrolling. Reads the
// keyboard, maps hotkey group 2 entries 0..7 (via 0x5C84A0) plus the edge-scroll
// globals to dx/dy, scales the step by elapsed time / world scroll rate and moves
// the view through 0x4ACA30; redraws itself and +0x8b0 when it scrolled.
// WIP: matches byte-for-byte except one instruction's position: the original
// computes elapsed = now - last_8c4 before the `scrolling_8c8` test and copies
// `now` to edi after both field loads; VC6 sinks the subtraction into the else
// unless last_8c4 is volatile, and with volatile it emits `mov edi,eax` before
// the loads (orig: load 8c4, load 8c8, mov edi,eax, sub).
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) int __stdcall GetKeyboardState(unsigned char* keys);
extern "C" __declspec(dllimport) void* __stdcall GetForegroundWindow(void);
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
#endif
struct G7E60World {
    char pad0[0x8d4];
    unsigned long scroll_div_8d4;     // +0x8d4
    float scroll_max_8d8;   // +0x8d8
};
struct G7E60View {
    char pad0[0x168];
    float x_168;            // +0x168
    float y_16c;            // +0x16c
    void SetView_4ACA30(float x, float y, int a3);
};
struct G7E60Wnd {
    int f0;
    void* hwnd_4;           // +0x4
};
struct G7E60Game {
    char pad0[0x24];
    G7E60World* world_24;   // +0x24
    char pad28[0x1d8 - 0x28];
    int state_1d8;          // +0x1d8
    int M_41F660(int a);
};
extern G7E60Game* g_G7E60_6645C4;
extern int g_G7E60_7715D8;   // 0x7715D8 edge-scroll active
extern int g_G7E60_7715DC;   // 0x7715DC edge-scroll direction

class C_vt62C7CC_7E60 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void Redraw_20(int a);
    char pad4[0x20 - 4];
    G7E60Wnd* wnd_20;       // +0x20
    char pad24[0x78 - 0x24];
    int active_78;          // +0x78
    char pad7c[0x10c - 0x7c];
    G7E60View* view_10c;    // +0x10c
    char pad110[0x8b0 - 0x110];
    C_vt62C7CC_7E60* child_8b0; // +0x8b0
    char pad8b4[0x8c4 - 0x8b4];
    volatile unsigned long last_8c4; // +0x8c4 (volatile: see WIP note)
    int scrolling_8c8;      // +0x8c8
    bool Key_5C84A0(int group, int idx, unsigned char* keys);
    int KeyScroll_5C7E60();
};

WIP_FUNC(0x5C7E60)
int C_vt62C7CC_7E60::KeyScroll_5C7E60()
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    if (g_G7E60_6645C4->M_41F660(0) == 1)
        goto fail;
    {
        int st = g_G7E60_6645C4->state_1d8;
        if (st != 4 && st != 6 && st != 7 && st != 5)
            goto fail;
    }
    if (GetForegroundWindow() != wnd_20->hwnd_4 || !active_78)
        goto fail;
    {
        unsigned char keys[256];
        GetKeyboardState(keys);
        short dx = 0;
        short dy = 0;
        int result = 0;
        G7E60World* world = g_G7E60_6645C4->world_24;
        if (view_10c) {
            if (Key_5C84A0(2, 0, keys))
                dx = -1;
            else if (Key_5C84A0(2, 1, keys))
                dx = 1;
            if (Key_5C84A0(2, 2, keys))
                dy = -1;
            else if (Key_5C84A0(2, 3, keys))
                dy = 1;
            if (Key_5C84A0(2, 4, keys))
                dx = -1;
            else if (Key_5C84A0(2, 5, keys))
                dx = 1;
            if (Key_5C84A0(2, 6, keys))
                dy = -1;
            else if (Key_5C84A0(2, 7, keys))
                dy = 1;
            if (g_G7E60_7715D8) {
                switch (g_G7E60_7715DC) {
                case 0:
                    dx = -1;
                    break;
                case 1:
                    dx = 1;
                    break;
                case 2:
                case 3:
                    dy = -1;
                    break;
                }
            }
            if (dx != 0 || dy != 0) {
                unsigned long now = timeGetTime();
                unsigned long elapsed = now - last_8c4;
                float step;
                if (!scrolling_8c8) {
                    step = 1.0f;
                    scrolling_8c8 = 1;
                } else {
                    float f = (float)elapsed / (float)world->scroll_div_8d4;
                    float t = (float)(int)f;
                    step = t + ((f - t) < 0.5f ? 0.0f : 0.5f);
                }
                if (step > world->scroll_max_8d8)
                    step = world->scroll_max_8d8;
                if (step > 0.0f) {
                    float step2 = step + step;
                    if (step2 > world->scroll_max_8d8)
                        step2 = world->scroll_max_8d8;
                    if (dx == -1)
                        view_10c->SetView_4ACA30(view_10c->x_168 - step, view_10c->y_16c - step, 0);
                    else if (dx == 1)
                        view_10c->SetView_4ACA30(view_10c->x_168 + step, view_10c->y_16c + step, 0);
                    if (dy == -1)
                        view_10c->SetView_4ACA30(view_10c->x_168 + step2, view_10c->y_16c - step2, 0);
                    else if (dy == 1)
                        view_10c->SetView_4ACA30(view_10c->x_168 - step2, view_10c->y_16c + step2, 0);
                    last_8c4 = now;
                    result = 1;
                }
            }
        }
        if (dx == 0 && dy == 0)
            scrolling_8c8 = 0;
        if (result) {
            Redraw_20(1);
            if (child_8b0)
                child_8b0->Redraw_20(1);
        }
        return result;
    }
fail:
    scrolling_8c8 = 0;
    return 0;
#endif
}


class Td5c8790 {
public:
    void Other_5c8790();
};
class Sd5C8770 {
public:
    Sd5C8770* D_5C8770(int flags);
};
MATCH_FUNC(0x5C8770)
Sd5C8770* Sd5C8770::D_5C8770(int flags)
{
    ((Td5c8790*)this)->Other_5c8790();
    if (flags & 1)
        sub_5F90B0((int)this);
    return this;
}

// 0x545050 — construct via helper then install vtable 0x6289FC.
extern char g_vt_6289FC;
class Tc405790 {
public:
    void Other_405790(int a1);
};
class Sc545050 {
public:
    Sc545050* Init_545050(int a1);
};
MATCH_FUNC(0x545050)
Sc545050* Sc545050::Init_545050(int a1)
{
    ((Tc405790*)this)->Other_405790(a1);
    *(void**)this = &g_vt_6289FC;
    return this;
}

// 0x595A90 — construct via helper then install vtable 0x62AF98.
extern char g_vt_62AF98;
class Tc462500 {
public:
    void Other_462500(int a1);
};
class Sc595A90 {
public:
    Sc595A90* Init_595A90(int a1);
};
MATCH_FUNC(0x595A90)
Sc595A90* Sc595A90::Init_595A90(int a1)
{
    ((Tc462500*)this)->Other_462500(a1);
    *(void**)this = &g_vt_62AF98;
    return this;
}

// 0x5C30C0 — construct via helper then install vtable 0x62C5A4.
extern char g_vt_62C5A4;
class Tc5D0370 {
public:
    void Other_5D0370(int a1);
};
class Sc5C30C0 {
public:
    Sc5C30C0* Init_5C30C0(int a1);
};
MATCH_FUNC(0x5C30C0)
Sc5C30C0* Sc5C30C0::Init_5C30C0(int a1)
{
    ((Tc5D0370*)this)->Other_5D0370(a1);
    *(void**)this = &g_vt_62C5A4;
    return this;
}

// 0x53DA60 — helper call then three-argument call on the subobject at +0x40.
extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);
class Ta4098D0 {
public:
    void Other_4098D0(int a1);
};
class Sb53DA60 {
public:
    void M_53DA60(int a1);
};
MATCH_FUNC(0x53DA60)
void Sb53DA60::M_53DA60(int a1)
{
    ((Ta4098D0*)this)->Other_4098D0(a1);
    sub_4BEBD0(a1, (char*)this + 0x40, 4);
}

// 0x596C50 — helper call then three-argument call on the subobject at +0x1c2.
class Ta598850 {
public:
    void Other_598850(int a1);
};
class Sb596C50 {
public:
    void M_596C50(int a1);
};
MATCH_FUNC(0x596C50)
void Sb596C50::M_596C50(int a1)
{
    ((Ta598850*)this)->Other_598850(a1);
    sub_4BEBD0(a1, (char*)this + 0x1c2, 2);
}

// 0x53F020 — helper test then nested field at +0xc8.
class Th409A10 {
public:
    int Other_409A10();
};
class Aa53F020 {
public:
    char pad_00[8];
    void* field_08;               // +8
};
class Bb53F020 {
public:
    char pad_00[8];
    void* field_08;               // +8
};
class Cc53F020 {
public:
    char pad_00[0xc8];
    int field_c8;                 // +0xc8
};
class Sc53F020 {
public:
    char pad_00[8];
    Aa53F020* field_08;           // +8
    int M_53F020();
};
MATCH_FUNC(0x53F020)
int Sc53F020::M_53F020()
{
    int r = ((Th409A10*)this)->Other_409A10();
    if (r)
        return r;
    return ((Cc53F020*)((Bb53F020*)this->field_08)->field_08)->field_c8;
}

// 0x53F040 — helper test then nested field at +0x18.
class Th409A10b {
public:
    int Other_409A10();
};
class Bb53F040 {
public:
    char pad_00[8];
    void* field_08;               // +8
};
class Cb53F040 {
public:
    char pad_00[0x18];
    int field_18;                 // +0x18
};
class Sc53F040 {
public:
    char pad_00[8];
    Aa53F020* field_08;           // +8
    int M_53F040();
};
MATCH_FUNC(0x53F040)
int Sc53F040::M_53F040()
{
    int r = ((Th409A10b*)this)->Other_409A10();
    if (r)
        return r;
    return ((Cb53F040*)((Bb53F040*)this->field_08)->field_08)->field_18;
}

// 0x542660 — helper test then nested field at +0xc8.
class Th542410 {
public:
    int Other_542410();
};
class Sc542660 {
public:
    char pad_00[8];
    Aa53F020* field_08;           // +8
    int M_542660();
};
MATCH_FUNC(0x542660)
int Sc542660::M_542660()
{
    int r = ((Th542410*)this)->Other_542410();
    if (r)
        return r;
    return ((Cc53F020*)((Bb53F020*)this->field_08)->field_08)->field_c8;
}

// 0x542680 — helper test then nested field at +0x18.
class Sc542680 {
public:
    char pad_00[8];
    Aa53F020* field_08;           // +8
    int M_542680();
};
MATCH_FUNC(0x542680)
int Sc542680::M_542680()
{
    int r = ((Th542410*)this)->Other_542410();
    if (r)
        return r;
    return ((Cb53F040*)((Bb53F040*)this->field_08)->field_08)->field_18;
}

// 0x54A430 — helper test then nested field at +0xc8.
class Th54A3E0 {
public:
    int Other_54A3E0();
};
class Sc54A430 {
public:
    char pad_00[8];
    Aa53F020* field_08;           // +8
    int M_54A430();
};
MATCH_FUNC(0x54A430)
int Sc54A430::M_54A430()
{
    int r = ((Th54A3E0*)this)->Other_54A3E0();
    if (r)
        return r;
    return ((Cc53F020*)((Bb53F020*)this->field_08)->field_08)->field_c8;
}

// 0x54A450 — helper test then nested field at +0x18.
class Sc54A450 {
public:
    char pad_00[8];
    Aa53F020* field_08;           // +8
    int M_54A450();
};
MATCH_FUNC(0x54A450)
int Sc54A450::M_54A450()
{
    int r = ((Th54A3E0*)this)->Other_54A3E0();
    if (r)
        return r;
    return ((Cb53F040*)((Bb53F040*)this->field_08)->field_08)->field_18;
}

// 0x5A6AA0 — store two arguments then vtable call with constant one.
struct VT5A6AA0 {
    char pad_00[0x20];
    void (__stdcall *slot_20)(int a1);
};
class S5A6AA0 {
public:
    char pad_00[0x128];
    int field_128;                // +0x128
    int field_12c;                // +0x12c
    void M_5A6AA0(int a1, int a2);
};
MATCH_FUNC(0x5A6AA0)
void S5A6AA0::M_5A6AA0(int a1, int a2)
{
    this->field_128 = a1;
    this->field_12c = a2;
    ((VT5A6AA0*)*(void**)this)->slot_20(1);
}

// 0x53CC60 — three-argument constructor wrapper with type word 0x6b.
class Tc4095A0 {
public:
    void Other_4095A0(int a1, int a2, int a3);
};
extern char g_vt_6280B4;
class Sc53CC60 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    Sc53CC60* Init_53CC60(int a1, int a2);
};
MATCH_FUNC(0x53CC60)
Sc53CC60* Sc53CC60::Init_53CC60(int a1, int a2)
{
    ((Tc4095A0*)this)->Other_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_6280B4;
    this->type_04 = 0x6b;
    return this;
}

// 0x53E820 — three-argument constructor wrapper with type word 0x87.
extern char g_vt_628280;
class Sc53E820 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    Sc53E820* Init_53E820(int a1, int a2);
};
MATCH_FUNC(0x53E820)
Sc53E820* Sc53E820::Init_53E820(int a1, int a2)
{
    ((Tc4095A0*)this)->Other_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_628280;
    this->type_04 = 0x87;
    return this;
}

// 0x540750 — three-argument constructor wrapper with type word 0x85.
extern char g_vt_628448;
class Sc540750 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    Sc540750* Init_540750(int a1, int a2);
};
MATCH_FUNC(0x540750)
Sc540750* Sc540750::Init_540750(int a1, int a2)
{
    ((Tc4095A0*)this)->Other_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_628448;
    this->type_04 = 0x85;
    return this;
}

// 0x541020 — three-argument constructor wrapper with type word 0x79.
extern char g_vt_628608;
class Sc541020 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    Sc541020* Init_541020(int a1, int a2);
};
MATCH_FUNC(0x541020)
Sc541020* Sc541020::Init_541020(int a1, int a2)
{
    ((Tc4095A0*)this)->Other_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_628608;
    this->type_04 = 0x79;
    return this;
}

// 0x542A50 — three-argument constructor wrapper with type word 0x69.
extern char g_vt_6287CC;
class Sc542A50 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    Sc542A50* Init_542A50(int a1, int a2);
};
MATCH_FUNC(0x542A50)
Sc542A50* Sc542A50::Init_542A50(int a1, int a2)
{
    ((Tc4095A0*)this)->Other_4095A0(a1, a2, 1);
    *(void**)this = &g_vt_6287CC;
    this->type_04 = 0x69;
    return this;
}

// 0x547900 — helper then two subobject appends at +0x40 and +0x44.
class Sc547900 {
public:
    void M_547900(int a1);
};
MATCH_FUNC(0x547900)
void Sc547900::M_547900(int a1)
{
    ((Ta4098D0*)this)->Other_4098D0(a1);
    sub_4BEBD0(a1, (char*)this + 0x40, 4);
    sub_4BEBD0(a1, (char*)this + 0x44, 4);
}

// 0x548810 — helper then appends at +0x40 (size 1) and +0x44 (size 4).
class Sc548810 {
public:
    void M_548810(int a1);
};
MATCH_FUNC(0x548810)
void Sc548810::M_548810(int a1)
{
    ((Ta4098D0*)this)->Other_4098D0(a1);
    sub_4BEBD0(a1, (char*)this + 0x40, 1);
    sub_4BEBD0(a1, (char*)this + 0x44, 4);
}

// 0x54AD00 — helper then appends at +0x40 (size 2) and +0x44 (size 4).
class Sc54AD00 {
public:
    void M_54AD00(int a1);
};
MATCH_FUNC(0x54AD00)
void Sc54AD00::M_54AD00(int a1)
{
    ((Ta4098D0*)this)->Other_4098D0(a1);
    sub_4BEBD0(a1, (char*)this + 0x40, 2);
    sub_4BEBD0(a1, (char*)this + 0x44, 4);
}

// 0x58AA50 — two-argument constructor wrapper installing vtable 0x62AAE0.
extern char g_vt_62AAE0;
class Tc43A380 {
public:
    void Other_43A380(int a1, int a2);
};
class Sc58AA50 {
public:
    int vtable_00;
    Sc58AA50* Init_58AA50(int a1, int a2);
};
MATCH_FUNC(0x58AA50)
Sc58AA50* Sc58AA50::Init_58AA50(int a1, int a2)
{
    ((Tc43A380*)this)->Other_43A380(a1, a2);
    *(void**)this = &g_vt_62AAE0;
    return this;
}

// 0x59BB70 — two-argument constructor wrapper installing vtable 0x62B4E8.
extern char g_vt_62B4E8;
class Tc49A160 {
public:
    void Other_49A160(int a1, int a2);
};
class Sc59BB70 {
public:
    int vtable_00;
    Sc59BB70* Init_59BB70(int a1, int a2);
};
MATCH_FUNC(0x59BB70)
Sc59BB70* Sc59BB70::Init_59BB70(int a1, int a2)
{
    ((Tc49A160*)this)->Other_49A160(a1, a2);
    *(void**)this = &g_vt_62B4E8;
    return this;
}

#pragma optimize("s", on)
// 0x54E490 — remainder plus first argument forwarded to the helper.
extern int __cdecl sub_5FCA45();
extern int __cdecl sub_54E420(int a1);
MATCH_FUNC(0x54E490)
int __cdecl sub_54E490(int a1, int a2)
{
    return sub_54E420(sub_5FCA45() % a2 + a1);
}

// 0x54E660 — remainder plus first argument forwarded to the helper.
extern int __cdecl sub_54E580(int a1);
MATCH_FUNC(0x54E660)
int __cdecl sub_54E660(int a1, int a2)
{
    return sub_54E580(sub_5FCA45() % a2 + a1);
}

// 0x54E830 — remainder plus first argument forwarded to the helper.
extern int __cdecl sub_54E750(int a1);
MATCH_FUNC(0x54E830)
int __cdecl sub_54E830(int a1, int a2)
{
    return sub_54E750(sub_5FCA45() % a2 + a1);
}
#pragma optimize("s", off)

// 0x53CD00 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_6280B4f;
extern void __stdcall sub_409600(int a1, int a2);
class Sc53CD00 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x1a];
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    char pad_2c[4];
    int field_30;                 // +0x30
    Sc53CD00* Init_53CD00(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x53CD00)
Sc53CD00* Sc53CD00::Init_53CD00(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    *(void**)this = &g_vt_6280B4f;
    this->type_04 = 0x6b;
    this->field_20 = a3;
    this->field_24 = a4;
    this->field_28 = a5;
    return this;
}

// 0x53D9A0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_62819Cf;
class Sc53D9A0 {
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
    Sc53D9A0* Init_53D9A0(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x53D9A0)
Sc53D9A0* Sc53D9A0::Init_53D9A0(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    *(void**)this = &g_vt_62819Cf;
    this->type_04 = 0x65;
    this->field_20 = a3;
    this->field_24 = a4;
    this->field_28 = a5;
    this->field_40 = 0;
    return this;
}

// 0x5478B0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_628D40f;
class Sc5478B0 {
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
    Sc5478B0* Init_5478B0(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x5478B0)
Sc5478B0* Sc5478B0::Init_5478B0(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    *(void**)this = &g_vt_628D40f;
    this->type_04 = 0x83;
    this->field_20 = a3;
    this->field_24 = a4;
    this->field_28 = a5;
    this->field_40 = -1;
    return this;
}

// 0x541050 — two-argument constructor wrapper, field +0x30.
extern char g_vt_628608f;
class Sc541050 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x2a];
    int field_30;                 // +0x30
    Sc541050* Init_541050(int a1, int a2);
};
MATCH_FUNC(0x541050)
Sc541050* Sc541050::Init_541050(int a1, int a2)
{
    sub_409600(a1, 1);
    *(void**)this = &g_vt_628608f;
    this->type_04 = 0x79;
    this->field_30 = a2;
    return this;
}

// 0x544D80 — two-argument constructor wrapper, field +0x40.
extern char g_vt_628998f;
class Sc544D80 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x3a];
    int field_40;                 // +0x40
    Sc544D80* Init_544D80(int a1, int a2);
};
MATCH_FUNC(0x544D80)
Sc544D80* Sc544D80::Init_544D80(int a1, int a2)
{
    sub_409600(a1, 1);
    *(void**)this = &g_vt_628998f;
    this->field_40 = a2;
    this->type_04 = 0x7b;
    return this;
}

// 0x54ABE0 — three-argument constructor wrapper, word +0x40, dword +0x44.
extern char g_vt_6290C4f;
class Sc54ABE0 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x3a];
    short word_40;                // +0x40
    char pad_42[2];
    int field_44;                 // +0x44
    Sc54ABE0* Init_54ABE0(int a1, int a2, int a3);
};
MATCH_FUNC(0x54ABE0)
Sc54ABE0* Sc54ABE0::Init_54ABE0(int a1, int a2, int a3)
{
    sub_409600(a1, 1);
    this->field_44 = a3;
    *(void**)this = &g_vt_6290C4f;
    this->type_04 = 0x67;
    this->word_40 = a2;
    return this;
}

// 0x5433C0 — five-argument constructor wrapper with constant defaults +0x40..+0x54.
extern char g_vt_6288B8f;
class Sc5433C0 {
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
    int field_44;                 // +0x44
    int field_48;                 // +0x48
    short word_4c;               // +0x4c
    char pad_4e[2];
    float field_50;               // +0x50
    float field_54;               // +0x54
    Sc5433C0* Init_5433C0(int a1, int a2, int a3, int a4, int a5);
};
WIP_FUNC(0x5433C0)
Sc5433C0* Sc5433C0::Init_5433C0(int a1, int a2, int a3, int a4, int a5)
{
    // Original never hoists an arg store: a2/a3 -> ecx/edx right after the
    // call, a4 -> ecx after the +0x30 store, a5 -> edx after the +0x20 store,
    // +0x24/+0x28 stored last (after vtable/type). VC6 here always loads one
    // of a4/a5 into eax before the xor and stores it first. Searched all 120
    // orders of {+20, vt+type, +24, +28, defaults} after +30 (best 6 '!' lines,
    // this order: 30,20,vt,type,28,24), 30 random orders with the defaults
    // split, float a4/a5, and dead intermediate vtable/type stores: no change.
    sub_409600(a1, 1);
    this->field_30 = a2;
    this->field_20 = a3;
    *(void**)this = &g_vt_6288B8f;
    this->type_04 = 0x6e;
    this->field_28 = a5;
    this->field_24 = a4;
    this->field_44 = 0;
    this->word_4c = 0;
    this->field_50 = -1.0f;
    this->field_54 = -1.0f;
    this->field_48 = -1;
    this->field_40 = -1;
    return this;
}

// 0x53F520 — five-argument constructor wrapper with default fields at +0x40..+0x5c.
extern char g_vt_628368f;
class Sc53F520 {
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
    char byte_40;                 // +0x40
    char pad_41[3];
    float field_44;               // +0x44
    float field_48;               // +0x48
    char byte_4c;                 // +0x4c
    char byte_4d;                 // +0x4d
    char pad_4e[2];
    int field_50;                 // +0x50
    int field_54;                 // +0x54
    int field_58;                 // +0x58
    int field_5c;                 // +0x5c
    Sc53F520* Init_53F520(int a1, int a2, int a3, int a4, int a5);
};
WIP_FUNC(0x53F520)
Sc53F520* Sc53F520::Init_53F520(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    // Original loads a4 into ecx at 0x1c and a5 into edx at 0x23, then defers
    // the +0x24/+0x28 stores past vtable/type. All tried source orders keep the
    // late-argument loads after the zero block. Same scheduling problem as
    // 0x5433C0 (see there); not re-searched separately.
    this->field_30 = a2;
    this->field_20 = a3;
    this->byte_4c = 0;
    this->byte_4d = 0;
    this->field_50 = 0;
    this->field_54 = 0;
    this->field_58 = 0;
    this->byte_40 = 0;
    this->field_44 = 1.0f;
    this->field_48 = -1.0f;
    this->field_5c = -1;
    *(void**)this = &g_vt_628368f;
    this->type_04 = 0x68;
    this->field_24 = a4;
    this->field_28 = a5;
    return this;
}

// 0x5486D0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_628F04f;
class Sc5486D0 {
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
    char byte_40;                 // +0x40
    char pad_41[3];
    int field_44;                 // +0x44
    Sc5486D0* Init_5486D0(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x5486D0)
Sc5486D0* Sc5486D0::Init_5486D0(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    *(void**)this = &g_vt_628F04f;
    this->type_04 = 0x6a;
    this->field_20 = a3;
    this->field_24 = a4;
    this->field_44 = 0;
    this->byte_40 = 0;
    this->field_28 = a5;
    return this;
}

// 0x54B1A0 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_6291ACf;
class Sc54B1A0 {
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
    float field_40;               // +0x40
    float field_44;               // +0x44
    Sc54B1A0* Init_54B1A0(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x54B1A0)
Sc54B1A0* Sc54B1A0::Init_54B1A0(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    *(void**)this = &g_vt_6291ACf;
    this->type_04 = 0x6f;
    this->field_20 = a3;
    this->field_24 = a4;
    this->field_40 = -1.0f;
    this->field_44 = -1.0f;
    this->field_28 = a5;
    return this;
}

// 0x540D30 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_628528f;
extern int __cdecl sub_5F8FF0(int a1, int a2);
class Sc540D30 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[2];
    void* field_08;               // +8
    char pad_0c[0x14];
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    char pad_2c[4];
    int field_30;                 // +0x30
    char pad_34[0xc];
    int field_40;                 // +0x40
    Sc540D30* Init_540D30(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x540D30)
Sc540D30* Sc540D30::Init_540D30(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    this->field_20 = a3;
    *(void**)this = &g_vt_628528f;
    this->type_04 = 0x6c;
    this->field_24 = a4;
    this->field_28 = a5;
    this->field_40 = sub_5F8FF0(*(short*)((char*)*(int*)((char*)*(int*)((char*)this->field_08 + 0xc) + 0x8c) + 0x48), 1);
    return this;
}

// 0x542B00 — five-argument constructor wrapper with fields at +0x20..+0x30.
extern char g_vt_6287CCf;
class Sc542B00 {
public:
    int vtable_00;                // +0
    short type_04;                // +4
    char pad_06[0x1a];
    int field_20;                 // +0x20
    int field_24;                 // +0x24
    int field_28;                 // +0x28
    char pad_2c[4];
    int field_30;                 // +0x30
    Sc542B00* Init_542B00(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x542B00)
Sc542B00* Sc542B00::Init_542B00(int a1, int a2, int a3, int a4, int a5)
{
    sub_409600(a1, 1);
    this->field_30 = a2;
    *(void**)this = &g_vt_6287CCf;
    this->type_04 = 0x69;
    this->field_20 = a3;
    this->field_24 = a4;
    this->field_28 = a5;
    return this;
}

// 0x522CD0 — free the +0x00 index array, its entries and the +0x04 block.
class C_cluster_522CD0 {
public:
    void** field_0;               // +0x00
    void* field_4;                // +0x04
    int field_8;                  // +0x08
    char pad_0c[0x3c - 0x0c];
    void* field_3c;               // +0x3C
    void* field_40;               // +0x40
    void* field_44;               // +0x44
    void* field_48;               // +0x48
    void* field_4c;               // +0x4C
    void M_522CD0();
    void M_522F90();
};
MATCH_FUNC(0x522CD0)
void C_cluster_522CD0::M_522CD0()
{
    for (int i = 0; i < field_8; i++) {
        void* p = field_0[i];
        if (p)
            sub_5F90B0((int)p);
    }
    if (field_0)
        sub_5F90B0((int)field_0);
    if (field_4)
        sub_5F90B0((int)field_4);
}

// 0x522F90 — free the five +0x3C..+0x4C pointer arrays then run the base clear.
MATCH_FUNC(0x522F90)
void C_cluster_522CD0::M_522F90()
{
    if (field_3c)
        sub_5F90B0((int)field_3c);
    if (field_40)
        sub_5F90B0((int)field_40);
    if (field_44)
        sub_5F90B0((int)field_44);
    if (field_48)
        sub_5F90B0((int)field_48);
    if (field_4c)
        sub_5F90B0((int)field_4c);
    this->M_522CD0();
}

// 0x522FF0 — sort the two coordinate pairs, clamp to +0x50/+0x54 and store.
class TClipSpan {
public:
    char pad_00[0x50];
    int field_50;                 // +0x50
    int field_54;                 // +0x54
    int field_58;                 // +0x58
    int field_5c;                 // +0x5C
    int field_60;                 // +0x60
    int field_64;                 // +0x64
    void SetRect_522FF0(int a1, int a2, int a3, int a4);
};
MATCH_FUNC(0x522FF0)
void TClipSpan::SetRect_522FF0(int a1, int a2, int a3, int a4)
{
    if (a1 > a3) {
        int t = a1;
        a1 = a3;
        a3 = t;
    }
    if (a2 > a4) {
        int t = a2;
        a2 = a4;
        a4 = t;
    }
    if (a2 < 0)
        a2 = 0;
    if (a4 < 0)
        return;
    if (a2 >= field_50)
        return;
    if (a4 >= field_50)
        a4 = field_50 - 1;
    if (a1 < 0)
        a1 = 0;
    if (a3 < 0)
        return;
    if (a1 >= field_54)
        return;
    if (a3 >= field_54)
        a3 = field_54 - 1;
    field_60 = a2;
    field_64 = a4;
    field_58 = a1;
    field_5c = a3;
}

// 0x5A6830 — state setter on the object with a vtable at +0: update the two
// +0x600/+0x2F0 targets together, reset +0x38, then notify slot +0x20.
class S5A6830 {
public:
    virtual void slot_000();
    virtual void slot_004();
    virtual void slot_008();
    virtual void slot_00c();
    virtual void slot_010();
    virtual void slot_014();
    virtual void slot_018();
    virtual void slot_01c();
    virtual void Vat_20(int v);

    char pad_04[0x38 - 4];        // 0x04..0x38
    int field_38;                 // +0x38
    char pad_3c[0x2f0 - 0x3c];    // 0x3C..0x2F0
    int field_2f0;                // +0x2F0
    char pad_2f4[0x600 - 0x2f4];  // 0x2F4..0x600
    int field_600;                // +0x600

    void M_5A6830(int a1);
};

MATCH_FUNC(0x5A6830)
void S5A6830::M_5A6830(int a1)
{
    if (field_600 != a1 || field_2f0 != a1)
    {
        field_600 = a1;
        field_2f0 = a1;
        field_38 = 0;
        this->Vat_20(1);
    }
}

// 0x521090 — store a4 at +0x78, run the 0x5210D0 dispatcher with a1/a2/a3 and
// bump the +0x5B0 counter only when it returns a valid slot and a2 has bit 1.
class T4EE210Obj {
public:
    char pad_00[0x78];
    int field_78;                 // +0x78 stored selector
    char pad_7c[0x5b0 - 0x7c];
    int field_5b0;                // +0x5B0 validity counter
    int M_5210D0(int a1, int a2, int a3);
    void M_521090(int a1, int a2, int a3, int a4);
};

MATCH_FUNC(0x521090)
void T4EE210Obj::M_521090(int a1, int a2, int a3, int a4)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_521090;
#endif
    field_78 = a4;
    int r = M_5210D0(a1, a2, a3);
    if (r != -1 && (a2 & 1))
        field_5b0++;
}

// 0x58A780 — copy the 0x6645C4-derived name at +0x1776 into +0x113, then run
// the two +0x58Axxx helpers and return this.
#pragma intrinsic(strcpy)
extern char* g_6645c4;
class S58A780 {
public:
    char pad_00[0x113];
    char name_113[1];             // +0x113 name buffer
    int M_58A9D0(int a1);
    void M_58A7F0(int a1);
    S58A780* M_58A780(int a1);
};

MATCH_FUNC(0x58A780)
S58A780* S58A780::M_58A780(int a1)
{
    int base = *(int*)(g_6645c4 + 0x24);
    strcpy(name_113, (char*)(base + 0x1776));
    M_58A9D0(a1);
    M_58A7F0(0);
    return this;
}
#pragma function(strcpy)

// 0x51EAE0 — dispose a 0x51Exx state object: conditional release of +0x0C,
// a possible 0x4BE6D0 transfer, then per-index 0x51FA10 resets over +0x18 and
// the +0x08 buffer release.
extern void __cdecl sub_4BE6D0(int a1, int a2);
// One 0x20-byte frame row of the shape's +0x10 table (row 0 is the header).
struct TShpRow51E { int f00, f04, f08, f0c, w10, h14, hx18, hy1c; };
// The draw-area object 0x51EFF0 clips against (+0xC0 surface, +0xCC/+0xD0
// clip descriptors).
struct TSurfInfo51E { char pad_00[0x3c]; int f3c; int f40; char pad_44[0x50 - 0x44]; int f50; char pad_54[0x5c - 0x54]; int f5c; };
struct TArea51E { char pad_00[0xc0]; int fc0; char pad_c4[0xcc - 0xc4]; TSurfInfo51E* fcc; TSurfInfo51E* fd0; };
class T4B83D0Obj214 {
public:
    int field_00;                 // +0x00 release mode
    int field_04;                 // +0x04 transfer argument
    void* field_08;               // +0x08 buffer
    void* field_0c;               // +0x0C conditional buffer (SLP data)
    char* field_10;               // +0x10 frame rows (+0x0C + 0x20)
    unsigned char field_14;       // +0x14 loaded
    char pad_15[0x18 - 0x15];
    int field_18;                 // +0x18 count
    void M_51FA10(int a1);
    T4B83D0Obj214* M_51E7F0(char* name, int id);
    void M_51EAE0();
    char Draw_51EFF0(TArea51E* area, int x, int y, int frame, int color);
    char Hit_51EC30(int x, int y, int frame, char flip, char a5, char rel);
};

// 0x51E7F0 — shape constructor: clear the slots, then for a negative id load
// the named file (first through the 0x655AC8 prefix when the +0x68 config
// byte +0x3D is 1 and the file exists, with the extension replaced by
// 0x655AC4) into a malloc'd buffer; otherwise (or if that failed) fetch the
// 'slp ' resource id. A loaded buffer sets +0x10 = data + 0x20, +0x18 = frame
// count from data + 4 and the +0x14 flag.
extern char s_655AC8[];
extern char s_655AC4[];
extern char __cdecl sub_4BEF00(char* path);
extern int __cdecl sub_5FDCD4(char* path, int flags);     // _open
extern int __cdecl sub_5FDFB5(int fd, int off, int whence); // _lseek
extern int __cdecl sub_5FDFA4(int fd);                    // _tell
extern void* __cdecl sub_5F8F80(int size);                // malloc
extern int __cdecl sub_5FDADE(int fd, void* buf, int n);  // _read
extern int __cdecl sub_5FDA2B(int fd);                    // _close
extern int __cdecl sub_4BE490(int type, int id, int* owned, int* size);
#pragma intrinsic(strcpy, strlen)
MATCH_FUNC(0x51E7F0)
T4B83D0Obj214* T4B83D0Obj214::M_51E7F0(char* name, int id)
{
    char path[260];
    field_0c = 0;
    field_10 = 0;
    field_14 = 0;
    field_18 = 0;
    field_08 = 0;
    if (id < 0)
    {
        if (*(char*)(*(int*)(g_6645c4 + 0x68) + 0x3d) == 1)
        {
            strcpy(path, s_655AC8);
            strcpy(path + strlen(path), name);
            strcpy(path + strlen(path) - 3, s_655AC4);
            if (sub_4BEF00(path))
                goto open;
        }
        strcpy(path, name);
        strcpy(path + strlen(path) - 3, s_655AC4);
    open:
        int fd = sub_5FDCD4(path, 0x8000);
        if (fd != -1)
        {
            sub_5FDFB5(fd, 0, 2);
            int len = sub_5FDFA4(fd);
            field_0c = sub_5F8F80(len);
            sub_5FDFB5(fd, 0, 0);
            sub_5FDADE(fd, field_0c, len);
            sub_5FDA2B(fd);
            field_00 = 1;
            field_04 = len;
        }
    }
    if (field_0c == 0 && id >= 0)
        field_0c = (void*)sub_4BE490(0x736c7020, id, &field_00, &field_04);
    if (field_0c)
    {
        field_10 = (char*)field_0c + 0x20;
        field_18 = *(int*)((char*)field_0c + 4);
        field_14 = 1;
    }
    return this;
}
#pragma function(strcpy, strlen)

MATCH_FUNC(0x51EAE0)
void T4B83D0Obj214::M_51EAE0()
{
    if (field_0c)
    {
        if (field_00 == 1)
            sub_5F90B0((int)field_0c);
        if (field_00 == 0)
            sub_4BE6D0((int)field_0c, field_04);
    }
    if (field_08)
    {
        for (int i = 0; i < field_18; i++)
            M_51FA10(i);
        sub_5F90B0((int)field_08);
    }
}

// 0x51EC30 — hit test: is (x, y) on an opaque pixel of frame `frame`? With
// `rel` the point is relative to the hotspot (mirrored when `flip`), else
// only mirrored. 0x51ECE0 returns 3 for a drawn colour pixel.
// One outline entry of an SLP frame (left/right transparent padding).
struct TShpOutline51E { unsigned short l, r; };
int __cdecl ShapeHit_51ECE0(unsigned char* data, TShpRow51E* row, int px, int y, char flip, char a6);
MATCH_FUNC(0x51EC30)
char T4B83D0Obj214::Hit_51EC30(int x, int y, int frame, char flip, char a5, char rel)
{
    int dx, dy;
    if (!field_14 || frame < 0 || frame >= field_18)
        return 0;
    if (rel)
    {
        if (!flip)
            dx = ((TShpRow51E*)(field_10 + frame * 0x20))->hx18 + x;
        else
            dx = ((TShpRow51E*)(field_10 + frame * 0x20))->hx18 - x;
        dy = ((TShpRow51E*)(field_10 + frame * 0x20))->hy1c + y;
    }
    else
    {
        if (flip)
            dx = -x;
        else
            dx = x;
        dy = y;
    }
    return ShapeHit_51ECE0((unsigned char*)field_0c, ((TShpRow51E*)(field_10 + frame * 0x20)), dx, dy, flip, a5) == 3;
}

// 0x51ECE0 — classify pixel (px, y) of an SLP frame: 0 outside / run past,
// 1 outline padding or row end, 2 skip (transparent), 3 colour, 4 shadow;
// the 0x0E/0x1E/0x4E/0x5E/0x6E/0x7E extended commands demote the next run
// to 2 depending on `flip`/`a6`.
MATCH_FUNC(0x51ECE0)
int __cdecl ShapeHit_51ECE0(unsigned char* data, TShpRow51E* row, int px, int y, char a5, char a6)
{
    if (!row || !data)
        return 0;
    int w = row->w10;
    if (px < 0 || y < 0 || px >= w || y >= row->h14)
        return 0;
    TShpOutline51E* ol = (TShpOutline51E*)(data + row->f04);
    int left = ol[y].l;
    if (left < 0)
        return 1;
    if (px < left)
        return 1;
    int right = ol[y].r;
    if (px >= w - right)
        return 1;
    unsigned char* p = data + *(int*)(data + row->f00 + y * 4);
    int res = 3;
    int x = left;
    while (x < w)
    {
        if (px < x)
            return 0;
        unsigned char cmd = *p++;
        unsigned int c = cmd;
        unsigned int n;
        switch (c & 0xf)
        {
        case 0: case 4: case 8: case 12:
            n = c >> 2;
            x += n;
            if (px < x)
                return res & 3;
            p += n;
            break;
        case 2:
            n = ((c & 0xf0) << 4) | *p;
            x += n;
            if (px < x)
                return res & 3;
            p += n + 1;
            break;
        case 1: case 5: case 9: case 13:
            n = c >> 2;
            x += n;
            if (px < x)
                return 2;
            break;
        case 3:
            n = ((c & 0xf0) << 4) | *p++;
            x += n;
            if (px < x)
                return 2;
            break;
        case 6:
            n = c >> 4;
            if (!n)
                n = *p++;
            x += n;
            if (px < x)
                return res & 3;
            p += n;
            break;
        case 7: case 10:
            n = c >> 4;
            if (!n)
                n = *p++;
            x += n;
            if (px < x)
                return res & 3;
            p++;
            break;
        case 11:
            n = c >> 4;
            if (!n)
                n = *p++;
            x += n;
            if (px < x)
                return 4;
            break;
        case 14:
            switch (c)
            {
            case 0x0e:
                if (!a5)
                    break;
                res = 2;
                continue;
            case 0x1e:
                if (a5)
                    break;
                res = 2;
                continue;
            case 0x2e: case 0x3e:
                break;
            case 0x4e: case 0x6e:
                if (!a6)
                    res = 2;
                if (px == x)
                    return res & 3;
                x++;
                break;
            case 0x5e: case 0x7e:
                n = *p++;
                if (!a6)
                    res = 2;
                x += n;
                if (px < x)
                    return res & 3;
                break;
            case 0x8e:
                n = *p;
                x += n * 2 - 1;
                if (px < x)
                    return res & 3;
                p += n + 1;
                break;
            default:
                return 0;
            }
            break;
        case 15:
            return 1;
        default:
            return 0;
        }
        res = 3;
    }
    return 0;
}

// 0x51EFF0 — draw frame `frame` at (x, y) less its hotspot. With the 0x7407AC
// hardware path set, hand everything to the 0x7407B0 renderer (0x5DC6D0);
// otherwise set the optional 0x74079C colour-key/mask modes (0x619780), clip
// to the area (0x619820, height = min of the two +0x50 extents - 1), apply
// the optional colour (0x6199C0), blit (0x619BC0) and undo the mask mode.
class TDrawSys51E {
public:
    void M_5DC6D0(void* data, TShpRow51E* row, int a3, int x, int y, int flags, int color,
                  int a8, int a9, int a10, void* shape, int frame);
};
extern int g_7407AC;
extern int g_7407A4;
extern int g_7407A8;
extern int g_7407A0;
extern int g_74079C;
extern TDrawSys51E* g_7407B0;
extern int __cdecl sub_6198E0();
extern void __cdecl sub_619780(int a1, int a2, int a3, int a4);
extern void __cdecl sub_619820(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern void __cdecl sub_6199C0(int a1);
extern void __cdecl sub_619BC0(void* data, int x, int y, int w, int h, int a6, int a7, int a8);
MATCH_FUNC(0x51EFF0)
char T4B83D0Obj214::Draw_51EFF0(TArea51E* area, int x, int y, int frame, int color)
{
    char restore = 0;
    if (frame < 0 || frame >= field_18 || !field_14)
        return 0;
    TShpRow51E* row = (TShpRow51E*)((char*)field_0c + (frame + 1) * 0x20);
    if (g_7407AC)
    {
        g_7407B0->M_5DC6D0(field_0c, row, g_7407A0, x - row->hx18, y - row->hy1c, g_74079C, color,
                           sub_6198E0(), g_7407A4, g_7407A8, this, frame);
        return 1;
    }
    if ((g_74079C & 4) == 4)
    {
        sub_619780(0xffffff, 0, 0xffff00ff, 0);
        restore = 1;
    }
    if ((g_74079C & 8) == 8)
    {
        int c = (g_74079C >> 4) & 0xff;
        int v = c << 16 | c;
        sub_619780(0xff00ff00, v, 0xff00ff, v << 8);
        restore = 1;
    }
    TSurfInfo51E* s = area->fd0;
    int d = s->f50;
    sub_619820(area->fc0, s->f3c, s->f40, 0, 0, s->f5c, area->fcc->f50 < d ? area->fcc->f50 - 1 : d - 1);
    if (color)
        sub_6199C0(color);
    row = (TShpRow51E*)((char*)field_0c + (frame + 1) * 0x20);
    sub_619BC0(field_0c, x - row->hx18, y - row->hy1c, row->w10, row->h14, row->f00, row->f04, g_74079C & 3);
    if (restore)
        sub_619780(0xff00ff, 0, 0xff00ff00, 0);
    return 1;
}


// 0x522C70 — initialise the +0x00..+0x28 block, run the interior reset, and,
// when a1 is positive, configure the +0x08 stride pair and dispatch a1.
class S522C70 {
public:
    int field_00;                   // +0x00
    int field_04;                   // +0x04
    int field_08;                   // +0x08
    int field_0c;                   // +0x0C
    int field_10;                   // +0x10
    int field_14;                   // +0x14
    int field_18;                   // +0x18
    int field_1c;                   // +0x1C
    int field_20;                   // +0x20
    int field_24;                   // +0x24
    int field_28;                   // +0x28
    void M_5DCC30();
    void M_5DC590(int a1);
    void M_522D20(int a1);
    S522C70* M_522C70(int a1, int a2, int a3);
    S522C70(int a1, int a2, int a3);
    ~S522C70();
};

MATCH_FUNC(0x522C70)
S522C70* S522C70::M_522C70(int a1, int a2, int a3)
{
    field_14 = -1;
    field_18 = -1;
    field_00 = 0;
    field_04 = 0;
    field_0c = 8;
    field_08 = 0;
    field_10 = 0;
    field_1c = 0;
    field_20 = 0;
    field_24 = a2;
    field_28 = a3;
    M_5DCC30();
    if (a1 > 0)
    {
        M_5DC590(8);
        M_522D20(a1);
    }
    return this;
}


// 0x520410 — optional +0x1C replace, then when the +0x124 gate is set compute
// the scaled +0x298 value from the +0x250/+0x254 span and a1, and publish the
// +0x128 slot with the +0x280 buffer through the 0x61C3D4 callback.
class S520410 {
public:
    char pad_00[0x14];
    int field_14;                   // +0x14 callback result
    char pad_18[0x1c - 0x18];
    int field_1c;                   // +0x1C optional replace
    char pad_20[0x124 - 0x20];
    void* field_124;                // +0x124 gate
    int field_128;                  // +0x128 source slot
    char pad_12c[0x250 - 0x12c];
    int field_250;                  // +0x250 span start
    int field_254;                  // +0x254 span end
    char pad_258[0x280 - 0x258];
    int field_280;                  // +0x280 buffer
    char pad_284[0x298 - 0x284];
    int field_298;                  // +0x298 scaled value
    void M_520410(int a1, int a2);
};
extern int (__stdcall *g_61C3D4)(int a1, int* a2, int a3);

MATCH_FUNC(0x520410)
void S520410::M_520410(int a1, int a2)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_520410;
#endif
    if (a2 != 0)
        field_1c = a1;
    if (field_124 == 0)
        return;
    unsigned int scaled = (unsigned int)(field_254 - field_250) * (unsigned int)(a1 + 0x2710) / 0x2710u;
    field_298 = scaled;
    field_14 = g_61C3D4(field_128, (int*)((char*)this + 0x280), 0);
}

// 0x58A9D0 — build four 0x20-byte objects with the matched 0x520720 init and
// store their pointers at this+0/+4/+8/+C, returning 1.
extern void* __cdecl sub_5F8F60(int a1);
class S58AObj {
public:
    char pad_00[0x20];             // same 0x20 object footprint
    S58AObj(int a1, int a2, int a3);
};
S58AObj::S58AObj(int a1, int a2, int a3)
{
    ((C_cluster_520720*)this)->M_520720(a1, a2, a3);
}
MATCH_FUNC(0x58A9D0)
int S58A780::M_58A9D0(int a1)
{
    for (int i = 0; i < 4; i++)
    {
        S58AObj* p = new S58AObj(a1, 0x659e78, -1);
        *(int*)((char*)this + i * 4) = (int)p;
    }
    return 1;
}

// 0x539A60 — constructor of the 0x627D48 sim object: run the base 0x472AA0
// initializer with the two arguments, install the derived vtable, hand
// g_6645C4+0x41C to the 0x539B00 helper, then clear through 0x472B20(0,0).
class C_cluster_472AA0 {
public:
    C_cluster_472AA0* Init_472AA0(int a1, int a2);
    char Hook_472B20(int a1, int a2);
};
class S472AA0Base {
public:
    char pad_00[0x1c];
    S472AA0Base(int a1, int a2);
    ~S472AA0Base();
};
S472AA0Base::~S472AA0Base()
{
}
S472AA0Base::S472AA0Base(int a1, int a2)
{
    ((C_cluster_472AA0*)this)->Init_472AA0(a1, a2);
}
class C_539A60 : public S472AA0Base {
public:
    C_539A60(int a1, int a2);
    void M_539B00(int a1);
};
MATCH_FUNC(0x539A60)
C_539A60::C_539A60(int a1, int a2) : S472AA0Base(a1, a2)
{
    *(int*)((char*)this) = 0x627d48;
    int v = *(int*)(g_6645c4 + 0x41c);
    M_539B00(v);
    ((C_cluster_472AA0*)this)->Hook_472B20(0, 0);
}

// 0x5B1CD0 — reset the +0x10A4 object: release the current one through its
// vtable slot 0 (argument 1), then replace it with a freshly `new`ed 0x1C-byte
// C_539A60(0,0) (the matched 0x627D48 constructor); the `new` EH frame is
// reproduced because C_539A60 has a non-trivial base destructor.
class T5B1CD0Field {
public:
    virtual void Vt_00(int a1);
};
class S_5B1CD0 {
public:
    char pad_00[0x10a4];
    void* field_10a4;             // +0x10A4 replaceable 0x539A60 object
    void M_5B1CD0();
};
MATCH_FUNC(0x5B1CD0)
void S_5B1CD0::M_5B1CD0()
{
    if (field_10a4 != 0)
        ((T5B1CD0Field*)field_10a4)->Vt_00(1);
    field_10a4 = new C_539A60(0, 0);
}

// 0x522EB0 — constructor of the 0x68 clip-span object: base initializer
// (0x522C70) gets (ceil(w/32)*h, h*16, 0x10), then the +0x50/+0x54 limits
// are clamped to at least 16, SetRect_522FF0(0,0,w-1,h-1) runs, and five
// h-entry integer arrays (+0x3C..+0x4C) are allocated through 0x5F8FF0.
S522C70::S522C70(int a1, int a2, int a3)
{
    field_14 = -1;
    field_18 = -1;
    field_00 = 0;
    field_04 = 0;
    field_0c = 8;
    field_08 = 0;
    field_10 = 0;
    field_1c = 0;
    field_20 = 0;
    field_24 = a2;
    field_28 = a3;
    M_5DCC30();
    if (a1 > 0)
    {
        M_5DC590(8);
        M_522D20(a1);
    }
}

class C_cluster_522EB0 : public S522C70 {
public:
    char pad_2c[0x3c - 0x2c];
    void* field_3c;               // +0x3C
    void* field_40;               // +0x40
    void* field_44;               // +0x44
    void* field_48;               // +0x48
    void* field_4c;               // +0x4C
    int field_50;                 // +0x50 height limit
    int field_54;                 // +0x54 width limit
    C_cluster_522EB0(int w, int h);
    ~C_cluster_522EB0();
};

MATCH_FUNC(0x522EB0)
C_cluster_522EB0::C_cluster_522EB0(int w, int h)
    : S522C70((w + 0x1f) / 32 * h, h << 4, 0x10)
{
    field_50 = h;
    if (h < 0x10)
        field_50 = 0x10;
    field_54 = w;
    if (w < 0x10)
        field_54 = 0x10;
    ((TClipSpan*)this)->SetRect_522FF0(0, 0, field_54 - 1, field_50 - 1);
    field_3c = (void*)sub_5F8FF0(field_50, 4);
    field_40 = (void*)sub_5F8FF0(field_50, 4);
    field_44 = (void*)sub_5F8FF0(field_50, 4);
    field_48 = (void*)sub_5F8FF0(field_50, 4);
    field_4c = (void*)sub_5F8FF0(field_50, 4);
}

// 0x5CC990 — C_vt62C9CC slot +0xDC (world update): score-timer victory for
// game type 2, then per-team relic/wonder countdowns (+0x204 / +0x208), then
// the base world update 0x5E68E0.
struct Fg5CCScore {
    int Get_4A2060();
};

struct Fg5CCPlayer {
    char pad_00[0x84];
    Fg5CCScore* field_84;         // +0x84
    char pad_88[0x9c - 0x88];
    int field_9c;                 // +0x9C player id
    char pad_a0[0xa2 - 0xa0];
    char field_a2;                // +0xA2
    char pad_a3[0xa8 - 0xa3];
    float* field_a8;              // +0xA8 attribute table
    char pad_ac[0x154 - 0xac];
    char field_154;               // +0x154 alive
    char pad_155[0x166c - 0x155];
    float field_166c;             // +0x166C
    float field_1670;             // +0x1670
    void M_4ACBC0();
    char M_4AD440(int index);
};

class Fg5CCApp {
public:
    virtual void Vt_00(); virtual void Vt_01(); virtual void Vt_02(); virtual void Vt_03();
    virtual void Vt_04(); virtual void Vt_05(); virtual void Vt_06(); virtual void Vt_07();
    virtual void Vt_08(); virtual void Vt_09(); virtual void Vt_0a(); virtual void Vt_0b();
    virtual void Vt_0c(); virtual void Vt_0d(); virtual void Vt_0e(); virtual void Vt_0f();
    virtual void Notify_40(int msg, int player, int a, int b, int c);
    int Get_5BAD70();
};
extern Fg5CCApp* g_fg_6645c4;

struct Fg5CCWorldBase {
    char M_5E68E0();
};

struct Fg5CCWorld : Fg5CCWorldBase {
    char pad_00[0x29];
    char field_29;                // +0x29
    char field_2a;                // +0x2A
    char pad_2b[0x48 - 0x2b];
    short field_48;               // +0x48 player count
    char pad_4a[0x4c - 0x4a];
    Fg5CCPlayer** field_4c;       // +0x4C players
    char pad_50[0xa8 - 0x50];
    float field_a8;               // +0xA8 tick length
    char pad_ac[0x200 - 0xac];
    int field_200;                // +0x200
    int field_204;                // +0x204
    int field_208;                // +0x208
    char field_20c;               // +0x20C
    char pad_20d[0x210 - 0x20d];
    float field_210;              // +0x210
    char pad_214[0x288 - 0x214];
    char field_288;
    char field_289;
    char field_28a;
    char pad_28b[0x294 - 0x28b];
    char field_294;
    char field_295;
    char Update_5CC990();
};

MATCH_FUNC(0x5CC990)
char Fg5CCWorld::Update_5CC990()
{
    int i;
    int j;
    int k;
    int count;
    int teamCount;
    float v;
    int sum;
    int teamOf[9];
    int counts[9];
    Fg5CCPlayer* teams[9][9];

    if (!field_29) {
        if (field_200 == 2 && field_20c) {
            if (field_210 < 1000.0f && !field_295) {
                g_fg_6645c4->Notify_40(0x8f, -1, 1000, 0, 0);
                field_295 = 1;
            }
            if (field_210 < 500.0f && !field_294) {
                g_fg_6645c4->Notify_40(0x90, -1, 500, 0, 0);
                field_294 = 1;
            }
            if (!(field_210 < 1.0f)) {
                field_210 -= field_a8 + field_a8;
                if (field_210 < 1.0f) {
                    for (i = 0; i < 9; i++)
                        teamOf[i] = -1;
                    for (i = 1; i < field_48; i++) {
                        teamOf[i] = field_4c[i]->field_84->Get_4A2060();
                        count = 1;
                        if (field_4c[i]->field_154) {
                            for (j = 1; j < field_48; j++) {
                                if (j != i && !field_4c[i]->M_4AD440(j) && !field_4c[j]->M_4AD440(i)
                                    && field_4c[j]->field_154) {
                                    teamOf[i] += field_4c[j]->field_84->Get_4A2060();
                                    count++;
                                }
                            }
                        }
                        teamOf[i] /= count;
                    }
                    Fg5CCPlayer* best = 0;
                    int bestScore = -1;
                    for (i = 1; i < field_48; i++) {
                        if (teamOf[i] > bestScore) {
                            best = field_4c[i];
                            bestScore = teamOf[i];
                        }
                    }
                    if (best) {
                        best->M_4ACBC0();
                        field_2a = 0x67;
                    }
                }
            }
        }

        if (field_204 > 0 || field_208 > 0) {
            int n = field_48;
            for (k = 0; k < n; k++) {
                teamOf[k] = -1;
                counts[k] = 0;
            }
            teamCount = 0;
            for (i = 1; i < n; i++) {
                if (teamOf[i] == -1) {
                    teamOf[i] = teamCount;
                    teams[teamCount][counts[teamCount]++] = field_4c[i];
                    if (field_4c[i]->field_154) {
                        for (j = 1; j < field_48; j++) {
                            if (teamOf[j] == -1 && field_4c[j]->field_154 && !field_4c[i]->M_4AD440(j)
                                && !field_4c[j]->M_4AD440(i)) {
                                teamOf[j] = teamCount;
                                teams[teamCount][counts[teamCount]++] = field_4c[j];
                            }
                        }
                    }
                    teamCount++;
                }
                n = field_48;
            }

            if (field_204 > 0 && teamCount > 0) {
                for (i = 0; i < teamCount; i++) {
                    sum = 0;
                    count = counts[i];
                    for (k = 0; k < count; k++) {
                        if (!teams[i][k]->field_a2)
                            sum += (int)teams[i][k]->field_a8[7];
                    }
                    if (sum == field_204) {
                        Fg5CCPlayer* lead = teams[i][0];
                        v = lead->field_1670;
                        if (v == -1.0f) {
                            for (k = 0; k < count; k++)
                                teams[i][k]->field_a8[0xdc / 4] = 1.0f;
                            if (field_200 == 0) {
                                field_288 = 0;
                                field_289 = 0;
                                field_28a = 1;
                                float t;
                                switch (g_fg_6645c4->Get_5BAD70()) {
                                case 0:
                                case 1:
                                case 2:
                                    t = 2000.0f;
                                    break;
                                case 4:
                                    t = 3500.0f;
                                    break;
                                case 5:
                                    t = 4000.0f;
                                    break;
                                default:
                                    t = 3000.0f;
                                    break;
                                }
                                for (k = 0; k < count; k++)
                                    teams[i][k]->field_1670 = t;
                                g_fg_6645c4->Notify_40(0x72, lead->field_9c, (int)t, 0, 0);
                            }
                        } else if (!(v < 1.0f) && field_200 == 0) {
                            field_28a = 1;
                            v -= field_a8 + field_a8;
                            for (k = 0; k < count; k++)
                                teams[i][k]->field_1670 = v;
                            if (v < 1000.0f && !field_289) {
                                g_fg_6645c4->Notify_40(0x8d, lead->field_9c, 1000, 0, 0);
                                field_289 = 1;
                            }
                            if (v < 500.0f && !field_288) {
                                g_fg_6645c4->Notify_40(0x8e, lead->field_9c, 500, 0, 0);
                                field_288 = 1;
                            }
                            if (v < 1.0f) {
                                lead->M_4ACBC0();
                                field_2a = 0x65;
                            }
                        }
                    } else {
                        Fg5CCPlayer* lead = teams[i][0];
                        if (lead->field_1670 != -1.0f) {
                            for (k = 0; k < count; k++)
                                teams[i][k]->field_a8[0xdc / 4] = 0.0f;
                            if (field_200 == 0) {
                                for (k = 0; k < count; k++)
                                    teams[i][k]->field_1670 = -1.0f;
                                field_28a = 0;
                                g_fg_6645c4->Notify_40(0x73, lead->field_9c, 0, 0, 0);
                            }
                        }
                    }
                }
            }

            if (field_208 > 0 && teamCount > 0) {
                for (i = 0; i < teamCount; i++) {
                    sum = 0;
                    count = counts[i];
                    for (k = 0; k < count; k++)
                        sum += (int)teams[i][k]->field_a8[0x38 / 4];
                    if (sum == field_208) {
                        Fg5CCPlayer* lead = teams[i][0];
                        v = lead->field_166c;
                        if (v == -1.0f) {
                            for (k = 0; k < count; k++)
                                teams[i][k]->field_a8[0xd8 / 4] = 1.0f;
                            if (field_200 == 0) {
                                for (k = 0; k < count; k++)
                                    teams[i][k]->field_166c = 2000.0f;
                                g_fg_6645c4->Notify_40(0x74, lead->field_9c, 0, 0, 0);
                            }
                        } else if (!(v < 1.0f) && field_200 == 0) {
                            v -= field_a8 + field_a8;
                            for (k = 0; k < count; k++)
                                teams[i][k]->field_166c = v;
                            if (v < 1.0f) {
                                lead->M_4ACBC0();
                                field_2a = 0x66;
                            }
                        }
                    } else {
                        Fg5CCPlayer* lead = teams[i][0];
                        if (lead->field_166c != -1.0f) {
                            for (k = 0; k < count; k++)
                                teams[i][k]->field_a8[0xd8 / 4] = 0.0f;
                            if (field_200 == 0) {
                                for (k = 0; k < count; k++)
                                    teams[i][k]->field_166c = -1.0f;
                                g_fg_6645c4->Notify_40(0x75, lead->field_9c, 0, 0, 0);
                            }
                        }
                    }
                }
            }
        }
    }
    return M_5E68E0();
}
