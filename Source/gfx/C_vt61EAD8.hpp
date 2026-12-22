// TRIBE_Dialog_About — vtable class 0x61EAD8: the "About Dialog" (panel_ez screen,
// dtor body 0x447530 drops the fifteen child panels at +0x800).
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"

// vtable 0x61EAD8 (was C_vt61EAD8)
class TRIBE_Dialog_About : public TEasy_Panel {
public:
    char pad_484[0x800 - 0x484];
    TPanel* panels_800[11];   // +0x800 child panels
    TPanel* credits_82c;      // +0x82C "credits" button
    TPanel* ok_830;           // +0x830 close button
    TPanel* panels_834[2];    // +0x834

    TRIBE_Dialog_About* D_447510(int flags);
    int Notify_447650(TPanel* who, int code, int a3, int a4);   // slot +0xC4
};
