// pnl_pic.cpp: TU135 of the original link order (0x4B7F20-0x4B8730), medium confidence; name: stem.
// Classes: vt:0x622D6C; pnl_pic (TPicturePanel)
// Assembled by Scripts/tu_move.py from Source/ui/C_pnl_pic.cpp, Source/ui/C_vt6251E4.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_pnl_pic.cpp
#include "C_pnl_pic.hpp"

extern int (__stdcall *g_61C3C8)();   // timeGetTime

// 0x4B81C0 — (re)load the picture named at +0xF8 with resource id +0x1FC.
// Release the old objects (4B83D0); a ".slp" name loads "%s", any other
// "%s.shp", as a 0x1C shape (51E7F0); with no name the id alone is tried.
// A valid shape (+0x14) sets +0x208/+0x20C. Otherwise the shape is deleted and
// "%s.bmp" is loaded as a 0x24 bitmap (4A9AE0) into +0x210: valid (+0x00)
// sets +0x208 and clears +0x20C, else it is deleted. Returns 1 on success.
extern char* __cdecl sub_5FCC80(char* s, char* sub);
class T4B81C0Bitmap {
public:
    int field_00;
    char pad_04[0x24 - 0x04];
    T4B81C0Bitmap(char* name, int a2, int a3, int a4, int a5);
    ~T4B81C0Bitmap();
};
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);

// 0x244-byte picture/value control built by TEasy_Panel::M_4A5920/M_4A5A60
// (ctor 0x4B7F20; the TPicturePanel layout). Named after the caller's view in
// ui/C_TRIBE_Screen_Options.cpp so those calls bind to these bodies.
class T4A5920Shape {
public:
    char Size_51EB40(int frame, int* w, int* h);   // 0x51EB40 frame size
};
#include "ui/T4A5920Ctl.hpp"

// 0x4B83D0 — release the owned +0x210/+0x214 objects when the +0x208 gate is
// set, then clear all three.
#include "ui/C_cluster_4A9AE0.hpp"   // the 0x24-byte bitmap object at +0x210
extern void __cdecl sub_5F90B0(void* p);
#include "ui/S4A9F20.hpp"

// 0x4A9F30 — blit the whole bitmap to dst at (x, y) through the software
// blitters: 0x445AC0 when the +0x0C detail record exists, else 0x445850.
#include "gfx/TDrawArea.hpp"

// 0x4B8580 — pnl_pic::draw: with a draw area, visible and active, pre-draw
// (slot +0x28), load the picture on demand (0x4B81C0), lock the area, paint
// the background (+0x23C mode 0: the +0x238 shape or the parent's background;
// mode 1: fill with colour +0x23D), then the picture at +0x230/+0x234 by its
// +0x20C kind (0 bitmap, 1 SLP frame +0x218, 2 sprite +0x240); unlock, drop
// an on-demand picture again (0x4B83D0) and post-draw (slot +0x2C).
class T4B8580Sprite {
public:
    int Draw_525D20(int frame, int a2, int x1, int y1, int x0, int y0, int pal,
                    TDrawArea* area, int a9);
};

// 0x4B7FF0 — pnl_pic destructor: reinstall the 0x622D6C vtable, release the
// owned picture objects (0x4B83D0) and let the panel-base destructor 0x4A03B0
// finish. Like 0x4A2C00 the vtable store must be compiler-emitted (before the
// EH state = 0 store), so under VC6 the dtor uses a local vptr-carrying base
// (B4B7FF0, dtor = 0x4A03B0); natively the raw-store form is kept.
#ifndef MATCHED_NATIVE
class B4B7FF0 {
public:
    virtual void vslot_00(int a1);
    ~B4B7FF0();                    // 0x4A03B0
};
class C_pnl_pic_4B7FF0 : public B4B7FF0 {
public:
    virtual void vslot_00(int a1);
    ~C_pnl_pic_4B7FF0();
};
#else
#include "ui/T4A03B0.hpp"
class C_pnl_pic_4B7FF0 {
public:
    ~C_pnl_pic_4B7FF0();
};
#endif
class Td4b7ff0 {
public:
    void Other_4b7ff0();
};

// ---- from Source/ui/C_vt6251E4.cpp
#include "C_vt6251E4.hpp"
#include "globals.hpp"
#include "matched_mem.h"

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// The 0x6645C4 app's +0x1C game-settings object.
class T4EFD70Game {
public:
    int Get_5BFBF0();
    int Tables_464E80(char*** names, int* a2);
    void SelectCampaign_464DB0(int idx);
    void M_464FB0(int a1);
    // Inline wrapper: clearing *names inside it is what places the zero store
    // after both argument pushes (as in the original) instead of before them.
    int GetNames(char*** names, int* a2)
    {
        *names = 0;
        return Tables_464E80(names, a2);
    }
};

// The 0x6645C4 app object as used here.
class T4EFD70App {
public:
    char pad_00[4];
    unsigned char field_4;        // +0x04 current menu mode
    char pad_05[0x1c - 0x05];
    T4EFD70Game* field_1c;        // +0x1C
    char pad_20[0x9e0 - 0x20];
    int field_9e0;                // +0x9E0 profile ready

    int M_41CE60();
    int M_41F0C0(int a1);
    void M_41F5F0();
    int M_41F8A0();
    int M_421A50();
    void M_421AF0(int a1);
    void Hook_421E60();
    void SetByte_5B4550(int a1);
};

#include "ui/C_cluster_49F630.hpp"   // the 0x66EA48 screen manager

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)

// 0x4EB4B0 — the menu's constructor ("Main Menu"). It is written as the ctor of a
// separate address-suffixed class over the real base screen (ctor 0x4B9B30,
// dtor 0x4B9B50, which is the EH state-0 unwind action); the panel_ez helpers
// it calls are declared on that base. Registry: HKCR\http\shell\open\command
// gives the browser path (+0xB07) and command line (+0xA08).
#include <stdio.h>

typedef void* HKEY_;

extern char g_vt_6251E4;
extern int g_64d4b0;
extern int g_64d4b4;
extern unsigned char g_64d4ac;

#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_

// Child panel interface used by the screen (vtable slots used here only).
class T6251Panel {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05(int a1);                                     // +0x14
    virtual void Vt_06(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                       int a8, int a9, int a10, int a11, int a12, int a13);  // +0x18
    virtual void Vt_07(int x, int y, int w, int h);                 // +0x1C
    virtual void Vt_08();
    virtual void Vt_09();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual void Vt_18();
    virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();
    virtual void Vt_22();
    virtual void Vt_23();
    virtual void Vt_24();
    virtual void Vt_25();
    virtual void Vt_26();
    virtual void Vt_27();
    virtual void Vt_28();
    virtual void Vt_29();
    virtual void Vt_30();
    virtual void Vt_31();
    virtual void Vt_32();
    virtual void Vt_33();
    virtual void Vt_34();
    virtual void Vt_35();
    virtual void Vt_36();
    virtual void Vt_37();
    virtual void Vt_38();
    virtual void Vt_39();
    virtual void Vt_40();
    virtual void Vt_41();
    virtual void Vt_42();
    virtual void Vt_43();
    virtual void Vt_44();
    virtual void Vt_45();
    virtual void Vt_46();
    virtual void Vt_47();
    virtual void Vt_48();
    virtual void Vt_49();
    virtual void Vt_50();
    virtual void Vt_51();
    virtual void Vt_52();
    virtual void Vt_53();
    virtual void Vt_54();
    virtual void Vt_55();
    virtual void Vt_56();
    virtual void Vt_57();
    virtual void Vt_58();
    virtual void Vt_59();
    virtual void Vt_60();
    virtual void Vt_61();
    virtual void Vt_62(int id);                                     // +0xF8
    virtual void Vt_63();
    virtual void Vt_64();
    virtual void Vt_65();
    virtual void Vt_66();
    virtual void Vt_67(int a1, int a2, int a3, int a4, int a5, int a6, int a7);  // +0x10C

    void M_4A1E50(int a1, short a2);
    void SetTextColors_4BBA80(int a1, int a2);
    void SetBackground_4BBAC0(int a1, unsigned char a2);
    int M_4BD6A0(TRect* r);
    void SetNotifyIds_4AF4B0(short a1, int a2, int a3);
    void SetSound_4AF860(int a1);
    void M_4B0EA0(int a1);
    void M_5A6780();
    void M_5A67A0();
    void M_5A67B0(int a1);
    void M_5A6830(int a1);

    char pad_04[0xdc - 4];
    int field_dc;                 // +0xDC
    char pad_e0[0x174 - 0xe0];
    int field_174;                // +0x174

    void Set174(int v) { field_174 = v; }
};

// 0x244-byte picture (ctor 0x4B7F20). The name buffer and resource/flags the
// 0x4B8040 setter writes live at +0xF8/+0x1FC/+0x200/+0x204/+0x20C/+0x210/
// +0x214 are addressed as raw offsets so this declaration keeps the original
// 0x244-byte tail layout (naming them in the class changed the 4EB4B0 EH frame).
class T6251Pic : public T6251Panel {
public:
    T6251Pic();
    int M_4B8040(int a1, void* a2, int a3, int a4, int a5, int a6, char* a7,
                 int a8, int a9, int a10);
    int GetX_47DA00();
    int Get_5C07A0();
    char pad_178[0x244 - 0x178];
};

// Callees of the picture setter, matched elsewhere and called on this object.
#include "ui/C_TRIBE_Screen_Options.hpp"
#include "ui/C_pnl_pic.hpp"
class T4B81C0 {
public:
    int M_4B81C0();
};
class T51EB40 {
public:
    char Size_51EB40(int a2, int* a3, int* a4);
};

struct T6251Pal {
    int f0, f4, f8;
};

class T6251App {
public:
    T6251Pal* Entry_41F6A0(int index);
    int Sound_41F6E0(int a1);
    char* M_41CE60();
    int M_4218A0(int a1);
    void Set9D0_421B60(unsigned char v);
    char pad_00[4];
    unsigned char field_04;       // +0x04
    char pad_05[0x6c - 5];
    int field_6c;                 // +0x6C
};

#include "game/C_global_66451C.hpp"   // g_comm_handler_664520
#include "game/C_cluster_423AC0.hpp"

class T6251Reg {
public:
    char* M_4BE010(int a1, char* name);
};

extern void* g_66451c;
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)

#include "app/ProgInfo.hpp"   // folded: S447E00Cfg, E5DF_Cfg, E5DF_KCfg, T459400Cfg, T451A60Cfg, V62CEE8_Cfg, S421FSub, SGOpts, T4ECF80Deep, T4EE340Cfg, T4EF220Cfg, T41C330Cfg, CfgE2D0

// 0x4EE340 — the main menu's action handler (from, code, p1, p2): the
// multiplayer-name edit (+0x9B8) and service list (+0x9E8) store their values
// in the registry, +0x8E8 joins a selected game, and in mode 7 (options) the
// player list, profile buttons, volume sliders, speed/hint/resolution/scroll
// checkboxes act on the app; a click on one of the nine mode buttons switches
// the menu mode (0x4EFD70), on one of the sub-panel buttons runs 0x4F0480;
// +0x8A0 stops the menu sounds. Everything else goes to the base 0x4A6360.
#ifndef MATCHED_NATIVE
#include <string.h>

#include "sim/C_cluster_520CE0.hpp"
#include "types/sim/C_cluster_520120.h"
#include "types/ui/C_cluster_498E00.h"
class T4EE340App {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08();
    virtual void Vt_09();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14();
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual void Vt_18();
    virtual void Vt_19();
    virtual void Vt_20();
    virtual void Vt_21();
    virtual void Vt_22();
    virtual void Vt_23();
    virtual void Vt_24();         // +0x60 music on
    virtual void Vt_25();         // +0x64 music off

    void M_41CE70(int a1);
    void M_5B1CD0();
    char* M_41CE60();
    void PlaySound_4222C0(int a1, int a2, int a3);
    void M_421F60(int w, int h);
    void M_421F90(int a1);
    void M_41F5F0();

    char pad_04[0x08 - 0x04];
    int field_8;                  // +0x08 sound id
    int field_c;                  // +0x0C sound id
    char pad_10[0x1c - 0x10];
    T4EFD70Game* field_1c;        // +0x1C
    char pad_20[0x24 - 0x20];
    ProgInfo* field_24;         // +0x24
    char pad_28[0x80 - 0x28];
    C_cluster_520120* field_80;       // +0x80
    C_cluster_498E00* field_84;         // +0x84
    char pad_88[0x90 - 0x88];
    TSound_Driver* field_90;         // +0x90
    char pad_94[0x1c90 - 0x94];
    int field_1c90;               // +0x1C90
};
#define APP340 ((T4EE340App*)g_game_6645c4)

class T4EE340Ctl : public T6251Ctl {
public:
    char* M_4B32E0();
    void SetText_4B3160(char* text);
    int M_4BD5A0();
    char* GetCurLineValue_4BD490();
    int M_4BD3E0();
    int M_4BD5B0(int i);
    int M_4AF9F0();
    int FindText_4BD430(char* text);
    void SetCurLine_4BCEB0(int i);
    void AddLine_4BCF90(char* text, int a2, int a3);
};
#define CTL340(p) ((T4EE340Ctl*)(p))

class T4EE340Reg {
public:
    void WriteString_4BDFB0(int a1, char* name, char* value, int len);
    void WriteInt_4BDF50(int a1, char* name, int value);
};
#define REG340 ((T4EE340Reg*)g_66451c)

#include "sim/S58A780.hpp"   // folded: T4EE340Svc
extern int g_chat_log_664524;

struct T6251Guid : TCommGuid {   // same 16-byte guid the comm object takes by value
};
extern T6251Guid g_62e3a8;

#include "gfx/C_vt61F900.hpp"   // the PlayerName dialog (0x44CFC0)

#endif

#include "sim/C_cluster_520CE0.hpp"

// 0x4EDD40 — refresh the session list of the selected service: create the
// join object (string 0x2401 when that fails) and enumerate (0x437FD0;
// DPERR 0x88770118 or a failure drops the object), then rebuild the +0x8E8
// list from the sessions (string 0x2402 prefix for flagged ones) keeping the
// selection, or show string 0x2403. Returns whether the list is valid.

#ifndef MATCHED_NATIVE

// 0x4EE0A0 — main-menu key handler (slot +0xBC): with Ctrl, 'S' shows the CPU
// speed estimate, 'L' test-loads the game world (message 0x7D7 on failure) and
// 'C' opens the "Credits Screen" in place of the "Main Menu".
#include "ui/C_vt624614.hpp"

#endif

// 0x4EEC90 — mode 7 (options) sub-panel: title 0x2522, hide the other
// sub-panel controls, set the scroll-speed / sound / music sliders from the
// game settings, attach the help strings, refresh the player list
// (0x4EF0D0) and link the five-control tab ring.
#include "ui/C_cluster_4B8B20.hpp"
#include "ui/C_vt621F6C_views.hpp"

// 0x4EF0D0 — in mode 7 refill the +0x988 list with the names 0x464E10
// returns (select the current one), enabling +0x998/+0x99C only when there
// are any, and show the app's current name in +0x8F4.
#include "ui/C_pnl_lst.hpp"
#include "gfx/T464FD0.hpp"

// 0x4EF220 — build the single-player sub-panel: hide the app's +0x24 game
// (0x421AF0/0x5B4530), title +0x8FC with string 0x251C, lay out the seven
// buttons +0x854..+0x86C in a column at x=0x1DC with their labels, ids and
// help strings, and disable (0x4F22F0) the campaign button when
// campaign\*.cpn holds only the stock camN.cpn files, the scenario button when
// the scenario dir has only aoecomb.scn/default*, and the load button when
// there is no saved game (*.gam) or recorded game (*.mgl). The enabled ones
// become the tab order (slot +0xD8), +0x854 gets the focus, then redraw.
#ifndef MATCHED_NATIVE
typedef int (__cdecl* Sprintf4EF220)(char* dst, const char* fmt, char* a1);

#include "sim/C_cluster_5B4530.hpp"   // folded: T4EF220App

#endif

// 0x4EF780 — multiplayer sub-panel: rescan the saved multiplayer games,
// clear the nine comm player slots, title 0x251D, lay out and label the four
// buttons (+0x854.., strings 0x2411..0x2414), show the service list; without
// a loadable saved game the fourth button is hidden and the third moves to
// its place. Help strings, service notify (0x4EE340), tab ring, redraw.
#ifndef MATCHED_NATIVE
#include "game/C_cluster_438F10.hpp"
extern TSavedGameList* g_saved_game_list_66450c;
extern char g_662be0[];
#endif

// 0x4F0480 — run a main-menu sub-panel button (a1 = button index): set the
// game-mode flags and open the scenario / campaign / saved-game / editor /
// credits screens (each new screen is activated, then "Main Menu" is
// destroyed), join a multiplayer service (9: TCP/IP-aware session create via
// closedpw.exe, then "MP Setup Screen" or "Create Dialog"), or launch the
// browser command line (+0xA08).
#ifndef MATCHED_NATIVE
typedef int (__cdecl* Sprintf4F0480)(char* dst, const char* fmt, char* a1);
extern T6251Guid g_62e3b8;
extern T6251Guid g_62e3d8;

class T4F0480App {
public:
    char* M_41CE60();
    void M_41F5F0();
    int M_41F8A0();
    void Set928_421A60(unsigned char v);
    void Set9D4_421AB0(int v);
    void Set9D8_421AC0(int v);
    void M_421AF0(int v);
    void Hook_421E60();
    void M_5B44D0(int id, char* name, int a3, int a4);
    int M_5BA080(char* name, int a2);
    void SetByte_5BB1E0(unsigned char v);
    void SetByte_5BB1F0(unsigned char v);
    void SetByte_5BB210(unsigned char v);
};
#define APP480 ((T4F0480App*)g_game_6645c4)

class T4F0480Net {
public:
    void UnlinkToLevel_42D020(int a1);
    void SetSessionName_42E1E0(char* text, int a2);
    void SetMyName_42E2F0(char* name);
    int HostSession_42E730(T6251Guid* guid, int a2, int a3);
    void SetGuid_42F0B0(T6251Guid g);
    void M_4320E0(unsigned char v);
    char pad_00[0x12dc];
    T6251Guid field_12dc;         // +0x12DC
};
#define NET480 ((T4F0480Net*)g_comm_handler_664520)

#endif

#include <string.h>

// 0x4B8040 sits after 0x4EB4B0 on purpose: defined earlier in the TU, VC6
// drops the constructor's EH-state stores around its call (0x4EB4B0 breaks).
// Field view of the picture's setter state (T6251Pic keeps raw padding, see above).
// Notes: the a5/a6 defaults are overwritten in place, and the two out values of
// 51EB40 are function-scope locals (inner-scope or &a7 forms change the slots).
struct T6251PicF {
    char pad_00[0xf8];
    char name_f8[0x104];          // +0xF8
    int field_1fc;                // +0x1FC
    int field_200;                // +0x200
    int field_204;                // +0x204
    int field_208;                // +0x208
    int field_20c;                // +0x20C
    char* field_210;              // +0x210
    T51EB40* field_214;           // +0x214
};

extern double g_73fac0;
extern char g_73fac8;

// 0x4F1010 — host a game on the selected service: the matchmaking service
// (guid 0x62E3B8) opens its 0x4477D0 dialog instead; otherwise reset the
// session, remember the service in the registry, pass the player name and
// the service guid (TCP/IP for -2 or the 0x62E3A8 guid flag +0xC25) to the
// comm object, start hosting (0x42EC50) and continue through 0x4EDD40.

// 0x4F1280 — join the named game: keep the name (+0xC2C), reset the session
// state (0x4ECE90); with a service selected, flag the game object, hand the
// service guid (TCP/IP when the selection is -2) and the name to the comm
// object and continue through 0x4EDD40.

// 0x4F1390 — join: reset the session state (0x4ECE90); with a service
// selected, flag the game object, hand the service guid (TCP/IP when the
// selection is -2) to the comm object and continue through 0x4F1C80.

// 0x4F1440 — join the session selected in the +0x8E8 list: show the status
// text (0x4C5 for the matchmaking service), restore our player name and, for
// a saved game (0x437CA0), find and load its header (0x439530/0x439C90) and
// take its player name (error 0x2F57 when it is missing); join (0x42ECB0,
// errors 0x2F52..0x2F56); for the matchmaking service remember the session
// in the registry's ten RecentGameName/Addr slots (newest last), then pass
// the session name to the comm object and wait for the launch (+0xC0C/+0xC10).
#ifndef MATCHED_NATIVE
typedef void (__cdecl* Log4F1440a)(int h, int lvl, const char* fmt, int a, int b, int c);
typedef void (__cdecl* Log4F1440b)(int h, int lvl, const char* fmt, char* a, int b);
typedef int (__cdecl* Sprintf4F1440)(char* dst, const char* fmt, int a);
#endif

// 0x4F1C80 — host the saved multiplayer game `a1`: show the "Join Screen"
// status text (0x4C3 for the matchmaking service), run closedpw.exe around
// hosting, load the saved header, pass the own player name and the saved
// session to the comm object and host it (0x42E730); on success open the
// "MP Setup Screen" for it, else return to the main menu (message 0x25AD
// unless cancelled).

// 0x4F1F50 — slot +0x64 (WM_USER) of the main menu: 0x17C1 (lobby launch)
// opens the "MP Setup Screen", for a saved game found by its session guid
// (string 0x2418 when it is missing or unreadable); 0x17B1/0x17B3/0x17BB and
// 0x17B2 drop the session back to the main menu with message 0x2F55 / 0x25CA.
// SP5 cross-jumps the identical tails of the two `new` arms, the two 0x2418
// error boxes and the 0x17B1/0x17B2 drop paths unless one copy calls its
// callees by a second name (Alias_4F1F50).
#ifndef MATCHED_NATIVE
#include "ui/C_scr_game_views.hpp"
// Second names for callees the identical arms share (batch 43 trick): call
// targets are masked, but SP5 no longer cross-jumps the arms.
struct Alias_4F1F50
{
    void Set9BF_421710(int v);              // = RGE_Base_Game::Set9BF_421710
    int Show_49F770(const char* n, int a2); // = TPanelSystem::SetCurrentPanel_49F770
    int Kill_49F960(const char* n);         // = TPanelSystem::DestroyPanel_49F960
    void Box_4A5D40(char* t, int a2, int a3, int a4, int a5); // = MessageBox_4A5D40
    void Box_4A5CE0(int t, int a2, int a3, int a4, int a5);   // = MessageBoxId_4A5CE0
};
#define AL4F1F50(p) ((Alias_4F1F50*)(p))
#endif

#include "ui/T4A22A0.hpp"

#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340
#undef APP480
#undef NET480
#undef AL4F1F50

// 0x4B7F20 — panel-picture reset constructor: run the base 0x4A0270 init and
// clear the +0x200/+0x208..+0x240 block (keeping +0x204 = 1), write the
// 0x622D6C vtable pointer, set the +0xF2 mode byte to 2 and +0x1FC to -1.
MATCH_FUNC(0x4B7F20)
TPicturePanel* TPicturePanel::Init_4B7F20()
{
    this->Hook_4A0270();
    field_204 = 1;
    field_200 = 0;
    ownsPicture_208 = 0;
    field_20c = 0;
    picture_210 = 0;
    shape_214 = 0;
    handle_mouse_80 = 0;
    ((unsigned char*)this)[0xf8] = 0;
    frame_218 = 0;
    animate_21c = 0;
    field_220 = 0;
    frameCount_224 = 0;
    frameDelay_228 = 0;
    lastTick_22c = 0;
    field_230 = 0;
    field_234 = 0;
    shape_238 = 0;
    field_23c = 0;
    field_23d = 0;
    field_240 = 0;
    *(int*)this = 0x622D6C;
    panel_type_f2 = 2;
    resId_1fc = -1;
    return this;
}

MATCH_FUNC(0x4B7FD0)
TPicturePanel* TPicturePanel::D_4B7FD0(int flags)
{
    ((Td4b7ff0*)this)->Other_4b7ff0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x4B7FF0)
C_pnl_pic_4B7FF0::~C_pnl_pic_4B7FF0()
{
#ifdef MATCHED_NATIVE
    *(int*)this = 0x622D6C;
#endif
    ((TPicturePanel*)this)->FreePicture_4B83D0();
#ifdef MATCHED_NATIVE
    ((T4A03B0*)this)->Other_4A03B0();
#endif
}

#define APP ((T4EFD70App*)g_game_6645c4)
#define SCREENS (&g_panel_system_66ea48)
#define APP6251 ((T6251App*)g_game_6645c4)
#define REG6251 ((T6251Reg*)g_66451c)
#ifndef MATCHED_NATIVE
#define APP340 ((T4EE340App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define CTL340(p) ((T4EE340Ctl*)(p))
#endif
#ifndef MATCHED_NATIVE
#define REG340 ((T4EE340Reg*)g_66451c)
#endif
#ifndef MATCHED_NATIVE
#define APP480 ((T4F0480App*)g_game_6645c4)
#endif
#ifndef MATCHED_NATIVE
#define NET480 ((T4F0480Net*)g_comm_handler_664520)
#endif
MATCH_FUNC(0x4B8040)
int T6251Pic::M_4B8040(int a1, void* a2, int a3, int a4, int a5, int a6,
                       char* a7, int a8, int a9, int a10)
{
    T6251PicF* f = (T6251PicF*)this;
    int w;
    int h;
    if (a7 != 0)
    {
        strcpy(f->name_f8, a7);
        f->name_f8[strlen(a7)] = 0;
    }
    else
        f->name_f8[0] = 0;
    f->field_1fc = a8;
    f->field_200 = a9;
    f->field_204 = a10;
    if ((a9 != 0 || a10 != 0) && ((T4B81C0*)this)->M_4B81C0() != 0)
    {
        if (f->field_200 != 0)
        {
            if (f->field_20c == 0)
            {
                a5 = *(int*)(f->field_210 + 0x14);
                a6 = *(int*)(f->field_210 + 0x18);
            }
            else
            {
                f->field_214->Size_51EB40(0, &w, &h);
                a5 = w;
                a6 = h;
            }
        }
        if (f->field_204 == 0)
            ((TPicturePanel*)this)->FreePicture_4B83D0();
    }
    ((TRIBE_Screen_Options*)this)->Setup_4A0460(a1, (int)a2, a3, a4, a5, a6, 0);
    return 1;
}
#pragma function(strlen)
#pragma function(strcpy)
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340
#undef APP480
#undef NET480

// 0x4B8160 — release the old picture and adopt the external shape a1 with
// resource id a2 (owned-gate +0x208 clear), then redraw.
MATCH_FUNC(0x4B8160)
void T4A5920Ctl::M_4B8160(int a1, int a2)
{
    FreePicture_4B83D0();
    field_20c = 1;
    shape_214 = (T4A5920Shape*)a1;
    resId_1fc = a2;
    ownsPicture_208 = 0;
    SetRedraw_20(1);
}

// 0x4B81A0 — store the two +0x23C/+0x23D bytes, then redraw.
MATCH_FUNC(0x4B81A0)
void T4A5920Ctl::M_4B81A0(int a1, int a2)
{
    field_23c = (unsigned char)a1;
    field_23d = (unsigned char)a2;
    SetRedraw_20(1);
}

MATCH_FUNC(0x4B81C0)
int TPicturePanel::LoadPicture_4B81C0()
{
    char buf[80];
    FreePicture_4B83D0();
    if (resId_1fc != -1 && *(char*)&fileName_f8 != 0)
    {
        if (sub_5FCC80((char*)&fileName_f8, ".slp") != 0)
        {
            sub_5FCE14(buf, "%s", (char*)&fileName_f8);
            shape_214 = new TShape(buf, resId_1fc);
        }
        else
        {
            sub_5FCE14(buf, "%s.shp", (char*)&fileName_f8);
            shape_214 = new TShape(buf, resId_1fc);
        }
    }
    if (shape_214 == 0 && resId_1fc != -1)
        shape_214 = new TShape("", resId_1fc);
    if (shape_214 == 0)
        return 0;
    if (shape_214->valid_14 != 0)
    {
        field_20c = 1;
        ownsPicture_208 = 1;
        return 1;
    }
    delete shape_214;
    shape_214 = 0;
    sub_5FCE14(buf, "%s.bmp", (char*)&fileName_f8);
    T4B81C0Bitmap* bmp = new T4B81C0Bitmap(buf, -1, 0, 0, 0);
    picture_210 = (C_cluster_4A9AE0*)bmp;
    if (bmp == 0)
        return 0;
    if (bmp->field_00 != 0)
    {
        field_20c = 0;
        ownsPicture_208 = 1;
        return 1;
    }
    delete bmp;
    picture_210 = 0;
    return 0;
}

MATCH_FUNC(0x4B83D0)
void TPicturePanel::FreePicture_4B83D0()
{
    void* p = picture_210;
    if (p != 0)
    {
        if (ownsPicture_208 != 0 && picture_210 != 0)
        {
            picture_210->Destroy_4A9CA0();
            sub_5F90B0(p);
        }
        picture_210 = 0;
    }
    p = shape_214;
    if (p != 0)
    {
        if (ownsPicture_208 != 0 && shape_214 != 0)
        {
            shape_214->Dtor_51EAE0();
            sub_5F90B0(p);
        }
        shape_214 = 0;
    }
    ownsPicture_208 = 0;
}

// 0x4B8440 — show frame a1; with a valid shape resize the control to the
// frame size (0x51EB40) at its current position (slot +0x0C).
MATCH_FUNC(0x4B8440)
void T4A5920Ctl::SetFrame_4B8440(int a1)
{
    int w;
    int h;
    frame_218 = a1;
    if (field_200 && field_20c == 1 && shape_214)
    {
        shape_214->Size_51EB40(a1, &w, &h);
        SetPosSize_0C(x_0c, y_10, w, h);
    }
}

// 0x4B84A0 — animate frames a1..a2 every a3 ms starting at a1: redraw and
// stamp the clock into +0x22C.
MATCH_FUNC(0x4B84A0)
void T4A5920Ctl::M_4B84A0(int a1, int a2, int a3)
{
    field_220 = a1;
    frameCount_224 = a2;
    frame_218 = a1;
    animate_21c = 1;
    frameDelay_228 = a3;
    SetRedraw_20(1);
    lastTick_22c = g_61C3C8();
}

// sub_4B84F0 (VA 0x4B84F0) - member: stores the arg at +0x238 then calls the virtual
// slot 0x20 with the constant 1.
MATCH_FUNC(0x4B84F0)
void TPicturePanel::M_4B84F0(int v)
{
    shape_238 = v;
    SetRedraw_20(1);
}

// 0x4B8510 — tick a picture panel: when the +0x21C gate is set and the elapsed
// time since +0x22C reaches the +0x228 threshold, advance the +0x218 phase
// counter (wrapping at +0x224), drive slot +0x20 with one and stamp the clock
// into +0x22C; then forward the same-object 0x4A1160 update.
MATCH_FUNC(0x4B8510)
void TPicturePanel::Tick_4B8510()
{
    if (animate_21c != 0)
    {
        int t = g_61C3C8();
        unsigned int diff = (unsigned int)(t - lastTick_22c);
        if (diff >= (unsigned int)frameDelay_228)
        {
            int phase = frame_218;
            if (phase == frameCount_224)
                frame_218 = 0;
            else
                frame_218 = phase + 1;
            SetRedraw_20(1);
            lastTick_22c = t;
        }
    }
    M_4A1160();
}

MATCH_FUNC(0x4B8580)
void TPicturePanel::Draw_4B8580()
{
    if (render_area_20 && visible_70 && active_6c)
    {
        BeginDraw_28(0);
        if (ownsPicture_208 && !field_204)
            LoadPicture_4B81C0();
        if (render_area_20->Lock_45FD90("pnl_pic::draw", 1))
        {
            if (field_23c == 0)
            {
                if (shape_238)
                    ((TShape*)shape_238)->Draw_51EFF0(render_area_20, 0, 0, 0, 0);
                else if (parent_40)
                    parent_40->DrawBackground_34(clip_rect_24);
            }
            else if (field_23c == 1)
            {
                render_area_20->FillRect_461490(x_0c, y_10, x_0c + width_14 - 1,
                                          y_10 + height_18 - 1, field_23d);
            }
            if (field_20c == 0)
            {
                if (picture_210)
                    picture_210->Draw_4A9F30(render_area_20,
                        x_0c + field_230, y_10 + field_234, 0, 0);
            }
            else if (field_20c == 1)
            {
                if (shape_214)
                    shape_214->Draw_51EFF0(render_area_20, x_0c + field_230,
                                           y_10 + field_234, frame_218, 0);
            }
            else if (field_20c == 2)
            {
                if (field_240)
                    ((T4B8580Sprite*)field_240)->Draw_525D20(0, frame_218,
                        field_230 + x_0c, y_10 + field_234,
                        field_230 + x_0c, y_10 + field_234, 0, render_area_20, 0);
            }
            render_area_20->Unlock_45FE10("pnl_pic::draw");
        }
        if (ownsPicture_208 && !field_204)
            FreePicture_4B83D0();
        EndDraw_2C();
    }
}
