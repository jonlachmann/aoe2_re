// tchatlog.cpp: TU042 of the original link order (0x422980-0x423260), low confidence; name: inferred: core nv:0x422A40 TChatLog.
// Classes: nv:0x422A40; chat log
// Assembled by Scripts/tu_move.py from Source/game/C_cluster_422A40.cpp, Source/game/C_vt61E15C.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/game/C_cluster_422A40.cpp
// TChatLog — bodies moved out of free_game.cpp by owner evidence
// (class map or same-class address neighbours).
#include "Function.hpp"
#include "C_cluster_422A40.hpp"
#include "matched_mem.h"
#include "game/S422D50.hpp"
#include "game/T4ED280Global.hpp"
#include "game/C_global_66451C.hpp"
#include "sim/C_vt62C1E0.hpp"
#include <string.h>

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

// 0x422D00 — release the 51 pointer slots at +0x54, then clear +0x124.

// 0x422980 — initialize the S422D50-derived grid object: zero the two 10-entry
// arrays, `new` a 0x198 name object through the matched 0x58A780 initializer
// (argument is g_game_6645c4+0x80), store it at +0x128, set +0 to the caller's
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

// 0x422A40 — helper call then release the pointer field at +0x128.
#include "sim/S58A780.hpp"   // Tr58A7E0

// 0x422A80 — chat log: append "<prefix><from>: <text>" (or "<prefix><text>")
// to the 51-slot ring at +0x54, post 0x400/(0x17D5|0x17D6) to the window at +0,
// and echo the line to the on-screen chat object at +0x128 (0x58A810) unless
// the sender is muted in +0x2C. A leading ';' marks a system line (prefix 0x2F4C).
extern int (__stdcall* g_61C32C)(void* hwnd, int msg, int w, unsigned int l); // PostMessageA
extern char g_662BE0[];
typedef int (__cdecl* Sprintf3_422A80)(char* buf, const char* fmt, const char* a, const char* b, const char* c);
typedef int (__cdecl* Sprintf2_422A80)(char* buf, const char* fmt, const char* a, const char* b);
extern "C" int __cdecl sub_5FCE14(char* buf, const char* fmt, ...);
extern "C" void* sub_5F8FF0(int n, int size);

// sub_422DD0 (VA 0x422DD0, 0xB bytes) - member: tail-calls the object at +0x128
// when present, otherwise returns void.
#include "sim/S58A780.hpp"

// 0x422DE0 — forward the arg to the chat object at +0x128 (0x58A9D0); 1 when absent.
#include "sim/S58A780.hpp"

// ---- from Source/game/C_vt61E15C.cpp
// RGE_Color_Table — bodies moved out of free_game.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "C_vt61E15C.hpp"
#include "matched_mem.h"
#include "game/PalEntry422FF0.hpp"
#include "gfx/TDrawArea.hpp"
extern void __cdecl Blend_422E20(PaletteEntry* from, PaletteEntry* out, int target,
                                 int percent, int a5, int a6);

// 0x422E20/0x422FF0 — palette blend and timed fade helpers (0x4233E0 below
// blends through 0x422E20).
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

// 0x4233E0 — ctor of the vtable-0x61E15C colour-remap object (dtor 0x423360):
// take the palette from `src` (or the draw area via 0x461C70), blend it toward
// `tint` by `percent` through 0x422E20, then for every blended entry store the
// index of the nearest original colour (squared RGB distance) in the 256-byte
// table at +0x08.
extern void* __cdecl sub_5F8F60(int a1);
void __cdecl Blend_422E20(PaletteEntry* from, PaletteEntry* out, int target,
                          int percent, int a5, int a6);
// 0x423260 — ctor from a world file (TWorldColor, read by 0x5E3FD0): read
// the nine dwords +0x04, +0x0C..+0x28; type 10 loads the 256-entry +0x08 map
// from data\\shadow.col ("%d" per entry). Clears +0x2C..+0x37.
extern void __cdecl rge_read_4BE980(int fd, void* buf, int size);
extern void* __cdecl sub_5FCE01(const char* name, const char* mode);   // fopen
extern int __cdecl sub_5FCD00(void* f);                                // fclose
extern int __cdecl sub_5FE1FC(void* f, const char* fmt, ...);          // fscanf
typedef int (__cdecl *Fscanf3Fn_423260)(void* f, const char* fmt, int* v);
// 0x423380 — ctor from a text line: type into +0x04, then the eight dwords
// +0x0C..+0x28 via fscanf("%d %d %d %d %d %d %d %d"). Clears +0x08, +0x2C..+0x37.
typedef int (__cdecl *Fscanf8Fn_423380)(void* f, const char* fmt, int* a, int* b, int* c,
                                        int* d, int* e, int* g, int* h, int* k);

// 0x4235F0 — write the nine dwords +0x04, +0x0C..+0x28 (rge_write 0x4BEBD0).
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);


// The 0x58A780 ctor argument must come through an inline const getter: a plain
// ->field_80 read makes VC6 load it into edx instead of the original's ecx.
#pragma intrinsic(memset)
MATCH_FUNC(0x422980)
TChatLog* TChatLog::Init_422980(int a1)
{
    memset(chatTo_04, 0, sizeof(chatTo_04));
    memset(arr_2c, 0, sizeof(arr_2c));
    S422980Name* p = new S422980Name(((TG6645L*)g_game_6645c4)->Get_80());
    *(int*)((char*)this) = a1;
    display_128 = (Tr58A7E0*)p;
    wrapped_120 = 0;
    for (int i3 = 0; i3 < 51; i3++)
        lines_54[i3] = 0;
    lineIndex_124 = 0;
    for (int i4 = 0; i4 <= 9; i4++)
        SetChatTo_422D50(i4, 0);
    return this;
}
#pragma function(memset)
#pragma function(memset)

MATCH_FUNC(0x422A40)
void TChatLog::Destroy_422A40()
{
    ClearLines_422D00();
    Tr58A7E0* p = this->display_128;
    if (p) {
        p->Other_58A7E0();
        sub_5F90B0(p);
    }
}

MATCH_FUNC(0x422A70)
int T4ED280Global::GetDisplay_422A70()
{
    return *(int*)((char*)this + 0x128);
}

MATCH_FUNC(0x422A80)
int TChatLog::AddLine_422A80(const char* from, const char* text, int player, int priv)
{
#ifndef MATCHED_NATIVE
    char prefix[0x400];
    char msg[0x800];
    if (*text == ';') {
        memcpy(msg, text + 1, strlen(text) - 1);
        strcpy(prefix, g_game_6645c4->GetStringStatic_020(0x2f4c));
        msg[strlen(text) - 1] = 0;
    } else {
        strcpy(msg, text);
        strcpy(prefix, g_662BE0);
    }
    if (!msg)
        return 0;
    if (++lineIndex_124 > 0x32) {
        lineIndex_124 = 0;
        wrapped_120 = 1;
    }
    if (lines_54[lineIndex_124])
        sub_5F90B0((void*)lines_54[lineIndex_124]);
    int len = strlen(msg) + 1;
    if (from)
        len += strlen(from) + 2;
    len += strlen(prefix);
    lines_54[lineIndex_124] = (int)sub_5F8FF0(len, 1);
    if (!lines_54[lineIndex_124])
        return 0;
    if (from)
        ((Sprintf3_422A80)sub_5FCE14)((char*)lines_54[lineIndex_124], "%s%s: %s", prefix, from, msg);
    else
        ((Sprintf2_422A80)sub_5FCE14)((char*)lines_54[lineIndex_124], "%s%s", prefix, msg);
    if (priv)
        g_61C32C(*(void**)pad_00, 0x400, 0x17d6, lineIndex_124);
    else
        g_61C32C(*(void**)pad_00, 0x400, 0x17d5, lineIndex_124);
    if (display_128) {
        if (player == -1 || !arr_2c[player])
            ((S58A780*)display_128)->Chat_58A810(msg, player == g_comm_handler_664520->GetMe_42D470());
    }
    return 1;
#else
    return 0;
#endif
}

MATCH_FUNC(0x422CE0)
int S422D50::GetLine_422CE0(int i)
{
    if (i >= 0 && i <= 0x32)
        return lines_54[i];
    return 0;
}

MATCH_FUNC(0x422D00)
void TChatLog::ClearLines_422D00()
{
    for (int i = 0; i < 0x33; ++i) {
        void* p = (void*)lines_54[i];
        if (p)
            sub_5F90B0(p);
        lines_54[i] = 0;
    }
    lineIndex_124 = 0;
}

// 0x422D40 — set +0x00 (the window that receives the chat notifications).
MATCH_FUNC(0x422D40)
void S422D50::M_422D40(int v)
{
    *(int*)((char*)this + 0x0) = v;
}

MATCH_FUNC(0x422D50)
void S422D50::SetChatTo_422D50(int i, int v)
{
    if (i > 0 && i <= 9)
        chatTo_04[i] = v;
}

MATCH_FUNC(0x422D70)
int S422D50::GetChatTo_422D70(int i)
{
    if (i >= 0 && i <= 9)
        return chatTo_04[i];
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

MATCH_FUNC(0x422DD0)
void TChatLog::M_422DD0()
{
    Tr58A7E0* a = display_128;
    if (a != 0)
        ((S58A780*)a)->Free_58A9A0();
}

MATCH_FUNC(0x422DE0)
int TChatLog::M_422DE0(int a)
{
    if (display_128)
        return ((S58A780*)display_128)->M_58A9D0(a);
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

// 0x422E20 — blend each palette entry toward the `target` colour (passed as a
// packed r,g,b,f dword) by `percent`: sort r/g/b descending, lightness =
// (mid+min)*(255-max)/512 + max, new channel = from + (target*light/255 -
// from) * percent / 100. Entries a5/a6 are copied unchanged.
MATCH_FUNC(0x422E20)
void __cdecl Blend_422E20(PaletteEntry* from, PaletteEntry* out, int target,
                          int percent, int a5, int a6)
{
    int c[3];
    int i, j, k, t, lum;
    for (i = 0; i < 256; i++)
    {
        if (i == a5 || i == a6)
        {
            out[i].peRed = from[i].peRed;
            out[i].peGreen = from[i].peGreen;
            out[i].peBlue = from[i].peBlue;
            out[i].peFlags = from[i].peFlags;
        }
        else
        {
            c[0] = from[i].peRed;
            c[1] = from[i].peGreen;
            c[2] = from[i].peBlue;
            for (k = 0; k < 2; k++)
                for (j = 0; j < 2; j++)
                    if (c[j] < c[j + 1])
                    {
                        t = c[j];
                        c[j] = c[j + 1];
                        c[j + 1] = t;
                    }
            lum = (c[1] + c[2]) * (255 - c[0]) / 512 + c[0];
            out[i].peRed = from[i].peRed + ((((unsigned char*)&target)[0] * lum / 255 - from[i].peRed) * percent / 100);
            out[i].peGreen = from[i].peGreen + ((((unsigned char*)&target)[1] * lum / 255 - from[i].peGreen) * percent / 100);
            out[i].peBlue = from[i].peBlue + ((((unsigned char*)&target)[2] * lum / 255 - from[i].peBlue) * percent / 100);
            out[i].peFlags = from[i].peFlags;
        }
    }
}

MATCH_FUNC(0x422FF0)
void __cdecl FadePalette_422FF0(TDrawArea* area, int target, float duration, char fade_in,
                                PaletteEntry* src, int a5, int a6)
{
    char done = 0;
    PaletteEntry from[256];
    PaletteEntry out[256];
    int i;

    for (i = 0; i < 256; i++)
    {
        from[i].peRed = 0;
        out[i].peRed = 0;
        from[i].peBlue = 0;
        out[i].peBlue = 0;
        from[i].peGreen = 0;
        out[i].peGreen = 0;
        from[i].peFlags = 0;
        out[i].peFlags = 0;
    }
    if (src == 0)
    {
        area->CopyPalette_461C70((int*)from);
    }
    else
    {
        for (i = 0; i < 256; i++)
        {
            from[i].peRed = src[i].peRed;
            from[i].peBlue = src[i].peBlue;
            from[i].peGreen = src[i].peGreen;
            from[i].peFlags = src[i].peFlags;
        }
    }

    int start = timeGetTime();
    float dur2 = duration * duration;
    int percent;
    float t;
    if (fade_in == 1)
    {
        do
        {
            t = (float)(int)(timeGetTime() - start) * 0.001f;
            if (duration <= 0.0 || t > duration || t < 0.0f ||
                (percent = (int)(t * t / dur2 * 100.0f)) >= 100)
            {
                percent = 100;
                done = 1;
            }
            Blend_422E20(from, out, target, percent, a5, a6);
            area->SetPalette_461CA0((char*)out);
        } while (!done);
    }
    else
    {
        do
        {
            t = duration - (float)(int)(timeGetTime() - start) * 0.001f;
            if (duration <= 0.0 || t > duration || t < 0.0f ||
                (percent = (int)(t * t / dur2 * 100.0f)) <= 0)
            {
                percent = 0;
                done = 1;
            }
            Blend_422E20(from, out, target, percent, a5, a6);
            area->SetPalette_461CA0((char*)out);
        } while (!done);
    }
}
