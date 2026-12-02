// T6645Ef — shared declaration (identical copies were in ui/C_cluster_498AD0.cpp, ui/C_cluster_498E00.cpp, ui/free_ui.cpp)
#pragma once

// 0x4EDC70 — one-shot dialog/device action guarded by global 0x740694. Set the
// guard, and when +0x78 is set hand g_6645C4's +0x90 object its +0x08/+0x0C pair
// through the matched 0x5217F0 (falling back to 0x5215F0 when it reports no
// change), dispatch the +0x7FC object's vtable slot +0x14 when the +0x8F8
// pointer's +0x6C is set, run the matched 0x421EC0 when g_6645C4+0x200 is clear,
// and when +0xC24/+0xC25 are set compare clock() - +0xC08 against 0x1388 to decide
// the 0x4EDD40 action. Finally clear the guard and run M_4A1160.
class T6645Ef {
public:
    char pad_00[0x08];
    int field_08;                 // +0x08
    int field_0c;                 // +0x0C
    char pad_10[0x90 - 0x10];
    void* field_90;               // +0x90
    char pad_94[0x200 - 0x94];
    int field_200;                // +0x200
};
