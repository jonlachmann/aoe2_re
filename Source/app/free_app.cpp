// free_app — app-region free functions migrated from Source/simple.
// Sections keep their per-file order so shared class declarations stay ahead
// of every body in the same file. Preambles are carried only when the file's
// first marker lives in another module.
#include "Function.hpp"
#include "matched_mem.h"
#include "app/C_vt61DF78.hpp"   // basegame object at 0x6645C4

// Batch 18: verified leaf helpers promoted into readable classes.
// Each body starts from Source/autopilot/auto_*.c and is checked byte-for-byte
// against the reference executable with Scripts/match.py.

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

#pragma intrinsic(memset, strcpy)

// 0x4116E0 / 0x411760 — 0x1C8-byte record the unit AI loads on the stack
// (50 8-byte slots, two ids, a point, five ids, flags). Constructor: ids
// and the point (ctor 0x4BD7C0) as member initialisers, then the defaults.
void __cdecl sub_4BE980(int fd, char* buf, int n);   // read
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
