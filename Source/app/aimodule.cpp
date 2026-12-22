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

class Td40aaa0 {
public:
    void Other_40aaa0();
};
#ifndef MATCHED_NATIVE
// 0x40A480 — "Build AI" module constructor (vtable 0x61D328, id 0x3E9): AI
// module base 0x411450, an empty build list (sentinel node at +0xF0, ctor
// 0x40A190) and four names ("" and three "None").
#include <string.h>
#include "matched_mem.h"
class T_40A480 : public B40A480 {
public:
    N40A480 list_f0;              // +0xF0
    int pad_1a0;                  // +0x1A0
    int field_1a4;                // +0x1A4
    char name_1a8[0x101];         // +0x1A8
    char name_2a9[0x101];         // +0x2A9
    char name_3aa[0x101];         // +0x3AA
    char name_4ab[0x101];         // +0x4AB
    int field_5ac;                // +0x5AC
    int field_5b0;                // +0x5B0
    int field_5b4;                // +0x5B4
    int field_5b8;                // +0x5B8
    int field_5bc;                // +0x5BC

    T_40A480(int a1, int a2);
};
#endif

// 0x40A5E0 — "Build AI" module load ctor (a1, fd): AI module base 0x411450,
// empty build list, then read the next id, the four names, +0x5AC, the
// entry count (from 11.02; else the next id) and each entry: name and 22
// fields, a byte, and +0xB0 (from 10.87). Only entries whose Get_40A330 value
// is 0 are rebuilt (new 0x40A220 node + setters) and linked at the tail.
#ifndef MATCHED_NATIVE
extern float g_6611fc;
class N40A5E0 {
public:
    N40A5E0(int kind, int type, int id, int a4, int a5, int a6, char* name, float w, float h,
            float z, int a11, int a12, int a13, int a14);   // 0x40A220
    void SetInt_40A3B0(int v);
    void SetInt_40A3A0(int v);
    void SetInt_40A3C0(int v);
    void SetInt_40A180(int v);
    void SetInt_5BFB20(int v);
    void SetX_40A150(float v);
    void SetY_40A160(float v);
    void SetZ_40A170(float v);
    void SetInt_40A420(int v);
    void SetInt_40A440(int v);
    void SetInt_40A450(int v);
    void SetByte_40A470(unsigned char v);
    char pad_00[0x6c];
    N40A5E0* next_6c;             // +0x6C
    N40A5E0* prev_70;             // +0x70
    char pad_74[0xb0 - 0x74];
    int field_b0;                 // +0xB0
};
#endif

// 0x40AAA0 — "Build AI" module destructor: vtable 0x61D328, delete the build
// list nodes (0x40B440), then the members: the +0x5B0 block (inline free),
// the +0xF0 sentinel (0x40A2F0) and the AI module base (0x4114F0).
#ifndef MATCHED_NATIVE
class B40AAA0 {
public:
    virtual void v0();
    ~B40AAA0();                   // 0x4114F0
    char pad_04[0xf0 - 4];
};
class N40AAA0 {
public:
    ~N40AAA0();                   // 0x40A2F0
    char pad_00[0xb0];
};
struct A40AAA0 {
    void* p_00;
    int a_04;
    int b_08;
    int c_0c;
    ~A40AAA0()
    {
        if (p_00) {
            sub_5F90B0(p_00);
            p_00 = 0;
        }
        a_04 = 0;
        b_08 = 0;
        c_0c = 0;
    }
};
class T_40AAA0 : public B40AAA0 {
public:
    virtual void v0();
    N40AAA0 list_f0;              // +0xF0
    char pad_1a0[0x5b0 - 0x1a0];
    A40AAA0 block_5b0;            // +0x5B0
    ~T_40AAA0();
};
#endif

// 0x40AB40 — save: next id, the four names, +0x5AC, then the build list
// (count, and per entry its name and every field through its getters).
#ifndef MATCHED_NATIVE
#include "C_vt61D324.hpp"
class N40AB40 : public C_vt61D324 {
public:
    int Get_48F970();
    int Get_47D9F0();
    int GetX_47DA00();
    int Get_47ADA0();
    int Get_40A390();
};
#endif

// 0x40B060 — log the plan name and every build-list entry (two formats by
// its +0x84 flag).
#ifndef MATCHED_NATIVE
#include "C_vt61D324.hpp"
class N40B060 : public C_vt61D324 {
public:
    int Get_48F970();
    int Get_47D9F0();
    int GetX_47DA00();
    int Get_47ADA0();
};
typedef void (__cdecl* FnLog3_40B060)(BuildAIModule* m, char* fmt, char* a);
typedef void (__cdecl* FnLog15_40B060)(BuildAIModule* m, char* fmt, int a1, char* a2, int a3,
                                       int a4, int a5, int a6, int a7, int a8, int a9,
                                       int a10, int a11, int a12, int a13);
#endif

// 0x40B1A0 — append a build-list entry (new 0x40A220 node, id = +0x1A4++):
// kind 6 gets the fixed name and a 3x3 footprint, otherwise the object
// type's name and twice its radii; reset its counters and link it at the
// tail of the +0xF0 list.
#ifndef MATCHED_NATIVE
class T40B1A0Type {
public:
    char pad_00[8];
    char* name_08;                // +0x08
    char pad_0c[0x34 - 0xc];
    float radius_x_34;            // +0x34
    float radius_y_38;            // +0x38
};
class T40B1A0Owner {
public:
    char pad_00[0x74];
    T40B1A0Type** types_74;       // +0x74
};
class N40B1A0 {
public:
    N40B1A0(int kind, int type, int id, int a4, int a5, int a6, char* name, float w, float h,
            float z, int a11, int a12, int a13, int a14);   // 0x40A220
    void SetInt_40A3B0(int v);
    void SetInt_40A3A0(int v);
    void SetInt_40A3C0(int v);
    void SetInt_40A180(int v);
    void SetInt_5BFB20(int v);
    void SetX_40A150(float v);
    void SetY_40A160(float v);
    void SetZ_40A170(float v);
    void SetInt_40A420(int v);
    void SetInt_40A440(int v);
    void SetInt_40A450(int v);
    void SetByte_40A470(unsigned char v);
    char pad_00[0x6c];
    N40B1A0* next_6c;             // +0x6C
    N40B1A0* prev_70;             // +0x70
    char pad_74[0xb0 - 0x74];
    int field_b0;                 // +0xB0
};
#endif

// Build list (+0xF0 sentinel node; next +0x15C, prev +0x160) helpers.
#ifndef MATCHED_NATIVE
class N40B3B0 {
public:
    virtual void Delete(int flags);             // +0x00
    char pad_04[0x6c - 4];
    N40B3B0* next_6c;             // +0x6C
    N40B3B0* prev_70;             // +0x70
    char pad_74[0xb0 - 0x74];
    int Id_47DA00();
    int Get_48F970();
    int Get_40A310();
    int Get_40A320();
    int Get_40A330();
};

#endif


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
