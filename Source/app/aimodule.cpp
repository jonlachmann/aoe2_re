// aimodule.cpp: TU029 of the original link order (0x411450-0x411840), low confidence; name: inferred: core vt:0x61D608 AIModule.
// Classes: vt:0x61D608
// Assembled by Scripts/tu_move.py from Source/app/C_vt61D328.cpp, Source/app/C_vt61D604.cpp, Source/app/C_vt61D6C4.cpp, Source/app/free_app.cpp; functions in address order (docs/source_layout.md).
// Left in their files (boundary not settled by the evidence): 0x4116E0, 0x411760, 0x411820.

// ---- from Source/app/C_vt61D604.cpp
#include "C_vt61D604.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "matched_mem.h"
#include <string.h>

extern "C" void __cdecl sub_5FCB40(char* dst, char* src, int n);   // strncpy
typedef int (__cdecl* Fn5FD11E)(char* buf, char* fmt, void* args); // vsprintf
typedef int (__cdecl* Fn5FD58E_3)(void* f, const char* fmt, int a);
typedef int (__cdecl* Fn5FD58E_5)(void* f, const char* fmt, int a, char* b, char* c);
extern "C" int __cdecl sub_5FD11E(char* buf, char* fmt, void* args);
extern "C" int __cdecl sub_5FD58E(void* f, const char* fmt, ...);
extern "C" int __cdecl sub_5FD481(void* f);

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

// 0x4114F0 — AI module base teardown: reinstall the 0x61D608 vtable, close
// the shared log file (0x662BE8) when this module opened it (+0x9C), clear
// +0xA0 and reset the named subobject's vtable (0x411420).
extern "C" int __cdecl sub_5FCD00(void* f);   // fclose

extern "C" void* __cdecl sub_5FCE01(char* path, char* mode);   // fopen
extern "C" void __cdecl sub_5FD3A5(int* t);                    // time
extern "C" void* __cdecl sub_5FD245(int* t);                   // localtime
extern "C" char* __cdecl sub_5FD16F(void* tm);                 // asctime
typedef void (__cdecl* FnLog411630_3)(AIModule* m, char* fmt, char* a);
typedef void (__cdecl* FnLog411630_2)(AIModule* m, char* fmt);

// ---- from Source/app/C_vt61D328.cpp
#include "C_vt61D328.hpp"
#include "globals.hpp"   // structure pass 2: named guest data

#ifndef MATCHED_NATIVE
// 0x40A480 — "Build AI" module constructor (vtable 0x61D328, id 0x3E9): AI
// module base 0x411450, an empty build list (sentinel node at +0xF0, ctor
// 0x40A190) and four names ("" and three "None").
#include <string.h>
#include "matched_mem.h"
#endif

// 0x40A5E0 — "Build AI" module load ctor (a1, fd): AI module base 0x411450,
// empty build list, then read the next id, the four names, +0x5AC, the
// entry count (from 11.02; else the next id) and each entry: name and 22
// fields, a byte, and +0xB0 (from 10.87). Only entries whose Get_40A330 value
// is 0 are rebuilt (new 0x40A220 node + setters) and linked at the tail.
#ifndef MATCHED_NATIVE
extern float g_6611fc;
#endif

// 0x40AAA0 — "Build AI" module destructor: vtable 0x61D328, delete the build
// list nodes (0x40B440), then the members: the +0x5B0 block (inline free),
// the +0xF0 sentinel (0x40A2F0) and the AI module base (0x4114F0).

// 0x40AB40 — save: next id, the four names, +0x5AC, then the build list
// (count, and per entry its name and every field through its getters).
#ifndef MATCHED_NATIVE
#include "C_vt61D324.hpp"
#endif

// 0x40B060 — log the plan name and every build-list entry (two formats by
// its +0x84 flag).
#ifndef MATCHED_NATIVE
#include "C_vt61D324.hpp"
typedef void (__cdecl* FnLog3_40B060)(BuildAIModule* m, char* fmt, char* a);
typedef void (__cdecl* FnLog15_40B060)(BuildAIModule* m, char* fmt, int a1, char* a2, int a3,
                                       int a4, int a5, int a6, int a7, int a8, int a9,
                                       int a10, int a11, int a12, int a13);
#endif

// 0x40B1A0 — append a build-list entry (new 0x40A220 node, id = +0x1A4++):
// kind 6 gets the fixed name and a 3x3 footprint, otherwise the object
// type's name and twice its radii; reset its counters and link it at the
// tail of the +0xF0 list.

// Build list (+0xF0 sentinel node; next +0x15C, prev +0x160) helpers.

MATCH_FUNC(0x411450)
AIModule* AIModule::Init_411450(char* name, int id, int player, int a4)
{
    this->named_04.Init_4113A0(name, id);
    this->field_4c = player;
    this->field_90 = 0;
    this->field_94 = 0;
    this->field_98 = 0;
    this->field_9c = 0;
    this->field_a0 = 0;
    this->field_e4 = 5;
    this->field_e8 = 0x32;
    this->field_ec = 0;
    this->vtbl_00 = (void*)0x61d608;
    strcpy(this->name_50, g_str_unknown_64D074);
    this->field_a4 = 0;
    return this;
}

MATCH_FUNC(0x4114F0)
void AIModule::Dtor_4114F0()
{
    this->vtbl_00 = (void*)0x61d608;
    if (this->field_9c != 0 && g_662BE8 != 0) {
        sub_5FCD00(g_662BE8);
        g_662BE8 = 0;
    }
    this->field_a0 = 0;
    this->named_04.SetVt_411420();
}

MATCH_FUNC(0x411540)
void AIModule::SetName_411540(int player, char* name)
{
    this->field_4c = player;
    if (name != 0)
        sub_5FCB40(this->name_50, name, 0x3f);
    else
        strcpy(this->name_50, g_str_unknown_64D074);
}

MATCH_FUNC(0x411590)
int BuildAIModule::Get_411590()
{
    return this->field_98;
}

// 0x4115A0 — enable/disable the shared AI log file: open it with the two log
// path/name strings and log the time string + default name, or close it.
MATCH_FUNC(0x4115A0)
void AIModule::SetLog_4115A0(int a1)
{
    this->field_9c = a1;
    if (a1 != 0) {
        if (g_662BE8 == 0) {
            g_662BE8 = sub_5FCE01(g_str_c_aoeai_txt_64D428, g_str_wa_64D438);
            int t;
            sub_5FD3A5(&t);
            char* s = sub_5FD16F(sub_5FD245(&t));
            ((FnLog411630_3)AIModule::Log_411630)(this, g_str_common_ai_history_file_start_64D404, s);
            ((FnLog411630_2)AIModule::Log_411630)(this, g_str_empty_662BE0);
        }
    } else {
        if (g_662BE8 != 0) {
            sub_5FCD00(g_662BE8);
            g_662BE8 = 0;
        }
    }
}

MATCH_FUNC(0x411630)
void __cdecl AIModule::Log_411630(AIModule* m, char* fmt, ...)
{
#ifndef MATCHED_NATIVE
    char buf[0x400];
    if (*(int*)0x64d4d0 == -1 || *(int*)0x64d4d0 == m->field_4c)
    {
        if (*(void**)0x662be8 != 0)
        {
            sub_5FD11E(buf, fmt, (char*)&fmt + 4);
            if (strlen(buf) != 0)
                ((Fn5FD58E_5)sub_5FD58E)(*(void**)0x662be8, (const char*)0x64d444, m->field_4c, m->named_04.name_08, buf);
            else
                ((Fn5FD58E_3)sub_5FD58E)(*(void**)0x662be8, (const char*)0x64d43c, m->field_4c);
            sub_5FD481(*(void**)0x662be8);
        }
    }
#endif
}
