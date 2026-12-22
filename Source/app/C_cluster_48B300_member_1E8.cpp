// 0x41F920 — basegame (RGE_Base_Game, app/C_vt61DF78.hpp) dialog teardown:
// release the +0x1F4 cursor latch through the 0x61C284/0x61C288 slots, or
// the +0x1E8 mouse pointer's 0x48B490 when +0x74 is set and +0x1F8 clear.
#include "app/C_vt61DF78.hpp"

extern void (__stdcall *g_61C284)(int a1);
extern void (__stdcall *g_61C288)(void* a1, int a2, int a3);

// +0x1E8 mouse pointer (TMousePointer) method the body calls (lifted only).
#include "types/ui/C_cluster_48B300.h"

MATCH_FUNC(0x41F920)
void RGE_Base_Game::M_41F920()
{
    if (field_1f4 != 0) {
        if (customMouse_74 == 0 || field_1f8 != 0) {
            g_61C284(0);
            g_61C288(hwnd_28, -0xc, 0);
        } else {
            ((C_cluster_48B300*)mousePtr_1E8)->Disable_48B490();
        }
        field_1f4 = 0;
    }
}

// 0x41F980 — choose the system or the game cursor: with +0x74 set the
// argument decides (+0x1F8), else the system one. Game cursor: clear the
// window class cursor and show the +0x1E8 pointer (0x48B4F0 while the latch
// +0x1F4 is set, else 0x48B490); system cursor: 0x48B490, then restore the
// latched +0x1FC cursor (or none).
MATCH_FUNC(0x41F980)
void RGE_Base_Game::M_41F980(int show)
{
    if (customMouse_74 != 0)
        field_1f8 = show;
    else
        field_1f8 = 1;
    if (customMouse_74 != 0 && field_1f8 == 0) {
        g_61C284(0);
        g_61C288(hwnd_28, -0xc, 0);
        if (field_1f4 != 0)
            ((C_cluster_48B300*)mousePtr_1E8)->Enable_48B4F0();
        else
            ((C_cluster_48B300*)mousePtr_1E8)->Disable_48B490();
        return;
    }
    ((C_cluster_48B300*)mousePtr_1E8)->Disable_48B490();
    if (field_1f4 != 0) {
        g_61C284(field_1fc);
        g_61C288(hwnd_28, -0xc, field_1fc);
    } else {
        g_61C284(0);
        g_61C288(hwnd_28, -0xc, 0);
    }
}
