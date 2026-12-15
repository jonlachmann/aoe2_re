// Basegame (C_vt61DF78, app/C_vt61DF78.hpp) window/session handlers
// 0x41F470/0x41F540, all __stdcall thunks.
#include "app/C_vt61DF78.hpp"

extern void* (__stdcall *g_61C2B0)(void* a1);
extern void (__stdcall *g_61C2C4)(void* a1, void* a2);
extern int (__stdcall *g_61C040)(int a1);
extern void (__stdcall *g_61C294)(void* a1, void* a2, int a3);
extern void (__stdcall *g_61C2B4)(void* a1, void* a2);

MATCH_FUNC(0x41F540)
void C_vt61DF78::M_41F540()
{
    if (hwnd_28) {
        void* got = g_61C2B0(hwnd_28);
        char buf[16];
        g_61C2C4(hwnd_28, buf);
        int size = g_61C040(4);
        g_61C294(got, buf, size);
        g_61C2B4(hwnd_28, got);
    }
}

// 0x41F470 — window/session state handler. When +0x2C is clear it runs the
// 0x41F540 handoff and releases +0x28; otherwise it checks 0x61C2A0, and when
// +0x30 is clear attempts 0x61C29C and the 0x45EF10 update. The nonzero +0x30
// path switches on (0x45E930 & 0xff): 1 returns 0, 2 runs the matched
// 0x45EA60 clear + 0x422420 mark and returns 1, 3 releases +0x28 and 0x61C2EC,
// and any other value returns 1.
extern void (__stdcall *g_61C298)(void* a1, int a2);
extern int (__stdcall *g_61C2A0)(int a1);
extern int (__stdcall *g_61C29C)(void* a1, void* a2, int a3);
extern void (__stdcall *g_61C2EC)(void* a1);
#include "gfx/C_cluster_45DF20.hpp"   // +0x68 DirectDraw device (ctor 0x45DDB0)

MATCH_FUNC(0x41F470)
int C_vt61DF78::M_41F470()
{
    if (field_2C == 0)
    {
        M_41F540();
        g_61C298(hwnd_28, 0);
        return 0;
    }
    if (g_61C2A0((int)hwnd_28) != 0)
    {
        g_61C298(hwnd_28, 0);
        return 0;
    }
    if (appActive_30 == 0)
    {
        int local[4];
        if (g_61C29C(hwnd_28, local, 0) != 0)
            ((C_cluster_45DF20*)drawSystem_68)->Present_45EF10((T45DFRect*)local);
        g_61C298(hwnd_28, 0);
        return 0;
    }
    switch (((C_cluster_45DF20*)drawSystem_68)->Restore_45E930() & 0xff)
    {
    case 1:
        return 0;
    case 2:
        ((C_cluster_45DF20*)drawSystem_68)->Clear_45EA60();
        Mark_422420();
        break;
    case 3:
        g_61C298(hwnd_28, 0);
        g_61C2EC(hwnd_28);
        return 0;
    }
    return 1;
}
