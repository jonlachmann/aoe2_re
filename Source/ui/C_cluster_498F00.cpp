// C_cluster_498F00 — the 0x498F00 UI cluster. The 0x4998B0 entry dispatches on
// its first argument (0x1C, 0x113, 0x3B9) and drives the +0x240/+0x24C/
// +0x260/+0x264/+0x270 state block.
#include "Function.hpp"
#include "ui/S498DC0.hpp"
#include <string.h>
extern "C" __declspec(dllimport) int __stdcall mciSendCommandA(int a1, unsigned int a2, unsigned int a3, int a4);

#include "ui/C_cluster_498F00.hpp"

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


// 0x499A60 — report the player state: mode byte, then (when a track is
// set up) its range fields, name, and the MCI_STATUS position.
struct S499A60Status {
    int callback;
    int ret;
    int item;
    int track;
};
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
