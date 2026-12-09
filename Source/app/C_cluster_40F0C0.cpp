#include "C_cluster_40F0C0.hpp"

#ifndef MATCHED_NATIVE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// The original calls the CRT function (0x5FD0A0), not the <ctype.h> macro.
extern "C" int isdigit(int);
extern "C" int isalpha(int);
#endif

// Recursive rule-condition evaluator: node kind 3 calls the operator, id 0
// is NOT of the next subtree, ids 1..6 are AND/XOR/OR/NOR/XNOR/NAND of two.
MATCH_FUNC(0x40E710)
int C_cluster_40F0C0::Eval_40E710(C_cluster_40F0C0_RuleNodes* r, int* idx)
{
    C_cluster_40F0C0_Node* n = &r->nodes[(*idx)++];
    if (n->kind == 3)
        return ops[n->id].Call_410710(n->arg[0], n->arg[1], n->arg[2], n->arg[3]);
    if (n->id == 0)
        return Eval_40E710(r, idx) == 0;
    int a = Eval_40E710(r, idx);
    int b = Eval_40E710(r, idx);
    switch (n->id) {
    case 1: return a && b;
    case 2: return (a && !b) || (!a && b);
    case 3: return a || b;
    case 4: return !a && !b;
    case 5: return (a && b) || (!a && !b);
    case 6: return !a || !b;
    }
    return 0;
}

// Evaluate every condition node of the rule (stop on the first false), then
// run its action nodes through the 12-byte action table at +0x18.
MATCH_FUNC(0x40E830)
int C_cluster_40F0C0::Fire_40E830(C_cluster_40F0C0_RuleNodes* r)
{
#ifndef MATCHED_NATIVE
    int i = 0;
    while (i < r->lhs_end) {
        if (!Eval_40E710(r, &i))
            return 0;
    }
    for (i = r->lhs_end; i < r->rhs_end; i++) {
        C_cluster_40F0C0_Node* n = &r->nodes[i];
        ops2[n->id].Call_409EC0(n->arg[0], n->arg[1], n->arg[2], n->arg[3]);
    }
    return 1;
#else
    return 0;
#endif
}

// 0x410680 — default-construct one 24-byte operator descriptor (all zero).
MATCH_FUNC(0x410680)
C_cluster_40F0C0_Op* C_cluster_40F0C0_Op::Init_410680()
{
    int zero = 0;
    *(int*)((char*)this) = zero;
    *(int*)((char*)this + 4) = zero;
    *(int*)((char*)this + 8) = zero;
    *(unsigned char*)((char*)this + 0xc) = zero;
    *(int*)((char*)this + 0x10) = zero;
    *(unsigned char*)((char*)this + 0x14) = zero;
    *(unsigned char*)((char*)this + 0x15) = zero;
    *(unsigned char*)((char*)this + 0x16) = zero;
    *(unsigned char*)((char*)this + 0x17) = zero;
    return this;
}

// 0x4106A0 — drop the operator function.
MATCH_FUNC(0x4106A0)
void C_cluster_40F0C0_Op::Clear_4106A0()
{
    *(int*)((char*)this + 0x10) = 0x0;
}

// 0x4106B0 — fill one 24-byte operator descriptor.
MATCH_FUNC(0x4106B0)
void C_cluster_40F0C0_Op::Init_4106B0(int kind, unsigned char argc, int (*fn)(int, int, int, int),
                                      unsigned char a, unsigned char b, unsigned char c, unsigned char d)
{
    kind_00 = kind;
    valid_04 = 0;
    value_08 = 0;
    argc_0c = argc;
    fn_10 = fn;
    t_14 = a;
    t_15 = b;
    t_16 = c;
    t_17 = d;
}

// 0x4106F0 — kind 3: refresh the +0x08 value through the +0x10 member
// function pointer (caller 0x40E2B0 walks the +0x10 operator array). Kept on
// its S4106F0 view: the original calls fn_10 as a thiscall member pointer.
class S4106F0 {
public:
    int state_0;              // +0x00
    char pad_04[0x08 - 0x04];
    int field_8;              // +0x08
    char pad_0C[0x10 - 0x0C];
    int (S4106F0::*fn_10)();  // +0x10

    void M_4106F0();
};
MATCH_FUNC(0x4106F0)
void S4106F0::M_4106F0()
{
#ifndef MATCHED_NATIVE
    if (state_0 == 3)
        field_8 = (this->*fn_10)();
#endif
}

// 0x410700 — kind 2: drop the memoized result.
MATCH_FUNC(0x410700)
void C_cluster_40F0C0_Op::Reset_410700()
{
    if (this->kind_00 == 2)
        this->valid_04 = 0;
}

// 0x410710 — operator call. kind 1 dispatches through argc_0c (0..4 leading
// arguments), kind 2 memoizes a nullary call, otherwise the last value is
// returned. The stored fn_10 is called with the selected number of arguments.
// The separate (empty) `case 3:` gives the original's early dec/return block.
MATCH_FUNC(0x410710)
int C_cluster_40F0C0_Op::Call_410710(int a, int b, int c, int d)
{
    switch (kind_00)
    {
    case 1:
        switch (argc_0c)
        {
        case 0: value_08 = ((int (*)())fn_10)(); break;
        case 1: value_08 = ((int (*)(int))fn_10)(a); break;
        case 2: value_08 = ((int (*)(int, int))fn_10)(a, b); break;
        case 3: value_08 = ((int (*)(int, int, int))fn_10)(a, b, c); break;
        case 4: value_08 = ((int (*)(int, int, int, int))fn_10)(a, b, c, d); break;
        }
        return value_08;
    case 2:
        if (!valid_04)
        {
            value_08 = ((int (*)())fn_10)();
            valid_04 = 1;
        }
        return value_08;
    case 3:
        return value_08;
    default:
        return value_08;
    }
}

// 0x4107E0 — the operator's argument count (+0x0C).
MATCH_FUNC(0x4107E0)
int C_cluster_40F0C0_Op::Argc_4107E0()
{
    return *(unsigned char*)((char*)this + 0xc);
}

// 0x409E60 / 0x409E80 / 0x409E90 — 12-byte action descriptor: default ctor,
// drop the action, fill it (the rule-file loader 0x40E0B0 appends entries).
MATCH_FUNC(0x409E60)
C_cluster_40F0C0_Op2* C_cluster_40F0C0_Op2::Init_409E60()
{
    argc_00 = 0;
    fn_04 = 0;
    t_08 = 0;
    t_09 = 0;
    t_0a = 0;
    t_0b = 0;
    return this;
}

MATCH_FUNC(0x409E80)
void C_cluster_40F0C0_Op2::Clear_409E80()
{
    *(int*)((char*)this + 0x4) = 0x0;
}

MATCH_FUNC(0x409E90)
void C_cluster_40F0C0_Op2::Init_409E90(unsigned char a, int b, unsigned char c,
                                       unsigned char d, unsigned char e, unsigned char f)
{
    *(unsigned char*)((char*)this) = a;
    *(int*)((char*)this + 4) = b;
    *(unsigned char*)((char*)this + 8) = c;
    *(unsigned char*)((char*)this + 9) = d;
    *(unsigned char*)((char*)this + 0xa) = e;
    *(unsigned char*)((char*)this + 0xb) = f;
}

// Call a 12-byte action descriptor with its declared number of arguments.
typedef void (__cdecl* Op2Fn1)(int);
typedef void (__cdecl* Op2Fn2)(int, int);
typedef void (__cdecl* Op2Fn3)(int, int, int);
typedef void (__cdecl* Op2Fn4)(int, int, int, int);
MATCH_FUNC(0x409EC0)
void C_cluster_40F0C0_Op2::Call_409EC0(int a, int b, int c, int d)
{
    switch (argc_00) {
    case 0:
        fn_04();
        break;
    case 1:
        ((Op2Fn1)fn_04)(a);
        break;
    case 2:
        ((Op2Fn2)fn_04)(a, b);
        break;
    case 3:
        ((Op2Fn3)fn_04)(a, b, c);
        break;
    case 4:
        ((Op2Fn4)fn_04)(a, b, c, d);
        break;
    }
}

// 0x409F40 — the action descriptor's argument count (+0x00).
MATCH_FUNC(0x409F40)
int C_cluster_40F0C0_Op2::Argc_409F40()
{
    return *(unsigned char*)((char*)this + 0x0);
}

// Name registration helpers: insert {kind, id} under `name` and report
// whether the stored entry is the one just inserted.
MATCH_FUNC(0x40EBA0)
int C_cluster_40F0C0::AddWord_40EBA0(const char* name, short id)
{
#ifndef MATCHED_NATIVE
    C_cluster_40F0C0_SymVal v;
    v.kind = 1;
    v.id = id;
    return syms.Insert_52C7B0(name, &v)->id == v.id;
#else
    return 0;
#endif
}

MATCH_FUNC(0x40EBE0)
int C_cluster_40F0C0::AddFlag_40EBE0(int ctx, const char* name)
{
#ifndef MATCHED_NATIVE
    C_cluster_40F0C0_SymVal v;
    v.kind = 5;
    v.id = 1;
    return symtabs[ctx]->Insert_52C7B0(name, &v)->id == v.id;
#else
    return 0;
#endif
}

MATCH_FUNC(0x40EC20)
int C_cluster_40F0C0::AddConst_40EC20(int a, const char* name, short value)
{
#ifndef MATCHED_NATIVE
    C_cluster_40F0C0_SymVal v;
    v.kind = 2;
    v.id = value;
    return symtabs[a]->Insert_52C7B0(name, &v)->id == v.id;
#else
    return 0;
#endif
}

MATCH_FUNC(0x40EC60)
int C_cluster_40F0C0::AddFlag_40EC60(const char* name)
{
#ifndef MATCHED_NATIVE
    C_cluster_40F0C0_SymVal v;
    v.kind = 5;
    v.id = 1;
    return syms.Insert_52C7B0(name, &v)->id == v.id;
#else
    return 0;
#endif
}

MATCH_FUNC(0x40ECA0)
int C_cluster_40F0C0::AddConst_40ECA0(const char* name, short id)
{
#ifndef MATCHED_NATIVE
    C_cluster_40F0C0_SymVal v;
    v.kind = 2;
    v.id = id;
    return syms.Insert_52C7B0(name, &v)->id == v.id;
#else
    return 0;
#endif
}

MATCH_FUNC(0x40ECE0)
int C_cluster_40F0C0::AddOp_40ECE0(const char* name, int kind, int argc, int fn)
{
#ifndef MATCHED_NATIVE
    int r = AddOp_40E060(kind, argc, fn);
    if (r == -1)
        return 0;
    C_cluster_40F0C0_SymVal v;
    v.kind = 3;
    v.id = r;
    return syms.Insert_52C7B0(name, &v)->id == v.id;
#else
    return 0;
#endif
}

MATCH_FUNC(0x40ED40)
int C_cluster_40F0C0::AddAction_40ED40(const char* name, unsigned char a, int b)
{
#ifndef MATCHED_NATIVE
    int r = AddAction_40E0B0(a, b);
    if (r == -1)
        return 0;
    C_cluster_40F0C0_SymVal v;
    v.kind = 0;
    v.id = r;
    return syms.Insert_52C7B0(name, &v)->id == v.id;
#else
    return 0;
#endif
}

// 0x40ED90 — add a rule context: claim a rule set (0x40E2E0) and give it a
// 0xD3-bucket name table (0x52C6B0) at +0x3C[index].
#ifndef MATCHED_NATIVE
#include "app/C_cluster_40E1C0.hpp"
class T40ED90Tab {
public:
    T40ED90Tab(int n);            // 0x52C6B0
    int field_0;
    int field_4;
};
#endif
MATCH_FUNC(0x40ED90)
int C_cluster_40F0C0::AddCtx_40ED90(short n)
{
#ifndef MATCHED_NATIVE
    int r = ((C_cluster_40E1C0*)this)->AddSet_40E2E0(n);
    if (r != -1)
        symtabs[r] = (C_cluster_40F0C0_SymTab*)new T40ED90Tab(0xd3);
    return r;
#else
    return -1;
#endif
}

// 0x40EE00 — reset rule context idx: reset its rule set (0x40E400) and
// replace its name table with a fresh 0xD3-bucket one.
#ifndef MATCHED_NATIVE
class T40EE00Tab {
public:
    T40EE00Tab(int n);            // 0x52C6B0
    ~T40EE00Tab();                // 0x52C6F0
    int field_0;
    int field_4;
};
#endif
MATCH_FUNC(0x40EE00)
int C_cluster_40F0C0::ResetCtx_40EE00(int idx)
{
#ifndef MATCHED_NATIVE
    if (!((C_cluster_40E1C0*)this)->Reset_40E400(idx))
        return 0;
    T40EE00Tab* t = (T40EE00Tab*)symtabs[idx];
    if (t)
        delete t;
    symtabs[idx] = (C_cluster_40F0C0_SymTab*)new T40EE00Tab(0xd3);
#endif
    return 1;
}

#pragma intrinsic(memset)
// Parse a rule file: reset the parser state and include stack, load it.
MATCH_FUNC(0x40EEA0)
int C_cluster_40F0C0::Parse_40EEA0(int ctx, const char* name, void (*fn)(char* out, char* name), int a4)
{
#ifndef MATCHED_NATIVE
    int i;
    field_1D8 = ctx;
    field_3FC = a4;
    fn_F70 = fn;
    field_1DC = 0;
    field_1E0 = 1;
    inc_depth = 0;
    field_EA4 = 0;
    memset(inc, 0, sizeof(inc));
    memset(cond_stack, 0, sizeof(cond_stack));
    Reset_410530();
    if (!Load_40EF50(name))
        return 0;
    if (field_1DC == 0) {
        Error_410570(0x12, 0);
        return 0;
    }
    return 1;
#else
    return 0;
#endif
}

#pragma function(memset)
// Open `name` (resolved through fn_F70) and parse top-level forms until EOF.
MATCH_FUNC(0x40EF50)
int C_cluster_40F0C0::Load_40EF50(const char* name)
{
#ifndef MATCHED_NATIVE
    char path[0x108];
    name_3f4 = name;
    fn_F70(path, (char*)name);
    file = (C_cluster_40F0C0_File*)fopen(path, (const char*)0x64d2b4);
    if (!file) {
        Error_410570(1, 0);
        return 0;
    }
    int depth = field_EA4;
    cur = line;
    line[0] = 0;
    line_no = 0;
    int r = Next_40F1F0();
    while (r == 2) {
        if (state == 1) {
            if (!Directive_40FCD0()) {
                fclose((FILE*)file);
                return 0;
            }
        } else if (state != 2) {
            Error_410570(0xf, 0);
            fclose((FILE*)file);
            return 0;
        } else {
            if (!Form_40F8D0()) {
                fclose((FILE*)file);
                return 0;
            }
        }
        r = Next_40F1F0();
    }
    fclose((FILE*)file);
    if (!r)
        return 0;
    if (depth != field_EA4) {
        Error_410570(10, 0);
        return 0;
    }
    return 1;
#else
    return 0;
#endif
}

// 0x40F0C0 — id of `name` in the current context's table, else a new id
// slot (0x40E1C0) registered there as a kind-4 entry; -1 when full.
MATCH_FUNC(0x40F0C0)
short C_cluster_40F0C0::Intern_40F0C0(const char* name)
{
#ifndef MATCHED_NATIVE
    C_cluster_40F0C0_Sym* s = symtabs[field_1D8]->Find_52C8C0(name, 4);
    if (s)
        return s->id;
    int id = ((C_cluster_40E1C0*)this)->AddId_40E1C0(field_1D8);
    if (id != -1) {
        C_cluster_40F0C0_SymVal v;
        v.kind = 4;
        v.id = id;
        symtabs[field_1D8]->Insert_52C7B0(name, &v);
    }
    return id;
#else
    return -1;
#endif
}

// Name lookup: the current context's table first, then the global one.
MATCH_FUNC(0x40F130)
C_cluster_40F0C0_Sym* C_cluster_40F0C0::Lookup_40F130(const char* name, int kind)
{
#ifndef MATCHED_NATIVE
    C_cluster_40F0C0_Sym* s = symtabs[field_1D8]->Find_52C8C0(name, kind);
    if (!s)
        s = syms.Find_52C8C0(name, kind);
    return s;
#else
    return 0;
#endif
}

// Expect a ')' token.
MATCH_FUNC(0x40F170)
int C_cluster_40F0C0::Close_40F170()
{
#ifndef MATCHED_NATIVE
    int r = Next_40F1F0();
    if (r != 2) {
        if (r == 1)
            Error_410570(0x1a, 0);
        return 0;
    }
    if (state != 3) {
        Error_410570(8, 0);
        return 0;
    }
    return 1;
#else
    return 0;
#endif
}

// Expect a word token.
MATCH_FUNC(0x40F1B0)
int C_cluster_40F0C0::Word_40F1B0()
{
#ifndef MATCHED_NATIVE
    int r = Next_40F1F0();
    if (r != 2) {
        if (r == 1)
            Error_410570(0x1a, 0);
        return 0;
    }
    if (state != 1) {
        Error_410570(0x10, 0);
        return 0;
    }
    return 1;
#else
    return 0;
#endif
}

// Tokenizer: skips blanks, reads a new line on NUL or ';' (comment), returns
// 2 with the token in `token` and its kind in `state`, 1 at EOF, 0 on error.
// The `done` flags are what let VC6 thread the loop exits (no rotated header)
// and share the `*tokp = 0; return 2;` tail between the word and string loops.
MATCH_FUNC(0x40F1F0)
int C_cluster_40F0C0::Next_40F1F0()
{
#ifndef MATCHED_NATIVE
    tokp = token;
    *tokp = 0;
    state = 0;
    int done = 0;
    while (!done) {
        switch (*cur) {
        case '\t':
        case '\n':
        case ' ':
            cur++;
            break;
        case 0:
        case ';':
            line_no++;
            if (!fgets(line, 0x100, (FILE*)file)) {
                done = 2;
                break;
            }
            cur = line;
            break;
        case '"':
            state = 4;
            cur++;
            done = 1;
            break;
        case '(':
            *tokp = *cur;
            tokp++;
            cur++;
            *tokp = 0;
            state = 2;
            return 2;
        case ')':
            *tokp = *cur;
            tokp++;
            cur++;
            *tokp = 0;
            state = 3;
            return 2;
        default:
            *tokp = *cur;
            tokp++;
            cur++;
            state = 1;
            done = 1;
            break;
        }
    }
    if (done == 2) {
        if (file->flag & 0x20) {
            Error_410570(2, 0);
            return 0;
        }
        return 1;
    }
    done = 0;
    if (state == 1) {
        while (!done) {
            switch (*cur) {
            case 0:
            case '(':
            case ')':
            case ';':
                done = 1;
                break;
            case '\t':
            case '\n':
            case ' ':
                cur++;
                done = 1;
                break;
            default:
                *tokp = *cur;
                tokp++;
                cur++;
                break;
            }
        }
    } else {
        while (!done) {
            char c = *cur;
            if (c == 0 || c == '\n') {
                Error_410570(9, 0);
                return 0;
            }
            if (c == '"') {
                cur++;
                done = 1;
            } else {
                *tokp = c;
                tokp++;
                cur++;
            }
        }
    }
    *tokp = 0;
    return 2;
#else
    return 0;
#endif
}

// 0x40F4A0 — no #load-if level open.
MATCH_FUNC(0x40F4A0)
int C_cluster_40F0C0::Empty_40F4A0()
{
    return field_EA4 == 0;
}

MATCH_FUNC(0x40F4B0)
int C_cluster_40F0C0::Check_40F4B0()
{
    return field_EA4 == 0x32;
}

// 0x40F4C0 — the innermost saved load flag (cond_stack[field_EA4 - 1]).
MATCH_FUNC(0x40F4C0)
int C_cluster_40F0C0::Top_40F4C0()
{
    int index = *(int*)((char*)this + 0xea4);
    return *(int*)((char*)this + 0xea4 + index * 4);
}

// Nesting depth for a new rule/expression level (max 16).
MATCH_FUNC(0x40F4D0)
int C_cluster_40F0C0::Push_40F4D0()
{
#ifndef MATCHED_NATIVE
    if (++depth >= 16) {
        Error_410570(0x14, 0);
        return 0;
    }
    return 1;
#else
    return 0;
#endif
}

MATCH_FUNC(0x40F4F0)
int C_cluster_40F0C0::Leaf_40F4F0()
{
#ifndef MATCHED_NATIVE
    int r = Next_40F1F0();
    if (r != 2) {
        if (r == 1)
            Error_410570(0x1a, 0);
        return 0;
    }
    if (state != 1) {
        Error_410570(0xc, 0);
        return 0;
    }
    C_cluster_40F0C0_Sym* s = syms.Find_52C8C0(token, 0);
    if (!s) {
        Error_410570(3, token);
        return 0;
    }
    int n = ops2[s->id].Argc_409F40();
    nodes[depth].kind = 1;
    nodes[depth].id = s->id;
    for (int i = 0; i < n; i++) {
        r = Next_40F1F0();
        if (r != 2) {
            if (r == 1)
                Error_410570(0x1a, 0);
            return 0;
        }
        if (state != 1 && state != 4) {
            Error_410570(0xc, 0);
            return 0;
        }
        int v;
        if (state == 4) {
            if (field_1E0) {
                v = String_40DFE0(token);
                if (v == -1) {
                    Error_410570(0x15, 0);
                    return 0;
                }
            } else {
                v = 0;
            }
        } else if (isdigit(token[0]) || token[0] == '+' || token[0] == '-') {
            v = atoi(token);
        } else {
            C_cluster_40F0C0_Sym* t = Lookup_40F130(token, 2);
            if (!t) {
                Error_410570(3, token);
                return 0;
            }
            v = t->id;
        }
        switch (i) {
        case 0:
            nodes[depth].arg[0] = v;
            break;
        case 1:
            nodes[depth].arg[1] = v;
            break;
        case 2:
            nodes[depth].arg[2] = v;
            break;
        case 3:
            nodes[depth].arg[3] = v;
            break;
        }
    }
    return Close_40F170();
#else
    return 0;
#endif
}

// Expression: '(' name args... ')'. A name in table kind 1 is an operator
// node with one or two sub-expressions; kind 3 is a leaf with up to four
// numeric/symbolic arguments.
MATCH_FUNC(0x40F690)
int C_cluster_40F0C0::Expr_40F690(int open_done)
{
#ifndef MATCHED_NATIVE
    int r;
    if (!open_done) {
        r = Next_40F1F0();
        if (r != 2) {
            if (r == 1)
                Error_410570(0x1a, 0);
            return 0;
        }
        if (state != 2) {
            Error_410570(0xf, 0);
            return 0;
        }
    }
    r = Next_40F1F0();
    if (r != 2) {
        if (r == 1)
            Error_410570(0x1a, 0);
        return 0;
    }
    if (state != 1) {
        Error_410570(0xc, 0);
        return 0;
    }
    C_cluster_40F0C0_Sym* s = syms.Find_52C8C0(token, 1);
    if (s) {
        nodes[depth].kind = 2;
        nodes[depth].id = s->id;
        if (!Push_40F4D0())
            return 0;
        if (!Expr_40F690(0))
            return 0;
        if (s->id != 0) {
            if (!Push_40F4D0())
                return 0;
            if (!Expr_40F690(0))
                return 0;
        }
    } else {
        s = syms.Find_52C8C0(token, 3);
        if (!s) {
            Error_410570(3, token);
            return 0;
        }
        int n = ops[s->id].Argc_4107E0();
        nodes[depth].kind = 3;
        nodes[depth].id = s->id;
        for (int i = 0; i < n; i++) {
            r = Next_40F1F0();
            if (r != 2) {
                if (r == 1)
                    Error_410570(0x1a, 0);
                return 0;
            }
            if (state != 1) {
                Error_410570(0xc, 0);
                return 0;
            }
            int v;
            if (isdigit(token[0]) || token[0] == '+' || token[0] == '-') {
                v = atoi(token);
            } else {
                C_cluster_40F0C0_Sym* t = Lookup_40F130(token, 2);
                if (!t) {
                    Error_410570(3, token);
                    return 0;
                }
                v = t->id;
            }
            switch (i) {
            case 0:
                nodes[depth].arg[0] = v;
                break;
            case 1:
                nodes[depth].arg[1] = v;
                break;
            case 2:
                nodes[depth].arg[2] = v;
                break;
            case 3:
                nodes[depth].arg[3] = v;
                break;
            }
        }
    }
    return Close_40F170();
#else
    return 0;
#endif
}

MATCH_FUNC(0x40F8D0)
int C_cluster_40F0C0::Form_40F8D0()
{
#ifndef MATCHED_NATIVE
    char buf[260];
    int r = Next_40F1F0();
    if (r != 2) {
        if (r == 1)
            Error_410570(0x1a, 0);
        return 0;
    }
    if (state != 1) {
        Error_410570(0xd, 0);
        return 0;
    }
    if (strcmp(token, "load") == 0) {
        r = Next_40F1F0();
        if (r != 2) {
            if (r == 1)
                Error_410570(0x1a, 0);
            return 0;
        }
        if (state != 4) {
            Error_410570(0xb, 0);
            return 0;
        }
        strcpy(buf, token);
        if (!Close_40F170())
            return 0;
        Push_410430();
        int res = Load_40EF50(buf);
        Pop_410390();
        return res;
    }
    if (strcmp(token, "load-random") == 0)
        return LoadRandom_40FF00();
    if (strcmp(token, "defrule") == 0) {
        depth = 0;
        field_1D4 = -1;
        rule.Reset_411940();
        if (!Rule_4101D0())
            return 0;
        field_1DC = 1;
        if (!field_1E0)
            return 1;
        rule.field_4 = 1;
        if (AddRule_40E100(field_1D8, field_1D4, &rule) == -1) {
            Error_410570(6, 0);
            return 0;
        }
        return 1;
    }
    if (strcmp(token, "defconst") == 0) {
        r = Next_40F1F0();
        if (r != 2) {
            if (r == 1)
                Error_410570(0x1a, 0);
            return 0;
        }
        if (state != 1) {
            Error_410570(0xc, 0);
            return 0;
        }
        strcpy(buf, token);
        r = Next_40F1F0();
        if (r != 2) {
            if (r == 1)
                Error_410570(0x1a, 0);
            return 0;
        }
        if (state != 1) {
            Error_410570(0xc, 0);
            return 0;
        }
        short v;
        if (isdigit(token[0]) || token[0] == '+' || token[0] == '-') {
            v = atoi(token);
        } else {
            C_cluster_40F0C0_Sym* t = Lookup_40F130(token, 2);
            if (!t) {
                Error_410570(3, token);
                return 0;
            }
            v = t->id;
        }
        if (!Close_40F170())
            return 0;
        if (!field_1E0)
            return 1;
        r = AddConst_40EC20(field_1D8, buf, v);
        if (!r) {
            Error_410570(r, buf);
            return 0;
        }
        return 1;
    }
    Error_410570(4, token);
    return 0;
#else
    return 0;
#endif
}

// Preprocessor directives: #load-if-defined / #load-if-not-defined NAME push
// the load flag (field_1E0) and AND it with the test; #else flips it when the
// enclosing level loads; #end-if pops it.
MATCH_FUNC(0x40FCD0)
int C_cluster_40F0C0::Directive_40FCD0()
{
#ifndef MATCHED_NATIVE
    char* t = token;
    int kind;
    if (strcmp(t, "#load-if-defined") == 0)
        kind = 1;
    else if (strcmp(t, "#load-if-not-defined") == 0)
        kind = 2;
    else if (strcmp(t, "#else") == 0)
        kind = 3;
    else if (strcmp(t, "#end-if") == 0)
        kind = 4;
    else {
        Error_410570(5, t);
        return 0;
    }
    switch (kind) {
    case 1:
    case 2: {
        if (Check_40F4B0()) {
            Error_410570(0x13, 0);
            return 0;
        }
        if (!Word_40F1B0())
            return 0;
        PushCond_410500();
        int def = 0;
        if (Lookup_40F130(t, 5))
            def = 1;
        if (kind == 1)
            field_1E0 = field_1E0 && def;
        else
            field_1E0 = field_1E0 && !def;
        break;
    }
    case 3:
        if (Empty_40F4A0()) {
            Error_410570(0x17, 0);
            return 0;
        }
        field_1E0 = Top_40F4C0() && !field_1E0;
        break;
    case 4:
        if (Empty_40F4A0()) {
            Error_410570(0x18, 0);
            return 0;
        }
        PopCond_410410();
        break;
    }
    return 1;
#else
    return 0;
#endif
}

// load-random: a list of `pct "file"` pairs, optionally ending with a default
// "file"; loads the entry whose cumulative percentage bracket holds a d100 roll.
MATCH_FUNC(0x40FF00)
int C_cluster_40F0C0::LoadRandom_40FF00()
{
#ifndef MATCHED_NATIVE
    char deflt[260];
    char name[260];
    char single[260];
    char file[260];
    char out[264]; // 264: the frame has one extra dword above it (0x530)
    int st = 0;
    int roll = rand() % 100 + 1;
    int acc = 0;
    int pct = 0;
    int done = 0;
    int r;
    for (;;) {
        r = Next_40F1F0();
        if (r != 2) {
            if (r == 1)
                Error_410570(0x1a, 0);
            return 0;
        }
        int tk;
        if (state == 1 && (isdigit(token[0]) || token[0] == '+'))
            tk = 1;
        else if (state == 4)
            tk = 2;
        else if (state == 3)
            tk = 3;
        else {
            Error_410570(0xc, 0);
            return 0;
        }
        switch (st) {
        case 0:
            switch (tk) {
            case 1:
                pct = atoi(token);
                st = 1;
                break;
            case 2: {
                strcpy(single, token);
                if (!Close_40F170())
                    return 0;
                Push_410430();
                int res = Load_40EF50(single);
                Pop_410390();
                return res;
            }
            default:
                Error_410570(0xc, 0);
                return 0;
            }
            break;
        case 1: {
            if (tk != 2) {
                Error_410570(0xc, 0);
                return 0;
            }
            int prev = acc;
            acc += pct;
            strcpy(name, token);
            st = 2;
            fn_F70(out, name);
            if (!done && roll > prev && roll <= acc) {
                strcpy(file, token);
                Push_410430();
                int res = Load_40EF50(file);
                Pop_410390();
                if (!res)
                    return 0;
                done = 1;
            }
            break;
        }
        case 2:
            switch (tk) {
            case 1:
                pct = atoi(token);
                st = 1;
                break;
            case 2: {
                strcpy(deflt, token);
                if (!Close_40F170())
                    return 0;
                if (done)
                    return 1;
                Push_410430();
                int res = Load_40EF50(deflt);
                Pop_410390();
                return res;
            }
            case 3:
                return 1;
            }
            break;
        }
    }
#else
    return 0;
#endif
}

MATCH_FUNC(0x4101D0)
int C_cluster_40F0C0::Rule_4101D0()
{
#ifndef MATCHED_NATIVE
    int any = 0;
    int r;
    for (;;) {
        r = Next_40F1F0();
        if (r != 2) {
            if (r == 1)
                Error_410570(0x1a, 0);
            return 0;
        }
        if (state != 2) {
            if (!any) {
                if (!isalpha(token[0])) {
                    Error_410570(0xe, 0);
                    return 0;
                }
                if (field_1E0)
                    field_1D4 = Intern_40F0C0(token);
            } else {
                break;
            }
        } else {
            if (any) {
                if (!Push_40F4D0())
                    return 0;
            }
        }
        if (!Expr_40F690(1))
            return 0;
        any = 1;
    }
    if (state != 1 || strcmp(token, "=>") != 0) {
        Error_410570(7, 0);
        return 0;
    }
    rule.lhs_end = depth + 1;
    any = 0;
    for (;;) {
        r = Next_40F1F0();
        if (r != 2) {
            if (r == 1)
                Error_410570(0x1a, 0);
            return 0;
        }
        if (state != 2)
            break;
        if (!Push_40F4D0())
            return 0;
        if (!Leaf_40F4F0())
            return 0;
        any = 1;
    }
    rule.rhs_end = depth + 1;
    if (!any) {
        Error_410570(0x11, 0);
        return 0;
    }
    if (state != 3) {
        Error_410570(8, 0);
        return 0;
    }
    return 1;
#else
    return 0;
#endif
}

// Leave an #include level: restore the outer file's reader state.
MATCH_FUNC(0x410390)
void C_cluster_40F0C0::Pop_410390()
{
#ifndef MATCHED_NATIVE
    int d = --inc_depth;
    file = inc[d].file;
    name_3f4 = inc[d].name;
    cur = inc[d].cur;
    line_no = inc[d].line_no;
    strcpy(line, inc[d].line);
#endif
}

// 0x410410 — #end-if: pop the saved load flag back into field_1E0.
MATCH_FUNC(0x410410)
void C_cluster_40F0C0::PopCond_410410()
{
    int i = field_EA4 - 1;
    field_EA4 = i;
    *(int*)((char*)this + 0x1e0) = cond_stack[i];
}

// Enter an #include level: save the current file's reader state.
MATCH_FUNC(0x410430)
void C_cluster_40F0C0::Push_410430()
{
#ifndef MATCHED_NATIVE
    inc[inc_depth].file = file;
    inc[inc_depth].name = name_3f4;
    inc[inc_depth].cur = cur;
    inc[inc_depth].line_no = line_no;
    strcpy(inc[inc_depth].line, line);
    inc_depth++;
#endif
}

// 0x410500 — #load-if: push field_1E0.
MATCH_FUNC(0x410500)
void C_cluster_40F0C0::PushCond_410500()
{
    cond_stack[field_EA4] = field_1E0;
    field_EA4++;
}

// 0x410530 — reset the record behind the +0x3FC pointer (name, -1, flag, 0x19).
MATCH_FUNC(0x410530)
void C_cluster_40F0C0::Reset_410530()
{
#ifndef MATCHED_NATIVE
    int* p1 = *(int**)((char*)this + 0x3fc);
    *(unsigned char*)p1 = 0;
    int* p2 = *(int**)((char*)this + 0x3fc);
    *(int*)((char*)p2 + 0x104) = -1;
    int* p3 = *(int**)((char*)this + 0x3fc);
    *(unsigned char*)((char*)p3 + 0x108) = 0;
    int* p4 = *(int**)((char*)this + 0x3fc);
    *(int*)((char*)p4 + 0x188) = 0x19;
#endif
}

// 0x410570 — fill the error record behind +0x3FC: file name, line (-1 for
// codes 1 and 18), message and code (unknown codes become 0x16).
struct E410570 {
    char file[0x104];             // +0x000
    int line_104;                 // +0x104
    char msg[0x80];               // +0x108
    int code_188;                 // +0x188
};
MATCH_FUNC(0x410570)
void C_cluster_40F0C0::Error_410570(int code, const char* msg)
{
#ifndef MATCHED_NATIVE
    if (field_3FC == 0)
        return;
    if (name_3f4)
        strcpy(((E410570*)field_3FC)->file, name_3f4);
    else
        strcpy(((E410570*)field_3FC)->file, (char*)0x662be0);
    switch (code) {
    case 0: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
    case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
    case 19: case 20: case 21: case 23: case 24: case 26:
        ((E410570*)field_3FC)->line_104 = line_no;
        break;
    case 1: case 18:
        ((E410570*)field_3FC)->line_104 = -1;
        break;
    default:
        code = 0x16;
        ((E410570*)field_3FC)->line_104 = -1;
        break;
    }
    if (msg)
        strcpy(((E410570*)field_3FC)->msg, msg);
    else
        strcpy(((E410570*)field_3FC)->msg, (char*)0x662be0);
    ((E410570*)field_3FC)->code_188 = code;
#endif
}

// 0x411900 — construct the rule at +0x44 (header + 16 parse nodes; the
// rule-engine ctor 0x40E8D0 runs it on this+0x44). Raw view.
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
MATCH_FUNC(0x411900)
S411900* S411900::Init_411900()
{
    field_0 = 0;
    field_4 = 0;
    field_8 = 0xffff;
    field_a = 0xffff;
    field_c = 0;
    field_d = 0;
    for (int i = 0; i < 16; i++) {
        entries_10[i].field_0 = 0;
        entries_10[i].field_4 = 0xffff;
        entries_10[i].field_8 = 0;
        entries_10[i].field_c = 0;
        entries_10[i].field_10 = 0;
        entries_10[i].field_14 = 0;
    }
    return this;
}

// 0x411940 — clear the rule at +0x44 (header + 16 parse nodes) and return
// the end pointer. Kept on its table view (the rule header declares
// Reset_411940 with a void return).
struct S411940Entry {
    short tag;                   // +0
    int field_04;                // +4
    int field_08;                // +8
    int field_0c;                // +0c
    int field_10;                // +10
};


// local view kept: not the C_cluster_40F0C0 object (separate record; owner class unknown)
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
MATCH_FUNC(0x411940)
char* S411940Table::Init_411940()
{
    this->field_08 = -1;
    this->field_00 = 0;
    this->field_04 = 0;
    this->field_0a = -1;
    this->field_0c = 0;
    this->field_0d = 0;
    char* result = (char*)this + 0x14;
    int count = 16;
    do {
        *(int*)(result - 4) = 0;
        *(short*)result = -1;
        *(int*)(result + 4) = 0;
        *(int*)(result + 8) = 0;
        *(int*)(result + 0xc) = 0;
        *(int*)(result + 0x10) = 0;
        result += 0x18;
        --count;
    } while (count);
    return result;
}
