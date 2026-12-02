// C_cluster_4A6990 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// sub_4A6A30 (VA 0x4A6A30) - member: last node of the +4 list (0 when empty).
// The object is itself the list's head node, so the walk starts at `this`.
class S4A6A30 {
public:
    char pad_00[4];
    S4A6A30* list_4;
    S4A6A30* M_4A6A30();
};

// sub_4A6B50 (VA 0x4A6B50, 0x11 bytes) - member: stores two args at +4/+8.
class S4A6B50 {
public:
    void M_4A6B50(int a, int b);
};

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

MATCH_FUNC(0x4A6B50)
void S4A6B50::M_4A6B50(int a, int b)
{
    int* f = (int*)this;
    f[4 / 4] = a;
    f[8 / 4] = b;
}
MATCH_FUNC(0x4A6B70)
int S4A6B70::M_4A6B70()
{
    int result = ((T4A6990*)this)->Other_4A6990();
    field_1c = 6;
    return result;
}
