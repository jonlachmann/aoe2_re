// 0x41F920 — basegame (C_vt61DF78, app/C_vt61DF78.hpp) dialog teardown:
// release the +0x1F4 cursor latch through the 0x61C284/0x61C288 slots, or
// the +0x1E8 mouse pointer's 0x48B490 when +0x74 is set and +0x1F8 clear.
#include "app/C_vt61DF78.hpp"

extern void (__stdcall *g_61C284)(int a1);
extern void (__stdcall *g_61C288)(void* a1, int a2, int a3);

// +0x1E8 mouse pointer (C_mouseptr) method the body calls (lifted only).
class T48B490 {
public:
    void Hook_48B490();
};

MATCH_FUNC(0x41F920)
void C_vt61DF78::M_41F920()
{
    if (field_1f4 != 0) {
        if (field_74 == 0 || field_1f8 != 0) {
            g_61C284(0);
            g_61C288(field_28, -0xc, 0);
        } else {
            ((T48B490*)field_1E8)->Hook_48B490();
        }
        field_1f4 = 0;
    }
}
