#include "C_vt625DA4.hpp"
#include "ui/S50GetBulk.hpp"

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

class Td501790 {
public:
    void Other_501790();
};
MATCH_FUNC(0x501100)
C_vt625DA4* C_vt625DA4::D_501100(int flags)
{
    ((Td501790*)this)->Other_501790();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x501950)
int S50GetBulk::Get_501950()
{
    return *(int*)((char*)this + 0xafc);
}

MATCH_FUNC(0x501980)
int C_vt625DA4::Set_501980(int a2, int a3, int a4, int a5, int a6)
{
    (void)a3; (void)a4; (void)a5; (void)a6;
    if (a2 == 27 || a2 == 32)
        this->field_AFC = 1;
    return 0;
}

// sub_501AF0 (VA 0x501AF0, 0x15 bytes) - member: field_af4 <- global function
// pointer 0x61C3C8's result.
extern int (__cdecl *g_61C3C8)();

MATCH_FUNC(0x501AF0)
void C_vt625DA4::M_501AF0()
{
    *(int*)((char*)this + 0xaf4) = g_61C3C8();
}

MATCH_FUNC(0x503310)
int C_vt625DA4::Set_503310(int a, int b, int c, int d, int e)
{
    (void)a; (void)b; (void)c; (void)d; (void)e;
    field_AFC = 1;
    return 1;
}

// 0x501960 — forward the four args to the panel action handler 0x4A6360 on
// the same `this` (ecx passes through; the callee pops the 0x10 args).
class S4A6360Fwd {
public:
    int M_4A6360(int a1, int a2, int a3, int a4);
};
MATCH_FUNC(0x501960)
int C_vt625DA4::M_501960(int a1, int a2, int a3, int a4)
{
    return ((S4A6360Fwd*)this)->M_4A6360(a1, a2, a3, a4);
}

// 0x501790 — dtor: free the shapes (+0xB28/+0xB34) and draw areas
// (+0xB78..+0xB80), clear +0xB38[10], release the rest (0x502BA0), then the
// screen base dtor 0x4B9B50. Address-suffixed dtor view (like 0x503E00).
#include "gfx/TDrawArea.hpp"
#include "ui/T51E7F0Entry.hpp"
class B501790 {
public:
    virtual void vslot_00(int a1);
    ~B501790();                   // 0x4B9B50
    char pad_04[0xb28 - 4];
};
class C_vt625DA4_501790 : public B501790 {
public:
    virtual void vslot_00(int a1);
    ~C_vt625DA4_501790();
    void M_502BA0();
    T51E7F0Entry* field_b28;      // +0xB28
    int field_b2c;                // +0xB2C
    int field_b30;                // +0xB30
    T51E7F0Entry* field_b34;      // +0xB34
    int field_b38[10];            // +0xB38
    int field_b60[4];             // +0xB60
    char pad_b70[0xb78 - 0xb70];
    TDrawArea* field_b78;         // +0xB78
    TDrawArea* field_b7c;         // +0xB7C
    TDrawArea* field_b80;         // +0xB80
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x501790)
C_vt625DA4_501790::~C_vt625DA4_501790()
{
    if (field_b28)
    {
        delete field_b28;
        field_b28 = 0;
    }
    if (field_b80)
    {
        delete field_b80;
        field_b80 = 0;
    }
    if (field_b7c)
    {
        delete field_b7c;
        field_b7c = 0;
    }
    if (field_b78)
    {
        delete field_b78;
        field_b78 = 0;
    }
    if (field_b34)
    {
        delete field_b34;
        field_b34 = 0;
    }
    for (int i = 0; i < 10; i++)
    {
        if (field_b38[i])
            field_b38[i] = 0;
    }
    M_502BA0();
}
#endif

// 0x5018A0 — reset the multimedia state (+0xB04 = 1, +0xB08 = 5000 ms,
// +0xB60[4] = -1).
MATCH_FUNC(0x5018A0)
void C_vt625DA4::Reset_5018A0()
{
    field_b78 = 0;
    field_b7c = 0;
    field_b80 = 0;
    field_b84 = 0;
    field_b28 = 0;
    field_b30 = 0;
    field_af4 = 0;
    field_af8 = 0;
    field_b2c = 0;
    field_AFC = 0;
    field_b04 = 1;
    field_b08 = 5000;
    field_b20 = 0;
    field_b24 = 0;
    field_b00 = 0;
    field_b88 = 0;
    field_b8c = 0;
    field_b34 = 0;
    for (int i = 0; i < 10; i++)
        field_b38[i] = 0;
    field_b60[0] = -1;
    field_b60[1] = -1;
    field_b60[2] = -1;
    field_b60[3] = -1;
}

// 0x5019A0 — slot +0x4C (tick): on the first tick of a "Multimedia" screen
// build the custom screen (0x501EB0) and wait for it; then run the timer,
// step the sequence (0x501B10), end on sound end; a finished "Custom" screen
// returns to the "Multimedia Screen" and deletes the custom screen.
#include "sim/C_vt62C1E0.hpp"
#include "sim/C_cluster_520720.hpp"
#include "ui/C_cluster_49F630.hpp"
extern "C" int __cdecl sub_5FF7F0(const char* a, const char* b, unsigned n); // strncmp
class T5019A0Obj {
public:
    virtual void Delete_00(int flags);   // scalar deleting dtor
};
MATCH_FUNC(0x5019A0)
int C_vt625DA4::Tick_5019A0()
{
    if (field_b0c)
    {
        if (!sub_5FF7F0((char*)field_1c, "Custom", 6))
        {
            field_b0c = 0;
            M_501AF0();
            field_b0c = 0;
        }
        else if (!sub_5FF7F0((char*)field_1c, "Multimedia", 10))
        {
            if (!field_b88)
                M_501EB0();
            if (field_b84)
            {
                field_b88 = 1;
                return 0;
            }
            field_b0c = 0;
            M_501AF0();
            field_b0c = 0;
        }
    }
    Timer_5032B0();
    M_501B10();
    if (g_6645c4->field_200 == 0)
        g_6645c4->Hook_421EC0();
    if (field_b04 == 1 && field_b24 && !field_b24->IsPlaying_520C40())
        field_AFC = 1;
    if (field_AFC == 1 && !sub_5FF7F0((char*)field_1c, "Custom", 6))
    {
        g_66EA48.M_49F770("Multimedia Screen", 0);
        if (field_b84)
            ((T5019A0Obj*)field_b84)->Delete_00(1);
        field_b8c = 1;
        field_b84 = 0;
        return 0;
    }
    return M_4A1160();
}

// 0x501AC0 — slot +0x30 (draw): base draw on a full redraw, then the
// sequence frame (0x501F70) with the redraw state kept; state cleared.
MATCH_FUNC(0x501AC0)
void C_vt625DA4::Draw_501AC0()
{
    int state = field_38;
    if (state == 2)
        Draw_4B9B90();
    field_38 = state;
    M_501F70();
    field_38 = 0;
}

// 0x501EB0 — for each kind-4 entry of the sequence list build the custom
// multimedia screen (0xB90 bytes, ctor 0x501120) and show it.
class T501EB0Scr {
public:
    T501EB0Scr(int a1);           // 0x501120
    char pad_00[0xb90];
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x501EB0)
void C_vt625DA4::M_501EB0()
{
    T501EB0Node* node;
    if (field_b2c && !field_AFC)
    {
        node = field_b2c;
        while (node)
        {
            T501EB0Data* d = node->field_00;
            if (d && d->field_04 == 4 && d->field_28)
            {
                if (!field_b84)
                    field_b84 = 0;
                field_b84 = (C_vt621F6C*)new T501EB0Scr(node->field_00->field_28);
                g_66EA48.M_49F770("Custom Multimedia Screen", 0);
            }
            node = node->field_04;
        }
    }
}
#endif

#include "sim/C_cluster_520CE0.hpp"
// 0x502BA0 — free the sequence list from the tail back to the head: stop
// each sound entry's sound, free each entry's buffer, entry and node.
MATCH_FUNC(0x502BA0)
void C_vt625DA4::M_502BA0()
{
    if (!field_b2c)
        return;
    T501EB0Node* n = field_b2c;
    for (T501EB0Node* p = n; p; p = p->field_04)
        n = p;
    T501EB0Node* cur = n;
    while (cur != field_b2c) {
        n = cur->field_08;
        if (cur) {
            if (cur->field_00) {
                C_cluster_520CE0* snd;
                if (cur->field_00->field_04 == 2 && cur->field_00->field_08 == 2
                    && g_6645c4 && (snd = g_6645c4->field_90) != 0) {
                    int id = cur->field_00->field_30;
                    if (id != -1) {
                        snd->M_521720(id);
                        snd->M_521470(id);
                    }
                }
                if (cur->field_00->field_28)
                    sub_5F90B0((void*)cur->field_00->field_28);
                sub_5F90B0(cur->field_00);
            }
            sub_5F90B0(cur);
        }
        cur = n;
    }
    if (field_b2c) {
        if (field_b2c->field_00) {
            if (field_b2c->field_00->field_28)
                sub_5F90B0((void*)field_b2c->field_00->field_28);
            sub_5F90B0(field_b2c->field_00);
        }
        sub_5F90B0(field_b2c);
    }
}

// 0x502CB0 — read the sequence file (+0x7E8, else the 'bina' resource
// +0xB10 extracted to a temp file) and parse it (0x502E00).
extern "C" void* __cdecl sub_5FCE01(const char* name, const char* mode);  // fopen
extern "C" int __cdecl sub_5FCD00(void* f);                             // fclose
extern "C" int __cdecl sub_5FFB8D(void* f, long offset, int origin);    // fseek
extern "C" long __cdecl sub_5FFE0B(void* f);                            // ftell
extern "C" unsigned __cdecl sub_5FFD23(void* buf, unsigned size, unsigned n, void* f); // fread
extern "C" int __cdecl sub_5FCC68(const char* path);                    // _unlink
extern void* __cdecl sub_5F8F80(int size);                              // malloc
extern int __cdecl sub_4BE550(int tag, int id, char* name, void** out);
#pragma intrinsic(memset)
MATCH_FUNC(0x502CB0)
int C_vt625DA4::Load_502CB0()
{
    char tmp[0x104];
    void* h;
    char* data = 0;
    int size = 0;
    tmp[0] = 0;
    void* f = sub_5FCE01(name_7e8, "r");
    if (!f) {
        if (sub_4BE550(0x62696e61, field_b10, tmp, &h)) {
            sub_5FCD00(h);
            f = sub_5FCE01(tmp, "r");
        }
        if (!f) {
            if (tmp[0])
                sub_5FCC68(tmp);
            return 0;
        }
    }
    if (!sub_5FFB8D(f, 0, 2)) {
        size = sub_5FFE0B(f);
        sub_5FFB8D(f, 0, 0);
        data = (char*)sub_5F8F80(size);
        memset(data, 0, size);
        int got = sub_5FFD23(data, 1, size, f);
        if (got != size) {
#ifndef MATCHED_NATIVE
            __asm nop
#endif
            size = got;
        }
    }
    if (f)
        sub_5FCD00(f);
    if (tmp[0])
        sub_5FCC68(tmp);
    M_502E00(data, size);
    if (data)
        sub_5F90B0(data);
    return 1;
}
#pragma function(memset)

// 0x5032B0 — timer: advance the running/paused time pair (+0xAF4/+0xAF8);
// without sound-end mode, done once the elapsed time passes +0xB08.
MATCH_FUNC(0x5032B0)
void C_vt625DA4::Timer_5032B0()
{
    if (field_b00)
        field_af4 = g_61C3C8() - field_af8;
    else
        field_af8 = g_61C3C8() - field_af4;
    if (!field_b04 && field_af8 > field_b08)
        field_AFC = 1;
}

// 0x503320 — slot +0xD0 (focus): base handler, then pause/resume the game
// object's sound for the active state.
MATCH_FUNC(0x503320)
void C_vt625DA4::Focus_503320(int on)
{
    M_4B9BB0(on);
    if (field_78)
        g_6645c4->M_41F920();
    else
        g_6645c4->M_41F8B0();
}
