// C_vt61EAD8 — vtable class 0x61EAD8: the "About Dialog" (panel_ez screen,
// dtor body 0x447530 drops the fifteen child panels at +0x800).
#pragma once

#include "Function.hpp"
#include "ui/C_vt622060.hpp"

class C_vt61EAD8 : public C_vt622060 {
public:
    char pad_484[0x800 - 0x484];
    C_vt621F6C* panels_800[11];   // +0x800 child panels
    C_vt621F6C* credits_82c;      // +0x82C "credits" button
    C_vt621F6C* ok_830;           // +0x830 close button
    C_vt621F6C* panels_834[2];    // +0x834

    C_vt61EAD8* D_447510(int flags);
    int Notify_447650(C_vt621F6C* who, int code, int a3, int a4);   // slot +0xC4
};
