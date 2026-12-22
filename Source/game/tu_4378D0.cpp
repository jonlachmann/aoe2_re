// tu_4378D0.cpp: TU051 of the original link order (0x4378D0-0x438120), low confidence; name: placeholder.
// Classes: none
// Assembled by Scripts/tu_move.py from Source/game/C_cluster_4378D0.cpp, Source/game/C_cluster_437B50.cpp, Source/ui/C_vt6251E4.cpp; functions in address order (docs/source_layout.md).
// Left in their files (boundary not settled by the evidence): 0x4378D0, 0x437950, 0x437960, 0x437970, 0x437990, 0x4379E0, 0x437A40, 0x437A70, 0x437AA0, 0x437AD0.

// ---- from Source/game/C_cluster_437B50.cpp
// TSessionList — DirectPlay session list (see header).
#include "C_cluster_437B50.hpp"
#include "globals.hpp"
#include "matched_mem.h"

extern void __cdecl sub_4378C0_2(int, char*);
extern void __cdecl sub_4378C0_3(int, char*, int);
extern void __cdecl sub_4378C0_4(int, char*, int, int);
extern void __cdecl sub_4378C0_G(int, char*, G437B50);
extern int Get_42F0A0();
// 0x42F0A0 is called with ecx = comm (thiscall view; the shared definition is
// a free function, so the native build forwards to it).
#include "types/game/V437B50Comm.h"
#ifdef MATCHED_NATIVE
int V437B50Comm::Get_42F0A0() { return ::Get_42F0A0(); }
#endif

struct DPSESSIONDESC2_437B50 {
    unsigned long dwSize;         // +0x00
    unsigned long dwFlags;        // +0x04
    G437B50 guidInstance;         // +0x08
    G437B50 guidApplication;      // +0x18
    unsigned long dwMaxPlayers;   // +0x28
    unsigned long dwCurrentPlayers; // +0x2C
    char* lpszSessionName;        // +0x30
    char* lpszPassword;           // +0x34
    unsigned long dwReserved1;    // +0x38
    unsigned long dwReserved2;    // +0x3C
    unsigned long dwUser1;        // +0x40
    unsigned long dwUser2;        // +0x44
    unsigned long dwUser3;        // +0x48
    unsigned long dwUser4;        // +0x4C
};

class IDirectPlay4_437B50 {
public:
    virtual long __stdcall QueryInterface(void*, void**);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall AddPlayerToGroup(int, int);
    virtual long __stdcall Close();
    virtual long __stdcall CreateGroup(int, int, int, int, int);
    virtual long __stdcall CreatePlayer(int, int, int, int, int, int);
    virtual long __stdcall DeletePlayerFromGroup(int, int);
    virtual long __stdcall DestroyGroup(int);
    virtual long __stdcall DestroyPlayer(int);
    virtual long __stdcall EnumGroupPlayers(int, int, int, int, int);
    virtual long __stdcall EnumGroups(int, int, int, int);
    virtual long __stdcall EnumPlayers(int, int, int, int);
    virtual long __stdcall EnumSessions(DPSESSIONDESC2_437B50* sd, unsigned long timeout,
                                        void* cb, void* ctx, unsigned long flags);
};

// Comm-object call used to decode a lobby-encoded session name.
#include "game/C_global_66451C.hpp"

struct S437B50Comm {
    char pad_00[0x12dc];
    G437B50 guid_12dc;            // +0x12DC
    G437B50 guid_12ec;            // +0x12EC
};

extern TCommunications_Handler* g_comm_handler_665378;
extern IDirectPlay4_437B50* g_66537c;
extern G437B50 g_665380;
extern G437B50 g_665390;

extern int __stdcall Cb_438080(DPSESSIONDESC2_437B50* sd, unsigned long* timeout,
                               unsigned long flags, void* ctx);

// ---- from Source/ui/C_vt6251E4.cpp
#include "ui/C_vt6251E4.hpp"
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

// Callees of the picture setter, matched elsewhere and called on this object.
#include "ui/C_TRIBE_Screen_Options.hpp"
#include "ui/C_pnl_pic.hpp"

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
inline int operator==(const T6251Guid& x, const T6251Guid& y)
{
    return !memcmp(&x, &y, sizeof(T6251Guid));
}
extern T6251Guid g_62e3a8;

class T4EE340Join {
public:
    int M_437C40();
};

extern void __cdecl sub_4378C0(int a1, char* fmt, ...);

#include "gfx/C_vt61F900.hpp"   // the PlayerName dialog (0x44CFC0)

#endif

#include "sim/C_cluster_520CE0.hpp"
extern int (__stdcall *g_61C3C8)();   // timeGetTime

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

// 0x4F0D70 — fill the +0x9E8 service list from the +0x9F8 service table:
// every valid named entry is added; the TCP/IP provider (GUID 0x62E3B8) gets
// string 0x2594 and its index in +0xC18. The entry named like the registry
// "Default Age Of Empires Multiplayer Service" value (else "") is selected.
struct G4F0D70 { unsigned long d[4]; };
#include <string.h>
inline int operator==(const G4F0D70& a, const G4F0D70& b) { return !memcmp(&a, &b, sizeof(G4F0D70)); }

// 0x4B8040 sits after 0x4EB4B0 on purpose: defined earlier in the TU, VC6
// drops the constructor's EH-state stores around its call (0x4EB4B0 breaks).
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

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
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

// ---- functions defined below that earlier ones call
int __stdcall Cb_438080(DPSESSIONDESC2_437B50* sd, unsigned long* timeout, unsigned long flags, void* ctx);

// 0x437B50 — constructor: log, cache the comm object, its IDirectPlay4 and
// its two GUIDs, then clear the list.
// The getter is a thiscall on comm: ecx = comm is a copy hint, not a
// round-robin pick, which puts the GUID copy pointers in ecx/eax.
MATCH_FUNC(0x437B50)
TSessionList* TSessionList::Init_437B50(TCommunications_Handler* comm)
{
    sub_4378C0_2(g_669558, g_str_sessions_created_650ECC);
    g_comm_handler_665378 = comm;
    g_66537c = (IDirectPlay4_437B50*)((V437B50Comm*)comm)->Get_42F0A0();
    g_665390 = ((S437B50Comm*)g_comm_handler_665378)->guid_12dc;
    g_665380 = ((S437B50Comm*)g_comm_handler_665378)->guid_12ec;
    count_0 = 0;
    Clear_437C10();
    return this;
}

// 0x437BF0 — log line only (0x650EE0).
MATCH_FUNC(0x437BF0)
void TSessionList::Log_437BF0()
{
    sub_4378C0_2(g_669558, g_str_sessions_deleted_650EE0);
}

#pragma intrinsic(memset)
MATCH_FUNC(0x437C10)
void TSessionList::Clear_437C10()
{
    sub_4378C0_2(g_669558, g_str_sessions_clear_650EF4);
    count_0 = 0;
    memset(rec, 0, sizeof(rec));
}
#pragma function(memset)
#pragma function(memset)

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
// 0x437C40 — log the join object's +0 word, then return it.
MATCH_FUNC(0x437C40)
int T4EE340Join::M_437C40()
{
    sub_4378C0(g_669558, (char*)0x650f04, *(int*)this);
    return *(int*)this;
}
#endif
#undef APP
#undef SCREENS
#undef APP6251
#undef REG6251
#undef APP340
#undef CTL340
#undef REG340

MATCH_FUNC(0x437C60)
R437B50* TSessionList::Get_437C60(int i)
{
    if (i < 0 || i > count_0)
        return 0;
    R437B50* r = &rec[i];
    sub_4378C0_4(g_669558, g_str_sessions_namereq_d_s_650F1C, i, (int)r);
    return r;
}

// 0x437CA0 / 0x437CC0 / 0x437CE0 — record i's +0x200, +0x204 and the
// +0x228 text.
MATCH_FUNC(0x437CA0)
int TSessionList::Get200_437CA0(int i)
{
    return rec[i].field_200;
}

MATCH_FUNC(0x437CC0)
int TSessionList::Get204_437CC0(int i)
{
    return rec[i].field_204;
}

MATCH_FUNC(0x437CE0)
char* TSessionList::Text_437CE0(int i)
{
    return rec[i].text_228;
}

MATCH_FUNC(0x437D00)
G437B50* TSessionList::GetInst_437D00(int i)
{
    if (i < 0 || i > count_0)
        return 0;
    G437B50* g = &rec[i].inst_218;
    sub_4378C0_G(g_669558, g_str_sessions_get_guid_guid_data1_650F38, *g);
    return g;
}

MATCH_FUNC(0x437D60)
int TSessionList::Inc_437D60()
{
    sub_4378C0_3(g_669558, g_str_count_d_650F5C, ++count_0);
    return count_0;
}

MATCH_FUNC(0x437D90)
int TSessionList::Add_437D90(G437B50 inst, G437B50 app, int max, int cur,
                                 char* name, char* password,
                                 int u1, int u2, int u3, int u4)
{
    char buf[100];
    sub_4378C0_4(g_669558, g_str_add_session_d_s_650F8C, count_0, (int)name);
    sub_4378C0_4(g_669558, g_str_players_current_max_d_d_650F68, max, cur);
    rec[count_0].app_208 = app;
    rec[count_0].inst_218 = inst;
    rec[count_0].max_254 = max;
    rec[count_0].cur_250 = cur;
    rec[count_0].user_258 = u1;
    rec[count_0].user_258 = u2;
    rec[count_0].user_258 = u3;
    rec[count_0].user_258 = u4;
    if (name)
        strcpy(rec[count_0].name_0, name);
    if (password)
        strcpy(rec[count_0].password_ff, password);
    if (rec[count_0].name_0[0] == 3 && rec[count_0].name_0[1] == 2)
    {
        (g_comm_handler_665378)->M_42E120(name, rec[count_0].text_228,
                                       &rec[count_0].field_204, buf);
        rec[count_0].field_200 = 1;
        strcpy(rec[count_0].name_0, buf);
    }
    Inc_437D60();
    return 1;
}

#pragma intrinsic(memset)
MATCH_FUNC(0x437FD0)
void TSessionList::Enum_437FD0(int all, int fast)
{
    DPSESSIONDESC2_437B50 sd;
    Clear_437C10();
    memset(&sd, 0, sizeof(sd));
    sd.dwSize = 0x50;
    sd.guidApplication = g_665380;
    unsigned long timeout = fast ? 500 : 4000;
    sub_4378C0_2(g_669558, g_str_sessions_enumerate_available_650FA8);
    unsigned long fl = 1;
    if (!all)
        fl = 0x11;
    g_66537c->EnumSessions(&sd, timeout, (void*)Cb_438080, this, fl);
}
#pragma function(memset)
#pragma function(memset)

MATCH_FUNC(0x438080)
int __stdcall Cb_438080(DPSESSIONDESC2_437B50* sd, unsigned long* timeout,
                        unsigned long flags, void* ctx)
{
    if (flags & 1)
        return 0;
    sub_4378C0_3(g_669558, g_str_session_s_650FD0, (int)sd->lpszSessionName);
    ((TSessionList*)ctx)->Add_437D90(sd->guidInstance, sd->guidApplication,
        sd->dwMaxPlayers, sd->dwCurrentPlayers, sd->lpszSessionName,
        sd->lpszPassword, sd->dwUser1, sd->dwUser2, sd->dwUser3, sd->dwUser4);
    return 1;
}
