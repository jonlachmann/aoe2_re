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

// 0x498F00 — play CD track a1 alone: clear the name, set the range; fade in
// through 0x499720 when fading is set up, else open/play through 0x4990E0.
MATCH_FUNC(0x498F00)
int S498DC0::M_498F00(int a1, int a2, int a3)
{
    field_129 = 0;
    field_230 = a1;
    field_234 = a1;
    field_238 = 0;
    field_23c = a3;
    field_240 = a2;
    if (field_128 != 0 && field_268 != 0 && (unsigned int)field_26c > 0) {
        M_499720();
        return 1;
    }
    return M_4990E0(a1, a1, 0, 0, a3);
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

// 0x499020 — play track range [from, to] of the CD: clear the name, store the
// range (clamped to the +0x248 track count), fade in through 0x499720 when
// fading is set up, else open/play through 0x4990E0. 0 without tracks.
MATCH_FUNC(0x499020)
int S498DC0::M_499020(int from, int to, int a3, int a4, int a5)
{
    field_240 = a3;
    field_129 = 0;
    field_230 = from;
    field_234 = to;
    field_238 = a4;
    field_23c = a5;
    if (field_248 == 0)
        return 0;
    if (from > field_248)
        field_230 = field_248;
    if (to < field_230)
        field_234 = field_230;
    else if (to > field_248)
        field_234 = field_248;
    if (field_128 != 0 && field_268 != 0 && (unsigned int)field_26c > 0) {
        M_499720();
        return 1;
    }
    return M_4990E0(field_230, field_234, 0, a4, a5);
}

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
MATCH_FUNC(0x4990E0)
int S498DC0::M_4990E0(int a1, int a2, char* name, int a4, int a5)
{
    MciSeek_4990E0 seek;
    MciOpen_4990E0 open;
    char path[0x108];
    if (field_114 == 0)
        return 0;
    if (field_128 != 0)
        M_499690();
    if (name == 0 || *name == 0) {
        if (field_248 == 0)
            return 0;
        if (a1 > field_248)
            return 0;
        if (a1 == 0)
            return 0;
        if (a4 != 0)
            field_244 = a4;
        else
            field_244 = a1;
    }
    C_cluster_520CE0* obj = g_6645c4->field_90;
    switch ((unsigned char)field_104) {
    case 1:
    {
        field_11c[0] = field_110;
        int flags = 1;
        if ((unsigned int)a5 > 0) {
            seek.callback = 0;
            seek.to = a5;
            mciSendCommandA(field_118, 0x807, 10, (int)&seek);
        } else {
            flags = 5;
            field_11c[1] = (unsigned char)field_244;
        }
        if (a1 < field_248 && a2 < field_248) {
            flags |= 8;
            field_11c[2] = (unsigned char)(a2 + 1);
        }
        int r = mciSendCommandA(field_118, 0x806, flags, (int)field_11c);
        if (r == 0) {
            field_128 = 1;
            field_24c++;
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
        field_118 = open.device;
        if ((unsigned int)a5 > 0) {
            seek.callback = 0;
            seek.to = a5;
            mciSendCommandA(field_118, 0x807, 8, (int)&seek);
        }
        field_11c[0] = field_110;
        if (mciSendCommandA(field_118, 0x806, 1, (int)field_11c) == 0) {
            field_128 = 1;
            field_24c++;
        }
        break;
    }
    case 3:
    {
        if (obj == 0)
            break;
        sub_5FCE14(path, "stream\\music%d.wav", field_244);
        obj->M_521470(field_258);
        int key = obj->M_521090((int)path, 1, 0, 6);
        field_258 = key;
        if (key != -1) {
            obj->M_5215F0(key);
            field_128 = 1;
        } else {
            field_128 = 0;
        }
        break;
    }
    case 4:
    {
        if (obj == 0)
            break;
        sub_5FCE14(path, "stream\\music%d.mp3", field_244);
        obj->M_521470(field_258);
        int key = obj->M_521090((int)path, 1, 0, 6);
        field_258 = key;
        if (key != -1) {
            obj->M_5215F0(key);
            field_128 = 1;
        } else {
            field_128 = 0;
        }
        break;
    }
    }
    if (field_128 != 0) {
        field_25c = 0;
        field_260 = 0;
        field_264 = 0;
        return 1;
    }
    return 0;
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

// 0x499660 — forget the current track and the fade, then stop (0x499690).
MATCH_FUNC(0x499660)
void S498DC0::M_499660()
{
    field_240 = 0;
    field_230 = 0;
    field_234 = 0;
    field_129 = 0;
    field_270 = 0;
    M_499690();
}

// 0x499690 — stop (MCI_STOP) and, for CD audio, close (MCI_CLOSE) the playing
// track; clears the playing/pause state.
MATCH_FUNC(0x499690)
int S498DC0::M_499690()
{
    if (field_128 != 0) {
        switch ((unsigned char)field_104) {
        case 2:
            mciSendCommandA(field_118, 0x808, 2, 0);
            field_128 = 0;
            mciSendCommandA(field_118, 0x804, 2, 0);
            field_118 = 0;
            break;
        case 1:
            mciSendCommandA(field_118, 0x808, 2, 0);
            field_128 = 0;
            break;
        }
        field_128 = 0;
        field_25c = 0;
        field_260 = 0;
    }
    return 1;
}

// 0x499720 — start a fade: remember the current level and the start time.
MATCH_FUNC(0x499720)
void S498DC0::M_499720()
{
    if (field_270 == 0) {
        field_274 = field_254;
        field_278 = timeGetTime();
        field_270 = 1;
    }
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

// 0x499850 — end the fade: restore the published level, then replay the
// remembered track range / name through 0x4990E0.
MATCH_FUNC(0x499850)
void S498DC0::M_499850()
{
    field_270 = 0;
    M_498E00(field_254, 0);
    if ((field_230 > 0 && field_234 > 0) || field_129 != 0)
        M_4990E0(field_230, field_234, &field_129, field_238, field_23c);
}

// 0x4999B0 — track finished: CD audio (2/3) advances to the next track of
// the range or, when looping (+0x240), replays the name / range; MIDI (1)
// replays the range when looping. Nothing while fading.
// Case 2 and case 3 are separate identical bodies (VC6 merges them): one shared
// label gives a cmp/jbe tree instead of the original dec chain.
MATCH_FUNC(0x4999B0)
void S498DC0::M_4999B0()
{
    switch ((unsigned char)field_104) {
    case 2:
        if (field_270 != 0)
            return;
        if (field_129 == 0 && field_244 < field_234) {
            M_4990E0(field_244 + 1, field_244 + 1, 0, 0, 0);
            return;
        }
        if (field_240 == 0)
            return;
        if (field_129 != 0) {
            M_4990E0(0, 0, &field_129, 0, 0);
            return;
        }
        M_4990E0(field_230, field_234, 0, 0, 0);
        return;
    case 3:
        if (field_270 != 0)
            return;
        if (field_129 == 0 && field_244 < field_234) {
            M_4990E0(field_244 + 1, field_244 + 1, 0, 0, 0);
            return;
        }
        if (field_240 == 0)
            return;
        if (field_129 != 0) {
            M_4990E0(0, 0, &field_129, 0, 0);
            return;
        }
        M_4990E0(field_230, field_234, 0, 0, 0);
        return;
    case 1:
        if (field_270 != 0)
            return;
        if (field_240 == 0)
            return;
        M_4990E0(field_230, field_234, 0, 0, 0);
        return;
    }
}
