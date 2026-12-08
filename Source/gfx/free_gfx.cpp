// free_gfx — gfx-region free functions migrated from Source/simple.
// Sections keep per-file order; preambles are carried only when the file's
// first marker lives in another module.
#include "Function.hpp"
#include "matched_mem.h"


extern int g_66d4b0;
extern int g_66d4b4;
extern int g_66d4b8;

// 0x4654A0 — clear 0x28 records of three dwords (stride 12) at 0x66d7e8.
struct S4654A0 {
public:
    int field_00;                 // +0
    int field_04;                 // +4
    int field_08;                 // +8
};
extern S4654A0 g_66d7e8[0x28];

void sub_4654A0();
void Init_4654D0();

// 0x465490 — tail-call forwarder to the array clear.
MATCH_FUNC(0x465490)
void sub_465490()
{
    sub_4654A0();
}

MATCH_FUNC(0x4654A0)
void sub_4654A0()
{
    int n = 0x28;
    S4654A0* p = &g_66d7e8[0];
    do {
        p->field_00 = 0;
        p->field_04 = 0;
        p->field_08 = 0;
        ++p;
    } while (--n);
}

// 0x4654C0 — tail-call forwarder to the three-global init.
MATCH_FUNC(0x4654C0)
void sub_4654C0()
{
    Init_4654D0();
}

MATCH_FUNC(0x4654D0)
void Init_4654D0()
{
    *(volatile float*)&g_66d4b0 = 0.0f;
    *(volatile float*)&g_66d4b4 = 1.0f;
    *(volatile float*)&g_66d4b8 = 0.0f;
}

// 0x4654F0 — dominant 0x190 category (< 9) over `n` units' 0x52BDA0 records;
// categories 0/1/2 (and an empty list) report 2.
struct S4654F0Rec {
    char pad_000[0x190];
    unsigned char cat_190;        // +0x190
};
class S4654F0Unit {
public:
    S4654F0Rec* Get_52BDA0();
};
#pragma intrinsic(memset)
MATCH_FUNC(0x4654F0)
int __cdecl sub_4654F0(S4654F0Unit** units, int n)
{
    int counts[9];
    if (!units || n < 1)
        return 2;
    memset(counts, 0, sizeof(counts));
    for (int i = 0; i < n; i++) {
        S4654F0Unit* u = units[i];
        if (u && u->Get_52BDA0()) {
            unsigned char c = u->Get_52BDA0()->cat_190;
            if (c < 9)
                counts[c]++;
        }
    }
    int best = 0;
    for (int k = 1; k < 9; k++)
        if (counts[k] > counts[best])
            best = k;
    if (best == -1 || best == 0 || best == 2 || best == 1)
        return 2;
    return best;
}
#pragma function(memset)

// 0x4655B0 — clamp a world point (x at +0, y at +8) into the game map
// (y is clamped against the map width too, as in the original).
struct S4655B0Map {
    char pad_00[8];
    int width_8;                  // +0x08
    int height_c;                 // +0x0C
};
struct S4655B0World {
    char pad_00[0x34];
    S4655B0Map* map_34;           // +0x34
};
struct S4655B0Game {
    char pad_000[0x41c];
    S4655B0World* world_41c;      // +0x41C game world
};
class C_vt62C1E0;
extern C_vt62C1E0* g_6645c4;
MATCH_FUNC(0x4655B0)
void __cdecl sub_4655B0(float* p)
{
    S4655B0Map* m = ((S4655B0Game*)g_6645c4)->world_41c->map_34;
    if (!m)
        return;
    if (p[0] < 0.0f)
        p[0] = 0.0f;
    if (p[2] < 0.0f)
        p[2] = 0.0f;
    if ((float)m->width_8 <= p[0])
        p[0] = (float)m->width_8 - 0.1f;
    if ((float)m->height_c <= p[2])
        p[2] = (float)m->width_8 - 0.1f;
}

// 0x465630 — split `n` into a near-square grid: *cols from floor(sqrt(n)),
// *rows = ceil(n / cols), then shrink cols while cols > rows / 2.
extern "C" double __cdecl floor(double);
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
MATCH_FUNC(0x465630)
void __cdecl sub_465630(int n, int* cols, int* rows)
{
    int r = (int)floor(sqrt((double)n));
    if (r <= 0)
        r = 1;
    *cols = n / r;
    if (*cols <= 0)
        *cols = 1;
    *rows = n / *cols;
    if (n % *cols > 0)
        (*rows)++;
    while (*cols > *rows / 2) {
        (*cols)--;
        if (*cols <= 0) {
            *cols = 1;
            *rows = n;
            return;
        }
        *rows = n / *cols;
        if (n % *cols > 0)
            (*rows)++;
    }
}

// 0x4656D0 — 0x465630 with the two outputs swapped.
MATCH_FUNC(0x4656D0)
void __cdecl sub_4656D0(int n, int* rows, int* cols)
{
    int r = (int)floor(sqrt((double)n));
    if (r <= 0)
        r = 1;
    *cols = n / r;
    if (*cols <= 0)
        *cols = 1;
    *rows = n / *cols;
    if (n % *cols > 0)
        (*rows)++;
    while (*cols > *rows / 2) {
        (*cols)--;
        if (*cols <= 0) {
            *cols = 1;
            *rows = n;
            return;
        }
        *rows = n / *cols;
        if (n % *cols > 0)
            (*rows)++;
    }
}

// 0x465770 — formation rank of a unit by its type class (+0x16): 3 front,
// 2/1 middle, 0 rear, -1 none; type-70 units with +0x1B1 go front, and
// class-13 ids 0x23/0x1A6/0x224 against a target with +0x4E == 0x50 go rear.
// Case groups are in this order so the bodies land like the original's.
struct S465770Type {
    char pad_00[4];
    char kind_4;                  // +0x04
    char pad_05[0x10 - 0x05];
    short id_10;                  // +0x10
    char pad_12[0x16 - 0x12];
    short class_16;               // +0x16
    char pad_18[0x34 - 0x18];
    float f_34;                   // +0x34
    char pad_38[0x1b1 - 0x38];
    unsigned char b_1b1;          // +0x1B1
};
class S465770Sub {
public:
    int Get_48F970();
};
struct S465770Unit {
    char pad_00[8];
    S465770Type* type_8;          // +0x08
    S465770Sub* sub_c;            // +0x0C
};
struct S465770Target {
    char pad_00[0x4e];
    char b_4e;                    // +0x4E
};
MATCH_FUNC(0x465770)
int __cdecl sub_465770(void* unit, void* target)
{
    S465770Unit* u = (S465770Unit*)unit;
    S465770Target* t = (S465770Target*)target;
    if (!u)
        return -1;
    S465770Type* ty = u->type_8;
    if (ty->kind_4 == 0x46 && ty->b_1b1 > 0)
        return 3;
    if (t && ty->class_16 == 0xd && !u->sub_c->Get_48F970()) {
        short id = u->type_8->id_10;
        if ((id == 0x23 || id == 0x1a6 || id == 0x224) && t->b_4e == 0x50)
            return 0;
    }
    switch (u->type_8->class_16) {
    case 6: case 25: case 28: case 45: case 46: case 50: case 56:
        return 1;
    case 12: case 24: case 35: case 47: case 57:
        return 0;
    case 0: case 23: case 26: case 36: case 44: case 55:
        return 2;
    case 1: case 4: case 13: case 17: case 18: case 19: case 43: case 51:
    case 54: case 58: case 59:
        return 3;
    }
    return -1;
}

// 0x465860 — a unit type's +0x34 speed, x1.25 for the fast classes and the
// class-13 ids 0x23/0x1A6/0x224; 0.5 without a unit.
MATCH_FUNC(0x465860)
float __cdecl sub_465860(S465770Unit* u)
{
    if (!u)
        return 0.5f;
    S465770Type* ty = u->type_8;
    short c = ty->class_16;
    switch (c) {
    case 12: case 24: case 35: case 36: case 47: case 57:
        return ty->f_34 * 1.25f;
    }
    if (c == 0xd) {
        short id = ty->id_10;
        if (id == 0x23 || id == 0x1a6 || id == 0x224)
            return ty->f_34 * 1.25f;
    }
    return ty->f_34;
}

class S45AE80 {
public:
    char pad_00[0x150];
    void Set_45AE80(int a, int b, int c, int d, int unused1, int unused2);
};
MATCH_FUNC(0x45AE80)
void S45AE80::Set_45AE80(int a, int b, int c, int d, int unused1, int unused2)
{
    *(int*)((char*)this + 0x150) = a;
    *(int*)((char*)this + 0x154) = c;
    *(int*)((char*)this + 0x158) = b;
    *(int*)((char*)this + 0x160) = 0x40;
    *(int*)((char*)this + 0x164) = 0x40;
    *(int*)((char*)this + 0x15c) = d;
    *(int*)((char*)this + 0x168) = 0x24;
    *(int*)((char*)this + 0x16c) = 0x24;
    *(int*)((char*)this + 0x170) = 0xe;
    *(int*)((char*)this + 0x174) = 3;
}


MATCH_FUNC(0x440740)
void M_440740()
{
}

MATCH_FUNC(0x440750)
void M_440750()
{
}

MATCH_FUNC(0x446D10)
void M_446D10()
{
}

// 0x446E70 — release a GlobalAlloc'd block from its locked pointer.
extern "C" __declspec(dllimport) void* __stdcall GlobalHandle(const void* p);
extern "C" __declspec(dllimport) int __stdcall GlobalUnlock(void* h);
extern "C" __declspec(dllimport) void* __stdcall GlobalFree(void* h);
MATCH_FUNC(0x446E70)
void __cdecl FreeGlobal_446E70(void* p)
{
#ifndef MATCHED_NATIVE
    GlobalUnlock(GlobalHandle(p));
    GlobalFree(GlobalHandle(p));
#endif
}

MATCH_FUNC(0x446050)
int __cdecl sub_446050(int a1, unsigned int* a2, int* a3, int* a4)
{
    int result;
    *a2 = (*(int*)(a1 + 4) + 3) & 0xFFFFFFFC;
    result = *(int*)(a1 + 8);
    *a3 = result;
    if (result < 0) {
        *a3 = -result;
        result = (int)a4;
        *a4 = 1;
    } else {
        *a4 = -1;
    }
    return result;
}

struct TPalEntry44 {
    unsigned char r, g, b, flags;
};
struct TLogPal44 {
    unsigned short version;
    unsigned short count;
    TPalEntry44 entries[1];
};
struct TPalFix44 {
    int index;
    unsigned char r, g, b, pad;
};
extern TPalFix44 g_6521d8[];
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
extern "C" __declspec(dllimport) void* __stdcall CreatePalette(const TLogPal44* pal);
extern int __cdecl sub_5FDCD4(char* path, int flags);
extern int __cdecl sub_5FDFB5(int fh, int off, int whence);
extern int __cdecl sub_5FDFA4(int fh);
extern void* __cdecl sub_5F8F80(int size);
extern int __cdecl sub_5FDADE(int fh, void* buf, int n);
extern int __cdecl sub_5FDA2B(int fh);
extern void __cdecl sub_5F90B0(void* p);
extern int __cdecl sub_4BE490(int a1, int a2, int* a3, int* a4);
extern char* __cdecl sub_5FE735(char* s, char* delim);
extern int __cdecl sub_5FCFDC(char* s);
extern int __cdecl sub_5FD067(char* a1);
extern void __cdecl sub_446D50(void* pal);
extern void* __cdecl sub_5FE400(void* dst, const void* src, int n);

// 0x4461F0 — load a JASC-PAL text palette ("JASC-PAL" / "0100" / count, then
// "r g b" lines) from the file `name`, or from the 'bina' resource `id` when
// id != -1, and build a GDI palette. A 256-entry palette is patched: with
// `remap`, from the 0x6521D8 {index, r, g, b} table (terminated by index < 0),
// else entry 0 black and entry 255 white. With `remap` and the app option
// bytes +0x3C/+0x3D of the 0x6645C4 object's +0x68 record == 1, the result is
// also handed to 0x446D50. Returns the HPALETTE or 0.
MATCH_FUNC(0x4461F0)
void* sub_4461F0(char* name, int id, int remap)
{
    int owned = -1;
    void* hpal = 0;
    int size;
    char* buf = 0;
    if (name != 0 && *name != 0 && id == -1) {
        int fh = sub_5FDCD4(name, 0x8000);
        if (fh != -1) {
            sub_5FDFB5(fh, 0, 2);
            int len = sub_5FDFA4(fh);
            buf = (char*)sub_5F8F80(len);
            if (buf != 0) {
                sub_5FDFB5(fh, 0, 0);
                sub_5FDADE(fh, buf, len);
                owned = 1;
            }
            sub_5FDA2B(fh);
            if (buf == 0)
                return 0;
        }
    } else if (id != -1) {
        char* res = (char*)sub_4BE490(0x62696e61, id, &owned, &size);
        if (owned == 0) {
            buf = (char*)sub_5F8F80(size);
            sub_5FE400(buf, res, size);
            owned = 1;
        } else {
            buf = res;
        }
    }
    if (buf == 0)
        return 0;
    char seps[] = " \n";
    char* tok;
    if ((tok = sub_5FE735(buf, seps)) != 0 &&
        (tok = sub_5FE735(0, seps)) != 0 &&
        (tok = sub_5FE735(0, seps)) != 0) {
        int count = sub_5FCFDC(tok);
        TLogPal44* pal = (TLogPal44*)sub_5F8F80(count * 4 + 8);
        int complete = 0;
        if (pal != 0) {
            pal->count = (unsigned short)count;
            pal->version = 0x300;
            for (int i = 0; i < count; i++) {
                if ((tok = sub_5FE735(0, seps)) == 0) break;
                pal->entries[i].r = (unsigned char)sub_5FD067(tok);
                if ((tok = sub_5FE735(0, seps)) == 0) break;
                pal->entries[i].g = (unsigned char)sub_5FD067(tok);
                if ((tok = sub_5FE735(0, seps)) == 0) break;
                pal->entries[i].b = (unsigned char)sub_5FD067(tok);
                pal->entries[i].flags = 0;
                if (i == count - 1)
                    complete = 1;
            }
            if (complete) {
                if (count == 0x100) {
                    if (remap) {
                        TPalFix44* f = g_6521d8;
                        int idx = f->index;
                        while (idx >= 0) {
                            pal->entries[idx].r = f->r;
                            pal->entries[idx].g = f->g;
                            pal->entries[idx].b = f->b;
                            pal->entries[idx].flags = 0;
                            f++;
                            idx = f->index;
                        }
                    } else {
                        pal->entries[0].r = 0;
                        pal->entries[0].g = 0;
                        pal->entries[0].b = 0;
                        pal->entries[0xff].r = 0xff;
                        pal->entries[0xff].g = 0xff;
                        pal->entries[0xff].b = 0xff;
                        pal->entries[0].flags = 0;
                    }
                }
                hpal = CreatePalette(pal);
                if (remap != 0) {
                    char* app = (char*)ADDR(*(int*)((char*)ADDR(g_6645c4) + 0x68));
                    if (app[0x3c] == 1 || app[0x3d] == 1)
                        sub_446D50(hpal);
                }
            }
            sub_5F90B0(pal);
        }
    }
    if (buf != 0 && owned == 1)
        sub_5F90B0(buf);
    return hpal;
}

// 0x45AB10 — two derived dimensions computed from the same base field.
class S45AB10 {
public:
    char pad_00[102*4];
    int field_198;                // self[102]

    int* Compute_45AB10(int a2, int a3, int a4, int* a5, int* a6);
};

MATCH_FUNC(0x45AB10)
int* S45AB10::Compute_45AB10(int a2, int a3, int a4, int* a5, int* a6)
{
    *a5 = a4 * (a2 + 30) + 2 * this->field_198 + 30;
    int* result = a6;
    *a6 = a3 + 2 * this->field_198 + 8;
    return result;
}

class S464D90 {
public:
    int field_0;
    int field_4;
    bool Set_464D90(int value);
};
MATCH_FUNC(0x464D90)
bool S464D90::Set_464D90(int value)
{
    if (value < field_4) {
        field_0 = value;
        return true;
    }
    field_0 = -1;
    return false;
}

class S44GetBulk {
public:
    int Get_440730();
    int Get_4474F0();
    int Get_447500();
    int Get_44B9E0();
};

MATCH_FUNC(0x440730)
int S44GetBulk::Get_440730()
{
    return *(int*)((char*)this + 0xf0);
}

class S45SetBulk {
public:
    void SetByte_45AF60(unsigned char v);
};

MATCH_FUNC(0x45AF60)
void S45SetBulk::SetByte_45AF60(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x196) = v;
}

// Family at 0x464FD0/0x464FF0: one accessor class over an object array. field_0
// is the index, +8 is the array of object pointers; the two methods differ only
// in the null (negative-index) result and the tail-called virtual.
class T43FAB0 {
public:
    char* Other_43FAB0();
};
class T464290 {
public:
    int Other_464290();
};

#include "gfx/T464FD0.hpp"

MATCH_FUNC(0x464FD0)
char* T464FD0::Other_464FD0()
{
    if (index_0 < 0)
        return 0;
    return ((T43FAB0*)items_8[index_0])->Other_43FAB0();
}

MATCH_FUNC(0x464FF0)
int T464FD0::M_464FF0()
{
    if (index_0 < 0)
        return -1;
    return ((T464290*)items_8[index_0])->Other_464290();
}

class S46GetBulk {
public:
    int Get_463260();
    int Get_464290();
    float Get_46AAA0();
    float Get_46AAB0();
    float Get_46AAC0();
};

MATCH_FUNC(0x463260)
int S46GetBulk::Get_463260()
{
    return *(int*)((char*)this + 0x100);
}

// 0x463320 — record read from file handle fd: 0xff-byte name, three dwords,
// count_108 sub-records (0x462C10, 0x11c bytes each), then two 0x84-byte
// slot blocks. version is compared (as a dword) against the "1.02"/"1.03"/
// "1.04" tags at 0x652A64/0x652A5C/0x652A54; older data gets defaults.
// sub_4BE980 = read(fd, buf, size), cdecl.
extern int __cdecl sub_4BE980(int fd, void* buf, int size);
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
extern void __cdecl sub_499C40(int* slot, char* src);
extern int g_652a54;   // "1.04"
extern int g_652a5c;   // "1.03"
extern int g_652a64;   // "1.02"

class T462C10 {
public:
    char name_00[0x100];        // +0x000
    int field_100;              // +0x100
    int field_104;              // +0x104
    char* flags_108;            // +0x108 allocated at field_104 bytes
    int field_10c;              // +0x10C cursor
    int field_110;              // +0x110
    int field_114;              // +0x114
    int field_118;              // +0x118

    T462C10(int fd, int a2, int a3);
    T462C10(class T422860Table* t);
    T462C10* Init_462E00(class T422860Table* t);
    void Free_462F00();
    void Save_462F30(int fd);
    int Get_463260();
    char M_463130(int a1, int a2);
    bool M_463180(char* a1);
    int M_4631D0(int a1, int a2);
    void M_463270();
    char M_4632D0(int a1);
    int M_463300();
    void M_462FD0(int a1, int a2);
    T462C10* Init_462C10(int fd, int a2, int a3);
    void M_4642A0(char* src);
};

// The object pointed to by a record's +0x110: a per-index string table.
class T422860Table {
public:
    char* M_422960(int index);
    int M_422860(int index);
    char* Name_4228E0();          // this + 4
    int Count_5AC760();
};

// 0x462C10 — read a campaign progress record from fd (name, selection,
// count, cursor, two dwords, then count flag bytes) and bind it to the
// matching scenario table in list[0..n): when the table's scenario count
// differs, the flag array is cut down (never grown) and the cursor and
// selection are clamped.
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
#pragma intrinsic(strcmp, memcpy)
MATCH_FUNC(0x462C10)
T462C10* T462C10::Init_462C10(int fd, int a2, int a3)
{
#ifndef MATCHED_NATIVE   // stores the table pointer in the int field_110
    T422860Table** list = (T422860Table**)a2;
    sub_4BE980(fd, name_00, 0xff);
    sub_4BE980(fd, &field_100, 4);
    sub_4BE980(fd, &field_104, 4);
    sub_4BE980(fd, &field_10c, 4);
    sub_4BE980(fd, &field_114, 4);
    sub_4BE980(fd, &field_118, 4);
    if (field_104 > 0) {
        flags_108 = (char*)sub_5F8FF0(field_104, 1);
        sub_4BE980(fd, flags_108, field_104);
    } else
        flags_108 = 0;
    field_110 = 0;
    for (int i = 0; i < a3; i++) {
        if (strcmp(list[i]->Name_4228E0(), name_00) == 0) {
            field_110 = (int)list[i];
            if (field_104 != ((T422860Table*)field_110)->Count_5AC760()) {
                if (field_104 > ((T422860Table*)field_110)->Count_5AC760()) {
                    char* nb = (char*)sub_5F8FF0(((T422860Table*)field_110)->Count_5AC760(), 1);
                    if (field_104 < ((T422860Table*)field_110)->Count_5AC760())
                        memcpy(nb, flags_108, field_104);
                    else
                        memcpy(nb, flags_108, ((T422860Table*)field_110)->Count_5AC760());
                    sub_5F90B0(flags_108);
                    flags_108 = nb;
                }
                field_104 = ((T422860Table*)field_110)->Count_5AC760();
                if (field_10c >= field_104)
                    field_10c = field_104 - 1;
                if (field_100 > field_10c)
                    field_100 = field_10c;
            }
        }
    }
#endif
    return this;
}
#ifdef MATCHED_NATIVE
T462C10::T462C10(int fd, int a2, int a3)
{
    Init_462C10(fd, a2, a3);
}
#endif

// 0x462E00 — fresh record for scenario table t (or an empty one when t is
// 0): name from the table, every scenario flag clear except the first (2).
extern char g_662be0[];
MATCH_FUNC(0x462E00)
T462C10* T462C10::Init_462E00(T422860Table* t)
{
#ifndef MATCHED_NATIVE   // stores the table pointer in the int field_110
    if (t != 0) {
        field_110 = (int)t;
        strcpy(name_00, t->Name_4228E0());
        field_104 = ((T422860Table*)field_110)->Count_5AC760();
        if (field_104 > 0) {
            field_114 = 1;
            field_100 = 0;
            field_118 = 0;
            field_10c = 0;
            flags_108 = (char*)sub_5F8FF0(field_104, 1);
            flags_108[0] = 2;
            return this;
        }
        field_100 = -1;
        field_10c = -1;
        flags_108 = 0;
        return this;
    }
    field_110 = 0;
    strcpy(name_00, g_662be0);
    field_100 = 0;
    field_10c = 0;
    field_104 = 0;
    flags_108 = 0;
#endif
    return this;
}
#pragma function(strcmp, memcpy)

// 0x462F00 — release the flag array (destructor body).
MATCH_FUNC(0x462F00)
void T462C10::Free_462F00()
{
    if (flags_108) {
        sub_5F90B0(flags_108);
        flags_108 = 0;
    }
}

// 0x462F30 — log and write the record to fd (the 0x462C10 layout).
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
extern void __cdecl sub_4378C0(int a1, int a2, int a3, ...);
typedef void (__cdecl *Fn4378C0_4)(int a1, int a2, int a3, int a4);
extern int g_669558;
MATCH_FUNC(0x462F30)
void T462C10::Save_462F30(int fd)
{
    ((Fn4378C0_4)sub_4378C0)(g_669558, (int)"  (PIF)Saving campaign - (%d) %s",
                             field_10c, (int)name_00);
    sub_4BEBD0(fd, name_00, 0xff);
    sub_4BEBD0(fd, &field_100, 4);
    sub_4BEBD0(fd, &field_104, 4);
    sub_4BEBD0(fd, &field_10c, 4);
    sub_4BEBD0(fd, &field_114, 4);
    sub_4BEBD0(fd, &field_118, 4);
    if (field_104 > 0)
        sub_4BEBD0(fd, flags_108, field_104);
}

// 0x462FD0 — rebind to the matching scenario table in list[0..n) and resize
// the flag array to its scenario count, clamping cursor and selection.
#pragma intrinsic(strcmp, memcpy)
MATCH_FUNC(0x462FD0)
void T462C10::M_462FD0(int a1, int a2)
{
#ifndef MATCHED_NATIVE   // stores the table pointer in the int field_110
    T422860Table** list = (T422860Table**)a1;
    field_110 = 0;
    for (int i = 0; i < a2; i++) {
        if (strcmp(list[i]->Name_4228E0(), name_00) == 0) {
            field_110 = (int)list[i];
            if (field_104 != ((T422860Table*)field_110)->Count_5AC760()) {
                char* nb = (char*)sub_5F8FF0(((T422860Table*)field_110)->Count_5AC760(), 1);
                if (field_104 < ((T422860Table*)field_110)->Count_5AC760())
                    memcpy(nb, flags_108, field_104);
                else
                    memcpy(nb, flags_108, ((T422860Table*)field_110)->Count_5AC760());
                sub_5F90B0(flags_108);
                flags_108 = nb;
            }
            field_104 = ((T422860Table*)field_110)->Count_5AC760();
            if (field_10c >= field_104)
                field_10c = field_104 - 1;
            if (field_100 > field_10c)
                field_100 = field_10c;
        }
    }
#endif
}
#pragma function(strcmp, memcpy)

// 0x463130 — select index a1 into field_100 for this record when a1 is inside
// [field_104) and, for the flagged form (a2 == 0), the flag byte is 1; the
// cursor field_10c caps the stored index.
MATCH_FUNC(0x463130)
char T462C10::M_463130(int a1, int a2)
{
    if (a2 == 0)
    {
        if (a1 >= field_104 || flags_108[a1] == 0)
            return 0;
        if (a1 > field_10c)
        {
            field_100 = field_10c;
            return 1;
        }
    }
    else
    {
        if (a1 < field_104)
        {
            field_100 = a1;
            return 1;
        }
        return 0;
    }
    field_100 = a1;
    return 1;
}

// 0x463180 — true when this record's name_00 equals a1 (intrinsic strcmp;
// the if/return form gives the bare `sete al` tail).
#pragma intrinsic(strcmp)
MATCH_FUNC(0x463180)
bool T462C10::M_463180(char* a1)
{
    if (strcmp(name_00, a1) == 0)
        return true;
    return false;
}
#pragma function(strcmp)

// 0x4631D0 — allocate the +0x10c+1 path-pointer table at the caller's out
// pointer, fill entries 0..field_10c from the +0x110 string table, then report
// the selected index (+0x100) in the other out slot and return count+1.
MATCH_FUNC(0x4631D0)
int T462C10::M_4631D0(int a1, int a2)
{
    if (field_110 != 0)
    {
        *(int*)a1 = (int)sub_5F8FF0(field_10c + 1, 4);
        for (int i = 0; i <= field_10c; i++)
        {
            char* p = ((T422860Table*)field_110)->M_422960(i);
            sub_499C40(&(*(int**)a1)[i], p);
        }
        *(int*)a2 = field_100;
        return field_10c + 1;
    }
    *(int*)a2 = -1;
    return -1;
}

// 0x463270 — commit the current selection: flag it 1, advance the cursor
// field_10c through 0x463130 and then either flag the cursor 2 or pull the
// cursor back to field_104 - 1.
MATCH_FUNC(0x463270)
void T462C10::M_463270()
{
    if (field_100 <= -1)
        return;
    flags_108[field_100] = 1;
    int i = field_100;
    if (field_10c <= i)
    {
        i++;
        field_10c = i;
        M_463130(i, 0);
    }
    int c;
    c = field_10c;
    if (c >= field_104)
        field_10c = field_104 - 1;
    else
        flags_108[c] = 2;
}

// 0x4632D0 — report whether index a1 is inside [field_104) and its flag is 1.
MATCH_FUNC(0x4632D0)
char T462C10::M_4632D0(int a1)
{
    if (a1 > -1 && a1 < field_104 && flags_108[a1] == 1)
        return 1;
    return 0;
}

// 0x463300 — forward the selected index to the +0x110 string table, -1 when
// no index is selected.
MATCH_FUNC(0x463300)
int T462C10::M_463300()
{
    int i = field_100;
    if (i > -1)
        return ((T422860Table*)field_110)->M_422860(i);
    return -1;
}

struct T463320Slot {
    int field_00;          // +0x00
    int field_04;          // +0x04
    int field_08;          // +0x08
    int field_0c;          // +0x0c
    int field_10;          // +0x10
    int field_14;          // +0x14
    int field_18;          // +0x18
    char b_1c[9];          // +0x1c
    int f_28[9];           // +0x28
    char b_4c[9];          // +0x4c
    char b_55[9];          // +0x55
    char b_5e;             // +0x5e
    char b_5f;             // +0x5f
    char b_60;             // +0x60
    char b_61;             // +0x61
    int field_64;          // +0x64
    int field_68;          // +0x68
    char b_6c;             // +0x6c
    char b_6d;             // +0x6d
    char b_6e;             // +0x6e
    char b_6f;             // +0x6f
    char name_70[0x14];    // +0x70
};

class T463320 {
public:
    char name_00[0x100];        // +0x000
    int field_100;              // +0x100
    int field_104;              // +0x104
    int count_108;              // +0x108
    T462C10** items_10c;        // +0x10c
    int field_110;              // +0x110
    int field_114;              // +0x114
    int field_118;              // +0x118
    int field_11c;              // +0x11c
    int field_120;              // +0x120
    int field_124;              // +0x124
    char flags_128[9];          // +0x128
    T463320Slot* slot_134;      // +0x134
    T463320Slot* slot_138;      // +0x138
    char b_13c;                 // +0x13c
    char b_13d;                 // +0x13d
    char b_13e;                 // +0x13e

    T463320* Init_463320(int fd, int a2, int a3, int version);
    T463320* Init_463AC0(char* name, int a2, int a3, int a4);
    void Free_463D60();
    void Save_463DF0(int fd);
    void M_464240(int a1, int a2);
    char M_4642D0(int idx);
    int M_464420();
};

MATCH_FUNC(0x463320)
T463320* T463320::Init_463320(int fd, int a2, int a3, int version)
{
    field_110 = a3;
    field_114 = a2;
    field_104 = -1;
    sub_4BE980(fd, name_00, 0xff);
    sub_4BE980(fd, &field_118, 4);
    sub_4BE980(fd, &field_100, 4);
    sub_4BE980(fd, &count_108, 4);
    if (count_108 > 0) {
        items_10c = (T462C10**)sub_5F8FF0(count_108, 4);
        for (int i = 0; i < count_108; i++)
            items_10c[i] = new T462C10(fd, field_114, field_110);
    } else {
        items_10c = 0;
    }
    slot_134 = new T463320Slot;
    slot_138 = new T463320Slot;
    if (version == g_652a64 || version == g_652a5c || version == g_652a54) {
        sub_4BE980(fd, &slot_134->field_00, 4);
        sub_4BE980(fd, &slot_134->field_04, 4);
        sub_4BE980(fd, &slot_134->field_08, 4);
        sub_4BE980(fd, &slot_134->field_0c, 4);
        sub_4BE980(fd, &slot_134->field_10, 4);
        sub_4BE980(fd, &slot_134->field_14, 4);
        sub_4BE980(fd, &slot_134->field_18, 4);
        sub_4BE980(fd, &slot_134->b_5e, 1);
        sub_4BE980(fd, &slot_134->b_5f, 1);
        sub_4BE980(fd, &slot_134->b_60, 1);
        sub_4BE980(fd, &slot_134->b_61, 1);
        sub_4BE980(fd, &slot_134->field_64, 4);
        sub_4BE980(fd, &slot_134->field_68, 4);
        sub_4BE980(fd, &slot_134->b_6c, 1);
        sub_4BE980(fd, &slot_134->b_6d, 1);
        sub_4BE980(fd, &slot_134->b_6e, 1);
        sub_4BE980(fd, &slot_134->b_6f, 1);
        sub_4BE980(fd, slot_134->name_70, 0x14);
        for (int i = 0; i < 9; i++) {
            sub_4BE980(fd, &slot_134->b_1c[i], 1);
            sub_4BE980(fd, &slot_134->f_28[i], 4);
            sub_4BE980(fd, &slot_134->b_4c[i], 1);
            sub_4BE980(fd, &slot_134->b_55[i], 1);
            sub_4BE980(fd, &flags_128[i], 1);
        }
        sub_4BE980(fd, &field_11c, 4);
        sub_4BE980(fd, &field_120, 4);
        if (version == g_652a54)
            sub_4BE980(fd, &b_13c, 1);
        else
            b_13d = 0;
        sub_4BE980(fd, &slot_138->field_00, 4);
        sub_4BE980(fd, &slot_138->field_04, 4);
        sub_4BE980(fd, &slot_138->field_08, 4);
        sub_4BE980(fd, &slot_138->field_0c, 4);
        sub_4BE980(fd, &slot_138->field_10, 4);
        sub_4BE980(fd, &slot_138->field_14, 4);
        sub_4BE980(fd, &slot_138->field_18, 4);
        sub_4BE980(fd, &slot_138->b_5e, 1);
        sub_4BE980(fd, &slot_138->b_5f, 1);
        sub_4BE980(fd, &slot_138->b_60, 1);
        sub_4BE980(fd, &slot_138->b_61, 1);
        sub_4BE980(fd, &slot_138->field_64, 4);
        sub_4BE980(fd, &slot_138->field_68, 4);
        sub_4BE980(fd, &slot_138->b_6c, 1);
        sub_4BE980(fd, &slot_138->b_6d, 1);
        sub_4BE980(fd, &slot_138->b_6e, 1);
        sub_4BE980(fd, &slot_138->b_6f, 1);
        sub_4BE980(fd, slot_138->name_70, 0x14);
        for (int j = 0; j < 9; j++) {
            sub_4BE980(fd, &slot_138->b_1c[j], 1);
            sub_4BE980(fd, &slot_138->f_28[j], 4);
            sub_4BE980(fd, &slot_138->b_4c[j], 1);
            sub_4BE980(fd, &slot_138->b_55[j], 1);
        }
        if (version == g_652a5c || version == g_652a54)
            sub_4BE980(fd, &field_124, 4);
        else
            field_124 = 3;
        if (version == g_652a54) {
            sub_4BE980(fd, &b_13d, 1);
            sub_4BE980(fd, &b_13e, 1);
        } else {
            b_13d = 0;
            b_13e = 0;
        }
    } else {
        slot_134->field_00 = 1;
        slot_134->field_04 = 0xd;
        slot_134->field_08 = 0;
        slot_134->field_0c = 1;
        slot_134->field_10 = 1;
        slot_134->field_14 = 0;
        slot_134->field_18 = 0;
        slot_134->b_5e = 1;
        slot_134->b_5f = 0;
        slot_134->b_60 = 0;
        slot_134->b_61 = 0;
        slot_134->field_64 = 0;
        slot_134->field_68 = 0;
        slot_134->b_6c = 0;
        slot_134->b_6d = 0;
        slot_134->b_6e = 0;
        slot_134->b_6f = 0x4b;
        slot_134->name_70[0] = 0;
        for (int i = 0; i < 9; i++) {
            slot_134->b_1c[i] = 0x1e;
            slot_134->f_28[i] = 0x1e;
            slot_134->b_4c[i] = i + 1;
            slot_134->b_55[i] = 0;
            flags_128[i] = 1;
        }
        field_11c = 3;
        field_120 = 3;
        slot_138->field_00 = 1;
        slot_138->field_04 = 0xd;
        slot_138->field_08 = 0;
        slot_138->field_0c = 1;
        slot_138->field_10 = 1;
        slot_138->field_14 = 0;
        slot_138->field_18 = 0;
        slot_138->b_5e = 1;
        slot_138->b_5f = 0;
        slot_138->b_60 = 0;
        slot_138->b_61 = 0;
        slot_138->field_64 = 0;
        slot_138->field_68 = 0;
        slot_138->b_6c = 0;
        slot_138->b_6d = 0;
        slot_138->b_6e = 0;
        slot_138->b_6f = 0x4b;
        slot_138->name_70[0] = 0;
        for (int j = 0; j < 9; j++) {
            slot_138->b_1c[j] = 0x1e;
            slot_138->f_28[j] = 0x1e;
            slot_138->b_4c[j] = j + 1;
            slot_138->b_55[j] = 0;
        }
        field_124 = 3;
    }
    return this;
}

// 0x463AC0 — empty campaign record named `name`: no progress records and
// both slot blocks at their defaults (as 0x463320 does for old files).
extern void* __cdecl sub_5F8F60(int n);
MATCH_FUNC(0x463AC0)
T463320* T463320::Init_463AC0(char* name, int a2, int a3, int a4)
{
    strcpy(name_00, name);
    field_100 = -1;
    field_104 = -1;
    count_108 = 0;
    items_10c = 0;
    field_110 = a4;
    field_114 = a3;
    field_118 = a2;
    slot_134 = (T463320Slot*)sub_5F8F60(0x84);
    slot_138 = (T463320Slot*)sub_5F8F60(0x84);
    slot_134->field_00 = 1;
    slot_134->field_04 = 0xd;
    slot_134->field_08 = 0;
    slot_134->field_0c = 1;
    slot_134->field_10 = 1;
    slot_134->field_14 = 0;
    slot_134->field_18 = 0;
    slot_134->b_5e = 1;
    slot_134->b_5f = 0;
    slot_134->b_60 = 0;
    slot_134->b_61 = 0;
    slot_134->field_64 = 0;
    slot_134->field_68 = 0;
    slot_134->b_6c = 0;
    slot_134->b_6d = 0;
    slot_134->b_6e = 0;
    slot_134->b_6f = 0x4b;
    slot_134->name_70[0] = 0;
    for (int i = 0; i < 9; i++) {
        slot_134->b_1c[i] = 0x1e;
        slot_134->f_28[i] = 0x1e;
        slot_134->b_4c[i] = i + 1;
        slot_134->b_55[i] = 0;
        flags_128[i] = 1;
    }
    b_13c = 0;
    field_11c = 3;
    field_120 = 3;
    slot_138->field_00 = 1;
    slot_138->field_04 = 0xd;
    slot_138->field_08 = 0;
    slot_138->field_0c = 1;
    slot_138->field_10 = 1;
    slot_138->field_14 = 0;
    slot_138->field_18 = 0;
    slot_138->b_5e = 1;
    slot_138->b_5f = 0;
    slot_138->b_60 = 0;
    slot_138->b_61 = 0;
    slot_138->field_64 = 0;
    slot_138->field_68 = 0;
    slot_138->b_6c = 0;
    slot_138->b_6d = 0;
    slot_138->b_6e = 0;
    slot_138->b_6f = 0x4b;
    slot_138->name_70[0] = 0;
    for (int j = 0; j < 9; j++) {
        slot_138->b_1c[j] = 0x1e;
        slot_138->f_28[j] = 0x1e;
        slot_138->b_4c[j] = j + 1;
        slot_138->b_55[j] = 0;
    }
    field_124 = 3;
    b_13d = 0;
    b_13e = 0;
    return this;
}

// 0x463D60 — release the progress records and both slot blocks.
MATCH_FUNC(0x463D60)
void T463320::Free_463D60()
{
    if (items_10c) {
        for (int i = 0; i < count_108; i++) {
            T462C10* p = items_10c[i];
            if (p) {
                p->Free_462F00();
                sub_5F90B0(p);
            }
        }
        sub_5F90B0(items_10c);
        items_10c = 0;
        count_108 = 0;
    }
    sub_5F90B0(slot_134);
    sub_5F90B0(slot_138);
}

// 0x463DF0 — log and write the record to fd (the 0x463320 layout, newest
// "1.04" form: progress records, both slot blocks and the trailing bytes).
typedef void (__cdecl *Fn4378C0_3s)(int a1, int a2, char* a3);
MATCH_FUNC(0x463DF0)
void T463320::Save_463DF0(int fd)
{
    ((Fn4378C0_3s)sub_4378C0)(g_669558, 0x652a6c, name_00);
    sub_4BEBD0(fd, name_00, 0xff);
    sub_4BEBD0(fd, &field_118, 4);
    sub_4BEBD0(fd, &field_100, 4);
    sub_4BEBD0(fd, &count_108, 4);
    for (int i = 0; i < count_108; i++)
        items_10c[i]->Save_462F30(fd);
    sub_4BEBD0(fd, &slot_134->field_00, 4);
    sub_4BEBD0(fd, &slot_134->field_04, 4);
    sub_4BEBD0(fd, &slot_134->field_08, 4);
    sub_4BEBD0(fd, &slot_134->field_0c, 4);
    sub_4BEBD0(fd, &slot_134->field_10, 4);
    sub_4BEBD0(fd, &slot_134->field_14, 4);
    sub_4BEBD0(fd, &slot_134->field_18, 4);
    sub_4BEBD0(fd, &slot_134->b_5e, 1);
    sub_4BEBD0(fd, &slot_134->b_5f, 1);
    sub_4BEBD0(fd, &slot_134->b_60, 1);
    sub_4BEBD0(fd, &slot_134->b_61, 1);
    sub_4BEBD0(fd, &slot_134->field_64, 4);
    sub_4BEBD0(fd, &slot_134->field_68, 4);
    sub_4BEBD0(fd, &slot_134->b_6c, 1);
    sub_4BEBD0(fd, &slot_134->b_6d, 1);
    sub_4BEBD0(fd, &slot_134->b_6e, 1);
    sub_4BEBD0(fd, &slot_134->b_6f, 1);
    sub_4BEBD0(fd, slot_134->name_70, 0x14);
    for (int j = 0; j < 9; j++) {
        sub_4BEBD0(fd, &slot_134->b_1c[j], 1);
        sub_4BEBD0(fd, &slot_134->f_28[j], 4);
        sub_4BEBD0(fd, &slot_134->b_4c[j], 1);
        sub_4BEBD0(fd, &slot_134->b_55[j], 1);
        sub_4BEBD0(fd, &flags_128[j], 1);
    }
    sub_4BEBD0(fd, &field_11c, 4);
    sub_4BEBD0(fd, &field_120, 4);
    sub_4BEBD0(fd, &b_13c, 1);
    sub_4BEBD0(fd, &slot_138->field_00, 4);
    sub_4BEBD0(fd, &slot_138->field_04, 4);
    sub_4BEBD0(fd, &slot_138->field_08, 4);
    sub_4BEBD0(fd, &slot_138->field_0c, 4);
    sub_4BEBD0(fd, &slot_138->field_10, 4);
    sub_4BEBD0(fd, &slot_138->field_14, 4);
    sub_4BEBD0(fd, &slot_138->field_18, 4);
    sub_4BEBD0(fd, &slot_138->b_5e, 1);
    sub_4BEBD0(fd, &slot_138->b_5f, 1);
    sub_4BEBD0(fd, &slot_138->b_60, 1);
    sub_4BEBD0(fd, &slot_138->b_61, 1);
    sub_4BEBD0(fd, &slot_138->field_64, 4);
    sub_4BEBD0(fd, &slot_138->field_68, 4);
    sub_4BEBD0(fd, &slot_138->b_6c, 1);
    sub_4BEBD0(fd, &slot_138->b_6d, 1);
    sub_4BEBD0(fd, &slot_138->b_6e, 1);
    sub_4BEBD0(fd, &slot_138->b_6f, 1);
    sub_4BEBD0(fd, slot_138->name_70, 0x14);
    for (int k = 0; k < 9; k++) {
        sub_4BEBD0(fd, &slot_138->b_1c[k], 1);
        sub_4BEBD0(fd, &slot_138->f_28[k], 4);
        sub_4BEBD0(fd, &slot_138->b_4c[k], 1);
        sub_4BEBD0(fd, &slot_138->b_55[k], 1);
    }
    sub_4BEBD0(fd, &field_124, 4);
    sub_4BEBD0(fd, &b_13d, 1);
    sub_4BEBD0(fd, &b_13e, 1);
}

// 0x464240 — store the two forwarded args at +0x110/+0x114 and pass them to
// every record in the items table.
MATCH_FUNC(0x464240)
void T463320::M_464240(int a1, int a2)
{
    field_110 = a2;
    field_114 = a1;
    for (int i = 0; i < count_108; i++)
        items_10c[i]->M_462FD0(field_114, field_110);
}

// 0x4642A0 — copy the caller's string into this record's 0xff-byte name at
// +0x00 with VC6's inline strcpy (scan + rep movsd/movsb).
#pragma intrinsic(strcpy)
MATCH_FUNC(0x4642A0)
void T462C10::M_4642A0(char* src)
{
    strcpy(name_00, src);
}
#pragma function(strcpy)

// 0x4642D0 — select the progress record for campaign file `idx` of the
// shared table (+0x114, count +0x110), appending a fresh one (0x462E00)
// when none carries its name.
#pragma intrinsic(memcpy)
MATCH_FUNC(0x4642D0)
char T463320::M_4642D0(int idx)
{
#ifndef MATCHED_NATIVE   // the campaign table pointer is kept in int field_114
    if (idx < 0 || idx >= field_110 || ((T422860Table**)field_114)[idx] == 0)
        return 0;
    for (int i = 0; i < count_108; i++) {
        if (items_10c[i]->M_463180(((T422860Table**)field_114)[idx]->Name_4228E0())) {
            field_100 = i;
            return 1;
        }
    }
    T462C10** nb = (T462C10**)sub_5F8FF0(count_108 + 1, 4);
    if (items_10c)
        memcpy(nb, items_10c, count_108 * 4);
    sub_5F90B0(items_10c);
    items_10c = nb;
    items_10c[count_108] = new T462C10(((T422860Table**)field_114)[idx]);
    field_100 = count_108;
    count_108++;
#endif
    return 1;
}
#pragma function(memcpy)

// 0x464420 — index in the shared campaign table of the selected progress
// record's campaign, -1 when nothing matches.
MATCH_FUNC(0x464420)
int T463320::M_464420()
{
#ifndef MATCHED_NATIVE   // the campaign table pointer is kept in int field_114
    if (field_100 >= 0 && field_100 < count_108) {
        for (int i = 0; i < field_110; i++)
            if (items_10c[field_100]->M_463180(((T422860Table**)field_114)[i]->Name_4228E0()))
                return i;
    }
#endif
    return -1;
}

MATCH_FUNC(0x464290)
int S46GetBulk::Get_464290()
{
    return *(int*)((char*)this + 0x118);
}

class S46SetBulk {
public:
    void SetInt_464480(int v);
    void SetInt_46A9B0(int v);
    void SetInt_46A9C0(int v);
    void SetInt_46A9E0(int v);
    void SetInt_46AA00(int v);
    void SetInt_46AA50(int v);
    void SetInt_46AA70(int v);
    void SetInt_46AA90(int v);
    void SetInt_46AB60(int v);
};

MATCH_FUNC(0x464480)
void S46SetBulk::SetInt_464480(int v)
{
    *(int*)((char*)this + 0x104) = v;
}

class S440720 {
public:
    char pad_00[0x1c];
    int Get_440720();
};
MATCH_FUNC(0x440720)
int S440720::Get_440720()
{
    return *(int*)((char*)this + 0x1c);
}

// sub_45AEF0 (VA 0x45AEF0) - member: forwards three args through virtual slot
// 0x108 of the object at +0x188.
class T45AEF0 {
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
    virtual void Vat_108(int a, int b, int c);
};
class S45AEF0 {
public:
    char pad_00[0x188];
    T45AEF0* field_188;
    void M_45AEF0(int a, int b, int c);
};

MATCH_FUNC(0x45AEF0)
void S45AEF0::M_45AEF0(int a, int b, int c)
{
    if (field_188 != 0)
        field_188->Vat_108(a, b, c);
}

// sub_464490 (VA 0x464490) - member: tail-calls the entry at field_100 in the
// two tables 0x10c/0x114, -1 when the index is invalid or the flag slot is 0.
class S464490 {
public:
    char pad_00[0x100];
    int index_100;
    char pad_104[0x10c - 0x104];
    T462C10** arr_10c;
    char pad_110[0x114 - 0x110];
    int* flags_114;
    int M_464490();
    char M_4644C0(int a1, int a2);
    int M_464500(int a1, int a2);
    void M_464530();
    char M_464550(int a1);
    int M_464580();
};

MATCH_FUNC(0x464490)
int S464490::M_464490()
{
    int i = index_100;
    if (i <= -1)
        return -1;
    if (flags_114[i] == 0)
        return -1;
    return ((S46GetBulk*)arr_10c[i])->Get_463260();
}

MATCH_FUNC(0x4644C0)
char S464490::M_4644C0(int a1, int a2)
{
    int i = index_100;
    if (i > -1 && flags_114[i] != 0)
        return arr_10c[i]->M_463130(a1, a2);
    return 0;
}

MATCH_FUNC(0x464500)
int S464490::M_464500(int a1, int a2)
{
    int i = index_100;
    if (i > -1)
        return arr_10c[i]->M_4631D0(a1, a2);
    return 0;
}

MATCH_FUNC(0x464530)
void S464490::M_464530()
{
    int i = index_100;
    if (i > -1)
        arr_10c[i]->M_463270();
}

MATCH_FUNC(0x464550)
char S464490::M_464550(int a1)
{
    int i = index_100;
    if (i > -1)
        return arr_10c[i]->M_4632D0(a1);
    return 0;
}

// 0x464580 — tail-forward the selected record's 0x463300 string-table access,
// or -1 when no index is selected.
MATCH_FUNC(0x464580)
int S464490::M_464580()
{
    int i = index_100;
    if (i > -1)
        return arr_10c[i]->M_463300();
    return -1;
}

// 0x464D70 — copy the caller's name into the record selected by the index at
// +0x00; 0 when the index is invalid.
class S464D70 {
public:
    int index_00;                 // +0x00
    char pad_04[4];
    T462C10** array_08;           // +0x08
    char M_464D70(char* a1);
};

MATCH_FUNC(0x464D70)
char S464D70::M_464D70(char* a1)
{
    int i = index_00;
    if (i < 0)
        return 0;
    array_08[i]->M_4642A0(a1);
    return 1;
}

// 0x4647C0 — constructor body (returns this) of the record-table file: clear the header, copy the
// file name to +0x14, open it (0x4BE760, 0x8000), read the version tag and
// accept "1.0x" tags 0x652ACC/0x652A64/0x652A5C/0x652A54. Then read +0x118,
// +0x00 and the record count +0x04, allocate +0x08 (0x5F8FF0) and construct
// count 0x140-byte records (0x463320), logging through the empty 0x4378C0,
// and close the file (0x4BE860). A bad open/tag leaves {-1, 0, 0}.
extern int __cdecl sub_4BE760(char* name, int mode);
extern int __cdecl sub_4BE860(int fd, ...);
extern void __cdecl sub_4378C0(int a1, int a2, int a3, ...);
typedef void (__cdecl *Fn4378C0_3)(int a1, int a2, int a3);
extern int g_652acc;
struct S4647C0App {
    char pad_0000[0x160c];
    int f160c;                  // +0x160C log target
};
class T4647C0Rec {
public:
    char pad_000[0x140];
    T4647C0Rec(int fd, int a2, int a3, int version);
};
class T4647C0 {
public:
    int field_00;               // +0x000
    int count_04;               // +0x004
    T4647C0Rec** items_08;      // +0x008
    int field_0c;               // +0x00C
    int field_10;               // +0x010
    char name_14[0x104];        // +0x014
    int field_118;              // +0x118
    T4647C0* Init_4647C0(char* name);
};

#pragma intrinsic(strcpy)
MATCH_FUNC(0x4647C0)
T4647C0* T4647C0::Init_4647C0(char* name)
{
    int version;
    count_04 = 0;
    items_08 = 0;
    field_0c = 0;
    field_10 = 0;
    field_118 = 0;
    strcpy(name_14, name);
    int fd = sub_4BE760(name, 0x8000);
    if (fd > -1) {
        sub_4BE980(fd, &version, 4);
        if (version == g_652acc || version == g_652a64 || version == g_652a5c
            || version == g_652a54) {
            ((Fn4378C0_3)sub_4378C0)((*(S4647C0App**)ADDR(0x664520))->f160c, 5, 0x652aa4);
            sub_4BE980(fd, &field_118, 4);
            sub_4BE980(fd, &field_00, 4);
            sub_4BE980(fd, &count_04, 4);
            int i = 0;
            if (count_04 > 0) {
                items_08 = (T4647C0Rec**)sub_5F8FF0(count_04, 4);
                for (; i < count_04; i++)
                    items_08[i] = new T4647C0Rec(fd, field_10, field_0c, version);
                sub_4378C0((*(S4647C0App**)ADDR(0x664520))->f160c, 5, 0x652a84, i);
                sub_4BE860(fd);
            } else {
                items_08 = 0;
                sub_4BE860(fd);
            }
            return this;
        }
    }
    field_00 = -1;
    count_04 = 0;
    items_08 = 0;
    return this;
}
#pragma function(strcpy)

// ---- T464FD0 (profile list at app +0x1C): 0x464980..0x465070 ----
// Records are T463320 (0x140 bytes), campaign files are 0x20c-byte objects
// built by 0x422460 and released by the folded 0x462F00 body.
class T464AF0Cpn {
public:
    char pad_000[0x20c];
    T464AF0Cpn(char* fname);
};
class T464CA0Rec {
public:
    char pad_000[0x140];
    T464CA0Rec(char* name, int id, char** tables, int count);
};
typedef void (__cdecl *Fn4378C0_2)(int a1, int a2);
extern int __cdecl sub_4BE7E0(char* name, int flags, int mode);
extern void* __cdecl sub_5F8F60(int n);
typedef int (__cdecl *Sprintf1_464AF0)(char* buf, const char* fmt, char* a);
extern "C" int __cdecl sub_5FCE14_sprintf(char* buf, const char* fmt, ...);
struct Find_464AF0 {
    unsigned attrib;
    int time_create;
    int time_access;
    int time_write;
    unsigned size;
    char name[260];
};
extern "C" int __cdecl _findfirst(const char* spec, Find_464AF0* fd);
extern "C" int __cdecl _findnext(int h, Find_464AF0* fd);

// 0x464980 — save the list (when it has a file name) and release the
// campaign files and the records.
MATCH_FUNC(0x464980)
void T464FD0::Free_464980()
{
    if (name_14[0])
        Save_464A30(name_14);
    if (tables_10) {
        for (int i = 0; i < count_c; i++) {
            T462C10* p = (T462C10*)tables_10[i];
            if (p) {
                p->Free_462F00();
                sub_5F90B0(p);
            }
        }
        sub_5F90B0(tables_10);
        tables_10 = 0;
    }
    if (items_8) {
        for (int i = 0; i < count_4; i++) {
            T463320* p = (T463320*)items_8[i];
            if (p) {
                p->Free_463D60();
                sub_5F90B0(p);
            }
        }
        sub_5F90B0(items_8);
        items_8 = 0;
    }
}

// 0x464A30 — write the list file: "1.04" tag, next id, selection, count and
// every record (0x463DF0).
#pragma intrinsic(strcpy)
MATCH_FUNC(0x464A30)
void T464FD0::Save_464A30(char* name)
{
    ((Fn4378C0_2)sub_4378C0)(g_669558, 0x652ad4);
    strcpy(name_14, name);
    int fd = sub_4BE7E0(name, 0x8309, 0x180);
    if (fd != -1) {
        sub_4BEBD0(fd, &g_652a54, 4);
        sub_4BEBD0(fd, &field_118, 4);
        sub_4BEBD0(fd, &index_0, 4);
        sub_4BEBD0(fd, &count_4, 4);
        if (count_4 > 0)
            for (int i = 0; i < count_4; i++)
                ((T463320*)items_8[i])->Save_463DF0(fd);
        sub_4BE860(fd);
    }
}
#pragma function(strcpy)

// 0x464AF0 — rescan the campaign directory: count the matches, build one
// campaign file object per match and rebind every record to the new list.
MATCH_FUNC(0x464AF0)
void T464FD0::Scan_464AF0()
{
#ifndef MATCHED_NATIVE   // game object path field is an int
    if (tables_10) {
        for (int i = 0; i < count_c; i++) {
            T462C10* p = (T462C10*)tables_10[i];
            if (p) {
                p->Free_462F00();
                sub_5F90B0(p);
            }
        }
        sub_5F90B0(tables_10);
        tables_10 = 0;
    }
    Find_464AF0 fdata;
    char path[260];
    ((Sprintf1_464AF0)sub_5FCE14_sprintf)(path, (const char*)ADDR(0x652af4),
                                          (char*)g_6645c4->field_24 + 0xe49);
    int h = _findfirst(path, &fdata);
    count_c = 0;
    if (h != -1) {
        do {
            count_c++;
        } while (_findnext(h, &fdata) != -1);
    }
    if (count_c > 0) {
        tables_10 = (char**)sub_5F8FF0(count_c, 4);
        ((Sprintf1_464AF0)sub_5FCE14_sprintf)(path, (const char*)ADDR(0x652af4),
                                              (char*)g_6645c4->field_24 + 0xe49);
        h = _findfirst(path, &fdata);
        if (h != -1) {
            int i = 0;
            for (;;) {
                tables_10[i] = (char*)new T464AF0Cpn(fdata.name);
                if (_findnext(h, &fdata) == -1)
                    break;
                i++;
            }
        }
    } else
        tables_10 = 0;
    for (int j = 0; j < count_4; j++)
        ((T463320*)items_8[j])->M_464240((int)tables_10, count_c);
#endif
}

// 0x464CA0 — append a fresh record named `name` (next id, current campaign
// files) and select it.
#pragma intrinsic(memcpy)
MATCH_FUNC(0x464CA0)
char T464FD0::Add_464CA0(char* name)
{
#ifndef MATCHED_NATIVE   // record ctor (0x463AC0) is guest-only
    field_118++;
    char** nb = (char**)sub_5F8FF0(count_4 + 1, 4);
    memcpy(nb, items_8, count_4 * 4);
    sub_5F90B0(items_8);
    items_8 = nb;
    items_8[count_4] = (char*)new T464CA0Rec(name, field_118, tables_10, count_c);
    index_0 = count_4;
    count_4++;
#endif
    return 1;
}
#pragma function(memcpy)

MATCH_FUNC(0x464DB0)
char T464FD0::M_464DB0(int a1)
{
    int i = index_0;
    if (i < count_4 && i >= 0)
        return ((T463320*)items_8[i])->M_4642D0(a1);
    return 0;
}

MATCH_FUNC(0x464DE0)
char T464FD0::M_464DE0(int a1, int a2)
{
    int i = index_0;
    if (i >= 0 && i < count_4)
        return ((S464490*)items_8[i])->M_4644C0(a1, a2);
    return 0;
}

// 0x464E10 — copy every record name into a new string table at *out and
// report the selection.
MATCH_FUNC(0x464E10)
int T464FD0::Names_464E10(char*** out, int* sel)
{
    if (count_4 > 0) {
        *out = (char**)sub_5F8FF0(count_4, 4);
        for (int i = 0; i < count_4; i++)
            sub_499C40((int*)&(*out)[i], ((T43FAB0*)items_8[i])->Other_43FAB0());
        *sel = index_0;
    }
    return count_4;
}

// 0x464E80 — copy every campaign file name into a new string table at *out
// and report the selected record's campaign (0x464420).
MATCH_FUNC(0x464E80)
int T464FD0::Tables_464E80(char*** out, int* sel)
{
    if (count_c > 0) {
        *out = (char**)sub_5F8FF0(count_c, 4);
        for (int i = 0; i < count_c; i++)
            sub_499C40((int*)&(*out)[i], ((T422860Table*)tables_10[i])->Name_4228E0());
        int k = index_0;
        if (k < count_4 && k >= 0)
            *sel = ((T463320*)items_8[k])->M_464420();
    }
    return count_c;
}

MATCH_FUNC(0x464F00)
int T464FD0::M_464F00(int a1, int* sel)
{
    int i = index_0;
    if (i < count_4 && i >= 0) {
        *sel = ((S464490*)items_8[i])->M_464490();
        return ((S464490*)items_8[index_0])->M_464500(a1, (int)sel);
    }
    *sel = -1;
    return -1;
}

MATCH_FUNC(0x464F50)
int T464FD0::M_464F50()
{
    int i = index_0;
    if (i < count_4 && i >= 0)
        return ((S464490*)items_8[i])->M_464490();
    return -1;
}

MATCH_FUNC(0x464F70)
int T464FD0::M_464F70()
{
    int i = index_0;
    if (i < count_4 && i >= 0)
        return ((T463320*)items_8[i])->M_464420();
    return -1;
}

MATCH_FUNC(0x464F90)
int T464FD0::M_464F90()
{
    int i = index_0;
    if (i < count_4 && i >= 0)
        return ((T422860Table*)items_8[i])->Count_5AC760();
    return -1;
}

MATCH_FUNC(0x464FB0)
void T464FD0::M_464FB0(int v)
{
    int i = index_0;
    if (i < count_4 && i >= 0)
        ((S46SetBulk*)items_8[i])->SetInt_464480(v);
}

MATCH_FUNC(0x465010)
void T464FD0::M_465010()
{
    int i = index_0;
    if (i < count_4 && i >= 0)
        ((S464490*)items_8[i])->M_464530();
    Save_464A30(name_14);
}

MATCH_FUNC(0x465040)
char T464FD0::M_465040(int a1)
{
    int i = index_0;
    if (i < count_4 && i >= 0)
        return ((S464490*)items_8[i])->M_464550(a1);
    return 0;
}

MATCH_FUNC(0x465070)
int T464FD0::M_465070()
{
    int i = index_0;
    if (i < count_4 && i >= 0)
        return ((S464490*)items_8[i])->M_464580();
    return -1;
}

// 0x465090 — delete record `idx` (0x463D60 + free), close the gap in +0x08
// and pull the current index back when it pointed past the new end.
MATCH_FUNC(0x465090)
void T464FD0::Remove_465090(int idx)
{
    if (idx >= 0 && idx < count_4) {
        T463320* it = (T463320*)items_8[idx];
        if (it) {
            it->Free_463D60();
            sub_5F90B0(it);
        }
        for (int i = idx; i < count_4 - 1; i++)
            items_8[i] = items_8[i + 1];
        count_4--;
        if (index_0 == count_4)
            index_0 = count_4 - 1;
    }
}

// 0x465140 — apply the current record's game settings (0x464720); with no
// record, apply a default 0x84-byte settings block through the game object
// (0x5BAB10) while keeping its two bytes 0x5BB140/0x5BB150.
class T465140Rec {
public:
    void M_464720();
};
MATCH_FUNC(0x465140)
void T464FD0::Apply_465140()
{
    ((Fn4378C0_4)sub_4378C0)((*(S4647C0App**)ADDR(0x664520))->f160c, 5, 0x652afc, index_0);
    if (index_0 == -1) {
        T463320Slot* s = (T463320Slot*)sub_5F8F60(0x84);
        s->field_00 = 1;
        s->field_04 = 0xd;
        s->field_08 = 0;
        s->field_0c = 1;
        s->field_10 = 1;
        s->field_14 = 0;
        s->field_18 = 0;
        s->b_5e = 1;
        s->b_5f = 0;
        s->b_60 = 0;
        s->b_61 = 0;
        s->field_64 = 0;
        s->field_68 = 0;
        s->b_6c = 0;
        s->b_6d = 0;
        s->b_6e = 0;
        s->b_6f = 0x4b;
        s->name_70[0] = 0;
        for (int i = 0; i < 9; i++) {
            s->b_1c[i] = 0x1e;
            s->f_28[i] = 0x1e;
            s->b_4c[i] = i + 1;
            s->b_55[i] = 0;
        }
        unsigned char b1 = g_6645c4->Get_5BB140();
        unsigned char b2 = g_6645c4->Get_5BB150();
        g_6645c4->M_5BAB10((int)s);
        g_6645c4->SetByte_5BB1E0(b1);
        g_6645c4->SetByte_5BB1F0(b2);
        sub_5F90B0(s);
        return;
    }
    ((T465140Rec*)items_8[index_0])->M_464720();
}

// 0x465100 — dispatch through the array at +8 using the index at +0.
class T4645A0 {
public:
    void Other_4645A0();
};
class S465100 {
public:
    int index_00;                 // +0
    char pad_04[4];
    T4645A0** array_08;           // +8
    void M_465100();
};
MATCH_FUNC(0x465100)
void S465100::M_465100()
{
    this->array_08[this->index_00]->Other_4645A0();
}

// 0x465110 — dispatch through the array at +8 using the index at +0.
class T464610 {
public:
    void Other_464610();
};
class S465110 {
public:
    int index_00;                 // +0
    char pad_04[4];
    T464610** array_08;           // +8
    void M_465110();
};
MATCH_FUNC(0x465110)
void S465110::M_465110()
{
    this->array_08[this->index_00]->Other_464610();
}

// 0x465120 — dispatch unless the index is -1.
class T4646D0 {
public:
    void Other_4646D0();
};
class S465120 {
public:
    int index_00;                 // +0
    char pad_04[4];
    T4646D0** array_08;           // +8
    void M_465120();
};
MATCH_FUNC(0x465120)
void S465120::M_465120()
{
    if (this->index_00 == -1)
        return;
    this->array_08[this->index_00]->Other_4646D0();
}

// Scalar deleting destructor wrappers.

class Td45a5e0 {
public:
    void Other_45a5e0();
};
class Sd45A5C0 {
public:
    Sd45A5C0* D_45A5C0(int flags);
};
MATCH_FUNC(0x45A5C0)
Sd45A5C0* Sd45A5C0::D_45A5C0(int flags)
{
    ((Td45a5e0*)this)->Other_45a5e0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

class Td41a150 {
public:
    void Other_41a150();
};
class Sd45D0F0 {
public:
    Sd45D0F0* D_45D0F0(int flags);
};
MATCH_FUNC(0x45D0F0)
Sd45D0F0* Sd45D0F0::D_45D0F0(int flags)
{
    ((Td41a150*)this)->Other_41a150();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x45B520 — conditional one-argument thiscall on the field at +0x188.
class Tc4BD7A0 {
public:
    void Other_4BD7A0(int a1);
};
class Sc45B520 {
public:
    char pad_00[0x188];
    Tc4BD7A0* field_188;          // +0x188
    void M_45B520(int a1);
};
MATCH_FUNC(0x45B520)
void Sc45B520::M_45B520(int a1)
{
    if (this->field_188)
        this->field_188->Other_4BD7A0(a1);
}
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);


#ifndef MATCHED_NATIVE
// 0x440760 — stdcall combat estimate between two unit-id lists (called from
// the AI at 0x581BA9): for each side, total hit points of the other side over
// the summed damage rate (unit +0x120 attack value / target +0x11C, or 0.1*hp
// when the attacker's AI +0xC0 check passes); FLT_MAX when nothing hits.
// Local views: unit AI object (+0x6C via 0x52BDA0), unit, world lookup.
class T440760AI {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void
    s04(); virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08();
    virtual void s09(); virtual void s0A(); virtual void s0B(); virtual void s0C(); virtual void
    s0D(); virtual void s0E(); virtual void s0F(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void
    s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s1A();
    virtual void s1B(); virtual void s1C(); virtual void s1D(); virtual void s1E(); virtual void
    s1F(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void
    s28(); virtual void s29(); virtual void s2A(); virtual void s2B(); virtual void s2C();
    virtual void s2D(); virtual void s2E(); virtual void s2F();
    virtual int Check_C0(int player, int a2);   // +0xC0
};
class T440760Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void
    s04(); virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08();
    virtual void s09(); virtual void s0A(); virtual void s0B(); virtual void s0C(); virtual void
    s0D(); virtual void s0E(); virtual void s0F(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void
    s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s1A();
    virtual void s1B(); virtual void s1C(); virtual void s1D(); virtual void s1E(); virtual void
    s1F(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void
    s28(); virtual void s29(); virtual void s2A(); virtual void s2B(); virtual void s2C();
    virtual void s2D(); virtual void s2E(); virtual void s2F(); virtual void s30(); virtual void
    s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void
    s3A(); virtual void s3B(); virtual void s3C(); virtual void s3D(); virtual void s3E();
    virtual void s3F(); virtual void s40(); virtual void s41(); virtual void s42(); virtual void
    s43(); virtual void s44(); virtual void s45(); virtual void s46();
    virtual float Get_11C();                    // +0x11C
    virtual float Get_120(T440760Unit* other);  // +0x120
    int field_04;                 // +0x04 owning player
    char pad_08[0x30 - 0x08];
    float field_30;               // +0x30 hit points
    T440760AI* AI_52BDA0();       // 0x52BDA0: returns +0x6C
};
class T440760World {
public:
    T440760Unit* Find_5EA420(int id);
};
class T440760Game {
public:
    char pad_000[0x41C];
    T440760World* world_41c;      // +0x41C
};

MATCH_FUNC(0x440760)
void __stdcall sub_440760(int* idsA, int nA, int* idsB, int nB, float* outA, float* outB)
{
    int i;
    int j;
    if (idsA == 0 || nA <= 0 || idsB == 0 || nB <= 0) {
        *outB = 3.4028235e38f;
        *outA = 3.4028235e38f;
        return;
    }
    float sumA = 0.0f;
    float hpB = 0.0f;
    for (i = 0; i < nB; i++) {
        T440760World* wi = ((T440760Game*)g_6645c4)->world_41c;
        T440760Unit* b = wi->Find_5EA420(idsB[i]);
        if (b == 0)
            continue;
        hpB += b->field_30;
        for (j = 0; j < nA; j++) {
            T440760World* wj = ((T440760Game*)g_6645c4)->world_41c;
            T440760Unit* a = wj->Find_5EA420(idsA[j]);
            if (a == 0 || a->AI_52BDA0() == 0)
                continue;
            float t = b->Get_120(a);
            if (t <= 1e-7f) {
                if (a->AI_52BDA0()->Check_C0(b->field_04, 0) == 1)
                    sumA += b->field_30 * 0.1f;
            } else
                sumA += t / a->Get_11C();
        }
    }
    if (sumA < 1e-7f)
        *outA = 3.4028235e38f;
    else
        *outA = hpB / sumA;
    float sumB = 0.0f;
    float hpA = 0.0f;
    for (i = 0; i < nA; i++) {
        T440760World* wi = ((T440760Game*)g_6645c4)->world_41c;
        T440760Unit* b = wi->Find_5EA420(idsA[i]);
        if (b == 0)
            continue;
        hpA += b->field_30;
        for (j = 0; j < nB; j++) {
            T440760World* wj = ((T440760Game*)g_6645c4)->world_41c;
            T440760Unit* a = wj->Find_5EA420(idsB[j]);
            if (a == 0 || a->AI_52BDA0() == 0)
                continue;
            float t = b->Get_120(a);
            if (t <= 1e-7f) {
                if (a->AI_52BDA0()->Check_C0(b->field_04, 0) == 1)
                    sumB += b->field_30 * 0.1f;
            } else
                sumB += t / a->Get_11C();
        }
    }
    if (sumB < 1e-7f)
        *outB = 3.4028235e38f;
    else
        *outB = hpA / sumB;
}
#endif

// 0x440A20 — growable pointer array: reallocate the +0x00 table to hold n
// entries (or 32 more than now when n only just outgrows it), keeping the
// old entries. Returns 0 when the allocation fails.
// WIP: only diff is a register swap (original: count in ebx, new table in edi;
// ours the reverse). Tried ternary/||/&&/nested-if forms, reassigning n, local
// declaration orders, while loop, operator new, delete[], swapped loop tests.
class S440A20 {
public:
    void** data_00;               // +0x00
    int count_04;                 // +0x04
    int pad_08;
    int cap_0c;                   // +0x0C
    int Grow_440A20(int n);
};
// Bucket RA-CS (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// w3 sweep (all still c->edi, p->ebx; the store order follows the registers):
// permute safe/--types/--loose, single-def `if (n < cap || (c = cap+32) <= n)
// c = n;`, dead `p = 0`/`c = 0` initialisers, `p != 0` return, operator new.
WIP_FUNC(0x440A20)
int S440A20::Grow_440A20(int n)
{
    int c;
    if (n >= cap_0c) {
        c = cap_0c + 32;
        if (c <= n)
            c = n;
    } else
        c = n;
    void** p = new void*[c];
    if (p == 0)
        return 0;
    for (int i = 0; i < cap_0c && i < c; i++)
        p[i] = data_00[i];
    delete data_00;
    data_00 = p;
    cap_0c = c;
    return 1;
}

extern void __cdecl Hook_4378C0(void* a1, int a2, void* a3);
void __cdecl Hook_4378C0_2Arg(void* a1, int a2)
{
    Hook_4378C0(a1, a2, 0);
}
