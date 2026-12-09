// C_vt61D4E4 — bodies moved out of free_app.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td40eac0 {
public:
    void Other_40eac0();
};
class Sd40EA00 {
public:
    Sd40EA00* D_40EA00(int flags);
};
#ifndef MATCHED_NATIVE
// 0x40E8D0 — rule-system constructor (vtable 0x61D4E4): rule-table base
// 0x40D830(a1..a4), the global name table (+0x34, 0x52C6B0(0x3F5)) and the
// rule header (+0x44, 0x411900) as members, a4 per-context table slots
// (+0x3C), then the parser state of C_cluster_40F0C0 cleared.
#include <string.h>
class B40E8D0 {
public:
    B40E8D0(short a1, short a2, short a3, short a4);   // 0x40D830
    ~B40E8D0();
    virtual void V0();
    char pad_04[0x34 - 4];
};
class S40E8D0Tab {
public:
    S40E8D0Tab(int n);            // 0x52C6B0
    ~S40E8D0Tab();
    int f0, f4;
};
class S40E8D0Rule {
public:
    S40E8D0Rule();                // 0x411900
    ~S40E8D0Rule();
    int f0, f4, f8, fc;
};
class T_40E8D0 : public B40E8D0 {
public:
    S40E8D0Tab syms;              // +0x34
    void** symtabs;               // +0x3C
    int depth;                    // +0x40
    S40E8D0Rule rule;             // +0x44
    char nodes[0x180];            // +0x54
    int field_1D4;                // +0x1D4
    int field_1D8;                // +0x1D8
    int field_1DC;                // +0x1DC
    int field_1E0;                // +0x1E0
    int state;                    // +0x1E4
    char token[0x100];            // +0x1E8
    char* tokp;                   // +0x2E8
    void* file;                   // +0x2EC
    char line[0x100];             // +0x2F0
    char* cur;                    // +0x3F0
    const char* name_3f4;         // +0x3F4
    int line_no;                  // +0x3F8
    int field_3FC;                // +0x3FC
    int inc_depth;                // +0x400
    char inc[0xAA0];              // +0x404
    int field_EA4;                // +0xEA4
    int cond_stack[0x32];         // +0xEA8
    void* fn_F70;                 // +0xF70

    T_40E8D0(short a1, short a2, short a3, short a4);
};
#pragma intrinsic(memset)
MATCH_FUNC(0x40E8D0)
T_40E8D0::T_40E8D0(short a1, short a2, short a3, short a4)
    : B40E8D0(a1, a2, a3, a4), syms(0x3f5)
{
    int i;
    symtabs = (void**)operator new(a4 * 4);
    for (i = 0; i < a4; i++)
        symtabs[i] = 0;
    cur = line;
    line[0] = 0;
    depth = 0;
    field_1D4 = -1;
    field_1D8 = 0;
    field_1DC = 0;
    field_1E0 = 1;
    state = 0;
    token[0] = 0;
    tokp = 0;
    file = 0;
    name_3f4 = 0;
    line_no = 0;
    field_3FC = 0;
    inc_depth = 0;
    field_EA4 = 0;
    fn_F70 = 0;
    memset(inc, 0, sizeof(inc));
    memset(cond_stack, 0, sizeof(cond_stack));
}
#pragma function(memset)
#endif

MATCH_FUNC(0x40EA00)
Sd40EA00* Sd40EA00::D_40EA00(int flags)
{
    ((Td40eac0*)this)->Other_40eac0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x40EA20 / 0x40EAC0 — load ctor (rule-table base 0x40DA00(fd)) and dtor of
// the rule system: per-context symbol tables at +0x3C (count at +0x1C).
class B40EA20 {
public:
    B40EA20(int fd);              // 0x40DA00
    ~B40EA20();                   // 0x40DD20
    virtual void V0();
    char pad_04[0x1c - 4];
    short count_1c;               // +0x1C
    char pad_1e[0x34 - 0x1e];
};
#define T40EA20_FIELDS \
    S40E8D0Tab syms;              /* +0x34 */ \
    S40E8D0Tab** symtabs;         /* +0x3C */ \
    int depth;                    /* +0x40 */ \
    S40E8D0Rule rule;             /* +0x44 */ \
    char pad_54[0x2e8 - 0x54]; \
    char* tokp;                   /* +0x2E8 */ \
    void* file;                   /* +0x2EC */ \
    char line[0x100];             /* +0x2F0 */ \
    char* cur;                    /* +0x3F0 */ \
    const char* name_3f4;         /* +0x3F4 */ \
    int line_no;                  /* +0x3F8 */ \
    int field_3FC;                /* +0x3FC */ \
    char pad_400[0xf70 - 0x400]; \
    void* fn_F70;                 /* +0xF70 */
class T_40EA20 : public B40EA20 {
public:
    T40EA20_FIELDS
    T_40EA20(int fd);
};
MATCH_FUNC(0x40EA20)
T_40EA20::T_40EA20(int fd) : B40EA20(fd), syms(0x3f5)
{
    symtabs = (S40E8D0Tab**)operator new(count_1c * 4);
    for (int i = 0; i < count_1c; i++)
        symtabs[i] = 0;
}
class T_40EAC0 : public B40EA20 {
public:
    T40EA20_FIELDS
    ~T_40EAC0();
};
MATCH_FUNC(0x40EAC0)
T_40EAC0::~T_40EAC0()
{
    for (int i = 0; i < count_1c; i++) {
        S40E8D0Tab* t = symtabs[i];
        if (t)
            delete t;
    }
    if (symtabs)
        operator delete(symtabs);
    tokp = 0;
    file = 0;
    cur = 0;
    name_3f4 = 0;
    field_3FC = 0;
    fn_F70 = 0;
}
#endif

// 0x40EB90 — forward to the rule-table base 0x40DE50 (caller 0x5C92D0 runs it
// on the world's +0x1F8 rule system).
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
