// TSound_Driver — the sound manager (sim region 0x520CC0..0x522C50).
// Authoritative declaration; every TU that touches g_game_6645c4+0x90 uses it.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "sim/dsound.hpp"

// Sound record built by 0x5210D0 (0x2E4 bytes, zero-filled): id, flags, name,
// path, then the DirectSound buffer description/handle and the mp3 decoder
// state used by 0x522920.
struct T5210D0Rec {
    int id_0;                     // +0x000 id from 0x520F60
    int field_4;                  // +0x004 caller flags (a2)
    char name_8[0x104];           // +0x008 sound name
    char path_10c[0x104];         // +0x10C full file path
    unsigned char field_210;      // +0x210 playing
    char pad_211[0x214 - 0x211];
    int fh_214;                   // +0x214 open file handle
    int field_218;                // +0x218
    int pos_21c;                  // +0x21C bytes read so far (0x522370)
    int dataStart_220;            // +0x220 file offset of the wav data (rewind 0x5220B0)
    int dataSize_224;             // +0x224 wav data bytes
    int read_228;                 // +0x228 data bytes streamed
    int eof_22c;                  // +0x22C end of data reached
    int eofHalf_230;              // +0x230 half (1/2) the end landed in
    unsigned int bufSize_234;    // +0x234 whole buffer bytes
    unsigned int halfSize_238;   // +0x238 half buffer bytes
    int field_23c;                // +0x23C
    int endPos_240;               // +0x240 buffer offset of the end
    TDSBufDesc desc_244;          // +0x244 (its format is the one at +0x25C)
    TDSoundBuf* dsbuf_258;              // +0x258 IDirectSoundBuffer*
    unsigned short tag_25c;       // +0x25C WAVEFORMATEX.wFormatTag
    unsigned short channels_25e;  // +0x25E nChannels
    unsigned int rate_260;       // +0x260 nSamplesPerSec
    unsigned int avg_264;        // +0x264 nAvgBytesPerSec
    unsigned short align_268;     // +0x268 nBlockAlign
    unsigned short bits_26a;      // +0x26A wBitsPerSample
    unsigned short cbSize_26c;    // +0x26C cbSize
    char pad_26e[0x270 - 0x26e];
    int field_270;                // +0x270
    unsigned int field_274;      // +0x274 half buffer bytes
    unsigned int field_278;      // +0x278 whole buffer bytes
    unsigned int field_27c;      // +0x27C whole buffer bytes
    int half0Off_280;             // +0x280 streaming half 0: buffer offset
    unsigned int half0End_284;   // +0x284 streaming half 0: last byte
    int half0Size_288;            // +0x288 streaming half 0: bytes
    int half1Off_28c;             // +0x28C streaming half 1: buffer offset
    unsigned int half1End_290;   // +0x290 streaming half 1: last byte
    int half1Size_294;            // +0x294 streaming half 1: bytes
    unsigned char mp3_298;        // +0x298 name contains ".mp3"
    char pad_299[0x29c - 0x299];
    PTRINT dec_29c;                  // +0x29C mp3 decoder handle
    void* info_2a0[11];           // +0x2A0 input module methods (0x5F08B0)
    void* buf_2cc;                // +0x2CC 0x1000-byte buffer
    void* buf_2d0;                // +0x2D0 0x1200-byte buffer
    unsigned int frame_2d4;      // +0x2D4 decoded frame bytes
    int frameCount_2d8;           // +0x2D8 frames in the buffer
    int frames_2dc;               // +0x2DC mp3 frames per half (refill)
    unsigned int frames_2e0;     // +0x2E0 same
};

// Doubly linked list node of the +0x7C sound list: {prev, next, record}.
struct T5210D0Node {
    T5210D0Node* prev_0;          // +0x00
    T5210D0Node* next_4;          // +0x04
    T5210D0Rec* rec_8;            // +0x08
};

// The second list's records: a sound with a buffer of its own. Nothing in the game adds one.
struct T521A10Rec {
    int id_0;                     // +0x00
    int field_4;                  // +0x04
    unsigned char flags_8;        // +0x08
    char pad_09[0x2c - 9];
    unsigned char played_2c;      // +0x2C
    char pad_2d[0x4c - 0x2d];
    TDSoundBuf* buf_4c;           // +0x4C
};
struct T521A10Node {
    T521A10Node* prev_0;          // +0x00
    T521A10Node* next_4;          // +0x04
    T521A10Rec* rec_8;            // +0x08
};

// The sound manager: one 0x5C0 object, created by 0x41E070 (`new`, 0x520CC0)
// into g_game_6645c4+0x90. Former per-TU views merged here: S52SetBulk (name/
// setter block), T4EE210Obj (+0x78/+0x5B0), S520F60 (id counter), S520CC0 /
// T520CC0 (ctor), plus the method-only views in ui/ and app/.
// Lists at +0x7C (loaded sounds, T5210D0Node/T5210D0Rec) and +0x80 (a second
// {prev,next,rec} chain whose records carry a DS buffer object at +0x4C).
// was C_cluster_520CE0
class TSound_Driver {
public:
    int disabled_0;                  // +0x00 key / disable gate (nonzero = off)
    PTRINT hwnd_4;                  // +0x04 hwnd (ctor a2)
    int field_8;                  // +0x08
    PTRINT field_c;                  // +0x0C ctor a1 (config +0x410)
    int field_10[0x18];           // +0x10..+0x70 (0x60 bytes)
    TDSound* dsound_70;                 // +0x70 IDirectSound* (SetInt_520F50)
    int field_74;                 // +0x74
    int buf_seconds_78;                 // +0x78 selector stored by 0x521090
    T5210D0Node* sounds_7c;        // +0x7C sound list head (search gate)
    T521A10Node* buffers_80;                // +0x80 second node chain head
    char name_84[0x104];          // +0x84..+0x188 sound directory
    char name_188[0x104];         // +0x188..+0x28C
    char name_28c[0x104];         // +0x28C..+0x390
    char name_390[0x104];         // +0x390..+0x494
    char name_494[0x104];         // +0x494..+0x598 base path ("<+0x494>game\\...")
    int entry_count_598;                // +0x598 entry count
    int next_id_59c;                // +0x59C next id (0x520F60)
    int field_5a0;                // +0x5A0
    int loaded_count_5a4;                // +0x5A4
    int field_5a8;                // +0x5A8
    int volume_5ac;                // +0x5AC volume passed to buffer +0x3C
    int entry_cursor_5b0;                // +0x5B0 entry cursor / validity counter
    PTRINT field_5b4;                // +0x5B4
    int field_5b8;                // +0x5B8
    void* list_wnd_5bc;              // +0x5BC handle for g_pfn_61c2f4/61c2ec
                                  // sizeof == 0x5C0 (`new` size in 0x41E070)

    TSound_Driver(PTRINT a1, PTRINT a2);         // 0x520CC0 (for `new`; VC6 only)
    TSound_Driver* Init_520CC0(PTRINT a1, PTRINT a2); // 0x520CC0 same body, named
    void Teardown_520CE0();                   // 0x520CE0 dtor body
    void Reset_520D20();                          // 0x520D20 full reset
    void CopyName_520DD0(char* a1);           // 0x520DD0 -> name_84
    void CopyName_520E10(char* a1);           // 0x520E10 -> name_188
    void CopyName_520E50(char* a1);           // 0x520E50 -> name_28c
    void CopyName_520E90(char* a1);           // 0x520E90 -> name_390
    void CopyName_520ED0(char* a1);           // 0x520ED0 -> name_494
    void SetInt_520F50(TDSound* v);                // 0x520F50 -> dsound_70
    int NextId_520F60();                           // 0x520F60 next_id_59c++
    void StopAll_520F10();                          // 0x520F10
    int Seek_520F70(int id, int v);              // 0x520F70 seek (1 = done)
    int LoadEx_521090(PTRINT a1, int a2, int a3, int a4); // 0x521090
    int Load_5210D0(char* name, int a2, int a3); // 0x5210D0
    int Release_521470(int a1);                     // 0x521470
    void M_5214E0();                          // 0x5214E0
    void Hook_521500();                       // 0x521500
    void Hook_521580();                       // 0x521580
    int Play_5215F0(int a1);                     // 0x5215F0
    int Play_5215F0_alias(int a1);               // 0x5215F0 (second name: keeps 0x5BE0A0's two sound tails apart)
    int Stop_521720(int a1);                     // 0x521720
    int SetVolume_521780(int a1, int a2);             // 0x521780
    int IsPlaying_5217F0(int a1);                     // 0x5217F0
    void FreeSounds_521870();                          // 0x521870 free the +0x7C list
    void ReleaseAll_521970();                          // 0x521970 per-entry 0x521A10
    int Stub_5EA410(PTRINT id);                  // 0x5EA410 folded `return 0` (ret 4)
    T521A10Rec* Find_5219B0(int a2);                  // 0x5219B0 (+0x80 chain)
    T5210D0Rec* Find_5219E0(int a2);                  // 0x5219E0 (+0x7C list)
    int FreeBuffer_521A10(int a1);
    int FreeSound_521AC0(int a1);
    int StreamPoll_521BE0(T5210D0Rec* rec);                     // 0x521BE0 stream poll (rec)
    int ListPlaying_520FB0(int max, char* names, int* pos);
    int Refill0_521DC0(T5210D0Rec* rec);
    int Refill1_521F30(T5210D0Rec* rec);
    int Rewind_5220B0(T5210D0Rec* rec);
    int Silence_522190(T5210D0Rec* rec, void* p, unsigned int n);
    int DecodeMp3_5221D0(T5210D0Rec* rec, void* p, unsigned int n, int half);
    int ReadChunk_522370(T5210D0Rec* rec);
    int DecodeFrame_5223C0(T5210D0Rec* rec, void* buf);
    int OpenWav_5223E0(T5210D0Rec* rec);
    int PrimeMp3_522640(T5210D0Rec* rec);
    int OpenMp3_522920(T5210D0Rec* rec);
    void ResetList_522C30();
    void DestroyWnd_522C50();
};
