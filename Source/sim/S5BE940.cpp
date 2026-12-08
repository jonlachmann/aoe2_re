// S5BE940 — scenario trigger effect (methods 0x5BE8D0..0x5BEC40), moved out
// of free_sim.cpp. Layout and notes: sim/S5BE940.hpp.
#include "Function.hpp"
#include "sim/S5BE940.hpp"

extern void __cdecl sub_5F90B0(void* p);                 // free
extern void __cdecl sub_499C40(void** dst, char* src);   // replace heap string

extern double g_65dcf8;                                   // scenario file version
extern void __cdecl sub_4BE980(int fd, void* p, int n);    // read
extern void __cdecl sub_4BEBD0(int fd, void* p, int n);    // write
extern void* __cdecl sub_5F8F60(int size);                 // operator new
extern void* __cdecl sub_5F8FF0(unsigned int num, int size); // calloc

// 0x5BDDB0 — ctor: field table, +0x08, no type / texts / units, fields -1.
MATCH_FUNC(0x5BDDB0)
S5BE940* S5BE940::Init_5BDDB0(int** table, int a2)
{
    array_0 = (S5BEItem**)table;
    field_4 = 0;
    field_6c = 0;
    field_70 = 0;
    field_8 = a2;
    field_68 = 0;
    for (int i = 0; i < 0x17; i++)
        ((int*)this)[3 + i] = -1;
    return this;
}

#ifndef MATCHED_NATIVE   // guest file I/O / heap
// 0x5BDDF0 — load ctor: type, fields (16 before version 1.0+, else counted),
// the two texts and the unit list (one id before version 1.1).
MATCH_FUNC(0x5BDDF0)
S5BE940* S5BE940::Load_5BDDF0(int fd, int** table, int a3)
{
    array_0 = (S5BEItem**)table;
    field_8 = a3;
    field_4 = 0;
    field_6c = 0;
    field_70 = 0;
    for (int i = 0; i < 0x17; i++)
        ((int*)this)[3 + i] = -1;
    sub_4BE980(fd, &field_4, 4);
    if (g_65dcf8 <= 1.0) {
        sub_4BE980(fd, (int*)this + 3, 0x40);
    } else {
        int n;
        sub_4BE980(fd, &n, 4);
        sub_4BE980(fd, (int*)this + 3, n * 4);
        for (; n < 0x17; n++)
            ((int*)this)[3 + n] = -1;
    }
    field_68 = 0;
    int len;
    sub_4BE980(fd, &len, 4);
    if (len > 0) {
        field_6c = (int)sub_5F8FF0(1, len);
        sub_4BE980(fd, (void*)field_6c, len);
    }
    sub_4BE980(fd, &len, 4);
    if (len > 0) {
        field_70 = (int)sub_5F8FF0(1, len);
        sub_4BE980(fd, (void*)field_70, len);
    }
    if (g_65dcf8 <= 1.1f) {
        if (field_1c > -1) {
            AddUnit_5BEA60(field_1c);
            field_1c = 1;
        }
    } else if (field_1c > 0) {
        field_68 = (int)sub_5F8F60(field_1c * 4);
        sub_4BE980(fd, (void*)field_68, field_1c * 4);
    }
    return this;
}

// 0x5BDF70 — free the two texts and the unit list.
MATCH_FUNC(0x5BDF70)
void S5BE940::Free_5BDF70()
{
    if (field_70)
        sub_5F90B0((void*)field_70);
    if (field_6c)
        sub_5F90B0((void*)field_6c);
    if (field_68)
        sub_5F90B0((void*)field_68);
}

// 0x5BDFB0 — save: type, field count 23 + fields, the texts (length incl.
// NUL, 0 = none) and the unit list.
// WIP: only the frame differs: VC6 puts n in fd's (enregistered) param
// home; the original gives it its own slot (push ecx). Tried 3 locals (8 bytes).
WIP_FUNC(0x5BDFB0)
void S5BE940::Save_5BDFB0(int fd)
{
    int n;
    sub_4BEBD0(fd, &field_4, 4);
    n = 0x17;
    sub_4BEBD0(fd, &n, 4);
    sub_4BEBD0(fd, (int*)this + 3, 0x5c);
    if (field_6c)
        n = strlen((char*)field_6c) + 1;
    else
        n = 0;
    sub_4BEBD0(fd, &n, 4);
    if (n > 0)
        sub_4BEBD0(fd, (void*)field_6c, n);
    if (field_70)
        n = strlen((char*)field_70) + 1;
    else
        n = 0;
    sub_4BEBD0(fd, &n, 4);
    if (n > 0)
        sub_4BEBD0(fd, (void*)field_70, n);
    if (field_68)
        sub_4BEBD0(fd, (void*)field_68, field_1c * 4);
}
#endif

// 0x5BE880 — reset: no type, all 23 int fields -1, free the two strings.
MATCH_FUNC(0x5BE880)
void S5BE940::Reset_5BE880()
{
    field_4 = 0;
    for (int i = 0; i < 0x17; i++)
        ((int*)this)[3 + i] = -1;
    if (field_6c) {
        sub_5F90B0((void*)field_6c);
        field_6c = 0;
    }
    if (field_70) {
        sub_5F90B0((void*)field_70);
        field_70 = 0;
    }
    Clear_5BEA30();
}

MATCH_FUNC(0x5BE8D0)
void S5BE940::SetIndex_5BE8D0(int index)
{
    field_4 = index;
}

// 0x5BE8E0 — set int field index when the effect type uses it (the
// location / area / trigger / text slots have their own setters).
MATCH_FUNC(0x5BE8E0)
bool S5BE940::SetField_5BE8E0(int index, int v)
{
    S5BEItem* item = array_0[field_4];
    if (((unsigned char*)item)[index] == 0 || index == 4 || index == 0xe || index == 0xf
        || index == 0x10 || index == 0x11 || index == 0x12 || index == 0x13 || index == 0xb
        || index == 0xa)
        return false;
    ((int*)this)[(0xc / 4) + index] = v;
    return true;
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

// 0x5BE9B0 / 0x5BE9F0 — set the message / sound text (+0x6C / +0x70) and
// its id (+0x34 / +0x38) when the type uses it.
MATCH_FUNC(0x5BE9B0)
bool S5BE940::SetText_5BE9B0(char* s, int v)
{
    S5BEItem* item = array_0[field_4];
    if (item->flag_a == 0)
        return false;
    sub_499C40((void**)&field_6c, s);
    field_34 = v;
    return true;
}

MATCH_FUNC(0x5BE9F0)
bool S5BE940::SetText2_5BE9F0(char* s, int v)
{
    S5BEItem* item = array_0[field_4];
    if (item->flag_b == 0)
        return false;
    sub_499C40((void**)&field_70, s);
    field_38 = v;
    return true;
}

// 0x5BEA30 — free the +0x68 unit list and reset its count (+0x1C = -1).
MATCH_FUNC(0x5BEA30)
void S5BE940::Clear_5BEA30()
{
    if (field_68)
        sub_5F90B0((void*)field_68);
    field_68 = 0;
    field_1c = -1;
}

// 0x5BEA60 — append a unit id (must exist in the world) to the +0x68 list.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
class T5BEA60World { public: void* GetObject_5EA420(int id); };
static inline T5BEA60World* W_5BEA60() { return (T5BEA60World*)g_6645c4->field_41c; }
MATCH_FUNC(0x5BEA60)
char S5BE940::AddUnit_5BEA60(int id)
{
    if (array_0[field_4]->flag_4 == 0)
        return 0;
    if (!W_5BEA60()->GetObject_5EA420(id))
        return 0;
    int n;
    if (field_1c < 1)
        n = 1;
    else
        n = field_1c + 1;
    int* a = (int*)sub_5F8F60(n * 4);
    if (field_68) {
        memcpy(a, (void*)field_68, field_1c * 4);
        sub_5F90B0((void*)field_68);
    }
    a[n - 1] = id;
    field_1c = n;
    field_68 = (int)a;
    return 1;
}
#endif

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
