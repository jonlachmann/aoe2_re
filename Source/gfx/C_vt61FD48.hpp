// TRIBE_Dialog_Send_Message — vtable class 0x61FD48: a panel_ez game screen with eight
// player rows (+0x8D0 player ids, +0x844/+0x864 per-row check boxes) and the
// civ icon shape at +0x8C8; message edit line +0x8A4 (the "Send Message Dialog").
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_vt6225E0.hpp"   // TDialogPanel
#include "ui/C_pnl_btn.hpp"
#include "ui/C_pnl_lst.hpp"
#include "ui/C_pnl_edit.hpp"

class T44EBB0Shape {
public:
    void Draw_51EFF0(void* area, int x, PTRINT y, int a4, int a5);
};
class T44EB40Check {
public:
    int Get_4AF9F0();
};

// vtable 0x61FD48 (was C_vt61FD48)
class TRIBE_Dialog_Send_Message : public TDialogPanel {
public:
    void *title_800;  // +0x800
    TPanel* col_804[8];       // +0x804 per-row name text
    TPanel* col_824[8];       // +0x824 per-row second column
    TButtonPanel* checkA_844[8];     // +0x844
    TButtonPanel* checkB_864[8];     // +0x864
    TButtonPanel* to_884[4];         // +0x884 recipient radio buttons (allies, enemies, all, custom)
    void* panel_894;            // +0x894
    TButtonPanel* toggle_898;        // +0x898 rows/chat toggle button
    int no_icons_89c;                // +0x89C (no icons when set)
    char pad_8a0[0x8a4 - 0x8a0];
    TEditPanel* edit_8a4;         // +0x8A4 message edit line
    void* panel_8a8;            // +0x8A8
    TListPanel* chat_8ac;          // +0x8AC chat history
    TPanel* send_8b0;         // +0x8B0 send button
    TPanel* cancel_8b4;       // +0x8B4 cancel button
    TPanel* busy_8b8;         // +0x8B8 (shows the busy cursor, 0x4A61E0)
    void* panel_8bc;            // +0x8BC
    TListPanel* taunts_8c0;        // +0x8C0 taunt list
    void* panel_8c4;            // +0x8C4
    T44EBB0Shape* shape_8c8;      // +0x8C8 civ icon shape
    TShape* shape_8cc;              // +0x8CC
    int players_8d0[8];           // +0x8D0 player id per row (0 = empty)
    int row_y_8f0;                // +0x8F0 row y offset
    int chat_top_8f4;                // +0x8F4 chat top
    int chat_h_8f8;                // +0x8F8 chat height

    void Apply_44EB40();
    void Draw_44EBB0();
    void Toggle_44EA30();         // 0x44EA30 show/hide the player rows, resize the chat
    void AddChat_44EC60(int player);   // 0x44EC60
    void Send_44ED50(char* text); // 0x44ED50
    int Notify_44E450(TPanel* who, int code, int a3, int a4);   // slot +0xC4
    int Mouse_44ECF0(int a1, int x, int y, int a4, int a5);
    TRIBE_Dialog_Send_Message* D_44E2D0(int flags);   // 0x44E2D0 scalar deleting dtor (slot 0)
};
