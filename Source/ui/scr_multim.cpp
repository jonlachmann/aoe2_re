#include "C_vt625DA4.hpp"
#include "crt/crt_callees.hpp"
#include "crt/win32_imports.hpp"
#include "ui/S50GetBulk.hpp"

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.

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
    TShape* field_208;      // +0x208 background picture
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
    TShape* field_b28;      // +0xB28
    char pad_b2c[0xb70 - 0xb2c];
    int field_b70;                // +0xB70
    int field_b74;                // +0xB74
    TDrawArea* field_b78;         // +0xB78
    TDrawArea* field_b7c;         // +0xB7C
    TDrawArea* field_b80;         // +0xB80
};
#define CFG_500940 ((char*)g_game_6645c4->progInfo_24 + 0xe49)
#define CD_500940() ((char*)g_game_6645c4->registry_1D4->ReadString_4BE010(0, "CDPath"))
typedef int (__cdecl *SpII_500940)(char*, const char*, int, int);
typedef int (__cdecl *SpSS_500940)(char*, const char*, char*, char*);
typedef int (__cdecl *SpSI_500940)(char*, const char*, char*, int);
typedef int (__cdecl *SpI_500940)(char*, const char*, int);
typedef int (__cdecl *Open_500940)(const char*, int, int);
#endif

class Td501790 {
public:
    void Other_501790();
};

// 0x501120 — "Custom Multimedia Screen" ctor: like 0x500940 but for a named
// sequence (<name>.mm / <name>.slp, background <name>.slp, blend table
// <name>.bln, each tried under the install media dir, then the CD); a null
// name leaves the screen unset.
#ifndef MATCHED_NATIVE
class C_vt625DA4_501120 : public B500940 {   // local view kept: one EH ctor view per ctor
public:
    virtual void vslot_00(int a1);
    C_vt625DA4_501120(char* name);
    void Reset_5018A0();
    int Load_502CB0();
    char name_7e8[0x8ec - 0x7e8]; // +0x7E8 sequence file
    char name_8ec[0xafc - 0x8ec]; // +0x8EC shape file
    int field_afc;                // +0xAFC
    char pad_b00[0xb0c - 0xb00];
    int field_b0c;                // +0xB0C
    int field_b10;                // +0xB10
    char pad_b14[0xb28 - 0xb14];
    TShape* field_b28;      // +0xB28
    char pad_b2c[0xb70 - 0xb2c];
    int field_b70;                // +0xB70
    int field_b74;                // +0xB74
    TDrawArea* field_b78;         // +0xB78
    TDrawArea* field_b7c;         // +0xB7C
    TDrawArea* field_b80;         // +0xB80
};
typedef int (__cdecl *SpS_501120)(char*, const char*, char*);
#endif

// sub_501AF0 (VA 0x501AF0, 0x15 bytes) - member: field_af4 <- global function
// pointer 0x61C3C8's result.

// 0x501960 — forward the four args to the panel action handler 0x4A6360 on
// the same `this` (ecx passes through; the callee pops the 0x10 args).
class S4A6360Fwd {
public:
    int M_4A6360(int a1, int a2, int a3, int a4);
};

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
    void FreeList_502BA0();
    TShape* field_b28;      // +0xB28
    int field_b2c;                // +0xB2C
    int field_b30;                // +0xB30
    TShape* field_b34;      // +0xB34
    int field_b38[10];            // +0xB38
    int field_b60[4];             // +0xB60
    char pad_b70[0xb78 - 0xb70];
    TDrawArea* field_b78;         // +0xB78
    TDrawArea* field_b7c;         // +0xB7C
    TDrawArea* field_b80;         // +0xB80
};

// 0x5019A0 — slot +0x4C (tick): on the first tick of a "Multimedia" screen
// build the custom screen (0x501EB0) and wait for it; then run the timer,
// step the sequence (0x501B10), end on sound end; a finished "Custom" screen
// returns to the "Multimedia Screen" and deletes the custom screen.
#include "sim/C_vt62C1E0.hpp"
#include "sim/C_cluster_520720.hpp"
#include "ui/C_cluster_49F630.hpp"
class T5019A0Obj {
public:
    virtual void Delete_00(int flags);   // scalar deleting dtor
};

// 0x501B10 — step the sequence at elapsed time +0xAF8: start the entries
// whose time has come (text/picture: fade in, sound: play "campaign\\<name>"),
// poll playing sounds once a second, end the entries whose duration ran out
// (text/picture: fade out) and update the fade levels (redraw on change).
// Each step is logged through OutputDebugStringA.
#include "sim/C_cluster_520CE0.hpp"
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

// 0x501EB0 — for each kind-4 entry of the sequence list build the custom
// multimedia screen (0xB90 bytes, ctor 0x501120) and show it.
class T501EB0Scr {
public:
    T501EB0Scr(int a1);           // 0x501120
    char pad_00[0xb90];
};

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
// W9-6: logic re-checked against the asm (b74 tail, bounding box, level):
// matches. `(unsigned)draw_mode_b74 == 1u`: no change (226).
// wave 3 2026-12-21 (blk 98 -> 86): both SelectObject font handles named (`fh`, only both at once
// move it: 99/100 one at a time). prioscan (old source): _y1$=12 with _x1$=892 gives 54.
extern "C" __declspec(dllimport) void* __stdcall SelectObject(void* dc, void* obj);
extern "C" __declspec(dllimport) int __stdcall SetBkMode(void* dc, int mode);
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(void* dc, unsigned long c);

// 0x5027B0 — append a copy of a parsed sequence entry to the +0xB2C list:
// copy the fields, no sound (-1), fade 0, and a private copy of the text for
// text/sound/custom entries (kind 0/2/4; a numeric text is a string id, whose
// lookup result is unused). A kind-3 entry sets the screen duration instead.
struct T5027B0Node {
    T501B10Data* d;               // +0x00
    T5027B0Node* next;            // +0x04
    T5027B0Node* prev;            // +0x08
};
class T5027B0 : public TRIBE_Screen_Multimedia {
public:
    void Add_5027B0(T501B10Data* src);
};
#define HEAD5027B0 (*(T5027B0Node**)&seq_list_b2c)

#include "sim/C_cluster_520CE0.hpp"

// 0x502CB0 — read the sequence file (+0x7E8, else the 'bina' resource
// +0xB10 extracted to a temp file) and parse it (0x502E00).
#include "ui/tu_4BE0F0.hpp"

#undef CFG_500940
#undef CD_500940
#undef HEAD5027B0

#ifndef MATCHED_NATIVE
#define CFG_500940 ((char*)g_game_6645c4->progInfo_24 + 0xe49)
#endif
#ifndef MATCHED_NATIVE
#define CD_500940() ((char*)g_game_6645c4->registry_1D4->ReadString_4BE010(0, "CDPath"))
#endif
#ifndef MATCHED_NATIVE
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
    close_5FDA2B(fd1);
    close_5FDA2B(fd2);
    ((SpSI_500940)sub_5FCE14)(path, "%smedia\\backgrd%d.sin", CFG_500940, a);
    int fd = ((Open_500940)sub_5FDCD4)(path, 0, 0x100);
    if (fd == -1) {
        char* cd = CD_500940();
        if (cd) {
            ((SpSI_500940)sub_5FCE14)(path, "%sgame\\campaign\\media\\backgrd%d.sin", cd, a);
            fd = ((Open_500940)sub_5FDCD4)(path, 0, 0x100);
            if (fd != -1) {
                close_5FDA2B(fd);
                ((SpSI_500940)sub_5FCE14)(path, "%sgame\\campaign\\media\\backgrd%d", cd, a);
            }
        }
    } else {
        close_5FDA2B(fd);
        ((SpSI_500940)sub_5FCE14)(path, "%smedia\\backgrd%d", CFG_500940, a);
    }
    int dd = g_game_6645c4->drawArea_6C;
    if (!M_4B9B60(dd, path, -1, 1))
        goto fail;
    M_4A3760(path, -1);
    M_4A3430(path, -1);
    ((SpI_500940)sub_5FCE14)(blend, "campaign\\media\\cam%d.bln", a);
    fd = ((Open_500940)sub_5FDCD4)(blend, 0, 0x100);
    if (fd != -1)
        close_5FDA2B(fd);
    else {
        char* cd = CD_500940();
        if (cd) {
            ((SpSI_500940)sub_5FCE14)(cdblend, "%sgame\\campaign\\media\\cam%d.bln", cd, a);
            fd = ((Open_500940)sub_5FDCD4)(cdblend, 0, 0x100);
            if (fd != -1) {
                close_5FDA2B(fd);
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
    field_b28 = new TShape(name_8ec, -1);
    if (!field_b28)
        return;
    SetF8_4A3410(0x320, 0x258);
    if (field_b70 > 1) {
        field_b78 = new TDrawArea("scr_mm-bak", 1);
        if (!field_b78)
            return;
        field_b78->Attach_45FB60(*(int*)field_20, 0x320, 0x258, 0, 0);
        if (field_208 && field_b78->Lock_45FD90(0, 1)) {
            field_208->Draw_51EFF0(field_b78, 0, 0, 0, 0);
            field_b78->Unlock_45FE10(0);
        }
        field_b7c = new TDrawArea("scr_mm-pic", 1);
        if (!field_b7c)
            return;
        field_b7c->Attach_45FB60(*(int*)field_20, 0x320, 0x258, 0, 0);
        field_b78->Blt_460880(field_b7c, 0, 0, 0, 1);
        field_b80 = new TDrawArea("scr_mm-bln", 1);
        if (!field_b80)
            return;
        field_b80->Attach_45FB60(*(int*)field_20, 0x320, 0x258, 0, 0);
    }
    field_b0c = 1;
    field_afc = 0;
    return;
fail:
    field_dc = 1;
}
#endif
#undef CFG_500940
#undef CD_500940

#ifndef MATCHED_NATIVE
#define CFG_500940 ((char*)g_game_6645c4->progInfo_24 + 0xe49)
#endif
#ifndef MATCHED_NATIVE
#define CD_500940() ((char*)g_game_6645c4->registry_1D4->ReadString_4BE010(0, "CDPath"))
#endif
MATCH_FUNC(0x501100)
TRIBE_Screen_Multimedia* TRIBE_Screen_Multimedia::D_501100(int flags)
{
    ((Td501790*)this)->Other_501790();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}
#undef CFG_500940
#undef CD_500940

#ifndef MATCHED_NATIVE
#define CFG_500940 ((char*)g_game_6645c4->progInfo_24 + 0xe49)
#endif
#ifndef MATCHED_NATIVE
#define CD_500940() ((char*)g_game_6645c4->registry_1D4->ReadString_4BE010(0, "CDPath"))
#endif
#ifndef MATCHED_NATIVE
// C1 symbol-counter pad (docs/matching.md "0x556D50 and the C1 symbol
// counter"): 31 enumerators (structure pass 4; 1-2, 10, 21-41 match since the file went to address order; was 29 before the shared
// CRT/Win32 headers entered the TU) keep the cd/name spill reloads after the CD strcpy swap.
enum SymPad_501120 { kSymPad501120_0, kSymPad501120_1, kSymPad501120_2, kSymPad501120_3, kSymPad501120_4, kSymPad501120_5, kSymPad501120_6, kSymPad501120_7, kSymPad501120_8, kSymPad501120_9, kSymPad501120_10, kSymPad501120_11, kSymPad501120_12, kSymPad501120_13, kSymPad501120_14, kSymPad501120_15, kSymPad501120_16, kSymPad501120_17, kSymPad501120_18, kSymPad501120_19, kSymPad501120_20, kSymPad501120_21, kSymPad501120_22, kSymPad501120_23, kSymPad501120_24, kSymPad501120_25, kSymPad501120_26, kSymPad501120_27, kSymPad501120_28, kSymPad501120_29, kSymPad501120_30 };   // structure pass 4: 31 (1-2, 10, 21-41 match) after the file went to address order
MATCH_FUNC(0x501120)
C_vt625DA4_501120::C_vt625DA4_501120(char* name)
    : B500940("Custom Multimedia Screen")
{
    char path[260];
    char blend[260];
    char cdblend[260];
    if (!name)
        return;
    Reset_5018A0();
    field_b70 = 0x1f4;
    field_b74 = 2;
    field_afc = 1;
    sub_619980(0, 0);
    ((SpS_501120)sub_5FCE14)(name_7e8, "%s.mm", name);
    ((SpS_501120)sub_5FCE14)(name_8ec, "%s.slp", name);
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
    close_5FDA2B(fd1);
    close_5FDA2B(fd2);
    ((SpSS_500940)sub_5FCE14)(path, "%smedia\\%s.slp", CFG_500940, name);
    int fd = ((Open_500940)sub_5FDCD4)(path, 0, 0x100);
    if (fd == -1) {
        char* cd = CD_500940();
        if (cd) {
            ((SpSS_500940)sub_5FCE14)(path, "%sgame\\campaign\\media\\%s.slp", cd, name);
            fd = ((Open_500940)sub_5FDCD4)(path, 0, 0x100);
            if (fd != -1) {
                close_5FDA2B(fd);
                ((SpSS_500940)sub_5FCE14)(path, "%sgame\\campaign\\media\\%s", cd, name);
            }
        }
    } else {
        close_5FDA2B(fd);
        ((SpSS_500940)sub_5FCE14)(path, "%smedia\\%s", CFG_500940, name);
    }
    int dd = g_game_6645c4->drawArea_6C;
    if (!M_4B9B60(dd, path, -1, 1)) {
        field_dc = 1;
        return;
    }
    ((SpS_501120)sub_5FCE14)(blend, "campaign\\media\\%s.bln", name);
    fd = ((Open_500940)sub_5FDCD4)(blend, 0, 0x100);
    if (fd != -1)
        close_5FDA2B(fd);
    else {
        char* cd = CD_500940();
        if (cd) {
            ((SpSS_500940)sub_5FCE14)(cdblend, "%sgame\\campaign\\media\\%s.bln", cd, name);
            fd = ((Open_500940)sub_5FDCD4)(cdblend, 0, 0x100);
            if (fd != -1) {
                close_5FDA2B(fd);
                strcpy(blend, cdblend);
            }
        }
    }
    field_20->LoadTables_462110(blend);
    if (!Load_502CB0()) {
        field_dc = 1;
        return;
    }
    field_b28 = new TShape(name_8ec, -1);
    if (!field_b28)
        return;
    SetF8_4A3410(0x320, 0x258);
    if (field_b70 > 1) {
        field_b78 = new TDrawArea("scr_mm-bb", 1);
        if (!field_b78)
            return;
        field_b78->Attach_45FB60(*(int*)field_20, 0x320, 0x258, 0, 0);
        if (field_208 && field_b78->Lock_45FD90(0, 1)) {
            field_208->Draw_51EFF0(field_b78, 0, 0, 0, 0);
            field_b78->Unlock_45FE10(0);
        }
        field_b7c = new TDrawArea("scr_mm-pb", 1);
        if (!field_b7c)
            return;
        field_b7c->Attach_45FB60(*(int*)field_20, 0x320, 0x258, 0, 0);
        field_b78->Blt_460880(field_b7c, 0, 0, 0, 1);
        field_b80 = new TDrawArea("scr_mm-pb", 1);
        if (!field_b80)
            return;
        field_b80->Attach_45FB60(*(int*)field_20, 0x320, 0x258, 0, 0);
    }
    field_b0c = 1;
    field_afc = 0;
}
#endif
#undef CFG_500940
#undef CD_500940

#ifndef MATCHED_NATIVE
#define CFG_500940 ((char*)g_game_6645c4->progInfo_24 + 0xe49)
#endif
#ifndef MATCHED_NATIVE
#define CD_500940() ((char*)g_game_6645c4->registry_1D4->ReadString_4BE010(0, "CDPath"))
#endif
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
    FreeList_502BA0();
}
#endif
#undef CFG_500940
#undef CD_500940

#ifndef MATCHED_NATIVE
#define CFG_500940 ((char*)g_game_6645c4->progInfo_24 + 0xe49)
#endif
#ifndef MATCHED_NATIVE
#define CD_500940() ((char*)g_game_6645c4->registry_1D4->ReadString_4BE010(0, "CDPath"))
#endif
// 0x5018A0 — reset the multimedia state (+0xB04 = 1, +0xB08 = 5000 ms,
// +0xB60[4] = -1).
MATCH_FUNC(0x5018A0)
void TRIBE_Screen_Multimedia::Reset_5018A0()
{
    back_area_b78 = 0;
    pic_area_b7c = 0;
    blend_area_b80 = 0;
    custom_screen_b84 = 0;
    shape_b28 = 0;
    field_b30 = 0;
    start_time_af4 = 0;
    elapsed_af8 = 0;
    seq_list_b2c = 0;
    done_afc = 0;
    end_on_sound_b04 = 1;
    duration_b08 = 5000;
    field_b20 = 0;
    sound_b24 = 0;
    timer_running_b00 = 0;
    custom_created_b88 = 0;
    field_b8c = 0;
    shape_b34 = 0;
    for (int i = 0; i < 10; i++)
        field_b38[i] = 0;
    field_b60[0] = -1;
    field_b60[1] = -1;
    field_b60[2] = -1;
    field_b60[3] = -1;
}
#undef CFG_500940
#undef CD_500940

#ifndef MATCHED_NATIVE
#define CFG_500940 ((char*)g_game_6645c4->progInfo_24 + 0xe49)
#endif
#ifndef MATCHED_NATIVE
#define CD_500940() ((char*)g_game_6645c4->registry_1D4->ReadString_4BE010(0, "CDPath"))
#endif
MATCH_FUNC(0x501950)
int S50GetBulk::Get_501950()
{
    return *(int*)((char*)this + 0xafc);
}
#undef CFG_500940
#undef CD_500940

#ifndef MATCHED_NATIVE
#define CFG_500940 ((char*)g_game_6645c4->progInfo_24 + 0xe49)
#endif
#ifndef MATCHED_NATIVE
#define CD_500940() ((char*)g_game_6645c4->registry_1D4->ReadString_4BE010(0, "CDPath"))
#endif
MATCH_FUNC(0x501960)
int TRIBE_Screen_Multimedia::Action_501960(int a1, int a2, int a3, int a4)
{
    return ((S4A6360Fwd*)this)->M_4A6360(a1, a2, a3, a4);
}
#undef CFG_500940
#undef CD_500940

#ifndef MATCHED_NATIVE
#define CFG_500940 ((char*)g_game_6645c4->progInfo_24 + 0xe49)
#endif
#ifndef MATCHED_NATIVE
#define CD_500940() ((char*)g_game_6645c4->registry_1D4->ReadString_4BE010(0, "CDPath"))
#endif
MATCH_FUNC(0x501980)
int TRIBE_Screen_Multimedia::Set_501980(int a2, int a3, int a4, int a5, int a6)
{
    (void)a3; (void)a4; (void)a5; (void)a6;
    if (a2 == 27 || a2 == 32)
        this->done_afc = 1;
    return 0;
}
#undef CFG_500940
#undef CD_500940

#ifndef MATCHED_NATIVE
#define CFG_500940 ((char*)g_game_6645c4->progInfo_24 + 0xe49)
#endif
#ifndef MATCHED_NATIVE
#define CD_500940() ((char*)g_game_6645c4->registry_1D4->ReadString_4BE010(0, "CDPath"))
#endif
MATCH_FUNC(0x5019A0)
int TRIBE_Screen_Multimedia::Tick_5019A0()
{
    if (first_tick_b0c)
    {
        if (!strncmp_5FF7F0(name_1c, "Custom", 6))
        {
            first_tick_b0c = 0;
            M_501AF0();
            first_tick_b0c = 0;
        }
        else if (!strncmp_5FF7F0(name_1c, "Multimedia", 10))
        {
            if (!custom_created_b88)
                BuildCustom_501EB0();
            if (custom_screen_b84)
            {
                custom_created_b88 = 1;
                return 0;
            }
            first_tick_b0c = 0;
            M_501AF0();
            first_tick_b0c = 0;
        }
    }
    Timer_5032B0();
    Step_501B10();
    if (g_game_6645c4->field_200 == 0)
        g_game_6645c4->Hook_421EC0();
    if (end_on_sound_b04 == 1 && sound_b24 && !sound_b24->IsPlaying_520C40())
        done_afc = 1;
    if (done_afc == 1 && !strncmp_5FF7F0(name_1c, "Custom", 6))
    {
        g_panel_system_66ea48.SetCurrentPanel_49F770("Multimedia Screen", 0);
        if (custom_screen_b84)
            ((T5019A0Obj*)custom_screen_b84)->Delete_00(1);
        field_b8c = 1;
        custom_screen_b84 = 0;
        return 0;
    }
    return M_4A1160();
}
#undef CFG_500940
#undef CD_500940

#ifndef MATCHED_NATIVE
#define CFG_500940 ((char*)g_game_6645c4->progInfo_24 + 0xe49)
#endif
#ifndef MATCHED_NATIVE
#define CD_500940() ((char*)g_game_6645c4->registry_1D4->ReadString_4BE010(0, "CDPath"))
#endif
// 0x501AC0 — slot +0x30 (draw): base draw on a full redraw, then the
// sequence frame (0x501F70) with the redraw state kept; state cleared.
MATCH_FUNC(0x501AC0)
void TRIBE_Screen_Multimedia::Draw_501AC0()
{
    int state = need_redraw_38;
    if (state == 2)
        Draw_4B9B90();
    need_redraw_38 = state;
    DrawSequence_501F70();
    need_redraw_38 = 0;
}
#undef CFG_500940
#undef CD_500940

#ifndef MATCHED_NATIVE
#define CFG_500940 ((char*)g_game_6645c4->progInfo_24 + 0xe49)
#endif
#ifndef MATCHED_NATIVE
#define CD_500940() ((char*)g_game_6645c4->registry_1D4->ReadString_4BE010(0, "CDPath"))
#endif
MATCH_FUNC(0x501AF0)
void TRIBE_Screen_Multimedia::M_501AF0()
{
    this->start_time_af4 = g_61C3C8();
}
#undef CFG_500940
#undef CD_500940

#ifndef MATCHED_NATIVE
#define CFG_500940 ((char*)g_game_6645c4->progInfo_24 + 0xe49)
#endif
#ifndef MATCHED_NATIVE
#define CD_500940() ((char*)g_game_6645c4->registry_1D4->ReadString_4BE010(0, "CDPath"))
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x501B10)
void TRIBE_Screen_Multimedia::Step_501B10()
{
    char line[0x400];
    char path[0x104];
    T501B10Node* n;
    for (n = (T501B10Node*)seq_list_b2c; n; n = n->next) {
        if (!n->d)
            continue;
        if (n->d->start_1c <= elapsed_af8 && n->d->state_08 == 0) {
            switch (n->d->kind_04) {
            case 0:
                n->d->state_08 = 1;
                n->d->fade_34 = 0;
                sub_5FCE14(line, "%d s-txt %d (%d) @%d,%d\n", n->d->id_00, n->d->start_1c,
                           elapsed_af8, n->d->x_0c, n->d->y_10);
                OutputDebugStringA(line);
                SetRedraw_20(fade_mode_b70 > 1 ? 1 : 2);
                break;
            case 1:
                n->d->fade_34 = 0;
                n->d->state_08 = 1;
                sub_5FCE14(line, "%d s-pic %d (%d) @%d,%d f%d\n", n->d->id_00, n->d->start_1c,
                           elapsed_af8, n->d->x_0c, n->d->y_10, n->d->frame_24);
                OutputDebugStringA(line);
                SetRedraw_20(fade_mode_b70 > 1 ? 1 : 2);
                break;
            case 2: {
                sub_5FCE14(line, "%d s-snd %d (%d)\n", n->d->id_00, n->d->start_1c, elapsed_af8);
                OutputDebugStringA(line);
                TSound_Driver* snd = g_game_6645c4->soundManager_90;
                if (snd) {
                    sub_5FCE14(path, "campaign\\%s", n->d->name_28);
                    int h = snd->LoadEx_521090((int)path, 0, 0, 6);
                    if (h != -1) {
                        n->d->state_08 = 2;
                        n->d->sound_30 = h;
                        snd->Play_5215F0(h);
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
                TSound_Driver* snd = g_game_6645c4->soundManager_90;
                if (snd) {
                    int h = n->d->sound_30;
                    if (h != -1 && !snd->IsPlaying_5217F0(h)) {
                        n->d->state_08 = 4;
                        snd->Release_521470(h);
                    }
                }
                n->d->time_38 = now;
            }
        }
        unsigned end = n->d->len_20 + n->d->start_1c;
        if (end <= elapsed_af8 && (n->d->state_08 == 2 || n->d->state_08 == 1)) {
            switch (n->d->kind_04) {
            case 0:
                n->d->state_08 = 3;
                n->d->fade_34 = 100;
                sub_5FCE14(line, "%d e-txt %d (%d) @%d,%d\n", n->d->id_00, end, elapsed_af8,
                           n->d->x_0c, n->d->y_10);
                OutputDebugStringA(line);
                SetRedraw_20(fade_mode_b70 > 1 ? 1 : 2);
                break;
            case 1:
                n->d->state_08 = 3;
                n->d->fade_34 = 100;
                sub_5FCE14(line, "%d e-pic %d (%d) @%d,%d f%d\n", n->d->id_00, end, elapsed_af8,
                           n->d->x_0c, n->d->y_10, n->d->frame_24);
                OutputDebugStringA(line);
                SetRedraw_20(fade_mode_b70 > 1 ? 1 : 2);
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
            int v = (int)(elapsed_af8 - d->start_1c) * 10 / fade_mode_b70 * 10 + 1;
            if (v != d->fade_34) {
                d->fade_34 = v;
                SetRedraw_20(1);
            }
        }
        d = n->d;
        if (d->state_08 == 3 && d->fade_34 < 100) {
            int dt = elapsed_af8 - end;
            int v = 99 - dt * 10 / fade_mode_b70 * 10;
            if (dt >= fade_mode_b70)
                v = 0;
            if (v != d->fade_34) {
                d->fade_34 = v;
                SetRedraw_20(1);
            }
        }
    }
}
#endif
#undef CFG_500940
#undef CD_500940

#ifndef MATCHED_NATIVE
#define CFG_500940 ((char*)g_game_6645c4->progInfo_24 + 0xe49)
#endif
#ifndef MATCHED_NATIVE
#define CD_500940() ((char*)g_game_6645c4->registry_1D4->ReadString_4BE010(0, "CDPath"))
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x501EB0)
void TRIBE_Screen_Multimedia::BuildCustom_501EB0()
{
    T501EB0Node* node;
    if (seq_list_b2c && !done_afc)
    {
        node = seq_list_b2c;
        while (node)
        {
            T501EB0Data* d = node->data_00;
            if (d && d->kind_04 == 4 && d->text_28)
            {
                if (!custom_screen_b84)
                    custom_screen_b84 = 0;
                custom_screen_b84 = (TPanel*)new T501EB0Scr(node->data_00->text_28);
                g_panel_system_66ea48.SetCurrentPanel_49F770("Custom Multimedia Screen", 0);
            }
            node = node->next_04;
        }
    }
}
#endif
#undef CFG_500940
#undef CD_500940

#ifndef MATCHED_NATIVE
#define CFG_500940 ((char*)g_game_6645c4->progInfo_24 + 0xe49)
#endif
#ifndef MATCHED_NATIVE
#define CD_500940() ((char*)g_game_6645c4->registry_1D4->ReadString_4BE010(0, "CDPath"))
#endif
#ifndef MATCHED_NATIVE
// wave 6 2026-12-21 (blk 86 -> 85): the first SelectObject's DC as a named argument local (D5 argloc.py).
WIP_FUNC(0x501F70)
void TRIBE_Screen_Multimedia::DrawSequence_501F70()
{
    T501EB0Node* node;
    T501EB0Data* d;
    int r[4];
    int any;
    if (!seq_list_b2c || done_afc)
        return;
    if (need_redraw_38 == 2 || fade_mode_b70 == 1) {
        OutputDebugStringA("RedrawFull\n");
        for (node = seq_list_b2c; node; node = node->next_04) {
            d = node->data_00;
            if (d && d->kind_04 == 1) {
                if (d->field_08 == 2 || d->field_08 == 1) {
                    if (shape_b28 && shape_b28->valid_14
                        && render_area_20->Lock_45FD90("scr_multim::pe", 1)) {
                        shape_b28->Draw_51EFF0(render_area_20, d->x_0c, d->y_10, d->frame_24, 0);
                        render_area_20->Unlock_45FE10("scr_multim::pe");
                    }
                    d->field_08 = 2;
                } else if (d->field_08 == 3) {
                    d->field_08 = 4;
                }
            }
        }
        for (node = seq_list_b2c; node; node = node->next_04) {
            d = node->data_00;
            if (d && d->kind_04 == 0) {
                if (d->field_08 == 2 || d->field_08 == 1) {
                    if (d->text_28 && render_area_20->GetDC_45FE50("scr_multim::pe")) {
                        SetBkMode(render_area_20->DC_38, 1);
                        SetTextColor(render_area_20->DC_38, d->color_2c);
                        int font;
                        switch (d->frame_24) {
                        case 1: font = 0x10; break;
                        case 2: font = 0x14; break;
                        case 3: font = 0x15; break;
                        case 4: font = 0x17; break;
                        case 0: font = 0xf; break;
                        default: font = 0xf; break;
                        }
                        void* fh = *(void**)g_game_6645c4->Font_41F6A0(font);
                        void* dc = render_area_20->DC_38;
                        void* old = SelectObject(dc, fh);
                        SetRect(r, d->x_0c, d->y_10, d->x_0c + d->w_14 - 1, d->y_10 + d->h_18 - 1);
                        DrawTextA(render_area_20->DC_38, (const char*)d->text_28, -1, r, 0x10);
                        SelectObject(render_area_20->DC_38, old);
                        render_area_20->ReleaseDC_45FEA0("scr_multim::pe");
                    }
                    d->field_08 = 2;
                } else if (d->field_08 == 3) {
                    d->field_08 = 4;
                }
            }
        }
        return;
    }
    if (draw_mode_b74 == 1) {
        for (node = seq_list_b2c; node; node = node->next_04) {
            d = node->data_00;
            if (d && d->field_08 == 3) {
                if (d->fade_34 == 100)
                    d->fade_34 = fade_mode_b70 > 1 ? 99 : 0;
                SetRect(r, d->x_0c, d->y_10, d->x_0c + d->w_14 - 1, d->y_10 + d->h_18 - 1);
                if (d->fade_34 > 0) {
                    render_area_20->BlendBlt_462250(r[0], r[1], r, pic_area_b7c, back_area_b78,
                                                            blend_area_b80, d->fade_34);
                } else {
                    back_area_b78->Blt_460880(render_area_20, r[0], r[1], r, 0);
                    back_area_b78->Blt_460880(pic_area_b7c, r[0], r[1], r, 0);
                    d->field_08 = 4;
                }
            }
        }
    }
    any = 0;
    for (node = seq_list_b2c; node; node = node->next_04) {
        d = node->data_00;
        if (d && d->field_08 == 1 && d->kind_04 == 1) {
            any = 1;
            if (d->fade_34 == 0) {
                if (draw_mode_b74 == 2)
                    pic_area_b7c->Blt_460880(back_area_b78, 0, 0, 0, 1);
                if (shape_b28 && shape_b28->valid_14
                    && pic_area_b7c->Lock_45FD90("scr_multim::pe", 1)) {
                    if (draw_mode_b74 == 2 && bg_pic_208)
                        bg_pic_208->Draw_51EFF0(pic_area_b7c, 0, 0, 0, 0);
                    shape_b28->Size_51EB40(d->frame_24, &d->w_14, &d->h_18);
                    shape_b28->Draw_51EFF0(pic_area_b7c, d->x_0c, d->y_10, d->frame_24, 0);
                    pic_area_b7c->Unlock_45FE10("scr_multim::pe");
                }
                d->fade_34 = fade_mode_b70 > 1 ? 1 : 100;
            }
        }
    }
    for (node = seq_list_b2c; node; node = node->next_04) {
        d = node->data_00;
        if (d && d->field_08 == 1 && d->kind_04 == 0) {
            any = 1;
            if (d->fade_34 == 0) {
                if (d->text_28 && pic_area_b7c->GetDC_45FE50("scr_multim::pe")) {
                    SetBkMode(pic_area_b7c->DC_38, 1);
                    SetTextColor(pic_area_b7c->DC_38, d->color_2c);
                    int font;
                    switch (d->frame_24) {
                    case 1: font = 0x10; break;
                    case 2: font = 0x14; break;
                    case 3: font = 0x15; break;
                    case 4: font = 0x17; break;
                    case 0: font = 0xf; break;
                    default: font = 0xf; break;
                    }
                    void* fh = *(void**)g_game_6645c4->Font_41F6A0(font);
                    void* old = SelectObject(pic_area_b7c->DC_38, fh);
                    SetRect(r, d->x_0c, d->y_10, d->x_0c + d->w_14 - 1, d->y_10 + d->h_18 - 1);
                    DrawTextA(pic_area_b7c->DC_38, (const char*)d->text_28, -1, r, 0x10);
                    SelectObject(pic_area_b7c->DC_38, old);
                    pic_area_b7c->ReleaseDC_45FEA0("scr_multim::pe");
                }
                d->fade_34 = fade_mode_b70 > 1 ? 1 : 100;
            }
        }
    }
    if (draw_mode_b74 == 1) {
        if (!any)
            return;
        for (node = seq_list_b2c; node; node = node->next_04) {
            d = node->data_00;
            if (d && d->field_08 == 1 && d->fade_34 > 1) {
                SetRect(r, d->x_0c, d->y_10, d->x_0c + d->w_14 - 1, d->y_10 + d->h_18 - 1);
                if (d->fade_34 < 100) {
                    render_area_20->BlendBlt_462250(r[0], r[1], r, pic_area_b7c, back_area_b78,
                                                            blend_area_b80, d->fade_34);
                } else {
                    pic_area_b7c->Blt_460880(render_area_20, r[0], r[1], r, 1);
                    d->field_08 = 2;
                }
            }
        }
        return;
    }
    int level = -1;
    if (!any)
        return;
    for (node = seq_list_b2c; node; node = node->next_04) {
        d = node->data_00;
        if (d && d->field_08 == 1 && d->fade_34 > 1) {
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
            if (d->fade_34 >= 100)
                d->field_08 = 2;
            level = d->fade_34;
        }
    }
    if (level >= 100) {
        SetRect(r, field_b60[0], field_b60[1], field_b60[2], field_b60[3]);
        pic_area_b7c->Blt_460880(render_area_20, r[0], r[1], r, 1);
        return;
    }
    if (level != -1) {
        SetRect(r, field_b60[0], field_b60[1], field_b60[2], field_b60[3]);
        render_area_20->BlendBlt_462250(r[0], r[1], r, pic_area_b7c, back_area_b78,
                                                blend_area_b80, level);
    }
}
#endif
#undef CFG_500940
#undef CD_500940

#ifndef MATCHED_NATIVE
#define CFG_500940 ((char*)g_game_6645c4->progInfo_24 + 0xe49)
#endif
#ifndef MATCHED_NATIVE
#define CD_500940() ((char*)g_game_6645c4->registry_1D4->ReadString_4BE010(0, "CDPath"))
#endif
#define HEAD5027B0 (*(T5027B0Node**)&seq_list_b2c)
#pragma intrinsic(memset)
#pragma intrinsic(strlen)
#pragma intrinsic(strcpy)
// Matched 2026-12-17 (Scripts/guided_search.py, blk 28 -> 0): the append branch's
// kind-3 arm clears name_28 itself (`if (kind == 3) {...; name = 0;} else {name = 0;}`).
// VC6 cross-jumps the two stores back into one, but the extra copy's picks put the
// `sound_30 = -1` store back on an immediate like the original (the -1 had stayed in ecx).
MATCH_FUNC(0x5027B0)
void T5027B0::Add_5027B0(T501B10Data* src)
{
    if (!HEAD5027B0) {
        HEAD5027B0 = (T5027B0Node*)new_5F8F60(0xc);
        HEAD5027B0->prev = 0;
        HEAD5027B0->next = 0;
        HEAD5027B0->d = (T501B10Data*)new_5F8F60(0x3c);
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
            if (isdigit_5FD0A0(*src->name_28)) {
                GetString_4A2180(atoi_5FD067(src->name_28));
                int len = strlen(src->name_28);
                if (len <= 0)
                    return;
                HEAD5027B0->d->name_28 = (char*)malloc_5F8F80(len + 1);
                memset(HEAD5027B0->d->name_28, 0, len + 1);
                strcpy(HEAD5027B0->d->name_28, src->name_28);
                return;
            }
            if (!src->name_28)
                return;
            int len = strlen(src->name_28);
            if (len <= 0)
                return;
            HEAD5027B0->d->name_28 = (char*)malloc_5F8F80(len + 1);
            memset(HEAD5027B0->d->name_28, 0, len + 1);
            strcpy(HEAD5027B0->d->name_28, src->name_28);
            return;
        }
        if (kind == 3) {
            end_on_sound_b04 = 0;
            duration_b08 = src->len_20;
        }
        return;
    }
    T5027B0Node* p = HEAD5027B0;
    T5027B0Node* last = p;
    while (p) {
        last = p;
        p = p->next;
    }
    T5027B0Node* n = (T5027B0Node*)new_5F8F60(0xc);
    n->prev = 0;
    n->next = 0;
    n->d = 0;
    if (n) {
        n->d = (T501B10Data*)new_5F8F60(0x3c);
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
                    n->d->name_28 = (char*)malloc_5F8F80(len + 1);
                    memset(n->d->name_28, 0, len + 1);
                    strcpy(n->d->name_28, src->name_28);
                }
            } else {
                if (kind == 3) {
                    end_on_sound_b04 = 0;
                    duration_b08 = src->len_20;
                    n->d->name_28 = 0;
                } else {
                    n->d->name_28 = 0;
                }
            }
        }
    }
    n->prev = last;
    last->next = n;
}
#pragma function(strcpy)
#pragma function(strlen)
#pragma function(memset)
#undef CFG_500940
#undef CD_500940
#undef HEAD5027B0
#pragma function(memset)
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CFG_500940 ((char*)g_game_6645c4->progInfo_24 + 0xe49)
#endif
#ifndef MATCHED_NATIVE
#define CD_500940() ((char*)g_game_6645c4->registry_1D4->ReadString_4BE010(0, "CDPath"))
#endif
#define HEAD5027B0 (*(T5027B0Node**)&seq_list_b2c)
#pragma function(strcpy)
#pragma function(strlen)
// 0x502BA0 — free the sequence list from the tail back to the head: stop
// each sound entry's sound, free each entry's buffer, entry and node.
MATCH_FUNC(0x502BA0)
void TRIBE_Screen_Multimedia::FreeList_502BA0()
{
    if (!seq_list_b2c)
        return;
    T501EB0Node* n = seq_list_b2c;
    for (T501EB0Node* p = n; p; p = p->next_04)
        n = p;
    T501EB0Node* cur = n;
    while (cur != seq_list_b2c) {
        n = cur->prev_08;
        if (cur) {
            if (cur->data_00) {
                TSound_Driver* snd;
                if (cur->data_00->kind_04 == 2 && cur->data_00->field_08 == 2
                    && g_game_6645c4 && (snd = g_game_6645c4->soundManager_90) != 0) {
                    int id = cur->data_00->sound_30;
                    if (id != -1) {
                        snd->Stop_521720(id);
                        snd->Release_521470(id);
                    }
                }
                if (cur->data_00->text_28)
                    free_5F90B0((void*)cur->data_00->text_28);
                free_5F90B0(cur->data_00);
            }
            free_5F90B0(cur);
        }
        cur = n;
    }
    if (seq_list_b2c) {
        if (seq_list_b2c->data_00) {
            if (seq_list_b2c->data_00->text_28)
                free_5F90B0((void*)seq_list_b2c->data_00->text_28);
            free_5F90B0(seq_list_b2c->data_00);
        }
        free_5F90B0(seq_list_b2c);
    }
}
#undef CFG_500940
#undef CD_500940
#undef HEAD5027B0
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CFG_500940 ((char*)g_game_6645c4->progInfo_24 + 0xe49)
#endif
#ifndef MATCHED_NATIVE
#define CD_500940() ((char*)g_game_6645c4->registry_1D4->ReadString_4BE010(0, "CDPath"))
#endif
#define HEAD5027B0 (*(T5027B0Node**)&seq_list_b2c)
#pragma function(strcpy)
#pragma function(strlen)
#pragma intrinsic(memset)
MATCH_FUNC(0x502CB0)
int TRIBE_Screen_Multimedia::Load_502CB0()
{
    char tmp[0x104];
    void* h;
    char* data = 0;
    int size = 0;
    tmp[0] = 0;
    void* f = fopen_5FCE01(name_7e8, "r");
    if (!f) {
        if (sub_4BE550(0x62696e61, seq_res_id_b10, tmp, &h)) {
            fclose_5FCD00(h);
            f = fopen_5FCE01(tmp, "r");
        }
        if (!f) {
            if (tmp[0])
                unlink_5FCC68(tmp);
            return 0;
        }
    }
    if (!fseek_5FFB8D(f, 0, 2)) {
        size = ftell_5FFE0B(f);
        fseek_5FFB8D(f, 0, 0);
        data = (char*)malloc_5F8F80(size);
        memset(data, 0, size);
        int got = fread_5FFD23(data, 1, size, f);
        if (got != size) {
#ifndef MATCHED_NATIVE
            __asm nop
#endif
            size = got;
        }
    }
    if (f)
        fclose_5FCD00(f);
    if (tmp[0])
        unlink_5FCC68(tmp);
    Parse_502E00(data, size);
    if (data)
        free_5F90B0(data);
    return 1;
}
#pragma function(memset)
#undef CFG_500940
#undef CD_500940
#undef HEAD5027B0
#pragma function(memset)
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CFG_500940 ((char*)g_game_6645c4->progInfo_24 + 0xe49)
#endif
#ifndef MATCHED_NATIVE
#define CD_500940() ((char*)g_game_6645c4->registry_1D4->ReadString_4BE010(0, "CDPath"))
#endif
#define HEAD5027B0 (*(T5027B0Node**)&seq_list_b2c)
#pragma function(strcpy)
#pragma function(strlen)
// 0x502E00 — parse the sequence text: whitespace-separated fields per line
// (id, TEXT/PICT/SND/WND/MULT, x, y, w, h, start, length, frame, "text",
// r, g, b[, end]); a line starting with a letter is a comment. Each complete
// line is clipped to 800x600, shortened by the fade time for text/picture
// entries, given the screen's colour when black, and appended (0x5027B0).
#pragma intrinsic(memset)
MATCH_FUNC(0x502E00)
int TRIBE_Screen_Multimedia::Parse_502E00(char* data, int size)
{
    T501B10Data d;
    char tok[512];
    char text[512];
    unsigned char r, g;
    int state;
    int nl;
    int have;
    int len;
    int i;
    nl = 1;
    state = 1;
    have = 0;
    memset(tok, 0, 256);
    len = 0;
    i = 0;
    d.id_00 = 0;
    d.kind_04 = 0;
    d.state_08 = 0;
    d.x_0c = 0;
    d.y_10 = 0;
    d.pad_14[0] = 0;
    d.pad_14[1] = 0;
    d.start_1c = 0;
    d.len_20 = 0;
    d.frame_24 = 0;
    d.name_28 = 0;
    d.pad_2c = 0;
    d.sound_30 = 0;
    d.fade_34 = 0;
    d.time_38 = 0;
    r = 0;
    g = 0;
    for (; i <= size; i++) {
        if (data[i] == ' ' || data[i] == '\t' || data[i] == '\n') {
            if (data[i] == '\n') {
                if (nl) {
                    nl = 1;
                    have = 0;
                } else {
                    have = 1;
                    nl = have;
                }
            } else
                nl = 0;
            tok[len] = 0;
            if (!have)
                continue;
            switch (state) {
            case 0:
                if (nl)
                    state = 0;
                break;
            case 1:
                d.id_00 = atoi_5FD067(tok);
                break;
            case 2:
                if (!strcmpi_5FF460(tok, "TEXT"))
                    d.kind_04 = 0;
                else if (!strcmpi_5FF460(tok, "PICT"))
                    d.kind_04 = 1;
                else if (!strcmpi_5FF460(tok, "SND"))
                    d.kind_04 = 2;
                else if (!strcmpi_5FF460(tok, "WND"))
                    d.kind_04 = 3;
                else if (!strcmpi_5FF460(tok, "MULT"))
                    d.kind_04 = 4;
                break;
            case 3:
                d.x_0c = atoi_5FD067(tok);
                break;
            case 4:
                d.y_10 = atoi_5FD067(tok);
                break;
            case 5:
                d.pad_14[0] = atoi_5FD067(tok);
                break;
            case 6:
                d.pad_14[1] = atoi_5FD067(tok);
                break;
            case 7:
                d.start_1c = atoi_5FD067(tok);
                break;
            case 8:
                d.len_20 = atoi_5FD067(tok);
                break;
            case 9:
                d.frame_24 = atoi_5FD067(tok);
                break;
            case 10:
                if (d.kind_04 == 0 || d.kind_04 == 2 || d.kind_04 == 4)
                    d.name_28 = text;
                else
                    d.name_28 = 0;
                break;
            case 11:
                r = (unsigned char)atoi_5FD067(tok);
                break;
            case 12:
                g = (unsigned char)atoi_5FD067(tok);
                break;
            case 13:
                d.pad_2c = (r | ((unsigned short)g << 8)) | ((unsigned)(unsigned char)atoi_5FD067(tok) << 16);
                if (!nl)
                    break;
            case 14:
                d.state_08 = 0;
                if (d.x_0c + d.pad_14[0] - 1 > 800)
                    d.pad_14[0] = 800 - d.x_0c;
                if (d.y_10 + d.pad_14[1] - 1 > 600)
                    d.pad_14[1] = 600 - d.y_10;
                if (fade_mode_b70 > 1 && (d.kind_04 == 0 || d.kind_04 == 1))
                    d.len_20 += -100 - fade_mode_b70;
                if (!d.pad_2c)
                    d.pad_2c = btn_color0_330;
                ((T5027B0*)this)->Add_5027B0(&d);
                if (nl)
                    state = 0;
                break;
            }
            state++;
            have = 0;
            len = 0;
            continue;
        }
        if (data[i] == '"') {
            len = 0;
            while (i < size) {
                text[len++] = data[++i];
                if (data[i] == '\n' || data[i] == '"') {
                    text[--len] = 0;
                    break;
                }
            }
            if (data[i] == '"' && state == 10) {
                have = 1;
                continue;
            }
        }
        if (!isalnum_5FD0F0(data[i]))
            continue;
        switch (state) {
        case 1:
            if (isalpha_5FD072(data[i])) {
                state = 0;
                break;
            }
        case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
        case 11: case 12: case 13:
            have = 1;
            tok[len++] = data[i];
            break;
        case 10:
            break;
        }
    }
    return 0;
}
#pragma function(memset)
#undef CFG_500940
#undef CD_500940
#undef HEAD5027B0
#pragma function(memset)
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CFG_500940 ((char*)g_game_6645c4->progInfo_24 + 0xe49)
#endif
#ifndef MATCHED_NATIVE
#define CD_500940() ((char*)g_game_6645c4->registry_1D4->ReadString_4BE010(0, "CDPath"))
#endif
#define HEAD5027B0 (*(T5027B0Node**)&seq_list_b2c)
#pragma function(strcpy)
#pragma function(strlen)
// 0x5032B0 — timer: advance the running/paused time pair (+0xAF4/+0xAF8);
// without sound-end mode, done once the elapsed time passes +0xB08.
MATCH_FUNC(0x5032B0)
void TRIBE_Screen_Multimedia::Timer_5032B0()
{
    if (timer_running_b00)
        start_time_af4 = g_61C3C8() - elapsed_af8;
    else
        elapsed_af8 = g_61C3C8() - start_time_af4;
    if (!end_on_sound_b04 && elapsed_af8 > duration_b08)
        done_afc = 1;
}
#undef CFG_500940
#undef CD_500940
#undef HEAD5027B0
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

#ifndef MATCHED_NATIVE
#define CFG_500940 ((char*)g_game_6645c4->progInfo_24 + 0xe49)
#endif
#ifndef MATCHED_NATIVE
#define CD_500940() ((char*)g_game_6645c4->registry_1D4->ReadString_4BE010(0, "CDPath"))
#endif
MATCH_FUNC(0x503310)
int TRIBE_Screen_Multimedia::Set_503310(int a, int b, int c, int d, int e)
{
    (void)a; (void)b; (void)c; (void)d; (void)e;
    done_afc = 1;
    return 1;
}
#undef CFG_500940
#undef CD_500940

#ifndef MATCHED_NATIVE
#define CFG_500940 ((char*)g_game_6645c4->progInfo_24 + 0xe49)
#endif
#ifndef MATCHED_NATIVE
#define CD_500940() ((char*)g_game_6645c4->registry_1D4->ReadString_4BE010(0, "CDPath"))
#endif
#define HEAD5027B0 (*(T5027B0Node**)&seq_list_b2c)
#pragma function(strcpy)
#pragma function(strlen)
// 0x503320 — slot +0xD0 (focus): base handler, then pause/resume the game
// object's sound for the active state.
MATCH_FUNC(0x503320)
void TRIBE_Screen_Multimedia::Focus_503320(int on)
{
    Focus_4B9BB0(on);
    if (have_focus_78)
        g_game_6645c4->M_41F920();
    else
        g_game_6645c4->M_41F8B0();
}
#undef CFG_500940
#undef CD_500940
#undef HEAD5027B0
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)
