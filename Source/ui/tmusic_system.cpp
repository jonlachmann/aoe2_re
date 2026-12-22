// tmusic_system.cpp: TU113 of the original link order (0x498E00-0x499CA0), low confidence; name: inferred: 14 of 18 functions are TMusic_System.
// Classes: nv:0x498F00 nv:0x498E00
// Assembled by Scripts/tu_move.py from Source/ui/C_cluster_498E00.cpp, Source/ui/C_cluster_498F00.cpp, Source/ui/free_ui.cpp; functions in address order (docs/source_layout.md).
// Left in their files (boundary not settled by the evidence): 0x499BA0, 0x499BC0, 0x499C40.

// ---- from Source/ui/C_cluster_498E00.cpp
// C_cluster_498E00 — bodies moved out of free_ui.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "matched_mem.h"
#include "ui/S498DC0.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "sim/C_cluster_520CE0.hpp"
#include <string.h>
extern "C" __declspec(dllimport) int __stdcall mciSendCommandA(int a1, unsigned int a2, unsigned int a3, int a4);
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

// 0x498E00 — state-byte dispatcher on the 0x4988E0/0x498AD0 object. Clamp a1
// to [-10000, 0]; publish it at +0x254 when a2 is nonzero; return when +0x114
// is clear. Then load g_game_6645c4's +0x90 TSound_Driver and switch on the
// +0x104 state byte:
//   1/2 -> gate +0x27C, scale (span)*[a1+10000]/10000 from +0x3AC/+0x3A8 into
//         +0x3F0, then run g_61C3D4(+0x280, buffer +0x3D8, 0);
//   3   -> gate the +0x90 object and run SetVolume_521780(+0x258, a1), resetting +0x258;
//   4   -> same call, written so VC6 reloads +0x258 late into eax.
extern int (__stdcall *g_61C3D4)(int a1, int* a2, int a3);

// 0x4990E0 — open/play: stop the current track, then by the +0x104 mode play
// CD tracks [a1, a2] (1: seek to a5, MCI_PLAY from/to as TMSF), open and play
// a MIDI file named `name` or music<a1>.mid (2), or stream music<N>.wav/.mp3
// through the +0x90 sound object (3/4). a4 overrides the current track.
extern "C" __declspec(dllimport) unsigned int __stdcall mciGetErrorStringA(int err, char* buf, unsigned int len);
extern "C" int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);   // sprintf
extern char* __cdecl sub_5FEE50(char* a1, int a2);                    // strchr
extern int __cdecl sub_5FDCD4(char* path, int flags);                 // _open
extern int __cdecl sub_5FDA2B(int fd);                                // _close
struct MciSeek_4990E0 { int callback; unsigned int to; };
struct MciOpen_4990E0 { int callback; int device; int type; char* element; char* alias; };

// ---- from Source/ui/C_cluster_498F00.cpp
// C_cluster_498F00 — the 0x498F00 UI cluster. The 0x4998B0 entry dispatches on
// its first argument (0x1C, 0x113, 0x3B9) and drives the +0x240/+0x24C/
// +0x260/+0x264/+0x270 state block.
#include "Function.hpp"
#include "ui/S498DC0.hpp"
#include <string.h>

#include "ui/C_cluster_498F00.hpp"

// 0x499A60 — report the player state: mode byte, then (when a track is
// set up) its range fields, name, and the MCI_STATUS position.
struct S499A60Status {
    int callback;
    int ret;
    int item;
    int track;
};


MATCH_FUNC(0x498E00)
void TMusic_System::SetVolume_498E00(int a1, int a2)
{
    if (a1 < -10000)
        a1 = -10000;
    else if (a1 > 0)
        a1 = 0;
    if (a2 != 0)
        volume_254 = a1;
    if (active_114 == 0)
        return;
    TSound_Driver* obj = g_game_6645c4->soundManager_90;
    switch ((unsigned char)mode_104)
    {
    case 1:
    case 2:
    {
        if (mixer_open_27c == 0)
            return;
        unsigned int scaled = (unsigned int)(vol_max_3ac - vol_min_3a8) *
                              (unsigned int)(a1 + 0x2710) / 0x2710u;
        level_3f0 = scaled;
        g_61C3D4(hmixer_280, (&this->details_cb_3d8), 0);
        return;
    }
    case 3:
    {
        if (obj == 0)
            return;
        int key = lookup_key_258;
        obj->SetVolume_521780(key, a1);
        lookup_key_258 = -1;
        return;
    }
    case 4:
    {
        if (obj == 0)
            return;
        obj->SetVolume_521780(lookup_key_258, a1);
        lookup_key_258 = -1;
        return;
    }
    }
    return;
}

// 0x498F00 — play CD track a1 alone: clear the name, set the range; fade in
// through 0x499720 when fading is set up, else open/play through 0x4990E0.
MATCH_FUNC(0x498F00)
int TMusic_System::PlayTrack_498F00(int a1, int a2, int a3)
{
    name_129 = 0;
    first_230 = a1;
    last_234 = a1;
    current_238 = 0;
    position_23c = a3;
    loop_240 = a2;
    if (playing_128 != 0 && fade_enabled_268 != 0 && (unsigned int)fade_len_26c > 0) {
        StartFade_499720();
        return 1;
    }
    return Play_4990E0(a1, a1, 0, 0, a3);
}

// 0x498F80 — play the named track: copy the name to +0x129, set the range
// fields; fade in through 0x499720 when fading is set up, else open/play it
// through 0x4990E0. Not in mode 1.
MATCH_FUNC(0x498F80)
int TMusic_System::PlayNamed_498F80(char* name, int a2, int a3)
{
    if (mode_104 == 1)
        return 0;
    strcpy(&name_129, name);
    first_230 = 0;
    last_234 = 0;
    current_238 = 0;
    position_23c = a3;
    loop_240 = a2;
    if (playing_128 != 0 && fade_enabled_268 != 0 && (unsigned int)fade_len_26c > 0) {
        StartFade_499720();
        return 1;
    }
    return Play_4990E0(0, 0, &name_129, 0, a3);
}

// 0x499020 — play track range [from, to] of the CD: clear the name, store the
// range (clamped to the +0x248 track count), fade in through 0x499720 when
// fading is set up, else open/play through 0x4990E0. 0 without tracks.
MATCH_FUNC(0x499020)
int TMusic_System::PlayRange_499020(int from, int to, int a3, int a4, int a5)
{
    loop_240 = a3;
    name_129 = 0;
    first_230 = from;
    last_234 = to;
    current_238 = a4;
    position_23c = a5;
    if (track_count_248 == 0)
        return 0;
    if (from > track_count_248)
        first_230 = track_count_248;
    if (to < first_230)
        last_234 = first_230;
    else if (to > track_count_248)
        last_234 = track_count_248;
    if (playing_128 != 0 && fade_enabled_268 != 0 && (unsigned int)fade_len_26c > 0) {
        StartFade_499720();
        return 1;
    }
    return Play_4990E0(first_230, last_234, 0, a4, a5);
}

MATCH_FUNC(0x4990E0)
int TMusic_System::Play_4990E0(int a1, int a2, char* name, int a4, int a5)
{
    MciSeek_4990E0 seek;
    MciOpen_4990E0 open;
    char path[0x108];
    if (active_114 == 0)
        return 0;
    if (playing_128 != 0)
        Stop_499690();
    if (name == 0 || *name == 0) {
        if (track_count_248 == 0)
            return 0;
        if (a1 > track_count_248)
            return 0;
        if (a1 == 0)
            return 0;
        if (a4 != 0)
            field_244 = a4;
        else
            field_244 = a1;
    }
    TSound_Driver* obj = g_game_6645c4->soundManager_90;
    switch ((unsigned char)mode_104) {
    case 1:
    {
        play_parms_11c[0] = hwnd_110;
        int flags = 1;
        if ((unsigned int)a5 > 0) {
            seek.callback = 0;
            seek.to = a5;
            mciSendCommandA(device_118, 0x807, 10, (int)&seek);
        } else {
            flags = 5;
            play_parms_11c[1] = (unsigned char)field_244;
        }
        if (a1 < track_count_248 && a2 < track_count_248) {
            flags |= 8;
            play_parms_11c[2] = (unsigned char)(a2 + 1);
        }
        int r = mciSendCommandA(device_118, 0x806, flags, (int)play_parms_11c);
        if (r == 0) {
            playing_128 = 1;
            play_count_24c++;
            break;
        }
        char err[0x100];
        if (mciGetErrorStringA(r, err, 0x100) == 0)
            strcpy(err, "Unknow Error");
        break;
    }
    case 2:
    {
        if (name != 0 && *name != 0) {
            sub_5FCE14(path, "%s%s", (char*)this, name);
            if (sub_5FEE50(path, '.') == 0)
                strcat(path, ".mid");
        } else {
            sub_5FCE14(path, "%smusic%d.mid", (char*)this, field_244);
        }
        int fd = sub_5FDCD4(path, 0);
        if (fd == -1)
            break;
        sub_5FDA2B(fd);
        open.type = 0x20b;
        open.element = path;
        int r = mciSendCommandA(0, 0x803, 0x3200, (int)&open);
        if (r != 0) {
            char err[0x100];
            if (mciGetErrorStringA(r, err, 0x100) == 0)
                strcpy(err, "Unknow Error");
            break;
        }
        device_118 = open.device;
        if ((unsigned int)a5 > 0) {
            seek.callback = 0;
            seek.to = a5;
            mciSendCommandA(device_118, 0x807, 8, (int)&seek);
        }
        play_parms_11c[0] = hwnd_110;
        if (mciSendCommandA(device_118, 0x806, 1, (int)play_parms_11c) == 0) {
            playing_128 = 1;
            play_count_24c++;
        }
        break;
    }
    case 3:
    {
        if (obj == 0)
            break;
        sub_5FCE14(path, "stream\\music%d.wav", field_244);
        obj->Release_521470(lookup_key_258);
        int key = obj->LoadEx_521090((int)path, 1, 0, 6);
        lookup_key_258 = key;
        if (key != -1) {
            obj->Play_5215F0(key);
            playing_128 = 1;
        } else {
            playing_128 = 0;
        }
        break;
    }
    case 4:
    {
        if (obj == 0)
            break;
        sub_5FCE14(path, "stream\\music%d.mp3", field_244);
        obj->Release_521470(lookup_key_258);
        int key = obj->LoadEx_521090((int)path, 1, 0, 6);
        lookup_key_258 = key;
        if (key != -1) {
            obj->Play_5215F0(key);
            playing_128 = 1;
        } else {
            playing_128 = 0;
        }
        break;
    }
    }
    if (playing_128 != 0) {
        field_25c = 0;
        paused_260 = 0;
        deactivated_264 = 0;
        return 1;
    }
    return 0;
}

// 0x499510 — pause (MCI_PAUSE) the playing track; a pending fade only
// latches +0x25C/+0x260.
MATCH_FUNC(0x499510)
int TMusic_System::Pause_499510()
{
    if (active_114 == 0 || playing_128 == 0)
        return 0;
    if (field_25c != 0) {
        paused_260 = 0;
        return 1;
    }
    field_25c = 1;
    if (paused_260 != 0) {
        paused_260 = 0;
        return 1;
    }
    switch ((unsigned char)mode_104) {
    case 2:
        mciSendCommandA(device_118, 0x809, 2, 0);
        return 1;
    case 1:
        mciSendCommandA(device_118, 0x809, 2, 0);
        break;
    }
    return 1;
}

// 0x4995B0 — resume (MCI_PLAY from the +0x11C parms) a paused track, or
// restart the fade through 0x499850; counts successful plays at +0x24C.
MATCH_FUNC(0x4995B0)
int TMusic_System::Resume_4995B0()
{
    if (active_114 == 0 || playing_128 == 0 || field_25c == 0)
        return 0;
    field_25c = 0;
    paused_260 = 0;
    if (fading_270 != 0) {
        EndFade_499850();
        return 1;
    }
    switch ((unsigned char)mode_104) {
    case 2:
        if (mciSendCommandA(device_118, 0x806, 0, (int)play_parms_11c) == 0)
            play_count_24c++;
        break;
    case 1:
        if (mciSendCommandA(device_118, 0x806, 0, (int)play_parms_11c) == 0)
            play_count_24c++;
        break;
    }
    return 1;
}

// 0x499660 — forget the current track and the fade, then stop (0x499690).
MATCH_FUNC(0x499660)
void TMusic_System::Forget_499660()
{
    loop_240 = 0;
    first_230 = 0;
    last_234 = 0;
    name_129 = 0;
    fading_270 = 0;
    Stop_499690();
}

// 0x499690 — stop (MCI_STOP) and, for CD audio, close (MCI_CLOSE) the playing
// track; clears the playing/pause state.
MATCH_FUNC(0x499690)
int TMusic_System::Stop_499690()
{
    if (playing_128 != 0) {
        switch ((unsigned char)mode_104) {
        case 2:
            mciSendCommandA(device_118, 0x808, 2, 0);
            playing_128 = 0;
            mciSendCommandA(device_118, 0x804, 2, 0);
            device_118 = 0;
            break;
        case 1:
            mciSendCommandA(device_118, 0x808, 2, 0);
            playing_128 = 0;
            break;
        }
        playing_128 = 0;
        field_25c = 0;
        paused_260 = 0;
    }
    return 1;
}

// 0x499720 — start a fade: remember the current level and the start time.
MATCH_FUNC(0x499720)
void TMusic_System::StartFade_499720()
{
    if (fading_270 == 0) {
        fade_level_274 = volume_254;
        fade_start_278 = timeGetTime();
        fading_270 = 1;
    }
}

// 0x499760 — fade tick: step the +0x274 level by the elapsed time over the
// +0x26C fade length; past the floor, stop/restart the track (0x499690,
// 0x499850), else apply the level through 0x498E00.
MATCH_FUNC(0x499760)
void TMusic_System::FadeTick_499760()
{
    if (field_25c != 0)
        return;
    float elapsed = (float)(timeGetTime() - fade_start_278);
    if (fade_level_274 <= -10000 && playing_128 != 0)
        Stop_499690();
    float len = (float)(unsigned int)fade_len_26c;
    int level = fade_level_274 += (int)(elapsed / len * -10000.0f);
    if (level <= -10000 - (int)(250.0f / len * 10000.0f)) {
        if (playing_128 != 0)
            Stop_499690();
        if (fading_270 != 0)
            EndFade_499850();
        return;
    }
    SetVolume_498E00(level, 0);
    fade_start_278 = timeGetTime();
}

// 0x499850 — end the fade: restore the published level, then replay the
// remembered track range / name through 0x4990E0.
MATCH_FUNC(0x499850)
void TMusic_System::EndFade_499850()
{
    fading_270 = 0;
    SetVolume_498E00(volume_254, 0);
    if ((first_230 > 0 && last_234 > 0) || name_129 != 0)
        Play_4990E0(first_230, last_234, &name_129, current_238, position_23c);
}

// 0x4998B0 — four-argument entry dispatcher. For 0x1C: when a3 is nonzero and
// +0x264/+0x260 are set, run 0x4995B0 and clear both; when a3 is zero and
// +0x264 is clear, run 0x499510 and set both. For 0x113: run 0x499760 when
// +0x270 is set. For 0x3B9: only when the +0x104 state byte is 1 or 2, decrement
// the +0x24C counter, and when it reaches 0 with +0x25C clear, clear +0x128 for
// state 1 and run 0x4999B0. Everything else returns 0.
MATCH_FUNC(0x4998B0)
int C_cluster_498F00::HandleMessage_4998B0(int a1, int a2, int a3, int a4)
{
    switch (a2)
    {
    case 0x1c:
    {
        if (a3 != 0)
        {
            if (field_264 == 0)
                break;
            if (field_260 == 0)
                break;
            Resume_4995B0();
            field_260 = 0;
            field_264 = 0;
            return 0;
        }
        if (field_264 != 0)
            break;
        Pause_499510();
        field_260 = 1;
        field_264 = 1;
        break;
    }
    case 0x113:
    {
        if (field_270 == 0)
            break;
        FadeTick_499760();
        return 0;
    }
    case 0x3b9:
    {
        unsigned char state = field_104;
        if (state != 1 && state != 2)
            break;
        if (playCount_24c > 0)
            playCount_24c--;
        if (playCount_24c != 0)
            break;
        if (field_25c != 0)
            break;
        if (state == 1)
            field_128 = 0;
        TrackDone_4999B0();
        return 0;
    }
    }
    return 0;
}

// 0x4999B0 — track finished: CD audio (2/3) advances to the next track of
// the range or, when looping (+0x240), replays the name / range; MIDI (1)
// replays the range when looping. Nothing while fading.
// Case 2 and case 3 are separate identical bodies (VC6 merges them): one shared
// label gives a cmp/jbe tree instead of the original dec chain.
MATCH_FUNC(0x4999B0)
void TMusic_System::TrackDone_4999B0()
{
    switch ((unsigned char)mode_104) {
    case 2:
        if (fading_270 != 0)
            return;
        if (name_129 == 0 && field_244 < last_234) {
            Play_4990E0(field_244 + 1, field_244 + 1, 0, 0, 0);
            return;
        }
        if (loop_240 == 0)
            return;
        if (name_129 != 0) {
            Play_4990E0(0, 0, &name_129, 0, 0);
            return;
        }
        Play_4990E0(first_230, last_234, 0, 0, 0);
        return;
    case 3:
        if (fading_270 != 0)
            return;
        if (name_129 == 0 && field_244 < last_234) {
            Play_4990E0(field_244 + 1, field_244 + 1, 0, 0, 0);
            return;
        }
        if (loop_240 == 0)
            return;
        if (name_129 != 0) {
            Play_4990E0(0, 0, &name_129, 0, 0);
            return;
        }
        Play_4990E0(first_230, last_234, 0, 0, 0);
        return;
    case 1:
        if (fading_270 != 0)
            return;
        if (loop_240 == 0)
            return;
        Play_4990E0(first_230, last_234, 0, 0, 0);
        return;
    }
}

MATCH_FUNC(0x499A60)
int TMusic_System::GetState_499A60(char* mode, int* a2, int* a3, int* a4, char* name, int* a6, int* a7)
{
    S499A60Status st;
    *mode = mode_104;
    *a2 = 0;
    *a3 = 0;
    *a4 = 0;
    *name = 0;
    *a6 = 0;
    *a7 = 0;
    if (active_114 == 0)
        return 0;
    if (playing_128 != 0) {
        *a2 = first_230;
        *a3 = last_234;
        *a4 = field_244;
        strcpy(name, &name_129);
        *a6 = loop_240;
        *a7 = 0;
        switch ((unsigned char)mode_104) {
        case 2:
            st.item = 2;
            if (mciSendCommandA(device_118, 0x814, 0x102, (int)&st) == 0)
                *a7 = st.ret;
            break;
        case 1:
            st.item = 2;
            if (mciSendCommandA(device_118, 0x814, 0x102, (int)&st) == 0)
                *a7 = st.ret;
            break;
        }
    }
    return 1;
}
