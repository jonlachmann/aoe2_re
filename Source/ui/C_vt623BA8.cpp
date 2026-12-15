// C_vt623BA8 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "C_vt623BA8.hpp"
#include "matched_mem.h"


// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

// 0x4CBD80 — tail-call forwarder to 0x4C5640.
extern void sub_4C5640();

// 0x4CBD40 — two-argument constructor wrapper installing vtable 0x623BA8.
extern char g_vt_623BA8;
class Tc4C5540 {
public:
    void Other_4C5540(int a1, int a2);
};
MATCH_FUNC(0x4CBD40)
C_vt623BA8* C_vt623BA8::Init_4CBD40(int a1, int a2)
{
    ((Tc4C5540*)this)->Other_4C5540(a1, a2);
    *(void**)this = &g_vt_623BA8;
    return this;
}

class Td4cbd80 {
public:
    void Other_4cbd80();
};
MATCH_FUNC(0x4CBD60)
C_vt623BA8* C_vt623BA8::D_4CBD60(int flags)
{
    ((Td4cbd80*)this)->Other_4cbd80();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
MATCH_FUNC(0x4CBD80)
void __cdecl sub_4CBD80()
{
    sub_4C5640();
}

// 0x4CBD90 — derived RMS script setup (overrides 0x4C65B0): run the base,
// then #define the game-setting labels: map size (strings 0x21FC..0x2201 by
// 0x5BAD70), 0x2202 unless 0x5BB0F0, then 0x2208 / 0x2203 / the 0x5BB110
// victory label (1 -> 0x2206, 2 -> 0x2205, 3 -> 0x2204, else 0x2207).
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
MATCH_FUNC(0x4CBD90)
void C_vt623BA8::DefineCommands_4CBD90()
{
    DefineCommands_4C65B0();
    switch (g_6645c4->Get_5BAD70())
    {
    case 0: DefineLabel_4C7540(g_6645c4->GetStringStatic_020(0x21fc), 1, 0, 0, 0, 0, 0); break;
    case 1: DefineLabel_4C7540(g_6645c4->GetStringStatic_020(0x21fd), 1, 0, 0, 0, 0, 0); break;
    case 2: DefineLabel_4C7540(g_6645c4->GetStringStatic_020(0x21fe), 1, 0, 0, 0, 0, 0); break;
    case 3: DefineLabel_4C7540(g_6645c4->GetStringStatic_020(0x21ff), 1, 0, 0, 0, 0, 0); break;
    case 4: DefineLabel_4C7540(g_6645c4->GetStringStatic_020(0x2200), 1, 0, 0, 0, 0, 0); break;
    case 5: DefineLabel_4C7540(g_6645c4->GetStringStatic_020(0x2201), 1, 0, 0, 0, 0, 0); break;
    }
    if (!g_6645c4->Get_5BB0F0())
        DefineLabel_4C7540(g_6645c4->GetStringStatic_020(0x2202), 1, 0, 0, 0, 0, 0);
    if (g_6645c4->Get_5BB150())
        DefineLabel_4C7540(g_6645c4->GetStringStatic_020(0x2208), 1, 0, 0, 0, 0, 0);
    else if (g_6645c4->Get_5BB140())
        DefineLabel_4C7540(g_6645c4->GetStringStatic_020(0x2203), 1, 0, 0, 0, 0, 0);
    else
    {
        switch (g_6645c4->Get_5BB110())
        {
        case 1: DefineLabel_4C7540(g_6645c4->GetStringStatic_020(0x2206), 1, 0, 0, 0, 0, 0); break;
        case 2: DefineLabel_4C7540(g_6645c4->GetStringStatic_020(0x2205), 1, 0, 0, 0, 0, 0); break;
        case 3: DefineLabel_4C7540(g_6645c4->GetStringStatic_020(0x2204), 1, 0, 0, 0, 0, 0); break;
        default: DefineLabel_4C7540(g_6645c4->GetStringStatic_020(0x2207), 1, 0, 0, 0, 0, 0); break;
        }
    }
}
