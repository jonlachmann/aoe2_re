#include "S4CGetBulk.hpp"

// 0x499C40 — replace `*p` with a heap copy of s (freeing the old string).
extern void __cdecl sub_499C40(char** p, char* s);
// 0x499BC0 — append s to the existing string *p while preserving it.
extern void __cdecl sub_499BC0(char** p, char* old, char* s);

// 0x4CE380 — copy s into the +0x1050 owned string; a null s writes an empty
// string through the existing buffer (no allocation).
#pragma intrinsic(strcpy)
MATCH_FUNC(0x4CE380)
void S4CGetBulk::M_4CE380(char* s)
{
    if (s != 0)
        strcpy(str_1050, s);
    else
        *str_1050 = 0;
}
#pragma function(strcpy)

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

// 0x4CE680 — the first +0x1050 owned-string pointer.
MATCH_FUNC(0x4CE680)
int S4CGetBulk::Get_4CE680()
{
    return *(int*)((char*)this + 0x1050);
}

// 0x4CE690 — the second +0x1054 owned-string pointer.
MATCH_FUNC(0x4CE690)
int S4CGetBulk::Get_4CE690()
{
    return *(int*)((char*)this + 0x1054);
}

// 0x4CE6A0 — the first inline path buffer at +0x156c.
MATCH_FUNC(0x4CE6A0)
char* S4CGetBulk::Get_4CE6A0()
{
    return (char*)this + 0x156c;
}

// 0x4CE6B0 — the second inline path buffer at +0x164c.
MATCH_FUNC(0x4CE6B0)
char* S4CGetBulk::Get_4CE6B0()
{
    return (char*)this + 0x164c;
}

// 0x4CE6C0 — the third inline path buffer at +0x172c.
MATCH_FUNC(0x4CE6C0)
char* S4CGetBulk::Get_4CE6C0()
{
    return (char*)this + 0x172c;
}

// 0x4CE6D0 — the fourth inline path buffer at +0x180c.
MATCH_FUNC(0x4CE6D0)
char* S4CGetBulk::Get_4CE6D0()
{
    return (char*)this + 0x180c;
}

extern float g_623e70;

MATCH_FUNC(0x4CEAD0)
float Get_4CEAD0()
{
    return g_623e70;
}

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

class S4CF6F0 {
public:
    char pad_00[0xc];
    char Get_4CF6F0();
};
MATCH_FUNC(0x4CF6F0)
char S4CF6F0::Get_4CF6F0()
{
    return *(char*)((char*)this + 0xc);
}

// 0x4CF700 — set the +0x1054 owned string: an existing value is appended to,
// otherwise a fresh heap copy replaces it. The address of the field is passed.
MATCH_FUNC(0x4CF700)
void S4CGetBulk::M_4CF700(char* s)
{
    if (str_1054 == 0)
        sub_499C40(&str_1054, s);
    else
        sub_499BC0(&str_1054, str_1054, s);
}

// 0x4CFAC0 — copy a1 into the +0x00 name buffer, clear +0x104/+0x108.
class Sc4CFAC0 {
public:
    char name_00[0x104];          // +0x00
    int field_104;                // +0x104
    int field_108;                // +0x108
    char* M_4CFAC0(char* a1);
};
#pragma intrinsic(strcpy)
MATCH_FUNC(0x4CFAC0)
char* Sc4CFAC0::M_4CFAC0(char* a1)
{
    strcpy(name_00, a1);
    field_104 = 0;
    field_108 = 0;
    return (char*)this;
}
#pragma function(strcpy)

