// RGE_Sound — DAT sound record (genieutils "Sound"): a list of
// weighted sound items (file, resource id, probability, civ/player filters),
// each owning a C_cluster_520720 wave object. Loaded by 0x51FB60; 0x51FF10
// picks and plays one item, 0x51FEB0 releases items idle longer than +0x08.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class C_cluster_520720;

// One 0x28-byte sound item.
struct TSoundItem51F {
    char name_00[0x10];           // +0x00 13-byte file name
    int resource_10;              // +0x10 resource id
    short prob_14;                // +0x14 probability
    short civ_16;                 // +0x16 civ filter (-1: any)
    short player_18;              // +0x18 player filter (-1: any)
    char pad_1a[2];
    C_cluster_520720* wave_1c;    // +0x1C
    unsigned char state_20;       // +0x20 1 playing, 2 released
    char pad_21[3];
    unsigned long time_24;        // +0x24 timeGetTime at play
};

// was C_cluster_51FB60
class RGE_Sound {
public:
    short playDelay_00;                  // +0x00
    short count_02;               // +0x02 items
    TSoundItem51F* items_04;      // +0x04
    unsigned long cache_08;       // +0x08 idle release time (ms)
    short id_0c;               // +0x0C

    RGE_Sound* InitText_51FA70(void* f, short id);
    RGE_Sound* Init_51FB60(int fd, PTRINT a2);
    void Free_51FCB0();
    void Save_51FD20(int fd);
    void Reload_51FDD0(PTRINT a2);
    void Release_51FEB0(unsigned long now);
    void Play_51FF10(int mode, int pan, int volume, short civ, short player);
    TSoundItem51F* Pick_520030();
    void Stop_5200A0();
};
