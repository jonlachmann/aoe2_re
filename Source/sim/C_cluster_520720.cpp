#include "C_cluster_520720.hpp"
#include "C_cluster_5200F0.hpp"

MATCH_FUNC(0x520720)
C_cluster_520720* C_cluster_520720::M_520720(int a1, int a2, int a3)
{
    (void)a1; (void)a2;
    this->Init_520750();
    field_8 = a3;
    return this;
}


// Tail-jump forwarders (address order), unclassed sim-region starts.
void sub_520770();

MATCH_FUNC(0x520740)
void sub_520740()
{
    sub_520770();
}

MATCH_FUNC(0x520750)
void C_cluster_520720::Init_520750()
{
    field_0 = 0;
    field_4 = 0;
    field_5 = 0;
    field_1C = 0;
    field_C = 0;
    field_10 = 0;
    field_14 = 0;
    field_18 = 0;
}

// 0x520770 — destroy: forward to the shared sound, else stop and release
// this one; then reset the fields.
MATCH_FUNC(0x520770)
void C_cluster_520720::Destroy_520770()
{
    if (field_0) {
        field_0->Destroy_520770();
        Init_520750();
        return;
    }
    if (field_4) {
        Stop_520BA0();
        Release_520A40();
        Init_520750();
    }
}

// 0x5207B0 — load the sound's 'wav ' resource (a2, else the +0x08 default id)
// into a new static IDirectSoundBuffer at +0x1C: copy the 0x2C-byte RIFF
// header, build a WAVEFORMATEX from it, create the buffer on the 0x7407E0
// device's IDirectSound (DSBCAPS 0xC8), lock it and copy the sample data in.
// A non-null +0x00 forwards to that shared sound; any failure sets the +0x05
// "unavailable" flag. a1 receives the resource "owned" flag (1 = free it).
// WIP: control flow and stack layout match; register allocation differs —
// the original keeps this in esi / the resource pointer in ebx (spilled to
// the a2 slot later), ours puts this in ebx and never registers the pointer,
// so the create/lock failure tails are not cross-jumped (688 vs 644 bytes).
// Batch 12: block layout says the original is `if (Lock(...) == 0) {copy;
// return 1;} field_5 = 1; Release; <jump into create-fail after its
// field_5 = 1>`. Writing that (success-inline + `goto fail` / duplicated
// tail) gets the layout to 640-656 bytes, but VC6 then puts the label code
// at the end or cross-jumps into the wfx-fail block; the this=ebx vs esi
// choice is unchanged by wav type/decl-order variants.
// Tried: data as a2 / separate local / copy, owned local, &field_1C pointer
// or reference, goto-shared failure tail, memcpy vs struct header copy.
// Round 4 (no change unless noted): a copy-propagated `self` local, early-
// return layout (worse), char*/void* wav, src before/after the header copy,
// wav routed through a2, register keyword, no src temp. Reading the WAVEFORMAT
// fields or dwBufferBytes from wav-> instead of hdr does put this in esi and
// wav in ebx (prologue then matches) but drops/changes the hdr copy, so the
// original's extra wav use is still unidentified.
// W9: not attempted (diagnosis unchanged, no new lever).
struct TWavFmt520 { unsigned short wFormatTag, nChannels; unsigned long nSamplesPerSec, nAvgBytesPerSec; unsigned short nBlockAlign, wBitsPerSample, cbSize; };
struct TWavHdr520 {
    unsigned long riff, riffSize, wave, fmt, fmtSize;
    unsigned short wFormatTag, nChannels;
    unsigned long nSamplesPerSec, nAvgBytesPerSec;
    unsigned short nBlockAlign, wBitsPerSample;
    unsigned long data, dataSize;
};
struct TDSBufDesc520 { unsigned long dwSize, dwFlags, dwBufferBytes, dwReserved; TWavFmt520* lpwfxFormat; };
extern TSoundMixer* g_sound_mixer_7407e0;
extern int __cdecl sub_4BE490(int type, int id, int* owned, int* size);
extern void* __cdecl sub_5F8F80(int size);                // malloc
extern void __cdecl sub_5F90B0(void* p);                  // free
#pragma intrinsic(memcpy)
// Bucket RA-CS (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// WIP: 4 instructions differ (was 37; permute: reordered wfx/src declarations and hdr field reads, comm swap 1 == a1; cleaned temps/parens). Left: remaining register/scheduling differences.
// logic-check 2026-12-16: calls 13/15 = codegen: the original's fail path (vcall +8) jumps back into the shared cleanup (+0 store, two 0x5F90B0 frees); ours keeps its own copy of the two free calls
// blk-near 2026-12-18: 11 tries + guided_search on baseline and improved base, best blk 4 (was 31; success-inline Lock == 0 return 1 with duplicated cleanup tail); kept improvement, no drop.
// Tried early src variants (81/143/81/81), src before hdr (143), src after failure check (37), split src pointer (81), success-inline Lock tail (31 -> 4);
// on improved base early src (58), src after wfx call (75), src after failure check (4); guided_search baseline 31 -> 31, improved 4 -> 4.
// close-WIP 2026-12-18: left = the original's `lea esi,[ebx+0x2c]` (src) right after the hdr rep movsd, before
// the wfx malloc. Every early-src form (src decl, `hdr = *in++`, void* src, wav via a2 or a `data` local for the
// later frees, first free on wav) gives 58: this takes ebx and wav loses its callee-saved reg; no src temp 103.
WIP_FUNC(0x5207B0)
int C_cluster_520720::Load_5207B0(int a1, int a2, int a3)
{
#ifdef MATCHED_NATIVE
    field_5 = 1;                    // no DirectSound natively: mark unavailable
    return 0;
#else
    void* p1;
    void* p2;
    unsigned long s1;
    unsigned long s2;
    int size;
    TDSBufDesc520 desc = {0};
    TWavHdr520 hdr;
    if (!field_5)
    {
        if (field_0)
            return field_0->Load_5207B0(a1, -1, 0);
        if (g_sound_mixer_7407e0)
        {
            if (field_4)
                Release_520A40();
            if (a2 <= -1)
                a2 = field_8;
            if (a2 > -1)
            {
                TWavHdr520* wav = (TWavHdr520*)sub_4BE490(0x77617620, a2, &a1, &size);
                if (wav)
                {
                    hdr = *wav;
                    TWavFmt520* wfx = (TWavFmt520*)sub_5F8F80(0x12);
                    if (!wfx)
                    {
                        field_5 = 1;
                        if (1 == a1)
                            sub_5F90B0(wav);
                        return 0;
                    }
                    wfx->wFormatTag = hdr.wFormatTag;
                    wfx->nChannels = hdr.nChannels;
                    wfx->nSamplesPerSec = hdr.nSamplesPerSec;
                    char* src = (char*)(wav + 1);
                    wfx->nAvgBytesPerSec = hdr.nAvgBytesPerSec;
                    wfx->nBlockAlign = hdr.nBlockAlign;
                    wfx->wBitsPerSample = hdr.wBitsPerSample;
                    wfx->cbSize = 0;
                    desc.dwSize = sizeof(desc);
                    desc.dwFlags = 0xc8;
                    desc.dwBufferBytes = hdr.dataSize;
                    desc.dwReserved = 0;
                    desc.lpwfxFormat = wfx;
                    if (g_sound_mixer_7407e0->dsound_0c->lpVtbl->CreateSoundBuffer(g_sound_mixer_7407e0->dsound_0c, &desc, &field_1C, 0) != 0)
                    {
                        field_5 = 1;
                        field_1C = 0;
                        sub_5F90B0(wfx);
                        if (a1 == 1)
                            sub_5F90B0(wav);
                        return 0;
                    }
                    if (field_1C->lpVtbl->Lock(field_1C, 0, hdr.dataSize, &p1, &s1, &p2, &s2, 0) == 0)
                    {
                        memcpy(p1, src, s1);
                        if (s2)
                            memcpy(p2, src + s1, s2);
                        field_1C->lpVtbl->Unlock(field_1C, p1, s1, p2, s2);
                        sub_5F90B0(wfx);
                        if (a1 == 1)
                            sub_5F90B0(wav);
                        field_4 = 1;
                        return 1;
                    }
                    field_5 = 1;
                    field_1C->lpVtbl->Release(field_1C);
                    field_1C = 0;
                    sub_5F90B0(wfx);
                    if (a1 == 1)
                        sub_5F90B0(wav);
                    return 0;
                }
            }
            field_5 = 1;
        }
    }
    return 0;
#endif
}

// 0x520A40 — release the buffer of the root shared sound.
MATCH_FUNC(0x520A40)
void C_cluster_520720::Release_520A40()
{
    C_cluster_520720* s = this;
    while (s->field_0)
        s = s->field_0;
    if (s->field_4) {
        s->Stop_520BA0();
        if (s->field_1C) {
            s->field_1C->lpVtbl->Release(s->field_1C);
            s->field_1C = 0;
        }
        s->field_4 = 0;
    }
    s->field_5 = 0;
}

// 0x520A80 — play the sound (through the +0x00 shared sound if set): load it
// on demand, skip if a1 == 0 and it is already playing, else stop/rewind and
// Play (looping when +0x18); a lost buffer is reloaded and this sound's
// volume/frequency/pan reapplied before playing again.
MATCH_FUNC(0x520A80)
int C_cluster_520720::Play_520A80(char a1)
{
#ifdef MATCHED_NATIVE
    (void)a1;
    return 1;
#else
    C_cluster_520720* s = field_0;
    unsigned long status;
    if (!s)
        s = this;
    if (g_sound_mixer_7407e0 && g_sound_mixer_7407e0->flag_04 && !g_sound_mixer_7407e0->flag_05)
    {
        if (!s->field_4 && !s->Load_5207B0(0, -1, 0))
            return 0;
        if (!s->field_1C)
        {
            s->field_5 = 1;
            return 0;
        }
        if (!a1 && s->field_1C->lpVtbl->GetStatus(s->field_1C, &status) == 0 && status == 1)
            return 0;
        unsigned long loop = s->field_18 != 0;
        s->field_1C->lpVtbl->Stop(s->field_1C);
        s->field_1C->lpVtbl->SetCurrentPosition(s->field_1C, 0);
        if (s->field_1C->lpVtbl->Play(s->field_1C, 0, 0, loop) == (long)0x88780096)
        {
            if (!s->Load_5207B0(0, -1, 0))
                return 0;
            s->field_1C->lpVtbl->SetVolume(s->field_1C, field_C);
            s->field_1C->lpVtbl->SetFrequency(s->field_1C, field_10);
            s->field_1C->lpVtbl->SetPan(s->field_1C, field_14);
            s->field_1C->lpVtbl->SetCurrentPosition(s->field_1C, 0);
            s->field_1C->lpVtbl->Play(s->field_1C, 0, 0, loop);
        }
    }
    return 1;
#endif
}

// 0x520BA0 — stop the root shared sound's buffer.
MATCH_FUNC(0x520BA0)
void C_cluster_520720::Stop_520BA0()
{
    C_cluster_520720* s = this;
    while (s->field_0)
        s = s->field_0;
    if (g_sound_mixer_7407e0 && g_sound_mixer_7407e0->flag_04 && s->field_4 && s->field_1C)
        s->field_1C->lpVtbl->Stop(s->field_1C);
}

MATCH_FUNC(0x520BE0)
void C_cluster_520720::SetVolume_520BE0(int vol)
{
    C_cluster_520720* s = field_0;
    field_C = vol;
    if (!s)
        s = this;
    if (s->field_4)
        s->field_1C->lpVtbl->SetVolume(s->field_1C, vol);
}

MATCH_FUNC(0x520C10)
void C_cluster_520720::SetPan_520C10(int pan)
{
    C_cluster_520720* s = field_0;
    field_14 = pan;
    if (!s)
        s = this;
    if (s->field_4)
        s->field_1C->lpVtbl->SetPan(s->field_1C, pan);
}

// 0x520C40 — 1 while the buffer reports playing (DSBSTATUS_PLAYING or LOOPING).
MATCH_FUNC(0x520C40)
int C_cluster_520720::IsPlaying_520C40()
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    unsigned long status;
    C_cluster_520720* s = field_0;
    if (!s)
        s = this;
    if (g_sound_mixer_7407e0 && s->field_4 && s->field_1C
        && s->field_1C->lpVtbl->GetStatus(s->field_1C, &status) == 0
        && (status == 1 || status == 4))
        return 1;
    return 0;
#endif
}

// 0x520C90 — forward to the DirectSound owner (0x520470) unless sound is off.
MATCH_FUNC(0x520C90)
int C_cluster_520720::Play_520C90(int a)
{
    if (g_sound_mixer_7407e0 && !g_sound_mixer_7407e0->flag_05)
        return g_sound_mixer_7407e0->QueueSound_520470(this, a);
    return 0;
}
