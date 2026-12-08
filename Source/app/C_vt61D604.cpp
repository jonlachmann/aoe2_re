#include "C_vt61D604.hpp"
#include "matched_mem.h"
#include <string.h>

extern "C" void __cdecl sub_5FCB40(char* dst, char* src, int n);   // strncpy
typedef int (__cdecl* Fn5FD11E)(char* buf, char* fmt, void* args); // vsprintf
typedef int (__cdecl* Fn5FD58E_3)(void* f, const char* fmt, int a);
typedef int (__cdecl* Fn5FD58E_5)(void* f, const char* fmt, int a, char* b, char* c);
extern "C" int __cdecl sub_5FD11E(char* buf, char* fmt, void* args);
extern "C" int __cdecl sub_5FD58E(void* f, const char* fmt, ...);
extern "C" int __cdecl sub_5FD481(void* f);

// 0x4111C0 — log the AI-module diagnostic string and return -1.
MATCH_FUNC(0x4111C0)
int C_vt61D608::M_4111C0(int a1)
{
    Log_411630(this, (char*)0x64d3d8, a1);
    return -1;
}

MATCH_FUNC(0x4113A0)
C_vt61D604* C_vt61D604::Init_4113A0(char* name, int id)
{
    this->field_04 = id;
    this->vtbl_00 = (void*)0x61d604;
    if (name != 0)
        sub_5FCB40(this->name_08, name, 0x3f);
    else
        strcpy(this->name_08, (char*)ADDR(0x662be0));
    return this;
}


// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td411420 {
public:
    void Other_411420();
};
class Sd411400 {
public:
    Sd411400* D_411400(int flags);
};
MATCH_FUNC(0x411400)
Sd411400* Sd411400::D_411400(int flags)
{
    ((Td411420*)this)->Other_411420();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x411420)
void C_vt61D604::SetVt_411420()
{
    *(int*)((char*)this + 0x0) = 0x61d604;
}

MATCH_FUNC(0x411450)
C_vt61D608* C_vt61D608::Init_411450(char* name, int id, int player, int a4)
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
    strcpy(this->name_50, (char*)ADDR(0x64d074));
    this->field_a4 = 0;
    return this;
}

// 0x4114F0 — AI module base teardown: reinstall the 0x61D608 vtable, close
// the shared log file (0x662BE8) when this module opened it (+0x9C), clear
// +0xA0 and reset the named subobject's vtable (0x411420).
extern "C" int __cdecl sub_5FCD00(void* f);   // fclose
MATCH_FUNC(0x4114F0)
void C_vt61D608::Dtor_4114F0()
{
    this->vtbl_00 = (void*)0x61d608;
    if (this->field_9c != 0 && *(void**)ADDR(0x662be8) != 0) {
        sub_5FCD00(*(void**)ADDR(0x662be8));
        *(void**)ADDR(0x662be8) = 0;
    }
    this->field_a0 = 0;
    this->named_04.SetVt_411420();
}

MATCH_FUNC(0x411540)
void C_vt61D608::SetName_411540(int player, char* name)
{
    this->field_4c = player;
    if (name != 0)
        sub_5FCB40(this->name_50, name, 0x3f);
    else
        strcpy(this->name_50, (char*)ADDR(0x64d074));
}

extern "C" void* __cdecl sub_5FCE01(char* path, char* mode);   // fopen
extern "C" void __cdecl sub_5FD3A5(int* t);                    // time
extern "C" void* __cdecl sub_5FD245(int* t);                   // localtime
extern "C" char* __cdecl sub_5FD16F(void* tm);                 // asctime
typedef void (__cdecl* FnLog411630_3)(C_vt61D608* m, char* fmt, char* a);
typedef void (__cdecl* FnLog411630_2)(C_vt61D608* m, char* fmt);

// 0x4115A0 — enable/disable the shared AI log file: open it with the two log
// path/name strings and log the time string + default name, or close it.
MATCH_FUNC(0x4115A0)
void C_vt61D608::SetLog_4115A0(int a1)
{
    this->field_9c = a1;
    if (a1 != 0) {
        if (*(void**)ADDR(0x662be8) == 0) {
            *(void**)ADDR(0x662be8) = sub_5FCE01((char*)ADDR(0x64d428), (char*)ADDR(0x64d438));
            int t;
            sub_5FD3A5(&t);
            char* s = sub_5FD16F(sub_5FD245(&t));
            ((FnLog411630_3)C_vt61D608::Log_411630)(this, (char*)ADDR(0x64d404), s);
            ((FnLog411630_2)C_vt61D608::Log_411630)(this, (char*)ADDR(0x662be0));
        }
    } else {
        if (*(void**)ADDR(0x662be8) != 0) {
            sub_5FCD00(*(void**)ADDR(0x662be8));
            *(void**)ADDR(0x662be8) = 0;
        }
    }
}

MATCH_FUNC(0x411630)
void __cdecl C_vt61D608::Log_411630(C_vt61D608* m, char* fmt, ...)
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
