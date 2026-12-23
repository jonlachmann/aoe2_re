// TSoundMixer — this-edge cluster; scattered state reset.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

#include "sim/dsound.hpp"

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
    PTRINT field_1C;                 // +28 wanted volume (hundredths of dB)
    char name_20[0x104];          // +32 sound directory
    int field_124;                // +292 a mixer with a volume control is open
    int hmixer_128;                // +296 HMIXER
    TMixLine line_12C;            // +0x12C MIXERLINEA (wave-out source)
    TMixLineCtrls lctl_1D4;       // +0x1D4 MIXERLINECONTROLSA
    TMixCtrl ctrl_1EC;            // +0x1EC MIXERCONTROLA (volume)
    TMixCtrlDetails det_280;      // +0x280 MIXERCONTROLDETAILS
    unsigned int value_298;      // +0x298 MIXERCONTROLDETAILS_UNSIGNED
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
    void M_5204C0();                    // play the queued sounds at 0x5204C0
    void M_520410(PTRINT a1, int a2);      // set the wave-out volume at 0x520410
    PTRINT Get_4A2060();                   // field_1C; the original folded it with TPanel's getter
    void SetName_5203C0(char* src);     // copy into +0x20 at 0x5203C0
};
#ifdef MATCHED_NATIVE
inline PTRINT TSoundMixer::Get_4A2060() { return field_1C; }
#endif
