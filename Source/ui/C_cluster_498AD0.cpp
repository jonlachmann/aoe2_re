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

// 0x498700 — music player constructor (0x41DAA0-area caller `new`s it as
// T498700 in C_vt61DF78.cpp). Stores mode byte and args 2..4 (arg 5 unused),
// zeroes the state, reads the "CDPath" registry value through the app's
// +0x1D4 object, builds the +0x00 music path for the mode, then opens it
// through 0x4988E0.
class S4BE010 {                 // 0x4BE010 registry read (local view)
public:
    void* M_4BE010(int a1, int a2);
};
class T498700App {
public:
    char pad_00[0x24];
    char* field_24;               // +0x24 config base
    char pad_28[0x1d4 - 0x28];
    S4BE010* field_1d4;           // +0x1D4 registry object
    char pad_1d8[0x210 - 0x1d8];
    char field_210[4];            // +0x210 install directory
};
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);
extern void* __cdecl sub_5FCE01(char* name, char* mode);   // fopen
extern int __cdecl sub_5FCD00(void* f);                    // fclose

MATCH_FUNC(0x498700)
S498DC0* S498DC0::Init_498700(char mode, int a2, int a3, int a4, int a5)
{
    field_104 = mode;
    field_108 = a4;
    field_10c = a2;
    field_110 = a3;
    field_114 = 0;
    field_118 = 0;
    field_128 = 0;
    field_230 = 0;
    field_234 = 0;
    field_238 = 0;
    field_23c = 0;
    field_240 = 0;
    field_244 = 0;
    field_248 = 0;
    field_24c = 0;
    field_250 = 1;
    field_254 = 0;
    field_25c = 0;
    field_260 = 0;
    field_264 = 0;
    field_268 = 0;
    field_26c = 2000;
    field_270 = 0;
    field_278 = 0;
    field_27c = 0;
    field_280 = 0;
    field_3f4 = 0;
    field_258 = -1;
    field_129 = 0;
    ((T498700App*)g_6645c4)->field_1d4->M_4BE010(0, (int)ADDR(0x64d83c));
    switch ((unsigned char)field_104) {
    case 1:
        break;
    case 2:
        sub_5FCE14(pad_00, (char*)ADDR(0x653314), ((T498700App*)g_6645c4)->field_210,
                   ((T498700App*)g_6645c4)->field_24 + 0xf4e);
        break;
    case 3:
        sub_5FCE14(pad_00, (char*)ADDR(0x64d854), ((T498700App*)g_6645c4)->field_210,
                   ((T498700App*)g_6645c4)->field_24 + 0x1362);
        break;
    case 4:
        sub_5FCE14(pad_00, (char*)ADDR(0x64d854), ((T498700App*)g_6645c4)->field_210,
                   ((T498700App*)g_6645c4)->field_24 + 0x1362);
        break;
    default:
        sub_5FCE14(pad_00, ((T498700App*)g_6645c4)->field_24 + 0xf4e);
        break;
    }
    M_4988E0();
    return this;
}

// 0x4988D0 — tail-call forwarder to 0x498AD0.
extern void sub_498AD0();
MATCH_FUNC(0x4988D0)
void __cdecl sub_4988D0()
{
    sub_498AD0();
}

// 0x4988E0 — open the music source for the +0x104 mode: 1 = MCI sequencer
// (open, time format, track count into +0x248), 2 = count the
// "%smusic%d.mid" files under the +0x00 path, 3/4 = bump +0x248. Modes 1/2
// derive +0x250/+0x254 from the 0x498BF0 volume span. Other modes fail.
struct T4988E0Status { int cb; int ret; int item; int track; };
struct T4988E0Set { int cb; int fmt; int audio; };
struct T4988E0Open { int cb; int dev; int type; char* elem; char* alias; };

MATCH_FUNC(0x4988E0)
int S498DC0::M_4988E0()
{
    T4988E0Status status;
    T4988E0Set set;
    T4988E0Open open;
    char buf[0x1000];
    switch ((unsigned char)field_104) {
    case 1:
        open.type = 0x204;
        if (mciSendCommandA(0, 0x803, 0x3102, (int)&open) != 0)
            return 0;
        field_114 = 1;
        field_118 = open.dev;
        set.fmt = 10;
        mciSendCommandA(open.dev, 0x80d, 0x402, (int)&set);
        status.item = 3;
        if (mciSendCommandA(field_118, 0x814, 0x102, (int)&status) == 0)
            field_248 = status.ret;
        if (M_498BF0()) {
            field_250 = (unsigned int)field_3f0 * 10000
                        / (unsigned int)(field_3ac - field_3a8) - 10000;
            field_254 = field_250;
        }
        return 1;
    case 2:
        if (M_498BF0()) {
            field_250 = (unsigned int)field_3f0 * 10000
                        / (unsigned int)(field_3ac - field_3a8) - 10000;
            field_254 = field_250;
        }
        field_248 = 0;
        {
            int done = 0;
            while (!done) {
                sub_5FCE14(buf, (char*)ADDR(0x653320), pad_00, field_248 + 1);
                void* f = sub_5FCE01(buf, (char*)ADDR(0x64d2b4));
                if (f == 0)
                    done = 1;
                else {
                    sub_5FCD00(f);
                    field_248++;
                }
            }
        }
        field_114 = 1;
        return 1;
    case 3:
    case 4:
        field_114 = 1;
        field_248++;
        return 1;
    }
    return 0;
}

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

// 0x498BF0 — find a mixer whose line (+0x104 mode 1: MIDI synth 0x1005,
// else wave out 0x1004) has a volume control; leave it open at +0x280 with
// the control details window at +0x3D8 and set +0x27C. Returns 1 on success.
extern "C" __declspec(dllimport) unsigned int __stdcall mixerGetNumDevs();
extern "C" __declspec(dllimport) int __stdcall mixerOpen(int* a1, unsigned int a2, int a3, int a4, int a5);
extern "C" __declspec(dllimport) int __stdcall mixerGetLineInfoA(int a1, int* a2, int a3);
extern "C" __declspec(dllimport) int __stdcall mixerGetLineControlsA(int a1, int* a2, int a3);
extern "C" __declspec(dllimport) int __stdcall mixerGetControlDetailsA(int a1, int* a2, int a3);
extern "C" __declspec(dllimport) unsigned int __stdcall mixerClose(int hmx);
#pragma intrinsic(memset)
MATCH_FUNC(0x498BF0)
int S498DC0::M_498BF0()
{
    unsigned int n = mixerGetNumDevs();
    if (n <= 0)
        return 0;
    for (unsigned int i = 0; i < n; i++) {
        if (mixerOpen(&field_280, i, 0, 0, 0) != 0)
            continue;
        memset(&field_284, 0, 0xa8);
        field_284 = 0xa8;
        if (field_104 == 1)
            field_29c = 0x1005;
        else
            field_29c = 0x1004;
        if (mixerGetLineInfoA(field_280, &field_284, 3) == 0) {
            memset(&field_32c, 0, 0x18);
            memset(&field_344, 0, 0x94);
            field_32c = 0x18;
            field_330 = field_290;
            field_334 = 0x50030001;
            field_338 = 1;
            field_33c = 0x94;
            field_340 = &field_344;
            if (mixerGetLineControlsA(field_280, &field_32c, 2) == 0) {
                memset(&field_3d8, 0, 0x18);
                int* details = &field_3f0;
                *details = 0;
                field_3d8 = 0x18;
                field_3dc = field_348;
                field_3e0 = 1;
                field_3e8 = 4;
                field_3ec = details;
                if (mixerGetControlDetailsA(field_280, &field_3d8, 0) == 0) {
                    field_27c = 1;
                    return 1;
                }
            }
        }
        mixerClose(field_280);
        field_280 = 0;
    }
    return 0;
}
#pragma function(memset)

// 0x498D80 — close the mixer (+0x280) when the +0x27C open flag is set.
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

MATCH_FUNC(0x498DC0)
int S498DC0::M_498DC0(char a1)
{
    if (a1 == field_104)
        return field_114;
    M_498AD0();
    field_104 = a1;
    return M_4988E0();
}
