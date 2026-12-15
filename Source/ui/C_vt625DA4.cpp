#include "C_vt625DA4.hpp"
#include "ui/S50GetBulk.hpp"

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

// 0x500940 — ctor (campaign a, scenario b, begin c): "Multimedia Screen"
// base, reset, then find c<a>s<b>_beg/_end.mm/.slp (media dir, else the CD's
// game\campaign\media), the backgrd<a> background and cam<a>.bln blend table,
// pick the sequence resource id (0xCB20.. per campaign, + 2 per scenario, +1
// for the end), load the sequence and build the shape and the three 800x600
// draw areas. +0xDC = 1 on failure.
#ifndef MATCHED_NATIVE
#include "gfx/TDrawArea.hpp"
#include "ui/T51E7F0Entry.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_cluster_4BDE90.hpp"
#include <string.h>
extern "C" int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);        // sprintf
extern "C" int __cdecl sub_5FDCD4(const char* path, int flags, ...);       // _open
extern int __cdecl sub_5FDA2B(int fd);                                     // _close
extern "C" void __cdecl sub_619980(int a, int b);
class B500940 {                   // local view kept: real screen-base ctor/dtor (0x4B9B30/0x4B9B50) for the EH frame
public:
    virtual void vslot_00(int a1);
    B500940(char* name);          // 0x4B9B30
    ~B500940();                   // 0x4B9B50
    int M_4B9B60(int a1, char* a2, int a3, int a4);
    int M_4A3760(char* name, int a2);
    int M_4A3430(char* name, int a2);
    void SetF8_4A3410(int a, int b);
    char pad_04[0x20 - 4];
    TDrawArea* field_20;          // +0x20
    char pad_24[0xdc - 0x24];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x208 - 0xe0];
    T51E7F0Entry* field_208;      // +0x208 background picture
    char pad_20c[0x7e8 - 0x20c];
};
class C_vt625DA4_500940 : public B500940 {   // local view kept: one EH ctor view per ctor (0x501120 is the other)
public:
    virtual void vslot_00(int a1);
    C_vt625DA4_500940(int a, int b, int c);
    void Reset_5018A0();
    int Load_502CB0();
    char name_7e8[0x8ec - 0x7e8]; // +0x7E8 sequence file
    char name_8ec[0xafc - 0x8ec]; // +0x8EC shape file
    int field_afc;                // +0xAFC
    char pad_b00[0xb0c - 0xb00];
    int field_b0c;                // +0xB0C
    int field_b10;                // +0xB10
    char pad_b14[0xb28 - 0xb14];
    T51E7F0Entry* field_b28;      // +0xB28
    char pad_b2c[0xb70 - 0xb2c];
    int field_b70;                // +0xB70
    int field_b74;                // +0xB74
    TDrawArea* field_b78;         // +0xB78
    TDrawArea* field_b7c;         // +0xB7C
    TDrawArea* field_b80;         // +0xB80
};
#define CFG_500940 ((char*)g_6645c4->field_24 + 0xe49)
#define CD_500940() ((char*)((S4BE010*)g_6645c4->field_1D4)->M_4BE010(0, (int)"CDPath"))
typedef int (__cdecl *SpII_500940)(char*, const char*, int, int);
typedef int (__cdecl *SpSS_500940)(char*, const char*, char*, char*);
typedef int (__cdecl *SpSI_500940)(char*, const char*, char*, int);
typedef int (__cdecl *SpI_500940)(char*, const char*, int);
typedef int (__cdecl *Open_500940)(const char*, int, int);
MATCH_FUNC(0x500940)
C_vt625DA4_500940::C_vt625DA4_500940(int a, int b, int c)
    : B500940("Multimedia Screen")
{
    char path[260];
    char blend[260];
    char cdblend[260];
    Reset_5018A0();
    field_b70 = 0x190;
    field_b74 = 1;
    field_afc = 1;
    sub_619980(0, 0);
    if (a > 8 || b > 8 || c > 1)
        return;
    if (c) {
        ((SpII_500940)sub_5FCE14)(name_7e8, "c%ds%d_beg.mm", a, b);
        ((SpII_500940)sub_5FCE14)(name_8ec, "c%ds%d_beg.slp", a, b);
    } else {
        ((SpII_500940)sub_5FCE14)(name_7e8, "c%ds%d_end.mm", a, b);
        ((SpII_500940)sub_5FCE14)(name_8ec, "c%ds%d_end.slp", a, b);
    }
    ((SpSS_500940)sub_5FCE14)(path, "%smedia\\%s", CFG_500940, name_7e8);
    int fd1 = ((Open_500940)sub_5FDCD4)(path, 0, 0x100);
    if (fd1 != -1)
        strcpy(name_7e8, path);
    ((SpSS_500940)sub_5FCE14)(path, "%smedia\\%s", CFG_500940, name_8ec);
    int fd2 = ((Open_500940)sub_5FDCD4)(path, 0, 0x100);
    if (fd2 != -1)
        strcpy(name_8ec, path);
    if (fd1 == -1 || fd2 == -1) {
        char* cd = CD_500940();
        if (cd) {
            ((SpSS_500940)sub_5FCE14)(path, "%sgame\\campaign\\media\\%s", cd, name_7e8);
            fd1 = ((Open_500940)sub_5FDCD4)(path, 0, 0x100);
            if (fd1 != -1)
                strcpy(name_7e8, path);
            ((SpSS_500940)sub_5FCE14)(path, "%sgame\\campaign\\media\\%s", cd, name_8ec);
            fd2 = ((Open_500940)sub_5FDCD4)(path, 0, 0x100);
            if (fd2 != -1)
                strcpy(name_8ec, path);
        }
    }
    if (fd1 == -1 || fd2 == -1)
        return;
    sub_5FDA2B(fd1);
    sub_5FDA2B(fd2);
    ((SpSI_500940)sub_5FCE14)(path, "%smedia\\backgrd%d.sin", CFG_500940, a);
    int fd = ((Open_500940)sub_5FDCD4)(path, 0, 0x100);
    if (fd == -1) {
        char* cd = CD_500940();
        if (cd) {
            ((SpSI_500940)sub_5FCE14)(path, "%sgame\\campaign\\media\\backgrd%d.sin", cd, a);
            fd = ((Open_500940)sub_5FDCD4)(path, 0, 0x100);
            if (fd != -1) {
                sub_5FDA2B(fd);
                ((SpSI_500940)sub_5FCE14)(path, "%sgame\\campaign\\media\\backgrd%d", cd, a);
            }
        }
    } else {
        sub_5FDA2B(fd);
        ((SpSI_500940)sub_5FCE14)(path, "%smedia\\backgrd%d", CFG_500940, a);
    }
    int dd = g_6645c4->field_6c;
    if (!M_4B9B60(dd, path, -1, 1))
        goto fail;
    M_4A3760(path, -1);
    M_4A3430(path, -1);
    ((SpI_500940)sub_5FCE14)(blend, "campaign\\media\\cam%d.bln", a);
    fd = ((Open_500940)sub_5FDCD4)(blend, 0, 0x100);
    if (fd != -1)
        sub_5FDA2B(fd);
    else {
        char* cd = CD_500940();
        if (cd) {
            ((SpSI_500940)sub_5FCE14)(cdblend, "%sgame\\campaign\\media\\cam%d.bln", cd, a);
            fd = ((Open_500940)sub_5FDCD4)(cdblend, 0, 0x100);
            if (fd != -1) {
                sub_5FDA2B(fd);
                strcpy(blend, cdblend);
            }
        }
    }
    field_20->LoadTables_462110(blend);
    field_b10 = -1;
    switch (a) {
    case 1: field_b10 = 0xcb20; break;
    case 2: field_b10 = 0xcb30; break;
    case 3: field_b10 = 0xcb40; break;
    case 4: field_b10 = 0xcb50; break;
    case 8: field_b10 = 0xcb66; break;
    default: goto fail;
    }
    switch (b) {
    case 1: break;
    case 2: field_b10 += 2; break;
    case 3: field_b10 += 4; break;
    case 4: field_b10 += 6; break;
    case 5: field_b10 += 8; break;
    case 6: field_b10 += 10; break;
    case 7: field_b10 += 12; break;
    case 8: field_b10 += 14; break;
    default: goto fail;
    }
    if (!c)
        field_b10++;
    if (!Load_502CB0())
        goto fail;
    field_b28 = new T51E7F0Entry(name_8ec, -1);
    if (!field_b28)
        return;
    SetF8_4A3410(0x320, 0x258);
    if (field_b70 > 1) {
        field_b78 = new TDrawArea("scr_mm-bak", 1);
        if (!field_b78)
            return;
        field_b78->M_45FB60(*(int*)field_20, 0x320, 0x258, 0, 0);
        if (field_208 && field_b78->Lock_45FD90(0, 1)) {
            field_208->Draw_51EFF0(field_b78, 0, 0, 0, 0);
            field_b78->Unlock_45FE10(0);
        }
        field_b7c = new TDrawArea("scr_mm-pic", 1);
        if (!field_b7c)
            return;
        field_b7c->M_45FB60(*(int*)field_20, 0x320, 0x258, 0, 0);
        field_b78->Blt_460880(field_b7c, 0, 0, 0, 1);
        field_b80 = new TDrawArea("scr_mm-bln", 1);
        if (!field_b80)
            return;
        field_b80->M_45FB60(*(int*)field_20, 0x320, 0x258, 0, 0);
    }
    field_b0c = 1;
    field_afc = 0;
    return;
fail:
    field_dc = 1;
}
#endif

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

// 0x501B10 — step the sequence at elapsed time +0xAF8: start the entries
// whose time has come (text/picture: fade in, sound: play "campaign\\<name>"),
// poll playing sounds once a second, end the entries whose duration ran out
// (text/picture: fade out) and update the fade levels (redraw on change).
// Each step is logged through OutputDebugStringA.
#include "sim/C_cluster_520CE0.hpp"
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char* s);
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
struct T501B10Data {
    int id_00;                    // +0x00
    int kind_04;                  // +0x04 0 text, 1 picture, 2 sound
    int state_08;                 // +0x08 0 wait, 1 fade in, 2 on, 3 fade out, 4 done
    int x_0c;                     // +0x0C
    int y_10;                     // +0x10
    int pad_14[2];
    unsigned start_1c;            // +0x1C start time
    unsigned len_20;              // +0x20 duration
    int frame_24;                 // +0x24
    char* name_28;                // +0x28 sound file
    int pad_2c;
    int sound_30;                 // +0x30 sound id
    int fade_34;                  // +0x34 fade level (0..100)
    unsigned time_38;             // +0x38 last sound poll
};
struct T501B10Node {
    T501B10Data* d;               // +0x00
    T501B10Node* next;            // +0x04
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x501B10)
void C_vt625DA4::M_501B10()
{
    char line[0x400];
    char path[0x104];
    T501B10Node* n;
    for (n = (T501B10Node*)field_b2c; n; n = n->next) {
        if (!n->d)
            continue;
        if (n->d->start_1c <= field_af8 && n->d->state_08 == 0) {
            switch (n->d->kind_04) {
            case 0:
                n->d->state_08 = 1;
                n->d->fade_34 = 0;
                sub_5FCE14(line, "%d s-txt %d (%d) @%d,%d\n", n->d->id_00, n->d->start_1c,
                           field_af8, n->d->x_0c, n->d->y_10);
                OutputDebugStringA(line);
                slot_08(field_b70 > 1 ? 1 : 2);
                break;
            case 1:
                n->d->fade_34 = 0;
                n->d->state_08 = 1;
                sub_5FCE14(line, "%d s-pic %d (%d) @%d,%d f%d\n", n->d->id_00, n->d->start_1c,
                           field_af8, n->d->x_0c, n->d->y_10, n->d->frame_24);
                OutputDebugStringA(line);
                slot_08(field_b70 > 1 ? 1 : 2);
                break;
            case 2: {
                sub_5FCE14(line, "%d s-snd %d (%d)\n", n->d->id_00, n->d->start_1c, field_af8);
                OutputDebugStringA(line);
                C_cluster_520CE0* snd = g_6645c4->field_90;
                if (snd) {
                    sub_5FCE14(path, "campaign\\%s", n->d->name_28);
                    int h = snd->M_521090((int)path, 0, 0, 6);
                    if (h != -1) {
                        n->d->state_08 = 2;
                        n->d->sound_30 = h;
                        snd->M_5215F0(h);
                        n->d->time_38 = timeGetTime();
                    } else
                        n->d->state_08 = 4;
                } else
                    n->d->state_08 = 4;
                break;
            }
            default:
                n->d->state_08 = 2;
                break;
            }
        }
        if (n->d->kind_04 == 2 && n->d->state_08 == 2) {
            unsigned now = timeGetTime();
            if (now - n->d->time_38 >= 1000) {
                C_cluster_520CE0* snd = g_6645c4->field_90;
                if (snd) {
                    int h = n->d->sound_30;
                    if (h != -1 && !snd->M_5217F0(h)) {
                        n->d->state_08 = 4;
                        snd->M_521470(h);
                    }
                }
                n->d->time_38 = now;
            }
        }
        unsigned end = n->d->len_20 + n->d->start_1c;
        if (end <= field_af8 && (n->d->state_08 == 2 || n->d->state_08 == 1)) {
            switch (n->d->kind_04) {
            case 0:
                n->d->state_08 = 3;
                n->d->fade_34 = 100;
                sub_5FCE14(line, "%d e-txt %d (%d) @%d,%d\n", n->d->id_00, end, field_af8,
                           n->d->x_0c, n->d->y_10);
                OutputDebugStringA(line);
                slot_08(field_b70 > 1 ? 1 : 2);
                break;
            case 1:
                n->d->state_08 = 3;
                n->d->fade_34 = 100;
                sub_5FCE14(line, "%d e-pic %d (%d) @%d,%d f%d\n", n->d->id_00, end, field_af8,
                           n->d->x_0c, n->d->y_10, n->d->frame_24);
                OutputDebugStringA(line);
                slot_08(field_b70 > 1 ? 1 : 2);
                break;
            case 2:
                break;
            default:
                n->d->state_08 = 4;
                break;
            }
        }
        T501B10Data* d = n->d;
        if (d->state_08 == 1 && d->fade_34 > 0) {
            int v = (int)(field_af8 - d->start_1c) * 10 / field_b70 * 10 + 1;
            if (v != d->fade_34) {
                d->fade_34 = v;
                slot_08(1);
            }
        }
        d = n->d;
        if (d->state_08 == 3 && d->fade_34 < 100) {
            int dt = field_af8 - end;
            int v = 99 - dt * 10 / field_b70 * 10;
            if (dt >= field_b70)
                v = 0;
            if (v != d->fade_34) {
                d->fade_34 = v;
                slot_08(1);
            }
        }
    }
}
#endif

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

// 0x501F70 — draw the sequence list ("scr_multim::pe"): fade shape (kind 1)
// and text (kind 0) entries in over the background (+0xB78) via the work
// surface (+0xB7C), or redraw them all after a full redraw / no-fade mode.
// WIP: full size, 19 B long; layout and the first 0x3CE bytes match. (1) In the
// b74 tail the constant 1 gets ebx (ralog: '#1' web, prio -7, split around x1):
// the original compares/pushes 1 as immediates and keeps node in ebp, SetRect
// in ebx (ours swapped); the else-loop node is memory-only in the original
// (ours reaches the head with it in ecx: rotated entry jmp). `>= 2` removes
// the constant but gives cmp 2/jl. (2) Round-robin scratch picks are one off
// in the two text blocks (SelectObject args) and the full-redraw shape draw.
// Tried: else/any-if/level placement, separate loop nodes, while form, swapped
// main/full-redraw order, permute (6x60, no gain).
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char* s);
extern "C" __declspec(dllimport) int __stdcall SetRect(int* rc, int l, int t, int r, int b);
extern "C" __declspec(dllimport) void* __stdcall SelectObject(void* dc, void* obj);
extern "C" __declspec(dllimport) int __stdcall SetBkMode(void* dc, int mode);
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(void* dc, unsigned long c);
extern "C" __declspec(dllimport) int __stdcall DrawTextA(void* dc, const char* s, int n, int* rc, unsigned fmt);
#ifndef MATCHED_NATIVE
WIP_FUNC(0x501F70)
void C_vt625DA4::M_501F70()
{
    T501EB0Node* node;
    T501EB0Data* d;
    int r[4];
    int any;
    if (!field_b2c || field_AFC)
        return;
    if (field_38 == 2 || field_b70 == 1) {
        OutputDebugStringA("RedrawFull\n");
        for (node = field_b2c; node; node = node->field_04) {
            d = node->field_00;
            if (d && d->field_04 == 1) {
                if (d->field_08 == 2 || d->field_08 == 1) {
                    if (field_b28 && field_b28->valid_14
                        && field_20->Lock_45FD90("scr_multim::pe", 1)) {
                        field_b28->Draw_51EFF0(field_20, d->x_0c, d->y_10, d->field_24, 0);
                        field_20->Unlock_45FE10("scr_multim::pe");
                    }
                    d->field_08 = 2;
                } else if (d->field_08 == 3) {
                    d->field_08 = 4;
                }
            }
        }
        for (node = field_b2c; node; node = node->field_04) {
            d = node->field_00;
            if (d && d->field_04 == 0) {
                if (d->field_08 == 2 || d->field_08 == 1) {
                    if (d->field_28 && field_20->GetDC_45FE50("scr_multim::pe")) {
                        SetBkMode(field_20->field_38, 1);
                        SetTextColor(field_20->field_38, d->field_2c);
                        int font;
                        switch (d->field_24) {
                        case 1: font = 0x10; break;
                        case 2: font = 0x14; break;
                        case 3: font = 0x15; break;
                        case 4: font = 0x17; break;
                        case 0: font = 0xf; break;
                        default: font = 0xf; break;
                        }
                        void* old = SelectObject(field_20->field_38, *(void**)g_6645c4->Entry_41F6A0(font));
                        SetRect(r, d->x_0c, d->y_10, d->x_0c + d->w_14 - 1, d->y_10 + d->h_18 - 1);
                        DrawTextA(field_20->field_38, (const char*)d->field_28, -1, r, 0x10);
                        SelectObject(field_20->field_38, old);
                        field_20->ReleaseDC_45FEA0("scr_multim::pe");
                    }
                    d->field_08 = 2;
                } else if (d->field_08 == 3) {
                    d->field_08 = 4;
                }
            }
        }
        return;
    }
    if (field_b74 == 1) {
        for (node = field_b2c; node; node = node->field_04) {
            d = node->field_00;
            if (d && d->field_08 == 3) {
                if (d->field_34 == 100)
                    d->field_34 = field_b70 > 1 ? 99 : 0;
                SetRect(r, d->x_0c, d->y_10, d->x_0c + d->w_14 - 1, d->y_10 + d->h_18 - 1);
                if (d->field_34 > 0) {
                    ((TDrawArea*)field_20)->BlendBlt_462250(r[0], r[1], r, field_b7c, field_b78,
                                                            field_b80, d->field_34);
                } else {
                    field_b78->Blt_460880((TDrawArea*)field_20, r[0], r[1], r, 0);
                    field_b78->Blt_460880(field_b7c, r[0], r[1], r, 0);
                    d->field_08 = 4;
                }
            }
        }
    }
    any = 0;
    for (node = field_b2c; node; node = node->field_04) {
        d = node->field_00;
        if (d && d->field_08 == 1 && d->field_04 == 1) {
            any = 1;
            if (d->field_34 == 0) {
                if (field_b74 == 2)
                    field_b7c->Blt_460880(field_b78, 0, 0, 0, 1);
                if (field_b28 && field_b28->valid_14
                    && field_b7c->Lock_45FD90((int)"scr_multim::pe", 1)) {
                    if (field_b74 == 2 && field_208)
                        field_208->Draw_51EFF0(field_b7c, 0, 0, 0, 0);
                    field_b28->Size_51EB40(d->field_24, &d->w_14, &d->h_18);
                    field_b28->Draw_51EFF0(field_b7c, d->x_0c, d->y_10, d->field_24, 0);
                    field_b7c->Unlock_45FE10((int)"scr_multim::pe");
                }
                d->field_34 = field_b70 > 1 ? 1 : 100;
            }
        }
    }
    for (node = field_b2c; node; node = node->field_04) {
        d = node->field_00;
        if (d && d->field_08 == 1 && d->field_04 == 0) {
            any = 1;
            if (d->field_34 == 0) {
                if (d->field_28 && field_b7c->GetDC_45FE50((int)"scr_multim::pe")) {
                    SetBkMode((void*)field_b7c->field_38, 1);
                    SetTextColor((void*)field_b7c->field_38, d->field_2c);
                    int font;
                    switch (d->field_24) {
                    case 1: font = 0x10; break;
                    case 2: font = 0x14; break;
                    case 3: font = 0x15; break;
                    case 4: font = 0x17; break;
                    case 0: font = 0xf; break;
                    default: font = 0xf; break;
                    }
                    void* old = SelectObject((void*)field_b7c->field_38, *(void**)g_6645c4->Entry_41F6A0(font));
                    SetRect(r, d->x_0c, d->y_10, d->x_0c + d->w_14 - 1, d->y_10 + d->h_18 - 1);
                    DrawTextA((void*)field_b7c->field_38, (const char*)d->field_28, -1, r, 0x10);
                    SelectObject((void*)field_b7c->field_38, old);
                    field_b7c->ReleaseDC_45FEA0((int)"scr_multim::pe");
                }
                d->field_34 = field_b70 > 1 ? 1 : 100;
            }
        }
    }
    if (field_b74 == 1) {
        if (!any)
            return;
        for (node = field_b2c; node; node = node->field_04) {
            d = node->field_00;
            if (d && d->field_08 == 1 && d->field_34 > 1) {
                SetRect(r, d->x_0c, d->y_10, d->x_0c + d->w_14 - 1, d->y_10 + d->h_18 - 1);
                if (d->field_34 < 100) {
                    ((TDrawArea*)field_20)->BlendBlt_462250(r[0], r[1], r, field_b7c, field_b78,
                                                            field_b80, d->field_34);
                } else {
                    field_b7c->Blt_460880((TDrawArea*)field_20, r[0], r[1], r, 1);
                    d->field_08 = 2;
                }
            }
        }
        return;
    }
    int level = -1;
    if (!any)
        return;
    for (node = field_b2c; node; node = node->field_04) {
        d = node->field_00;
        if (d && d->field_08 == 1 && d->field_34 > 1) {
            int x0 = d->x_0c;
            int y0 = d->y_10;
            int x1 = d->x_0c + d->w_14 - 1;
            int y1 = d->y_10 + d->h_18 - 1;
            if (field_b60[0] == -1 || x0 < field_b60[0])
                field_b60[0] = x0;
            if (field_b60[1] == -1 || y0 < field_b60[1])
                field_b60[1] = y0;
            if (field_b60[2] == -1 || x1 > field_b60[2])
                field_b60[2] = x1;
            if (field_b60[3] == -1 || y1 > field_b60[3])
                field_b60[3] = y1;
            if (d->field_34 >= 100)
                d->field_08 = 2;
            level = d->field_34;
        }
    }
    if (level >= 100) {
        SetRect(r, field_b60[0], field_b60[1], field_b60[2], field_b60[3]);
        field_b7c->Blt_460880((TDrawArea*)field_20, r[0], r[1], r, 1);
        return;
    }
    if (level != -1) {
        SetRect(r, field_b60[0], field_b60[1], field_b60[2], field_b60[3]);
        ((TDrawArea*)field_20)->BlendBlt_462250(r[0], r[1], r, field_b7c, field_b78,
                                                field_b80, level);
    }
}
#endif

// 0x5027B0 — append a copy of a parsed sequence entry to the +0xB2C list:
// copy the fields, no sound (-1), fade 0, and a private copy of the text for
// text/sound/custom entries (kind 0/2/4; a numeric text is a string id, whose
// lookup result is unused). A kind-3 entry sets the screen duration instead.
extern void* __cdecl sub_5F8F60(int n);                     // operator new
extern void* __cdecl sub_5F8F80(int size);                  // malloc
extern "C" int __cdecl sub_5FD0A0(int c);                   // isdigit
extern "C" int __cdecl sub_5FD067(const char* s);           // atoi
struct T5027B0Node {
    T501B10Data* d;               // +0x00
    T5027B0Node* next;            // +0x04
    T5027B0Node* prev;            // +0x08
};
class T5027B0 : public C_vt625DA4 {
public:
    void Add_5027B0(T501B10Data* src);
};
#define HEAD5027B0 (*(T5027B0Node**)&field_b2c)
#pragma intrinsic(memset)
#pragma intrinsic(strlen)
#pragma intrinsic(strcpy)
// WIP: ~35 diff lines, all in the append branch: ours keeps the -1 of
// `sound_30 = -1` in ecx (shared with the strlen `or ecx,-1`), the original
// stores it as an immediate, which shifts eax/ecx in the field copies and the
// kind-3/name-clear tail. The head branch matches. Tried goto-link and an
// inline name-copy helper (worse).
WIP_FUNC(0x5027B0)
void T5027B0::Add_5027B0(T501B10Data* src)
{
    if (!HEAD5027B0) {
        HEAD5027B0 = (T5027B0Node*)sub_5F8F60(0xc);
        HEAD5027B0->prev = 0;
        HEAD5027B0->next = 0;
        HEAD5027B0->d = (T501B10Data*)sub_5F8F60(0x3c);
        memset(HEAD5027B0->d, 0, 0x3c);
        if (!HEAD5027B0->d)
            return;
        HEAD5027B0->d->id_00 = src->id_00;
        HEAD5027B0->d->kind_04 = src->kind_04;
        HEAD5027B0->d->state_08 = src->state_08;
        HEAD5027B0->d->x_0c = src->x_0c;
        HEAD5027B0->d->y_10 = src->y_10;
        HEAD5027B0->d->pad_14[0] = src->pad_14[0];
        HEAD5027B0->d->pad_14[1] = src->pad_14[1];
        HEAD5027B0->d->start_1c = src->start_1c;
        HEAD5027B0->d->len_20 = src->len_20;
        HEAD5027B0->d->frame_24 = src->frame_24;
        HEAD5027B0->d->pad_2c = src->pad_2c;
        HEAD5027B0->d->sound_30 = -1;
        HEAD5027B0->d->fade_34 = 0;
        HEAD5027B0->d->time_38 = 0;
        int kind = HEAD5027B0->d->kind_04;
        if (kind == 0 || kind == 2 || kind == 4) {
            if (sub_5FD0A0(*src->name_28)) {
                GetString_4A2180(sub_5FD067(src->name_28));
                int len = strlen(src->name_28);
                if (len <= 0)
                    return;
                HEAD5027B0->d->name_28 = (char*)sub_5F8F80(len + 1);
                memset(HEAD5027B0->d->name_28, 0, len + 1);
                strcpy(HEAD5027B0->d->name_28, src->name_28);
                return;
            }
            if (!src->name_28)
                return;
            int len = strlen(src->name_28);
            if (len <= 0)
                return;
            HEAD5027B0->d->name_28 = (char*)sub_5F8F80(len + 1);
            memset(HEAD5027B0->d->name_28, 0, len + 1);
            strcpy(HEAD5027B0->d->name_28, src->name_28);
            return;
        }
        if (kind == 3) {
            field_b04 = 0;
            field_b08 = src->len_20;
        }
        return;
    }
    T5027B0Node* p = HEAD5027B0;
    T5027B0Node* last = p;
    while (p) {
        last = p;
        p = p->next;
    }
    T5027B0Node* n = (T5027B0Node*)sub_5F8F60(0xc);
    n->prev = 0;
    n->next = 0;
    n->d = 0;
    if (n) {
        n->d = (T501B10Data*)sub_5F8F60(0x3c);
        memset(n->d, 0, 0x3c);
        if (n->d) {
            n->d->id_00 = src->id_00;
            n->d->kind_04 = src->kind_04;
            n->d->state_08 = src->state_08;
            n->d->x_0c = src->x_0c;
            n->d->y_10 = src->y_10;
            n->d->pad_14[0] = src->pad_14[0];
            n->d->pad_14[1] = src->pad_14[1];
            n->d->start_1c = src->start_1c;
            n->d->len_20 = src->len_20;
            n->d->frame_24 = src->frame_24;
            n->d->pad_2c = src->pad_2c;
            n->d->sound_30 = -1;
            n->d->fade_34 = 0;
            n->d->time_38 = 0;
            int kind = n->d->kind_04;
            if (kind == 0 || kind == 2 || kind == 4) {
                int len = strlen(src->name_28);
                if (len > 0) {
                    n->d->name_28 = (char*)sub_5F8F80(len + 1);
                    memset(n->d->name_28, 0, len + 1);
                    strcpy(n->d->name_28, src->name_28);
                }
            } else {
                if (kind == 3) {
                    field_b04 = 0;
                    field_b08 = src->len_20;
                }
                n->d->name_28 = 0;
            }
        }
    }
    n->prev = last;
    last->next = n;
}
#pragma function(strcpy)
#pragma function(strlen)
#pragma function(memset)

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
