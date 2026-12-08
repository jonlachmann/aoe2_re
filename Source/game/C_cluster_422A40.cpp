// C_cluster_422A40 — bodies moved out of free_game.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "game/S422D50.hpp"
#include "game/T4ED280Global.hpp"
#include "game/C_global_66451C.hpp"
#include "sim/C_vt62C1E0.hpp"
#include <string.h>

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

// 0x422D00 — release the 51 pointer slots at +0x54, then clear +0x124.
class Sr422D00 {
public:
    char pad_00[0x54];
    void* array_54[0x33];         // +0x54..+0x11F
    char pad_120[0x124 - 0x120];
    int field_124;                // +0x124
    void M_422D00();
};

// 0x422980 — initialize the S422D50-derived grid object: zero the two 10-entry
// arrays, `new` a 0x198 name object through the matched 0x58A780 initializer
// (argument is g_6645C4+0x80), store it at +0x128, set +0 to the caller's
// context pointer, zero +0x120, clear the 51-entry +0x54 array, zero +0x124 and
// run the matched 0x422D50(0..9, 0) seed loop. Returns this.
class TG6645L {
public:
    char pad_00[0x80];
    int field_80;
    int Get_80() const { return field_80; }   // inline getter: needed for the arg register
};
class S422980Name {
public:
    char pad_00[0x198];
    S422980Name(int a1);
};
class S422980 : public S422D50 {
public:
    int field_120;                // +0x120
    int field_124;                // +0x124
    void* field_128;              // +0x128
    S422980* Init_422980(int a1);
};
// The 0x58A780 ctor argument must come through an inline const getter: a plain
// ->field_80 read makes VC6 load it into edx instead of the original's ecx.
#pragma intrinsic(memset)
MATCH_FUNC(0x422980)
S422980* S422980::Init_422980(int a1)
{
    memset(arr_04, 0, sizeof(arr_04));
    memset(arr_2c, 0, sizeof(arr_2c));
    S422980Name* p = new S422980Name(((TG6645L*)g_6645c4)->Get_80());
    *(int*)((char*)this) = a1;
    field_128 = (void*)p;
    field_120 = 0;
    for (int i3 = 0; i3 < 51; i3++)
        arr_54[i3] = 0;
    field_124 = 0;
    for (int i4 = 0; i4 <= 9; i4++)
        M_422D50(i4, 0);
    return this;
}
#pragma function(memset)

// 0x422A40 — helper call then release the pointer field at +0x128.
class Tr422D00 {
public:
    void Other_422D00();
};
class Tr58A7E0 {
public:
    void Other_58A7E0();
};
class Sr422A40 {
public:
    char pad_00[0x128];
    Tr58A7E0* field_128;          // +0x128
    void M_422A40();
};
extern void __cdecl sub_5F90B0(void* p);
MATCH_FUNC(0x422A40)
void Sr422A40::M_422A40()
{
    ((Tr422D00*)this)->Other_422D00();
    Tr58A7E0* p = this->field_128;
    if (p) {
        p->Other_58A7E0();
        sub_5F90B0(p);
    }
}

MATCH_FUNC(0x422A70)
int T4ED280Global::M_422A70()
{
    return *(int*)((char*)this + 0x128);
}

// 0x422A80 — chat log: append "<prefix><from>: <text>" (or "<prefix><text>")
// to the 51-slot ring at +0x54, post 0x400/(0x17D5|0x17D6) to the window at +0,
// and echo the line to the on-screen chat object at +0x128 (0x58A810) unless
// the sender is muted in +0x2C. A leading ';' marks a system line (prefix 0x2F4C).
class Tr58A810 {
public:
    void Show_58A810(char* text, unsigned char own);
};
class Sr422A80 : public S422D50 {
public:
    int field_120;                // +0x120 ring wrapped
    int field_124;                // +0x124 ring index
    Tr58A810* field_128;          // +0x128
    int Add_422A80(const char* from, const char* text, int player, int priv);
};
extern int (__stdcall* g_61C32C)(void* hwnd, int msg, int w, unsigned int l); // PostMessageA
extern char g_662BE0[];
typedef int (__cdecl* Sprintf3_422A80)(char* buf, const char* fmt, const char* a, const char* b, const char* c);
typedef int (__cdecl* Sprintf2_422A80)(char* buf, const char* fmt, const char* a, const char* b);
extern "C" int __cdecl sub_5FCE14(char* buf, const char* fmt, ...);
extern "C" void* sub_5F8FF0(int n, int size);

MATCH_FUNC(0x422A80)
int Sr422A80::Add_422A80(const char* from, const char* text, int player, int priv)
{
#ifndef MATCHED_NATIVE
    char prefix[0x400];
    char msg[0x800];
    if (*text == ';') {
        memcpy(msg, text + 1, strlen(text) - 1);
        strcpy(prefix, g_6645c4->slot08_41C900(0x2f4c));
        msg[strlen(text) - 1] = 0;
    } else {
        strcpy(msg, text);
        strcpy(prefix, g_662BE0);
    }
    if (!msg)
        return 0;
    if (++field_124 > 0x32) {
        field_124 = 0;
        field_120 = 1;
    }
    if (arr_54[field_124])
        sub_5F90B0((void*)arr_54[field_124]);
    int len = strlen(msg) + 1;
    if (from)
        len += strlen(from) + 2;
    len += strlen(prefix);
    arr_54[field_124] = (int)sub_5F8FF0(len, 1);
    if (!arr_54[field_124])
        return 0;
    if (from)
        ((Sprintf3_422A80)sub_5FCE14)((char*)arr_54[field_124], "%s%s: %s", prefix, from, msg);
    else
        ((Sprintf2_422A80)sub_5FCE14)((char*)arr_54[field_124], "%s%s", prefix, msg);
    if (priv)
        g_61C32C(*(void**)pad_00, 0x400, 0x17d6, field_124);
    else
        g_61C32C(*(void**)pad_00, 0x400, 0x17d5, field_124);
    if (field_128) {
        if (player == -1 || !arr_2c[player])
            field_128->Show_58A810(msg, player == g_664520->M_42D470());
    }
    return 1;
#else
    return 0;
#endif
}

MATCH_FUNC(0x422CE0)
int S422D50::M_422CE0(int i)
{
    if (i >= 0 && i <= 0x32)
        return arr_54[i];
    return 0;
}
MATCH_FUNC(0x422D00)
void Sr422D00::M_422D00()
{
    for (int i = 0; i < 0x33; ++i) {
        void* p = array_54[i];
        if (p)
            sub_5F90B0(p);
        array_54[i] = 0;
    }
    field_124 = 0;
}

class S42SetBulk {
public:
    void SetInt_422D40(int v);
};

MATCH_FUNC(0x422D40)
void S42SetBulk::SetInt_422D40(int v)
{
    *(int*)((char*)this + 0x0) = v;
}

MATCH_FUNC(0x422D50)
void S422D50::M_422D50(int i, int v)
{
    if (i > 0 && i <= 9)
        arr_04[i] = v;
}

MATCH_FUNC(0x422D70)
int S422D50::M_422D70(int i)
{
    if (i >= 0 && i <= 9)
        return arr_04[i];
    return 0;
}

MATCH_FUNC(0x422D90)
void S422D50::M_422D90(int i, int v)
{
    if (i > 0 && i <= 9)
        arr_2c[i] = v;
}

MATCH_FUNC(0x422DB0)
int S422D50::M_422DB0(int i)
{
    if (i >= 0 && i <= 9)
        return arr_2c[i];
    return 0;
}

// sub_422DD0 (VA 0x422DD0, 0xB bytes) - member: tail-calls the object at +0x128
// when present, otherwise returns void.
class T58A9A0 {
public:
    void Other_58A9A0();
};
class S422DD0 {
public:
    void M_422DD0();
};

MATCH_FUNC(0x422DD0)
void S422DD0::M_422DD0()
{
    char* a = *(char**)((char*)this + 0x128);
    if (a != 0)
        ((T58A9A0*)a)->Other_58A9A0();
}

// 0x422DE0 — forward the arg to the chat object at +0x128 (0x58A9D0); 1 when absent.
class T58A9D0 {
public:
    int Other_58A9D0(int a);
};
class S422DE0 {
public:
    char pad_00[0x128];
    T58A9D0* field_128;           // +0x128
    int M_422DE0(int a);
};

MATCH_FUNC(0x422DE0)
int S422DE0::M_422DE0(int a)
{
    if (field_128)
        return field_128->Other_58A9D0(a);
    return 1;
}

MATCH_FUNC(0x422E00)
int M_422E00()
{
    return 0x32;
}

MATCH_FUNC(0x422E10)
int T4ED280Global::Get_422E10()
{
    return *(int*)((char*)this + 0x120);
}
