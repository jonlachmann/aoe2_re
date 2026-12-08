// C_cluster_498AD0 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "ui/S498DC0.hpp"

// Callee class identities: the same +0x114/+0x250/+0x258 mixer state is reset
// through 499660 and the device close helper 498D80, while 521470 releases the
// lookup key on the +0x90 C_cluster_520CE0 child.
class C_cluster_498AD0 {
public:
    int M_499660();
};
extern "C" __declspec(dllimport) int __stdcall mciSendCommandA(int a1, unsigned int a2, unsigned int a3, int a4);
#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
#include "sim/C_cluster_520CE0.hpp"

// 0x498AD0 — mixer teardown dispatcher on the +0x114 gate. Reset the mixer
// state through 499660, then switch on the +0x104 mode byte:
//   1 -> report the +0x250 slot if it has not claimed one, run the device
//        reset 498D80, send mciSendCommandA(+0x118, 0x804, 2, 0), then clear
//        +0x118/+0x114/+0x248;
//   2 -> report/reset the slot and clear +0x114/+0x248 without mci;
//   3 -> clear +0x248/+0x114, and when the +0x90 child exists release the
//        +0x258 lookup key through 521470 and reset it to -1;
//   4 -> same as 3 but reloads +0x258 late into eax.
// Any other mode byte returns immediately.
MATCH_FUNC(0x498AD0)
void S498DC0::M_498AD0()
{
    if (field_114 == 0)
        return;
    ((C_cluster_498AD0*)this)->M_499660();
    C_vt62C1E0* gt = g_6645c4;
    C_cluster_520CE0* child = gt->field_90;
    switch ((unsigned char)field_104)
    {
    case 1:
        if (field_250 != 1)
        {
            M_498E00(field_250, 0);
            field_250 = 1;
        }
        M_498D80();
        mciSendCommandA(field_118, 0x804, 2, 0);
        field_118 = 0;
        field_114 = 0;
        field_248 = 0;
        break;
    case 2:
        if (field_250 != 1)
        {
            M_498E00(field_250, 0);
            field_250 = 1;
        }
        M_498D80();
        field_114 = 0;
        field_248 = 0;
        break;
    case 3:
        field_248 = 0;
        field_114 = 0;
        if (child != 0)
        {
            child->M_521470(field_258);
            field_258 = -1;
        }
        break;
    case 4:
        field_248 = 0;
        field_114 = 0;
        if (child != 0)
        {
            int key = field_258;
            child->M_521470(key);
            field_258 = -1;
        }
        break;
    default:
        return;
    }
}

// 0x498D80 — close the mixer (+0x280) when the +0x27C open flag is set.
extern "C" __declspec(dllimport) unsigned int __stdcall mixerClose(int hmx);
MATCH_FUNC(0x498D80)
void S498DC0::M_498D80()
{
    if (field_27c == 0)
        return;
    if (field_280 != 0) {
        mixerClose(field_280);
        field_280 = 0;
    }
    field_27c = 0;
}
