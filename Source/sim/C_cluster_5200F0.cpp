#include "C_cluster_5200F0.hpp"
#include "C_cluster_520170.hpp"
#include <string.h>

extern C_cluster_5200F0* g_7407E0;    // global current object at 0x7407E0
extern "C" int cv_ui_5200f0;
extern "C" void* cv_config_ptr;
extern "C" int cv_ui_520410;

MATCH_FUNC(0x5200F0)
C_cluster_5200F0* C_cluster_5200F0::M_5200F0(int a1, int a2)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_5200f0;
#endif
    g_7407E0 = this;
    this->Reset_520130();
    this->Hook_520170(a1, a2);
    return this;
}

// 0x520120 — call the helper then clear the global flag.
extern void __cdecl sub_520370();
MATCH_FUNC(0x520120)
void __cdecl sub_520120()
{
    sub_520370();
    g_7407E0 = 0;
}

// 0x520130 — reset the scattered counters and flags; +24 is set to one.
MATCH_FUNC(0x520130)
int C_cluster_5200F0::Reset_520130()
{
    int result = 0;
    this->field_18 = 1;
    this->flag_04 = 0;
    this->field_08 = 0;
    this->dsound_0c = 0;
    this->primary_buf_10 = 0;
    this->field_14 = 0;
    this->flag_05 = 0;
    this->field_79C = 0;
    this->field_1C = 0;
    this->field_124 = 0;
    this->hmixer_128 = 0;
    this->flag_20 = 0;
    return result;
}


// 0x520170 — DirectSound start-up for the 0x7B0 object. Copies the a2 name
// into +0x20 (0x5203C0), keeps the window handle in +0x08, creates the
// IDirectSound at +0x0C through the 0x5ECE56 DirectSoundCreate thunk, reads
// DSCAPS and sets the cooperative level (DSSCL_PRIORITY when the device reports
// stereo or 16-bit primaries, falling back to DSSCL_NORMAL), creates the
// primary buffer at +0x10, sets a 22050 Hz PCM format matching the caps and
// starts it looping. Success sets the +0x04 ready flag, runs 0x520510 and
// returns it; any failure releases +0x0C and returns 0 (+0x14 keeps the HRESULT).
// Under MATCHED_NATIVE there is no DirectSound: keep the minimal native path
// the 0x41E070 gate needs (fallback name at +0x20, hwnd, ready flag).
// WIP: 2-byte diff only — the stereo reload for nChannels after the
// `bits16 || stereo` test uses eax in the original, edx in ours
// (mov/test edx vs eax at +0x129/+0x12F). Tried: ?: / != / !! / ==0 forms of
// the channel count, bits before channels (worse), unsigned / short temps,
// reusing stereo/bits16 as the temps (worse), an inline WAVEFORMATEX filler
// (worse), wfx declared in the block, stereo declared at its init, register
// bits16, negated / != 0 conditions, store-order permutations (wBitsPerSample
// last is the best; earlier is worse). Round 4 also tried (no change): every
// declaration order of stereo/wfx/desc/caps/ch/bits/bits16, ch*bits order,
// 1+(x!=0) / (x==0)?1:2 / unsigned forms, nested `!a && !b` else-form,
// assignment-in-condition for CreateSoundBuffer; reading wfx.nChannels back or
// repeating the ch/bits expressions instead of temps is worse. Batch 12:
// stereo?2:1, bits-first, (b16!=0)*8+8, (b16!=0)?16:8: no change or worse.
extern "C" long __stdcall sub_5ECE56(void* guid, TDSound** out, void* outer);
struct TDSCaps { unsigned long dwSize; unsigned long dwFlags; char rest[0x60 - 8]; };
struct TDSBufDesc {
    unsigned long dwSize, dwFlags, dwBufferBytes, dwReserved;
    void* lpwfxFormat;
};
struct TWaveFmt {
    unsigned short wFormatTag, nChannels;
    unsigned long nSamplesPerSec, nAvgBytesPerSec;
    unsigned short nBlockAlign, wBitsPerSample, cbSize;
};
#pragma intrinsic(memset)
// Bucket RA-SCR (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// W7-6: SymPad scan 0..63: no change. ralog: stereo is spilled (not coloured),
// so the reload register comes from spill code, not a round-robin pick.
WIP_FUNC(0x520170)
int C_cluster_5200F0::Hook_520170(int a1, int a2)
{
#ifdef MATCHED_NATIVE
    if (cv_config_ptr != 0)
        strcpy((char*)this + 0x20, (char*)cv_config_ptr + 0xf4e);
    else
        ((char*)this)[0x20] = 0;
    this->field_08 = a1;
    this->field_14 = 0;
    this->flag_04 = 1;
    return this->flag_04;
#else
    int stereo;
    TWaveFmt wfx;
    TDSBufDesc desc;
    TDSCaps caps;
    ((C_cluster_520170*)this)->SetName_5203C0((char*)(size_t)a2);
    field_08 = a1;
    flag_04 = 0;
    field_14 = sub_5ECE56(0, &dsound_0c, 0);
    if (field_14 != 0)
        return 0;
    caps.dwSize = 0x60;
    dsound_0c->lpVtbl->GetCaps(dsound_0c, &caps);
    int bits16 = 0;
    stereo = 0;
    if ((caps.dwFlags & 0xa) == 0)
        field_14 = dsound_0c->lpVtbl->SetCooperativeLevel(dsound_0c, field_08, 1);
    else
    {
        field_14 = dsound_0c->lpVtbl->SetCooperativeLevel(dsound_0c, field_08, 2);
        if (field_14 != 0)
            field_14 = dsound_0c->lpVtbl->SetCooperativeLevel(dsound_0c, field_08, 1);
        else
        {
            if (caps.dwFlags & 8)
                bits16 = 1;
            if (caps.dwFlags & 2)
                stereo = 1;
        }
    }
    if (field_14 != 0)
    {
        dsound_0c->lpVtbl->Release(dsound_0c);
        dsound_0c = 0;
        return 0;
    }
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = 0x14;
    desc.dwFlags = 1;
    field_14 = dsound_0c->lpVtbl->CreateSoundBuffer(dsound_0c, &desc, &primary_buf_10, 0);
    if (field_14 != 0)
    {
        dsound_0c->lpVtbl->Release(dsound_0c);
        dsound_0c = 0;
        return 0;
    }
    if (bits16 || stereo)
    {
        int ch = (stereo != 0) + 1;
        int bits = bits16 ? 16 : 8;
        wfx.wFormatTag = 1;
        wfx.nChannels = ch;
        wfx.nSamplesPerSec = 22050;
        wfx.cbSize = 0;
        wfx.nBlockAlign = bits * ch / 8;
        wfx.nAvgBytesPerSec = wfx.nBlockAlign * 22050;
        wfx.wBitsPerSample = bits;
        field_14 = primary_buf_10->lpVtbl->SetFormat(primary_buf_10, &wfx);
    }
    field_14 = primary_buf_10->lpVtbl->Play(primary_buf_10, 0, 0, 1);
    if (field_14 != 0)
    {
        dsound_0c->lpVtbl->Release(dsound_0c);
        dsound_0c = 0;
        return 0;
    }
    flag_04 = 1;
    M_520510();
    return flag_04;
#endif
}

// 0x520370 — close the mixer, then stop/release the primary buffer and the
// IDirectSound when the ready flag is set.
MATCH_FUNC(0x520370)
void C_cluster_5200F0::Shutdown_520370()
{
    MixerClose_5206D0();
    if (flag_04)
    {
        if (primary_buf_10)
        {
            primary_buf_10->lpVtbl->Stop(primary_buf_10);
            primary_buf_10->lpVtbl->Release(primary_buf_10);
            primary_buf_10 = 0;
        }
        if (dsound_0c)
        {
            dsound_0c->lpVtbl->Release(dsound_0c);
            dsound_0c = 0;
        }
        flag_04 = 0;
    }
}

// 0x5203C0 — guarded string copy into +0x20 (C_cluster_520170 view).
MATCH_FUNC(0x5203C0)
void C_cluster_520170::SetName_5203C0(char* src)
{
    if (src)
        strcpy(&field_20, src);
    else
        field_20 = 0;
}

// 0x520400 — the +0x04 "sound available" flag (the app tests it after the
// 0x5200F0 ctor, caller 0x41E0E4).
MATCH_FUNC(0x520400)
int C_cluster_5200F0::Get_520400()
{
    return *(unsigned char*)((char*)this + 0x4);
}

// 0x520410 — optional +0x1C replace, then when the +0x124 gate is set compute
// the scaled +0x298 value from the +0x250/+0x254 span and a1, and publish the
// +0x128 slot with the +0x280 buffer through the 0x61C3D4 callback.
// S520410: sim/C_cluster_5200F0.hpp
extern int (__stdcall *g_61C3D4)(int a1, int* a2, int a3);
MATCH_FUNC(0x520410)
void S520410::M_520410(int a1, int a2)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_520410;
#endif
    if (a2 != 0)
        field_1c = a1;
    if (field_124 == 0)
        return;
    unsigned int scaled = (unsigned int)(field_254 - field_250) * (unsigned int)(a1 + 0x2710) / 0x2710u;
    field_298 = scaled;
    field_14 = g_61C3D4(field_128, (int*)((char*)this + 0x280), 0);
}

// 0x520470 — queue a sound (and its byte arg) unless the queue is full or
// sound is unavailable.
MATCH_FUNC(0x520470)
int C_cluster_5200F0::QueueSound_520470(C_cluster_520720* s, int a)
{
    if (field_79C != 0xff && !flag_05) {
        queue_29C[field_79C] = s;
        queueArg_69C[field_79C] = (unsigned char)a;
        field_79C++;
        return 1;
    }
    return 0;
}

MATCH_FUNC(0x520500)
void C_cluster_5200F0::Set_520500()
{
    *(int*)((char*)this + 0x79c) = 0x0;
}

// 0x520510 — find a mixer whose wave-out source line has a volume control:
// open each mixer device in turn, query the SRC_WAVEOUT line, its VOLUME
// control and the current value. On success keep the HMIXER in +0x128, set
// the +0x124 gate and store the value as a -10000..0 attenuation in +0x18 and
// +0x1C, returning 1; otherwise close the device and try the next one.
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned int __stdcall mixerGetNumDevs();
extern "C" __declspec(dllimport) unsigned int __stdcall mixerOpen(int* ph, unsigned int id, unsigned long cb, unsigned long inst, unsigned long fl);
extern "C" __declspec(dllimport) unsigned int __stdcall mixerGetLineInfoA(int h, TMixLine* ml, unsigned long fl);
extern "C" __declspec(dllimport) unsigned int __stdcall mixerGetLineControlsA(int h, TMixLineCtrls* mlc, unsigned long fl);
extern "C" __declspec(dllimport) unsigned int __stdcall mixerGetControlDetailsA(int h, TMixCtrlDetails* d, unsigned long fl);
extern "C" __declspec(dllimport) unsigned int __stdcall mixerClose(int h);
#endif
MATCH_FUNC(0x520510)
int C_cluster_5200F0::M_520510()
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    unsigned int n = mixerGetNumDevs();
    if (n <= 0)
        return 0;
    for (unsigned int i = 0; i < n; i++)
    {
        if (mixerOpen(&hmixer_128, i, 0, 0, 0) != 0)
            continue;
        memset(&line_12C, 0, sizeof(line_12C));
        line_12C.cbStruct = sizeof(line_12C);
        line_12C.dwComponentType = 0x1008;      // MIXERLINE_COMPONENTTYPE_SRC_WAVEOUT
        if (mixerGetLineInfoA(hmixer_128, &line_12C, 3) == 0)
        {
            memset(&lctl_1D4, 0, sizeof(lctl_1D4));
            memset(&ctrl_1EC, 0, sizeof(ctrl_1EC));
            lctl_1D4.cbStruct = sizeof(lctl_1D4);
            lctl_1D4.dwLineID = line_12C.dwLineID;
            lctl_1D4.dwControlType = 0x50030001; // MIXERCONTROL_CONTROLTYPE_VOLUME
            lctl_1D4.cControls = 1;
            lctl_1D4.cbmxctrl = sizeof(ctrl_1EC);
            lctl_1D4.pamxctrl = &ctrl_1EC;
            if (mixerGetLineControlsA(hmixer_128, &lctl_1D4, 2) == 0)
            {
                memset(&det_280, 0, sizeof(det_280));
                unsigned long* pv = &value_298;
                *pv = 0;
                det_280.cbStruct = sizeof(det_280);
                det_280.dwControlID = ctrl_1EC.dwControlID;
                det_280.cChannels = 1;
                det_280.cbDetails = 4;
                det_280.paDetails = pv;
                if (mixerGetControlDetailsA(hmixer_128, &det_280, 0) == 0)
                {
                    field_124 = 1;
                    field_1C = field_18 = value_298 * 10000 / (ctrl_1EC.lMaximum - ctrl_1EC.lMinimum) - 10000;
                    return 1;
                }
            }
        }
        mixerClose(hmixer_128);
        hmixer_128 = 0;
    }
    return 0;
#endif
}

// 0x5206D0 — restore the saved +0x18 volume (0x520410), close the HMIXER and
// clear the +0x124 gate.
MATCH_FUNC(0x5206D0)
void C_cluster_5200F0::MixerClose_5206D0()
{
#ifndef MATCHED_NATIVE
    if (field_124)
    {
        if (field_18 != 1)
        {
            ((S520410*)this)->M_520410(field_18, 0);
            field_18 = 1;
        }
        if (hmixer_128)
        {
            mixerClose(hmixer_128);
            hmixer_128 = 0;
        }
        field_124 = 0;
    }
#endif
}
