// free_sim — sim-region free functions migrated from Source/simple.
// Sections keep per-file order; preambles are carried only when the file's
// first marker lives in another module.
#include "Function.hpp"
#include "globals.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "ui/C_vt621F6C.hpp"    // panel base Hook_4A1CD0
#include "C_cluster_520720.hpp"
#include <math.h>

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
extern int g_7715f0;
extern int g_7715f4;
extern int g_7715f8;
void Init_5CFAF0();

// 0x5CF9B0 — order the rect corners, reject it when it misses the bounds,
// else clamp it to them (int corners).
MATCH_FUNC(0x5CF9B0)
bool ClipRect_5CF9B0(int* x0, int* y0, int* x1, int* y1, int minx, int miny, int maxx, int maxy)
{
    if (*x0 > *x1) {
        int t = *x0;
        *x0 = *x1;
        *x1 = t;
    }
    if (*y0 > *y1) {
        int t = *y0;
        *y0 = *y1;
        *y1 = t;
    }
    if (*x0 > maxx || *y0 > maxy || *x1 < minx || *y1 < miny)
        return false;
    if (*x0 < minx)
        *x0 = minx;
    if (*x1 > maxx)
        *x1 = maxx;
    if (*y0 < miny)
        *y0 = miny;
    if (*y1 > maxy)
        *y1 = maxy;
    return true;
}

// 0x5CFA40 — the same for short corners.
MATCH_FUNC(0x5CFA40)
bool ClipRect_5CFA40(short* x0, short* y0, short* x1, short* y1, int minx, int miny, int maxx, int maxy)
{
    if (*x0 > *x1) {
        short t = *x0;
        *x0 = *x1;
        *x1 = t;
    }
    if (*y0 > *y1) {
        short t = *y0;
        *y0 = *y1;
        *y1 = t;
    }
    if (*x0 > maxx || *y0 > maxy || *x1 < minx || *y1 < miny)
        return false;
    if (*x0 < minx)
        *x0 = (short)minx;
    if (*x1 > maxx)
        *x1 = (short)maxx;
    if (*y0 < miny)
        *y0 = (short)miny;
    if (*y1 > maxy)
        *y1 = (short)maxy;
    return true;
}

// 0x5CFAE0 — tail-call forwarder to the three-global init.
MATCH_FUNC(0x5CFAE0)
void sub_5CFAE0()
{
    Init_5CFAF0();
}

MATCH_FUNC(0x5CFAF0)
void Init_5CFAF0()
{
    *(volatile float*)&g_7715f0 = 0.0f;
    *(volatile float*)&g_7715f4 = 0.0f;
    *(volatile float*)&g_7715f8 = 0.0f;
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





MATCH_FUNC(0x569C70)
void M_569C70()
{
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

// Batch 21: verified leaf helpers written manually as class methods.
// Direct translations of Source/autopilot/auto_*.c with declared fields at the
// same byte offsets. A catalog size that disagrees with the decompiled body is
// called out in the comment for that function.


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

// 0x5A5B10/0x5A5B50 — player (ui/C_vt622368) start-view x/y: the position of
// the first town centre (type 0x6D) in the +0x78 object list, else the stored
// +0x170/+0x172 words.
#include "ui/C_vt622368.hpp"

MATCH_FUNC(0x5A5B10)
int C_vt622368::ViewX_5A5B10()
{
    S622368Unit* u = list_78->Find_49A920(0x6d, -1.0f, -1.0f, 1, 2, 0);
    if (u)
        return (int)u->x_38;
    return view_170;
}

MATCH_FUNC(0x5A5B50)
int C_vt622368::ViewY_5A5B50()
{
    S622368Unit* u = list_78->Find_49A920(0x6d, -1.0f, -1.0f, 1, 2, 0);
    if (u)
        return (int)u->y_3c;
    return view_172;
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

class S5A4A60 {
public:
    int M_5A4A60(int a, int b, int c, int d, int e);
};
MATCH_FUNC(0x5A4A60)
int S5A4A60::M_5A4A60(int a, int b, int c, int d, int e)
{
    return 1;
}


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

#include "sim/C_cluster_520CE0.hpp"

#include "sim/S54SetBulk.hpp"

MATCH_FUNC(0x548110)
void S54SetBulk::SetInt_548110(int v)
{
    *(int*)((char*)this + 0x40) = v;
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
#include "sim/S5AGetBulk.hpp"

MATCH_FUNC(0x5A7940)
unsigned char S5AGetBulk::Get_5A7940()
{
    return *(unsigned char*)((char*)this + 0x864);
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

// 0x62C1E0 accessors (the TRIBE game object).
#include "sim/C_vt62C1E0.hpp"

MATCH_FUNC(0x5B42E0)
char* C_vt62C1E0::Get_5B42E0()
{
    return (char*)this + 0x17b0;
}

MATCH_FUNC(0x5B4560)
unsigned char C_vt62C1E0::Get_5B4560()
{
    return *(unsigned char*)((char*)this + 0x145c);
}

MATCH_FUNC(0x5B4580)
unsigned char C_vt62C1E0::Get_5B4580()
{
    return *(unsigned char*)((char*)this + 0x145d);
}

MATCH_FUNC(0x5BAF10)
int C_vt62C1E0::Get_5BAF10()
{
    return *(int*)((char*)this + 0x11dc);
}

MATCH_FUNC(0x5BAF30)
int C_vt62C1E0::Get_5BAF30()
{
    return *(int*)((char*)this + 0x11e0);
}

MATCH_FUNC(0x5BAF50)
int C_vt62C1E0::Get_5BAF50()
{
    return *(int*)((char*)this + 0x11e4);
}

MATCH_FUNC(0x5BAF60)
int C_vt62C1E0::Get_5BAF60()
{
    return *(int*)((char*)this + 0x11e8);
}

MATCH_FUNC(0x5BB110)
int C_vt62C1E0::Get_5BB110()
{
    return *(int*)((char*)this + 0x1234);
}

MATCH_FUNC(0x5BB120)
int C_vt62C1E0::Get_5BB120()
{
    return *(int*)((char*)this + 0x1238);
}

MATCH_FUNC(0x5BB140)
unsigned char C_vt62C1E0::Get_5BB140()
{
    return *(unsigned char*)((char*)this + 0x123d);
}

MATCH_FUNC(0x5BB150)
unsigned char C_vt62C1E0::Get_5BB150()
{
    return *(unsigned char*)((char*)this + 0x123e);
}

MATCH_FUNC(0x5BB160)
unsigned char C_vt62C1E0::Get_5BB160()
{
    return *(unsigned char*)((char*)this + 0x123f);
}

MATCH_FUNC(0x5BC9B0)
int C_vt62C1E0::Get_5BC9B0()
{
    return *(int*)((char*)this + 0x10a4);
}

MATCH_FUNC(0x5BCA00)
unsigned char C_vt62C1E0::Get_5BCA00()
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

class S5508F0 {
public:
    char pad_00[0x5c4];
    int Get_5508F0(int index);
};
MATCH_FUNC(0x5508F0)
int S5508F0::Get_5508F0(int index)
{
    return *(int*)((char*)this + 0x5c4 + index * 4);
}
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
#include "ui/S5C07A0.hpp"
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

// 0x5BFCC0 ctor / 0x5BFF90 tick of a small owner-driven ticker: +0x00 owner
// (+0xA8 rate), +0x10/+0x18 item array/count, +0x20 fractional accumulator.
// The ctor runs 0x5C0000 (name tables at +0x08/+0x0C) and sets the 1.6 double
// at 0x65DCF8. Owner class unknown (callers 0x5CC601/0x5CE62F).
class T5BFCC0Owner { public: char pad_00[0xa8]; float rate_a8; };
class S5BFCC0;
class T5BF470 {
public:
    void M_5BF470(int n);
    T5BF470* Init_5BEF30(S5BFCC0* owner);   // 0x5BEF30
    void M_5BF270();                         // 0x5BF270 teardown
    char Get_5BFBC0();                       // 0x5BFBC0 +0x05 active
    void M_5BFBD0(char** text, int* id);     // 0x5BFBD0 +0x0C / +0x10
    int Get_5BFBF0();                        // 0x5BFBF0 +0x00 kind
    void M_5BFC10(int removed);              // 0x5BFC10 index fix-up
    int Get_47D9F0();                        // 0x47D9F0 +0x08 time
};
extern double g_65dcf8;
class S5BFCC0 {
public:
    T5BFCC0Owner* owner_00;  // +0x00
    unsigned char flag_04;   // +0x04
    unsigned char** names_08; // +0x08 20 x 16-byte flag rows (0x5C0000)
    unsigned char** names_0c; // +0x0C 24 x 23-byte flag rows
    T5BF470** items_10;      // +0x10
    int* order_14;           // +0x14 display order (indices into items_10)
    int count_18;            // +0x18
    int cap_1c;              // +0x1C
    float accum_20;          // +0x20
    int cur_24;              // +0x24 0x5C0850 iteration: current time
    int pos_28;              // +0x28 next index
    int next_2c;             // +0x2C next larger time (999999 = none)
    S5BFCC0* Init_5BFCC0(T5BFCC0Owner* owner);
    void Init_5C0000();
    void Tick_5BFF90();
    T5BF470* Add_5C05B0();
    T5BF470* Get_5C06B0(int index);
    void Remove_5C06D0(int index);
    int Move_5C07B0(int from, int to);
    char* Next_5C0850(char* is2);
};
MATCH_FUNC(0x5BFCC0)
S5BFCC0* S5BFCC0::Init_5BFCC0(T5BFCC0Owner* owner)
{
    items_10 = 0;
    owner_00 = owner;
    order_14 = 0;
    count_18 = 0;
    cap_1c = 0;
    names_08 = 0;
    names_0c = 0;
    accum_20 = 0;
    flag_04 = 0;
    Init_5C0000();
    g_65dcf8 = 1.6;
    return this;
}

MATCH_FUNC(0x5BFF90)
void S5BFCC0::Tick_5BFF90()
{
    float t = owner_00->rate_a8 + accum_20;
    accum_20 = t;
    if (t > 1.0f) {
        int n = (int)t;
        accum_20 = t - n;
        for (int i = 0; i < count_18; i++)
            items_10[i]->M_5BF470(n);
    }
}
// 0x5C0000 — allocate the two flag tables (+0x08: 20 rows of 16 bytes,
// +0x0C: 24 rows of 23 bytes), clear them and set the fixed entries
// (1, or 2 for the second kind of relation).
MATCH_FUNC(0x5C0000)
void S5BFCC0::Init_5C0000()
{
    names_08 = (unsigned char**)operator new(0x50);
    names_0c = (unsigned char**)operator new(0x60);
    int i;
    int j;
    for (i = 0; i < 20; i++) {
        names_08[i] = (unsigned char*)operator new(0x10);
        for (j = 0; j < 16; j++)
            names_08[i][j] = 0;
    }
    for (i = 0; i < 24; i++) {
        names_0c[i] = (unsigned char*)operator new(0x17);
        for (j = 0; j < 23; j++)
            names_0c[i][j] = 0;
    }
    names_08[1][2] = 1;
    names_08[1][9] = 1;
    names_08[1][10] = 1;
    names_08[1][11] = 1;
    names_08[1][12] = 1;
    names_08[2][2] = 1;
    names_08[2][3] = 1;
    names_08[3][4] = 2;
    names_08[3][13] = 2;
    names_08[3][14] = 2;
    names_08[3][0] = 1;
    names_08[3][5] = 1;
    names_08[4][4] = 2;
    names_08[4][13] = 2;
    names_08[4][14] = 2;
    names_08[4][0] = 1;
    names_08[4][5] = 1;
    names_08[5][5] = 1;
    names_08[5][4] = 2;
    names_08[5][13] = 2;
    names_08[5][14] = 2;
    names_08[5][0] = 1;
    names_08[5][9] = 1;
    names_08[5][10] = 1;
    names_08[5][11] = 1;
    names_08[5][12] = 1;
    names_08[6][2] = 1;
    names_08[7][2] = 1;
    names_08[7][5] = 1;
    names_08[8][1] = 1;
    names_08[8][0] = 1;
    names_08[8][5] = 1;
    names_08[9][6] = 1;
    names_08[9][5] = 1;
    names_08[10][7] = 1;
    names_08[11][2] = 1;
    names_08[12][15] = 1;
    names_08[13][5] = 1;
    names_08[14][2] = 1;
    names_08[14][3] = 2;
    names_08[14][4] = 2;
    names_08[14][13] = 2;
    names_08[14][14] = 2;
    names_08[15][2] = 1;
    names_08[16][2] = 1;
    names_08[17][6] = 1;
    names_08[17][5] = 1;
    names_08[18][2] = 1;
    names_08[18][0] = 1;
    names_08[19][0] = 1;
    names_0c[1][7] = 1;
    names_0c[1][8] = 1;
    names_0c[1][3] = 1;
    names_0c[2][7] = 1;
    names_0c[2][9] = 1;
    names_0c[3][7] = 1;
    names_0c[3][10] = 2;
    names_0c[3][11] = 2;
    names_0c[20][10] = 2;
    names_0c[20][11] = 2;
    names_0c[20][12] = 1;
    names_0c[20][22] = 2;
    names_0c[21][22] = 2;
    names_0c[4][7] = 1;
    names_0c[4][11] = 1;
    names_0c[5][7] = 1;
    names_0c[5][8] = 1;
    names_0c[5][2] = 1;
    names_0c[5][1] = 1;
    names_0c[6][4] = 1;
    names_0c[7][4] = 1;
    names_0c[8][13] = 1;
    names_0c[9][13] = 1;
    names_0c[10][7] = 1;
    names_0c[10][0] = 1;
    names_0c[11][7] = 1;
    names_0c[11][6] = 1;
    names_0c[11][14] = 1;
    names_0c[11][15] = 1;
    names_0c[12][4] = 2;
    names_0c[12][7] = 2;
    names_0c[12][16] = 2;
    names_0c[12][17] = 2;
    names_0c[12][18] = 2;
    names_0c[12][19] = 2;
    names_0c[12][6] = 2;
    names_0c[12][20] = 2;
    names_0c[12][21] = 2;
    names_0c[12][5] = 2;
    names_0c[12][14] = 2;
    names_0c[12][15] = 2;
    names_0c[13][7] = 1;
    names_0c[14][4] = 2;
    names_0c[14][7] = 2;
    names_0c[14][16] = 2;
    names_0c[14][17] = 2;
    names_0c[14][18] = 2;
    names_0c[14][19] = 2;
    names_0c[14][6] = 2;
    names_0c[14][20] = 2;
    names_0c[14][21] = 2;
    names_0c[15][4] = 2;
    names_0c[15][7] = 2;
    names_0c[15][16] = 2;
    names_0c[15][17] = 2;
    names_0c[15][18] = 2;
    names_0c[15][19] = 2;
    names_0c[15][6] = 2;
    names_0c[15][20] = 2;
    names_0c[15][21] = 2;
    names_0c[16][14] = 1;
    names_0c[16][15] = 1;
    names_0c[16][7] = 1;
    names_0c[17][4] = 2;
    names_0c[17][14] = 1;
    names_0c[17][15] = 1;
    names_0c[17][7] = 2;
    names_0c[17][16] = 2;
    names_0c[17][17] = 2;
    names_0c[17][18] = 2;
    names_0c[17][19] = 2;
    names_0c[17][6] = 2;
    names_0c[17][20] = 2;
    names_0c[17][21] = 2;
    names_0c[18][4] = 2;
    names_0c[18][8] = 1;
    names_0c[18][7] = 2;
    names_0c[18][16] = 2;
    names_0c[18][17] = 2;
    names_0c[18][18] = 2;
    names_0c[18][19] = 2;
    names_0c[18][6] = 2;
    names_0c[18][20] = 2;
    names_0c[18][21] = 2;
    names_0c[19][4] = 2;
    names_0c[19][14] = 2;
    names_0c[19][15] = 2;
    names_0c[22][4] = 2;
    names_0c[22][7] = 2;
    names_0c[22][16] = 2;
    names_0c[22][17] = 2;
    names_0c[22][18] = 2;
    names_0c[22][19] = 2;
    names_0c[22][6] = 2;
    names_0c[22][20] = 2;
    names_0c[22][21] = 2;
}
// 0x5C05B0 — append a new 0x40-byte item (0x5BEF30), growing both arrays by 10.
MATCH_FUNC(0x5C05B0)
T5BF470* S5BFCC0::Add_5C05B0()
{
    T5BF470* p = (T5BF470*)operator new(0x40);
    T5BF470* item = p ? p->Init_5BEF30(this) : 0;
    if (item) {
        while (count_18 >= cap_1c) {
            T5BF470** ni = (T5BF470**)operator new((cap_1c + 10) * 4);
            int* no = (int*)operator new((cap_1c + 10) * 4);
            if (cap_1c > 0) {
                memcpy(ni, items_10, cap_1c * sizeof(T5BF470*));
                memcpy(no, order_14, cap_1c * 4);
                operator delete(items_10);
                operator delete(order_14);
            }
            order_14 = no;
            items_10 = ni;
            cap_1c += 10;
        }
        items_10[count_18] = item;
        order_14[count_18] = count_18;
        count_18++;
    }
    return item;
}
// 0x5C06D0 — delete item index, compact items/order and renumber.
MATCH_FUNC(0x5C06D0)
void S5BFCC0::Remove_5C06D0(int index)
{
    if (index >= count_18 || index < 0)
        return;
    T5BF470* it = items_10[index];
    if (it) {
        it->M_5BF270();
        operator delete(it);
    }
    int i;
    for (i = index; i < count_18; i++)
        items_10[i] = items_10[i + 1];
    int pos = count_18;
    for (i = 0; i < count_18; i++) {
        if (order_14[i] == index) {
            pos = i;
            break;
        }
    }
    for (i = pos; i < count_18; i++)
        order_14[i] = order_14[i + 1];
    count_18--;
    for (i = 0; i < count_18; i++) {
        if (order_14[i] >= index)
            order_14[i]--;
    }
    for (i = 0; i < count_18; i++)
        items_10[i]->M_5BFC10(index);
}
// 0x5C07B0 — move an order entry from one slot to another.
MATCH_FUNC(0x5C07B0)
int S5BFCC0::Move_5C07B0(int from, int to)
{
    if (from < 0 || from >= count_18 || to < 0 || to >= count_18)
        return 0;
    int i;
    if (to < from) {
        int v = order_14[from];
        for (i = from; i > to; i--)
            order_14[i] = order_14[i - 1];
        order_14[to] = v;
        return 1;
    }
    if (to > from) {
        int v = order_14[from];
        for (i = from; i < to; i++)
            order_14[i] = order_14[i + 1];
        order_14[to] = v;
        return 1;
    }
    return 0;
}
// 0x5C0850 — next active kind-1/2 item in time order: returns its string
// (0x6645C4 slot +0x20 by id, else the inline text), *is2 = kind 2.
MATCH_FUNC(0x5C0850)
char* S5BFCC0::Next_5C0850(char* is2)
{
    for (;;) {
        for (; pos_28 < count_18; pos_28++) {
            T5BF470* it = Get_5C06B0(pos_28);
            if (it->Get_5BFBC0()) {
                if (it->Get_5BFBF0() == 1 || it->Get_5BFBF0() == 2) {
                    if (it->Get_47D9F0() == cur_24) {
                        *is2 = it->Get_5BFBF0() == 2;
                        char* text;
                        int id;
                        it->M_5BFBD0(&text, &id);
                        char* s = g_6645c4->slot08_41C900(id);
                        pos_28++;
                        if (s && *s)
                            return s;
                        return text;
                    }
                    if (it->Get_47D9F0() > cur_24 && it->Get_47D9F0() < next_2c)
                        next_2c = it->Get_47D9F0();
                }
            }
        }
        if (next_2c == 999999)
            return 0;
        cur_24 = next_2c;
        next_2c = 999999;
        pos_28 = 0;
    }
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

MATCH_FUNC(0x5BC460)
void C_vt62C1E0::Clear_5BC460()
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

void sub_58A9A0();
void sub_5BD510();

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

// 0x523A40 / 0x523AD0 unit-info panel view (vtable 0x626E04, 0x970 bytes).
class S523A40 {
public:
    S523A40* Base_5A7420(int a1, int a2, int a3, int a4, int a5, int a6,
                         int a7, int a8, int a9);
    S523A40* Ctor_523A40(int a1, int a2, int a3, int a4, int a5, int a6,
                         int a7, int a8);
    void* vtbl_00;
    char pad_04[0x850 - 4];
    int player_850;                 // +0x850
    char pad_854[0x968 - 0x854];
    int unit_968;                   // +0x968
    int field_96c;                  // +0x96C player +0xA1 byte
    void Set_523AD0(int unit, int player);
};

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

// 0x523AD0 — set the shown unit and its player (+0x96C = player +0xA1 byte).
MATCH_FUNC(0x523AD0)
void S523A40::Set_523AD0(int unit, int player)
{
    unit_968 = unit;
    player_850 = player;
    if (!player)
        field_96c = 0;
    else
        field_96c = *(unsigned char*)(player + 0xa1);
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

// 0x5B4520 — call the global object method with argument 1.
#include "ui/C_cluster_49F630.hpp"   // the panel system g_66EA48
MATCH_FUNC(0x5B4520)
void __cdecl sub_5B4520()
{
    g_66EA48.M_49F7C0(1);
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

// 0x523A40 — unit-info panel ctor (vtable 0x626E04, 0x970 bytes): the
// 0x5A7420 base with a 0 inserted as its 6th argument, then clear the
// +0x968 unit and +0x96C byte copy.
MATCH_FUNC(0x523A40)
S523A40* S523A40::Ctor_523A40(int a1, int a2, int a3, int a4, int a5, int a6,
                              int a7, int a8)
{
    Base_5A7420(a1, a2, a3, a4, a5, 0, a6, a7, a8);
    *(void**)this = (void*)0x626E04;
    unit_968 = 0;
    field_96c = 0;
    return this;
}

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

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
        sub_5F90B0(this);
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
        sub_5F90B0(this);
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
        sub_5F90B0(this);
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
        sub_5F90B0(this);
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
        sub_5F90B0(this);
    return this;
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
        sub_5F90B0(this);
    return this;
}

// 0x5C30C0 — construct via helper then install vtable 0x62C5A4.
extern char g_vt_62C5A4;
class Tc5D0370 {
public:
    void Other_5D0370(int a1);
};
// 0x5C3090 — 4-arg ctor: base 0x5CFFB0 then vtable 0x62C5A4.
class Tc5CFFB0 {
public:
    void Other_5CFFB0(int a1, int a2, int a3, int a4);
};
class Sc5C3090 {
public:
    Sc5C3090* Init_5C3090(int a1, int a2, int a3, int a4);
};
MATCH_FUNC(0x5C3090)
Sc5C3090* Sc5C3090::Init_5C3090(int a1, int a2, int a3, int a4)
{
    ((Tc5CFFB0*)this)->Other_5CFFB0(a1, a2, a3, a4);
    *(void**)this = &g_vt_62C5A4;
    return this;
}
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

#include "app/Tc4095A0.hpp"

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
#pragma optimize("s", off)
extern void __stdcall sub_409600(int a1, int a2);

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

// 0x58A780 — copy the 0x6645C4-derived name at +0x1776 into +0x113, then run
// the two +0x58Axxx helpers and return this.
#pragma intrinsic(strcpy)
class S58A780 {
public:
    void* snd_00[4];              // +0x00 four sound objects (0x58A9D0)
    char pad_10[0x113 - 0x10];
    char name_113[0x81];          // +0x113 name buffer
    int mute_194;                 // +0x194 (0x58A7F0 / 0x58A800)
    int M_58A9D0(int a1);
    void M_58A7F0(int a1);
    S58A780* M_58A780(int a1);
    int Chat_58A810(char* text, char cmd);
    int Play_58A8B0(int n);
    int Num_58A970(char* text);
    void Free_58A9A0();
};

MATCH_FUNC(0x58A780)
S58A780* S58A780::M_58A780(int a1)
{
    int base = *(int*)((char*)g_6645c4 + 0x24);
    strcpy(name_113, (char*)(base + 0x1776));
    M_58A9D0(a1);
    M_58A7F0(0);
    return this;
}
#pragma function(strcpy)

// 0x58A810 — chat line hook: "!MUTE" / "!NOMUTE" (case-insensitive prefix,
// only when `cmd`) set +0x194; unless muted, a leading number plays taunt n.
extern "C" int __cdecl sub_6000C0(const char* a, const char* b, unsigned int n);
extern "C" int __cdecl sub_5FD067_atoi(const char* s);
extern "C" int __cdecl sub_5FCE14(char* buf, const char* fmt, ...);
extern "C" int __cdecl sub_5FEB15(const char* spec, void* fd);
struct T58A8B0Find { unsigned int attrib, t_create, t_access, t_write, size; char name[260]; };
#pragma intrinsic(strlen)
MATCH_FUNC(0x58A810)
int S58A780::Chat_58A810(char* text, char cmd)
{
    if (sub_6000C0(text, "!MUTE", strlen("!MUTE")) == 0 && cmd)
        M_58A7F0(1);
    if (sub_6000C0(text, "!NOMUTE", strlen("!NOMUTE")) == 0 && cmd)
        M_58A7F0(0);
    if (mute_194)
        return 0;
    int n = Num_58A970(text);
    if (n)
        Play_58A8B0(n);
    return n;
}
#pragma function(strlen)

// 0x58A8B0 — play taunt n: find "<name>NN*.mp3" and hand "<name><file>" to the
// sound manager (g_6645C4+0x90: 0x521090 then 0x5215F0).
MATCH_FUNC(0x58A8B0)
int S58A780::Play_58A8B0(int n)
{
    char buf[0x80];
    char spec[0x80];
    T58A8B0Find fd;
    if (mute_194 == 0 && name_113 && n) {
        sub_5FCE14(spec, "%s%.2d*.mp3", name_113, n);
        if (sub_5FEB15(spec, &fd) != -1) {
            sub_5FCE14(buf, "%s%s", name_113, fd.name);
            C_cluster_520CE0* s = *(C_cluster_520CE0**)((char*)g_6645c4 + 0x90);
            if (s)
                return s->M_5215F0(s->M_521090((int)buf, 1, 1, 2));
        }
    }
    return 0;
}

// 0x58A970 — taunt number of a chat line (optional leading '!'); 0 above 999.
MATCH_FUNC(0x58A970)
int S58A780::Num_58A970(char* text)
{
    if (*text == '!')
        text++;
    int n = sub_5FD067_atoi(text);
    if (n == 0)
        return n;
    return n > 999 ? 0 : n;
}

// 0x58A9A0 — delete the four sound objects (dtor 0x520740).
class T58A9A0Snd { public: ~T58A9A0Snd(); };
MATCH_FUNC(0x58A9A0)
void S58A780::Free_58A9A0()
{
    for (int i = 0; i < 4; i++) {
        if (snd_00[i]) {
            delete (T58A9A0Snd*)snd_00[i];
            snd_00[i] = 0;
        }
    }
}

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
#include "ui/T51E7F0Entry.hpp"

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
T51E7F0Entry* T51E7F0Entry::M_51E7F0(char* name, int id)
{
    char path[260];
    field_0c = 0;
    rows_10 = 0;
    valid_14 = 0;
    count_18 = 0;
    field_08 = 0;
    if (id < 0)
    {
        if (*(char*)(*(int*)((char*)g_6645c4 + 0x68) + 0x3d) == 1)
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
        rows_10 = (TShapeRow*)((char*)field_0c + 0x20);
        count_18 = *(int*)((char*)field_0c + 4);
        valid_14 = 1;
    }
    return this;
}
#pragma function(strcpy, strlen)

// 0x51E9E0 — shape constructor from an in-memory single-frame image: one
// malloc'd SLP (file header from 0x655AD0/0x655AD8, one frame row with the
// image size/hotspot, then the two per-row offset tables) owned as mode 1.
struct TShapeSrc51E9E0 {
    int width_00;                 // +0x00
    int height_04;                // +0x04 rows (entries of each table)
    int hotspot_x_08;             // +0x08
    int hotspot_y_0c;             // +0x0C
    int data_size_10;             // +0x10 pixel data bytes
    int* outline_14;              // +0x14 per-row outline offsets
    int* cmd_18;                  // +0x18 per-row command offsets
};
struct TShapeComment51E { int w[6]; };
extern int g_655ad0;
extern TShapeComment51E g_655ad8;
MATCH_FUNC(0x51E9E0)
T51E7F0Entry* T51E7F0Entry::Build_51E9E0(TShapeSrc51E9E0* src)
{
    int hdr = src->height_04 * 8 + 0x40;
    char* buf = (char*)sub_5F8F80(src->data_size_10 + hdr);
    rows_10 = (TShapeRow*)(buf + 0x20);
    field_0c = buf;
    valid_14 = 1;
    count_18 = 1;
    field_08 = 0;
    field_00 = 1;
    field_04 = src->data_size_10 + hdr;
    ((int*)buf)[1] = 1;
    *(int*)field_0c = g_655ad0;
    *(TShapeComment51E*)((char*)field_0c + 8) = g_655ad8;
    rows_10->field_00 = src->height_04 * 4 + 0x40;
    rows_10->field_04 = 0x40;
    rows_10->field_08 = 0;
    rows_10->field_0c = 0;
    rows_10->width_10 = src->width_00;
    rows_10->height_14 = src->height_04;
    rows_10->hotspot_x_18 = src->hotspot_x_08;
    rows_10->hotspot_y_1c = src->hotspot_y_0c;
    int* dst = (int*)((char*)field_0c + 0x40);
    int* p = src->outline_14;
    for (int i = 0; i < src->height_04; i++)
        *dst++ = *p++;
    p = src->cmd_18;
    for (int j = 0; j < src->height_04; j++)
        *dst++ = *p++;
    return this;
}

MATCH_FUNC(0x51EAE0)
void T51E7F0Entry::M_51EAE0()
{
    if (field_0c)
    {
        if (field_00 == 1)
            sub_5F90B0(field_0c);
        if (field_00 == 0)
            sub_4BE6D0((int)field_0c, field_04);
    }
    if (field_08)
    {
        for (int i = 0; i < count_18; i++)
            M_51FA10(i);
        sub_5F90B0(field_08);
    }
}

// 0x51EC30 — hit test: is (x, y) on an opaque pixel of frame `frame`? With
// `rel` the point is relative to the hotspot (mirrored when `flip`), else
// only mirrored. 0x51ECE0 returns 3 for a drawn colour pixel.
// One outline entry of an SLP frame (left/right transparent padding).
struct TShpOutline51E { unsigned short l, r; };
int __cdecl ShapeHit_51ECE0(unsigned char* data, TShpRow51E* row, int px, int y, char flip, char a6);
MATCH_FUNC(0x51EC30)
char T51E7F0Entry::Hit_51EC30(int x, int y, int frame, char flip, char a5, char rel)
{
    int dx, dy;
    if (!valid_14 || frame < 0 || frame >= count_18)
        return 0;
    if (rel)
    {
        if (!flip)
            dx = ((TShpRow51E*)((char*)rows_10 + frame * 0x20))->hx18 + x;
        else
            dx = ((TShpRow51E*)((char*)rows_10 + frame * 0x20))->hx18 - x;
        dy = ((TShpRow51E*)((char*)rows_10 + frame * 0x20))->hy1c + y;
    }
    else
    {
        if (flip)
            dx = -x;
        else
            dx = x;
        dy = y;
    }
    return ShapeHit_51ECE0((unsigned char*)field_0c, ((TShpRow51E*)((char*)rows_10 + frame * 0x20)), dx, dy, flip, a5) == 3;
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
char T51E7F0Entry::Draw_51EFF0(TDrawArea* draw_area, int x, int y, int frame, int color)
{
    TArea51E* area = (TArea51E*)draw_area;
    char restore = 0;
    if (frame < 0 || frame >= count_18 || !valid_14)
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


// 0x539A60's class (body in sim/C_vt627D48.cpp); the base's non-trivial
// destructor keeps the `new` EH frame below.
class S472AA0Base {
public:
    char pad_00[0x1c];
    S472AA0Base(int a1, int a2);
    ~S472AA0Base();
};
class C_539A60 : public S472AA0Base {
public:
    C_539A60(int a1, int a2);
    void M_539B00(int a1);
};

// 0x5B1CD0 — reset the +0x10A4 object: release the current one through its
// vtable slot 0 (argument 1), then replace it with a freshly `new`ed 0x1C-byte
// C_539A60(0,0) (the matched 0x627D48 constructor); the `new` EH frame is
// reproduced because C_539A60 has a non-trivial base destructor.
class T5B1CD0Field {
public:
    virtual void Vt_00(int a1);
};
MATCH_FUNC(0x5B1CD0)
void C_vt62C1E0::M_5B1CD0()
{
    if (field_10A4 != 0)
        ((T5B1CD0Field*)field_10A4)->Vt_00(1);
    field_10A4 = new C_539A60(0, 0);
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
                g_6645c4->Notify_40(0x8f, -1, 1000, 0, 0);
                field_295 = 1;
            }
            if (field_210 < 500.0f && !field_294) {
                g_6645c4->Notify_40(0x90, -1, 500, 0, 0);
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
                                switch (g_6645c4->Get_5BAD70()) {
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
                                g_6645c4->Notify_40(0x72, lead->field_9c, (int)t, 0, 0);
                            }
                        } else if (!(v < 1.0f) && field_200 == 0) {
                            field_28a = 1;
                            v -= field_a8 + field_a8;
                            for (k = 0; k < count; k++)
                                teams[i][k]->field_1670 = v;
                            if (v < 1000.0f && !field_289) {
                                g_6645c4->Notify_40(0x8d, lead->field_9c, 1000, 0, 0);
                                field_289 = 1;
                            }
                            if (v < 500.0f && !field_288) {
                                g_6645c4->Notify_40(0x8e, lead->field_9c, 500, 0, 0);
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
                                g_6645c4->Notify_40(0x73, lead->field_9c, 0, 0, 0);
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
                                g_6645c4->Notify_40(0x74, lead->field_9c, 0, 0, 0);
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
                                g_6645c4->Notify_40(0x75, lead->field_9c, 0, 0, 0);
                            }
                        }
                    }
                }
            }
        }
    }
    return M_5E68E0();
}


// ---- batch 18 (u1): 0xCC AI resource-site tracker (new'd by the AI player
// at 0x59BE33, kept at +0x1674) ----
extern int __cdecl sub_5F8FF0(int a1, int a2);
struct Res538660 { float f[0x2b4 / 4]; };
struct Own538660 { char pad_00[0xa8]; Res538660* res_a8; };
struct Pt538660 { short x; short y; };
class S538660 {
public:
    Pt538660* pts_00;             // +0x00
    int f04;                      // +0x04
    Own538660* owner_08;          // +0x08
    int f0c;                      // +0x0C
    int count_10;                 // +0x10
    int cap_14;                   // +0x14
    int f18;                      // +0x18
    int f1c, f20, f24, f28;       // +0x1C
    int f2c, f30, f34, f38;       // +0x2C
    int f3c, f40;                 // +0x3C
    char pad_44[8];
    int f4c, f50, f54, f58;       // +0x4C
    short w5c[8];                 // +0x5C
    int d6c[8];                   // +0x6C
    short w8c[8];                 // +0x8C
    int d9c[8];                   // +0x9C
    int fbc, fc0, fc4;            // +0xBC
    short wc8, wca;               // +0xC8
    S538660* Init_538660(Own538660* owner, int a2);
    void M_538B50(int a2);
    void Add_539720(char skip, float x, float y);
};

// 0x538660 — initialiser: clear everything, cache eight of the owner's
// resource totals (+0xA8 floats) as ints, then 0x538B50(a2) when a2 >= 0.
MATCH_FUNC(0x538660)
S538660* S538660::Init_538660(Own538660* owner, int a2)
{
    owner_08 = owner;
    pts_00 = 0;
    f04 = 0;
    f0c = 0;
    count_10 = 0;
    cap_14 = 0;
    f18 = 0;
    f1c = 0;
    f20 = 0;
    f24 = 0;
    f28 = 0;
    f2c = 0;
    f30 = 0;
    f34 = 0;
    f38 = 0;
    f3c = 0;
    f40 = 0;
    f4c = 0;
    f50 = 0;
    f54 = 0;
    f58 = 0;
    fbc = 0;
    fc0 = 0;
    fc4 = 0;
    wc8 = 0;
    wca = 0;
    for (int i = 0; i < 8; i++) {
        w5c[i] = 0;
        d6c[i] = 0;
        w8c[i] = 0;
        d9c[i] = 0;
    }
    f2c = (int)owner_08->res_a8->f[0x50 / 4];
    f30 = (int)owner_08->res_a8->f[0x2a8 / 4];
    f1c = (int)owner_08->res_a8->f[0xac / 4];
    f20 = (int)owner_08->res_a8->f[0x2b0 / 4];
    f34 = (int)owner_08->res_a8->f[0x268 / 4];
    f38 = (int)owner_08->res_a8->f[0x260 / 4];
    f24 = (int)owner_08->res_a8->f[0x26c / 4];
    f28 = (int)owner_08->res_a8->f[0x264 / 4];
    if (a2 >= 0)
        M_538B50(a2);
    return this;
}

// 0x539720 — append a point (grow by 60 when full); `skip` only counts it.
#include <string.h>
#pragma intrinsic(memcpy)
MATCH_FUNC(0x539720)
void S538660::Add_539720(char skip, float x, float y)
{
    if (count_10 >= cap_14) {
        int old = cap_14;
        cap_14 = old + 0x3c;
        Pt538660* p = (Pt538660*)sub_5F8FF0(old + 0x3c, 4);
        if (old > 0) {
            memcpy(p, pts_00, old * 4);
            sub_5F90B0(pts_00);
        }
        pts_00 = p;
    }
    if (!skip) {
        pts_00[count_10].x = (short)x;
        pts_00[count_10].y = (short)y;
    }
    count_10++;
}
#pragma function(memcpy)
