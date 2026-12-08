// C_cluster_498E00 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "ui/S498DC0.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "sim/C_cluster_520CE0.hpp"
#include <string.h>
extern "C" __declspec(dllimport) int __stdcall mciSendCommandA(int a1, unsigned int a2, unsigned int a3, int a4);
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

// 0x498E00 — state-byte dispatcher on the 0x4988E0/0x498AD0 object. Clamp a1
// to [-10000, 0]; publish it at +0x254 when a2 is nonzero; return when +0x114
// is clear. Then load g_6645C4's +0x90 C_cluster_520CE0 and switch on the
// +0x104 state byte:
//   1/2 -> gate +0x27C, scale (span)*[a1+10000]/10000 from +0x3AC/+0x3A8 into
//         +0x3F0, then run g_61C3D4(+0x280, buffer +0x3D8, 0);
//   3   -> gate the +0x90 object and run M_521780(+0x258, a1), resetting +0x258;
//   4   -> same call, written so VC6 reloads +0x258 late into eax.
extern int (__stdcall *g_61C3D4)(int a1, int* a2, int a3);
MATCH_FUNC(0x498E00)
void S498DC0::M_498E00(int a1, int a2)
{
    if (a1 < -10000)
        a1 = -10000;
    else if (a1 > 0)
        a1 = 0;
    if (a2 != 0)
        field_254 = a1;
    if (field_114 == 0)
        return;
    C_cluster_520CE0* obj = g_6645c4->field_90;
    switch ((unsigned char)field_104)
    {
    case 1:
    case 2:
    {
        if (field_27c == 0)
            return;
        unsigned int scaled = (unsigned int)(field_3ac - field_3a8) *
                              (unsigned int)(a1 + 0x2710) / 0x2710u;
        field_3f0 = scaled;
        g_61C3D4(field_280, (int*)((char*)this + 0x3d8), 0);
        return;
    }
    case 3:
    {
        if (obj == 0)
            return;
        int key = field_258;
        obj->M_521780(key, a1);
        field_258 = -1;
        return;
    }
    case 4:
    {
        if (obj == 0)
            return;
        obj->M_521780(field_258, a1);
        field_258 = -1;
        return;
    }
    }
    return;
}

// 0x498F80 — play the named track: copy the name to +0x129, set the range
// fields; fade in through 0x499720 when fading is set up, else open/play it
// through 0x4990E0. Not in mode 1.
MATCH_FUNC(0x498F80)
int S498DC0::M_498F80(char* name, int a2, int a3)
{
    if (field_104 == 1)
        return 0;
    strcpy(&field_129, name);
    field_230 = 0;
    field_234 = 0;
    field_238 = 0;
    field_23c = a3;
    field_240 = a2;
    if (field_128 != 0 && field_268 != 0 && (unsigned int)field_26c > 0) {
        M_499720();
        return 1;
    }
    return M_4990E0(0, 0, &field_129, 0, a3);
}

// 0x499510 — pause (MCI_PAUSE) the playing track; a pending fade only
// latches +0x25C/+0x260.
MATCH_FUNC(0x499510)
int S498DC0::M_499510()
{
    if (field_114 == 0 || field_128 == 0)
        return 0;
    if (field_25c != 0) {
        field_260 = 0;
        return 1;
    }
    field_25c = 1;
    if (field_260 != 0) {
        field_260 = 0;
        return 1;
    }
    switch ((unsigned char)field_104) {
    case 2:
        mciSendCommandA(field_118, 0x809, 2, 0);
        return 1;
    case 1:
        mciSendCommandA(field_118, 0x809, 2, 0);
        break;
    }
    return 1;
}

// 0x4995B0 — resume (MCI_PLAY from the +0x11C parms) a paused track, or
// restart the fade through 0x499850; counts successful plays at +0x24C.
MATCH_FUNC(0x4995B0)
int S498DC0::M_4995B0()
{
    if (field_114 == 0 || field_128 == 0 || field_25c == 0)
        return 0;
    field_25c = 0;
    field_260 = 0;
    if (field_270 != 0) {
        M_499850();
        return 1;
    }
    switch ((unsigned char)field_104) {
    case 2:
        if (mciSendCommandA(field_118, 0x806, 0, (int)field_11c) == 0)
            field_24c++;
        break;
    case 1:
        if (mciSendCommandA(field_118, 0x806, 0, (int)field_11c) == 0)
            field_24c++;
        break;
    }
    return 1;
}

// 0x499760 — fade tick: step the +0x274 level by the elapsed time over the
// +0x26C fade length; past the floor, stop/restart the track (0x499690,
// 0x499850), else apply the level through 0x498E00.
MATCH_FUNC(0x499760)
void S498DC0::M_499760()
{
    if (field_25c != 0)
        return;
    float elapsed = (float)(timeGetTime() - field_278);
    if (field_274 <= -10000 && field_128 != 0)
        M_499690();
    float len = (float)(unsigned int)field_26c;
    int level = field_274 += (int)(elapsed / len * -10000.0f);
    if (level <= -10000 - (int)(250.0f / len * 10000.0f)) {
        if (field_128 != 0)
            M_499690();
        if (field_270 != 0)
            M_499850();
        return;
    }
    M_498E00(level, 0);
    field_278 = timeGetTime();
}
