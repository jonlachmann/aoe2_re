// TAIRuleEngine — cluster anchored at 0x40F0C0 (app region): a small
// script parser (tokenizer Next_40F1F0, expression parser Expr_40F690).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

// MSVC 6 CRT FILE (_iobuf); only _flag (+0xc) is read.
struct C_cluster_40F0C0_File {
    char* ptr;
    int cnt;
    char* base;
    int flag;                     // +0xc (_IOERR = 0x20)
};

// Symbol entry returned by the name tables (0x52C8C0 / 0x40F130).
struct C_cluster_40F0C0_Sym {
    short pad_0;
    short id;                     // +2
};

// Value stored per name by Insert_52C7B0 (kind: 0 action, 1 word,
// 2 constant, 3 operator, 5 flag).
struct C_cluster_40F0C0_SymVal {
    unsigned char kind;           // +0
    char pad_1;
    short id;                     // +2
};

// Name table at this+0x34; Find_52C8C0 is a thiscall on it.
class C_cluster_40F0C0_SymTab {
public:
    C_cluster_40F0C0_Sym* Find_52C8C0(const char* name, int kind);
    C_cluster_40F0C0_SymVal* Insert_52C7B0(const char* name, C_cluster_40F0C0_SymVal* v);
};

// One saved #include level (array at this+0x404, depth at this+0x400).
struct C_cluster_40F0C0_Inc {
    C_cluster_40F0C0_File* file;  // +0x000
    char line[0x100];             // +0x004
    char* cur;                    // +0x104
    const char* name;             // +0x108
    int line_no;                  // +0x10C
};

// 24-byte operator descriptor (array at this+0x10); arg count at +0xc.
class C_cluster_40F0C0_Op {
public:
    int kind_00;                  // +0: 1 = arity dispatch, 2 = memoized nullary
    int valid_04;                 // +4: memoized result present
    int value_08;                 // +8: last result
    unsigned char argc_0c;        // +0xc
    char pad_0d[0x10 - 0xd];
    int (*fn_10)(int a, int b, int c, int d); // +0x10 (cdecl: caller cleans args)
    unsigned char t_14, t_15, t_16, t_17; // +0x14..+0x17

    C_cluster_40F0C0_Op* Init_410680();  // 0x410680 default ctor
    void Clear_4106A0();          // 0x4106A0 drop fn_10
    void Init_4106B0(int kind, unsigned char argc, int (*fn)(int, int, int, int),
                     unsigned char a, unsigned char b, unsigned char c, unsigned char d);
    int Argc_4107E0();
    void Refresh_4106F0();              // 0x4106F0 kind 3: refresh value_08 through fn_10
    void Reset_410700();          // 0x410700 kind 2: drop the memoized result
    int Call_410710(int a, int b, int c, int d);
};

// 24-byte parse node (array at this+0x54, index this+0x40).
struct C_cluster_40F0C0_Node {
    int kind;                     // +0
    short id;                     // +4
    int arg[4];                   // +8
};

// A rule as Eval_40E710 walks it: the 0x10-byte header followed by its
// parse nodes (the layout of this+0x44 / this+0x54).
struct C_cluster_40F0C0_RuleNodes {
    int field_0;                  // +0x0
    int active_4;                 // +0x4 rule enabled (0x40E530 skips 0)
    short field_8;                // +0x8
    short field_a;                // +0xa
    unsigned char lhs_end;        // +0xc condition nodes [0, lhs_end)
    unsigned char rhs_end;        // +0xd action nodes [lhs_end, rhs_end)
    short pad_e;
    C_cluster_40F0C0_Node nodes[16]; // +0x10

    C_cluster_40F0C0_RuleNodes* Init_411900(); // 0x411900 ctor (header + 16 nodes)
};

// 12-byte descriptor (array at this+0x18).
class C_cluster_40F0C0_Op2 {
public:
    unsigned char argc_00;        // +0 (0..4)
    char pad_01[3];
    void (*fn_04)();              // +4 cdecl action, called with argc_00 args
    unsigned char t_08, t_09, t_0a, t_0b; // +0x08..+0x0B

    C_cluster_40F0C0_Op2* Init_409E60();  // 0x409E60 default ctor
    void Clear_409E80();                  // 0x409E80 drop fn_04
    void Init_409E90(unsigned char argc, PTRINT fn, unsigned char a,
                     unsigned char b, unsigned char c, unsigned char d);
    void Call_409EC0(int a, int b, int c, int d);
    int Argc_409F40();
};

// Rule header at this+0x44 (0x10 bytes).
class C_cluster_40F0C0_Rule {
public:
    int field_0;
    int active_4;                  // +4
    int pad_8;
    unsigned char lhs_end;        // +0xc
    unsigned char rhs_end;        // +0xd
    short pad_e;

    char* Reset_411940();         // 0x411940 clear header + 16 nodes; returns the end pointer
};

// 16-byte rule set (+0x20 array): +0 enabled, +0xA rule count, +0xC rules.
struct C_cluster_40E1C0_Set {
    int used_0;                  // +0x0 (0x40E6E0 tests it)
    int index_4;                  // +0x4
    short capacity_8;                // +0x8
    short count_0a;               // +0xA
    C_cluster_40F0C0_RuleNodes* rules_0c; // +0xC, 0x190-byte rules
};

// Growing table of rule ids (first rule of each chain, -1 none).
struct T40E2E0Tbl {
    short cap;                    // +0
    short count;                  // +2
    short* ids;                   // +4
};

// Result of 0x40E530: rules in the set, rules that fired.
struct C_cluster_40E1C0_Result {
    short total;
    short fired;
};

// The rule engine (the 0x40E1C0..0x40E830 rule-set runner and the 0x40F0C0..
// parser are one object; instance [0x7409F0], the expert-system context).
struct E410570;
// was C_cluster_40F0C0
class TAIRuleEngine {
public:
    char pad_00[PAD(0x6, 10)];
    short count_6;                // +0x06
    char** items_8;               // +0x08
    char pad_c[0x2];
    short nops_0e;                // +0x0E operator count
    C_cluster_40F0C0_Op* ops;     // +0x10
    int pad_14;
    C_cluster_40F0C0_Op2* ops2;   // +0x18
    short nsets_1C;               // +0x1C
    char pad_1E[0x20 - 0x1E];
    C_cluster_40E1C0_Set* sets_20; // +0x20, stride 16 bytes
    struct T40E2E0Tbl* idtabs_24; // +0x24 id table per set
    C_cluster_40F0C0_RuleNodes* cur_28; // +0x28 rule being fired
    C_cluster_40E1C0_Set* cur_2c; // +0x2C set being run
    struct T40E2E0Tbl* cur_30;    // +0x30
    C_cluster_40F0C0_SymTab syms; // +0x34
    char pad_35[PAD(0x3c - 0x35, 15)];
    C_cluster_40F0C0_SymTab** symtabs; // +0x3c per-context name tables (index ctx_1D8)
    int depth;                    // +0x40
    C_cluster_40F0C0_Rule rule;   // +0x44
    C_cluster_40F0C0_Node nodes[16]; // +0x54
    int field_1D4;                // +0x1d4
    int ctx_1D8;                // +0x1d8
    int field_1DC;                // +0x1dc
    int loadFlag_1E0;             // +0x1e0 #load-if load flag (strings allowed)
    int state;                    // +0x1e4 token kind (1 word, 2 '(', 3 ')', 4 string)
    char token[0x100];            // +0x1e8
    char* tokp;                   // +0x2e8
    C_cluster_40F0C0_File* file;  // +0x2ec
    char line[0x100];             // +0x2f0
    char* cur;                    // +0x3f0
    const char* name_3f4;         // +0x3f4 current file name
    int line_no;                  // +0x3f8
    E410570* errorOut_3FC;                // +0x3fc
    int inc_depth;                // +0x400
    C_cluster_40F0C0_Inc inc[10]; // +0x404
    int load_if_depth_EA4;                // +0xEA4 #load-if nesting depth (max 0x32)
    int cond_stack[0x32];         // +0xEA8 saved loadFlag_1E0 per #load-if level
    void (*fn_F70)(char* out, char* name); // +0xF70 cdecl callback (load-random entries)

    short Intern_40F0C0(const char* name);
    C_cluster_40F0C0_Sym* Lookup_40F130(const char* name, int kind);
    int Close_40F170();
    int Word_40F1B0();
    int String_40DFE0(const char* s);
    int AddRule_40E100(int a, int b, C_cluster_40F0C0_Rule* r);
    int Get_40E2A0();             // 0x40E2A0 id of the rule being fired (-1 none)
    int AddId_40E1C0(int i);      // 0x40E1C0
    int AddSet_40E2E0(short n);   // 0x40E2E0 claim a free rule set
    int Reset_40E400(int i);      // 0x40E400
    int RunSet_40E530(int i, C_cluster_40E1C0_Result* out);
    int IsSetUsed_40E6E0(int i);
    int Disable_40E620(int idx);  // 0x40E620
    int Enable_40E680(int idx);   // 0x40E680
    char* Item_40E270(int index);
    int Eval_40E710(C_cluster_40F0C0_RuleNodes* r, int* idx);
    int Fire_40E830(C_cluster_40F0C0_RuleNodes* r);
    int AddWord_40EBA0(const char* name, short id);
    int AddFlag_40EBE0(int ctx, const char* name);
    int AddConst_40EC20(int a, const char* name, short value);
    int AddFlag_40EC60(const char* name);
    int AddConst_40ECA0(const char* name, short id);
    int AddOp_40ECE0(const char* name, int kind, int argc, PTRINT fn);
    int AddAction_40ED40(const char* name, unsigned char a, PTRINT b);
    int AddCtx_40ED90(short n);   // 0x40ED90 new rule context
    int ResetCtx_40EE00(int idx); // 0x40EE00 reset a rule context
    int Parse_40EEA0(int ctx, const char* name, void (*fn)(char* out, char* name), PTRINT a4);
    int Load_40EF50(const char* name);
    int AddOp_40E060(int kind, int argc, PTRINT fn);
    int AddAction_40E0B0(unsigned char a, PTRINT b);
    void Reset_410530();
    int Next_40F1F0();
    int Empty_40F4A0();
    int Check_40F4B0();
    int Top_40F4C0();
    int Push_40F4D0();
    int Leaf_40F4F0();
    int Expr_40F690(int open_done);
    int Form_40F8D0();
    int Directive_40FCD0();
    int LoadRandom_40FF00();
    int Rule_4101D0();
    void Pop_410390();
    void PopCond_410410();
    void Push_410430();
    void PushCond_410500();
    void Error_410570(int code, const char* msg);
};
