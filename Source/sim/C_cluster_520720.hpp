// C_cluster_520720 — cluster anchored at 0x520720 (sim region).
// This TU carries the single byte-verified field initializer (method 0x520750).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

struct TDSoundBuf;

class C_cluster_520720 {
public:
    C_cluster_520720* field_0;    // +0x00 shared sound to forward to
    unsigned char field_4;        // +0x04
    unsigned char field_5;        // +0x05
    char pad_06[0x08 - 0x06];
    int field_8;                  // +0x08

    int field_C;                  // +0x0C
    int field_10;                 // +0x10
    int field_14;                 // +0x14
    unsigned char field_18;       // +0x18
    char pad_19[0x1C - 0x19];
    TDSoundBuf* field_1C;         // +0x1C IDirectSoundBuffer

    void Dtor_520740();           // 0x520740 dtor body
    void Init_520750();
    void Destroy_520770();
    int Load_5207B0(int a1, int a2, int a3);
    void Release_520A40();
    int Play_520A80(char a1);
    void SetVolume_520BE0(int vol);
    void SetPan_520C10(int pan);
    int IsPlaying_520C40();
    void Stop_520BA0();
    int Play_520C90(int a);
    C_cluster_520720* M_520720(PTRINT a1, PTRINT a2, int a3);
};
