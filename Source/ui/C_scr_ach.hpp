// C_scr_ach — recovered achievements screen class (skeleton: Source/skeleton/ui/
// C_scr_ach_623F24.h). This TU carries the single byte-verified flag clear plus
// tail helper call (0x4D3C10).
#pragma once

#include "Function.hpp"
#include "ui/C_pnl_txt.hpp"
#include "sim/C_cluster_520CE0.hpp"

class C_scr_ach {
public:
    char pad_00[0x78];
    int field_78;                 // +0x78
    char pad_7c[0x7E4 - 0x7C];
    int field_7e4;                // +0x7E4 scenario-end mode
    char pad_7e8[0x7EC - 0x7E8];
    int field_7ec;                // +0x7EC exit kind (0x4D2EF0 switch 1..5)
    char pad_7f0[0xAB0 - 0x7F0];
    C_pnl_txt* field_ab0[7];      // +0xAB0 page tab labels (0x4D30E0 highlights one; [6] = +0xAC8 ok button)
    void* field_acc;              // +0xACC
    char pad_ad0[0xBD0 - 0xAD0];
    C_vt621F6C* field_bd0[8];     // +0xBD0
    char pad_bf0[0xC60 - 0xBF0];
    void* field_c60;              // +0xC60 back button
    char pad_c64[0xC7C - 0xC64];
    int field_C7C;                // +0xC7C sound (0x520A80 class)
    int field_c80;                // +0xC80 sound id (-1 none)
    C_cluster_520CE0* field_c84;  // +0xC84 sound manager (0x4D3970)
    char pad_c88[0xC98 - 0xC88];
    int field_c98;                // +0xC98 end music started

    void Sub_4A2280();
    int Sub_4A1160();
    int Sub_4A22A0();
    int M_4A3370(char a1, int a2, int a3, int a4, int a5);
    int M_4A6360(void* a1, int a2, int a3, int a4);
    void M_4D0D60(int page);

    int M_4D2DB0(char a1, int a2, int a3, int a4, int a5);
    int M_4D2EF0(void* who, int code, int a3, int a4);
    int M_4D3070();
    int Key_4D3870(int key, int a2, int alt, int ctrl, int shift);
    void StopMusic_4D3A70();
    int M_4D3C30();

    void SelectPage_4D30E0(int page);
    int M_4D30C0(int a1, int a2, int a3, int a4);  // 0x4D30C0 forwards to 4A0CD0
    void PlayMusic_4D3970();
    void GetColors_4D3B00(int index, int* color, int* shadow);
    void M_4D3C10();
    C_scr_ach* D_4D0AD0(int flags);   // 0x4D0AD0 scalar deleting dtor
};
