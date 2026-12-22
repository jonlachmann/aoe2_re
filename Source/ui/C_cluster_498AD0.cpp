// C_cluster_498AD0 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "matched_mem.h"
#include "ui/S498DC0.hpp"

// Callee class identities: the same +0x114/+0x250/+0x258 mixer state is reset
// through 499660 and the device close helper 498D80, while 521470 releases the
// lookup key on the +0x90 TSound_Driver child.
#include "types/ui/C_cluster_498AD0.h"
extern "C" __declspec(dllimport) int __stdcall mciSendCommandA(int a1, unsigned int a2, unsigned int a3, int a4);
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "sim/C_cluster_520CE0.hpp"

// 0x498700 — music player constructor (0x41DAA0-area caller `new`s it as
// T498700 in C_vt61DF78.cpp). Stores mode byte and args 2..4 (arg 5 unused),
// zeroes the state, reads the "CDPath" registry value through the app's
// +0x1D4 object, builds the +0x00 music path for the mode, then opens it
// through 0x4988E0.
#include "ui/C_cluster_4BDE90.hpp"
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
TMusic_System* TMusic_System::Init_498700(char mode, int a2, int a3, int a4, int a5)
{
    mode_104 = mode;
    field_108 = a4;
    field_10c = a2;
    hwnd_110 = a3;
    active_114 = 0;
    device_118 = 0;
    playing_128 = 0;
    first_230 = 0;
    last_234 = 0;
    current_238 = 0;
    position_23c = 0;
    loop_240 = 0;
    field_244 = 0;
    track_count_248 = 0;
    play_count_24c = 0;
    mixer_slot_250 = 1;
    volume_254 = 0;
    field_25c = 0;
    paused_260 = 0;
    deactivated_264 = 0;
    fade_enabled_268 = 0;
    fade_len_26c = 2000;
    fading_270 = 0;
    fade_start_278 = 0;
    mixer_open_27c = 0;
    hmixer_280 = 0;
    field_3f4 = 0;
    lookup_key_258 = -1;
    name_129 = 0;
    ((T498700App*)g_game_6645c4)->field_1d4->ReadString_4BE010(0, (int)g_str_cdpath_64D83C);
    switch ((unsigned char)mode_104) {
    case 1:
        break;
    case 2:
        sub_5FCE14(pad_00, g_str_s_s_midi_653314, g_game_6645c4->installDir_210,
                   ((T498700App*)g_game_6645c4)->field_24 + 0xf4e);
        break;
    case 3:
        sub_5FCE14(pad_00, g_str_s_s_64D854, g_game_6645c4->installDir_210,
                   ((T498700App*)g_game_6645c4)->field_24 + 0x1362);
        break;
    case 4:
        sub_5FCE14(pad_00, g_str_s_s_64D854, g_game_6645c4->installDir_210,
                   ((T498700App*)g_game_6645c4)->field_24 + 0x1362);
        break;
    default:
        sub_5FCE14(pad_00, ((T498700App*)g_game_6645c4)->field_24 + 0xf4e);
        break;
    }
    Open_4988E0();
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
int TMusic_System::Open_4988E0()
{
    T4988E0Status status;
    T4988E0Set set;
    T4988E0Open open;
    char buf[0x1000];
    switch ((unsigned char)mode_104) {
    case 1:
        open.type = 0x204;
        if (mciSendCommandA(0, 0x803, 0x3102, (int)&open) != 0)
            return 0;
        active_114 = 1;
        device_118 = open.dev;
        set.fmt = 10;
        mciSendCommandA(open.dev, 0x80d, 0x402, (int)&set);
        status.item = 3;
        if (mciSendCommandA(device_118, 0x814, 0x102, (int)&status) == 0)
            track_count_248 = status.ret;
        if (OpenMixer_498BF0()) {
            mixer_slot_250 = (unsigned int)level_3f0 * 10000
                        / (unsigned int)(vol_max_3ac - vol_min_3a8) - 10000;
            volume_254 = mixer_slot_250;
        }
        return 1;
    case 2:
        if (OpenMixer_498BF0()) {
            mixer_slot_250 = (unsigned int)level_3f0 * 10000
                        / (unsigned int)(vol_max_3ac - vol_min_3a8) - 10000;
            volume_254 = mixer_slot_250;
        }
        track_count_248 = 0;
        {
            int done = 0;
            while (!done) {
                sub_5FCE14(buf, g_str_s_music_d_mid_653320, pad_00, track_count_248 + 1);
                void* f = sub_5FCE01(buf, g_str_r_64D2B4);
                if (f == 0)
                    done = 1;
                else {
                    sub_5FCD00(f);
                    track_count_248++;
                }
            }
        }
        active_114 = 1;
        return 1;
    case 3:
    case 4:
        active_114 = 1;
        track_count_248++;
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
void TMusic_System::Close_498AD0()
{
    if (active_114 == 0)
        return;
    Forget_499660();
    TRIBE_Game* gt = g_game_6645c4;
    TSound_Driver* child = gt->soundManager_90;
    switch ((unsigned char)mode_104)
    {
    case 1:
        if (mixer_slot_250 != 1)
        {
            SetVolume_498E00(mixer_slot_250, 0);
            mixer_slot_250 = 1;
        }
        CloseMixer_498D80();
        mciSendCommandA(device_118, 0x804, 2, 0);
        device_118 = 0;
        active_114 = 0;
        track_count_248 = 0;
        break;
    case 2:
        if (mixer_slot_250 != 1)
        {
            SetVolume_498E00(mixer_slot_250, 0);
            mixer_slot_250 = 1;
        }
        CloseMixer_498D80();
        active_114 = 0;
        track_count_248 = 0;
        break;
    case 3:
        track_count_248 = 0;
        active_114 = 0;
        if (child != 0)
        {
            child->Release_521470(lookup_key_258);
            lookup_key_258 = -1;
        }
        break;
    case 4:
        track_count_248 = 0;
        active_114 = 0;
        if (child != 0)
        {
            int key = lookup_key_258;
            child->Release_521470(key);
            lookup_key_258 = -1;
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
int TMusic_System::OpenMixer_498BF0()
{
    unsigned int n = mixerGetNumDevs();
    if (n <= 0)
        return 0;
    for (unsigned int i = 0; i < n; i++) {
        if (mixerOpen(&hmixer_280, i, 0, 0, 0) != 0)
            continue;
        memset(&line_cb_284, 0, 0xa8);
        line_cb_284 = 0xa8;
        if (mode_104 == 1)
            component_type_29c = 0x1005;
        else
            component_type_29c = 0x1004;
        if (mixerGetLineInfoA(hmixer_280, &line_cb_284, 3) == 0) {
            memset(&ctrls_cb_32c, 0, 0x18);
            memset(&ctrl_cb_344, 0, 0x94);
            ctrls_cb_32c = 0x18;
            ctrls_line_id_330 = line_id_290;
            ctrl_type_334 = 0x50030001;
            ctrl_count_338 = 1;
            ctrl_size_33c = 0x94;
            ctrl_ptr_340 = &ctrl_cb_344;
            if (mixerGetLineControlsA(hmixer_280, &ctrls_cb_32c, 2) == 0) {
                memset(&details_cb_3d8, 0, 0x18);
                int* details = &level_3f0;
                *details = 0;
                details_cb_3d8 = 0x18;
                details_ctrl_id_3dc = ctrl_id_348;
                channels_3e0 = 1;
                details_size_3e8 = 4;
                details_ptr_3ec = details;
                if (mixerGetControlDetailsA(hmixer_280, &details_cb_3d8, 0) == 0) {
                    mixer_open_27c = 1;
                    return 1;
                }
            }
        }
        mixerClose(hmixer_280);
        hmixer_280 = 0;
    }
    return 0;
}
#pragma function(memset)

// 0x498D80 — close the mixer (+0x280) when the +0x27C open flag is set.
MATCH_FUNC(0x498D80)
void TMusic_System::CloseMixer_498D80()
{
    if (mixer_open_27c == 0)
        return;
    if (hmixer_280 != 0) {
        mixerClose(hmixer_280);
        hmixer_280 = 0;
    }
    mixer_open_27c = 0;
}

MATCH_FUNC(0x498DC0)
int TMusic_System::SetMode_498DC0(char a1)
{
    if (a1 == mode_104)
        return active_114;
    Close_498AD0();
    mode_104 = a1;
    return Open_4988E0();
}
