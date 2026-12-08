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

class S56GetBulk {
public:
    char* Get_56F2D0();
};

MATCH_FUNC(0x56F2D0)
char* S56GetBulk::Get_56F2D0()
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
        SN629B74* sn = (SN629B74*)&this->sn_368;
        if (sn->Check_56CB60(this->ai_f0->player_5278, *this->sns_338.At_56F940(i)) == -2) {
            if (sn->Apply_56CBD0(this->ai_f0->player_5278, this->f0f4, *this->sns_338.At_56F940(i)) == 1)
                this->set_348.AddUnique_568000(*this->sns_338.At_56F940(i));
            else
                this->rest_358.AddUnique_568000(*this->sns_338.At_56F940(i));
        }
    }
}
