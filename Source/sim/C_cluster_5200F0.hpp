// TSoundMixer — this-edge cluster; scattered state reset.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

// DirectSound interfaces as seen through the +0x0C / +0x10 slots (only the
// vtable slots 0x520170 uses are named).
struct TDSoundBuf;
struct TDSoundBufVtbl {
    char pad_00[0x08];
    unsigned long (__stdcall *Release)(TDSoundBuf* self);                      // +0x08
    char pad_0C[0x24 - 0x0C];
    long (__stdcall *GetStatus)(TDSoundBuf* self, unsigned long* status);      // +0x24
    char pad_28[0x2C - 0x28];
    long (__stdcall *Lock)(TDSoundBuf* self, unsigned long off, unsigned long bytes,
                           void** p1, unsigned long* n1, void** p2,
                           unsigned long* n2, unsigned long flags);           // +0x2C
    long (__stdcall *Play)(TDSoundBuf* self, unsigned long r1,
                           unsigned long prio, unsigned long flags);          // +0x30
    long (__stdcall *SetCurrentPosition)(TDSoundBuf* self, unsigned long pos); // +0x34
    long (__stdcall *SetFormat)(TDSoundBuf* self, void* wfx);                  // +0x38
    long (__stdcall *SetVolume)(TDSoundBuf* self, long vol);                   // +0x3C
    long (__stdcall *SetPan)(TDSoundBuf* self, long pan);                      // +0x40
    long (__stdcall *SetFrequency)(TDSoundBuf* self, unsigned long freq);      // +0x44
    long (__stdcall *Stop)(TDSoundBuf* self);                                  // +0x48
    long (__stdcall *Unlock)(TDSoundBuf* self, void* p1, unsigned long n1,
                             void* p2, unsigned long n2);                     // +0x4C
};
struct TDSoundBuf { TDSoundBufVtbl* lpVtbl; };
struct TDSound;
struct TDSoundVtbl {
    char pad_00[0x08];
    unsigned long (__stdcall *Release)(TDSound* self);                         // +0x08
    long (__stdcall *CreateSoundBuffer)(TDSound* self, void* desc,
                                        TDSoundBuf** out, void* outer);       // +0x0C
    long (__stdcall *GetCaps)(TDSound* self, void* caps);                      // +0x10
    char pad_14[0x18 - 0x14];
    long (__stdcall *SetCooperativeLevel)(TDSound* self, int hwnd,
                                          unsigned long level);               // +0x18
};
struct TDSound { TDSoundVtbl* lpVtbl; };

// winmm mixer structures held inline at +0x12C..+0x29C (0x520510 / 0x520410).
struct TMixLine { unsigned long cbStruct, dwDestination, dwSource, dwLineID, fdwLine, dwUser, dwComponentType; char rest[0xa8 - 0x1c]; };
struct TMixLineCtrls { unsigned long cbStruct, dwLineID, dwControlType, cControls, cbmxctrl; void* pamxctrl; };
struct TMixCtrl { unsigned long cbStruct, dwControlID, dwControlType, fdwControl, cMultipleItems; char szShortName[16]; char szName[64]; long lMinimum, lMaximum; char rest[0x94 - 0x6c]; };
struct TMixCtrlDetails { unsigned long cbStruct, dwControlID, cChannels, cMultipleItems, cbDetails; void* paDetails; };

// was C_cluster_5200F0
class TSoundMixer {
public:
    char pad_00[4];
    unsigned char flag_04;        // +4
    unsigned char flag_05;        // +5
    char pad_06[8 - 6];
    PTRINT field_08;                 // +8
    TDSound* dsound_0c;            // +12 IDirectSound
    TDSoundBuf* primary_buf_10;         // +16 primary IDirectSoundBuffer
    int sound_buffer_14;                 // +20
    int field_18;                 // +24
    PTRINT field_1C;                 // +28
    unsigned char flag_20;        // +32
    char pad_21[292 - 33];
    PTRINT field_124;                // +292
    int hmixer_128;                // +296 HMIXER
    TMixLine line_12C;            // +0x12C MIXERLINEA (wave-out source)
    TMixLineCtrls lctl_1D4;       // +0x1D4 MIXERLINECONTROLSA
    TMixCtrl ctrl_1EC;            // +0x1EC MIXERCONTROLA (volume)
    TMixCtrlDetails det_280;      // +0x280 MIXERCONTROLDETAILS
    unsigned long value_298;      // +0x298 MIXERCONTROLDETAILS_UNSIGNED
    class C_cluster_520720* queue_29C[0x100];   // +0x29C pending sounds (0x520470)
    unsigned char queueArg_69C[0x100];         // +0x69C per-entry arg
    int field_79C;                // +1948
    char pad_7a0[0x7b0 - 0x7a0];  // +0x7A0: sizeof 0x7B0 (new(0x7B0) before the ctor 0x5200F0 in 0x41E070)

    int Hook_520170(PTRINT a1, PTRINT a2);    // DirectSound init at 0x520170
    int M_520510();                     // mixer volume probe at 0x520510
    int QueueSound_520470(class C_cluster_520720* s, int a);
    int Reset_520130();
    int Get_520400();                   // +0x04 flag
    TSoundMixer* M_5200F0(PTRINT a1, PTRINT a2);
    void Shutdown_520370();             // release DirectSound at 0x520370
    void Dtor_520120();
    void MixerClose_5206D0();           // restore volume + close mixer at 0x5206D0
    void Set_520500();
    void Set_52C120();
};

// 0x520410 view of TSoundMixer (same object: +0x124 gate, +0x250/+0x254 = ctrl_1EC lMinimum/lMaximum, +0x280 det_280, +0x298 value_298).
class S520410 {
public:
    char pad_00[0x14];
    int field_14;                   // +0x14 callback result
    char pad_18[0x1c - 0x18];
    PTRINT field_1c;                   // +0x1C optional replace
    char pad_20[0x124 - 0x20];
    void* field_124;                // +0x124 gate
    int field_128;                  // +0x128 source slot
    char pad_12c[0x250 - 0x12c];
    int field_250;                  // +0x250 span start
    int field_254;                  // +0x254 span end
    char pad_258[0x280 - 0x258];
    int field_280;                  // +0x280 buffer
    char pad_284[0x298 - 0x284];
    int field_298;                  // +0x298 scaled value
    void M_520410(PTRINT a1, int a2);
};
