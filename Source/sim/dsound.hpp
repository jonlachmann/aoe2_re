// DirectSound and the winmm mixer as the game's sound code sees them. Natively
// Source/platform/audio.cpp makes these objects: tables of function pointers in the original's
// slot order. A DWORD is `unsigned int` here: `unsigned long` has 64 bits in the native build.
#pragma once
#include "ptrint.h"

struct TDSoundBuf;
struct TDSoundBufVtbl {
    void* pad_00[2];
    unsigned int (__stdcall *Release)(TDSoundBuf* self);                       // +0x08
    void* pad_0C;
    int (__stdcall *GetCurrentPosition)(TDSoundBuf* self, unsigned int* play,
                                        unsigned int* write);                 // +0x10
    void* pad_14[4];
    int (__stdcall *GetStatus)(TDSoundBuf* self, unsigned int* status);        // +0x24
    void* pad_28;
    int (__stdcall *Lock)(TDSoundBuf* self, unsigned int off, unsigned int bytes,
                          void** p1, unsigned int* n1, void** p2,
                          unsigned int* n2, unsigned int flags);              // +0x2C
    int (__stdcall *Play)(TDSoundBuf* self, unsigned int r1,
                          unsigned int prio, unsigned int flags);             // +0x30
    int (__stdcall *SetCurrentPosition)(TDSoundBuf* self, unsigned int pos);   // +0x34
    int (__stdcall *SetFormat)(TDSoundBuf* self, void* wfx);                   // +0x38
    int (__stdcall *SetVolume)(TDSoundBuf* self, int vol);                     // +0x3C
    int (__stdcall *SetPan)(TDSoundBuf* self, int pan);                        // +0x40
    int (__stdcall *SetFrequency)(TDSoundBuf* self, unsigned int freq);        // +0x44
    int (__stdcall *Stop)(TDSoundBuf* self);                                   // +0x48
    int (__stdcall *Unlock)(TDSoundBuf* self, void* p1, unsigned int n1,
                            void* p2, unsigned int n2);                       // +0x4C
};
struct TDSoundBuf { TDSoundBufVtbl* lpVtbl; };
struct TDSound;
struct TDSoundVtbl {
    void* pad_00[2];
    unsigned int (__stdcall *Release)(TDSound* self);                          // +0x08
    int (__stdcall *CreateSoundBuffer)(TDSound* self, void* desc,
                                       TDSoundBuf** out, void* outer);        // +0x0C
    int (__stdcall *GetCaps)(TDSound* self, void* caps);                       // +0x10
    void* pad_14;
    int (__stdcall *SetCooperativeLevel)(TDSound* self, PTRINT hwnd,
                                         unsigned int level);                 // +0x18
};
struct TDSound { TDSoundVtbl* lpVtbl; };

struct TWaveFmt {                 // WAVEFORMATEX
    unsigned short wFormatTag, nChannels;
    unsigned int nSamplesPerSec, nAvgBytesPerSec;
    unsigned short nBlockAlign, wBitsPerSample, cbSize;
};
struct TDSBufDesc {               // DSBUFFERDESC
    unsigned int dwSize, dwFlags, dwBufferBytes, dwReserved;
    TWaveFmt* lpwfxFormat;
};

// MIXERLINE, MIXERLINECONTROLS, MIXERCONTROL, MIXERCONTROLDETAILS
struct TMixLine { unsigned int cbStruct, dwDestination, dwSource, dwLineID, fdwLine, dwUser, dwComponentType; char rest[0xa8 - 0x1c]; };
struct TMixLineCtrls { unsigned int cbStruct, dwLineID, dwControlType, cControls, cbmxctrl; void* pamxctrl; };
struct TMixCtrl { unsigned int cbStruct, dwControlID, dwControlType, fdwControl, cMultipleItems; char szShortName[16]; char szName[64]; int lMinimum, lMaximum; char rest[0x94 - 0x6c]; };
struct TMixCtrlDetails { unsigned int cbStruct, dwControlID, cChannels, cMultipleItems, cbDetails; void* paDetails; };
