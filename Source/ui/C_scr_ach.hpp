// C_scr_ach — recovered achievements screen class (skeleton: Source/skeleton/ui/
// C_scr_ach_623F24.h). This TU carries the single byte-verified flag clear plus
// tail helper call (0x4D3C10).
#pragma once

#include "Function.hpp"
#include "ui/C_pnl_txt.hpp"
#include "sim/C_cluster_520CE0.hpp"

class C_scr_ach {
public:
    char pad_00[0xAB0];
    C_pnl_txt* field_ab0[7];      // +0xAB0 page tab labels (0x4D30E0 highlights one)
    char pad_acc[0xC7C - 0xACC];
    int field_C7C;                // +0xC7C
    char pad_c80[0xC84 - 0xC80];
    C_cluster_520CE0* field_c84;  // +0xC84 sound manager (0x4D3970)
    char pad_c88[0xC98 - 0xC88];
    int field_c98;                // +0xC98 end music started

    void Sub_4A2280();

    void SelectPage_4D30E0(int page);
    int M_4D30C0(int a1, int a2, int a3, int a4);  // 0x4D30C0 forwards to 4A0CD0
    void PlayMusic_4D3970();
    void GetColors_4D3B00(int index, int* color, int* shadow);
    void M_4D3C10();
};
