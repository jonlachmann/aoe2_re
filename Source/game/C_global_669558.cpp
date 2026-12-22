// C_global_669558 — bodies moved out of free_game.cpp by the class map's
// "0x669558" cluster. That attribution is wrong for 0x428460/0x428470: they are
// TCommunications_Handler (comm object) methods (0x4316A0 calls 0x428470 with
// ecx = this; the app calls 0x428460 on its +0x1B0 comm object). 0x669558 is the
// logger handle passed to 0x4378C0.
#include "Function.hpp"
#include "matched_mem.h"
#include "globals.hpp"
#include "game/C_global_66451C.hpp"
#include "game/Sc439CB0.hpp"

extern void __cdecl sub_4378C0(int a1, ...);

// The +0x130C window handle is reported through PostMessageA and the 0x4378C0
// logger by the two wrappers below.
extern int (__stdcall *g_61C32C)(int a1, int a2, int a3, int a4);

MATCH_FUNC(0x428460)
void TCommunications_Handler::PostNotify_428460(int a1)
{
    PostToWindow_428470(a1, 0);
}

// 0x428470 — post a 0x400 (WM_USER) message to the +0x130C window with the
// two arguments, then log the same pair through 0x4378C0.
MATCH_FUNC(0x428470)
void TCommunications_Handler::PostToWindow_428470(int a1, int a2)
{
    int hwnd = hwnd_130c;
    g_61C32C(hwnd, 0x400, a1, a2);
    sub_4378C0(g_669558, 0x64db80, a1, a2);
}

// 0x439CB0 — constructor seeding the 0x37 0x24-stride records.
extern void __cdecl Hook_439CB0_log(int a1, int a2, int a3);
