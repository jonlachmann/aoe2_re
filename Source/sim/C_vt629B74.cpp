// C_vt629B74 — "Strategy AI" module (0x56DEA0..0x56F470).
#include "C_vt629B74.hpp"
#include "matched_mem.h"
#include "sim/C_vt62C1E0.hpp"
#include <string.h>

extern int g_75fad4;              // the script being loaded is "RandomGame"
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);          // sprintf
extern void* __cdecl sub_5FCE01(char* name, char* mode);           // fopen
extern int __cdecl sub_5FCD00(void* f);                            // fclose
typedef int (__cdecl *Sprintf3_629B74)(char*, char*, char*);
typedef int (__cdecl *Sprintf4_629B74)(char*, char*, char*, char*);

extern void __cdecl sub_5F90B0(void* p);

// 0x56DEA0 — vtable-0x629B74 constructor: base 0x411980 (a1, a2), then the
// AI module defaults: owning AI 0 / level -1, the four -1 ids and two -1
// amounts, zero change counter, the three empty 0x10-byte strategic-number
// lists, the 0x368 strategic-number table ctor (0x56C630), the three -1 float
// triples, vtable store, two empty name/script strings ("" = 0x662be0), then
// zeroed shorts/ints at +0x734..+0x73C. Returns this.
//
// WIP (384 vs 367): body stores/order post-call are exact through the strcpy
// tails; only the EH prologue/argument frame differs. Original emits fs load
// before `push -1`/handler, reads a2 into eax before storing fs:[0], never
// pushes the compiler's spare `ecx` slot and never spills this (`mov
// [esp+..],ebx`); ours does both, shifting every offset +4/+17. Original unwind
// funclets also target base dtor 4119D0 and the three member lists' dtors
// (0x40B4C0) at +338/+348/+358. Tried: base ctor as a normal member call on
// this (no base default-call) and a trivial base ctor; both keep the spare
// ecx slot and this spill. Candidate: model the list members as real subobjects
// with nothrow ctors/dtors (as in 46A700/56E4F0 shadows) so the compiler's
// unwind/frame layout matches.
extern char g_662be0[];   // the shared empty string
class BaseInit56DEA0 {   // 0x411980 base-module ctor, called on the same object
public:
    BaseInit56DEA0* Init_411980(int a4, int player);
};
class B56DEA0 {
public:
    void* vtbl_00;                 // +0x00 (base 0x61D6C8 vptr)
    char pad_04[0xec];             // base fields up to +0xF0
    ~B56DEA0();                    // gives the ctor its EH unwind frame
};
class C_vt629B74_56DEA0 : public B56DEA0 {
public:
    Ai629B74* ai_f0;               // +0xF0
    int f0f4;                      // +0xF4
    char name_f8[0x101];           // +0xF8
    char file_1f9[0x101];          // +0x1F9
    char pad_2fa[2];
    int f2fc[4];                   // +0x2FC
    float f30c[3];                 // +0x30C
    int f318;                      // +0x318
    float f31c[3];                 // +0x31C
    int f328;                      // +0x328
    int f32c;                      // +0x32C
    int f330;                      // +0x330
    int f334;                      // +0x334
    List55FA40 sns_338;            // +0x338
    List55FA40 set_348;            // +0x348
    List55FA40 rest_358;           // +0x358
    C_vt629B70 sn_368;             // +0x368
    int f728;                      // +0x728
    Rules629B74* rules_72c;        // +0x72C
    int ctx_730;                   // +0x730
    short f734;                    // +0x734
    short f736;                    // +0x736
    int f738;                      // +0x738
    int failed_73c;                // +0x73C
    C_vt629B74_56DEA0(int a1, int a2);
};
WIP_FUNC(0x56DEA0)
C_vt629B74_56DEA0::C_vt629B74_56DEA0(int a1, int a2)
    : B56DEA0()
{
    ((BaseInit56DEA0*)this)->Init_411980(a1, a2);
    ai_f0 = 0;
    f0f4 = -1;
    f2fc[0] = -1;
    f2fc[1] = -1;
    f2fc[2] = -1;
    f2fc[3] = -1;
    f32c = -1;
    f330 = -1;
    f334 = 0;
    sns_338.data = 0;
    sns_338.count = 0;
    sns_338.limit = 0;
    sns_338.cap = 0;
    set_348.data = 0;
    set_348.count = 0;
    set_348.limit = 0;
    set_348.cap = 0;
    rest_358.data = 0;
    rest_358.count = 0;
    rest_358.limit = 0;
    rest_358.cap = 0;
    sn_368.Init_56C630();
    f30c[0] = -1.0f;
    f30c[1] = -1.0f;
    f30c[2] = -1.0f;
    f31c[0] = -1.0f;
    f31c[1] = -1.0f;
    f31c[2] = -1.0f;
    f728 = 0;
    *(int*)this = 0x629b74;
    strcpy(name_f8, g_662be0);
    strcpy(file_1f9, g_662be0);
    f734 = 0;
    f736 = 0;
    f738 = 0;
    failed_73c = 0;
}

class Td56e4f0 {
public:
    void Other_56e4f0();
};
MATCH_FUNC(0x56E010)
C_vt629B74* C_vt629B74::D_56E010(int flags)
{
    ((Td56e4f0*)this)->Other_56e4f0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x56E030 — load ctor (from the AI player's 0x56AC30): base 0x411980 (0, id),
// empty lists, the strategic-number table (0x56C630), then the module state
// from the save file; the three number lists are rebuilt through their Add
// paths (the first two inline, the third via 0x440A20).
#ifndef MATCHED_NATIVE
extern float g_6611fc;
extern char g_662be0[];
extern void __cdecl sub_4BE980(int fd, void* p, int n);
class B56E030 {
public:
    B56E030(int a, int id);        // 0x411980
    ~B56E030();                    // 0x4119D0
    void* vtbl_00;
    char pad_04[0xf0 - 4];
};
struct L56E030 : List55FA40 {
    L56E030() { data = 0; count = 0; limit = 0; cap = 0; }
    ~L56E030();                    // 0x40B4C0
};
struct S56E030 {
    S56E030();                     // 0x56C630
    ~S56E030();                    // 0x56CB50
    char pad[0x3c0];
};
class C_vt629B74_56E030 : public B56E030 {
public:
    Ai629B74* ai_f0;               // +0xF0
    int f0f4;                      // +0xF4
    char name_f8[0x101];           // +0xF8
    char file_1f9[0x101];          // +0x1F9
    char pad_2fa[2];
    int f2fc[4];                   // +0x2FC
    float f30c[3];                 // +0x30C
    int f318;                      // +0x318
    float f31c[3];                 // +0x31C
    int f328;                      // +0x328
    int f32c;                      // +0x32C
    int f330;                      // +0x330
    int f334;                      // +0x334
    L56E030 sns_338;               // +0x338
    L56E030 set_348;               // +0x348
    L56E030 rest_358;              // +0x358
    S56E030 sn_368;                // +0x368
    int f728;                      // +0x728
    Rules629B74* rules_72c;        // +0x72C
    int ctx_730;                   // +0x730
    short f734;                    // +0x734
    short f736;                    // +0x736
    int f738;                      // +0x738
    int failed_73c;                // +0x73C
    int SetNames_56F350(char* name, int setFile, char* file);
    C_vt629B74_56E030(int id, int fd);
};
// WIP: full size except 20 bytes; register roles only. The original keeps the
// zero in edi and &f728 / name_f8 in esi (ours swaps them: the zero web is
// coloured first and takes esi), and the inlined Grow computes cap+32 with
// `lea edi,[edx+0x20]` (ours `add edx,0x20; mov edi,edx`). Tried: f728 as a
// mem-init, pointer locals for &f728 / name_f8, a real vptr, 5 Grow spellings.
WIP_FUNC(0x56E030)
C_vt629B74_56E030::C_vt629B74_56E030(int id, int fd)
    : B56E030(0, id), ai_f0(0)
{
    f728 = 0;
    vtbl_00 = (void*)0x629b74;
    sub_4BE980(fd, &f0f4, 4);
    sub_4BE980(fd, &f2fc[0], 4);
    sub_4BE980(fd, &f2fc[2], 4);
    sub_4BE980(fd, &f2fc[3], 4);
    sub_4BE980(fd, f30c, 16);
    sub_4BE980(fd, f31c, 16);
    sub_4BE980(fd, &f32c, 4);
    sub_4BE980(fd, &f330, 4);
    sub_4BE980(fd, &f334, 4);
    if (g_6611fc >= 1.5f)
        sub_4BE980(fd, &f728, 4);
    int v;
    sub_4BE980(fd, &v, 4);
    sub_4BE980(fd, name_f8, v);
    name_f8[v] = 0;
    SetNames_56F350(name_f8, 0, 0);
    strcpy(file_1f9, g_662be0);
    int cnt;
    int i;
    sub_4BE980(fd, &cnt, 4);
    for (i = 0; i < cnt; i++) {
        sub_4BE980(fd, &v, 4);
        sns_338.AddInline(v);
    }
    sub_4BE980(fd, &cnt, 4);
    for (i = 0; i < cnt; i++) {
        sub_4BE980(fd, &v, 4);
        set_348.AddInline(v);
    }
    sub_4BE980(fd, &cnt, 4);
    for (i = 0; i < cnt; i++) {
        sub_4BE980(fd, &v, 4);
        rest_358.Add(v);
    }
    if (g_6611fc >= 9.71f)
        sub_4BE980(fd, &ctx_730, 4);
    f734 = 0;
    f736 = 0;
    f738 = 0;
    failed_73c = 0;
}
#endif

// 0x56E4F0 — destructor: the +0x368 sub-module (0x56CB50), the three
// buffers at +0x358/+0x348/+0x338, then the 0x61D6C8 base dtor (0x4119D0).
// local view kept: dtor views need the address in the class name.
class B56E4F0 { public: virtual void v0(); ~B56E4F0(); };
struct Buf56E4F0 {
    void* p; int n, cap, f0c;
    ~Buf56E4F0() { if (p) { sub_5F90B0(p); p = 0; } n = 0; cap = 0; f0c = 0; }
};
class Mod56E4F0 { public: __declspec(nothrow) ~Mod56E4F0(); };
class C_vt629B74_56E4F0 : public B56E4F0 {
public:
    char pad_04[0x338 - 4];
    Buf56E4F0 buf_338;            // +0x338
    Buf56E4F0 buf_348;            // +0x348
    Buf56E4F0 buf_358;            // +0x358
    Mod56E4F0 mod_368;            // +0x368
    ~C_vt629B74_56E4F0();
};
MATCH_FUNC(0x56E4F0)
C_vt629B74_56E4F0::~C_vt629B74_56E4F0()
{
}

// 0x56E5E0 — vtable +0x30 update: every tick refresh the victory-condition
// targets (first node of the player's condition list) and re-split the
// strategic numbers when the condition kind changed; retry one accepted
// number (0x4364F0) and re-apply the marked ones; select this AI for the
// rule globals; then run the .per rules (timed into +0x738), or, after a
// failed parse, show the "AI Script Error" box once.
// WIP: full size; one register choice differs. In the inlined Grow of
// rest_358.AddInline the original computes cap+32 in place (add ecx,0x20;
// cmp ecx,eax; mov ebx,ecx), ours coalesces it (lea ebx,[ecx+0x20]): 2 bytes
// short from +0x27C on, the rest is identical. Tried: 4 Grow spellings in a
// local copy, AddInline expanded by hand + permute.py (6x40, no gain).
// Batch 48 (ralog): cap+32 is an optimizer temp (k=0x3, prio 16, row 40) with
// only a copy preference for nc's ebx (own ebx-1; nc is coloured first), so it
// takes ebx; the orig's `add ecx,0x20` means it got cap's dying ecx instead. 12
// spellings of the ternary in a local AddInline copy (temp locals, if/else,
// `t += 32`, inline Max helpers, swapped compares) all keep the lea.
#include "engine-late/C_cluster_5C30C0.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_vt622060.hpp"
class EJ_Player552;
void SetPlayer_55A060(EJ_Player552* p);
void __cdecl sub_54FCF0(char* ai);
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
typedef int (__cdecl *Sprintf10_629B74)(char*, char*, char*, char*, int, char*, char*, char*, int, char*);
typedef int (__cdecl *Sprintf8_629B74)(char*, char*, char*, char*, int, char*, char*, char*);
// List55FA40::Ref with the original's [index + data] address order (the
// second sns_338 read in the 0x56CBD0 loop).
static inline int& Ref_56E5E0(List55FA40& l, int i)
{
    if (i > l.cap - 1)
        l.Grow(i + 1);
    return *(i + l.data);
}
WIP_FUNC(0x56E5E0)
int C_vt629B74::Update_56E5E0(int a1)
{
    char file[16];
    char player[16];
    char line[16];
    char err[256];
    char title[32];
    char msg[256];
    if (++this->f334 >= 0) {
        this->f334 = 0;
        int kind = 0xb;
        ScoreNode5C30C0* n = this->ai_f0->player_f0->score->Node_5D17B0(0);
        if (n) {
            kind = n->type;
            if (n->obj_28) {
                this->f2fc[0] = n->obj_28->id_4;
                this->f2fc[1] = n->obj_28->master->f10;
            }
            if (n->obj_24) {
                this->f2fc[2] = n->obj_24->id_4;
                this->f2fc[3] = n->obj_24->master->f10;
            }
            this->f30c[0] = n->x0;
            this->f30c[1] = n->y0;
            this->f30c[2] = 1.0f;
            this->f31c[0] = n->x1;
            this->f31c[1] = n->y1;
            this->f31c[2] = 1.0f;
            this->f32c = n->amount_1c;
            this->f330 = n->amount_20;
        }
        if (kind != this->f0f4)
            Refresh_56F470(kind);
    }
    int pick = -1;
    int best = 101;
    for (int i = 0; i < this->set_348.count; i++) {
        int score = 0;
        if (score < best) {
            pick = this->set_348.Ref(i);
            best = score;
        }
    }
    if (pick != -1 && this->sn_368.M_4364F0(this->ai_f0->player_5278, pick) == 1) {
        this->set_348.Remove(pick);
        this->rest_358.AddInline(pick);
    }
    for (int k = 0; k < this->sns_338.count; k++) {
        if (this->sn_368.Check_56CB60(this->ai_f0->player_5278, this->sns_338.Ref(k)) == -1)
            this->sn_368.Apply_56CBD0(this->ai_f0->player_5278, this->f0f4, Ref_56E5E0(this->sns_338, k));
    }
    SetPlayer_55A060((EJ_Player552*)this->ai_f0->player_5278);
    sub_54FCF0((char*)this->ai_f0->player_5278);
    if (this->rules_72c) {
        if (this->failed_73c) {
            this->failed_73c = 0;
            C_vt622060* panel = (C_vt622060*)g_66EA48.Get_49F620();
            if (!panel)
                return 1;
            switch (this->err_8c8) {
            case 0: strcpy(err, "ERR2012: Constant Already Defined"); break;
            case 1: strcpy(err, "ERR5001: File open failed"); break;
            case 2: strcpy(err, "ERR5002: File read failed"); break;
            case 3: strcpy(err, "ERR2005: Invalid identifier"); break;
            case 4: strcpy(err, "ERR2003: Invalid keyword"); break;
            case 5: strcpy(err, "ERR3001: Invalid preprocessor directive"); break;
            case 6: strcpy(err, "ERR6001: List full"); break;
            case 7: strcpy(err, "ERR2008: Missing arrow"); break;
            case 8: strcpy(err, "ERR2011: Missing closing parenthesis"); break;
            case 9: strcpy(err, "ERR2010: Missing closing quote"); break;
            case 10: strcpy(err, "ERR3006: Missing #end-if"); break;
            case 11: strcpy(err, "ERR2006: Missing file name"); break;
            case 12: strcpy(err, "ERR2004: Missing identifier"); break;
            case 13: strcpy(err, "ERR2002: Missing keyword"); break;
            case 14: strcpy(err, "ERR2007: Missing left-hand side (LHS) of the rule"); break;
            case 15: strcpy(err, "ERR2001: Missing opening parenthesis"); break;
            case 16: strcpy(err, "ERR3002: Missing preprocessor symbol"); break;
            case 17: strcpy(err, "ERR2009: Missing right-hand side (RHS) of the rule"); break;
            case 18: strcpy(err, "ERR8001: No rules"); break;
            case 19: strcpy(err, "ERR3003: Preprocessor nesting too deep"); break;
            case 20: strcpy(err, "ERR6002: Rule too long"); break;
            case 21: strcpy(err, "ERR6003: String table full"); break;
            case 22: strcpy(err, "ERR9000: Undocumented error"); break;
            case 23: strcpy(err, "ERR3004: Unexpected #else"); break;
            case 24: strcpy(err, "ERR3005: Unexpected #end-if"); break;
            case 26: strcpy(err, "ERR2013: Unexpected end-of-file"); break;
            default: strcpy(err, "ERR9001: Unexpected error"); break;
            }
            strcpy(title, "AI Script Error");
            strcpy(player, "Player");
            strcpy(file, "File");
            strcpy(line, "Line");
            if (this->line_844 != -1)
                ((Sprintf10_629B74)sub_5FCE14)(msg,
                    "                                           %s\n\n    %s %d\n    %s  %s.per\n    %s %d: %s",
                    title, player, this->ai_f0->player_5278->id_9c, file, this->f740, line, this->line_844, err);
            else
                ((Sprintf8_629B74)sub_5FCE14)(msg,
                    "                                           %s\n\n    %s %d\n    %s  %s.per\n    %s",
                    title, player, this->ai_f0->player_5278->id_9c, file, this->f740, err);
            if (this->text_848[0]) {
                strcat(msg, ": ");
                strcat(msg, this->text_848);
            }
            panel->M_4A5D40(msg, (int)(long)"OKDialog", 0x1c2, 0xb4, 0);
            return 1;
        }
        if (!this->ai_f0->player_5278->state_a2) {
            unsigned long t = timeGetTime();
            this->rules_72c->Run_40E530(this->ctx_730, &this->f734);
            this->f738 = timeGetTime() - t;
        }
    }
    return 1;
}

// 0x56EEF0 — attach the AI player; take the world rule engine and, unless
// noScript, open a rule context for it.
MATCH_FUNC(0x56EEF0)
void C_vt629B74::SetAi_56EEF0(Ai629B74* ai, int noScript)
{
    this->ai_f0 = ai;
    this->rules_72c = ai->player_5278->world_8c->rules_1f8;
    if (this->rules_72c && !noScript)
        this->ctx_730 = this->rules_72c->New_40ED90(1000);
}

// 0x56EF40 — save: the module fields, the strategy name (length + bytes) and
// the three strategic-number lists (count, then each entry).
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
static inline int& Ref_56EF40(List55FA40& l, int i)
{
    if (i > l.cap - 1)
        l.Grow(i + 1);
    return *(i + l.data);
}
static inline int& At2_56EF40(List55FA40& l, int i)
{
    if (i > l.cap - 1)
        l.Resize_440A20(i + 1);
    return l.data[i];
}
MATCH_FUNC(0x56EF40)
int C_vt629B74::Save_56EF40(int fd)
{
    int v;
    char buf[260];
    int i;
    sub_4BEBD0(fd, &f0f4, 4);
    sub_4BEBD0(fd, &f2fc[0], 4);
    sub_4BEBD0(fd, &f2fc[2], 4);
    sub_4BEBD0(fd, &f2fc[3], 4);
    sub_4BEBD0(fd, f30c, 16);
    sub_4BEBD0(fd, f31c, 16);
    sub_4BEBD0(fd, &f32c, 4);
    sub_4BEBD0(fd, &f330, 4);
    sub_4BEBD0(fd, &f334, 4);
    sub_4BEBD0(fd, &f728, 4);
    strcpy(buf, name_f8);
    v = strlen(buf);
    sub_4BEBD0(fd, &v, 4);
    sub_4BEBD0(fd, buf, strlen(buf));
    v = sns_338.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < sns_338.count; i++) {
        v = At2_56EF40(sns_338, i);
        sub_4BEBD0(fd, &v, 4);
    }
    v = set_348.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < set_348.count; i++) {
        v = Ref_56EF40(set_348, i);
        sub_4BEBD0(fd, &v, 4);
    }
    v = rest_358.count;
    sub_4BEBD0(fd, &v, 4);
    for (i = 0; i < rest_358.count; i++) {
        v = Ref_56EF40(rest_358, i);
        sub_4BEBD0(fd, &v, 4);
    }
    sub_4BEBD0(fd, &ctx_730, 4);
    return 1;
}


MATCH_FUNC(0x56F2D0)
char* C_vt629B74::Get_56F2D0()
{
    return (char*)this + 0xf8;
}

// 0x56F2E0 — rule-engine file resolver: "<ai dir><name>.per" if it opens
// (not for RandomGame), else "data\load\<name>.per".
MATCH_FUNC(0x56F2E0)
char* __cdecl C_vt629B74::Resolve_56F2E0(char* out, char* name)
{
#ifndef MATCHED_NATIVE
    if (g_75fad4 == 0) {
        ((Sprintf4_629B74)sub_5FCE14)(out, "%s%s.per",
            (char*)g_6645c4->field_24 + 0x156c, name);
        void* f = sub_5FCE01(out, "rb");
        if (f) {
            sub_5FCD00(f);
            return out;
        }
    }
    ((Sprintf3_629B74)sub_5FCE14)(out, "data\\load\\%s.per", name);
#endif
    return out;
}

// 0x56F350 — set the script name (if setFile) and the strategy name; 1 if a
// non-empty strategy name was given.
MATCH_FUNC(0x56F350)
int C_vt629B74::SetNames_56F350(char* name, int setFile, char* file)
{
    if (setFile) {
        strncpy(this->file_1f9, file, 0x100);
        this->file_1f9[0x100] = 0;
    }
    if (name && *name) {
        strncpy(this->name_f8, name, 0xff);
        return 1;
    }
    return 0;
}

// 0x56F3B0 — parse the .per script into the rule context; on failure free
// the context and flag it. 1 unless the parse failed.
#pragma intrinsic(strcmp)
MATCH_FUNC(0x56F3B0)
int C_vt629B74::Load_56F3B0()
{
    this->failed_73c = 0;
    if (this->file_1f9[0] == 0)
        return 1;
    g_75fad4 = strcmp(this->file_1f9, "RandomGame") == 0;
    if (this->rules_72c->Parse_40EEA0(this->ctx_730, this->file_1f9, Resolve_56F2E0, this->f740) == 0) {
        this->rules_72c->Free_40EE00(this->ctx_730);
        this->failed_73c = 1;
        return 0;
    }
    return 1;
}
#pragma function(strcmp)

// 0x56F470 — rebuild the strategic-number lists: the fixed set to check, then
// split the ones 0x56CB60 marks (-2) by whether 0x56CBD0 accepts them.
MATCH_FUNC(0x56F470)
void C_vt629B74::Refresh_56F470(int arg)
{
    this->f0f4 = arg;
    this->sns_338.Clear();
    this->sns_338.AddNew(1);
    this->sns_338.AddNew(2);
    this->sns_338.AddNew(0xc);
    this->sns_338.AddNew(0xd);
    this->sns_338.AddNew(0xe);
    this->sns_338.AddNew(0x10);
    this->sns_338.AddNew(0x11);
    this->sns_338.AddNew(0x12);
    this->sns_338.AddNew(0x15);
    this->sns_338.AddNew(0x16);
    this->sns_338.AddNew(0x17);
    this->sns_338.AddNew(0x18);
    this->sns_338.AddNew(0x19);
    this->sns_338.AddUnique_568000(0x1a);
    this->sns_338.AddUnique_568000(0x1b);
    this->sns_338.AddUnique_568000(0x1c);
    this->sns_338.AddUnique_568000(0x1d);
    this->sns_338.AddUnique_568000(0x1e);
    this->sns_338.AddUnique_568000(0x1f);
    this->sns_338.AddUnique_568000(0x20);
    this->sns_338.AddUnique_568000(0x21);
    this->sns_338.AddUnique_568000(0x22);
    this->sns_338.AddUnique_568000(0x23);
    this->sns_338.AddUnique_568000(0x24);
    this->sns_338.AddUnique_568000(0x25);
    this->sns_338.AddUnique_568000(0x26);
    this->sns_338.AddUnique_568000(0x27);
    this->sns_338.AddUnique_568000(0x28);
    this->sns_338.AddUnique_568000(0x29);
    this->sns_338.AddUnique_568000(0x2a);
    this->sns_338.AddUnique_568000(0x2b);
    this->sns_338.AddUnique_568000(0x2c);
    this->sns_338.AddUnique_568000(0x2d);
    this->sns_338.AddUnique_568000(0x2e);
    this->sns_338.AddUnique_568000(0x2f);
    this->sns_338.AddUnique_568000(0x30);
    this->sns_338.AddUnique_568000(0x31);
    for (int i = 0; i < this->sns_338.count; i++) {
        C_vt629B70* sn = &this->sn_368;
        if (sn->Check_56CB60(this->ai_f0->player_5278, *this->sns_338.At_56F940(i)) == -2) {
            if (sn->Apply_56CBD0(this->ai_f0->player_5278, this->f0f4, *this->sns_338.At_56F940(i)) == 1)
                this->set_348.AddUnique_568000(*this->sns_338.At_56F940(i));
            else
                this->rest_358.AddUnique_568000(*this->sns_338.At_56F940(i));
        }
    }
}
