// TRIBE_Dialog_Address_List — vtable class 0x61ECBC (skeleton: Source/skeleton/gfx/
// C_vt61ECBC_61ECBC.h holds all slots and lifted methods).
// This TU carries the single byte-verified global method dispatch (0x447C00).
#pragma once

#include "Function.hpp"
#include "ui/C_vt6225E0.hpp"   // TDialogPanel

class TEditPanel;
class TListPanel;

// vtable 0x61ECBC (was C_vt61ECBC)
class TRIBE_Dialog_Address_List : public TDialogPanel {
public:
    void M_447C00();              // 0x447C00 close the dialog (body ignores this)
    TRIBE_Dialog_Address_List* D_447BE0(int flags);   // 0x447BE0 scalar deleting dtor
    int Handle_447D10(PTRINT src, int code, int a3, int a4);   // input handler slot
    void Accept_447DD0();         // 0x447DD0 hand the edit text to +0x820, close

    void* f_800;                  // +0x800
    TEditPanel* edit_804;         // +0x804 name edit box
    void* f_808;                  // +0x808
    void* f_80c;                  // +0x80C
    void* f_810;                  // +0x810
    TListPanel* list_814;          // +0x814 name list
    void* ok_button_818;                  // +0x818 OK button
    void* cancel_button_81c;                  // +0x81C cancel button
    void* target_820;             // +0x820 receiver of the accepted text
    unsigned char have_824[10];  // +0x824
    char pad_82E[0x2];
    char* buf_830[10];            // +0x830
    char* buf_858[10];            // +0x858 list entry texts
};
