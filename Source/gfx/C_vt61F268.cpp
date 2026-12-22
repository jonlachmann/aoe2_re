#include "C_vt61F268.hpp"
#include "ui/C_cluster_49F630.hpp"   // the panel system g_panel_system_66ea48
#include "sim/C_vt62C1E0.hpp"         // g_game_6645c4

extern void __cdecl sub_5F90B0(void* p);
class Td44b470 {
public:
    void Other_44b470();
};
MATCH_FUNC(0x44B3E0)
TRIBE_Dialog_Help* TRIBE_Dialog_Help::D_44B3E0(int flags)
{
    ((Td44b470*)this)->Other_44b470();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x44B400 — constructor: screen base 0x4B0F30("Help Dialog"), vtable
// 0x61F268, then the setup 0x44B500(a1..a6).
class B44B400_4B0F30 {
public:
    B44B400_4B0F30(char* name);   // 0x4B0F30
    ~B44B400_4B0F30();            // 0x4B11A0
    char pad_00[0x914];
};
class C_vt61F268_44B400 : public B44B400_4B0F30 {
public:
    C_vt61F268_44B400(int a1, int a2, int a3, int a4, int a5, int a6);
    void Setup_44B500(int a1, int a2, int a3, int a4, int a5, int a6);
};

// 0x44B470 — destructor body: delete the four buttons, then the screen
// base dtor 0x4B11A0.
class T44B470Child {
public:
    virtual ~T44B470Child();
};
class B44B470_4B11A0 {
public:
    virtual void vslot_00();
    ~B44B470_4B11A0();            // 0x4B11A0
    char pad_04[0x904 - 4];
};
class C_vt61F268_44B470 : public B44B470_4B11A0 {
public:
    T44B470Child* field_904;
    T44B470Child* field_908;
    T44B470Child* ok_90c;
    T44B470Child* help_910;
    virtual void vslot_00();
    ~C_vt61F268_44B470();
};
#ifndef MATCHED_NATIVE
C_vt61F268_44B470::~C_vt61F268_44B470();   // moved to Source/gfx/tribe_dialog_help.cpp
#endif

#endif

// 0x44B500 — setup: copy the return-screen name, keep the topic, build the
// 340-wide frame (0x4B0FA0 via slot +0x160), the message text (slot +0x128,
// font record 11) sized to its line count, place the dialog beside (x, y)
// clamped to the parent, then the optional more-help button (topic string
// set and 0x4217B0) and the ok button, focus ok and link the tab ring.
#include "ui/S4AGetBulk.hpp"
#include <stdlib.h>
#include <string.h>
struct T44B500Font { int f0, f4, height_8; };   // 12-byte 0x41F6A0 record

#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) int __stdcall WinHelpA(void* hwnd, const char* file,
                                                          unsigned int cmd, unsigned long data);

#endif
