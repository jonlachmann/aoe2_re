// TRIBE_Dialog_Objective — vtable class 0x62AC80. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_vt6225E0.hpp"   // TDialogPanel

// vtable 0x62AC80 (was C_vt62AC80)
class TRIBE_Dialog_Objective : public TDialogPanel {
public:
    TRIBE_Dialog_Objective* D_58EE40(int flags);   // 0x58EE40 scalar deleting dtor (slot 0)
    int Input_58F200(PTRINT a1, unsigned a2, unsigned a3, int a4);   // slot +0x48
    int Action_58F080(TPanel* p, int a2, int a3, int a4);    // slot: panel action
    void M_58EF30(int mode);
    TPanel* p_800;            // +0x800 title text
    TPanel* p_804;            // +0x804 list
    TPanel* p_808;            // +0x808
    TPanel* p_80c;            // +0x80C close button
    TPanel* p_810;            // +0x810 mode-0 button
    TPanel* p_814;            // +0x814 mode-1 button
    void* aux_818;                // +0x818
    int f81c;                     // +0x81C close dialog shown
};
