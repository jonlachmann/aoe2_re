#include "C_vt6251E4.hpp"
#include "globals.hpp"
#include "matched_mem.h"

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
extern void __cdecl Free_5F90B0(void* p);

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
extern "C" __declspec(dllimport) long __stdcall RegCreateKeyExA(HKEY_ key, const char* sub,
    unsigned long res, char* cls, unsigned long opt, unsigned long sam, void* sa,
    HKEY_* out, unsigned long* disp);
extern "C" __declspec(dllimport) long __stdcall RegQueryValueExA(HKEY_ key, const char* name,
    unsigned long* res, unsigned long* type, unsigned char* data, unsigned long* cb);
extern "C" __declspec(dllimport) long __stdcall RegCloseKey(HKEY_ key);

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

extern void __cdecl sub_5F90B0(void* p);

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
class T4EE340Svcs {
public:
    T6251Guid M_4379E0(int i);
};

// 0x4379E0 — copy the 0x10-byte guid of row i (stride 0x60) from this+0x50;
// out-of-range indexes return row 0's guid (struct return, ret 8).
MATCH_FUNC(0x4379E0)
T6251Guid T4EE340Svcs::M_4379E0(int i)
{
    if (i >= 0 && i <= *(int*)((char*)this + 0x2580))
        return *(T6251Guid*)*(int*)((char*)this + 0x50 + i * 0x60);
    return *(T6251Guid*)*(int*)((char*)this + 0x50);
}

extern void __cdecl sub_4378C0(int a1, char* fmt, ...);

#include "gfx/C_vt61F900.hpp"   // the PlayerName dialog (0x44CFC0)

#endif

// 0x4EDC50 — tail-call forwarder to 0x4B9BA0.
extern void sub_4B9BA0();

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
extern double __cdecl CpuSpeed_4BD830();

#endif

// 0x4EEC90 — mode 7 (options) sub-panel: title 0x2522, hide the other
// sub-panel controls, set the scroll-speed / sound / music sliders from the
// game settings, attach the help strings, refresh the player list
// (0x4EF0D0) and link the five-control tab ring.
#include "ui/C_cluster_4B8B20.hpp"
#include "ui/C_vt621F6C_views.hpp"

// 0x4EEFC0 — mode 9 sub-panel: hide the title/+0x9A0/+0x8F4, show +0x8D0,
// probe the +0xB07 path, then lay out the single button +0x854 (string
// 0x2545, id 0x795E) as the only tab stop and redraw.
extern "C" long __cdecl sub_5FEB15(const char* spec, void* fd);   // _findfirst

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
struct T4EF220Find {
    unsigned attrib;
    long time_create;
    long time_access;
    long time_write;
    unsigned long size;
    char name[260];               // +0x14
};
extern "C" long __cdecl _findfirst(const char* spec, T4EF220Find* fd);
extern "C" int __cdecl _findnext(long h, T4EF220Find* fd);
typedef int (__cdecl* Sprintf4EF220)(char* dst, const char* fmt, char* a1);
extern "C" int __cdecl sub_5FCE14_sprintf(char* buf, const char* fmt, ...);

#include "sim/C_cluster_5B4530.hpp"   // folded: T4EF220App

static inline int Usable_4EF220(T6251Ctl* c)
{
    return c->active_6c && !c->f_2c8;
}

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
extern "C" __declspec(dllimport) unsigned int __stdcall WinExec(const char* cmd, unsigned int show);
extern "C" __declspec(dllimport) long __stdcall CoCreateGuid(T6251Guid* guid);
extern "C" __declspec(dllimport) void* __stdcall FindWindowA(const char* cls, const char* name);
extern "C" __declspec(dllimport) long __stdcall SendMessageA(void* wnd, unsigned int msg,
    unsigned int wp, long lp);
typedef int (__cdecl* Sprintf4F0480)(char* dst, const char* fmt, char* a1);
extern "C" int __cdecl sub_5FCE14_sprintf(char* buf, const char* fmt, ...);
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

// 0x4BD7E0 — read the time-stamp counter into *out (cdecl). Inline-asm
// rdtsc into two locals, then rebuild the 64-bit value as (hi << 32) | lo.
MATCH_FUNC(0x4BD7E0)
void __cdecl ReadTsc_4BD7E0(__int64* out)
{
#ifdef MATCHED_NATIVE
    *out = (__int64)__builtin_readcyclecounter();
#else
    unsigned long lo;
    unsigned long hi;
    __asm {
        rdtsc
        mov lo, eax
        mov hi, edx
    }
    *out = hi;
    *out = *out << 32;
    *out |= lo;
#endif
}

// 0x4BD830 — CPU speed estimate (cdecl, returns double). Cached in 0x73FAC0
// once 0x73FAC8 is set and the value is positive. Otherwise show the wait
// cursor, raise the process/thread to realtime/time-critical, sample the TSC
// (0x4BD7E0) around a 5 s semaphore wait, restore priorities, and store
// ticks * 2e-7.
extern "C" __declspec(dllimport) void* __stdcall LoadCursorA(void* inst, const char* name);
extern "C" __declspec(dllimport) void* __stdcall SetCursor(void* cursor);
extern "C" __declspec(dllimport) void* __stdcall GetCurrentThread();
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* sa, long init, long max,
                                                                   const char* name);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* h, unsigned long ms);
extern "C" __declspec(dllimport) int __stdcall GetThreadPriority(void* thread);
extern "C" __declspec(dllimport) unsigned long __stdcall GetPriorityClass(void* process);
extern "C" __declspec(dllimport) int __stdcall SetPriorityClass(void* process, unsigned long cls);
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void* thread, int prio);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* h, long n, long* prev);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* h);

extern void __cdecl ReadTsc_4BD7E0(__int64* out);
extern double g_73fac0;
extern char g_73fac8;

MATCH_FUNC(0x4BD830)
double __cdecl CpuSpeed_4BD830()
{
    if (g_73fac8 && g_73fac0 > 0.0)
        return g_73fac0;
    void* old = SetCursor(LoadCursorA(0, (const char*)0x7f02));
    void* thread = GetCurrentThread();
    void* process = GetCurrentProcess();
    void* sem = CreateSemaphoreA(0, 1, 1, 0);
    WaitForSingleObject(sem, 1000);
    int prio = GetThreadPriority(thread);
    unsigned long cls = GetPriorityClass(process);
    SetPriorityClass(process, 0x100);
    SetThreadPriority(thread, 15);
    __int64 t0;
    __int64 t1;
    ReadTsc_4BD7E0(&t0);
    WaitForSingleObject(sem, 5000);
    ReadTsc_4BD7E0(&t1);
    SetPriorityClass(process, cls);
    SetThreadPriority(thread, prio);
    ReleaseSemaphore(sem, 0, 0);
    CloseHandle(sem);
    g_73fac8 = 1;
    g_73fac0 = (double)(t1 - t0) * 0.0000002;
    SetCursor(old);
    return g_73fac0;
}

// 0x4F2350 — two chained helper calls.
extern void __cdecl sub_4EE2D0();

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
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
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
extern void __cdecl sub_4EE210();
