// TRIBE_Screen_Achievements — recovered achievements screen class (skeleton: Source/skeleton/ui/
// C_scr_ach_623F24.h). This TU carries the single byte-verified flag clear plus
// tail helper call (0x4D3C10).
#pragma once

#include "Function.hpp"
class C_cluster_520720;           // sim/C_cluster_520720.hpp
#include "ui/C_pnl_txt.hpp"
#include "sim/C_cluster_520CE0.hpp"

class TShape;

#include "ui/C_vt622060.hpp"   // folded: C_scr_ach_Base
// vtable 0x623F24 (was C_scr_ach)
class TRIBE_Screen_Achievements : public TEasy_Panel {
public:
    char pad_484[0x7E4 - 0x484];
    int end_mode_7e4;                // +0x7E4 scenario-end mode
    int page_7e8;                // +0x7E8 current page (0x4D0D60)
    int exit_kind_7ec;                // +0x7EC exit kind (0x4D2EF0 switch 1..5)
    int columns_7f0;                // +0x7F0 visible column count
    int tab_hover_7f4;                // +0x7F4 page tab hover active
    void* hover_tab_7f8;              // +0x7F8 hovered page tab
    int f_7fc;  // +0x7FC aka w_7fc
    int h_800;  // +0x800
    int f_804;  // +0x804 aka w_804
    int h_808;  // +0x808
    int f_80c;  // +0x80C aka w_80c
    int h_810;  // +0x810
    int f_814;  // +0x814 aka w_814
    int h_818;  // +0x818
    int cell_char_w_81c;                // +0x81C table cell width per char
    int cell_chars_820;                // +0x820 table cell width in chars
    char pad_824[0x828 - 0x824];
    TTextPanel* title_828;         // +0x828 page title
    TPanel* field_82c;        // +0x82C
    struct Cell { int hi; int f4; } cells_830[8][8];   // +0x830 best-value highlight per [player][column]
    struct Row { int team; int score; int leader; } rows_a30[8];   // +0xA30 per player
    int field_a90[8];             // +0xA90
    TTextPanel* tabs_ab0[7];      // +0xAB0 page tab labels (0x4D30E0 highlights one; [6] = +0xAC8 ok button)
    void* field_acc;              // +0xACC
    TTextPanel* table_ad0[8][8];   // +0xAD0 table cells [player][column]
    TPanel* col_headers_bd0[8];     // +0xBD0 column headers
    TPanel* names_bf0[8];     // +0xBF0 player names
    TPanel* field_c10;        // +0xC10
    TTextPanel* teams_c14[8];      // +0xC14 team numbers
    TPanel* field_c34;        // +0xC34
    TTextPanel* col_labels_c38[8];      // +0xC38 column labels
    TPanel* field_c58;        // +0xC58
    TPanel* field_c5c;        // +0xC5C
    void* back_btn_c60;              // +0xC60 back button
    TShape* marker_shape_c64;      // +0xC64 marker shape (0x4D2900)
    TShape* color_shape_c68;      // +0xC68 player colour shape
    TShape* field_c6c;      // +0xC6C
    TShape* tab_shape_c70;      // +0xC70 page tab shape
    TShape* team_shape_c74;      // +0xC74 team shape
    TShape* field_c78;      // +0xC78
    C_cluster_520720* sound_C7C;  // +0xC7C sound
    int sound_id_c80;                // +0xC80 sound id (-1 none)
    TSound_Driver* sound_mgr_c84;  // +0xC84 sound manager (0x4D3970)
    int f_c88;  // +0xC88 aka field_c88
    int f_c8c;  // +0xC8C aka field_c8c
    TPanel* field_c90;        // +0xC90
    TPanel* field_c94;        // +0xC94
    int music_started_c98;                // +0xC98 end music started

    void Sub_4A2280();
    int Sub_4A1160();
    int Sub_4A22A0();
    int M_4A3370(char a1, int a2, int a3, int a4, int a5);
    int M_4A6360(void* a1, int a2, int a3, int a4);
    void ShowPage_4D0D60(int page);

    void Draw_4B9B90();           // base draw thunk (jmp 0x4A2F40)
    void Draw_4D2900();
    int M_4A6570(int a1, int a2, int a3, int a4);   // 0x4A6570 base mouse move
    int Mouse_4D3270(int x, int y, int a3, int a4);
    int MouseDown_4D2DB0(char a1, int a2, int a3, int a4, int a5);
    int Notify_4D2EF0(void* who, int code, int a3, int a4);
    int Idle_4D3070();
    int Key_4D3870(int key, int a2, int alt, int ctrl, int shift);
    void StopMusic_4D3A70();
    int M_4D3C30();

    void SelectPage_4D30E0(int page);
    int M_4D30C0(int a1, int a2, int a3, int a4);  // 0x4D30C0 forwards to 4A0CD0
    void PlayMusic_4D3970();
    void GetColors_4D3B00(int index, int* color, int* shadow);
    void M_4D3C10();
    TRIBE_Screen_Achievements* D_4D0AD0(int flags);   // 0x4D0AD0 scalar deleting dtor
};
