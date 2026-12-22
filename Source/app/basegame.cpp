// basegame.cpp: TU040 of the original link order (0x41B760-0x422460), low confidence; name: stem.
// Classes: vt:0x61DF78 nv:0x41CC10 nv:0x41F470 nv:0x421430 nv:0x421880; basegame (RGE_Base_Game in Genie naming; the binary only has the scope "basegame
// Assembled by Scripts/tu_move.py from Source/app/C_cluster_41F470.cpp, Source/app/C_cluster_48B300_member_1E8.cpp, Source/app/C_vt61DF78.cpp, Source/game/C_cluster_421430.cpp, Source/game/C_cluster_421820.cpp, Source/game/C_cluster_421880.cpp, Source/sim/C_vt62C1E0.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/sim/C_vt62C1E0.cpp
#include "sim/C_vt62C1E0.hpp"
#include "crt/crt_callees.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "gfx/T464FD0.hpp"   // player-profile list (app +0x1C)
#include "sim/C_vt627428.hpp"   // downcasts of folded views
#include "engine-late/C_vt62C9CC.hpp"
#include "app/C_vt61DF78.hpp"
#include <new>
#include <string.h>
#include "Function.hpp"
#include "matched_mem.h"
#include "engine-late/C_vt62D238.hpp"
#include "sim/T5BB.hpp"

extern unsigned char g_75fdc4;

extern int g_66459C;

// Menu-idle tick 0x5BB2D0 (vtable slot +0xD0) dependencies.
#include "ui/S50GetBulk.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "sim/C_cluster_520CE0.hpp"
#include "ui/S4FFDE0.hpp"   // S4FFDE0 / S4FFE00 (screen text forwarders)
#include "game/S42D490.hpp"
#include "game/C_cluster_42A9F0.hpp"
// 0x48F970 (return +0x04) is COMDAT-folded; not a RGE_Action_Object view here.
#include "app/S48F970Get.hpp"
#include "crt/win32_imports.hpp"

#ifdef MATCHED_NATIVE
extern "C" int g_cvt_idle_hits;   // defined in Source/sim/C_vt62C1E0.cpp
#endif

// 0x421DB0 — sum the three per-player totals (player 0x4AC180) over the world.
#include "types/ui/C_cluster_4AC180.h"

// 0x5B2D00 — slot +0x14 override: switch the viewed player. Recount the
// player's type-0x50 units by their +0x1EE id into the seven +0x1C68 counters
// (stamping +0x1C70 with timeGetTime), push the flags to the 0x75FC5C panel
// (0x5A72E0) and tell the game screen the old / new player (0x4DF230).
#ifndef MATCHED_NATIVE
#include "ui/C_vt621200.hpp"   // folded: T5B2D00Master
class T5B2D00Panel { public: void SetRowFlag_5A72E0(int k, int on); };
extern T5B2D00Panel* g_75fc5c;
#endif

// 0x62C1E0 accessors (the TRIBE game object).
#include "sim/C_vt62C1E0.hpp"

// 0x5B4520 — call the global object method with argument 1.
#include "ui/C_cluster_49F630.hpp"   // the panel system g_panel_system_66ea48

#include "sim/C_vt62C1E0.hpp"

// 0x5B5360 — game over: leave the session (0x5BC8A0), clear the eight
// player records, and for a won campaign scenario note whether it was the
// last one (profile 0x464D90/0x464DB0/0x464F00). Then end the world
// (+0xCC) and show the follow-up screen (0x5B50D0 id 1..4), or chain into
// the +0x1254 next scenario ("%s.scn" through 0x5BA080).
#ifndef MATCHED_NATIVE
typedef int (__cdecl* Fn5B5360Sprintf)(char*, const char*, char*);
#endif

// 0x5B55A0 — restart: back to "Blank Screen", drop the game/status/combat
// screens, end the world (+0xCC) and restore the eight comm player types
// (+0x1ABC). A saved game reloads <+0x18B4>.gam (else .mgl), otherwise the
// game restarts through 0x5B7BC0 (with the +0x4C speed swapped into +0x44).
// On failure the main menu, with string 0x961 as a message.
#ifndef MATCHED_NATIVE
#include "ui/C_vt622060.hpp"
#endif

// 0x5B5740 — show progress string 0x44D, drop the world, build a fresh one
// (+0xC8) and test-load it by name (+0xC0 with cfg +0x1F8 / +0xF3), then
// delete it again; 1 when the load worked.

// 0x5B5860 — save the game as <name> (multiplayer modes 4..7 only): progress
// string 0x453, world slot +0xF0 with the +0xB44 flag cleared; on success
// remember <name> minus its 4-char extension (0x5B2EA0) and go back to the
// "Game Screen".
#ifndef MATCHED_NATIVE
extern int g_6539ac;

// 0x5B59C0 — save the game through world slot +0xFC (modes 4..7 only):
// progress string 0x450, mark every non-gaia player (0x4CE590), then back
// to the "Game Screen".
#include "ui/S4CGetBulk.hpp"
#endif

#define U_5B5AB0(o) (*(unsigned long*)((char*)this + (o)))
#undef U_5B5AB0

// 0x5B5C70 — the name string of entry `i` of the world's +0x1F4 table
// (0x58FF79 gives its string id); 0 without a world or table.
#include "sim/C_cluster_58F260.hpp"

#include "ui/C_vt622368.hpp"   // folded: P6203EC, S537C90Owner, T4080A0Owner, T435170Owner, T53E9B0Player, T5415A0Player, T542B80Player, T5A9C40Plr, T5CE6E0Player, T5E9D50Player, TAchDrawPl, Own532F10, P54CDE0, T585C50Owner, T5B5CB0Player, T5BEC70Player, T5CA230Player, T408370Owner, P416100

// 0x5B5D00 — slot +0x40 override (Notify_40): game event notifications for
// the in-game screen. Per message: a beep (0x4222C0), a text built from the
// string table into the chat/status box (0x4DCB10 / 0x4DF960), map pings
// (0x5C3260), chat-log lines when +0xB48 is set (0x422A80 on 0x664524),
// the +0x44 message slot for the plain ones, and the per-player +0x11C
// notify / +0xA4 calls for diplomacy and wonder events.
#ifndef MATCHED_NATIVE
// local view kept: the player (ui/C_vt622368.hpp) and unit (app/C_vt61CE24.hpp)
// headers keep raw guest vptrs or disagreeing field types; these slot calls
// need small vtable views (same pattern as T5B2D00* / T5B9DF0* in this TU).
#define V4_5B5D00(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3();
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
class T5B5D00Player;
#include "sim/C_vt627094.hpp"   // folded: T5B5D00Obj
class T5B5D00List {
public:
    char pad_00[4];
    RGE_Static_Object** items_4;         // +0x04
    int count_8;                  // +0x08
};
class T5B5D00Player {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14();
    virtual int M_18(int player); // +0x18
    virtual void v1c();
    V4_5B5D00(h) V4_5B5D00(i) V4_5B5D00(j) V4_5B5D00(k) V4_5B5D00(l) V4_5B5D00(m) V4_5B5D00(n)
    V4_5B5D00(o) virtual void va0();
    virtual void M_A4(int kind, float x, float y, float z, int a5);   // +0xA4
    virtual void va8(); virtual void vac();
    V4_5B5D00(q) V4_5B5D00(r) V4_5B5D00(s) V4_5B5D00(t) V4_5B5D00(u) V4_5B5D00(v)
    virtual void v110(); virtual void v114(); virtual void v118();
    virtual void Notify_11C(int a, int b, int msg, int c, int d, int e);  // +0x11C
    char pad_04[0x78 - 4];
    T5B5D00List* list_78;         // +0x78
    T5B5D00List* list_7c;         // +0x7C
    char pad_80[0x98 - 0x80];
    char* name_98;                // +0x98
    int id_9c;                    // +0x9C
    char pad_a0[0xa2 - 0xa0];
    unsigned char state_a2;       // +0xA2
    char pad_a3[0x154 - 0xa3];
    unsigned char b154;           // +0x154
    char M_4AD440(int id);
};
#undef V4_5B5D00
class T5B5D00Map { public: void AddPing_5C3260(RGE_Static_Object* o, int notify); };
class T5B5D00Scr {
public:
    char pad_00[0x1068];
    T5B5D00Map* map_1068;         // +0x1068
    void Sound_4DCB10(char* text, int a2);
    void TrackSelected_4DF6B0();
    void SetStatusText_4DF960(int a, char* text, unsigned char c, unsigned char d);
    void FillScores_4E0110();
    void RefreshResource_4E1850(int res);
    void Set_4E8290(int a, unsigned char b);
};
class T5B5D00Set { public: int field_0; int count_4; };
class T5B5D00Comm {
public:
    char pad_00[0x1610];
    T5B5D00Set* field_1610;       // +0x1610
    int GetMe_42D470();
    char* PlayerName_42DB70(int player);
};
#include "game/C_cluster_422A40.hpp"   // folded: T422A80, T422D70, T42A6E0Log, T5B5D00Log, T62AAE0XCfg
extern int g_75fe04[9];
extern unsigned char g_75fdf8[9], g_75fdec[9], g_75fde0[9];
extern unsigned char g_65e3c7;
extern unsigned char g_772224;
#define PL_5B5D00(i) (((T5B5D00Player**)world_41C->players_4c)[i])
#define SCR_5B5D00 ((T5B5D00Scr*)screen_game_149c)
#define COMM_5B5D00 ((T5B5D00Comm*)g_comm_handler_664520)
#define LOG_5B5D00 g_chat_log_664524
#undef PL_5B5D00
#undef SCR_5B5D00
#undef COMM_5B5D00
#undef LOG_5B5D00
#endif

// Per-player accessors on the game object (callers pass ecx = g_game_6645c4).
// Not the 0x62C47C tables object.

// sub_5BB060 (VA 0x5BB060) - member: pointer to entry index of a 31-byte
// table starting at +0x10a8.

// 0x5BC320 — slot +0x13C override: with a +0x1B0 comm object, 0x5BC8A0 and
// back to mode 0.

// 0x5BC350 — string 0x47E (current player resigned, +0xA2 == 1) or 0x47F
// into the shared 0x75FCC4 buffer.
extern char g_75fcc4[0x100];
#include "ui/C_vt622368.hpp"   // folded: T5B7D90Player, T5BC350Player, T5B9DF0Player

// 0x5BC3A0 — pick a random unused name index for a civ: string
// 0x111C + 20*civ holds the name count; the +0x1AE5 [civ][20] byte table
// marks used ones (40 random tries, then the first free one).

// 0x5BC480 — subclassed video window proc: hide the cursor on mouse move,
// end the video on a click, else chain to the saved +0x1468 WndProc.

extern int g_65C928;
extern int g_65C92C;
extern int g_65B480;
extern int g_65B484;
extern char g_65B488;
extern char g_65BED8;
extern char g_659FE0;
extern char g_65AA30;

// 0x5BC550 — start the video: "Blank Screen", 0x41F920, remember the palette;
// in full-screen mode hide the cursor, save the display size and switch to
// 640x480 / 800x600 (16 bpp, else 8 bpp; "8BITVIDEO" forces 8 bpp), noting
// whether the mode changed (+0x147C) and the double-size flag (+0x1478 /
// +0x1480). Logs the result, state 1, slot +0xB8, +0x1474 = 1.
#ifndef MATCHED_NATIVE
#include "ui/C_mouseptr.hpp"
#include "gfx/C_cluster_45DF20.hpp"
extern int g_669558;
typedef void (__cdecl *Fn5BC550Log)(int h, char* fmt, int a, int b);
#define DRAW_5BC550 ((TDrawSystem*)drawSystem_68)
#undef DRAW_5BC550
#endif

// 0x5BC7C0 — end the video: restore the saved display mode (+0x1484/+0x1488,
// 8 bpp) if it was switched, clear the primary, reapply the saved palette,
// repaint, state 2, slot +0xBC, the arrow cursor, 0x41F8B0; clear +0x1474.
#ifndef MATCHED_NATIVE
#include "gfx/C_cluster_45DF20.hpp"
#include "gfx/C_cluster_45F5C0.hpp"
#endif

#include "ui/C_cluster_49F630.hpp"   // the panel system g_panel_system_66ea48
// 0x5BC8A0 — leave a multiplayer game: in game modes 4..7 save the world when
// the comm object asks (0x42DBB0 -> 0x5CD6B0), say goodbye (0x42A9F0), show
// string 0x4C0 and pump the comm object (0x4271C0) until the world reaches
// state 1, nobody is left (0x42AF40, checked every 500 ms) or 15 s pass;
// then 0x425490 and 0x42D020(5). Without the +0x9AA flag only 0x425490.
extern int g_75ff38;
// The pump loop is `while (1)` with a top test and `continue` back edges (a
// `while (cond)` loop gets rotated).

#include "sim/C_vt62C1E0.hpp"

#include "sim/S5BSetBulk.hpp"

// 0x5BCAD0 — hotkey text for virtual key `key` with the modifier prefixes
// ("Ctrl-" etc. from GetKeyNameText, else strings 0x4CF4..0x4CF6) into the
// static 0x75FC60 buffer: the key's own name from GetKeyNameText (extended
// bit for the cursor block / numpad divide), else string `id` from the key
// table (always for F1..F24 and 0xFB..0xFF, or when 0x65D3E4 is set), else
// the digit/letter itself. Returns the buffer ("" for unknown keys).
#ifndef MATCHED_NATIVE
extern int g_65d3e4;
extern char g_75fc60[];
extern char g_662be0[];
#endif // !MATCHED_NATIVE

#ifdef MATCHED_NATIVE
extern "C" int g_cvt_ctor41_hits;   // defined in Source/sim/C_vt62C1E0.cpp
extern "C" int g_cvt_ctor5b_hits;   // defined in Source/sim/C_vt62C1E0.cpp
extern "C" int g_cvt_5b17d0_hits;   // defined in Source/sim/C_vt62C1E0.cpp
extern "C" void* cv_config_ptr;   // defined in Source/sim/C_vt62C1E0.cpp
extern "C" int g_cvt_dc10_status;   // defined in Source/sim/C_vt62C1E0.cpp
extern "C" int g_cvt_slot18_hits;   // defined in Source/sim/C_vt62C1E0.cpp
extern "C" int g_cvt_slot24_hits;   // defined in Source/sim/C_vt62C1E0.cpp
extern "C" int g_cvt_slot00_hits;   // defined in Source/sim/C_vt62C1E0.cpp
#endif
extern int g_669558;                   // 0x669558 logger handle (receives the 0x41DC80 object)

// 0x41B700 — copy a string while expanding each 0x41..0x5F byte through the
// 0x64D3F4 word table until the destination count reaches the limit.
extern int g_64d3f4[];

// Raw 32-bit-layout field access: the guest object is described by its
// 32-bit offsets, so these bodies address it by offset (the class's typed
// void* fields would shift on the 64-bit host build).
#define CV_I32(o) (*(int*)((char*)this + (o)))
#define CV_U16(o) (*(unsigned short*)((char*)this + (o)))
#define CV_U8(o) (*(unsigned char*)((char*)this + (o)))
#define CV_PTR(o) (*(char**)((char*)this + (o)))
#ifdef MATCHED_NATIVE
extern "C" void* cv_regctx;            // native registry context (+0x1D4), C_vt61DF78.cpp
#define CV_CFG() ((char*)cv_config_ptr)
#define CV_REGCTX() ((TRegistry*)cv_regctx)
#else
#define CV_CFG() (*(char**)((char*)this + 0x24))
#define CV_REGCTX() (this->registry_1D4)
#endif

// Callees of 0x41B760/0x5B0EC0/0x5B17D0 that are byte-verified members of
// local classes in other TUs (same class names, so the symbols resolve).
#include "ui/C_cluster_4BDE90.hpp"
#include "game/S4320E0.hpp"
// Unresolved callees (lifted only).
#include "types/ui/C_cluster_4A5CE0.h"

extern int g_664514, g_664518, g_66452c;
extern int g_64d4c0, g_75ff18, g_6645b0, g_6645b4, g_75fddc, g_75fdd8, g_75fdd4, g_75fdd0;
extern unsigned char g_75ff35;
extern int g_75fe04[9];
extern unsigned char g_75fdf8[9], g_75fdec[9], g_75fde0[9];
extern int g_75ff44, g_65d3e4, g_664538;

#ifdef _MSC_VER
#pragma intrinsic(memset, strcpy)     // these bodies inline memset/strcpy
#endif

#ifdef MATCHED_NATIVE
#else
#endif

// 0x5B1190 — TRIBE_Game destructor: save the two registry toggles
// ("Advanced Buttons" +0x1C8C, "One Click Garrisoning" +0x1C90), destroy the
// +0x204 and 0x75FDD0 windows, unregister every screen/dialog panel, drop the
// five DRS archives and the +0x10A4 object, then the base dtor 0x41C330.
// Written as a real C++ dtor of a view whose base dtor is the external
// 0x41C330 so VC6 emits the EH frame (state 0 = base subobject).

// 0x5B1560 — unregister every dialog/screen panel from the 0x66EA48 panel
// list (0x49F960 by name); a1 also drops the game screens and clears +0x149C.
// Guest-only (guest panel list); native keeps the lifted/stub resolution.
#ifndef MATCHED_NATIVE
#define PANELS_5B1560 (&g_panel_system_66ea48)
#undef PANELS_5B1560
#endif // !MATCHED_NATIVE

// 0x539A60's class (body in sim/C_vt627D48.cpp); the base's non-trivial
// destructor keeps the `new` EH frame below.
#include "sim/C_539A60.hpp"

// 0x5BB840 — slot +0x104 override: in video mode 1 repaint the MCI window
// (0x476) unless +0x1480 is set and swallow the call; else the base 0x420E40.

// 0x5B0EC0 — derived (vtable 0x62C1E0) constructor. Written as a real C++
// constructor so VC6 emits the EH frame: the base subobject (inline ctor ->
// 0x41B760, out-of-line non-trivial dtor) is "constructed" state 0. Member
// stores, the literal vtable store, the 0x5BAxxx/0x5BBxxx setters, the nine
// 0x75FExx globals, the +0x1AB8 loop (rep stosd), 0x421B90(4), 0x5BC460 and
// 0x5B17D0 when the flag is set. The base dtor here is an empty stand-in for
// the unwind path only (the original's ~TApp is not reconstructed).
class CvAppBase {
public:
    CvAppBase(void* parent, int flag) { ((TRIBE_Game*)this)->M_41B760(parent, flag); }
    ~CvAppBase();
};
class CvApp_5B0EC0 : public CvAppBase {
public:
    CvApp_5B0EC0(void* parent, int flag);
};

#ifdef _MSC_VER
#pragma function(memset, strcpy)
#endif

// 0x5B1EB0 (slot +0xA8) — the derived override of 0x41E5D0 (RGE_Base_Game):
// seed +0x88 to 0x31, allocate the 0x31*4 sound table through 0x5F8FF0 at
// +0x8C, zero it, `new` the 49 0x20-byte sound entries (0x520720 init with
// the +0x80 sound system, the .wav name and the string id), then run 0x5207B0
// (0,-1,0) on the first three entries. The cached `arr` local in the last
// loop is what gives the original's [edi+eax] operand order. Natively
// unreachable: slot 42 of the host vtable replica (s_vt62 above) stays
// vt62_trap, and the 32-bit +0x8C table would truncate host pointers.
#include "sim/C_cluster_520720.hpp"
#include "sim/C_cluster_5207B0.hpp"
class T5B1EB0Sound {
public:
    char pad_00[0x20];             // 0x20 entry, initialized by 0x520720
    T5B1EB0Sound(int a1, const char* a2, int a3);
};

#define SND_5B1EB0(slot, name, id) \
    { T5B1EB0Sound* p = new T5B1EB0Sound(((int)this->soundSystem_80), name, id); \
      ((int*)(size_t)sounds_8C)[slot] = (int)(size_t)p; }

#undef SND_5B1EB0

// 0x5B4590 — start multimedia screen / video `name` (id -> +0x1464). Closes
// any open MCI window (same sequence as 0x5B4B10). With a game-start pending
// (0x5B4540) it signals vtable +0x0C(2) and, if no 0x75FF3C multimedia
// screen exists yet, builds one (0x501120 "intro" for the 8/1 first run,
// else 0x500940(a, b, flag)) and shows "Multimedia Screen" / "Custom
// Multimedia Screen". Otherwise it locates <cfg+0x1671><name>.avi (or
// <CDPath>game\avi\<name>.avi), creates an MCIWnd child (style 0x50001F0A),
// subclasses it with 0x5B4AE0, centres it (DirectDraw surface size in
// full-screen mode, cfg +0x8E4/+0x8E8 otherwise; doubled when +0x1478),
// repaints and plays (MCI_PLAY 0x806). Any failure ends the video via
// 0x5B4B10(1) and returns 0.
// Guest-only (Win32 IAT, guest globals/screens).
#ifndef MATCHED_NATIVE
class T5B4B10Obj;
extern T5B4B10Obj* g_75ff3c;
extern int g_75ff40;
extern int g_75ff44;
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_
class T5B4590View { public: void Clear_45E8F0(); void SetPalette_45F5C0(int a1); };   // [this+0x68]
#define PANELS_5B4590 (&g_panel_system_66ea48)
#define VIEW_5B4590 (((T5B4590View *)this->drawSystem_68))

#undef PANELS_5B4590
#undef VIEW_5B4590

#endif // !MATCHED_NATIVE

// 0x5B4B10 — end-of-video / next-screen dispatcher. Closes the MCI window at
// +0x1460 (MCIWNDM_GETMODE 0x46A; MCI_STOP 0x808 unless "stopped"; WM_CLOSE),
// repaints, then either (game-start pending, 0x5B4540) tears down the 0x75FF3C
// object and picks the next screen, or switches on the finished video id taken
// from +0x1464 (reset to -1): 0 eslogo -> 1, 1 age2 -> 10, 3/4/6/8/9 open the
// mission / achievements / aftermath / game-mission / campaign screens.
// SendMessageA/InvalidateRect are real dllimports (VC6 caches the SendMessageA
// IAT slot in ebp). Case 3's failure path must `break` (not return) so VC6
// keeps the early 0x5B9430 copy; case 6 duplicates the panel call per branch
// so the two `new` sites share the test+ctor tail.
// Guest-only (Win32 IAT, guest globals/screens): the native build keeps the
// weak no-op stub for Hook_5B4B10 from Scripts/matched_stubs.cpp.
#ifndef MATCHED_NATIVE
class T5B4B10Obj { public: virtual ~T5B4B10Obj(); };                     // *0x75FF3C
#define PANELS_5B4B10 (&g_panel_system_66ea48)

#undef PANELS_5B4B10
#endif // !MATCHED_NATIVE

// 0x5B50D0 — open the scenario-editor screens. Ends any video (+0x1474 ->
// 0x5BC7C0), shows "Blank Screen", drops the dialog panels (0x5B1560(1)) and
// the four editor panels, runs 0x421F40, then builds the screen for a1:
// 1 editor menu (0x4EB4B0), 2 by 0x5BCA00 mode (1 open 0x4E8620, 3 "King
// Scenarios" 0x4E91A0, else 0x4D53F0), 4 "King Scenarios", 3 open, default
// editor menu. A failed screen (+0xDC set) is deleted; otherwise its panel is
// shown, vtable +0x0C(2) signalled and the pending +0x664538 message posted.
// Guest-only (guest panel list / screens).
#ifndef MATCHED_NATIVE
#define PANELS_5B50D0 (&g_panel_system_66ea48)
#define PANELREM_5B50D0 (&g_panel_system_66ea48)

#undef PANELS_5B50D0
#undef PANELREM_5B50D0
#endif // !MATCHED_NATIVE

// 0x5B7B60 — slot +0x44 override: a message for the current player beeps
// (0x4222C0 id 3) and goes to the game screen's chat box (0x4DF960) in the
// 0x65E3C7 / 0x772224 colours.

// 0x5B7BC0 — start a game: pick the scr2/scr3 background (+ string base) from
// option +0x9A9, stop sounds, show "Blank Screen", drop "Status Screen", run
// the 0x5B4420 progress text, create the world (0x5B57F0) if needed and start
// it (0x5B88C0). a1 != 0 continues into 0x5B9430; else the multimedia screen
// 3 with the world's +0x6C name. Returns 0 on failure.
#ifndef MATCHED_NATIVE
extern unsigned char g_75ff34;
extern int g_75ff38;
#endif // !MATCHED_NATIVE

// 0x5B7D90 — load the saved game <name> as a restored multiplayer game: like
// 0x5B84F0 (status text, end a running game, create the world, world +0xE4
// mode 5), then reset the 9 player-slot tables, refill the human/computer
// slot owners from the comm object and give each world player without a slot
// the first free one (named after the player; AI players flagged in +0x1095).
// Starts through 0x5B9430. Failure goes back to the previous screen.
#ifndef MATCHED_NATIVE
#include "types/game/C_cluster_42E2F0.h"   // folded: T5B7D90Comm, T5B88C0Slots
extern int g_64d4c8;
extern int g_6645b0, g_6645b4;
extern unsigned char g_75ff35;
#endif // !MATCHED_NATIVE

// 0x5B81B0 — start the scenario <name> (copied into +0x1254): drop the
// "Scenario Editor Screen", set state 0; in campaign-test mode hand the
// 0x64D4C0 flag over to 0x65D3F8. Try 0x5B8260, then 0x5BA080, then the
// scenario editor menu (0x5B50D0); if all fail, 0x41F5F0.
#ifndef MATCHED_NATIVE
extern int g_65d3f8;
#endif // !MATCHED_NATIVE

// 0x5B8260 — start a single-player scenario <name>.scn: reset the game
// options (scenario mode, no cheats, speed 0x4B, ...), read the scenario's
// player table (0x41CB00): each active slot gets the next player number,
// its civ and default team; the first human slot is swapped into player 0.
// Then the comm slots (1 = human, 2..n = computer, rest closed) and 0x5B7BC0.
#ifndef MATCHED_NATIVE
#include "game/C_cluster_423AC0.hpp"
typedef int (__cdecl* Fn5B8260Sprintf)(char*, const char*, char*);

#endif // !MATCHED_NATIVE

// 0x5B8800 — quit the running game: stop the scenario sound, leave the
// session (0x5BC8A0); with a +0x1254 next scenario chain into it (0x5B5360),
// else from a game mode (3..6) restore the display and play the scenario's
// closing video (+0x6C object +0x164C for a human player, else +0x172C).
#include "types/ui/C_cluster_498AD0.h"

// 0x5B88C0 — game start: resets the per-player tables, fills the 0x3B0-byte
// launch record (names, computer flags, civs, colours, teams) from the +0x1B0
// player-slot manager / saved-game object, randomises "random" civs, hands
// the record to the +0x41C world's vtable +0xE8, then sets the game speed
// tick (0x64D4C8) and caches the slot types at +0x1ABC before 0x5B9240.
#ifndef MATCHED_NATIVE
#include "types/game/C_cluster_42E2F0.h"   // folded: T5B7D90Comm, T5B88C0Slots
#include "engine-late/C_visgrid.hpp"
class T5B88C0Player { public: char pad_00[0x88]; VisGrid* field_88; int Get_48F970(); };
class T5B88C0World {                // [this+0x41C]
public:
    virtual void v00();
    char pad_04[0x48 - 0x04];
    short count_48;
    T5B88C0Player** players_4c;
    void UpdateAllies_5EA9D0();
};
#include "game/C_cluster_423AC0.hpp"
extern int g_664568, g_64d4c8, g_75ff4c;
typedef int (__cdecl *Fn5B88C0Sprintf)(char* dst, const char* fmt, char* a);
#define SLOTS_5B88C0 ((C_cluster_42E2F0*)CV_PTR(0x1b0))
#define WORLD_5B88C0 ((T5B88C0World*)CV_PTR(0x41c))
#pragma intrinsic(memset, strcpy)

#undef SLOTS_5B88C0
#undef WORLD_5B88C0
#endif // !MATCHED_NATIVE

#ifndef MATCHED_NATIVE
// 0x5B9240 — timed save: when +0x9D0 is set, let the world flush (+0xD0)
// with g_664530 forced, build "<name> - <date> <time>.mgl" from the local
// date/time and save it (world +0xF0); on success write the history (world
// +0xE4, mode 4 or 6) with +0x9D8 raised, else delete the file.
// W8: the Save_F0 failure exit is an explicit copy of the `fail` tail; VC6
// cross-jumps it away, but its register pick lines up the round-robin.
extern int g_664530;
extern int g_64d4b8;
typedef int (__cdecl* FnSpr5B9240_2)(char* dst, const char* fmt);
typedef int (__cdecl* FnSpr5B9240_4)(char* dst, const char* fmt, char* a, char* b);
typedef int (__cdecl* FnSpr5B9240_5)(char* dst, const char* fmt, char* a, char* b, char* c);
#endif

// 0x5B9430 — enter the game screen: new the 0x181C game screen (0x4D70C0) into
// +0x149C (a failed one is deleted and the world's +0xCC slot runs), show the
// multiplayer wait screen unless the slot manager says not to, drop the
// pre-game menu screens, leave the old screen (0x5B9DF0) outside mode 3 and,
// for a single-player scenario with a name, new the 0x58EA60 record.
#ifndef MATCHED_NATIVE
extern unsigned char g_66bda4;
class T5B9430Game {
public:
    virtual ~T5B9430Game();
    T5B9430Game();
    char pad_04[0xd8];
    int field_dc;                 // +0xDC nonzero = construction failed
    char pad_e0[0x181c - 0xe0];
};
class T5B9430Scen { public: char* M_4CE690(); };
class T5B9430World {
public:
    virtual void w00(); virtual void w04(); virtual void w08(); virtual void w0C();
    virtual void w10(); virtual void w14(); virtual void w18(); virtual void w1C();
    virtual void w20(); virtual void w24(); virtual void w28(); virtual void w2C();
    virtual void w30(); virtual void w34(); virtual void w38(); virtual void w3C();
    virtual void w40(); virtual void w44(); virtual void w48(); virtual void w4C();
    virtual void w50(); virtual void w54(); virtual void w58(); virtual void w5C();
    virtual void w60(); virtual void w64(); virtual void w68(); virtual void w6C();
    virtual void w70(); virtual void w74(); virtual void w78(); virtual void w7C();
    virtual void w80(); virtual void w84(); virtual void w88(); virtual void w8C();
    virtual void w90(); virtual void w94(); virtual void w98(); virtual void w9C();
    virtual void wA0(); virtual void wA4(); virtual void wA8(); virtual void wAC();
    virtual void wB0(); virtual void wB4(); virtual void wB8(); virtual void wBC();
    virtual void wC0(); virtual void wC4(); virtual void wC8();
    virtual void Fail_CC();                                      // +0xCC
    char pad_04[0x68];
    T5B9430Scen* field_6c;
};
#define GAME_5B9430 ((T5B9430Game*)screen_game_149c)
#define WORLD_5B9430 ((T5B9430World*)world_41C)
#undef GAME_5B9430
#undef WORLD_5B9430
#endif // !MATCHED_NATIVE

// 0x5B9740 — chat cheat codes: lower-case player `player`'s chat line, decode
// it through 0x41B700 and compare it with the encoded cheat strings; a hit
// hands its code (0x64..0x7C) to the world (0x5CD1A0, current player) and
// returns 1. The first code and the 0x69..0x71 group need option +0x9A9;
// nothing works unless option +0x9AE (cheats) is set.

// 0x5B9DF0 — leave a game for the menus: show the blank screen, restore the
// display mode (FORCE800 = 800x600 full screen), repaint, reset the scenario
// sound slot (+0x84 state 1..4 via 0x499020) and switch to the game /
// combat-comparison screen, drop "Multiplayer" and "Status Screen", set
// state 4, mark absent players' AI (vtable +0xD8), reset counters and the
// chat recipients, and re-centre the mouse pointer when the window is shown.
// The catalog splits this body at 0x5B9F0F (size_overrides: 649 bytes).
// The state test is an if/else chain (a switch gives a jump table).
#ifndef MATCHED_NATIVE
#include "game/C_cluster_422A40.hpp"
#include "ui/C_mouseptr.hpp"
class T5B9DF0Set { public: int field_0; int count_4; };
// The comm object (game/C_global_66451C.hpp; g_comm_handler_664520 is an int slot here).
class T5B9DF0Cfg {
public:
    char pad_00[0x1610];
    T5B9DF0Set* field_1610;       // +0x1610 player settings
    int M_42D490();
    int M_42D580(unsigned int player);
    int Get1E31_432100();
};
#define CFG_5B9DF0 ((T5B9DF0Cfg*)g_comm_handler_664520)
#define CHAT_5B9DF0 g_chat_log_664524
#undef CFG_5B9DF0
#undef CHAT_5B9DF0

#include "types/ui/C_cluster_498AD0.h"
#endif // !MATCHED_NATIVE

// 0x5BA220 — pack the game options (0x4215B0) and settings (0x5BAC30) into a
// 0x34-byte bitfield record plus the optional name and hand it to the +0x1B0
// slot manager (0x42FAE0). Speed 1.0/2.0/other -> 1/3/2. The two read-back
// blocks sit in one local struct: as separate locals VC6 swaps their frame slots.
#ifndef MATCHED_NATIVE
struct T5BA220Pack;
struct T5BA220Nib { unsigned char lo : 4; unsigned char hi : 4; };
struct T5BA220Pack {
    unsigned char b04 : 1;
    unsigned char b8a : 1;
    unsigned char b9b : 1;
    unsigned char ba5 : 1;
    unsigned char ba6 : 1;
    unsigned char bac : 1;
    unsigned char b5f : 1;
    unsigned char b60 : 1;
    unsigned char b61 : 1;
    unsigned char b6d : 1;
    unsigned char b6e : 1;
    unsigned char speed : 2;
    unsigned char f08 : 3;
    unsigned char f64 : 4;
    unsigned char f68 : 4;
    unsigned char b9a : 4;
    unsigned char f00 : 4;
    unsigned char f04;
    unsigned char f14;
    unsigned short f18;
    unsigned char b6f;
    unsigned char b91[8];
    unsigned char b1c[8];
    unsigned char b55[8];
    T5BA220Nib i28[4];
    T5BA220Nib b4c[4];
    unsigned char b9c[8];
    unsigned char name_len;          // +0x31
    unsigned char name_off;          // +0x32
};
#endif // !MATCHED_NATIVE

// 0x5BA5C0 — the reverse of 0x5BA220: take the host's packed options record
// (+0x1B0 0x42FB70, >= 0x34 bytes) and apply every field through the option
// setters; the map-size name comes from string 0x2A7B + (+0x11D4 - 9).

// 0x5BB930 — lobby launch (COMM_LOBBY_GAME / COMM_LOBBY_RESTORE_GAME): once
// the +0x1C58 launch flag is set, clear it; a restore reads the lobby's
// settings block, loads the named saved-game header and primes the comm
// object from it (log on failure), then rebuilds the "MP Setup Screen"
// (loading the game into it on restore); always ends with comm 0x42F0E0.
#ifndef MATCHED_NATIVE
#include "game/C_cluster_438F10.hpp"
struct T5BB930Settings {
    unsigned char flags_00[15];   // +0x00
    unsigned char field_0f;
    unsigned char field_10;
    unsigned char field_11;
    char name_12[0x116 - 0x12];   // +0x12
    unsigned char flags_116[16];  // +0x116
    unsigned char field_126, field_127, field_128, field_129, field_12a, field_12b, field_12c;
    char pad_12d[3];
    int field_130;
    unsigned char field_134, field_135, field_136, field_137, field_138, field_139, field_13a;
    char pad_13b;
    int field_13c;
    unsigned char field_140, field_141, field_142, field_143, field_144, field_145, field_146, field_147;
    unsigned char field_148, field_149, field_14a, field_14b, field_14c, field_14d, field_14e, field_14f;
    unsigned char field_150, field_151, field_152, field_153, field_154, field_155, field_156, field_157;
};
class T5BB930Lobby {
public:
    char pad_00[0x17c];
    int field_17c;
    int Presets_434530(T5BB930Settings* out);
};
class T5BB930Comm {
public:
    char pad_00[0x15f0];
    T5BB930Lobby* field_15f0;
    char pad_15f4[0x160c - 0x15f4];
    int field_160c;
    void M_4328E0(int a1);
    void SetMyName_42E2F0(char* name);
    void M_4320E0(int a1);
    void M_432110(char* name);
    int M_42D490();
    void UpdateAllPlayers_42F0E0();
};
#define COMM_5BB930 ((T5BB930Comm*)g_comm_handler_664520)
typedef void (__cdecl *Log5BB930a)(int h, int lvl, char* fmt);
typedef void (__cdecl *Log5BB930b)(int h, int lvl, char* fmt, char* a);
typedef void (__cdecl *Log5BB930c)(int h, int lvl, char* fmt, int a, int b, int c);
#endif

// 0x5BBD40 — slot +0x11C override: comm/session notification ids. In mode 3
// (lobby) a lost-connection id tears down the wait/status screens and shows a
// message box (0x25C9 / 0x25F6); in game modes 4/5/6 it routes chat, sync and
// player-drop notifications to the +0x149C game screen.
#ifndef MATCHED_NATIVE
typedef int (__cdecl *Fn5BBD40Sprintf)(char* dst, char* fmt, char* a);
typedef void (__cdecl *Fn5BBD40Log)(int h, char* fmt, char* a);
#include "types/game/C_global_664524.h"
#include "gfx/C_vt6203EC.hpp"
#pragma intrinsic(strcpy)
#define GAME_5BBD40 ((C_global_664524*)screen_game_149c)

#pragma function(strcpy)
#endif // !MATCHED_NATIVE (reopened below)

// ---- 0x5BD400-0x5BD510: trig-table init on the 0x75FF58 object (formerly
// sim/free_sim.cpp); natively built.
#include <math.h>

// 0x5BD510 — forward through the global object at 0x75FF58.
extern char g_75FF58;

#ifndef MATCHED_NATIVE
#pragma intrinsic(strcpy)

#undef GAME_5BBD40
#endif // !MATCHED_NATIVE

#undef U_5B5AB0
#undef V4_5B5D00
#undef PL_5B5D00
#undef SCR_5B5D00
#undef COMM_5B5D00
#undef LOG_5B5D00
#undef DRAW_5BC550
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#undef PANELS_5B1560
#undef SND_5B1EB0
#undef PANELS_5B4590
#undef VIEW_5B4590
#undef PANELS_5B4B10
#undef PANELS_5B50D0
#undef PANELREM_5B50D0
#undef SLOTS_5B88C0
#undef WORLD_5B88C0
#undef GAME_5B9430
#undef WORLD_5B9430
#undef CFG_5B9DF0
#undef CHAT_5B9DF0
#undef COMM_5BB930
#undef GAME_5BBD40
#pragma function(memset)
#pragma intrinsic(strcpy)

// ---- from Source/app/C_vt61DF78.cpp
#include "C_vt61DF78.hpp"
#include "crt/crt_callees.hpp"
#include "sim/C_vt62C1E0.hpp"   // g_game_6645c4
#include "globals.hpp"
#include "matched_mem.h"
#include "ui/C_cluster_49F630.hpp"
#ifdef MATCHED_NATIVE
extern "C" int g_cvt_slot36_hits;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int g_cvt_slot37_hits;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int g_cvt_slot04_hits;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int g_cvt_41bc80_hits;   // defined in Source/app/C_vt61DF78.cpp
#endif

// Side globals are compiled in both the VC6 match TU and the native host TU so
// the WIP bodies can use the full host pointers the 32-bit guest fields cannot
// carry. They are read-only declarations for the VC6 object; the native link
// resolves them to this file's definition.
extern "C" { extern void* cv_config_ptr; }   // native config object from +0x24
extern "C" void* cv_regctx;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int* cv_e4a0_arr;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int* cv_e5d0_arr;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int cv_win_class;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int cv_win_handle;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int cv_de50_hits;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int cv_e070_hits;   // defined in Source/app/C_vt61DF78.cpp
extern "C" void* cv_s47_screen;   // defined in Source/app/C_vt61DF78.cpp
extern "C" void* cv_s47_15e8;   // defined in Source/app/C_vt61DF78.cpp
extern "C" void* cv_s47_15f8;   // defined in Source/app/C_vt61DF78.cpp
extern "C" void* cv_s47_15fc;   // defined in Source/app/C_vt61DF78.cpp
extern "C" void* cv_s47_1604;   // defined in Source/app/C_vt61DF78.cpp
extern "C" void* cv_s47_1610;   // defined in Source/app/C_vt61DF78.cpp
extern "C" void* cv_s47_80;   // defined in Source/app/C_vt61DF78.cpp
extern "C" void* cv_s47_90;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int cv_ui_425650;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int cv_ui_425680;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int cv_ui_4256a0;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int cv_ui_5200f0;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int cv_ui_520410;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int cv_ui_520cc0;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int cv_ui_520dd0;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int cv_ui_520e10;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int cv_ui_520e50;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int cv_ui_520e90;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int cv_ui_520f50;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int cv_ui_520ed0;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int cv_ui_521090;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int cv_screen47_pop;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int cv_screen7b0_pop;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int cv_screen5c0_pop;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int cv_e070_preset_entries;   // defined in Source/app/C_vt61DF78.cpp
extern "C" int cv_cfg_sound;   // defined in Source/app/C_vt61DF78.cpp

// Constructors/methods the menu-screen bodies call (mangled owner symbols).
#include "game/S47C4Screen.hpp"   // native path of 0x41DE50 calls Init_425750
#include "game/C_cluster_423AC0.hpp"
#include "ui/C_mouseptr.hpp"
#include "game/C_cluster_424BC0.hpp"   // TDPlayErrorReporter
#include "game/C_global_66451C.hpp"   // comm object (+0x1B0)
// 0x408650 is an empty ret-4 stub (COMDAT-folded; also RGE_Action_Object slot +0xB4);
// here it is a method of the screen object, not a RGE_Action_Object view.
#include "host/matched_pe_aliases.hpp"
#include "sim/C_cluster_5200F0.hpp"
// S520410: see sim/C_cluster_5200F0.hpp
#include "sim/C_cluster_520CE0.hpp"
#include "ui/C_cluster_4BDE90.hpp"   // TRegistry
extern void __cdecl sub_520120();
extern int __cdecl sub_5E4610(int a1);
extern int __cdecl sub_42FD00(int a1);

extern "C" int Native_CreateWindow(int clsId);
extern "C" int Native_RegisterClass(void* wc);
extern "C" int Native_LoadIcon(int inst, char* name);
extern "C" int Native_SystemParameters(int action, int p0, void* p1, int p2);
extern "C" int Native_ShowWindow(int hwnd, int cmd);
extern "C" int Native_UpdateWindow(int hwnd);
extern "C" int Native_SetFocus(int hwnd);
extern "C" int Native_SetTimer(int hwnd, int id, int ms, void* proc);
extern "C" int Native_GlobalMemoryStatus(void* mem);

extern int __cdecl sub_465270();
extern int g_664514;
extern int g_664518;
extern int g_65E3C0;

#include "gfx/C_cluster_462B50.hpp"

extern int g_6645c8;

// Subobject at 0x110 built by 0x4BDE90 (handles +0x00/+0x04/+0x08/+0x0C):
// TRegistry in ui/C_cluster_4BDE90.hpp (included above).

#include "crt/win32_imports.hpp"
extern unsigned char g_6642f0;
extern "C" int __stdcall Hook_473AE0(int a1, int a2, char* a3, int a4);   // unresolved callee at 0x473AE0

// 0x41C330 — base game destructor body: save the options to the registry,
// close the profile log, delete the owned subsystems, restore the screen-saver
// settings, close the help window and free the DLL / sound tables.
#ifndef MATCHED_NATIVE
#include "app/ProgInfo.hpp"   // folded: S447E00Cfg, E5DF_Cfg, E5DF_KCfg, T459400Cfg, T451A60Cfg, V62CEE8_Cfg, S421FSub, SGOpts, T4ECF80Deep, T4EE340Cfg, T4EF220Cfg, T41C330Cfg, CfgE2D0
class T41C330Del { public: virtual void Del(int flags); };
#include "engine-late/C_vt62D238.hpp"   // folded: M6213PlayerInfo, PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750, TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630
class T41C330Profile { public: void Save_464A30(char* name); void D_464980(); };
class T41C330Log { public: void D_4CFB00(); };
class T41C330Help { public: void D_45FA20(); };
class T41C330Mouse { public: void D_48A5D0(); };
#include "game/C_global_66451C.hpp"
#include "gfx/C_cluster_45DF20.hpp"   // folded: T41C330Map, TDraw4208F0, TDrawFC0
class T41C330Snd { public: void D_51EAE0(); };
class T41C330G50c { public: void D_438F00(); };
#include "game/C_cluster_422A40.hpp"   // folded: T41C330G524, T41EB60Obj
class T41C330Any { public: void D_4CFB00(); void D_464980(); void D_45FA20(); void D_48A5D0();
    void D_438F00(); void D_426110(); void D_422A40(); void D_45DE90(); void D_4BDF10(); void D_51EAE0(); };
class V41C330 {
public:
    void* vtbl;
    char pad_04[0x1c - 4];
    T41C330Profile* profile_1c;   // +0x1C
    T41C330Log* log_20;           // +0x20
    ProgInfo* cfg_24;           // +0x24
    void* hwnd_28;                // +0x28
    char pad_2c[0x34 - 0x2c];
    int pal_34;                   // +0x34
    void* handle_38;              // +0x38
    char pad_3c[0x54 - 0x3c];
    int spi_54;                   // +0x54
    int spi_58;                   // +0x58
    char pad_5c[0x68 - 0x5c];
    TDrawSystem* map_68;           // +0x68
    int dd_6c;                    // +0x6C
    char pad_70[0x78 - 0x70];
    short nsnd_78;                // +0x78
    char pad_7a[0x7c - 0x7a];
    T41C330Snd** snd_7c;          // +0x7C
    char pad_80[0x1b0 - 0x80];
    TCommunications_Handler* comm_1b0;        // +0x1B0
    char pad_1b4[0x1c8 - 0x1b4];
    T41C330Del* obj_1c8;          // +0x1C8
    T41C330Del* obj_1cc;          // +0x1CC
    char pad_1d0[0x1d4 - 0x1d0];
    TRegistry* reg_1d4;          // +0x1D4
    int mode_1d8;                 // +0x1D8
    char pad_1dc[0x1e8 - 0x1dc];
    T41C330Mouse* mouse_1e8;      // +0x1E8
    char pad_1ec[0x208 - 0x1ec];
    short nrec_208;               // +0x208
    char pad_20a[0x20c - 0x20a];
    int rec_20c;                  // +0x20C 12-byte records {obj, ?, ?}
    char pad_210[0x41c - 0x210];
    RGE_Game_World* world_41c;      // +0x41C
    char pad_420[0x9cc - 0x420];
    float speed_9cc;              // +0x9CC
    char pad_9d0[0xb48 - 0x9d0];
    int help_b48;                 // +0xB48
    char pad_b4c[0x108c - 0xb4c];
    float speed_108c;             // +0x108C
    int diff_1090;                // +0x1090
    char pad_1094[0x10a0 - 0x1094];
    T41C330Help* help_10a0;       // +0x10A0
    int M_409A10();               // 0x409A10 (RGE_Action_Bird method)
    char* Str_41C920(int id, char* buf, int len);   // 0x41C920 (slot +0x24, called directly)
    void Dtor_41C330();
};
typedef int (__cdecl *Sprintf3_41C330)(char* buf, const char* fmt, int n);
extern "C" int __cdecl sub_5FCE14_sprintf(char* buf, const char* fmt, ...);  // 0x5FCE14
extern void* g_664580;
extern void* g_664514_41C330;
extern void* g_6645c4_41C330;
#endif

#ifndef MATCHED_NATIVE
// 0x41CC10 — build an object from a saved file: name under the game
// directory (config +0xD44), or (a2) from the profile list's current entry;
// skip the version dword and let slot +0x38 read the rest.
extern "C" int __cdecl sub_5FCE14(char* buf, char* fmt, char* a, char* b);   // sprintf
extern int __cdecl sub_4BE760(char* path, int mode);
extern void __cdecl sub_4BE920(int fd, void* buf, int n);
extern void __cdecl sub_4BE860(int fd);
class T41CC10List { public: int OpenScenario_465070(); };
class V41CC10 {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13();
    virtual void* Load_38(int fd);
    virtual int Load_3C(int fd);
};
// 0x41CB00 — load a saved game: same file lookup as 0x41CC10, skip the
// version dword and the size-prefixed header block, read one dword and let
// slot +0x3C read the rest.
extern void __cdecl sub_4BE980(int fd, void* buf, int n);
#endif

#ifndef MATCHED_NATIVE
// 0x41CCC0 — save through a temporary object from slot +0x34 (world +0x6C):
// its slot +0x08 writes to fd and it is deleted; without one write a 0 dword.
extern void __cdecl sub_4BE950(int fd, void* buf, int n);
class T41CCC0Obj {
public:
    virtual void Delete(int flags);
    virtual void v1();
    virtual void Save_08(int fd);
};
#include "engine-late/C_vt62D238.hpp"   // folded: M6213PlayerInfo, PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750, TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630
#endif

#ifndef MATCHED_NATIVE
// 0x41CD20 / 0x41CD80 / 0x41CDE0 — factory slots: `new` the 0x14-byte
// 0x4CD320 / 0x4CD260 objects and the 0x19F4-byte 0x4CD5C0 object from a1.
class T4CD320 { public: char pad_00[0x14]; T4CD320(int a1); };
class T4CD260 { public: char pad_00[0x14]; T4CD260(int a1); };
class T4CD5C0 { public: char pad_00[0x19f4]; T4CD5C0(int a1, int a2); };
#endif

// Family at 0x41CE50: three forwards on the pointer field at +0x1c. Null gives
// -1 (M_41CE50) or 0 (M_41CE60); the arg-taking variant just forwards.
#include "gfx/T464FD0.hpp"
// T5BFBF0: see host/matched_pe_aliases.hpp
// T464D90: see host/matched_pe_aliases.hpp

class T49F620Result {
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
    virtual void Vt_0A();
    virtual void Vt_0B();
    virtual void Vt_0C();
    virtual void Vt_0D();
    virtual void Vt_0E();
    virtual void Vt_0F();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vt_13();
    virtual void Vt_14(int a, int b);
    virtual void Vt_15();
    virtual void Vt_16();
    virtual void Vt_17();
    virtual void Vt_18();
    virtual void Vt_19();
    virtual void Vt_1A();
    virtual void Vt_1B();
    virtual void Vt_1C();
    virtual void Vt_1D();
    virtual void Vt_1E();
    virtual void Vt_1F();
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
    virtual void Vt_2A();
    virtual void Vt_2B();
    virtual void Vt_2C();
    virtual void Vt_2D();
    virtual void Vt_2E();
    virtual void Vt_2F();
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
    virtual void Vt_3A();
    virtual void Vt_EC();
};

#ifndef MATCHED_NATIVE
// 0x41EB60 — shut the game objects down: the 0x664524 object, the panel
// system, the world's sounds (0x51FDD0(0)), the +0x8C sound table, slot
// +0x64, the +0x90 sound manager (its 5-entry name list first), the five
// sound ids, and the +0x80 screen (registry value saved, then deleted).
#include "game/C_cluster_422A40.hpp"   // folded: T41C330G524, T41EB60Obj
#include "types/ui/C_vt621F64.h"
#include "ui/C_cluster_51FB60.hpp"
#include "engine-late/C_vt62D238.hpp"   // folded: M6213PlayerInfo, PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750, TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630
class T41EB60Ent { public: ~T41EB60Ent(); };           // 0x520740
class T41EB60Mgr {
public:
    ~T41EB60Mgr();                                      // 0x520CE0
    int M_520FB0(int max, char (*names)[0x104], int* vals);
};
class T41EB60Scr { public: ~T41EB60Scr(); int Get_4A2060(); };   // 0x520120
class T41EB60Reg { public: void WriteInt_4BDF50(int a, const char* s, int v); };
extern TChatLog* g_664524_41EB60;   // 0x664524
#endif

#ifndef MATCHED_NATIVE
// 0x41ECF0 — build the +0x80 screen once: slots +0xA0 and +0xA8 (fail ->
// 0), hand it to every world sound (0x51FDD0), refresh the panel system
// (0x4A0000), give it to the 0x664524 object (0x422DE0), then slot +0xC4.
class TS41ECF0 { public: void Reload_51FDD0(void* screen); };
#include "engine-late/C_vt62D238.hpp"   // folded: M6213PlayerInfo, PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750, TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630

// 0x41ED90 / 0x41EDE0 / 0x41EE80 — the +0x84 sound gate: read back its
// settings into +0x94..+0x1AC, apply them, and shut it down (saving the
// volume to the registry under 0x64D85C).
class T41ED90Gate {
public:
    char pad_00[0x254];
    int volume_254;               // +0x254
    void GetState_499A60(int* a, int* b, int* c, int* d, char* e, int* f, int* g);
    void Forget_499660();
    void PlayTrack_498F00(int a, int b, int c);
    void PlayRange_499020(int a, int b, int c, int d, int e);
    void PlayNamed_498F80(char* a, int b, int c);
    ~T41ED90Gate();               // 0x4988D0
};
struct T41ED90Fields {
    char pad_00[0x94];
    int f94, f98, f9c, fa0;       // +0x94..+0xA0
    char name_a4[0x1a8 - 0xa4];   // +0xA4
    int f1a8, f1ac;               // +0x1A8, +0x1AC
};
class TReg41EE80 { public: void WriteInt_4BDF50(int a, const char* s, int v); };
#define F41ED90 ((T41ED90Fields*)this)

#undef F41ED90

// 0x41F590 — factory: `new` the 0x1F4-byte 0x5E28B0 object.
class T5E28B0 { public: char pad_00[0x1f4]; T5E28B0(); };
#endif

#ifndef MATCHED_NATIVE
// 0x41F630 — select world player a1 (when in range): +0x94, then the map's
// 0x47C800 refresh.
#include "ui/C_vt6213C0.hpp"   // folded: T47C800_41F630
#include "engine-late/C_vt62D238.hpp"   // folded: M6213PlayerInfo, PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750, TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630

// 0x41F710 — notify the +0x1B0 screen (0x42D2E0) and flag the world's +0x28
// byte.
class T42D2E0 { public: void TogglePause_42D2E0(); };
struct W41F710 { char pad_00[0x28]; unsigned char b28; };
#endif

#ifndef MATCHED_NATIVE
// 0x421320 — format the per-frame timing averages (+0x548.. totals divided
// by the +0x530 frame count, at least 1) into the +0x430 text.
typedef int (__cdecl *Sprintf421320)(char*, const char*, unsigned, unsigned,
    unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
#define U421320(o) (*(unsigned*)((char*)this + (o)))
#undef U421320
#endif

#ifndef MATCHED_NATIVE
// 0x4213F0 — fetch the 0xB0-byte options record from the +0x1B0 screen
// (0x42FB70) and apply it (0x421430) when the size matches.
#include "game/C_global_66451C.hpp"
#endif

// 0x4215B0 — read the game options (+0x924 block) back into a 0xB0-byte
// record (the caller passes it as an int) through the getters.
struct T4215B0Opts {
    float f00;                    // +0x00
    unsigned char b04;            // +0x04
    char name_05[0x80];           // +0x05
    unsigned char b85;            // +0x85
    unsigned char b86;
    unsigned char b87;
    unsigned char b88;
    unsigned char b89;
    unsigned char b8a;
    unsigned char b8b;
    unsigned char b8c;
    unsigned char b8d;
    unsigned char b8e;
    unsigned char b8f;
    unsigned char b90;            // +0x90
    unsigned char b91[9];         // +0x91
    unsigned char b9a;            // +0x9A
    unsigned char b9b;            // +0x9B
    unsigned char b9c[9];         // +0x9C
    unsigned char ba5;            // +0xA5
    unsigned char ba6;            // +0xA6
    char pad_a7;
    float fa8;                    // +0xA8
    unsigned char bac;            // +0xAC
};
#ifndef MATCHED_NATIVE
// 0x421430 — apply a 0xB0 options record (inverse of 0x4215B0). The setters
// take their byte as an int here (callers zero-extend): the five setters whose
// RGE_Base_Game declarations take a byte are called through a call-signature view.
class T421430Args : public RGE_Base_Game {
public:
    void M_421B10(int a, int b, int c);
    void Set9B0_421B50(int v);
    void Set9B1_421B70(int v);
    void Set9B2_421B80(int v);
    void Clear9B4_421BA0(int v);
};
#endif

// 0x438EB0 takes its arg through a member-call ABI at the field-owned object.
// 0x421A50 — tail-forward through the pointer at +0x1c.
class T464AF0 {
public:
    int Scan_464AF0();
};

// Family 0x421AD0/0x421AF0: two setters over the byte pair +0x9a9/+0x9aa;
// the first writes +0x9a9 then stores the (arg == 0) result at +0x9aa, the
// second swaps which byte gets what.

// sub_421860 (VA 0x421860, 0x11 bytes) - member: low bit of the byte at
// 0x9b5 + index.

// 0x421C70 — conditional one-argument thiscall on the field at +0x41c.
#include "engine-late/Tc5E3100.hpp"

// 0x421CB0 — tail-call through the vtable slot at +0xc8 of the field at +0x41c.
// Slot 0xc8/4 = 50 is the method tail-called by 0x421CB0.
#include "engine-late/C_vt62D238.hpp"   // folded: M6213PlayerInfo, PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750, TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630

// sub_421CC0 (VA 0x421CC0, 0xC bytes) - member: tail-calls the object at +0x1c.
class T465070 {
public:
    void OpenScenario_465070();
};

// 0x421EC0 — early-exit cleanup: run the two 0x61C3xx callbacks when the
// +0x204 flag is set, dispatch the 0x66EA48 object's 0x49FFB0 method, mark
// +0x200 active, then forward the 0x61C308(0,0x7F00) result to +0x1F4.

#include "app/ProgInfo.hpp"   // folded: S447E00Cfg, E5DF_Cfg, E5DF_KCfg, T459400Cfg, T451A60Cfg, V62CEE8_Cfg, S421FSub, SGOpts, T4ECF80Deep, T4EE340Cfg, T4EF220Cfg, T41C330Cfg, CfgE2D0

#ifndef MATCHED_NATIVE
// 0x4221E0 — build the temporary 0x41CC10(a1, 0) object, read its +0x0C
// value and delete it (0 when none was built).
class T4221E0Obj { public: virtual void Delete(int flags); char pad_04[8]; int field_0c; };
#endif

// sub_422440 (VA 0x422440, 0x15 bytes) - member getter: dword at
// [+0x1b0]->+0x10e0, or -1 when null.

// 0x41DC10 — allocate the 0x110 context object with `new` (the CRT operator
// new at 0x5F8F60, operator delete at 0x5F90B0) and construct it from the
// config's +0x418 path; VC6 emits the EH frame because the constructor can
// throw and the unwind funclet frees the allocation. The built pointer goes to
// +0x1D4 and the function returns whether construction produced one.
#ifdef MATCHED_NATIVE
#else
#endif

// 0x41DC80 — parse LOGDIR:/LOGNAME: out of the module path and build the
// 0xCEC logging/device object from the config's +0x518 path. The body keeps a
// 0x100 path buffer, uses 0x5FCB40 (bounded copy), 0x5FD7C3 (substring search)
// and the 0x5FD7A5/0x5FD716/0x5FD66E character walk into 0x651164/0x66955C, and
// finally constructs the 0x440A90 object at +0x1C8 (with +0x1D0 and 0x664540
// passed to its setters).
// Shared with Source/gfx/free_gfx.cpp: the 0xCEC object's constructor body is
// modelled there as Init_440A90 (0x440A90) and its setters SetToFile_440B40/SetToOutput_440B80/
// SetTimestamp_440BC0 are byte-verified members of the same class.
class S440B40 {
public:
    char pad_00[0xcec];
    S440B40();
    S440B40* Init_440A90();
    void SetToFile_440B40(int a1);
    void SetToOutput_440B80(int a1);
    void SetTimestamp_440BC0(int a1);
};
extern int g_664540;

// MATCH: the loops are plain `while (!ismbcspace_5FD716((unsigned char)*s) && *s)`
// with 0x5FD716 taking an unsigned int (the byte is zero-extended with
// xor/mov cl), CharUpperA is a real dllimport, the source path is field_24 and
// the S440B40 ctor stays defined in this TU (inlined `new`; with an
// out-of-TU ctor VC6 duplicates the epilogue into the `return 0` path).

// 0x41CF70 (slot +0x04) — the menu message pump. The original reads the
// 0x61C2DC/0x61C2E0 dispatch/translate slots into ebp/edi, keeps a seven-dword
// message block in the local frame, handles the 0x664544 hold byte and the
// +0x1D8 mode 4/2 special path, then alternates GetMessage / PeekMessage. The
// guest-exact VC6 branch uses the absolute guest IAT addresses so the
// compiler emits the same absolute memory operands; the native branch reads the
// host-installed trampoline arrays.
// 0x41CF70 (slot +0x04) — the menu message pump. The original reads the
// 0x61C2DC/0x61C2E0 dispatch/translate slots into ebp/edi, keeps a seven-dword
// message block in the local frame, handles the 0x664544 hold byte and the
// +0x1D8 mode 4/2 special path, then alternates GetMessage / PeekMessage. The
// guest-exact VC6 branch uses the absolute guest IAT addresses so the compiler
// emits the same absolute memory operands; the native branch reads the
// host-installed trampoline arrays.
// MATCH (VC6 branch): real user32 dllimports (VC6 caches Translate/Dispatch in
// edi/ebp), a typed 7-field MSG, and one natural if / else-if / else loop.
// NOTE: in a standalone one-function scratch TU this exact body cross-jumps the
// two Translate/Dispatch tails (240 vs 243 bytes); it only matches in this TU
// (presumably the in-TU T41B0::M_42D210 body / TU context), so keep it here.
#ifndef MATCHED_NATIVE
struct TMsg41CF70 {
    void* hwnd;
    unsigned message;
    int wParam;
    int lParam;
    unsigned time;
    int ptx;
    int pty;
};
#endif

// Host-side pointer helpers used by the WIP bring-up bodies. The native build
// keeps the 32-bit guest field offsets, so scalar store/gather helpers are
// explicit; the config and registry contexts themselves live in native side
// globals because the truncated guest dwords cannot hold host pointers.
static char* Cfg() { return (char*)(cv_config_ptr != 0 ? cv_config_ptr : 0); }
static int CfgI(int off) { char* c = Cfg(); return c != 0 ? *(int*)(c + off) : 0; }
static TRegistry* Regctx() { return (TRegistry*)cv_regctx; }
static int RegGet(int which, const char* name)
{
    TRegistry* r = Regctx();
    if (r == 0)
        return -1;
    return r->ReadInt_4BE080(which, name);
}
static int RegSet(int which, const char* name, int v)
{
    TRegistry* r = (TRegistry*)cv_regctx;
    if (r == 0)
        return 0;
    return r->WriteInt_4BDF50(which, name, v);
}

// The 0x47C4 / 0x7B0 screen shells (0x5C0 is TSound_Driver). Constructed now through the
// reconstructed 0x425750 / 0x5200F0 entry bodies plus the byte-exact setters.
struct TScreen47C4 { char pad[0x47c4]; };
struct TScreen7B0  { char pad[0x7b0]; };

// 0x41D5D0 — register the window class. The guest-exact VC6 branch reads the
// +0x24 block through its guest pointer, builds the WNDCLASS-style block, and
// invokes the 0x61C2D0/0x61C2D4 slots as absolute guest IAT memory operands
// (`ADDR` casts), which is what the original `call dword ptr [0x61C2...]`
// bytes require. The native branch uses the host WNDCLASS build plus
// Native_LoadIcon/Native_RegisterClass (headless no-op WndProc) because the
// guest pointer/words are not dereferenceable in the native image. MATCH_FUNC
// (152 bytes): the byte gate is exact.
static int __stdcall HeadlessWndProc(void* hwnd, unsigned msg, int wp, int lp)
{
    (void)hwnd; (void)msg; (void)wp; (void)lp;
    return 0;
}
struct TWndClassA {
    unsigned style;
    void* proc;
    int clsExtra;
    int wndExtra;
    void* hInst;
    void* icon;
    void* cursor;
    void* brush;
    char* menu;
    char* cls;
};

// 0x41D670 — the static window procedure (0x41D5D0 stores it as the
// class's WndProc): forward (hwnd, msg, wparam, lparam) to the app object's
// vtable slot +0x08.
typedef int (__stdcall* T41D670Fn)(void* obj, int a1, int a2, int a3, int a4);
class T41D670Target {
public:
    char pad_00[8];
    T41D670Fn slot_08;            // +0x08 dispatch slot
};
class T41D670Obj {
public:
    T41D670Target* field_0;       // +0x00 slot table
};

#ifndef MATCHED_NATIVE
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_
#define CFG41D6A0 ((char*)progInfo_24)
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif

// 0x41D7F0 (slot +0x84) — draw-system setup after window creation. When config
// +0x89C (fullscreen) is set, GetDC(0)/GetDeviceCaps(BITSPIXEL)/ReleaseDC
// rejects < 8 bpp with +0x60 = 0x13. Then 0x66EA48->M_49FED0, `new` the 0x4B8
// draw system (ctor 0x45DDB0, EH frame) at +0x68, EnumModes_45DF20(cfg +0x894), and
// probe the configured mode via M_45E2C0(cfg +0x8E4, 0, 8), falling back to
// 800x600, 1024x768, then 1280x1024 (the original probes the last one with a
// width of 0x400 — kept as is). Open_45E4C0(hinst, hwnd, +0x34, fullscreen?2:1,
// cfg+0x894?2:1, w, h, cfg+0x8A0 != 0) opens the device; then the 0x66EA48
// palette chain (0x49FE00, 0x49FB60 -> +0x34), +0x6C = draw +0x0C with
// Fill_460180(0,0), Present_45EF10(0) and 0x66EA48->M_49FF20; returns 1. The native
// build keeps the old success contract (the guest draw system is not built).
#ifndef MATCHED_NATIVE
#include "gfx/C_cluster_45DF20.hpp"
class S45EA60 { public: void Present_45EF10(int* a1); void Clear_45EA60(); };
#include "gfx/TDrawArea.hpp"
// The 0x4B8 draw system at +0x68 (ctor 0x45DDB0).
class T41D7F0Draw {
public:
    char pad_00[0xc];
    void* field_0c;                 // +0x0C primary draw area
    char pad_10[0x4b8 - 0x10];
    T41D7F0Draw();
    int M_45E2C0(int w, int a2, int bpp);
    int Open_45E4C0(int inst, int hwnd, int pal, char fullscreen, char mode,
                 int w, int h, int flag);
};
#endif

// 0x41DAA0 — post-window startup chain. WIP success contract.
// 0x48A410's 0x268 registry/edit object; the real ctor is lifted, so the stub
// below keeps a non-trivial hook ctor to preserve the original VC6 EH frame.
// 0x48A6F0 (its five-argument setup) and 0x41F920 (the +0x1E8-based teardown)
// are modelled as success-contract stubs here; 0x41F920 itself is matched in
// Source/app/C_cluster_48B300_member_1E8.cpp (RGE_Base_Game::M_41F920).
extern void __cdecl Hook_41DAA0Ctor(void* p, int a1);
class T48A410 {
public:
    char pad_00[0x268];
    T48A410(int a1);
    int M_48A6F0(int a1, int a2, int a3, int a4, int a5);
};

// 0x41DBA0 — UI theme/text init. WIP success contract.
// 0x422980 — constructor-like method of the 0x12C menu screen object that
// 0x41DBA0 allocates; it zeroes +0x04/+0x2C blocks, builds the 0x198 child at
// +0x128 and seeds the 0x54 block. Still a minimal stub body here (the real
// construction is lifted), but the call shape below is the original ctor call.
class T422980 {
public:
    char pad_00[0x12c];
    T422980(int a1);
    ~T422980();
};
extern void __cdecl Hook_422980Init(void* p, int a1);

// 0x41DBA0 (slot +0x098) — allocate the 0x12C object and construct it with the
// window handle at +0x28, store the constructed pointer at 0x664524, and report
// whether construction succeeded. `new` reproduces the original VC6 EH frame
// and the operator-new/ctor/free-unwind sequence.

#ifndef MATCHED_NATIVE
// ---- 0x41DE50 / 0x41E070 / 0x41BC80 support (VC6 match path only) ---------
// Layout view of RGE_Base_Game for the three bring-up slots: typed fields at the
// original offsets plus the full 87-slot vtable shape (slot 3 takes an int,
// slot 86 = +0x158), so the bodies read this->field directly and call the
// virtual slots by offset without changing the shared class declaration.
struct Rect16_425750 { int a, b, c, d; };
struct CfgApp {
    char pad0[0x410]; int f410;
    char pad1[0x878 - 0x414]; char opt_878; char pad1b[3]; int f87c;
    char pad2[0x88c - 0x880]; int f88c;
    char pad3[0x8a8 - 0x890]; int f8a8;
    char pad4[0x8cc - 0x8ac]; int f8cc; int f8d0; int f8d4;
    char pad5[0x8e0 - 0x8d8]; short w8e0;
    char pad6[0x8f4 - 0x8e2]; int f8f4; short w8f8; short w8fa; int f8fc;
    Rect16_425750 r900;
    char pad7[0xd44 - 0x910]; char path_d44[0xf4e - 0xd44];
    char name_f4e[0x105]; char name_1053[0x105]; char name_1158[0x20a];
    char name_1362[4];
};
class T425750 {                     // 0x47C4 main-menu screen
public:
    char pad[0x47c4];
    T425750(int hwnd, char opt, int obj, Rect16_425750 r);   // 0x425750
    void M_408650(int unused);
    void M_425650(int a1);
    void M_425680(int a1);
    void M_4256A0(int a1);
    void M_42FD00(int a1);
};
class T438ED0 { public: char pad[0xe5c]; T438ED0(T425750* s); };
class T5E4610 { public: void SetGame_5E4610(T425750* s); };
class T5200F0 {                     // 0x7B0 game/options screen
public:
    char pad[0xc]; int fc; char pad2[0x7b0 - 0x10];
    T5200F0(int hwnd, char* name);  // 0x5200F0
    ~T5200F0();                     // 0x520120
    int M_520400();
    void M_520410(int v, int b);
};
class T462B50 { public: char pad[0x274]; T462B50(); };
class T4647C0 { public: char pad[0x11c]; T4647C0(char* s); };
class T4CFAC0 { public: char pad[0x10c]; T4CFAC0(char* s); };
struct MemStatApp { unsigned long dwLength, dwMemoryLoad, dwTotalPhys, dwAvailPhys, dwTotalPageFile, dwAvailPageFile, dwTotalVirtual, dwAvailVirtual; };
extern double __cdecl CpuSpeed_4BD830();                           // 0x4BD830, returns in ST0
extern "C" void* __cdecl sub_5FCE01_fopen(const char* name, const char* mode); // 0x5FCE01
extern void __cdecl sub_4378C0(int a, int b, const char* c);       // 0x4378C0
class AppView {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(int a1);
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual int v30(); virtual int v31();
    virtual int v32(); virtual int v33(); virtual int v34(); virtual int v35();
    virtual void v36(); virtual void v37(); virtual int v38(); virtual int v39();
    virtual int v40(); virtual int v41(); virtual int v42(); virtual int v43();
    virtual int v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62();
    virtual int v63(int a1, int a2, int a3, int a4);
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual int v85(); virtual void v86();
    char pad04[0x1c - 4];
    T4647C0* f1c;                   // +0x1C
    T4CFAC0* f20;                   // +0x20
    CfgApp* cfg_24;                 // +0x24
    void* hwnd_28;                  // +0x28
    int f2c;                        // +0x2C
    char pad30[0x54 - 0x30];
    int f54;                        // +0x54 SPI mouse 0x10
    int f58;                        // +0x58 SPI 0x53
    char pad5c[0x60 - 0x5c];
    int field_60;                   // +0x60 bring-up error code
    int f64;                        // +0x64 timer id
    char pad68[0x80 - 0x68];
    T5200F0* f80;                   // +0x80
    char pad84[0x90 - 0x84];
    TSound_Driver* f90;          // +0x90 sound manager
    char pad94[0x1b0 - 0x94];
    T425750* screen_1b0;            // +0x1B0
    int f1b4, f1b8, f1bc, f1c0, f1c4;
    char pad1c8[0x1d4 - 0x1c8];
    TRegistry* reg_1d4;               // +0x1D4
    char pad1d8[0x315 - 0x1d8];
    char dll_315[0x41c - 0x315];    // +0x315
    T5E4610* f41c;                  // +0x41C
    char pad420[0x9cc - 0x420];
    float f9cc;                     // +0x9CC
    char pad9d0[0x9e0 - 0x9d0];
    int f9e0;                       // +0x9E0
    char pad9e4[0xb48 - 0x9e4];
    int fb48;                       // +0xB48
    char padb4c[0xb50 - 0xb4c];
    char preset_b50[5][0x104];      // +0xB50
    int f1064[5];                   // +0x1064
    char blk_1078[0x108c - 0x1078]; // +0x1078
    float f108c;                    // +0x108C
    int f1090;                      // +0x1090
    // 0x409A10 is a RGE_Action_Bird method reached on this object.
    int M_409A10();
};
#define APPV ((AppView*)this)
// ---------------------------------------------------------------------------
#endif

#ifndef MATCHED_NATIVE
// 0x41E000 — tear down what 0x41DE50 built: delete the 0x66450C object
// (0x438F00 dtor) and the +0x1B0 screen (0x426110 dtor, also clearing
// 0x664520), then rebuild through slot +0x9C.
class T438ED0_41E000 { public: ~T438ED0_41E000(); };     // 0x438F00
class T425750_41E000 { public: ~T425750_41E000(); };     // 0x426110
#endif

// 0x41E2D0 (slot +0x60) — music/sound object setup. Gated on config +0x8A4:
// read the registry volume (0x64D85C); at or below -9900 disable +0x8A4 and
// destroy the +0x84 object. Otherwise, if +0x84 is unset, pick the mode from
// config +0x8AC/+0x8B0/+0x8B4/+0x8B8 (1/2/3/4, default 1), format the path from
// +0x210 and config +0xF4E, `new` the 0x3FC 0x498700 object, try 0x498DC0(2)
// then (3) in mode 1, and apply the volume through 0x498E00.
#ifndef MATCHED_NATIVE
class T498700 {
public:
    char pad0[0x114]; int f114; char pad1[0x248 - 0x118]; int f248; char pad2[0x3fc - 0x24c];
    T498700(char mode, int a, void* hwnd, void* p80, char* path);   // 0x498700
    ~T498700();                                                      // 0x4988D0
    int SetMode_498DC0(int a);
    void SetVolume_498E00(int vol, int a);
};
typedef int (__cdecl *Sprintf4E2D0)(char* buf, const char* fmt, char* a, char* b);
struct AppE2D0 {
    void* vt;
    char pad04[0x24 - 4];
    ProgInfo* cfg_24;                // +0x24
    void* hwnd_28;                  // +0x28
    char pad2c[0x80 - 0x2c];
    void* f80;                      // +0x80
    T498700* f84;                   // +0x84
    char pad88[0x1d4 - 0x88];
    TRegistry* reg_1d4;               // +0x1D4
    char pad1d8[0x210 - 0x1d8];
    char dir_210[0x100];            // +0x210
};
#endif

// 0x41E4A0 — dialogue/panel bootstrap. WIP success contract.
// 0x51E7F0's 0x1C entry object: three of them are installed into the array at
// +0x7C. The real constructor is lifted, so the shape below uses a non-trivial
// stub ctor to keep the original VC6 EH frame on each `new`.
extern void __cdecl Hook_51E7F0Ctor(void* p, char* a1, int a2);
class T51E7F0 {
public:
    char pad_00[0x1c];
    T51E7F0(char* a1, int a2);
};

// 0x41E5D0 — font/panel construction. WIP success contract.
// 0x520720 is the real matched init method of the 0x20 entry object; the stub
// ctor below forwards to it so the native bring-up builds real entries while
// the original VC6 EH frame is preserved on `new`. 0x5207B0 (the entry cleanup)
// is still lifted and gets a no-op stub.
#include "sim/C_cluster_520720.hpp"
#include "sim/C_cluster_5207B0.hpp"
extern void __cdecl Hook_41E5D0Ctor(void* p, int a1, char* a2, int a3);
class T41E5D0Entry {
public:
    char pad_00[0x20];
    T41E5D0Entry(int a1, char* a2, int a3);
};
// Native-only: a body visible to VC6 lets it prove the 0x41E5D0 cleanup loop
// cannot throw and drop the original's final EH-state (-1) store.

// 0x41EA60 — post-screen init. WIP success contract.
// 0x4B9B30 constructs the 0x7E4 dialog object and installs vtable 0x622F54; its
// real body is matched in Source/ui/free_ui.cpp, so the stub ctor below only
// keeps the VC6 EH frame by calling an external hook (the hook is empty here).
extern void __cdecl Hook_41EA60Ctor(void* p, char* a1);
class T41EA60Dialog {
public:
    char pad_00[0x7e4];
    T41EA60Dialog(char* a1);
    int M_4B9B60(int a1, int a2, int a3, int a4);
};

// Minimal shapes of the shared owner classes whose matched methods are called
// from 0x41EA60: the 0x49F770 registration manager (the 0x422420 +0x420
// marker is RGE_Base_Game::Mark_422420).

// 0x41E760 (slot +0xA4) — basegame::setup_fonts. +0x208 = 0x24 fonts,
// +0x20C = calloc(0x24, 0xC) table of {font, aveCharWidth, height}; get the DC
// of the +0x6C draw area (0x45FE50 with the "basegame::setup_fonts" tag), and
// for each index build the font through 0x41EEE0(dc, id, flag) (id table in
// the switch; index 5 has none), select it, GetTextMetricsA, store font /
// tmAveCharWidth / tmHeight + (tmExternalLeading ? : 1), restore the old
// object; release the DC (0x45FEA0) and return 1 (0 when calloc or the DC
// fail). The native build keeps the old success contract.
// Byte-exact. The SIB operand order of the three table stores ([off+base])
// depends on the calloc call reading the +0x208 count field rather than a
// literal 0x24, even though the pushed constants are identical.
#ifndef MATCHED_NATIVE
#include "gfx/TDrawArea.hpp"
struct TTextMetric41E {
    int height, ascent, descent, intLeading, extLeading, aveWidth, maxWidth,
        weight, overhang, aspX, aspY;
    char first, last, def, brk, italic, under, strike, pitch, charset;
};
struct TFontEntry41E { int font; int aveWidth; int height; };
extern "C" __declspec(dllimport) int __stdcall SelectObject(int dc, int obj);
extern "C" __declspec(dllimport) int __stdcall GetTextMetricsA(int dc, TTextMetric41E* tm);
#endif

// 0x420D10 — window child/scroll init. WIP success contract.
// 0x45EDE0's owner object, shared with Source/gfx/free_gfx.cpp: only the two
// pair fields and the four-argument method are needed by 0x420D10.
#include "gfx/C_cluster_45DF20.hpp"   // S45EDE0 (display device view)

#ifndef MATCHED_NATIVE

// 0x420E40 — palette message: a plain device forwards to 0x45EE80 after an
// InvalidateRect; else realize the current panel's (or the +0x34) palette on
// the window DC, repaint when it changed, then forward to the device.
class T420E40Panel { public: void* Pal_4A3CE0(); };

// 0x420F20 — after slot +0x13C succeeds, refresh the +0x6C draw area
// (0x460180(0, 0)) and the +0x68 device (0x45EF10(0)).
class T420F20Area { public: void Fill_460180(int a1, int a2); };

#endif

// 0x422340's 0x208 screen/state object: the ctor at 0x45F8E0 and the two
// member calls at 0x45FB60/0x45FA20 are still lifted, so this TU models the
// class shape with a non-trivial ctor (to keep the original VC6 EH frame) and
// success-contract stubs. M_45FB60 returns 1 here so the native bring-up takes
// the original success branch.
extern void __cdecl Hook_422340Ctor(void* p, char* a1, int a2);
class T422340Screen {
public:
    char pad_00[0x208];
    T422340Screen(char* a1, int a2);
    int M_45FB60(int a1, int a2, int a3, int a4, int a5);
    void M_45FA20();
};

// 0x421FC0 (slot +0x58) — resize the game surface to w x h. No-op when the
// +0x6C dimensions already match. Full-screen draw mode (+0x68 bytes 0x3C/0x3D
// == 2): hide the cursor, rebuild the draw area via 0x45E7E0(w,h,8) and set
// 0x6645AC. Windowed: refuse sizes above the display (CreateICA "DISPLAY"),
// pick the popup or overlapped style at +0x3C, SetWindowPos, and grow the
// window by the non-client border until the client rect is w x h. Both paths
// end in the 0x66EA48 0x49F960 notification.
#ifndef MATCHED_NATIVE
typedef TRect RectFC0;    // GetWindowRect/GetClientRect/SetWindowPos declared above
struct TDimFC0 { char pad0[0x18]; int w; int h; };
class T48A610 { public: void Detach_48A610(); };
class AppFC0 {
public:
    void* vt;
    char pad04[0x28 - 4];
    void* hwnd_28;                  // +0x28
    char pad2c[0x3c - 0x2c];
    long style_3c;                  // +0x3C
    char pad40[0x68 - 0x40];
    TDrawSystem* draw_68;              // +0x68
    TDimFC0* dim_6c;                // +0x6C
    char pad70[0x1e8 - 0x70];
    T48A610* f1e8;                  // +0x1E8
};
#endif

// 0x4222C0 — play sound `id` from the +0x8C sound table: 0 without a table
// or entry, else set its two parameters (0x520C10, 0x520BE0) and return the
// 0x520A80(1) play result.
#ifndef MATCHED_NATIVE
class TSound4222C0 {
public:
    void SetPan_520C10(int a1);
    void SetVolume_520BE0(int a1);
    int Play_520A80(int a1);
};
#endif

// 0x41F0C0 — CD check (config +0x408 enables it; else 1). With a1 > 0: count
// the slots 1..9 where the +0x1B0 object's 0x42D580(slot) == 2 and this
// object's 0x421860(slot-1) holds, and return a1 <= count * cfg +0x40C.
// Otherwise 1 when 0x66456C is set; else read the CD root from the registry
// (+0x1D4 -> 0x4BE010 with 0x64D83C), require GetDriveTypeA == DRIVE_CDROM
// and GetVolumeInformationA, and return whether the volume label equals
// config +0x2FD (0x5FF460 _stricmp).
#ifndef MATCHED_NATIVE
class S42D580 { public: int M_42D580(int a1); };
#endif

// 0x465270 — DirectPlay version gate. DirectPlayCreate(GUID_NULL copy) and
// QueryInterface for IID 0x62E378 (either failing returns 0), release the
// first interface, then read dplayx's VS_FIXEDFILEINFO (GetModuleHandleA,
// GetModuleFileNameA, GetFileVersionInfoSizeA, GlobalAlloc/Lock,
// GetFileVersionInfoA, VerQueryValueA "\\"), format it with 0x5FCE14
// ("DPlay Version found: %d.%d.%d.%d") and accept > 5.x, 5.0 >= .2046,
// 4.8+, 4.7 > .0.177, 4.6 >= .3.516, or exactly 1.2.3.12. Releases the
// queried interface and returns the flag.
#ifndef MATCHED_NATIVE
struct TGuid465 { unsigned long d1; unsigned short d2; unsigned short d3; unsigned char d4[8]; };
extern TGuid465 g_642f88;      // GUID_NULL
extern TGuid465 g_62e378;      // DirectPlay interface IID probed
class TDPlay465 {
public:
    virtual long __stdcall QueryInterface(TGuid465* iid, void** out);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);
#endif
int sub_465270();   // moved to Source/gfx/rge_game_info.cpp

// Support for 0x420450: callees already matched in other TUs (duplicated as
// minimal declarations so the mangled symbols resolve), the guest tick stamp,
// the guest stats-table pointer and the 0x66EA48 accessor owner.
extern int g_664550;                  // last accepted tick stamp (0xFA gate)
#include "ui/C_pnl_btn.hpp"   // TButtonPanel::M_5C6880

#ifndef MATCHED_NATIVE
#pragma warning(default: 4035)
#endif

// 0x4205E0 (slot +0xD4) — mouse-move handler: with +0x2C set, poke the +0x1E8
// cursor object (0x48B5B0 when 0x48A870 reports it active, else 0x48B000(0))
// if +0x74 is set and +0x1F8 clear; unpack the message (0x41F780), forward
// it to slot +0x114 and run slot +0xD0. Always returns 1.
#ifndef MATCHED_NATIVE
#include "types/ui/C_cluster_48ACF0.h"
#endif

#ifndef MATCHED_NATIVE
// 0x4206A0 — key message: latch the key, repeat count and the Ctrl/Alt/Shift
// states; Alt+Alt/Space/F10 on our window is eaten while not minimized
// (option +0x894); Esc on the named top panel returns to the capture panel
// and resets the comm object's screens; then slot +0x118 handles the key.
extern int g_664304_4206A0;       // 0x664304 key
extern int g_664300_4206A0;       // 0x664300 repeat count
extern int g_6642fc_4206A0;       // 0x6642FC Ctrl down
extern int g_6642f8_4206A0;       // 0x6642F8 Alt down
extern int g_6642f4_4206A0;       // 0x6642F4 Shift down
#include "types/game/C_global_669558.h"
class V4206A0 {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51();
    virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55();
    virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59();
    virtual void s60(); virtual void s61(); virtual void s62(); virtual void s63();
    virtual void s64(); virtual void s65(); virtual void s66(); virtual void s67();
    virtual void s68(); virtual void s69();
    virtual int Key_118(int key, int count, int ctrl, int alt, int shift);   // +0x118
};
#endif

// 0x4208F0 — WM_PAINT/frame body (returns BOOL, four ignored-ish args; a1 is
// the hwnd for the final InvalidateRect). State 1 only validates. Otherwise
// runs 0x41F470 (stats slot 5), waits up to 100 ms on the +0x68 draw
// surface's GetBltStatus(DDGBS_CANBLT) in game states 4/6/7 (clearing +0x1F0
// on timeout), refreshes the 0x6645C4 +0x80 screen (slot 10), redraws the
// +0x1E8 mouse pointer, presents through the 0x66EA48 object or 0x41F540
// (slot 2), runs the once-a-second slot 80/82 hooks, flips (slot 3), and on
// the 0x6645AC cursor-change flag re-applies the pointer/class cursor.
// ---- 0x4208F0 paint/frame handler ----------------------------------------
#ifndef MATCHED_NATIVE
class T4208F0Upd { public: void M_5204C0(); void Set_520500(); };   // +0x80 child of 0x6645C4
class T4208F0Ptr { public: void Erase_48B300(); void Draw_48B000(int a1); void Reattach_48A670(int a1); void Enable_48B4F0(); };   // +0x1E8 mouse pointer
class TDDSurf4208F0 {
public:
    virtual void __stdcall Vt_00(); virtual void __stdcall Vt_01(); virtual void __stdcall Vt_02();
    virtual void __stdcall Vt_03(); virtual void __stdcall Vt_04(); virtual void __stdcall Vt_05();
    virtual void __stdcall Vt_06(); virtual void __stdcall Vt_07(); virtual void __stdcall Vt_08();
    virtual void __stdcall Vt_09(); virtual void __stdcall Vt_0A(); virtual void __stdcall Vt_0B();
    virtual void __stdcall Vt_0C();
    virtual long __stdcall GetBltStatus(unsigned long flags);
};
class TSink4208F0 {
public:
    virtual void Vt_00(); virtual void Vt_01(); virtual void Vt_02(); virtual void Vt_03();
    virtual void Vt_04(); virtual void Vt_05(); virtual void Vt_06(); virtual void Vt_07();
    virtual void Vt_08(int a1);
    virtual void Vt_09(); virtual void Vt_0A(); virtual void Vt_0B(); virtual void Vt_0C();
    virtual void Vt_0D(); virtual void Vt_0E(); virtual void Vt_0F(); virtual void Vt_10();
    virtual void Vt_11(); virtual void Vt_12(); virtual void Vt_13(); virtual void Vt_14();
    virtual void Vt_15();
};

#endif

// ---- 0x420FA0 per-second timing roll-over --------------------------------
// Thirty 0x20-byte timing slots live at +0x554 (slot 0 = whole frame, the
// 0x41C800 accumulator adds into .cur). Every unfrozen slot moves cur->last,
// cur2->last2 and restamps; the frame slot's last becomes the wall time since
// its stamp (or the summed slots). Slot 4 = frame minus summed, slot 9 =
// slot 2 minus slots 6+7; +0x548/+0x550/+0x54C become per-second rates of the
// +0x530/+0x538/+0x534 counters, slot 81 is dispatched, and with the 0x66457C
// timing log open on game state 4 one line of per-frame averages is written.
// Then the counters move to +0x53C..+0x544 and reset.
#ifndef MATCHED_NATIVE
struct TStat420FA0 {
    unsigned long cur;            // +0x00
    unsigned long last;           // +0x04
    unsigned long stamp;          // +0x08
    int sum;                      // +0x0C, counts toward the summed total
    int frozen;                   // +0x10
    int pad14;                    // +0x14
    unsigned long cur2;           // +0x18
    unsigned long last2;          // +0x1C
};
struct TVal420FA0 { char pad[8]; int v; };
struct TPlayer420FA0 { char pad[0x78]; TVal420FA0* a; TVal420FA0* b; };
struct TWorld420FA0 { char pad[0x10]; int f10; char pad14[0x48 - 0x14]; short count; char pad4a[2]; TPlayer420FA0** list; };
struct TApp420FA0 {
    char pad_00[0x41c];
    TWorld420FA0* world;          // +0x41C
    char pad_420[0x530 - 0x420];
    unsigned long n530;           // +0x530 frame counter
    unsigned long n534;           // +0x534
    unsigned long n538;           // +0x538
    unsigned long prev53c;        // +0x53C
    unsigned long prev540;        // +0x540
    unsigned long prev544;        // +0x544
    unsigned long rate548;        // +0x548
    unsigned long rate54c;        // +0x54C
    unsigned long rate550;        // +0x550
    TStat420FA0 st[30];           // +0x554
};
extern int __cdecl sub_5FD58E_fprintf(void* f, const char* fmt, ...);   // 0x5FD58E
extern int __cdecl sub_5FD481_fflush(void* f);                       // 0x5FD481

#endif

// ---- 0x41FAC0 window/message handler -------------------------------------
// The original receives the owning TRIBE_Game object as its first stack
// argument (0x5BB240 pushes the object together with hwnd/msg/wp/lp), so it is
// a free __stdcall handler rather than a thiscall slot. The message payload is
// spread across four ints: hwnd, msg, wParam, lParam.
class TRIBE_Game;   // sim/C_vt62C1E0.hpp (derives from RGE_Base_Game)
#ifdef MATCHED_NATIVE
class S45EA60 { public: void Clear_45EA60(); };
#endif
#include "ui/C_cluster_498F00.hpp"

// DefWindowProcA, IsIconic, IsWindow, GetFocus, GetParent, GetKeyState, GetWindowThreadProcessId:
// crt/win32_imports.hpp (the VC6 body calls them through the IAT and caches the
// GetWindowThreadProcessId slot in ebp, so they are dllimport).
extern "C" void __stdcall sub_45E930(void* obj);
extern "C" void __stdcall sub_45E8F0(void);
extern "C" void __stdcall sub_45F6F0(int a1, int a2, int a3);
extern "C" void __stdcall sub_48A610(void);
extern "C" void __stdcall sub_461CE0(int a1, int a2);

// vtable target reached through the 0x66EA48 accessor's +0x48 slot and the
// occasional key notification at +0xEC.
class TMsgSink41 {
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
    virtual int Vt_18(int hwnd, int msg, int wp, int lp);   // +0x48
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
    virtual void Vt_59();   // +0xEC
};

// The owning 0x61DF78/0x62C1E0 message-target vtable. Only the slots this
// handler reaches are given real signatures; the placeholders preserve the
// +0x00..+0x10C offsets.
class TWinProcObj {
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
    virtual void Vt_46();   // +0xB8 recenter helper
    virtual void Vt_47();   // +0xBC restore helper
    virtual void Vt_48();
    virtual void Vt_49();
    virtual void Vt_50();
    virtual void Vt_51();
    virtual void Vt_52();   // +0xD0 no-arg refresh
    virtual int Vt_53(int hwnd, int msg, int wp, int lp);  // +0xD4 mouse
    virtual int Vt_54(int hwnd, int msg, int wp, int lp);  // +0xD8
    virtual int Vt_55(int hwnd, int msg, int wp, int lp);  // +0xDC key/char
    virtual int Vt_56(int hwnd, int msg, int wp, int lp);  // +0xE0
    virtual int Vt_57(int hwnd, int msg, int wp, int lp);  // +0xE4
    virtual int Vt_58(int hwnd, int msg, int wp, int lp);  // +0xE8
    virtual int Vt_59(int hwnd, int msg, int wp, int lp);  // +0xEC focus
    virtual int Vt_60(int hwnd, int msg, int wp, int lp);  // +0xF0 activate
    virtual int Vt_61(int hwnd, int msg, int wp, int lp);  // +0xF4
    virtual int Vt_62(int hwnd, int msg, int wp, int lp);  // +0xF8
    virtual int Vt_63(int hwnd, int msg, int wp, int lp);  // +0xFC size
    virtual int Vt_64(int hwnd, int msg, int wp, int lp);  // +0x100
    virtual int Vt_65(int hwnd, int msg, int wp, int lp);  // +0x104
    virtual int Vt_66(int hwnd, int msg, int wp, int lp);  // +0x108 close
    virtual int Vt_67(int hwnd, int msg, int wp, int lp);  // +0x10C destroy
};

static int WinTime() { return g_61C3C8 != 0 ? (int)g_61C3C8() : 0; }

// 0x41FAC0 — window-procedure message dispatcher for the 0x61DF78/0x62C1E0
// object. The 0x66EA48 accessor's +0x48 slot gets first refusal (it consumes
// WM_MOUSEMOVE/WM_SIZE payloads); panes at +0x80/+0x84 also receive every
// message. The handler then classifies hwnd/msg/wParam/lParam through the full
// WM_ switch: key and char messages (+0xDC), mouse messages (+0xD4/+0xD8),
// activate (+0xF0 with the +0xB8/+0xBC helpers and 0x6645A8 cursor latch),
// focus (+0xEC), close (+0x108), destroy (+0x10C), size (+0xFC), set/window
// position (+0xE0..+0x104), and the 0x664508/0x6645C0/0x6645A8/0x66454C/
// 0x664550/0x6645AC globals. Unhandled routes return DefWindowProcA.
// VC6 path: byte-exact. The EH frame comes from the WM_KEYUP (PrintScreen /
// Ctrl+F12) `new` of the 0x20-byte 0x520720 object. Order-sensitive details:
// the GetWindowThreadProcessId pair must be one comparison with the lParam
// call on the left (that is what caches the IAT slot in ebp and spills hwnd),
// and the shared single epilogue only appears when compiled in this full TU
// (a one-function scratch TU clones the EH epilogue into every return).
// MATCHED_NATIVE keeps the earlier host body below.
#ifndef MATCHED_NATIVE
class T461CE0 { public: void Snapshot_461CE0(int a1, int a2); };
class TDraw41FA {
public:
    void Restore_45E930();
    void Clear_45EA60();
    void Clear_45E8F0();
    void M_45F6F0(int a1, int a2, char* a3);
};
class TKeyDlg41FA {
public:
    TKeyDlg41FA(void* owner, char* text, int id);   // 0x520720
    ~TKeyDlg41FA();                                 // 0x520740
    int M_5207B0(int a1, int a2, int a3);
    void Play_520A80(int a1);
    int pad[8];
};
class T48A610w { public: void Detach_48A610(); };

#endif

#include "engine-late/C_vt62D238.hpp"

#include "ui/C_vt622368.hpp"   // folded: T4207F0Player
#include "game/C_global_66451C.hpp"
extern int g_6645b0;

// ---- RGE_Base_Game members moved from app/free_app.cpp (address order) ----

class Td41c330 {
public:
    void Other_41c330();
};

// 0x41C800 — per-slot 32-byte stats block, accumulate and update high-water.
struct S41C800Stats {
    char pad_00[0x554];
    unsigned accumulated;        // 0x554
    char pad_558[0x568 - 0x558];
    unsigned last;               // 0x568
    unsigned high_water;         // 0x56c
};

// 0x41EFE0 — six-argument dialog font setup. Retrieve the dialog text into
// buf[0x100] through vtable slot +0x24 (0x65,buf,0x100), convert its charset
// byte via the matched 0x5FD067, build the 0x3C-byte LOGFONT-like font
// (height = -g_61C1A4(a3,0x60,0x48); width/escapement/orientation 0; weight
// a4; italic a6; underline 0; strikeout a5; charset the converted byte;
// out/clip precision 0; quality/pitch 2; facename copied from a2), then pass
// &font to g_61C03C.
class T41EFE0Font {
public:
    int lfHeight;                 // +0x00
    int lfWidth;                  // +0x04
    int lfEscapement;             // +0x08
    int lfOrientation;            // +0x0C
    int lfWeight;                 // +0x10
    unsigned char lfItalic;       // +0x14
    unsigned char lfUnderline;    // +0x15
    unsigned char lfStrikeOut;    // +0x16
    unsigned char lfCharSet;      // +0x17
    unsigned char lfOutPrecision; // +0x18
    unsigned char lfClipPrecision;// +0x19
    unsigned char lfQuality;      // +0x1A
    unsigned char lfPitchAndFamily; // +0x1B
    char lfFaceName[0x20];        // +0x1C
};

// sub_41F5F0 (VA 0x41F5F0, 0x11 bytes) - member: calls the global function
// pointer 0x61C2F4 with (field_28, 0x10, 0, 0).

// 0x41F6A0 — 12-byte record table lookup.

// sub_41F6E0 (VA 0x41F6E0) - member getter over the int array at +0x8c, bounded
// by the signed word count at +0x88; 0 when null/out of range.

// 0x41F840 — validated short index into a record's pointer array.

// 0x41F880 — search a fixed nine-entry integer slot set.

// 0x41FAA0 — forward an int through the object at +0x1e8.

#undef F41ED90
#undef U421320
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

// ---- from Source/app/C_cluster_41F470.cpp
// Basegame (RGE_Base_Game, app/C_vt61DF78.hpp) window/session handlers
// 0x41F470/0x41F540, all __stdcall thunks.
#include "app/C_vt61DF78.hpp"
#include "crt/win32_imports.hpp"

// 0x41F470 — window/session state handler. When +0x2C is clear it runs the
// 0x41F540 handoff and releases +0x28; otherwise it checks 0x61C2A0, and when
// +0x30 is clear attempts 0x61C29C and the 0x45EF10 update. The nonzero +0x30
// path switches on (0x45E930 & 0xff): 1 returns 0, 2 runs the matched
// 0x45EA60 clear + 0x422420 mark and returns 1, 3 releases +0x28 and 0x61C2EC,
// and any other value returns 1.
extern void (__stdcall *g_61C298)(void* a1, int a2);
extern int (__stdcall *g_61C29C)(void* a1, void* a2, int a3);
#include "gfx/C_cluster_45DF20.hpp"   // +0x68 DirectDraw device (ctor 0x45DDB0)

// ---- from Source/app/C_cluster_48B300_member_1E8.cpp
// 0x41F920 — basegame (RGE_Base_Game, app/C_vt61DF78.hpp) dialog teardown:
// release the +0x1F4 cursor latch through the 0x61C284/0x61C288 slots, or
// the +0x1E8 mouse pointer's 0x48B490 when +0x74 is set and +0x1F8 clear.
#include "app/C_vt61DF78.hpp"
#include "crt/win32_imports.hpp"

// +0x1E8 mouse pointer (TMousePointer) method the body calls (lifted only).
#include "types/ui/C_cluster_48B300.h"

// ---- from Source/game/C_cluster_421820.cpp
// Basegame (RGE_Base_Game, app/C_vt61DF78.hpp) accessor(s).
#include "app/C_vt61DF78.hpp"

// ---- from Source/game/C_cluster_421880.cpp
// Basegame (RGE_Base_Game, app/C_vt61DF78.hpp) accessor(s).
#include "app/C_vt61DF78.hpp"

// ---- from Source/game/C_cluster_421430.cpp
// Basegame (RGE_Base_Game, app/C_vt61DF78.hpp) accessor(s).
#include "app/C_vt61DF78.hpp"


#define CV_I32(o) (*(int*)((char*)this + (o)))
#define CV_U16(o) (*(unsigned short*)((char*)this + (o)))
#define CV_U8(o) (*(unsigned char*)((char*)this + (o)))
#define CV_PTR(o) (*(char**)((char*)this + (o)))
#ifdef MATCHED_NATIVE
#define CV_CFG() ((char*)cv_config_ptr)
#endif
#ifndef MATCHED_NATIVE
#define CV_CFG() (*(char**)((char*)this + 0x24))
#endif
#ifdef MATCHED_NATIVE
#define CV_REGCTX() ((TRegistry*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (this->registry_1D4)
#endif
#pragma intrinsic(memset)
// 0x41B760 — base (application, vtable 0x61DF78) constructor body, entered as
// a thiscall member by the 0x5B0EC0 constructor. Owner is really RGE_Base_Game
// (it installs vtable 0x61DF78); parked here with its only caller. Matched
// once the 0x9DC store preceded the vtable store, the 0x530.. block was nine
// plain stores (a loop turns into rep stosd), the 0xFFFF words were signed
// short -1 (so VC6 shares one -1 register with the +8..+18 dwords) and those
// five dwords were a loop. memset/strcpy are the inline intrinsics here.
MATCH_FUNC(0x41B760)
RGE_Base_Game* RGE_Base_Game::M_41B760(void* parent, int flag)
{
    int i;
#ifdef MATCHED_NATIVE
    ++g_cvt_ctor41_hits;
#endif

    CV_I32(0x1c) = 0;
    CV_I32(0x44) = -1;
    CV_I32(0x48) = -1;
    CV_I32(0x4c) = -1;
    CV_I32(0x50) = -1;
    CV_I32(0x58) = 0;
    CV_I32(0x9dc) = 0;
    *(unsigned int*)this = 0x61df78;
    memset((char*)this + 0xa10, 0, 0x24);
    memset((char*)this + 0x924, 0, 0xb0);
    memset((char*)this + 0x1078, 0, 0x14);
    CV_I32(0x5c) = 0;
    Set924Raw_421A70(0x40000000);
    Set928_421A60(0);
    Set9D4_421AB0(0);
    Set9D8_421AC0(0);
    M_421AD0(1);
    M_421AF0(0);
    M_421B10(0x60, 0x60, 8);
    Set9AE_421B40(0);
    Set9B0_421B50(1);
    Set9B1_421B70(1);
    Set9B2_421B80(1);
    Set108C_421CE0(1.5f);
    Set9CC_421CD0(1.5f);
    ClearC9_421D30();
    ClearCA_421D40();
    Clear9B4_421BA0(0);
    Set9BE_421C20(2);
    for (i = 0; i < 9; i++)
    {
        Set_421C00(i, 0);
        SetBit_421BB0(i, 0);
        M_421BD0(i, 0);
        Set_421C30(i, 1);
    }
    Set1094_421C50(2);
    Set_421C60(2);
    Set9B3_421B90(4);
    M_421A80(g_str_empty_662BE0);

    g_game_6645c4 = (TRIBE_Game*)this;
    *(void**)&this->progInfo_24 = parent;
#ifdef MATCHED_NATIVE
    cv_config_ptr = parent;
#endif
    CV_I32(0x28) = 0;
    CV_I32(0x2c) = 0;
    CV_I32(0x30) = 1;
    CV_I32(0x34) = 0;
    CV_I32(0x3c) = 0;
    g_lang_dll_664510 = 0;
    CV_I32(0x54) = 0;
    CV_I32(0x60) = 0;
    CV_I32(0x64) = 0;
    CV_I32(0x68) = 0;
    CV_I32(0x6c) = 0;
    CV_U8(0x70) = 2;
    CV_I32(0x74) = 0;
    CV_I32(0x7c) = 0;
    CV_I32(0x80) = 0;
    CV_I32(0x84) = 0;
    CV_U16(0x88) = 0;
    CV_I32(0x8c) = 0;
    CV_I32(0x90) = 0;
    for (i = 0; i < 5; i++)
    {
        CV_I32(0x1064 + i * 4) = 0;
        CV_U8(0xb50 + i * 0x104) = 0;
    }
    CV_U8(0x94) = 0;
    CV_I32(0x98) = 0;
    CV_I32(0x9c) = 0;
    CV_I32(0xa0) = 0;
    CV_U8(0xa4) = 0;
    CV_I32(0x1a8) = 0;
    CV_I32(0x1ac) = 0;
    CV_I32(0x1b0) = 0;
    g_saved_game_list_66450c = 0;
    CV_I32(0x1c8) = 0;
    CV_I32(0x1cc) = 0;
    CV_I32(0x1d0) = 0;
    CV_I32(0x1b4) = 0;
    CV_I32(0x1bc) = 0;
    CV_I32(0x1c0) = 0;
    CV_I32(0x1c4) = 1;
    CV_I32(0x1b8) = 0;
    CV_I32(0xb44) = 0;
    CV_I32(0x1d4) = 0;
    CV_I32(0x1d8) = 0;
    CV_I32(0x1dc) = 0;
    CV_I32(0x1e0) = 0;
    CV_I32(0x1e4) = 0;
    CV_I32(0x1e8) = 0;
    CV_I32(0x1ec) = 0;
    CV_I32(0x1f0) = 0;
    CV_I32(0x1f4) = 1;
    CV_I32(0x1f8) = 1;
    CV_I32(0x1fc) = g_61C308(0, 0x7f00);
    CV_U16(0x208) = 0;
    CV_I32(0x20c) = 0;
    g_61C1B4(0x105, this->installDir_210);
    strcpy((char*)this + 0x315, g_str_language_dll_64D58C);
    CV_I32(0x41c) = 0;
    CV_I32(0x420) = 1;
    this->field_424 = -1;
    CV_U16(0x426) = 0;
    CV_U8(0x428) = 0;
    this->editorTerrain_42A = -1;
    this->editorElevation_42C = -1;
    CV_U16(0x42e) = 1;
    CV_U8(0x430) = 0;
    CV_I32(0x530) = 0;
    CV_I32(0x534) = 0;
    CV_I32(0x538) = 0;
    CV_I32(0x53c) = 0;
    CV_I32(0x540) = 0;
    CV_I32(0x544) = 0;
    CV_I32(0x548) = 0;
    CV_I32(0x54c) = 0;
    CV_I32(0x550) = 0;
    CV_I32(0x920) = 0;
    for (i = 0; i < 0x1e; i++)
    {
        CV_I32(0x554 + i * 0x20) = 0;
        CV_I32(0x558 + i * 0x20) = 0;
        CV_I32(0x55c + i * 0x20) = 0;
        CV_I32(0x568 + i * 0x20) = 0;
        CV_I32(0x56c + i * 0x20) = 0;
        CV_I32(0x570 + i * 0x20) = 0;
        CV_I32(0x560 + i * 0x20) = 0;
        CV_I32(0x564 + i * 0x20) = 0;
    }
    CV_I32(0x914) = 0;
    CV_I32(0x918) = 0;
    CV_I32(0x91c) = 0;
    CV_I32(0x9e0) = 1;
    CV_I32(0x40) = 0;
    g_669558 = 0;
    g_66452c = *(int*)(CV_CFG() + 0x410);
    g_664528 = 0;
    g_chat_log_664524 = 0;
    g_comm_handler_664520 = 0;
    g_registry_66451C = 0;
    g_664518 = 0;
    g_664514 = 0;
    CV_I32(0x20) = 0;
    for (i = 0; i < 9; i++)
    {
        CV_I32(0x9e4 + i * 4) = 0;
        CV_U8(0x1095 + i) = 0;
    }
    for (i = 0; i < 5; i++)
        CV_I32(8 + i * 4) = -1;
    CV_I32(0xb38) = 0;
    CV_I32(0xb48) = 1;
    CV_I32(0x10a0) = 0;
    CV_I32(0x108c) = 0x3fc00000;
    CV_I32(0x1090) = 3;
#ifdef MATCHED_NATIVE
    // 64-bit host: rewrite the full parent pointer (the +0x28 store above
    // clobbered its upper half); native callers read it via cv_config_ptr.
    *(void**)&this->progInfo_24 = parent;
#endif
    if (!((RGE_Base_Game*)(void*)this)->RGE_Base_Game::SetupRegistry_41DC10())
    {
        CV_I32(0x60) = 0xe;
        return this;
    }
    g_registry_66451C = registry_1D4;
    if (!((RGE_Base_Game*)(void*)this)->RGE_Base_Game::slot37_41DC80())
    {
        CV_I32(0x60) = 0xf;
#ifdef MATCHED_NATIVE
        g_cvt_dc10_status = 0xf;
#endif
        return this;
    }
    g_669558 = CV_I32(0x1c8);
    if (flag != 0 && !((RGE_Base_Game*)(void*)this)->RGE_Base_Game::Setup_41BC80() && CV_I32(0x60) == 0)
        CV_I32(0x60) = 1;
    CV_I32(0xa08) = 0;
    CV_I32(0xa0c) = 0;
    CV_U8(0x4) = 0xff;
#ifdef MATCHED_NATIVE
    g_cvt_dc10_status = CV_I32(0x60);
#endif
    return this;
}
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#pragma function(memset)

MATCH_FUNC(0x41BC00)
void RGE_Base_Game::SetGameMode_41BC00(int v)
{
    this->gameMode_1D8 = v;
}

MATCH_FUNC(0x41BC10)
void RGE_Base_Game::M_41BC10(int a, int b, int c, int d, int e)
{
    (void)a; (void)b; (void)c; (void)d; (void)e;
}

MATCH_FUNC(0x41BC20)
int RGE_Base_Game::M_41BC20()
{
    return 1;
}

MATCH_FUNC(0x41BC30)
int RGE_Base_Game::HandleMouse_41BC30(int a, int b, int c, int d, int e, int f)
{
    (void)a; (void)b; (void)c; (void)d; (void)e; (void)f;
    return 1;
}

MATCH_FUNC(0x41BC40)
int RGE_Base_Game::HandleKey_41BC40(int a, int b, int c, int d, int e)
{
    (void)a; (void)b; (void)c; (void)d; (void)e;
    return 1;
}

MATCH_FUNC(0x41BC50)
int RGE_Base_Game::CommNotify_41BC50(int a, int b)
{
    (void)a; (void)b;
    return 1;
}

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
MATCH_FUNC(0x41BC60)
RGE_Base_Game* RGE_Base_Game::D_41BC60(int flags)
{
    ((Td41c330*)this)->Other_41c330();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
// 0x41BC80 (slot +0x74) — real device/window/menu bring-up. This is the full
// original control flow: timeGetTime seed, registry resolution/option reads,
// the +0x158 order/name call, the 0x41F200/0x41F3A0/0x422180/0x465270 gates,
// SystemParametersInfoA mouse-speed probes, 0x41F0C0, the +0x7C/+0x80/+0x84
// window init slots, the +0xAC/+0x154/+0x8C/+0xA0/+0x98/+0x9C/+0xA4/+0xA8
// screen init slots, the 0x274 object at +0x1B0, +0xB0/+0x0C/+0xB4/+0xFC, the
// ShowWindow/SetFocus/SetTimer window show, and the +0x1C/+0x20 path objects.
// Every large init slot is a WIP success contract here; window creation and
// the two menu-screen allocations are real.
//
// VC6 path (#ifndef MATCHED_NATIVE): the complete original logic, recovered
// from the asm. Corrections vs the host body: the slots are virtual calls in
// this order: +0x78, +0x158, +0x7C(5) +0x80(6) +0x84(7 if unset) +0x88(0x11)
// +0xAC(7) +0x154(7) +0x8C(8) +0xA0(0xA) +0x98(0x10) +0x9C(9) +0xA4(0xB)
// +0xA8(0xC), new 0x462B50 -> 0x664514 (not +0x1B0), +0xB0(0xD), +0x0C(0),
// +0xB4, +0xFC(hwnd,0,0,0); speed key absent -> 0x4BD830 + rand() written back
// to the registry, 0x421F90(band 1/2/3) and the +0x8F8 word saved; LoadLibraryA
// fail = code 1; GlobalMemoryStatus < 28MB = code 0x17, < 62MB with
// AvailPhys+AvailPageFile < 64MB sets 0x664538; SPI(0x53)/(0x55) for +0x58;
// the tail sprintf/strcpy's the 0x409A10 name, calls 0x4378C0, news
// 0x4647C0 (+0x1C) and 0x4CFAC0 (+0x20) and fopen()s the 0x66457C log.
// Byte-exact in this TU. The EH-state resets became immediates once
// sprintf/fopen were declared extern "C" (nothrow under /GX), and the
// 0x664520->+0x160C load needs its own local to land in eax.
// NOTE: in a one-function scratch TU VC6 instead clones the EH epilogue into
// every `return 0` (2096 bytes); in this full TU it shares one epilogue as
// the original does, so always measure this function in the real file.
// The `avail` local (PageFile + Phys) is what gives `add eax,edx`.
enum { kSymPad41BC80_0, kSymPad41BC80_1, kSymPad41BC80_2, kSymPad41BC80_3, kSymPad41BC80_4, kSymPad41BC80_5, kSymPad41BC80_6, kSymPad41BC80_7, kSymPad41BC80_8, kSymPad41BC80_9, kSymPad41BC80_10, kSymPad41BC80_11, kSymPad41BC80_12, kSymPad41BC80_13, kSymPad41BC80_14, kSymPad41BC80_15, kSymPad41BC80_16, kSymPad41BC80_17, kSymPad41BC80_18, kSymPad41BC80_19, kSymPad41BC80_20 };   // keeps 0x41BC80 at its best C1 symbol numbering (structure pass 4: the TU040 merge and the folds move it; 1..40 enumerators all match, 0 swaps the avail loads at +0x2A4)
MATCH_FUNC(0x41BC80)
int RGE_Base_Game::Setup_41BC80()
{
#ifndef MATCHED_NATIVE
    MemStatApp ms;
    char buf[0x104];
    srand_5FCA3B(timeGetTime());
    switch (APPV->reg_1d4->ReadInt_4BE080(1, g_str_screen_size_64D67C))
    {
    case 0x280:
    case 0x320:
        APPV->cfg_24->f8f4 = 0x320;
        APPV->cfg_24->f8fc = 0x258;
        break;
    case 0x400:
        APPV->cfg_24->f8f4 = 0x400;
        APPV->cfg_24->f8fc = 0x300;
        break;
    case 0x500:
        APPV->cfg_24->f8f4 = 0x500;
        APPV->cfg_24->f8fc = 0x400;
        break;
    }
    int speed = APPV->reg_1d4->ReadInt_4BE080(1, g_str_graphics_detail_level_64D664);
    if (speed != -1)
    {
        M_421F90(speed);
    }
    else
    {
        int cpu = APPV->reg_1d4->ReadInt_4BE080(0, g_str_processor_speed_64D654);
        if (cpu == -1)
        {
            cpu = (int)CpuSpeed_4BD830();
            APPV->reg_1d4->WriteInt_4BDF50(0, g_str_processor_speed_64D654, cpu);
        }
        if (cpu < 0xd2)
            M_421F90(1);
        else if (cpu < 0x136)
            M_421F90(2);
        else
            M_421F90(3);
        APPV->reg_1d4->WriteInt_4BDF50(1, g_str_graphics_detail_level_64D664, APPV->cfg_24->w8f8);
    }
    if (APPV->reg_1d4->ReadInt_4BE080(1, g_str_rollover_text_64D644) == 2)
        APPV->fb48 = 0;
    else
        APPV->fb48 = 1;
    int v = APPV->reg_1d4->ReadInt_4BE080(1, g_str_mouse_style_64D638);
    if (v == 2)
        APPV->cfg_24->w8e0 = 2;
    else if (v == 1)
        APPV->cfg_24->w8e0 = 1;
    v = APPV->reg_1d4->ReadInt_4BE080(1, g_str_game_speed_64D62C);
    if (v > 0 && v <= 0xa0)
        APPV->f108c = v * g_flt_0_1_61E0D4;
    v = APPV->reg_1d4->ReadInt_4BE080(1, g_str_mp_game_speed_64D61C);
    if (v > 0 && v <= 0x14)
        APPV->f9cc = v * g_flt_0_1_61E0D4;
    v = APPV->reg_1d4->ReadInt_4BE080(1, g_str_difficulty_64D610);
    if (v >= 1 && v <= 5)
        APPV->f1090 = v - 1;
    v = APPV->reg_1d4->ReadInt_4BE080(1, g_str_scroll_speed_64D600);
    if (v >= 10 && v <= 200)
    {
        APPV->cfg_24->f8cc = v;
        APPV->cfg_24->f8d4 = v;
    }
    if (!APPV->v30())
    {
        APPV->field_60 = 2;
        return 0;
    }
    g_lang_dll_664510 = LoadLibraryA(APPV->dll_315);
    if (g_lang_dll_664510 == 0)
    {
        APPV->field_60 = 1;
        return 0;
    }
    GlobalMemoryStatus(&ms);
    if (ms.dwTotalPhys < 0x1c00000)
    {
        APPV->field_60 = 0x17;
        return 0;
    }
    if (ms.dwTotalPhys < 0x3e00000)
    {
        unsigned long avail = ms.dwAvailPageFile + ms.dwAvailPhys;
        if (avail < 0x4000000)
            g_low_memory_664538 = 1;
    }
    APPV->v86();
    if (APPV->cfg_24->f87c && !CheckExpiry_41F200())
    {
        APPV->field_60 = 3;
        return 0;
    }
    if (APPV->cfg_24->f88c && !M_41F3A0())
    {
        APPV->field_60 = 4;
        return 0;
    }
    if (!M_422180("NODXCHECK") && !sub_465270())
    {
        APPV->field_60 = 0x14;
        return 0;
    }
    SystemParametersInfoA(0x10, 0, &APPV->f54, 0);
    if (APPV->f54)
        SystemParametersInfoA(0x11, 0, 0, 2);
    SystemParametersInfoA(0x53, 0, &APPV->f58, 0);
    if (APPV->f58)
        SystemParametersInfoA(0x55, 0, 0, 2);
    APPV->f9e0 = CheckCD_41F0C0(0);
    if (!APPV->v31()) { APPV->field_60 = 5; return 0; }
    if (!APPV->v32()) { APPV->field_60 = 6; return 0; }
    if (!APPV->v33())
    {
        if (!APPV->field_60)
            APPV->field_60 = 7;
        return 0;
    }
    if (!APPV->v34()) { APPV->field_60 = 0x11; return 0; }
    if (!APPV->v43()) { APPV->field_60 = 7; return 0; }
    if (!APPV->v85()) { APPV->field_60 = 7; return 0; }
    if (!APPV->v35()) { APPV->field_60 = 8; return 0; }
    if (!APPV->v40()) { APPV->field_60 = 0xa; return 0; }
    if (!APPV->v38()) { APPV->field_60 = 0x10; return 0; }
    if (!APPV->v39()) { APPV->field_60 = 9; return 0; }
    if (!APPV->v41()) { APPV->field_60 = 0xb; return 0; }
    if (!APPV->v42()) { APPV->field_60 = 0xc; return 0; }
    *(T462B50**)&g_664514 = new T462B50();
    if (*(T462B50**)&g_664514 == 0)
        return 0;
    if (!APPV->v44()) { APPV->field_60 = 0xd; return 0; }
    APPV->v3(0);
    APPV->v45();
    APPV->v63((int)APPV->hwnd_28, 0, 0, 0);
    APPV->f2c = 1;
    ShowWindow(APPV->hwnd_28, 5);
    UpdateWindow(APPV->hwnd_28);
    M_41F8B0();
    APPV->f64 = SetTimer(APPV->hwnd_28, 1, 0x32, 0);
    v = APPV->M_409A10();
    if (v > 0)
        sub_5FCE14_sprintf(buf, g_str_player_d_nfo_64D5E4, v);
    else
        strcpy(buf, g_str_player_nfo_64D5D8);
    int k160c = g_comm_handler_664520->log_160c;   // a local: eax, not edx
    sub_4378C0(k160c, 5, g_str_creating_new_rge_game_info_64D5BC);
    APPV->f1c = new T4647C0(buf);
    sub_5FCE14_sprintf(buf, g_str_s_scenario_inf_64D5AC, APPV->cfg_24->path_d44);
    APPV->f20 = new T4CFAC0(buf);
    if (g_log_fps_66457C)
    {
        g_fps_log_664580 = sub_5FCE01_fopen(g_str_c_fps_txt_64D59C, g_str_w_64D5A8);
        if (g_fps_log_664580 == 0)
            g_log_fps_66457C = 0;
    }
    return 1;
#else
#ifdef MATCHED_NATIVE
    ++g_cvt_41bc80_hits;
#endif
    // timeGetTime -> 0x5FCA3B seed
    srand_5FCA3B(g_61C3C8());

    // resolution selection from the registry "+0x???" key
    int res = RegGet(1, g_str_screen_size_64D67C);
    if (res == 0x280 || res == 0x320)
    {
        if (Cfg() != 0) { *(int*)(Cfg() + 0x8f4) = 0x320; *(int*)(Cfg() + 0x8fc) = 0x258; }
    }
    else if (res == 0x400)
    {
        if (Cfg() != 0) { *(int*)(Cfg() + 0x8f4) = 0x400; *(int*)(Cfg() + 0x8fc) = 0x300; }
    }
    else if (res == 0x500)
    {
        if (Cfg() != 0) { *(int*)(Cfg() + 0x8f4) = 0x500; *(int*)(Cfg() + 0x8fc) = 0x400; }
    }

    // game speed option: "..." else default 0xD2, selected into three bands
    int speed = RegGet(1, g_str_graphics_detail_level_64D664);
    if (speed != -1)
    {
        g_65E3C0 = speed;
        if (Cfg() != 0) *(short*)(Cfg() + 0x8f8) = (short)speed;
    }
    else
    {
        speed = 0xd2;
    }
    int band = (speed < 0xd2) ? 1 : ((speed < 0x136) ? 2 : 3);
    if (Cfg() != 0) *(short*)(Cfg() + 0x8f8) = (short)band;

    // difficulty flag -> config +0x8E0 word
    int diff = RegGet(1, g_str_mouse_style_64D638);
    if (Cfg() != 0)
        *(short*)(Cfg() + 0x8e0) = (diff == 2) ? 2 : 1;

    // unit speed / game speed floats (registry reads, 0x61E0D4 scale)
    int us = RegGet(1, g_str_game_speed_64D62C);
    if (us > 0 && us <= 0xa0)
    {
        this->field_108C = (float)us * g_flt_0_1_61E0D4;
    }
    int gs = RegGet(1, g_str_mp_game_speed_64D61C);
    if (gs > 0 && gs <= 0x14)
    {
        this->field_9CC = (float)gs * g_flt_0_1_61E0D4;
    }

    // difficulty scale index 1..5 -> +0x1090 = value-1
    int dscale = RegGet(1, g_str_difficulty_64D610);
    if (dscale >= 1 && dscale <= 5)
        this->field_1090 = dscale - 1;

    // scroll speed 10..200 -> config +0x8CC/+0x8D4
    int scroll = RegGet(1, g_str_scroll_speed_64D600);
    if (scroll >= 0xa && scroll <= 0xc8 && Cfg() != 0)
    {
        *(int*)(Cfg() + 0x8cc) = scroll;
        *(int*)(Cfg() + 0x8d4) = scroll;
    }

    // +0x78: config parse
    if (!this->RGE_Base_Game::ParseCommandLine_41D070())
    {
        errorCode_60 = 2;
        return 0;
    }

    // LoadLibraryA(config path) — headless boot can skip the DLL load gate.
    g_lang_dll_664510 = 1;

    // GlobalMemoryStatus gates 28MB/62MB; headless memory report is large.
    {
        unsigned int mem[0x10];
        memset(mem, 0, sizeof mem);
        mem[0] = sizeof mem;
        mem[1] = 0x10;                 // 64MB-ish load percentage
        mem[2] = 0x3f00000;            // total physical bytes (>= 0x3E00000)
        Native_GlobalMemoryStatus(mem);
    }

    // +0x158: order/name slot (matched 0x4378C0: no-op)

    // 0x41F200 when config +0x87C is set
    if (CfgI(0x87c) != 0)
    {
        if (!this->CheckExpiry_41F200())
        {
            errorCode_60 = 3;
            return 0;
        }
    }
    // 0x41F3A0 when config +0x88C is set
    if (CfgI(0x88c) != 0)
    {
        if (!this->M_41F3A0())
        {
            errorCode_60 = 4;
            return 0;
        }
    }
    // 0x422180(config +0x5F4 string) else the 0x465270 fallback: the matched
    // body reads the basegame object through the guest +0x24 pointer, which the
    // 64-bit native layout cannot share, so the WIP bring-up takes the success
    // branch and skips the fallback probe.
    (void)0;

    // mouse-speed probes: SystemParametersInfoA(0x10), conditional 0x11
    {
        int ms = 0;
        if (Native_SystemParameters(0x10, 0, &ms, 0) != 0)
        {
            *(int*)((char*)this + 0x54) = ms;
            if (ms != 0)
                Native_SystemParameters(0x11, 0, 0, 2);
        }
        if (Native_SystemParameters(0x10, 0, &ms, 0) != 0)
        {
            *(int*)((char*)this + 0x58) = ms;
            if (ms != 0)
                Native_SystemParameters(0x11, 0, 0, 2);
        }
    }

    // 0x41F0C0(0) -> +0x9E0
    this->profileReady_9E0 = this->CheckCD_41F0C0(0);

    // +0x7C register class, +0x80 create window, +0x84 setup
    if (!this->RGE_Base_Game::RegisterWindowClass_41D5D0())
    {
        errorCode_60 = 5;
        return 0;
    }
    if (!this->RGE_Base_Game::CreateMainWindow_41D6A0())
    {
        errorCode_60 = 6;
        return 0;
    }
    if (!this->RGE_Base_Game::SetupDrawSystem_41D7F0())
    {
        if (errorCode_60 == 0)
            errorCode_60 = 7;
        return 0;
    }

    // +0xAC early panel bootstrap, +0x154 sound/state, +0x8C, then screens
    if (!this->RGE_Base_Game::LoadShapes_41E4A0())
    {
        errorCode_60 = 0x11;
        return 0;
    }
    if (!this->RGE_Base_Game::SetupMapSaveArea_422340())
    {
        errorCode_60 = 7;
        return 0;
    }
    if (!this->RGE_Base_Game::SetupMouse_41DAA0())
    {
        errorCode_60 = 7;
        return 0;
    }
    if (!this->RGE_Base_Game::SetupSound_41E070())
    {
        errorCode_60 = 8;
        return 0;
    }
    if (!this->RGE_Base_Game::slot38_41DBA0())
    {
        errorCode_60 = 0x10;
        return 0;
    }
    if (!this->RGE_Base_Game::SetupComm_41DE50())
    {
        errorCode_60 = 9;
        return 0;
    }
    if (!this->RGE_Base_Game::SetupFonts_41E760())
    {
        errorCode_60 = 0xb;
        return 0;
    }
    if (!this->RGE_Base_Game::LoadSounds_41E5D0())
    {
        errorCode_60 = 0xc;
        return 0;
    }

    // 0x274 pregame object at +0x1B0 / g_664514 (matched 0x462B50 ctor)
    {
        S462B50* obj = (S462B50*)(size_t)new_5F8F60(0x274);
        if (obj != 0)
        {
            obj->Init_462B50();
            this->comm_1B0 = obj;
            g_664514 = (int)(size_t)obj;
        }
        else
            return 0;
    }

    // +0xB0 post-object init
    if (!this->RGE_Base_Game::SetupBlankScreen_41EA60())
    {
        errorCode_60 = 0xd;
        return 0;
    }

    // +0x0C SetInt(0) and +0xB4 Init_41EB30
    SetGameMode_41BC00(0);
    Init_41EB30();

    // +0xFC child/scroll init (0,0,0,window)
    if (!this->RGE_Base_Game::OnSize_420D10(0, 0, 0, ((int)this->hwnd_28)))
        return 0;    // the original does not raise the status here

    // ShowWindow(hwnd,5), UpdateWindow(hwnd), SetFocus(hwnd), SetTimer(...)
    {
        int hwnd = ((int)this->hwnd_28);
        Native_ShowWindow(hwnd, 5);
        Native_UpdateWindow(hwnd);
        Native_SetFocus(hwnd);
        *(int*)((char*)this + 0x64) = Native_SetTimer(hwnd, 1, 0x32, 0);
    }

    // 0x41F8B0 display helper is still field-dependent; skip.

    // +0x1C / +0x20 path objects (0x4647C0 / 0x4CFAC0) are still lifted. The
    // original also calls 0x5FCE01 to format a startup log path; skip both.
    return 1;
#endif
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
// The +0x20C record loop reads the table through `rp`, a named field pointer
// declared after mode_1d8: its symbol id (7) makes C2 put the table base first,
// the original [base+off] SIB order (docs/matching.md, "SIB base/index order").
MATCH_FUNC(0x41C330)
void V41C330::Dtor_41C330()
{
    V41C330* v = this;
    char help[0x100];
    char name[260];
    v->vtbl = (void*)0x61df78;
    if (v->map_68)
        v->reg_1d4->WriteInt_4BDF50(1, "Screen Size", v->cfg_24->width_8f4);
    v->reg_1d4->WriteInt_4BDF50(1, "Graphics Detail Level", v->cfg_24->field_8f8);
    v->reg_1d4->WriteInt_4BDF50(1, "Rollover Text", v->help_b48 ? 1 : 2);
    if (v->cfg_24->mode_8e0 == 2)
        v->reg_1d4->WriteInt_4BDF50(1, "Mouse Style", 2);
    else
        v->reg_1d4->WriteInt_4BDF50(1, "Mouse Style", 1);
    v->reg_1d4->WriteInt_4BDF50(1, "Game Speed", (int)(v->speed_108c * 10.0f));
    v->reg_1d4->WriteInt_4BDF50(1, "MP Game Speed", (int)(v->speed_9cc * 10.0f));
    v->reg_1d4->WriteInt_4BDF50(1, "Difficulty", v->diff_1090 + 1);
    v->reg_1d4->WriteInt_4BDF50(1, "Scroll Speed", v->cfg_24->scroll_8cc);
    if (g_664580) {
        fclose_5FCD00(g_664580);
        g_664580 = 0;
    }
    {
        T41C330Any* p = (T41C330Any*)v->log_20;
        if (p) {
            p->D_4CFB00();
            free_5F90B0(p);
            v->log_20 = 0;
        }
    }
    if (v->profile_1c) {
        int n = M_409A10();
        if (n > 0)
            ((Sprintf3_41C330)sub_5FCE14_sprintf)(name, "player%d.nfo", n);
        else
            strcpy(name, "player.nfo");
        v->profile_1c->Save_464A30(name);
        T41C330Any* p = (T41C330Any*)v->profile_1c;
        if (p) {
            p->D_464980();
            free_5F90B0(p);
        }
        v->profile_1c = 0;
    }
    v->mode_1d8 = 0;
    char** rp = (char**)&v->rec_20c;
    if (v->world_41c) {
        v->world_41c->Destroy_0b4(1);
        v->world_41c = 0;
    }
    {
        T41C330Any* p = (T41C330Any*)v->help_10a0;
        if (p) {
            p->D_45FA20();
            free_5F90B0(p);
            v->help_10a0 = 0;
        }
    }
    {
        T41C330Any* p = (T41C330Any*)v->mouse_1e8;
        if (p) {
            p->D_48A5D0();
            free_5F90B0(p);
            v->mouse_1e8 = 0;
        }
    }
    if (g_664514_41C330) {
        free_5F90B0(g_664514_41C330);
        g_664514_41C330 = 0;
    }
    {
        T41C330Any* p = (T41C330Any*)g_saved_game_list_66450c;
        if (p) {
            p->D_438F00();
            free_5F90B0(p);
            g_saved_game_list_66450c = 0;
        }
    }
    {
        T41C330Any* p = (T41C330Any*)v->comm_1b0;
        if (p) {
            p->D_426110();
            free_5F90B0(p);
            v->comm_1b0 = 0;
        }
    }
    {
        T41C330Any* p = (T41C330Any*)g_chat_log_664524;
        if (p) {
            p->D_422A40();
            free_5F90B0(p);
            g_chat_log_664524 = 0;
        }
    }
    if (v->rec_20c) {
        for (int i = 0; i < v->nrec_208; i++) {
            if (*(int*)(*rp + 12 * i))
                DeleteObject(*(void**)(*rp + 12 * i));
        }
        free_5F90B0((void*)v->rec_20c);
        v->rec_20c = 0;
    }
    ((RGE_Base_Game*)this)->Shutdown_41EB60();
    g_panel_system_66ea48.DestroyPanel_49F960("Blank Screen");
    {
        T41C330Any* p = (T41C330Any*)v->map_68;
        if (p) {
            p->D_45DE90();
            free_5F90B0(p);
            v->map_68 = 0;
        v->dd_6c = 0;
        }
    }
    if (v->spi_54)
        SystemParametersInfoA(0x11, 1, 0, 2);
    if (v->spi_58)
        SystemParametersInfoA(0x55, 1, 0, 2);
    if (v->pal_34) {
        g_panel_system_66ea48.ReleasePalette_49FE00(v->pal_34);
        v->pal_34 = 0;
    }
    {
        TRegistry* p = v->reg_1d4;
        if (p) {
            p->~TRegistry();
            free_5F90B0(p);
            v->reg_1d4 = 0;
        }
    }
    if (v->handle_38) {
        CloseHandle(v->handle_38);
        v->handle_38 = 0;
    }
    g_6645c4_41C330 = 0;
    if (v->hwnd_28)
        DestroyWindow(v->hwnd_28);
    Str_41C920(0x3eb, help, 0x100);
    if (help[0]) {
        void* h = FindWindowA("MS_WINHELP", help);
        if (h)
            SendMessageA(h, 0x10, 0, 0);
    }
    if (g_lang_dll_664510 && g_lang_dll_664510 != v->cfg_24->hInstance_410) {
        FreeLibrary(g_lang_dll_664510);
        g_lang_dll_664510 = 0;
    }
    if (v->obj_1c8) {
        v->obj_1c8->Del(1);
        v->obj_1c8 = 0;
    }
    if (v->obj_1cc) {
        v->obj_1cc->Del(1);
        v->obj_1cc = 0;
    }
    if (v->snd_7c) {
        for (int i = 0; i < v->nsnd_78; i++) {
            T41C330Any* p = (T41C330Any*)v->snd_7c[i];
            if (p) {
                p->D_51EAE0();
                free_5F90B0(p);
            }
        }
        free_5F90B0(v->snd_7c);
    }
}
#endif

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
MATCH_FUNC(0x41C7A0)
void RGE_Base_Game::Clear_41C7A0()
{
    frameCount_530 = 0;
    field_534 = 0;
    field_538 = 0;
    field_53C = 0;
    statSamples_540 = 0;
    field_544 = 0;
    field_548 = 0;
    field_54C = 0;
    field_550 = 0;
    for (int i = 0; i < 30; i++) {
        stats_554[i].total_00 = 0;
        stats_554[i].field_04 = 0;
        stats_554[i].field_08 = 0;
        stats_554[i].last_14 = 0;
        stats_554[i].high_18 = 0;
        stats_554[i].field_1c = 0;
    }
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
MATCH_FUNC(0x41C800)
void* RGE_Base_Game::Add_41C800(int index, unsigned value)
{
    S41C800Stats* result = (S41C800Stats*)((char*)this + 32 * index);
    result->accumulated += value;
    *(volatile unsigned*)&result->last = value;
    if (value > result->high_water)
        result->high_water = value;
    return result;
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
MATCH_FUNC(0x41C840)
void RGE_Base_Game::Inc_41C840()
{
    ++field_534;
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
MATCH_FUNC(0x41C850)
void RGE_Base_Game::Inc_41C850()
{
    ++field_538;
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
MATCH_FUNC(0x41C860)
void RGE_Base_Game::M_41C860(int index, int value)
{
    stats_554[index].last_14 = value;
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
MATCH_FUNC(0x41C880)
unsigned RGE_Base_Game::M_41C880(int index)
{
    return stats_554[index].field_04;
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
MATCH_FUNC(0x41C8A0)
unsigned RGE_Base_Game::M_41C8A0(int index)
{
    return stats_554[index].last_14;
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
MATCH_FUNC(0x41C8C0)
unsigned RGE_Base_Game::M_41C8C0(int index)
{
    return stats_554[index].total_00;
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
MATCH_FUNC(0x41C8E0)
unsigned RGE_Base_Game::Get_41C8E0()
{
    return this->statSamples_540;
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

MATCH_FUNC(0x41C8F0)
int RGE_Base_Game::GetError_41C8F0()
{
    return this->errorCode_60;
}

MATCH_FUNC(0x41C900)
char* RGE_Base_Game::GetStringStatic_41C900(int id)
{
    GetString_41C920(id, (char*)0x664308, 0x200);
    return (char*)0x664308;
}

MATCH_FUNC(0x41C920)
char* RGE_Base_Game::GetString_41C920(int id, char* buf, int len)
{
    if (!Hook_473AE0(g_lang_dll_664510, id, buf, len))
        buf[0] = 0;
    buf[len - 1] = 0;
    return buf;
}

MATCH_FUNC(0x41C950)
void RGE_Base_Game::GetMessage_41C950(int a, int b, int c, int d)
{
    GetMessageText_028(a, b, 0, c, d);
}

// 0x41C970 — message text: kind 2 is a string id, kind 1 maps an error code
// (1..23) to its string id; unknown ones leave an empty buffer.
MATCH_FUNC(0x41C970)
char* RGE_Base_Game::GetMessageText_41C970(int kind, int id, int a3, char* buf, int len)
{
    buf[0] = 0;
    switch (kind) {
    case 2:
        return GetString_41C920(id, buf, len);
    case 1:
        switch (id) {
        case 1: case 2: case 4: case 5: case 6: case 14: case 15:
            return GetString_41C920(0x7d2, buf, len);
        case 3:
            return GetString_41C920(0x7e0, buf, len);
        case 7: case 8: case 11: case 13: case 17:
            return GetString_41C920(0x7d3, buf, len);
        case 19:
            return GetString_41C920(0x7db, buf, len);
        case 9: case 16:
            return GetString_41C920(0x7d5, buf, len);
        case 10: case 12:
            return GetString_41C920(0x7d4, buf, len);
        case 18:
            return GetString_41C920(0x7dc, buf, len);
        case 20:
            return GetString_41C920(0x7dd, buf, len);
        case 21:
            return GetString_41C920(0x7de, buf, len);
        case 22:
            return GetString_41C920(0x7df, buf, len);
        case 23:
            return GetString_41C920(0x7e1, buf, len);
        }
        break;
    }
    buf[len - 1] = 0;
    return buf;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x41CB00)
T41CB00Saved* RGE_Base_Game::LoadGame_41CB00(char* name, int a2)
{
    int size;
    int ver;
    int c;
    char path[300];
    int fd;
    sub_5FCE14(path, (char*)0x64d6a4, progInfo_24->dir_d44, name);
    if (a2)
        fd = ((T41CC10List*)playerProfile_1C)->OpenScenario_465070();
    else {
        if (!name)
            return 0;
        fd = sub_4BE760(path, 0x8000);
    }
    if (fd == -1)
        return 0;
    sub_4BE920(fd, &ver, 4);
    sub_4BE920(fd, &size, 4);
    if (size > 0) {
        void* p = malloc_5F8F80(size);
        if (!p) {
            sub_4BE860(fd);
            return 0;
        }
        sub_4BE920(fd, p, size);
        free_5F90B0(p);
    }
    sub_4BE980(fd, &c, 4);
    T41CB00Saved* r = (T41CB00Saved*)((V41CC10*)this)->Load_3C(fd);
    sub_4BE860(fd);
    return r;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x41CC10)
void* RGE_Base_Game::M_41CC10(char* name, int a2)
{
    int ver;
    char path[300];
    int fd;
    sub_5FCE14(path, (char*)0x64d6a4, progInfo_24->dir_d44, name);
    if (a2)
        fd = ((T41CC10List*)playerProfile_1C)->OpenScenario_465070();
    else {
        if (!name)
            return 0;
        fd = sub_4BE760(path, 0x8000);
    }
    if (fd == -1)
        return 0;
    sub_4BE920(fd, &ver, 4);
    void* r = ((V41CC10*)this)->Load_38(fd);
    sub_4BE860(fd);
    return r;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x41CCC0)
void RGE_Base_Game::Save_41CCC0(int fd)
{
    T41CCC0Obj* o = (T41CCC0Obj*)slot_013(((int)world_41C->obj_6c));
    if (o)
    {
        o->Save_08(fd);
        o->Delete(1);
        return;
    }
    int zero = 0;
    sub_4BE950(fd, &zero, 4);
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x41CD20)
T4CD320* RGE_Base_Game::Make_41CD20(int a1)
{
    return new T4CD320(a1);
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x41CD80)
T4CD260* RGE_Base_Game::Make_41CD80(int a1)
{
    return new T4CD260(a1);
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x41CDE0)
T4CD5C0* RGE_Base_Game::Make_41CDE0(int a1)
{
    return new T4CD5C0(a1, 0);
}
#endif

MATCH_FUNC(0x41CE50)
int RGE_Base_Game::M_41CE50()
{
    if (playerProfile_1C == 0)
        return -1;
    return ((T5BFBF0*)playerProfile_1C)->Other_5BFBF0();
}

MATCH_FUNC(0x41CE60)
int RGE_Base_Game::M_41CE60()
{
    if (playerProfile_1C == 0)
        return 0;
    return (int)(size_t)playerProfile_1C->Other_464FD0();
}

MATCH_FUNC(0x41CE70)
void RGE_Base_Game::M_41CE70(int v)
{
    if (playerProfile_1C != 0)
        playerProfile_1C->Set_464D90(v);
}

// 0x41CE90 / 0x41CED0 / 0x41CF10 — more +0x1C profile-list wrappers: set the
// name of profile a1 (restoring the current index), read the three indices,
// and select a1/a2/a3 in turn (all three must succeed).
MATCH_FUNC(0x41CE90)
void RGE_Base_Game::SetProfileName_41CE90(int idx, char* name)
{
    if (playerProfile_1C)
    {
        int old = ((T5BFBF0*)playerProfile_1C)->Other_5BFBF0();
        playerProfile_1C->Set_464D90(idx);
        playerProfile_1C->SetName_464D70(name);
        playerProfile_1C->Set_464D90(old);
    }
}

MATCH_FUNC(0x41CED0)
void RGE_Base_Game::GetProfileIndices_41CED0(int* a, int* b, int* c)
{
    *a = playerProfile_1C->CampaignIndex_464F70();
    *b = ((T5BFBF0*)playerProfile_1C)->Other_5BFBF0();
    *c = playerProfile_1C->GetScenario_464F50();
}

MATCH_FUNC(0x41CF10)
char RGE_Base_Game::SelectProfiles_41CF10(int a1, int a2, int a3)
{
    if (playerProfile_1C->SelectCampaign_464DB0(a1) && playerProfile_1C->Set_464D90(a2) &&
        playerProfile_1C->SelectScenario_464DE0(a3, 1))
        return 1;
    return 0;
}

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
// 0x41CF60 — tail-forward to the profile list at +0x1C (RGE_Game_Info::CompleteScenario_465010).
MATCH_FUNC(0x41CF60)
void RGE_Base_Game::M_41CF60()
{
    playerProfile_1C->CompleteScenario_465010();
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

MATCH_FUNC(0x41CF70)
int RGE_Base_Game::Run_41CF70()
{
#ifndef MATCHED_NATIVE
    TMsg41CF70 msg;
    msg.hwnd = 0; msg.message = 0; msg.wParam = 0; msg.lParam = 0;
    msg.time = 0; msg.ptx = 0; msg.pty = 0;
    while (1)
    {
        if (g_664544 == 0
            && (appActive_30 == 0
                || (gameMode_1D8 != 4 && gameMode_1D8 != 2)
                || (comm_1B0 != 0 && ((T41B0*)comm_1B0)->M_42D210() != 0)))
        {
            if (!GetMessageA(&msg, 0, 0, 0))
                return msg.wParam;
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
        else if (PeekMessageA(&msg, 0, 0, 0, 1))
        {
            if (msg.message == 0x12)
            {
                if (g_6645c8 == 0)
                    return msg.wParam;
                g_6645c8 = 0;
            }
            if (slot_051(&msg))
            {
                TranslateMessage(&msg);
                DispatchMessageA(&msg);
            }
        }
        else
            Idle_0D0();
    }
#else
    ++g_cvt_slot04_hits;
    int (__stdcall *translate)(void*) =
        *(int (__stdcall**)(void*))g_61c2e0;
    int (__stdcall *dispatch)(void*) =
        *(int (__stdcall**)(void*))g_61c2dc;
    int zero = 0;
    int msg[7];
    msg[0] = zero; msg[1] = zero; msg[2] = zero; msg[3] = zero;
    msg[4] = zero; msg[5] = zero; msg[6] = zero;

    while (1)
    {
        if (g_664544 != zero)
            goto peek;
        if (this->appActive_30 != zero)
        {
            int mode = this->gameMode_1D8;
            if (mode == 4 || mode == 2)
            {
                void* obj = this->comm_1B0;
                if (obj == 0)
                    goto peek;
                if (((T41B0*)obj)->M_42D210() == zero)
                    goto peek;
            }
        }
        if (!(*(int (__stdcall**)(void*, int, int, int))g_61c2e4)(
                msg, 0, 0, 0))
            return msg[2];
        translate(msg);
        dispatch(msg);
        continue;

    peek:
        if ((*(int (__stdcall**)(void*, int, int, int, int))g_61c2e8)(
                msg, 0, 0, 0, 1) == 0)
            goto idle;
        if (*(int*)((char*)msg + 4) == 0x12)
        {
            if (g_6645c8 == zero)
                return msg[2];
            g_6645c8 = zero;
        }
        if (slot_051(msg) == 0)
            continue;
        translate(msg);
        dispatch(msg);
        continue;

    idle:
        Idle_0D0();
        continue;
    }
#endif
}

// 0x41D070 (slot +0x78) — command-line option parse. Copies config +0x518
// (the command line) into a 0x100 buffer, upper-cases it (CharUpperA via
// 0x61C2D8), keeps a second bounded copy, then strstr (0x5FCC80)-tests the
// option spellings: AUTOSAVE -> +0xB4C, NOSTARTUP -> cfg +0x890,
// SYSTEMMEMORY -> cfg +0x8A0, MIDIMUSIC -> cfg +0x8A4..+0x8B8, MSYNC -> +0x1F0,
// MFILL -> 0x65299C (0 when present), NOSOUND -> cfg +0x8A8 = 0, -G0..-G3 ->
// 0x65E3C0, 800/1024/1280 -> cfg +0x8F4/+0x8FC, RESEND1=/RESEND2= (0x5FD7C3
// _mbsstr + 0x5FD7A5/0x5FD716/0x5FD66E walk + 0x5FCFDC atoi) -> 0x66534C /
// 0x665350, LOGFPS -> 0x66457C, sound off or NOMUSIC -> cfg +0x8A4 = 0,
// cfg +0x89C == 1 && +0x894 == 1 -> +0x74 = 1, NORMALMOUSE -> +0x74 = 0.
// Returns 1. The native build keeps the old contract (+0x74 = 0, return 1):
// the guest +0x24 pointer and the guest globals are not dereferenceable there.
MATCH_FUNC(0x41D070)
int RGE_Base_Game::ParseCommandLine_41D070()
{
#ifdef MATCHED_NATIVE
    this->customMouse_74 = 0;
    return 1;
#else
    char buf[0x100];
    char num[0x100];
    char copy[0x100];
    char* p;
    strncpy_5FCB40(buf, (this->progInfo_24->str_518), 0xff);
    buf[0xff] = 0;
    g_61C2D8(buf);
    strncpy_5FCB40(copy, buf, 0xff);
    this->autoSave_B4C = 0;
    if (strstr_5FCC80(buf, g_str_autosave_64D80C) || strstr_5FCC80(buf, g_str_auto_save_64D800)
        || strstr_5FCC80(buf, g_str_auto_save_64D7F4))
        this->autoSave_B4C = 1;
    if (strstr_5FCC80(buf, g_str_nostartup_64D7E8) || strstr_5FCC80(buf, g_str_no_startup_64D7DC)
        || strstr_5FCC80(buf, g_str_no_startup_64D7D0))
        this->progInfo_24->field_890 = 1;
    if (strstr_5FCC80(buf, g_str_systemmemory_64D7C0) || strstr_5FCC80(buf, g_str_system_memory_64D7B0)
        || strstr_5FCC80(buf, g_str_system_memory_64D7A0))
        this->progInfo_24->field_8a0 = 1;
    if (strstr_5FCC80(buf, g_str_midimusic_64D794) || strstr_5FCC80(buf, g_str_midi_music_64D788)
        || strstr_5FCC80(buf, g_str_midi_music_64D77C))
    {
        this->progInfo_24->sound_8a4 = 1;
        this->progInfo_24->field_8ac = 0;
        this->progInfo_24->field_8b0 = 1;
        this->progInfo_24->field_8b4 = 0;
        this->progInfo_24->field_8b8 = 0;
    }
    if (strstr_5FCC80(buf, g_str_msync_64D774))
        *(int*)((char*)this + 0x1f0) = 1;
    g_65299c = strstr_5FCC80(buf, g_str_mfill_64D76C) == 0;
    if (strstr_5FCC80(buf, g_str_nosound_64D764) || strstr_5FCC80(buf, g_str_no_sound_64D758)
        || strstr_5FCC80(buf, g_str_no_sound_64D74C))
        this->progInfo_24->field_8a8 = 0;
    if (strstr_5FCC80(buf, g_str_g0_64D748))
        g_65E3C0 = 0;
    if (strstr_5FCC80(buf, g_str_g1_64D744))
        g_65E3C0 = 1;
    if (strstr_5FCC80(buf, g_str_g2_64D740))
        g_65E3C0 = 2;
    if (strstr_5FCC80(buf, g_str_g3_64D73C))
        g_65E3C0 = 3;
    if (strstr_5FCC80(buf, g_str_800_64D738))
    {
        this->progInfo_24->width_8f4 = 0x320;
        this->progInfo_24->height_8fc = 0x258;
    }
    if (strstr_5FCC80(buf, g_str_1024_64D730))
    {
        this->progInfo_24->width_8f4 = 0x400;
        this->progInfo_24->height_8fc = 0x300;
    }
    if (strstr_5FCC80(buf, g_str_1280_64D728))
    {
        this->progInfo_24->width_8f4 = 0x500;
        this->progInfo_24->height_8fc = 0x400;
    }
    p = mbsstr_5FD7C3(buf, g_str_resend1_64D71C);
    if (p != 0)
    {
        while (*p != '=')
            p = mbsninc_5FD7A5(p, 1);
        p = mbsninc_5FD7A5(p, 1);
        num[0] = 0;
        while (!ismbcspace_5FD716((unsigned char)*p) && *p != 0)
        {
            mbsncat_5FD66E(num, p, 1);
            p = mbsninc_5FD7A5(p, 1);
        }
        g_66534C = atol_5FCFDC(num);
    }
    p = mbsstr_5FD7C3(buf, g_str_resend2_64D710);
    if (p != 0)
    {
        while (*p != '=')
            p = mbsninc_5FD7A5(p, 1);
        p = mbsninc_5FD7A5(p, 1);
        num[0] = 0;
        while (!ismbcspace_5FD716((unsigned char)*p) && *p != 0)
        {
            mbsncat_5FD66E(num, p, 1);
            p = mbsninc_5FD7A5(p, 1);
        }
        g_665350 = atol_5FCFDC(num);
    }
    if (strstr_5FCC80(buf, g_str_logfps_64D708) || strstr_5FCC80(buf, g_str_log_fps_64D700)
        || strstr_5FCC80(buf, g_str_log_fps_64D6F8))
        g_log_fps_66457C = 1;
    if (this->progInfo_24->field_8a8 == 0
        || strstr_5FCC80(buf, g_str_nomusic_64D6F0) || strstr_5FCC80(buf, g_str_no_music_64D6E4)
        || strstr_5FCC80(buf, g_str_no_music_64D6D8))
        this->progInfo_24->sound_8a4 = 0;
    if (this->progInfo_24->field_89c == 1
        && this->progInfo_24->field_894 == 1)
        this->customMouse_74 = 1;
    if (strstr_5FCC80(buf, g_str_normalmouse_64D6CC) || strstr_5FCC80(buf, g_str_normal_mouse_64D6BC)
        || strstr_5FCC80(buf, g_str_normal_mouse_64D6AC))
        this->customMouse_74 = 0;
    return 1;
#endif
}

MATCH_FUNC(0x41D5D0)
int RGE_Base_Game::RegisterWindowClass_41D5D0()
{
#ifdef MATCHED_NATIVE
    ++cv_win_class;
    if (CfgI(0x414) != 0)
        return 1;
    TWndClassA wc;
    memset(&wc, 0, sizeof wc);
    wc.style = 0xb;
    wc.proc = (void*)HeadlessWndProc;
    wc.hInst = (void*)(size_t)CfgI(0x410);
    wc.cls = (char*)"AOE matched menu";
    wc.icon = (void*)(size_t)Native_LoadIcon(
        (int)(size_t)CfgI(0x410), (Cfg() != 0 ? Cfg() + 0x61c : 0));
    int ok = Native_RegisterClass(&wc);
    return ok != 0;
#else
    int zero = 0;
    if (this->progInfo_24->field_414 != zero)
        return 1;
    TWndClassA wc;
    char* cfgname = (this->progInfo_24->cfgname_645);
    wc.cursor = 0;
    char ch = *cfgname;
    wc.menu = g_str_empty_662BE0;
    if (ch != 0)
        wc.menu = cfgname;
    wc.icon = (void*)(size_t)LoadIconA(this->progInfo_24->hInstance_410,
                        (void*)(this->progInfo_24->str_61c));
    wc.cls = (char*)(size_t)this->progInfo_24;
    wc.brush = 0;
    wc.hInst = (void*)(size_t)this->progInfo_24->hInstance_410;
    wc.style = 0xb;
    wc.proc = (void*)ADDR(0x41d670);
    wc.wndExtra = 0;
    wc.clsExtra = 0;
    return RegisterClassA(&wc) != 0;
#endif
}

MATCH_FUNC(0x41D670)
int __stdcall sub_41D670(int a1, int a2, int a3, int a4)
{
    T41D670Obj* p = ((T41D670Obj*)ADDR(g_game_6645c4));
    if (p != 0)
        return p->field_0->slot_08(p, a1, a2, a3, a4);
    return 0;
}

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
MATCH_FUNC(0x41D6A0)
int RGE_Base_Game::CreateMainWindow_41D6A0()
{
#ifdef MATCHED_NATIVE
    ++cv_win_class;
    int hwnd = Native_CreateWindow((int)(size_t)CfgI(0x410));
    if (hwnd == 0)
        return 0;
    *(int*)&this->hwnd_28 = hwnd;
    this->field_2C = 1;
    cv_win_handle = hwnd;
    g_664528 = hwnd;
    return 1;
#else
    TRect wr;
    TRect cr;
    int w = GetSystemMetrics(0);
    int h = GetSystemMetrics(1);
    if (CI41D6A0(0x894) == 0 && (w != CI41D6A0(0x8e4) || h != CI41D6A0(0x8e8)))
        hwnd_28 = CreateWindowExA(0, CFG41D6A0, CFG41D6A0 + 0x7a, 0x2ca0000,
                                   0, 0, CI41D6A0(0x8e4), CI41D6A0(0x8e8), 0, 0,
                                   (void*)CI41D6A0(0x410), 0);
    else
        hwnd_28 = CreateWindowExA(0, CFG41D6A0, CFG41D6A0 + 0x7a, 0x82080000,
                                   0, 0, w, h, 0, 0,
                                   (void*)CI41D6A0(0x410), 0);
    if (hwnd_28 == 0)
        return 0;
    GetWindowRect(hwnd_28, &wr);
    GetClientRect(hwnd_28, &cr);
    if (cr.right != CI41D6A0(0x8e4) || cr.bottom != CI41D6A0(0x8e8))
        SetWindowPos(hwnd_28, 0, wr.left, wr.top,
                     CI41D6A0(0x8e4) - wr.left - cr.right + wr.right,
                     CI41D6A0(0x8e8) - wr.top - cr.bottom + wr.bottom, 0);
    if (CI41D6A0(0x894) != 0)
    {
        ShowWindow(hwnd_28, CI41D6A0(0x618));
        UpdateWindow(hwnd_28);
        SetFocus(hwnd_28);
    }
    g_664528 = (int)hwnd_28;
    ((TPanelSystem*)0x66ea48)->M_49FE60();
    return 1;
#endif
}
#undef CFG41D6A0
#undef CI41D6A0

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
MATCH_FUNC(0x41D7F0)
int RGE_Base_Game::SetupDrawSystem_41D7F0()
{
#ifdef MATCHED_NATIVE
    return 1;
#else
    if (this->progInfo_24->field_89c != 0)
    {
        void* dc = GetDC(0);
        int bpp = GetDeviceCaps(dc, 0xc);
        ReleaseDC(0, dc);
        if (bpp < 8)
        {
            errorCode_60 = 0x13;
            return 0;
        }
    }
    g_panel_system_66ea48.M_49FED0();
    ProgInfo* cfg = this->progInfo_24;
    char m1 = cfg->field_89c ? 2 : 1;
    char m2 = cfg->field_894 ? 2 : 1;
    int f = cfg->field_8a0 != 0;
    T41D7F0Draw* draw = new T41D7F0Draw();
    *(T41D7F0Draw**)&this->drawSystem_68 = draw;
    if (draw == 0)
        return 0;
    ((TDrawSystem*)draw)->EnumModes_45DF20(this->progInfo_24->field_894);
    if (!(((T41D7F0Draw *)this->drawSystem_68))->M_45E2C0(
            this->progInfo_24->width_8e4, 0, 8))
    {
        if (this->progInfo_24->width_8e4 != 0x320
            && (((T41D7F0Draw *)this->drawSystem_68))->M_45E2C0(0x320, 0, 8))
        {
            this->progInfo_24->width_8e4 = 0x320;
            this->progInfo_24->height_8e8 = 0x258;
        }
        else if (this->progInfo_24->width_8e4 != 0x400
            && (((T41D7F0Draw *)this->drawSystem_68))->M_45E2C0(0x400, 0, 8))
        {
            this->progInfo_24->width_8e4 = 0x400;
            this->progInfo_24->height_8e8 = 0x300;
        }
        else if (this->progInfo_24->width_8e4 != 0x500
            && (((T41D7F0Draw *)this->drawSystem_68))->M_45E2C0(0x400, 0, 8))
        {
            this->progInfo_24->width_8e4 = 0x500;
            this->progInfo_24->height_8e8 = 0x400;
        }
        else
            return 0;
    }
    cfg = this->progInfo_24;
    if (!(((T41D7F0Draw *)this->drawSystem_68))->Open_45E4C0(
            cfg->hInstance_410, ((int)this->hwnd_28), palette_34,
            m1, m2, cfg->width_8e4, cfg->height_8e8, f))
        return 0;
    g_panel_system_66ea48.ReleasePalette_49FE00(palette_34);
    palette_34 = g_panel_system_66ea48.GetPalette_49FB60(
        (this->progInfo_24->palette_66e), 0xc544, 1);
    *(void**)&this->drawArea_6C = (((T41D7F0Draw *)this->drawSystem_68))->field_0c;
    (((TDrawArea*)this->drawArea_6C))->Fill_460180(0, 0);
    ((S45EA60*)((T41D7F0Draw *)this->drawSystem_68))->Present_45EF10(0);
    g_panel_system_66ea48.M_49FF20();
    return 1;
#endif
}
#undef CFG41D6A0
#undef CI41D6A0

MATCH_FUNC(0x41DA70)
int RGE_Base_Game::SetupPalette_41DA70()
{
    TPanelSystem* build = (TPanelSystem*)0x66ea48;
    int r = build->GetPalette_49FB60((progInfo_24->palette_66e), 0xc544, 1);
    palette_34 = r;
    return r != 0;
}

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
// 0x41DAA0 matched as a plain if / else-if chain with an explicit final
// `else arg0 = 0;` (that store is the shared `xor edi,edi` the -1 arm and the
// default arm both land on). 0x41DAA0
// itself: registry resolution plus the 0x268 edit object. It
// reads the registry key 0x64D818; -1 triggers the 0x4BDF50 registration with
// (0,key,0); 1 keeps the argument as the +0x74 selection; 2 clears +0x74.
// Then `new` constructs the 0x268 object with 0, stores it at +0x1E8, runs the
// 0x48A6F0 five-argument setup from +0x74/+0x6C/config +0x773/(0xC738,0x13),
// and on success calls the base 0x41F920 teardown. Both failures return 0;
// success returns 1.
MATCH_FUNC(0x41DAA0)
int RGE_Base_Game::SetupMouse_41DAA0()
{
    int arg0 = 0;
    int result;
#ifdef MATCHED_NATIVE
    result = RegGet(arg0, g_str_custom_mouse_64D818);
#else
    result = this->registry_1D4
                 ->ReadInt_4BE080(arg0, g_str_custom_mouse_64D818);
#endif
    if (result == -1)
    {
#ifdef MATCHED_NATIVE
        RegSet(arg0, g_str_custom_mouse_64D818, 0);
#else
        this->registry_1D4
            ->WriteInt_4BDF50(arg0, g_str_custom_mouse_64D818, 0);
#endif
        arg0 = 0;
    }
    else if (result == 1)
        arg0 = result;
    else if (result == 2)
        this->customMouse_74 = 0;
    else
        arg0 = 0;
    T48A410* p = new T48A410(arg0);
    *(int*)&this->mousePtr_1E8 = (int)(size_t)p;
    if (p == 0)
        return 0;
#ifdef MATCHED_NATIVE
    if (!p->M_48A6F0(this->customMouse_74, this->drawArea_6C,
                     (int)(size_t)(cv_config_ptr ? (char*)cv_config_ptr + 0x773 : 0),
                     0xc738, 0x13))
        return 0;
#else
    if (!p->M_48A6F0(this->customMouse_74, this->drawArea_6C,
                     (int)this->progInfo_24->str_773, 0xc738, 0x13))
        return 0;
    M_41F920();
#endif
    return 1;
}
#undef CFG41D6A0
#undef CI41D6A0

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
MATCH_FUNC(0x41DBA0)
int RGE_Base_Game::slot38_41DBA0()
{
    T422980* p = new T422980(((int)this->hwnd_28));
    *(int*)&g_chat_log_664524 = (int)(size_t)p;
    return p != 0;
}
#undef CFG41D6A0
#undef CI41D6A0

MATCH_FUNC(0x41DC10)
int RGE_Base_Game::SetupRegistry_41DC10()
{
#ifdef MATCHED_NATIVE
    ++g_cvt_slot36_hits;
#endif
#ifdef MATCHED_NATIVE
    TRegistry* p = new TRegistry((char*)cv_config_ptr + 0x418);
#else
    TRegistry* p = new TRegistry(this->progInfo_24->cmdline_418);
#endif
    this->registry_1D4 = p;
#ifdef MATCHED_NATIVE
    cv_regctx = p;
#endif
    return p != 0;
}

MATCH_FUNC(0x41DC80)
int RGE_Base_Game::slot37_41DC80()
{
#ifdef MATCHED_NATIVE
    ++g_cvt_slot37_hits;
#endif
    char buf[0x100];
    char* p;
    char* s;
#ifdef MATCHED_NATIVE
    strncpy_5FCB40(buf, (char*)(cv_config_ptr != 0 ? cv_config_ptr : 0) + 0x518, 0xff);
    buf[0xff] = 0;
    g_61C2D8(buf);
#else
    strncpy_5FCB40(buf, progInfo_24->str_518, 0xff);
    buf[0xff] = 0;
    CharUpperA(buf);
#endif

    p = mbsstr_5FD7C3(buf, g_str_logdir_64D834);
    if (p != 0)
    {
        while (*p != ':')
            p = mbsninc_5FD7A5(p, 1);
        s = mbsninc_5FD7A5(p, 1);
        *g_str_c_651164 = 0;
        while (!ismbcspace_5FD716((unsigned char)*s) && *s != 0)
        {
            mbsncat_5FD66E(g_str_c_651164, s, 1);
            s = mbsninc_5FD7A5(s, 1);
        }
    }

    p = mbsstr_5FD7C3(buf, g_str_logname_64D828);
    if (p != 0)
    {
        while (*p != ':')
            p = mbsninc_5FD7A5(p, 1);
        s = mbsninc_5FD7A5(p, 1);
        *g_66955C = 0;
        while (!ismbcspace_5FD716((unsigned char)*s) && *s != 0)
        {
            mbsncat_5FD66E(g_66955C, s, 1);
            s = mbsninc_5FD7A5(s, 1);
        }
    }

    S440B40* obj = new S440B40();
    *(int*)((char*)this + 0x1c8) = (int)(size_t)obj;
    if (obj == 0)
        return 0;
#ifdef MATCHED_NATIVE
    obj->SetToFile_440B40(*(int*)((char*)this + 0x1d0));
    obj->SetToOutput_440B80(g_664540);
    obj->SetTimestamp_440BC0(1);
#else
    obj->SetToFile_440B40(*(int*)((char*)this + 0x1d0));
    (*(S440B40**)((char*)this + 0x1c8))->SetToOutput_440B80(g_664540);
    (*(S440B40**)((char*)this + 0x1c8))->SetTimestamp_440BC0(1);
#endif
    return 1;
}

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
// 0x41DE50 (slot +0x9C) — build the 0x47C4 main-menu screen: `new` it with
// (hwnd, config byte +0x878, 0x664524 object, 16-byte config rect +0x900 by
// value), store it at +0x1B0, then `new` the 0xE5C 0x438ED0 object into
// 0x66450C, run the 0x425650/425680/408650/4256A0 setters from +0x1B4..+0x1C4,
// publish it at 0x664520 and hand it to +0x41C (0x5E4610) and the 0x6645A0/A4
// objects (0x42FD00 on the screen). The VC6 path is the byte-exact original;
// MATCHED_NATIVE keeps the previous host bring-up body (64-bit host pointers
// cannot live in the 32-bit guest fields the original uses).
MATCH_FUNC(0x41DE50)
int RGE_Base_Game::SetupComm_41DE50()
{
#ifndef MATCHED_NATIVE
    APPV->screen_1b0 = new T425750((int)APPV->hwnd_28, APPV->cfg_24->opt_878,
        *(int*)&g_chat_log_664524, APPV->cfg_24->r900);
    APPV->screen_1b0->M_408650((int)APPV->blk_1078);
    if (APPV->screen_1b0 == 0)
        return 0;
    *(T438ED0**)&g_saved_game_list_66450c = new T438ED0(APPV->screen_1b0);
    APPV->screen_1b0->M_425650(APPV->f1b4);
    APPV->screen_1b0->M_425680(APPV->f1bc);
    APPV->screen_1b0->M_408650(APPV->f1c0);
    APPV->screen_1b0->M_4256A0(APPV->f1c4);
    APPV->screen_1b0->M_408650(APPV->f1b8);
    *(T425750**)&g_comm_handler_664520 = APPV->screen_1b0;
    if (APPV->f41c)
        APPV->f41c->SetGame_5E4610(APPV->screen_1b0);
    if (g_6645A0)
        APPV->screen_1b0->M_42FD00(g_6645A0);
    if (g_6645A4)
        APPV->screen_1b0->M_42FD00(g_6645A4);
    return 1;
#else
#ifdef MATCHED_NATIVE
    ++cv_de50_hits;
    char* cfg = (char*)cv_config_ptr;
    int hwnd = ((int)this->hwnd_28);
#else
    char* cfg = (char*)(size_t)*(int*)((char*)this + 0x24);
    int hwnd = (int)(size_t)*(int*)((char*)this + 0x28);
#endif
    TScreen47C4* p = (TScreen47C4*)(size_t)new_5F8F60(0x47c4);
    if (p == 0)
        return 0;
    memset(p, 0, 0x47c4);
#ifdef MATCHED_NATIVE
    cv_s47_screen = p;
#endif
    int b0 = 0, b1 = 0, b2 = 0, b3 = 0;
    if (cfg != 0)
    {
        b0 = *(int*)(cfg + 0x900);
        b1 = *(int*)(cfg + 0x904);
        b2 = *(int*)(cfg + 0x908);
        b3 = *(int*)(cfg + 0x90c);
    }
    ((S47C4Screen*)p)->Init_425750(hwnd, (int)(size_t)cfg,
        *(int*)&g_chat_log_664524, b0, b1, b2, b3);
    this->comm_1B0 = p;
    ((S408650Nop*)p)->M_408650(
        (int)(size_t)((char*)this + 0x1078));
    ((TCommunications_Handler*)p)->M_425650(*(int*)((char*)this + 0x1b4));
    ((TCommunications_Handler*)p)->M_425680(*(int*)((char*)this + 0x1bc));
    ((S408650Nop*)p)->M_408650(*(int*)((char*)this + 0x1c0));
    ((TCommunications_Handler*)p)->M_4256A0(*(int*)((char*)this + 0x1c4));
    ((S408650Nop*)p)->M_408650(*(int*)((char*)this + 0x1b8));
    *(int*)&g_comm_handler_664520 = (int)(size_t)p;
#ifdef MATCHED_NATIVE
    {
        int pop = 0;
        if (*(int*)((char*)p + 0x12d4)) pop++;
        if (*(int*)((char*)p + 0x12d8)) pop++;
        if (*(int*)((char*)p + 0x12ec)) pop++;
        if (*(int*)((char*)p + 0x130c)) pop++;
        if (*(int*)((char*)p + 0x15e8)) pop++;
        if (*(int*)((char*)p + 0x15f8)) pop++;
        if (*(int*)((char*)p + 0x15fc)) pop++;
        if (*(int*)((char*)p + 0x1604)) pop++;
        if (*(int*)((char*)p + 0x1610)) pop++;
        if (*(int*)((char*)p + 0x18)) pop++;
        if (*(int*)((char*)p + 0x3524)) pop++;
        cv_screen47_pop = pop;
    }
#endif
    if (((int)this->world_41C) != 0)
        sub_5E4610((int)(size_t)p);
    if (g_6645A0 != 0)
        sub_42FD00((int)(size_t)p);
    if (g_6645A4 != 0)
        sub_42FD00((int)(size_t)p);
    return 1;
#endif
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x41E000)
void RGE_Base_Game::RebuildScreens_41E000()
{
    T438ED0_41E000* g = *(T438ED0_41E000**)&g_saved_game_list_66450c;
    if (g)
    {
        delete g;
        *(T438ED0_41E000**)&g_saved_game_list_66450c = 0;
    }
    T425750_41E000* s = (T425750_41E000*)comm_1B0;
    if (s)
    {
        delete s;
        comm_1B0 = 0;
        g_comm_handler_664520 = 0;
    }
    SetupComm_41DE50();
}
#endif
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
// 0x41E070 (slot +0xA0) — when config +0x8A8 is set, `new` the 0x7B0 screen
// (0x5200F0(hwnd, config+0xF4E)) into +0x80; if its 0x520400 gate fails it is
// deleted (0x520120 dtor + free), +0x80 cleared and the slot returns 1 at once.
// Otherwise publish it at 0x664518 and run 0x520410(-regkey or 0, 1). Then the
// +0x60 virtual, and (again under +0x8A8) `new` the 0x5C0 object
// (0x520CC0(config+0x410, hwnd)) into +0x90, copy the four config names, the
// 0x7B0 screen's +0xC, the 0x4BE010 registry string, register the five preset
// names at +0xB50 (0x521090 -> 0x520F70(id, +0x1064[i]) / 0x5215F0(id)) and
// clear them. VC6 path byte-exact; MATCHED_NATIVE keeps the host body.
MATCH_FUNC(0x41E070)
int RGE_Base_Game::SetupSound_41E070()
{
#ifndef MATCHED_NATIVE
    int i;
    if (APPV->cfg_24->f8a8)
    {
        APPV->f80 = new T5200F0((int)APPV->hwnd_28, APPV->cfg_24->name_f4e);
        if (APPV->f80 && !APPV->f80->M_520400())
        {
            delete APPV->f80;
            APPV->f80 = 0;
            return 1;
        }
        *(T5200F0**)&g_664518 = APPV->f80;
        int v = 0;
        int r = APPV->reg_1d4->ReadInt_4BE080(1, g_str_sound_volume_64D844);
        if (r != -1)
            v = -r;
        APPV->f80->M_520410(v, 1);
    }
    APPV->v24();
    if (APPV->cfg_24->f8a8)
    {
        APPV->f90 = new TSound_Driver(APPV->cfg_24->f410, (int)APPV->hwnd_28);
        if (APPV->f90)
        {
            APPV->f90->CopyName_520DD0(APPV->cfg_24->name_f4e);
            APPV->f90->CopyName_520E10(APPV->cfg_24->name_1053);
            APPV->f90->CopyName_520E50(APPV->cfg_24->name_1158);
            APPV->f90->CopyName_520E90(APPV->cfg_24->name_1362);
            APPV->f90->SetInt_520F50(APPV->f80->fc);
            APPV->f90->CopyName_520ED0(APPV->reg_1d4->ReadString_4BE010(0, g_str_cdpath_64D83C));
            for (i = 0; i < 5; i++)
            {
                if (APPV->preset_b50[i][0])
                {
                    int id = APPV->f90->LoadEx_521090((int)APPV->preset_b50[i], 1, 0, 6);
                    if (id != -1)
                    {
                        APPV->f90->Seek_520F70(id, APPV->f1064[i]);
                        APPV->f90->Play_5215F0(id);
                    }
                }
            }
            for (i = 0; i < 5; i++)
            {
                APPV->f1064[i] = 0;
                APPV->preset_b50[i][0] = 0;
            }
        }
    }
    return 1;
#else
#ifdef MATCHED_NATIVE
    ++cv_e070_hits;
    char* cfg = (char*)cv_config_ptr;
    int hwnd = ((int)this->hwnd_28);
#else
    char* cfg = (char*)(size_t)*(int*)((char*)this + 0x24);
    int hwnd = (int)(size_t)*(int*)((char*)this + 0x28);
#endif
    TScreen7B0* s1 = 0;
#ifdef MATCHED_NATIVE
    cv_cfg_sound = (cfg != 0 && cfg[0xf4e] != 0) ? 1 : 0;
#endif
    if (cfg != 0 && *(int*)(cfg + 0x8a8) != 0)
    {
        s1 = (TScreen7B0*)(size_t)new_5F8F60(0x7b0);
        if (s1 != 0)
        {
            ((TSoundMixer*)s1)->M_5200F0(
                hwnd, (int)(size_t)(cfg + 0xf4e));
            this->soundSystem_80 = s1;
#ifdef MATCHED_NATIVE
            cv_s47_80 = s1;
#endif
            if (((TSoundMixer*)s1)->Get_520400() != 0)
            {
                g_664518 = (int)(size_t)s1;
                int r = Regctx()->ReadInt_4BE080(
                    1, g_str_sound_volume_64D844);
                int v = -1;
                if (r != -1)
                    v = -r;
                ((S520410*)s1)->M_520410(v, 1);
#ifdef MATCHED_NATIVE
                {
                    int pop = 0;
                    if (*(int*)((char*)s1 + 0x4)) pop++;
                    if (*(int*)((char*)s1 + 0x8)) pop++;
                    if (*(int*)((char*)s1 + 0x14)) pop++;
                    if (*(int*)((char*)s1 + 0x18)) pop++;
                    if (*(int*)((char*)s1 + 0x20)) pop++;
                    cv_screen7b0_pop = pop;
                }
#endif
            }
            else
            {
                sub_520120();
                free_5F90B0(s1);
                this->soundSystem_80 = 0;
#ifdef MATCHED_NATIVE
                cv_s47_80 = 0;
#endif
            }
        }
    }
    TSound_Driver* s2 = 0;
    if (cfg != 0 && *(int*)(cfg + 0x8a8) != 0)
    {
        s2 = (TSound_Driver*)(size_t)new_5F8F60(sizeof(TSound_Driver)); // 0x5C0 in the guest; host pointers widen it
        if (s2 != 0)
        {
            s2->Init_520CC0(
                hwnd, *(int*)(cfg + 0x410));
            *(void**)&this->soundManager_90 = s2;
#ifdef MATCHED_NATIVE
            cv_s47_90 = s2;
#endif
            char* n1 = cfg + 0xf4e;
            char* n2 = cfg + 0x1053;
            char* n3 = cfg + 0x1158;
            char* n4 = cfg + 0x1362;
#ifdef MATCHED_NATIVE
            // The reduced native boot's stack config block carries the numeric
            // options (+0x878/+0x8A8/...) but its string area is not staged by
            // the host path; fall back to the same guest constants the original
            // 0x47AE20 copies into those slots.
            if (*n1 == 0) n1 = g_str_sound_652FC0;
            if (*n2 == 0) n2 = g_str_sound_terrain_652FB0;
            if (*n3 == 0) n3 = g_str_sound_campaign_652FA0;
            if (*n4 == 0) n4 = g_str_sound_stream_652F90;
#endif
            s2->CopyName_520DD0(n1);
            s2->CopyName_520E10(n2);
            s2->CopyName_520E50(n3);
            s2->CopyName_520E90(n4);
            int v = 0;
            if (s1 != 0)
                v = *(int*)((char*)s1 + 0xc);
            s2->SetInt_520F50(v);
            char* pn = Regctx()->ReadString_4BE010(
                0, g_str_cdpath_64D83C);
            s2->CopyName_520ED0(pn);
            for (int i = 0; i < 5; i++)
            {
                char* preset = (char*)this + 0xb50 + i * 0x104;
                if (*preset != 0)
                {
                    ++cv_e070_preset_entries;
                    int id = s2->LoadEx_521090(
                        (int)(size_t)preset, 1, 0, 6);
                    if (id != -1)
                    {
                        // 0x520F70/0x5215F0 remain lifted; not entered in the
                        // native boot because the five preset bytes are empty.
                    }
                }
            }
            for (int j = 0; j < 5; j++)
            {
                *(int*)((char*)this + 0x1064 + j * 4) = 0;
                *((char*)this + 0xb50 + j * 0x104) = 0;
            }
#ifdef MATCHED_NATIVE
            {
                int pop = 0;
                if (s2->hwnd_4) pop++;
                if (s2->field_c) pop++;
                if (s2->dsound_70) pop++;
                if (*(int*)((char*)s2 + 0x84)) pop++;
                if (*(int*)((char*)s2 + 0x188)) pop++;
                if (*(int*)((char*)s2 + 0x28c)) pop++;
                if (*(int*)((char*)s2 + 0x390)) pop++;
                if (*(int*)((char*)s2 + 0x494)) pop++;
                cv_screen5c0_pop = pop;
            }
#endif
        }
    }
    return 1;
#endif
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
MATCH_FUNC(0x41E2D0)
int RGE_Base_Game::SetupMusic_41E2D0()
{
#ifndef MATCHED_NATIVE
    AppE2D0* app = (AppE2D0*)this;
    if (app->cfg_24->sound_8a4)
    {
        int vol = -5000;
        int r = app->reg_1d4->ReadInt_4BE080(1, g_str_music_volume_64D85C);
        if (r != -1)
        {
            vol = -r;
            if (vol <= -9900)
            {
                app->cfg_24->sound_8a4 = 0;
                if (app->f84)
                {
                    delete app->f84;
                    app->f84 = 0;
                }
                return 1;
            }
        }
        if (app->f84 == 0)
        {
            char mode;
            char path[260];
            if (app->cfg_24->field_8ac)
                mode = 1;
            else if (app->cfg_24->field_8b0)
                mode = 2;
            else if (app->cfg_24->field_8b4)
                mode = 3;
            else
                mode = app->cfg_24->field_8b8 ? 4 : 1;
            ((Sprintf4E2D0)sub_5FCE14_sprintf)(path, g_str_s_s_64D854, app->dir_210,
                                               app->cfg_24->dir_f4e);
            app->f84 = new T498700(mode, app->cfg_24->hInstance_410, app->hwnd_28, app->f80, path);
            if (app->f84 && mode == 1 && app->cfg_24->field_8ac == 0 &&
                (app->f84->f114 == 0 || app->f84->f248 < 2))
            {
                if (!app->f84->SetMode_498DC0(2))
                    app->f84->SetMode_498DC0(3);
            }
            if (app->f84)
                app->f84->SetVolume_498E00(vol, 1);
        }
    }
#endif
    return 1;
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
// 0x41E4A0 (slot +0xAC) — seed the +0x78 short to 3, allocate the 3*4 integer
// array through 0x5F8FF0, store it at +0x7C, zero each slot, then `new` three
// 0x1C entries from the 0x64D888/0x64D878/0x64D86C names and codes
// 0xC4E3/0xC4E4/0xC4E5 into the array.
MATCH_FUNC(0x41E4A0)
int RGE_Base_Game::LoadShapes_41E4A0()
{
#ifdef MATCHED_NATIVE
    // The guest stores the array pointer in the truncated dword at +0x7C; the
    // lateral table only holds a 32-bit word, so the native path keeps the full
    // host pointer in a side variable and mirrors the same zero-fill plus three
    // 0x1C entries.
    *(short*)((char*)this + 0x78) = 3;
    int* arr = (int*)calloc_5F8FF0(3, 4);
    cv_e4a0_arr = arr;
    this->shapes_7C = 0;
    if (arr == 0)
        return 0;
    for (int i = 0; i < 3; i++)
        arr[i] = 0;
    {
        T51E7F0* a = new T51E7F0(g_str_groupnum_shp_64D888, 0xc4e3);
        arr[0] = (int)(size_t)a;
        T51E7F0* b = new T51E7F0(g_str_waypoint_shp_64D878, 0xc4e4);
        arr[1] = (int)(size_t)b;
        T51E7F0* c = new T51E7F0(g_str_moveto_shp_64D86C, 0xc4e5);
        arr[2] = (int)(size_t)c;
    }
    return 1;
#else
    *(short*)((char*)this + 0x78) = 3;
    *(int*)&this->shapes_7C = (int)(size_t)calloc_5F8FF0(3, 4);
    if (((int)this->shapes_7C) == 0)
        return 0;
    {
        int i = 0;
        for (; i < *(short*)((char*)this + 0x78); i++)
            *(int*)((char*)(size_t)((int)this->shapes_7C) + i * 4) = 0;
    }
    {
        T51E7F0* a = new T51E7F0(g_str_groupnum_shp_64D888, 0xc4e3);
        *(int*)((char*)(size_t)((int)this->shapes_7C)) = (int)(size_t)a;
    }
    {
        T51E7F0* b = new T51E7F0(g_str_waypoint_shp_64D878, 0xc4e4);
        *(int*)((char*)(size_t)((int)this->shapes_7C) + 4) = (int)(size_t)b;
    }
    {
        T51E7F0* c = new T51E7F0(g_str_moveto_shp_64D86C, 0xc4e5);
        *(int*)((char*)(size_t)((int)this->shapes_7C) + 8) = (int)(size_t)c;
    }
    return 1;
#endif
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
// 0x41E5D0 (slot +0xA8) — the sibling of 0x41E4A0: seed +0x88 to 3, allocate
// the 3*4 table through 0x5F8FF0 at +0x8C, zero it, `new` three 0x20 entries
// from the 0x64D8B4/0x64D8A8/0x64D898 names with codes 0xC47C/0xC47D/0xC47E
// and the +0x80 object, then walk the table and run each entry's 0x5207B0
// cleanup with (0,-1,0).
MATCH_FUNC(0x41E5D0)
int RGE_Base_Game::LoadSounds_41E5D0()
{
#ifdef MATCHED_NATIVE
    this->soundCount_88 = 3;
    int* arr = (int*)calloc_5F8FF0(3, 4);
    cv_e5d0_arr = arr;
    this->sounds_8C = 0;
    if (arr == 0)
        return 0;
    for (int i = 0; i < 3; i++)
        arr[i] = 0;
    {
        T41E5D0Entry* a = new T41E5D0Entry(((int)this->soundSystem_80),
                                           g_str_button1_wav_64D8B4, 0xc47c);
        arr[0] = (int)(size_t)a;
        T41E5D0Entry* b = new T41E5D0Entry(((int)this->soundSystem_80),
                                           g_str_button2_wav_64D8A8, 0xc47d);
        arr[1] = (int)(size_t)b;
        T41E5D0Entry* c = new T41E5D0Entry(((int)this->soundSystem_80),
                                           g_str_chatrcvd_wav_64D898, 0xc47e);
        arr[2] = (int)(size_t)c;
    }
    for (int i = 0; i < 3; i++)
    {
        C_cluster_5207B0* e = (C_cluster_5207B0*)(size_t)arr[i];
        if (e != 0)
            e->M_5207B0(0, -1, 0);
    }
    return 1;
#else
    this->soundCount_88 = 3;
    this->sounds_8C = (int)(size_t)calloc_5F8FF0(3, 4);
    if (this->sounds_8C == 0)
        return 0;
    {
        int i = 0;
        for (; i < this->soundCount_88; i++)
            *(int*)((char*)(size_t)this->sounds_8C + i * 4) = 0;
    }
    {
        T41E5D0Entry* a = new T41E5D0Entry(((int)this->soundSystem_80),
                                           g_str_button1_wav_64D8B4, 0xc47c);
        *(int*)((char*)(size_t)this->sounds_8C) = (int)(size_t)a;
    }
    {
        T41E5D0Entry* b = new T41E5D0Entry(((int)this->soundSystem_80),
                                           g_str_button2_wav_64D8A8, 0xc47d);
        *(int*)((char*)(size_t)this->sounds_8C + 4) = (int)(size_t)b;
    }
    {
        T41E5D0Entry* c = new T41E5D0Entry(((int)this->soundSystem_80),
                                           g_str_chatrcvd_wav_64D898, 0xc47e);
        *(int*)((char*)(size_t)this->sounds_8C + 8) = (int)(size_t)c;
    }
    {
        int i = 0;
        for (; i < this->soundCount_88; i++)
        {
            C_cluster_5207B0* e = (C_cluster_5207B0*)(size_t)
                *(int*)((char*)(size_t)this->sounds_8C + i * 4);
            if (e != 0)
                e->M_5207B0(0, -1, 0);
        }
    }
    return 1;
#endif
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
MATCH_FUNC(0x41E760)
int RGE_Base_Game::SetupFonts_41E760()
{
#ifdef MATCHED_NATIVE
    return 1;
#else
    short i;
    TTextMetric41E tm;
    *(short*)((char*)this + 0x208) = 0x24;
    // calloc(count, sizeof entry): VC6 still pushes 0x24/0xC, but reading the
    // count field here is what makes the table stores below encode [off+base].
    this->fonts_20C = (int)(size_t)calloc_5F8FF0(*(short*)((char*)this + 0x208), sizeof(TFontEntry41E));
    if (this->fonts_20C == 0)
        return 0;
    int dc = (((TDrawArea*)this->drawArea_6C))->GetDC_45FE50(g_str_basegame_setup_fonts_64D8C0);
    if (dc == 0)
        return 0;
    for (i = 0; i < *(short*)((char*)this + 0x208); i++)
    {
        int font;
        switch (i)
        {
            case 0: font = CreateFont_41EEE0(dc, 0x6e, 0); break;
            case 1: font = CreateFont_41EEE0(dc, 0x71, 0); break;
            case 2: font = CreateFont_41EEE0(dc, 0x86, 0); break;
            case 3: font = CreateFont_41EEE0(dc, 0x89, 0); break;
            case 4: font = CreateFont_41EEE0(dc, 0x74, 0); break;
            case 6: font = CreateFont_41EEE0(dc, 0x83, 0); break;
            case 7: font = CreateFont_41EEE0(dc, 0x77, 0); break;
            case 8: font = CreateFont_41EEE0(dc, 0x80, 1); break;
            case 9: font = CreateFont_41EEE0(dc, 0x7a, 0); break;
            case 10: font = CreateFont_41EEE0(dc, 0x7d, 0); break;
            case 11: font = CreateFont_41EEE0(dc, 0x80, 0); break;
            case 12: font = CreateFont_41EEE0(dc, 0x8c, 0); break;
            case 13: font = CreateFont_41EEE0(dc, 0x8f, 0); break;
            case 14: font = CreateFont_41EEE0(dc, 0x92, 0); break;
            case 15: font = CreateFont_41EEE0(dc, 0x95, 0); break;
            case 16: font = CreateFont_41EEE0(dc, 0x98, 0); break;
            case 17: font = CreateFont_41EEE0(dc, 0x9b, 0); break;
            case 18: font = CreateFont_41EEE0(dc, 0x9e, 0); break;
            case 19: font = CreateFont_41EEE0(dc, 0xa1, 0); break;
            case 20: font = CreateFont_41EEE0(dc, 0xa4, 0); break;
            case 21: font = CreateFont_41EEE0(dc, 0xa7, 0); break;
            case 22: font = CreateFont_41EEE0(dc, 0xaa, 0); break;
            case 23: font = CreateFont_41EEE0(dc, 0xad, 0); break;
            case 24: font = CreateFont_41EEE0(dc, 0xb0, 0); break;
            case 25: font = CreateFont_41EEE0(dc, 0xb3, 0); break;
            case 26: font = CreateFont_41EEE0(dc, 0xb6, 0); break;
            case 33: font = CreateFont_41EEE0(dc, 0xcb, 0); break;
            case 34: font = CreateFont_41EEE0(dc, 0xce, 0); break;
            case 35: font = CreateFont_41EEE0(dc, 0xd1, 0); break;
            case 27: font = CreateFont_41EEE0(dc, 0xb9, 0); break;
            case 28: font = CreateFont_41EEE0(dc, 0xbc, 1); break;
            case 29: font = CreateFont_41EEE0(dc, 0xbf, 0); break;
            case 30: font = CreateFont_41EEE0(dc, 0xc2, 0); break;
            case 31: font = CreateFont_41EEE0(dc, 0xc5, 0); break;
            case 32: font = CreateFont_41EEE0(dc, 0xc8, 0); break;
            default:
                continue;
        }
        if (font != 0)
        {
            int old = SelectObject(dc, font);
            GetTextMetricsA(dc, &tm);
            (((TFontEntry41E*)this->fonts_20C))[i].font = font;
            (((TFontEntry41E*)this->fonts_20C))[i].aveWidth = tm.aveWidth;
            (((TFontEntry41E*)this->fonts_20C))[i].height =
                tm.height + (tm.extLeading != 0 ? tm.extLeading : 1);
            SelectObject(dc, old);
        }
    }
    (((TDrawArea*)this->drawArea_6C))->ReleaseDC_45FEA0(g_str_basegame_setup_fonts_64D8C0);
    return 1;
#endif
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
// 0x41EA60 (slot +0xB0) — allocate the 0x7E4 dialog through `new` from the
// 0x64D694 name, run its 0x4B9B60 four-argument setup with the +0x6C pointer,
// register the name through the 0x49F770 manager at 0x66EA48, mark the +0x420
// global state via 0x422420, and send (hwnd, 0xF, 0, 0) through the 0x61C2F4
// callback; the two setup failures return 0 and success returns 1.
MATCH_FUNC(0x41EA60)
int RGE_Base_Game::SetupBlankScreen_41EA60()
{
    T41EA60Dialog* p = new T41EA60Dialog(g_str_blank_screen_64D694);
    if (p == 0)
        return 0;
    if (!p->M_4B9B60(this->drawArea_6C, 0, -1, 0))
        return 0;
#ifdef MATCHED_NATIVE
    // 0x66EA48 and 0x61C2F4 still hold raw guest words in the native image, and
    // the 0x49F770/0x422420 matched bodies dereference guest-owned pointers; the
    // bring-up path only needs the allocated dialog and its setup call.
    (void)&g_panel_system_66ea48;
#else
    g_panel_system_66ea48.SetCurrentPanel_49F770(g_str_blank_screen_64D694, 0);
    Mark_422420();
    g_61C2F4(this->hwnd_28, 0xf, 0, 0);
#endif
    return 1;
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

MATCH_FUNC(0x41EB30)
void RGE_Base_Game::Init_41EB30()
{
    int one = 1;
    *(int*)((char*)this + 0x580) = one;
    *(int*)((char*)this + 0x5a0) = one;
    *(int*)((char*)this + 0x5c0) = one;
    *(int*)((char*)this + 0x6a0) = one;
    *(int*)((char*)this + 0x700) = one;
    *(int*)((char*)this + 0x564) = one;
    *(int*)((char*)this + 0x5e4) = one;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x41EB60)
void RGE_Base_Game::Shutdown_41EB60()
{
    if (g_664524_41EB60)
        g_664524_41EB60->M_422DD0();
    (&g_panel_system_66ea48)->Slot00_49FFD0();
    RGE_Game_World* w = world_41C;
    if (w && w->sounds_3c) {
        for (int i = 0; i < world_41C->sound_count_38; i++) {
            RGE_Sound* s = world_41C->sounds_3c[i];
            if (s)
                s->Reload_51FDD0(0);
        }
    }
    if (sounds_8C) {
        for (int j = 0; j < soundCount_88; j++) {
            T41EB60Ent* e = ((T41EB60Ent**)sounds_8C)[j];
            if (e)
                delete e;
        }
        operator delete((void*)sounds_8C);
        sounds_8C = 0;
    }
    ShutdownMusic_064();
    if (soundManager_90) {
        char (*names)[0x104] = (char (*)[0x104])((char*)this + 0xb50);
        int* vals = (int*)((char*)this + 0x1064);
        for (int k = 0; k < 5; k++) {
            vals[k] = 0;
            names[k][0] = 0;
        }
        if (((T41EB60Mgr*)soundManager_90)->M_520FB0(5, names, vals)) {
            __asm nop
        }
        T41EB60Mgr* m = (T41EB60Mgr*)soundManager_90;
        if (m)
            delete m;
        soundManager_90 = 0;
    }
    ResetSounds();
    if (soundSystem_80) {
        ((T41EB60Reg*)registry_1D4)->WriteInt_4BDF50(1, (const char*)0x64d844,
                                           -((T41EB60Scr*)soundSystem_80)->Get_4A2060());
        T41EB60Scr* scr = (T41EB60Scr*)soundSystem_80;
        if (scr)
            delete scr;
        soundSystem_80 = 0;
        g_664518 = 0;
    }
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x41ECF0)
int RGE_Base_Game::M_41ECF0()
{
    if (soundSystem_80 == 0)
    {
        if (!SetupSound_41E070())
            return 0;
        if (!LoadSounds_41E5D0())
            return 0;
        if (world_41C)
        {
            for (int i = 0; i < world_41C->sound_count_38; i++)
                ((TS41ECF0**)world_41C->sounds_3c)[i]->Reload_51FDD0(soundSystem_80);
        }
        g_panel_system_66ea48.Slot01_4A0000();
        TChatLog* o = g_chat_log_664524;
        if (o)
            o->M_422DE0((int)soundSystem_80);
        slot_049();
    }
    return 1;
}
#endif

#ifndef MATCHED_NATIVE
#define F41ED90 ((T41ED90Fields*)this)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x41ED90)
void RGE_Base_Game::ReadMusicSettings_41ED90()
{
    if (music_84)
    {
        ((T41ED90Gate*)music_84)->GetState_499A60(&F41ED90->f94, &F41ED90->f98,
            &F41ED90->f9c, &F41ED90->fa0, F41ED90->name_a4, &F41ED90->f1a8,
            &F41ED90->f1ac);
        ((T41ED90Gate*)music_84)->Forget_499660();
    }
}
#endif
#undef F41ED90

#ifndef MATCHED_NATIVE
#define F41ED90 ((T41ED90Fields*)this)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x41EDE0)
int RGE_Base_Game::ApplyMusicSettings_41EDE0()
{
    if (!music_84)
        return 1;
    if (F41ED90->f98 && F41ED90->f98 == F41ED90->f9c)
        ((T41ED90Gate*)music_84)->PlayTrack_498F00(F41ED90->f98, F41ED90->f1a8, F41ED90->f1ac);
    else if (F41ED90->f98 && F41ED90->f9c)
        ((T41ED90Gate*)music_84)->PlayRange_499020(F41ED90->f98, F41ED90->f9c,
            F41ED90->f1a8, F41ED90->fa0, F41ED90->f1ac);
    else if (F41ED90->name_a4[0])
        ((T41ED90Gate*)music_84)->PlayNamed_498F80(F41ED90->name_a4, F41ED90->f1a8, F41ED90->f1ac);
    return 1;
}
#endif
#undef F41ED90

#ifndef MATCHED_NATIVE
#define F41ED90 ((T41ED90Fields*)this)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x41EE80)
void RGE_Base_Game::ShutdownMusic_41EE80()
{
    if (music_84)
    {
        slot_048();
        ((TReg41EE80*)registry_1D4)->WriteInt_4BDF50(1, g_str_music_volume_64D85C,
            -((T41ED90Gate*)music_84)->volume_254);
        delete (T41ED90Gate*)music_84;
        music_84 = 0;
    }
}
#endif
#undef F41ED90

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
// 0x41EEE0 — dialog font options parser: read the first text field (0x100) via
// vtable slot +0x24; when empty return 0. Read a 0xA byte field at a2+1 and
// convert it through the matched 0x5FD067, read the 0xA field at a2+2, choose
// the size 0x2BC when the text contains "B"/"b" else 0x190, set italic when it
// contains "I"/"i", then run the 0x41EFE0 font setup with
// (a1, firstfield, converted, size, a3, italic).
MATCH_FUNC(0x41EEE0)
int RGE_Base_Game::CreateFont_41EEE0(int a1, int a2, int a3)
{
    char field3[0xc];
    char field2[0xc];
    char field1[0x100];
    GetString_41C920(a2, field1, 0x100);
    if (field1[0] == 0)
        return 0;
    GetString_41C920(a2 + 1, field2, 0xa);
    int converted = (int)atoi_5FD067(field2);
    GetString_41C920(a2 + 2, field3, 0xa);
    int size = (strstr_5FCC80(field3, g_str_b_64D8E4) != 0 ||
                strstr_5FCC80(field3, g_str_b_64D8E0) != 0) ? 0x2bc : 0x190;
    int italic = (strstr_5FCC80(field3, g_str_i_64D8DC) != 0 ||
                  strstr_5FCC80(field3, g_str_i_64D8D8) != 0) ? 1 : 0;
    return CreateFontEx_41EFE0(a1, field1, converted, size, a3, italic);
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
#pragma intrinsic(memset, strcpy)
MATCH_FUNC(0x41EFE0)
int RGE_Base_Game::CreateFontEx_41EFE0(int a1, char* a2, int a3, int a4, int a5, int a6)
{
    T41EFE0Font font;
    char buf[0x100];
    GetString_41C920(0x65, buf, 0x100);
    unsigned char charset = (unsigned char)atoi_5FD067(buf);
    memset(&font, 0, 0x3c);
    font.lfHeight = -g_61C1A4(a3, 0x60, 0x48);
    font.lfWidth = 0;
    font.lfEscapement = 0;
    font.lfOrientation = 0;
    font.lfWeight = a4;
    font.lfItalic = (unsigned char)a6;
    font.lfUnderline = 0;
    font.lfStrikeOut = (unsigned char)a5;
    font.lfCharSet = charset;
    font.lfOutPrecision = 0;
    font.lfClipPrecision = 0;
    font.lfQuality = 2;
    font.lfPitchAndFamily = 2;
    strcpy(font.lfFaceName, a2);
    return g_61C03C(&font);
}
#pragma function(memset, strcpy)
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV
#pragma function(memset)
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
MATCH_FUNC(0x41F0C0)
int RGE_Base_Game::CheckCD_41F0C0(int a1)
{
#ifdef MATCHED_NATIVE
    (void)a1;
    return 1;
#else
    unsigned long serial;
    unsigned long flags;
    unsigned long maxLen;
    char volName[0x100];
    char fsName[0x100];
    if (this->progInfo_24->field_408 == 0)
        return 1;
    if (a1 > 0)
    {
        int n = 0;
        for (int i = 0; i < 9; i++)
        {
            if ((((S42D580 *)this->comm_1B0))->M_42D580(i + 1) == 2
                && M_421860(i))
                n++;
        }
        return a1 <= this->progInfo_24->field_40c * n;
    }
    if (g_66456C != 0)
        return 1;
    char* root = this->registry_1D4
                     ->ReadString_4BE010(0, g_str_cdpath_64D83C);
    if (root == 0)
        return 0;
    if (GetDriveTypeA(root) != 5)
        return 0;
    if (!GetVolumeInformationA(root, volName, 0x100, &serial, &maxLen, &flags,
                               fsName, 0x100))
        return 0;
    return strcmpi_5FF460(volName, (this->progInfo_24->volume_2fd)) == 0;
#endif
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
// 0x41F200 / 0x41F3A0 / 0x41F0C0 / 0x465270 — startup gates. The native build
// keeps their old success contracts (return 1); the VC6 bodies are the
// original logic.
//
// 0x41F200 — expiry gate (config +0x87C). mktime (0x5FD839) of the config
// date (+0x880 month, +0x882 day, +0x884 year) against time (0x5FD3A5); the
// registry path is the first 9 chars of config +0x418 plus "X", the value
// "DT2". After the date: `new` the 0x110 registry object (0x4BDE90), set DT2
// = 1 unless it already reads 1, destroy (0x4BDF10) + free, return 0. Before
// it: return 0 when DT2 already reads 1 (or the allocation fails: 1), else 1.
MATCH_FUNC(0x41F200)
int RGE_Base_Game::CheckExpiry_41F200()
{
#ifdef MATCHED_NATIVE
    return 1;
#else
    int now;
    char name[8];
    char path[0x14];
    TTm tm;
    for (int i = 0; i < 9; i++)
        ((int*)&tm)[i] = 0;
    tm.mon = this->progInfo_24->month_880 - 1;
    tm.mday = this->progInfo_24->day_882;
    tm.year = this->progInfo_24->year_884;
    int expiry = mktime_5FD839(&tm);
    time_5FD3A5(&now);
    strncpy_5FCB40(path, (this->progInfo_24->cmdline_418), 9);
    path[9] = 'X';
    path[10] = 0;
    name[0] = 'D';
    name[1] = 'T';
    name[2] = '2';
    name[3] = 0;
    if (now > expiry)
    {
        TRegistry* reg = new TRegistry(path);
        if (reg == 0)
            return 0;
        if (reg->ReadInt_4BE080(0, name) != 1)
            reg->WriteInt_4BDF50(0, name, 1);
        delete reg;
        return 0;
    }
    TRegistry* reg = new TRegistry(path);
    if (reg == 0)
        return 1;
    if (reg->ReadInt_4BE080(0, name) == 1)
    {
        delete reg;
        return 0;
    }
    delete reg;
    return 1;
#endif
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
// 0x41F3A0 should only be reached when the device path is active; it
// checks the shell: seed +0x38 through the 0x61C190 slot, compare the 0x61C188
// version with 0xB7, then on that version find the window by the className/
// windowName config strings (0x61C2F0) and either run the 0x422180 name check
// plus the 0x61C2F4 message and 0x61C198 destroy path, or the 0x61C2A0 detail
// chain (0x61C2FC/0x61C2A4/0x61C2A8/0x61C2AC), finally clearing +0x38 through
// 0x61C198/0x61C1A8. Success returns 1; the found-window cleanup returns 0.
MATCH_FUNC(0x41F3A0)
int RGE_Base_Game::M_41F3A0()
{
#ifdef MATCHED_NATIVE
    return 1;
#else
    int cfg = (int)this->progInfo_24;
    int version;
    *(int*)((char*)this + 0x38) =
        CreateMutexA(0, 1, cfg);
    version = GetLastError();
    if (version == 0xb7)
    {
        int found;
        cfg = (int)this->progInfo_24;
        // 0x61C2F0 = the IAT entry of USER32!FindWindowA (declared above with pointer parameters)
        found = (*(int (__stdcall**)(int, char*))ADDR(0x61c2f0))(
            cfg, (char*)(cfg + 0x7a));
        if (found != 0)
        {
            if (M_422180(g_str_lobby_64D8E8))
            {
                SendMessageA((void*)found, 0x10, 0, 0);
                if (*(int*)((char*)this + 0x38) != 0)
                    ReleaseMutex(
                        *(int*)((char*)this + 0x38));
                return 1;
            }
            if (IsIconic((void*)found) != 0)
                ShowWindow((void*)found, 1);
            SetForegroundWindow(found);
            BringWindowToTop(GetLastActivePopup(found));
        }
        if (*(int*)((char*)this + 0x38) != 0)
        {
            ReleaseMutex(
                *(int*)((char*)this + 0x38));
            CloseHandle(*(void**)((char*)this + 0x38));
            *(int*)((char*)this + 0x38) = 0;
        }
        return 0;
    }
    if (*(int*)((char*)this + 0x38) != 0)
        ReleaseMutex(
            *(int*)((char*)this + 0x38));
    return 1;
#endif
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

MATCH_FUNC(0x41F470)
int RGE_Base_Game::M_41F470()
{
    if (field_2C == 0)
    {
        M_41F540();
        g_61C298(hwnd_28, 0);
        return 0;
    }
    if (g_61C2A0((int)hwnd_28) != 0)
    {
        g_61C298(hwnd_28, 0);
        return 0;
    }
    if (appActive_30 == 0)
    {
        int local[4];
        if (g_61C29C(hwnd_28, local, 0) != 0)
            drawSystem_68->Present_45EF10((TRect*)local);
        g_61C298(hwnd_28, 0);
        return 0;
    }
    switch (drawSystem_68->Restore_45E930() & 0xff)
    {
    case 1:
        return 0;
    case 2:
        drawSystem_68->Clear_45EA60();
        Mark_422420();
        break;
    case 3:
        g_61C298(hwnd_28, 0);
        g_61C2EC(hwnd_28);
        return 0;
    }
    return 1;
}

MATCH_FUNC(0x41F540)
void RGE_Base_Game::M_41F540()
{
    if (hwnd_28) {
        void* got = g_61C2B0(hwnd_28);
        char buf[16];
        g_61C2C4(hwnd_28, buf);
        int size = g_61C040(4);
        g_61C294(got, buf, size);
        g_61C2B4(hwnd_28, got);
    }
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x41F590)
T5E28B0* RGE_Base_Game::Make_41F590()
{
    return new T5E28B0();
}
#endif

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
#pragma function(strcpy)
MATCH_FUNC(0x41F5F0)
void RGE_Base_Game::M_41F5F0()
{
    g_61C2F4(this->hwnd_28, 0x10, 0, 0);
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV
#pragma intrinsic(strcpy)

MATCH_FUNC(0x41F610)
void RGE_Base_Game::Set_41F610(int a, int b)
{
    field_1DC = a;
    field_1E0 = b;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x41F630)
void RGE_Base_Game::SelectPlayer_41F630(short p)
{
    if (world_41C && p < world_41C->player_count_48)
    {
        world_41C->curr_player_94 = p;
        world_41C->map_34->Reset_47C800();
    }
}
#endif

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
MATCH_FUNC(0x41F660)
int RGE_Base_Game::Hook_41F660(int a1)
{
    if (gameMode_1D8 == 7)
        return 0;
    if (!(char)a1 && !Get9AA_4217C0())
        return 0;
    return ((T41B0*)comm_1B0)->M_42D210();
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
#pragma function(strcpy)
MATCH_FUNC(0x41F6A0)
void* RGE_Base_Game::Font_41F6A0(int index)
{
    int v2 = this->fonts_20C;
    if (!v2)
        return 0;
    return (void*)(v2 + 12 * index);
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
#pragma function(strcpy)
MATCH_FUNC(0x41F6C0)
int RGE_Base_Game::Shape_41F6C0(int index)
{
    int* p = this->shapes_7C;
    if (p == 0) { return 0; }
    return p[index];
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
#pragma function(strcpy)
MATCH_FUNC(0x41F6E0)
int RGE_Base_Game::Sound_41F6E0(int i)
{
    if (sounds_8C == 0 || i < 0 || i >= soundCount_88)
        return 0;
    return ((int*)sounds_8C)[i];
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x41F710)
void RGE_Base_Game::M_41F710()
{
    ((T42D2E0*)comm_1B0)->TogglePause_42D2E0();
    if (world_41C)
        ((W41F710*)world_41C)->b28 = 1;
}
#endif

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
MATCH_FUNC(0x41F730)
void RGE_Base_Game::Hook_41F730(int a1, int a2)
{
    field_B3C = Hook_41F660(1);
    if (a1 != field_B3C) {
        if (a1) {
            field_B40 = a2;
            M_41F710();
        } else {
            field_B40 = 0;
            M_41F710();
        }
    }
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
// 0x41F780 — unpack a mouse message: lParam low/high words into pt (values
// above 60000 wrap to negative), wParam MK_LBUTTON/MK_RBUTTON/MK_CONTROL/
// MK_SHIFT bits into the four flags.
MATCH_FUNC(0x41F780)
void RGE_Base_Game::UnpackMouse_41F780(int keys, int lParam, TMousePt41F780* pt, int* left, int* right,
                          int* ctrl, int* shift)
{
    pt->x = lParam & 0xffff;
    pt->y = (unsigned int)lParam >> 16;
    if (pt->x > 60000)
        pt->x -= 0x10000;
    if (pt->y > 60000)
        pt->y -= 0x10000;
    *left = keys & 1;
    *right = keys & 2;
    *ctrl = keys & 8;
    *shift = keys & 4;
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
MATCH_FUNC(0x41F7F0)
void RGE_Base_Game::M_41F7F0(TMousePt41F780* pt)
{
#ifndef MATCHED_NATIVE
    GetCursorPos(pt);
    if (!progInfo_24->field_894) {
        ScreenToClient(hwnd_28, pt);
        if (pt->x > 60000)
            pt->x -= 0x10000;
        if (pt->y > 60000)
            pt->y -= 0x10000;
    }
#else
    (void)pt;
#endif
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
#pragma function(strcpy)
MATCH_FUNC(0x41F840)
T41F840Player* RGE_Base_Game::CurrentPlayer_41F840()
{
    int v1 = ((int)this->world_41C);
    if (v1) {
        short count = *(short*)(v1 + 0x48);
        if (count >= 1) {
            short index = *(short*)(v1 + 0x94);
            if (index < count && index >= 0)
                return *(T41F840Player**)(*(int*)(v1 + 0x4c) + 4 * index);
        }
    }
    return 0;
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
#pragma function(strcpy)
MATCH_FUNC(0x41F880)
int RGE_Base_Game::Find_41F880(int value)
{
    for (int i = 0; i < 9; ++i) {
        if (value == this->array_9E4[i])
            return i;
    }
    return -1;
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
#pragma function(strcpy)
// 0x41F8A0 — pass the window handle at +0x28 to the global API slot.
MATCH_FUNC(0x41F8A0)
int RGE_Base_Game::M_41F8A0()
{
    return g_61C2CC(this->hwnd_28);
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
#pragma function(strcpy)
MATCH_FUNC(0x41F8B0)
void RGE_Base_Game::M_41F8B0()
{
    if (field_1f4 != 0)
        return;
    if (customMouse_74 != 0 && field_1f8 == 0)
        mousePtr_1E8->Enable_48B4F0();
    else
    {
        g_61C284(field_1fc);
        g_61C288(hwnd_28, -0xc, field_1fc);
    }
    field_1f4 = 1;
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV
#pragma intrinsic(strcpy)

MATCH_FUNC(0x41F920)
void RGE_Base_Game::M_41F920()
{
    if (field_1f4 != 0) {
        if (customMouse_74 == 0 || field_1f8 != 0) {
            g_61C284(0);
            g_61C288(hwnd_28, -0xc, 0);
        } else {
            ((C_cluster_48B300*)mousePtr_1E8)->Disable_48B490();
        }
        field_1f4 = 0;
    }
}

// 0x41F980 — choose the system or the game cursor: with +0x74 set the
// argument decides (+0x1F8), else the system one. Game cursor: clear the
// window class cursor and show the +0x1E8 pointer (0x48B4F0 while the latch
// +0x1F4 is set, else 0x48B490); system cursor: 0x48B490, then restore the
// latched +0x1FC cursor (or none).
MATCH_FUNC(0x41F980)
void RGE_Base_Game::M_41F980(int show)
{
    if (customMouse_74 != 0)
        field_1f8 = show;
    else
        field_1f8 = 1;
    if (customMouse_74 != 0 && field_1f8 == 0) {
        g_61C284(0);
        g_61C288(hwnd_28, -0xc, 0);
        if (field_1f4 != 0)
            ((C_cluster_48B300*)mousePtr_1E8)->Enable_48B4F0();
        else
            ((C_cluster_48B300*)mousePtr_1E8)->Disable_48B490();
        return;
    }
    ((C_cluster_48B300*)mousePtr_1E8)->Disable_48B490();
    if (field_1f4 != 0) {
        g_61C284(field_1fc);
        g_61C288(hwnd_28, -0xc, field_1fc);
    } else {
        g_61C284(0);
        g_61C288(hwnd_28, -0xc, 0);
    }
}

MATCH_FUNC(0x41FA40)
void RGE_Base_Game::SetCursor_41FA40(int a1)
{
    field_1fc = a1;
    if (a1 != 0)
        g_66459C = a1;
    if (field_1f4 != 0) {
        if (customMouse_74 == 0 || field_1f8 != 0) {
            g_61C284(field_1fc);
            g_61C288(hwnd_28, -0xc, field_1fc);
        }
    }
}

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
#pragma function(strcpy)
MATCH_FUNC(0x41FAA0)
void RGE_Base_Game::SetCursor_41FAA0(int a1)
{
    mousePtr_1E8->SelectRow_48B3C0(a1);
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
MATCH_FUNC(0x41FAC0)
#ifndef MATCHED_NATIVE
int __stdcall sub_41FAC0(TRIBE_Game* a1, int hwnd, int msg, int wp, int lp)
{
    char* o = (char*)a1;
    int v17;
    if (*(void**)(o + 0x80) != 0)
        ((TButtonPanel*)*(void**)(o + 0x80))->RightDblClick_5C6880(hwnd, msg, wp, lp);
    if (*(void**)(o + 0x84) != 0)
        ((C_cluster_498F00*)*(void**)(o + 0x84))->HandleMessage_4998B0(hwnd, msg, wp, lp);
    v17 = 0;
    if (g_panel_system_66ea48.GetCurrentPanel_49F620() != 0)
    {
        v17 = ((TMsgSink41*)g_panel_system_66ea48.GetCurrentPanel_49F620())->Vt_18(hwnd, msg, wp, lp);
        if (v17 != 0 && msg != 0x200 && msg != 0x113)
            return v17;
    }
    switch ((unsigned)msg)
    {
    case 0xf:
        {
            void* focus = GetFocus();
            if (focus == (void*)hwnd || (focus != 0 && GetParent(focus) == (void*)hwnd))
            {
                if (!((TWinProcObj*)o)->Vt_59(hwnd, msg, wp, lp))
                    return v17;
            }
        }
        break;
    case 6:
        if (*(int*)(o + 0x2c) != 0)
        {
            int lo = wp & 0xffff;
            int hi = (unsigned)wp >> 16;
            if (lo == 0 && IsWindow((void*)lp))
            {
                if (GetWindowThreadProcessId((void*)lp, 0) == GetWindowThreadProcessId(*(void**)(o + 0x28), 0))
                    g_6645C0 = lp;
            }
            if (hwnd == *(int*)(o + 0x28) && lo != 0 && hi != 0 && g_6645C0 != 0)
                g_6645C0 = 0;
        }
        break;
    case 5:
        {
            char* d = *(char**)(o + 0x68);
            if (d != 0 && *(int*)(d + 0x50) != 0)
                break;
            if (!((TWinProcObj*)o)->Vt_63(hwnd, msg, wp, lp))
                return v17;
        }
        break;
    case 0x10:
        if (!((TWinProcObj*)o)->Vt_66(hwnd, msg, wp, lp))
            return v17;
        break;
    case 2:
        if (!((TWinProcObj*)o)->Vt_67(hwnd, msg, wp, lp))
            return v17;
        break;
    case 0x13:
        if (*(int*)(o + 0x2c) != 0)
            g_panel_system_66ea48.M_49FED0();
        break;
    case 0x100:
    case 0x104:
        if (!((TWinProcObj*)o)->Vt_55(hwnd, msg, wp, lp))
            return v17;
        break;
    case 0x101:
        if (wp == 0x2c || (wp == 0x7b && GetKeyState(0x11) < 0))
        {
            if (*(int*)(o + 0x2c) != 0 && *(int*)(o + 0x30) != 0
                && *(char**)(o + 0x68) != 0 && *(int*)(*(char**)(o + 0x68) + 0xc) != 0)
            {
                TKeyDlg41FA* dlg = 0;
                if (*(void**)(o + 0x80) != 0)
                {
                    dlg = new TKeyDlg41FA(*(void**)(o + 0x80), g_str_pscreen_wav_64D900, 0xc4b7);
                    if (dlg != 0)
                    {
                        dlg->M_5207B0(0, -1, 0);
                        dlg->Play_520A80(1);
                    }
                }
                (*(T461CE0**)(*(char**)(o + 0x68) + 0xc))->Snapshot_461CE0(
                    (int)g_str_aoe_d_bmp_64D8F0, (int)g_64D4EC);
                if (dlg != 0)
                    delete dlg;
            }
        }
        break;
    case 0x105:
        if (wp == 0x12 && g_panel_system_66ea48.GetCurrentPanel_49F620() != 0)
            ((TMsgSink41*)g_panel_system_66ea48.GetCurrentPanel_49F620())->Vt_59();
        break;
    case 0x1c:
        if (*(int*)(o + 0x2c) != 0)
        {
            if (wp == 1)
            {
                if (g_6645A8 != 0)
                {
                    SetCursor(0);
                    SetClassLongA(*(void**)(o + 0x28), -12, 0);
                    if (*(int*)(o + 0x1d8) != 1)
                        ((TWinProcObj*)o)->Vt_47();
                    g_6645A8 = 0;
                    if (*(TDraw41FA**)(o + 0x68) != 0)
                    {
                        (*(TDraw41FA**)(o + 0x68))->Restore_45E930();
                        (*(TDraw41FA**)(o + 0x68))->Clear_45EA60();
                        a1->Mark_422420();
                    }
                    g_panel_system_66ea48.M_49FF20();
                    if (*(int*)(o + 0x1d8) != 1)
                    {
                        if (*(TDraw41FA**)(o + 0x68) != 0)
                        {
                            (*(TDraw41FA**)(o + 0x68))->Clear_45E8F0();
                            (*(TDraw41FA**)(o + 0x68))->M_45F6F0(0, 0x100, *(char**)(o + 0x68) + 0xb8);
                        }
                        a1->Mark_422420();
                        InvalidateRect(*(void**)(o + 0x28), 0, 1);
                        g_66454C = 10;
                        g_664550 = timeGetTime();
                        g_6645AC = 1;
                    }
                }
            }
            else if (g_6645A8 == 0)
            {
                SetClassLongA(*(void**)(o + 0x28), -12, 0);
                if (*(int*)(o + 0x1d8) != 1)
                    ((TWinProcObj*)o)->Vt_46();
                g_6645A8 = 1;
                if (*(int*)(o + 0x1d8) != 1 && *(void**)(o + 0x1e8) != 0)
                    (*(T48A610w**)(o + 0x1e8))->Detach_48A610();
            }
        }
        if (!((TWinProcObj*)o)->Vt_60(hwnd, msg, wp, lp))
            return v17;
        break;
    case 0x111:
        if (!((TWinProcObj*)o)->Vt_57(hwnd, msg, wp, lp))
            return v17;
        break;
    case 0x113:
        ((TWinProcObj*)o)->Vt_52();
        break;
    case 0x200:
        if (!((TWinProcObj*)o)->Vt_53(hwnd, msg, wp, lp))
            return v17;
        if (g_664508 != 0)
        {
            if (*(void**)(o + 0x1f8) == 0)
            {
                SetCursor(0);
                SetClassLongA(*(void**)(o + 0x28), -12, 0);
                a1->M_41F8B0();
            }
            else
                SetCursor(*(void**)(o + 0x1fc));
            g_664508 = 0;
        }
        break;
    case 0x20a:
        if (!((TWinProcObj*)o)->Vt_54(hwnd, msg, wp, lp))
            return v17;
        break;
    case 0x112:
        if (wp == 0xf100 && *(int*)(*(char**)(o + 0x24) + 0x894) != 0)
        {
            if (!IsIconic(*(void**)(o + 0x28)))
                return 0;
        }
        break;
    case 0x116:
        if (!((TWinProcObj*)o)->Vt_61(hwnd, msg, wp, lp))
            return v17;
        break;
    case 0x212:
        if (!((TWinProcObj*)o)->Vt_62(hwnd, msg, wp, lp))
            return v17;
        break;
    case 0x30f:
        if (!((TWinProcObj*)o)->Vt_65(hwnd, msg, wp, lp))
            return v17;
        break;
    case 0x218:
        if (wp == 0)
            return 0x424d5144;
        break;
    case 0x311:
        if (!((TWinProcObj*)o)->Vt_64(hwnd, msg, wp, lp))
            return v17;
        break;
    case 0x400:
        if (!((TWinProcObj*)o)->Vt_56(hwnd, msg, wp, lp))
            return v17;
        break;
    case 0x3b9:
        if (!((TWinProcObj*)o)->Vt_58(hwnd, msg, wp, lp))
            return v17;
        break;
    }
    return DefWindowProcA((void*)hwnd, msg, wp, lp);
}
#else
int __stdcall sub_41FAC0(TRIBE_Game* a1, int a2, int a3, int a4, int a5)
{
    char* o = (char*)a1;
    int hwnd = a2;
    int msg = a3;
    int wp = a4;
    int lp = a5;
    int v17 = 0;

    if (*(void**)(o + 0x80) != 0)
        ((TButtonPanel*)*(void**)(o + 0x80))->RightDblClick_5C6880(hwnd, msg, wp, lp);
    if (*(void**)(o + 0x84) != 0)
        ((C_cluster_498F00*)*(void**)(o + 0x84))->HandleMessage_4998B0(hwnd, msg, wp, lp);

    if (g_panel_system_66ea48.GetCurrentPanel_49F620() != 0)
    {
        int v8 = g_panel_system_66ea48.GetCurrentPanel_49F620();
        v17 = ((TMsgSink41*)v8)->Vt_18(hwnd, msg, wp, lp);
        if (v17 != 0 && msg != 512 && msg != 275)
            return v17;
    }

    unsigned top = (unsigned)msg;
    switch (top)
    {
    case 0x112:  // WM_SYSCOMMAND-ish payload (61696)
        if (wp != 61696)
            return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
        if (*(int*)(*(int*)(o + 0x24) + 2196) == 0)
            return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
        {
            int iconic = IsIconic(*(void**)(o + 0x28));
            if (iconic)
                return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
            return iconic;
        }
    case 0x113:  // WM_TIMER
        ((TWinProcObj*)o)->Vt_52();
        return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
    case 0x116:  // WM_SYSTIMER/MENUSELECT? 278
        if (((TWinProcObj*)o)->Vt_61(hwnd, msg, wp, lp))
            return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
        return v17;
    case 0x200:  // WM_MOUSEMOVE
        if (!((TWinProcObj*)o)->Vt_53(hwnd, msg, wp, lp))
            return v17;
        if (g_664508 != 0)
        {
            if (*(void**)(o + 0x1f8) != 0)
                SetCursor(*(void**)(o + 0x1f8));
            else
            {
                SetCursor(0);
                SetClassLongA(*(void**)(o + 0x28), -12, 0);
                a1->M_41F8B0();
            }
            g_664508 = 0;
        }
        return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
    case 0x20a:  // WM_RBUTTONDOWN? 522
        if (((TWinProcObj*)o)->Vt_54(hwnd, msg, wp, lp))
            return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
        return v17;
    case 0x273:  // WM_COMMAND
        if (((TWinProcObj*)o)->Vt_57(hwnd, msg, wp, lp) == 0)
            return v17;
        return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
    case 530:
        if (((TWinProcObj*)o)->Vt_62(hwnd, msg, wp, lp) == 0)
            return v17;
        return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
    case 536:
        if (wp == 0)
            return 1112363332;
        return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
    case 783:
        if (((TWinProcObj*)o)->Vt_65(hwnd, msg, wp, lp) == 0)
            return v17;
        return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
    case 785:
        if (((TWinProcObj*)o)->Vt_64(hwnd, msg, wp, lp) == 0)
            return v17;
        return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
    case 953:
        if (((TWinProcObj*)o)->Vt_58(hwnd, msg, wp, lp) == 0)
            return v17;
        return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
    case 1024:
        if (((TWinProcObj*)o)->Vt_56(hwnd, msg, wp, lp) == 0)
            return v17;
        return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
    case 0x100:  // WM_KEYDOWN
    case 0x104:  // WM_SYSKEYDOWN
        if (((TWinProcObj*)o)->Vt_55(hwnd, msg, wp, lp))
            return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
        return v17;
    case 0x101:  // WM_KEYUP
        if (wp == 44 || (wp == 123 && GetKeyState(17) < 0))
        {
            if (*(int*)(o + 0x2c) != 0 && *(int*)(o + 0x30) != 0)
            {
                int v13 = *(int*)(o + 0x68);
                if (v13 != 0 && *(int*)((char*)(size_t)v13 + 12) != 0)
                {
                    if (*(void**)(o + 0x80) != 0)
                        new_5F8F60(32);
                    sub_461CE0(*(int*)g_str_aoe_d_bmp_64D8F0,
                               (int)(size_t)g_64D4EC);
                }
            }
        }
        return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
    case 0x105:  // WM_SYSKEYUP/CAPTURE
        if (wp == 18
            && g_panel_system_66ea48.GetCurrentPanel_49F620() != 0)
        {
            int v14 = g_panel_system_66ea48.GetCurrentPanel_49F620();
            ((TMsgSink41*)v14)->Vt_59();
        }
        return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
    case 0x10:  // WM_CLOSE
        if (((TWinProcObj*)o)->Vt_66(hwnd, msg, wp, lp))
            return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
        return v17;
    case 0x0f:  // WM_SETFOCUS
        {
            void* focus = GetFocus();
            if ((focus != *(void**)(o + 0x28)
                 && (focus == 0 || GetParent(focus) != *(void**)(o + 0x28)))
                || ((TWinProcObj*)o)->Vt_59(hwnd, msg, wp, lp))
                return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
            return v17;
        }
    case 5:  // WM_SIZE
        {
            int v12 = *(int*)(o + 0x68);
            if ((v12 != 0 && *(int*)((char*)(size_t)v12 + 80) != 0)
                || ((TWinProcObj*)o)->Vt_63(hwnd, msg, wp, lp))
                return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
            return v17;
        }
    case 6:  // WM_ACTIVATE
        if (*(int*)(o + 0x2c) != 0)
        {
            int right_high = (unsigned short)((unsigned)wp >> 16);
            if ((unsigned short)wp == 0)
            {
                if (IsWindow((void*)(size_t)lp))
                {
                    int pid = GetWindowThreadProcessId(*(void**)(o + 0x28), 0);
                    if (GetWindowThreadProcessId((void*)(size_t)lp, 0) == pid)
                        g_6645C0 = lp;
                }
                hwnd = a2;
            }
            if (hwnd == *(int*)(o + 0x28) && (unsigned short)wp != 0
                && right_high != 0 && g_6645C0 != 0)
                g_6645C0 = 0;
        }
        return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
    case 2:  // WM_DESTROY
        if (((TWinProcObj*)o)->Vt_67(hwnd, msg, wp, lp))
            return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
        return v17;
    case 0x1c:  // WM_ACTIVATEAPP
        if (*(int*)(o + 0x2c) != 0)
        {
            if (wp == 1)
            {
                if (g_6645A8 != 0)
                {
                    SetCursor(0);
                    SetClassLongA(*(void**)(o + 0x28), -12, 0);
                    if (*(int*)(o + 0x1d8) != 1)
                        ((TWinProcObj*)o)->Vt_47();
                    g_6645A8 = 0;
                    int v15 = *(int*)(o + 0x68);
                    if (v15 != 0)
                    {
                        sub_45E930((void*)(size_t)v15);
                        ((S45EA60*)(size_t)v15)->Clear_45EA60();
                        a1->Mark_422420();
                    }
                    g_panel_system_66ea48.M_49FF20();
                    if (*(int*)(o + 0x1d8) != 1)
                    {
                        if (*(int*)(o + 0x68) != 0)
                        {
                            sub_45E8F0();
                            sub_45F6F0(0, 256, *(int*)(o + 0x68) + 184);
                        }
                        a1->Mark_422420();
                        InvalidateRect(*(void**)(o + 0x28), 0, 1);
                        g_66454C = 10;
                        g_664550 = WinTime();
                        g_6645AC = 1;
                    }
                }
            }
            else if (g_6645A8 == 0)
            {
                SetClassLongA(*(void**)(o + 0x28), -12, 0);
                if (*(int*)(o + 0x1d8) != 1)
                    ((TWinProcObj*)o)->Vt_46();
                g_6645A8 = 1;
                if (*(int*)(o + 0x1d8) != 1 && *(int*)(o + 0x1e8) != 0)
                    sub_48A610();
            }
        }
        if (((TWinProcObj*)o)->Vt_60(hwnd, msg, wp, lp))
            return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
        return v17;
    case 19:  // WM_ERASEBKGND? 19
        if (*(int*)(o + 0x2c) != 0)
            g_panel_system_66ea48.M_49FED0();
        return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
    default:
        return DefWindowProcA((void*)(size_t)hwnd, top, wp, lp);
    }
}
#endif
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
// 0x420450 — periodic tick housekeeping. Return 0 when +0x2C or +0x28 is
// clear. Otherwise, with +0x30 set, +0x1D8 not 1 and a +0x68 child, refresh
// that child (0x45F8A0) when the tick delta since the guest 0x664550 stamp has
// reached 0xFA, then store the new stamp. With a +0x80 child, seed it through
// M_5C6880(+0x28, 0x113, 0, 0), accumulate the 0x0F stats slot with the tick
// delta, refresh the optional +0x90 child through M_5214E0, and accumulate the
// 0x10 stats slot with its own tick delta. When the 0x66EA48 accessor yields an
// object, call its slot +0x4C. With a +0x1B0 child and a nonzero 0x4217C0 probe
// on this object, run ReceivePump_427120 on the child and accumulate the 0x0E stats slot.
// Finally dispatch slot 83 when +0x918 is set and slot 84 when +0x91C is set,
// returning 1.
MATCH_FUNC(0x420450)
int RGE_Base_Game::Idle_420450()
{
    int (__stdcall *tick)();
    if (this->field_2C == 0 || hwnd_28 == 0)
        return 0;
    tick = g_61C3C8;
    if (appActive_30 != 0)
    {
        if (this->gameMode_1D8 != 1)
        {
            if (this->drawSystem_68 != 0)
            {
                int t = tick();
                if ((unsigned int)(t - g_664550) >= 0xfa)
                {
                    (this->drawSystem_68)->SetPaletteEntries_45F8A0();
                    g_664550 = t;
                }
            }
        }
    }
    if (this->soundSystem_80 != 0)
    {
        int t = tick();
        ((TButtonPanel*)(this->soundSystem_80))->RightDblClick_5C6880(
            (int)hwnd_28, 0x113, 0, 0);
        g_game_6645c4->Add_41C800(0xf, tick() - t);
        int t2 = tick();
        if (this->soundManager_90 != 0)
            ((TSound_Driver*)(((void *)this->soundManager_90)))->M_5214E0();
        g_game_6645c4->Add_41C800(0x10, tick() - t2);
    }
    T49F620Result* res = (T49F620Result*)g_panel_system_66ea48.GetCurrentPanel_49F620();
    if (res != 0)
        res->Vt_13();
    if (this->comm_1B0 != 0)
    {
        if (Get9AA_4217C0() != 0)
        {
            int t = tick();
            ((TCommunications_Handler*)(this->comm_1B0))->ReceivePump_427120();
            g_game_6645c4->Add_41C800(0xe, tick() - t);
        }
    }
    if (*(int*)((char*)this + 0x918) != 0)
        slot_083();
    if (*(int*)((char*)this + 0x91c) != 0)
        slot_084();
    return 1;
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
#ifndef MATCHED_NATIVE
// 0x420590 — mouse-wheel handler stub: every branch on the wheel delta and the
// MK_* key bits is an `__asm nop` (the inline asm also forces the ebp frame);
// returns 1 when inactive, else leaves eax as is.
#pragma warning(disable: 4035)
MATCH_FUNC(0x420590)
int RGE_Base_Game::OnMouseWheel_420590(int hwnd, int msg, unsigned int wParam, int lParam)
{
    if (!field_2C)
        return 1;
    short delta = (short)(wParam >> 16);
    if (delta > 0)
        __asm nop
    else if (delta < 0)
        __asm nop
    else
        __asm nop
    if (wParam & 8)
        __asm nop
    if (wParam & 1)
        __asm nop
    if (wParam & 0x10)
        __asm nop
    if (wParam & 2)
        __asm nop
    if (wParam & 4)
        __asm nop
}
#endif
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
MATCH_FUNC(0x4205E0)
int RGE_Base_Game::OnMouseMove_4205E0(int hwnd, int msg, int wParam, int lParam)
{
#ifndef MATCHED_NATIVE
    if (this->field_2C)
    {
        if (this->customMouse_74 && !this->field_1f8)
        {
            if ((((C_cluster_48ACF0 *)this->mousePtr_1E8))->Both_48A870())
                (((C_cluster_48ACF0 *)this->mousePtr_1E8))->Poll_48B5B0();
            else
                (((C_cluster_48ACF0 *)this->mousePtr_1E8))->Draw_48B000(0);
        }
        TMousePt41F780 pt;
        int left, right, ctrl, shift;
        UnpackMouse_41F780(wParam, lParam, &pt, &left, &right, &ctrl, &shift);
        HandleMouse_114(pt.x, pt.y, left, right, ctrl, shift);
        Idle_0D0();
    }
#else
    (void)hwnd; (void)msg; (void)wParam; (void)lParam;
#endif
    return 1;
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4206A0)
int RGE_Base_Game::OnKeyDown_4206A0(int hwnd, int msg, int wParam, int lParam)
{
    if (!field_2C)
        return 1;
    g_664304_4206A0 = wParam;
    g_664300_4206A0 = lParam & 0xffff;
    g_6642fc_4206A0 = GetKeyState(0x11) < 0;
    g_6642f8_4206A0 = GetKeyState(0x12) < 0;
    g_6642f4_4206A0 = GetKeyState(0x10) < 0;
    if (hwnd == (int)hwnd_28 && msg == 0x104 &&
        (g_664304_4206A0 == 0x12 || g_664304_4206A0 == 0x20 || g_664304_4206A0 == 0x79) &&
        progInfo_24->field_894 && !IsIconic(hwnd_28))
        return 0;
    if (g_664304_4206A0 == 0x1b) {
        int p = (int)g_panel_system_66ea48.FindPanel_49F630((const char*)0x64d90c);
        if (g_panel_system_66ea48.GetCurrentPanel_49F620() == p) {
            g_panel_system_66ea48.ReturnFromPanel_49F7C0(1);
            if (comm_1B0) {
                ((C_global_669558*)comm_1B0)->UnlinkToLevel_42D020(5);
                ((C_global_669558*)comm_1B0)->PostNotify_428460(0x17ac);
                ((C_global_669558*)comm_1B0)->PostNotify_428460(0x17b3);
            }
        }
    }
    if (((V4206A0*)this)->Key_118(g_664304_4206A0, g_664300_4206A0, g_6642fc_4206A0,
                                  g_6642f8_4206A0, g_6642f4_4206A0))
        return 1;
    return 0;
}
#endif
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
MATCH_FUNC(0x4207F0)
bool RGE_Base_Game::OnUserMessage_4207F0(int a1, int a2, int a3, int a4)
{
    (void)a1; (void)a2;
    if (((TCommunications_Handler*)comm_1B0)->UpdateSessionStatus_42C290() >= 13 && !g_6645b0) {
        if (a3 == 0x17bc)
            world_41C->players_4c[Get_422210(a4)]->CmdResign_4AE350(a4, 1);
        else if (a3 == 0x17bd)
            world_41C->players_4c[Get_422210(a4)]->CmdResign_4AE350(a4, 0);
    }
    switch (a3) {
    case 0x17a3:
        if (world_41C)
            world_41C->InitSounds_108(0);
        break;
    case 0x17a2:
        if (world_41C)
            world_41C->InitSounds_108(1);
        break;
    }
    return HandleUserMessage_11C(a3, a4) != 0;
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

MATCH_FUNC(0x4208B0)
bool RGE_Base_Game::OnCommand_4208B0(int a, int b, int c, int d)
{
    (void)a; (void)b;
    return HandleCommand_120(c, d) != 0;
}

MATCH_FUNC(0x4208D0)
bool RGE_Base_Game::OnMciNotify_4208D0(int a, int b, int c, int d)
{
    (void)a; (void)b; (void)c; (void)d;
    return Vat_124();
}

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
MATCH_FUNC(0x4208F0)
int RGE_Base_Game::OnPaint_4208F0(int a1, int a2, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    (void)a2; (void)a3; (void)a4;
    unsigned long t = timeGetTime();
    if (gameMode_1D8 == 1)
    {
        ValidateRect(hwnd_28, 0);
        return appActive_30 != 0;
    }
    int ok = M_41F470();
    Add_41C800(5, timeGetTime() - t);
    if (!ok)
        return 0;
    int st = gameMode_1D8;
    if ((st == 4 || st == 6 || st == 7)
        && (this->drawSystem_68)->draw_type_3c != 1
        && this->customMouse_74 != 0
        && *(int*)((char*)this + 0x1f0) != 0)
    {
        long hr = ((TDDSurf4208F0*)(this->drawSystem_68)->primary_1c)->GetBltStatus(1);
        unsigned long deadline = timeGetTime() + 100;
        while (hr == (long)0x8876021c)
        {
            hr = ((TDDSurf4208F0*)(this->drawSystem_68)->primary_1c)->GetBltStatus(1);
            if (timeGetTime() > deadline)
            {
                *(int*)((char*)this + 0x1f0) = 0;
                break;
            }
        }
    }
    t = timeGetTime();
    void* obj = g_game_6645c4->soundSystem_80;
    if (obj)
    {
        ((T4208F0Upd*)obj)->M_5204C0();
        ((T4208F0Upd*)obj)->Set_520500();
    }
    Add_41C800(10, timeGetTime() - t);
    unsigned long t3 = timeGetTime();
    if (*(int*)((char*)this + 0x1ec))
    {
        if (this->redrawPending_420 == 0 && this->customMouse_74 != 0)
            (((T4208F0Ptr *)this->mousePtr_1E8))->Erase_48B300();
        *(int*)((char*)this + 0x1ec) = 0;
    }
    unsigned long d = timeGetTime() - t3;
    unsigned long t2 = timeGetTime();
    TSink4208F0* res = (TSink4208F0*)g_panel_system_66ea48.GetCurrentPanel_49F620();
    if (res)
    {
        if (this->redrawPending_420)
            res->Vt_08(2);
        res->Vt_15();
    }
    else
        M_41F540();
    if (g_fps_tick_6645D0)
    {
        g_fps_tick_6645D0 = 0;
        st = gameMode_1D8;
        if ((st == 4 || st == 5) && this->field_914)
            slot_082();
    }
    Add_41C800(2, timeGetTime() - t2);
    t = timeGetTime();
    if (this->customMouse_74 && this->field_1f8 == 0)
    {
        (((T4208F0Ptr *)this->mousePtr_1E8))->Draw_48B000(1);
        *(int*)((char*)this + 0x1ec) = 1;
    }
    unsigned long e = timeGetTime() - t;   // a temp, not one expression: keeps d in ebx
    Add_41C800(8, e + d);
    t = timeGetTime();
    this->drawSystem_68->Present_45EF10(0);
    ValidateRect(hwnd_28, 0);
    this->redrawPending_420 = 0;
    Add_41C800(3, timeGetTime() - t);
    (this->frameCount_530)++;
    unsigned long now = timeGetTime();
    if (now - g_fps_time_6645CC >= 1000)
    {
        slot_080();
        g_fps_time_6645CC = now;
        g_fps_tick_6645D0 = 1;
    }
    if (g_6645AC)
    {
        if (this->mousePtr_1E8)
        {
            (((T4208F0Ptr *)this->mousePtr_1E8))->Reattach_48A670(this->drawArea_6C);
            if (this->field_1f4)
            {
                if (this->customMouse_74 && this->field_1f8 == 0)
                {
                    (((T4208F0Ptr *)this->mousePtr_1E8))->Enable_48B4F0();
                    (((T4208F0Ptr *)this->mousePtr_1E8))->Draw_48B000(1);
                }
                else
                {
                    SetCursor(((void*)this->field_1fc));
                    SetClassLongA(hwnd_28, -12, this->field_1fc);
                }
            }
            InvalidateRect((void*)a1, 0, 0);
        }
        g_6645AC = 0;
    }
    return 1;
#else
    (void)a1; (void)a2; (void)a3; (void)a4;
    return 0;
#endif
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

MATCH_FUNC(0x420BE0)
int RGE_Base_Game::OnActivateApp_420BE0(int a1, int a2, int a3, int a4)
{
    (void)a1; (void)a2; (void)a4;
    if (a3)
        appActive_30 = 1;
    else
        appActive_30 = 0;
    if (appActive_30 != 0)
    {
        int cur = this->gameMode_1D8;
        if ((cur == 4 || cur == 6 || cur == 7)
            && this->pausedByFocus_B38 == 1)
        {
            this->pausedByFocus_B38 = 0;
            Hook_41F730(0, 0);
        }
        if (g_panel_system_66ea48.GetCurrentPanel_49F620() != 0)
        {
            ((T49F620Result*)g_panel_system_66ea48.GetCurrentPanel_49F620())->Vt_EC();
        }
        slot_074();
        return 1;
    }
    else
    {
        int cur = this->gameMode_1D8;
        if (cur == 4 || cur == 6 || cur == 7)
        {
            if (Get9A9_4217B0() == 1 && g_664544 == 0)
            {
                int r = Hook_41F660(1);
                if (r == 0)
                {
                    this->pausedByFocus_B38 = 1;
                    Hook_41F730(1, r);
                }
            }
        }
        slot_075();
        return 1;
    }
}

MATCH_FUNC(0x420CD0)
bool RGE_Base_Game::OnInitMenu_420CD0(int a, int b, int c, int d)
{
    (void)a; (void)b; (void)c; (void)d;
    return Vat_130();
}

MATCH_FUNC(0x420CF0)
bool RGE_Base_Game::OnExitMenuLoop_420CF0(int a, int b, int c, int d)
{
    (void)a; (void)b; (void)c; (void)d;
    return Vat_134();
}

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
// 0x420D10 (slot +0x0FC) — the display-object update path: when arg3 is one it
// returns immediately; otherwise it forwards the four arguments to the +0x68
// device object, copies that object's +0x2C/+0x30 pair into config +0x8E4/+0x8E8,
// and when the 0x49F620 global object exists, passes the pair to its +0x50
// virtual slot. The +0x138 base slot is then dispatched and the call returns 1.
MATCH_FUNC(0x420D10)
int RGE_Base_Game::OnSize_420D10(int a1, int a2, int a3, int a4)
{
    if (a3 == 1)
        return 1;
    S45EDE0* dev = ((S45EDE0 *)this->drawSystem_68);
    if (dev != 0)
    {
        dev->Resize_45EDE0(a1, a2, a3, a4);
        dev = ((S45EDE0 *)this->drawSystem_68);
        if (dev != 0)
        {
            int a = dev->width_2c;
            if (a != 0)
            {
                this->progInfo_24->width_8e4 = a;
                this->progInfo_24->height_8e8 =
                    (((S45EDE0 *)this->drawSystem_68))->height_30;
            }
        }
        if (g_panel_system_66ea48.GetCurrentPanel_49F620() != 0)
        {
            T49F620Result* res =
                (T49F620Result*)g_panel_system_66ea48.GetCurrentPanel_49F620();
            ProgInfo* cfg = this->progInfo_24;
            res->Vt_14(cfg->width_8e4, cfg->height_8e8);
        }
    }
#ifdef MATCHED_NATIVE
    // The +0x138 base slot is beyond the native vtable replica's populated
    // slots (it still holds raw guest words); the bring-up path does not need
    // that dispatch, so only the VC6 body emits it for the byte match.
#else
    slot_078();
#endif
    return 1;
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
#ifndef MATCHED_NATIVE
// 0x420DB0 — activation change (a1 old, a3 new): tell the +0x68 device
// (0x45EE50); on a real change either re-dispatch through slot +0x104 (device
// flags +0x3C/+0x3D set, or no device) or, outside game mode 1, reload the
// device palette +0xB8 (0x45F6F0(0, 0x100, ...)).
MATCH_FUNC(0x420DB0)
int RGE_Base_Game::OnPaletteChanged_420DB0(int a1, int a2, int a3, int a4)
{
    if (drawSystem_68)
        drawSystem_68->PaletteChanged_45EE50((void*)a1, a2, a3, a4);
    if (a3 != a1)
    {
        TDrawSystem* d = drawSystem_68;
        if (d->draw_type_3c != 1 && d->screen_mode_3d != 1 && d)
        {
            if (gameMode_1D8 != 1)
                d->Hook_45F6F0(0, 0x100, d->pal_entries_b8);
        }
        else
            OnQueryNewPalette_104(a1, a2, a3, a4);
    }
    return 1;
}
#endif
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x420E40)
int RGE_Base_Game::OnQueryNewPalette_420E40(int hwnd, int a2, int a3, int a4)
{
    TDrawSystem* d = drawSystem_68;
    if (d && d->draw_type_3c != 1 && d->screen_mode_3d != 1) {
        InvalidateRect((void*)hwnd, 0, 0);
        return drawSystem_68->Realize_45EE80((void*)hwnd, a2, a3, a4);
    }
    void* dc = GetDC((void*)hwnd);
    T420E40Panel* p = (T420E40Panel*)g_panel_system_66ea48.GetCurrentPanel_49F620();
    if (p) {
        if (p->Pal_4A3CE0())
            SelectPalette(dc, p->Pal_4A3CE0(), 0);
    } else if (palette_34)
        SelectPalette(dc, (void*)palette_34, 0);
    unsigned n = RealizePalette(dc);
    ReleaseDC((void*)hwnd, dc);
    if (n)
        InvalidateRect((void*)hwnd, 0, 0);
    if (drawSystem_68)
        return drawSystem_68->Realize_45EE80((void*)hwnd, a2, a3, a4);
    return 1;
}
#endif
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x420F20)
int RGE_Base_Game::OnClose_420F20(int a1, int a2, int a3, int a4)
{
    if (!slot_079())
        return 0;
    if (drawArea_6C && drawSystem_68)
    {
        ((T420F20Area*)drawArea_6C)->Fill_460180(0, 0);
        drawSystem_68->Present_45EF10(0);
    }
    return 1;
}
#endif
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
#ifndef MATCHED_NATIVE
// 0x420F60 — WM_DESTROY: inactive, kill timer 1 when +0x64 is set, drop the
// window handle and post the quit message.
MATCH_FUNC(0x420F60)
int RGE_Base_Game::OnDestroy_420F60(int a1, int a2, int a3, int a4)
{
    field_2C = 0;
    if (*(int*)((char*)this + 0x64))
        KillTimer(hwnd_28, 1);
    hwnd_28 = 0;
    PostQuitMessage(0);
    return 1;
}
#endif
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
MATCH_FUNC(0x420FA0)
void RGE_Base_Game::M_420FA0()
{
#ifndef MATCHED_NATIVE
    TApp420FA0* app = (TApp420FA0*)this;
    unsigned long total = 0;
    int i;
    for (i = 0; i < 30; i++)
    {
        if (app->st[i].frozen == 0)
        {
            app->st[i].last = app->st[i].cur;
            app->st[i].last2 = app->st[i].cur2;
            app->st[i].cur = 0;
            app->st[i].cur2 = 0;
            app->st[i].stamp = timeGetTime();
            if (app->st[i].sum)
                total += app->st[i].last;
        }
    }
    if (app->st[0].stamp > 0)
        app->st[0].last = timeGetTime() - app->st[0].stamp;
    else
        app->st[0].last = total;
    app->st[0].stamp = timeGetTime();
    unsigned long frame = app->st[0].last;
    if (frame > total)
        app->st[4].last = frame - total;
    else
        app->st[4].last = 0;
    if (app->st[2].last > app->st[6].last + app->st[7].last)
        app->st[9].last = app->st[2].last - app->st[6].last - app->st[7].last;
    else
        app->st[9].last = 0;
    unsigned long q;
    unsigned long n;
    if (frame != 0 && (n = app->n530) != 0 && (q = frame / n) != 0)
        app->rate548 = 1000 / q;
    else
        app->rate548 = 1000;
    if (frame != 0 && (n = app->n538) != 0 && (q = frame / n) != 0)
        app->rate550 = 1000 / q;
    else
        app->rate550 = 0;
    if (frame != 0 && (n = app->n534) != 0 && (q = frame / n) != 0)
        app->rate54c = 1000 / q;
    else
        app->rate54c = 0;
    FormatTimingStats_144();
    if (g_log_fps_66457C && gameMode_1D8 == 4)
    {
        TWorld420FA0* w = app->world;
        int sumA = 0;
        int sumB = 0;
        for (i = 1; i < w->count; i++)
        {
            sumA += w->list[i]->a->v;
            sumB += w->list[i]->b->v;
        }
        // The averages divide by the re-read +0x534 field: a cached local
        // lets VC6 merge the seven zero tests into one.
        unsigned long a, b, cc, dd, ee, ff, gg;
        if (app->n534 == 0) a = 0; else a = app->st[4].last / app->n534;
        if (app->n534 == 0) b = 0; else b = app->st[13].last / app->n534;
        if (app->n534 == 0) cc = 0; else cc = (app->st[12].last + app->st[10].last) / app->n534;
        if (app->n534 == 0) dd = 0; else dd = app->st[1].last / app->n534;
        if (app->n534 == 0) ee = 0; else ee = app->st[3].last / app->n534;
        if (app->n534 == 0) ff = 0; else ff = app->st[7].last / app->n534;
        if (app->n534 == 0) gg = 0; else gg = app->st[6].last / app->n534;
        sub_5FD58E_fprintf(g_fps_log_664580, g_str_u_d_d_d_d_d_d_d_d_u_u_u_u_u_64D91C,
            app->world->f10,
            g_664588, g_66458C, g_664590, g_664594,
            app->world->list[0]->a->v, app->world->list[0]->b->v,
            sumA, sumB, app->n534, app->n538, app->rate54c, app->rate550,
            gg, app->st[6].last2, ff, app->st[7].last2, ee, app->st[3].last2,
            dd, app->st[1].last2, cc, app->st[12].last2 + app->st[10].last2,
            b, app->st[13].last2, a, app->st[4].last2,
            0, -1, -1);
        sub_5FD481_fflush(g_fps_log_664580);
    }
    app->prev53c = app->n530;
    app->prev540 = app->n534;
    app->prev544 = app->n538;
    app->n530 = 0;
    app->n534 = 0;
    app->n538 = 0;
#else
#endif
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

#ifndef MATCHED_NATIVE
#define U421320(o) (*(unsigned*)((char*)this + (o)))
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x421320)
void RGE_Base_Game::FormatTimingStats_421320()
{
    unsigned n = frameCount_530;
    if (!n)
        n = 1;
    ((Sprintf421320)sub_5FCE14_sprintf)(text_430, g_str_fps_u_rend_u_view_u_map_u_sc_64D9AC,
        U421320(0x548), U421320(0x598) / n, U421320(0x618) / n,
        U421320(0x638) / n, U421320(0x5b8) / n, U421320(0x578) / n,
        U421320(0x698) / n, U421320(0x6f8) / n, U421320(0x5d8) / n,
        U421320(0x558) / n);
}
#endif
#undef U421320

MATCH_FUNC(0x4213B0)
void RGE_Base_Game::SetText_4213B0()
{
    SetWindowTextA(hwnd_28, text_430);
}

MATCH_FUNC(0x4213D0)
void RGE_Base_Game::Wrap_4213D0()
{
    if (comm_1B0)
        ((T42FAE0*)comm_1B0)->SetHostOptions_42FAE0((char*)&field_924, 0xb0);
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4213F0)
void RGE_Base_Game::LoadOptions_4213F0()
{
    if (comm_1B0)
    {
        int size = 0;
        int r = ((TCommunications_Handler*)comm_1B0)->GetHostOptions_42FB70(&size);
        if (r && size == 0xb0)
            ApplyOptions_421430(r);
    }
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x421430)
void RGE_Base_Game::ApplyOptions_421430(int a1)
{
    T4215B0Opts* s = (T4215B0Opts*)a1;
    Set924Raw_421A70(*(int*)&s->f00);
    Set928_421A60(s->b04);
    M_421A80(s->name_05);
    M_421AD0(s->b85);
    M_421AF0(s->b86);
    ((T421430Args*)this)->M_421B10(s->b87, s->b88, s->b89);
    Set9AE_421B40(s->b8a);
    ((T421430Args*)this)->Set9B0_421B50(s->b8c);
    Set9D0_421B60(s->bac);
    ((T421430Args*)this)->Set9B1_421B70(s->b8d);
    ((T421430Args*)this)->Set9B2_421B80(s->b8e);
    Set9B3_421B90(s->b8f);
    ((T421430Args*)this)->Clear9B4_421BA0(s->b90);
    Set9BE_421C20(s->b9a);
    Set_421C60(s->b8b);
    Set9BF_421710(s->b9b);
    Set9CC_421CD0(s->fa8);
    if (s->ba5) SetC9_421CF0(); else ClearC9_421D30();
    if (s->ba6) SetCA_421D00(); else ClearCA_421D40();
    for (int i = 0; i < 9; i++) {
        Set_421C00(i, s->b91[i]);
        Set_421C30(i, s->b9c[i]);
    }
}
#endif

MATCH_FUNC(0x4215B0)
void RGE_Base_Game::GetOptions_4215B0(int a1)
{
    T4215B0Opts* s = (T4215B0Opts*)a1;
    s->f00 = Get924_421750();
    s->b04 = Get928_421760();
    strcpy(s->name_05, Ptr9A9_4217A0());
    s->b85 = Get9A9_4217B0();
    s->b86 = Get9AA_4217C0();
    s->b87 = Get9AB_4217D0();
    s->b88 = Get9AC_4217E0();
    s->b89 = Get9AD_4217F0();
    s->b8a = Get9AE_421800();
    s->b8c = Get9B0_421810();
    s->bac = Get9D0_421820();
    s->b8d = Get9B1_421830();
    s->b8e = Get9B2_421840();
    s->b8f = Get9B3_4219F0();
    s->b90 = Get9B4_421850();
    s->b9a = Get9BE_4219E0();
    s->b8b = Get9AF_421A30();
    s->b9b = Get9BF_421740();
    s->fa8 = Get9CC_421D20();
    s->ba5 = GetC9_421D50();
    s->ba6 = GetCA_421D60();
    for (int i = 0; i < 9; i++) {
        s->b91[i] = GetIndexed9B5_4219D0(i);
        s->b9c[i] = GetIndexed9C0_421A00(i);
    }
}

// ---- 0x421710-0x422440: option/state accessors (formerly game/free_game.cpp)
MATCH_FUNC(0x421710)
void RGE_Base_Game::Set9BF_421710(int v) { field_9BF = v; }

MATCH_FUNC(0x421720)
void RGE_Base_Game::SetB44_421720(int v) { field_B44 = v; }

MATCH_FUNC(0x421730)
int RGE_Base_Game::GetB44_421730() { return this->field_B44; }  // guest offset: reached natively through ADDR

MATCH_FUNC(0x421740)
unsigned char RGE_Base_Game::Get9BF_421740() { return field_9BF; }

MATCH_FUNC(0x421750)
float RGE_Base_Game::Get924_421750() { return field_924; }

MATCH_FUNC(0x421760)
int RGE_Base_Game::Get928_421760() { return field_928; }

MATCH_FUNC(0x421770)
int RGE_Base_Game::IsZero928_421770() { return field_928 == 0; }

MATCH_FUNC(0x421780)
int RGE_Base_Game::Get9D4_421780() { return field_9D4; }

MATCH_FUNC(0x421790)
int RGE_Base_Game::Get9D8_421790() { return field_9D8; }

MATCH_FUNC(0x4217A0)
char* RGE_Base_Game::Ptr9A9_4217A0() { return this->text_929; }

MATCH_FUNC(0x4217B0)
int RGE_Base_Game::Get9A9_4217B0() { return field_9A9; }

MATCH_FUNC(0x4217C0)
int RGE_Base_Game::Get9AA_4217C0() { return field_9AA; }

MATCH_FUNC(0x4217D0)
int RGE_Base_Game::Get9AB_4217D0() { return field_9AB; }

MATCH_FUNC(0x4217E0)
int RGE_Base_Game::Get9AC_4217E0() { return field_9AC; }

MATCH_FUNC(0x4217F0)
int RGE_Base_Game::Get9AD_4217F0() { return field_9AD; }

MATCH_FUNC(0x421800)
int RGE_Base_Game::Get9AE_421800() { return field_9AE; }

MATCH_FUNC(0x421810)
int RGE_Base_Game::Get9B0_421810() { return field_9B0; }

MATCH_FUNC(0x421820)
int RGE_Base_Game::Get9D0_421820()
{
    return field_9D0;
}

MATCH_FUNC(0x421830)
int RGE_Base_Game::Get9B1_421830() { return field_9B1; }

MATCH_FUNC(0x421840)
int RGE_Base_Game::Get9B2_421840() { return field_9B2; }

MATCH_FUNC(0x421850)
int RGE_Base_Game::Get9B4_421850() { return field_9B4; }

MATCH_FUNC(0x421860)
int RGE_Base_Game::M_421860(int index)
{
    return ((unsigned char*)this)[0x9b5 + index] & 1;
}

MATCH_FUNC(0x421880)
int RGE_Base_Game::Get_421880(int index)
{
    return array_9B5[index] >> 1;
}

// 0x4218A0 — map a 0x421880 packed-byte index (0..0x15) to one of the fixed
// guest addresses; values above 0x15 fall through to 0x64DA08.
MATCH_FUNC(0x4218A0)
int RGE_Base_Game::M_4218A0(int a1)
{
    switch ((unsigned char)Get_421880(a1))
    {
    case 0: return (int)0x662BE0;
    case 1: return (int)0x64DA9C;
    case 2: return (int)0x64DA94;
    case 3: return (int)0x64DA8C;
    case 4: return (int)0x64DA84;
    case 5: return (int)0x64DA7C;
    case 6: return (int)0x64DA78;
    case 7: return (int)0x64DA70;
    case 8: return (int)0x64DA68;
    case 9: return (int)0x64DA60;
    case 10: return (int)0x64DA5C;
    case 11: return (int)0x64DA54;
    case 12: return (int)0x64DA4C;
    case 13: return (int)0x64DA44;
    case 14: return (int)0x64DA40;
    case 15: return (int)0x64DA38;
    case 16: return (int)0x64DA30;
    case 17: return (int)0x64DA28;
    case 18: return (int)0x64DA24;
    case 19: return (int)0x64DA1C;
    case 20: return (int)0x64DA14;
    case 21: return (int)0x64DA0C;
    default: return (int)0x64DA08;
    }
}

MATCH_FUNC(0x4219D0)
unsigned char RGE_Base_Game::GetIndexed9B5_4219D0(int index) { return array_9B5[index]; }

MATCH_FUNC(0x4219E0)
int RGE_Base_Game::Get9BE_4219E0() { return field_9BE; }

MATCH_FUNC(0x4219F0)
int RGE_Base_Game::Get9B3_4219F0() { return field_9B3; }

MATCH_FUNC(0x421A00)
int RGE_Base_Game::GetIndexed9C0_421A00(int index)
{
    if (index >= 9)
        return 1;
    return array_9C0[index];
}

MATCH_FUNC(0x421A20)
unsigned char RGE_Base_Game::Get1094_421A20() { return field_1094; }

MATCH_FUNC(0x421A30)
unsigned char RGE_Base_Game::Get9AF_421A30() { return field_9AF; }

MATCH_FUNC(0x421A40)
char* RGE_Base_Game::ClearGlobal_421A40()
{
    g_6642f0 = 0;
    return (char*)&g_6642f0;
}

MATCH_FUNC(0x421A50)
int RGE_Base_Game::M_421A50()
{
    return ((T464AF0*)playerProfile_1C)->Scan_464AF0();
}

MATCH_FUNC(0x421A60)
void RGE_Base_Game::Set928_421A60(int v) { field_928 = v; }

MATCH_FUNC(0x421A70)
void RGE_Base_Game::Set924Raw_421A70(int v)
{
    *(int*)&this->field_924 = v;
}

MATCH_FUNC(0x421A80)
void RGE_Base_Game::M_421A80(char* src)
{
    strncpy_5FCB40(this->text_929, src, 0x80);
    ((unsigned char*)this)[0x9a8] = 0;
}

MATCH_FUNC(0x421AB0)
void RGE_Base_Game::Set9D4_421AB0(int v) { field_9D4 = v; }

MATCH_FUNC(0x421AC0)
void RGE_Base_Game::Set9D8_421AC0(int v) { field_9D8 = v; }

MATCH_FUNC(0x421AD0)
void RGE_Base_Game::M_421AD0(int v)
{
    field_9A9 = (unsigned char)v;
    field_9AA = (v == 0);
}

MATCH_FUNC(0x421AF0)
void RGE_Base_Game::M_421AF0(int v)
{
    field_9AA = (unsigned char)v;
    field_9A9 = (v == 0);
}

MATCH_FUNC(0x421B10)
void RGE_Base_Game::M_421B10(unsigned char a, unsigned char b, unsigned char c)
{
    field_9AB = a;
    field_9AC = b;
    field_9AD = c;
}

MATCH_FUNC(0x421B40)
void RGE_Base_Game::Set9AE_421B40(int v) { field_9AE = v; }

MATCH_FUNC(0x421B50)
void RGE_Base_Game::Set9B0_421B50(unsigned char v) { field_9B0 = v; }

MATCH_FUNC(0x421B60)
void RGE_Base_Game::Set9D0_421B60(int v) { field_9D0 = v; }

MATCH_FUNC(0x421B70)
void RGE_Base_Game::Set9B1_421B70(unsigned char v) { field_9B1 = v; }

MATCH_FUNC(0x421B80)
void RGE_Base_Game::Set9B2_421B80(unsigned char v) { field_9B2 = v; }

MATCH_FUNC(0x421B90)
void RGE_Base_Game::Set9B3_421B90(int v) { field_9B3 = (unsigned char)v; }

MATCH_FUNC(0x421BA0)
void RGE_Base_Game::Clear9B4_421BA0(unsigned char unused) { (void)unused; field_9B4 = 0; }

MATCH_FUNC(0x421BB0)
void RGE_Base_Game::SetBit_421BB0(int index, unsigned char v)
{
    array_9B5[index] = (array_9B5[index] & 0xfe) | v;
}

MATCH_FUNC(0x421BD0)
void RGE_Base_Game::M_421BD0(int index, unsigned char v)
{
    unsigned char* p = (unsigned char*)this + 0x9b5 + index;
    *p = (*p & 1) | (v << 1);
}

MATCH_FUNC(0x421C00)
void RGE_Base_Game::Set_421C00(int index, unsigned char v)
{
    array_9B5[index] = v;
}

MATCH_FUNC(0x421C20)
void RGE_Base_Game::Set9BE_421C20(int v) { field_9BE = (unsigned char)v; }

MATCH_FUNC(0x421C30)
void RGE_Base_Game::Set_421C30(int index, int v)
{
    array_9C0[index] = (unsigned char)v;
}

MATCH_FUNC(0x421C50)
void RGE_Base_Game::Set1094_421C50(unsigned char v) { field_1094 = v; }

MATCH_FUNC(0x421C60)
void RGE_Base_Game::Set_421C60(unsigned char v)
{
    field_9AF = v;
}

MATCH_FUNC(0x421C70)
void RGE_Base_Game::M_421C70(int a1)
{
    if (this->world_41C)
        ((Tc5E3100*)this->world_41C)->Other_5E3100(a1);
}

// 0x421C90 — conditional one-argument thiscall on the field at +0x41c.
// Tc5E3120: see engine-late/Tc5E3100.hpp
MATCH_FUNC(0x421C90)
void RGE_Base_Game::M_421C90(int a1)
{
    if (this->world_41C)
        ((Tc5E3120*)this->world_41C)->Other_5E3120(a1);
}

MATCH_FUNC(0x421CB0)
void RGE_Base_Game::M_421CB0()
{
    world_41C->SoundsInit_0c8();
}

MATCH_FUNC(0x421CC0)
void RGE_Base_Game::M_421CC0()
{
    ((T465070*)((char *)this->playerProfile_1C))->OpenScenario_465070();
}

MATCH_FUNC(0x421CD0)
void RGE_Base_Game::Set9CC_421CD0(float v) { field_9CC = v; }

MATCH_FUNC(0x421CE0)
void RGE_Base_Game::Set108C_421CE0(float v) { field_108C = v; }

MATCH_FUNC(0x421CF0)
void RGE_Base_Game::SetC9_421CF0() { field_9C9 = 1; }

MATCH_FUNC(0x421D00)
void RGE_Base_Game::SetCA_421D00() { field_9CA = 1; }

MATCH_FUNC(0x421D10)
float RGE_Base_Game::Get108C_421D10() { return field_108C; }

MATCH_FUNC(0x421D20)
float RGE_Base_Game::Get9CC_421D20() { return field_9CC; }

MATCH_FUNC(0x421D30)
void RGE_Base_Game::ClearC9_421D30() { field_9C9 = 0; }

MATCH_FUNC(0x421D40)
void RGE_Base_Game::ClearCA_421D40() { field_9CA = 0; }

MATCH_FUNC(0x421D50)
unsigned char RGE_Base_Game::GetC9_421D50() { return field_9C9; }

MATCH_FUNC(0x421D60)
unsigned char RGE_Base_Game::GetCA_421D60() { return field_9CA; }

MATCH_FUNC(0x421D70)
void RGE_Base_Game::ConditionC9_421D70(unsigned char v)
{
    if (v != 0)
        SetC9_421CF0();
    else
        ClearC9_421D30();
}

MATCH_FUNC(0x421D90)
void RGE_Base_Game::ConditionCA_421D90(unsigned char v)
{
    if (v != 0)
        SetCA_421D00();
    else
        ClearCA_421D40();
}

MATCH_FUNC(0x421DB0)
unsigned char RGE_Base_Game::SumPlayers_421DB0(int* a1, int* a2, int* a3)
{
    int x = 0;
    int y = 0;
    int z = 0;
    *a1 = 0;
    *a2 = 0;
    *a3 = 0;
    if (world_41C) {
        for (int i = 0; i < world_41C->player_count_48; i++) {
            world_41C->players_4c[i]->Totals_4AC180(&x, &y, &z);
            *a1 += x;
            *a2 += y;
            *a3 += z;
        }
        return 1;
    }
    return 0;
}

// 0x421E60 — restore the +0x1F4 cursor through 0x41FA40 with the 0x7F02
// cursor id, clear the +0x200 active flag and the 0x66EA48 manager through
// 0x49FFC0, then run the 0x61C3xx callbacks and 0x61C31C when +0x204 is set.
MATCH_FUNC(0x421E60)
void RGE_Base_Game::Hook_421E60()
{
    if (field_1f4)
        SetCursor_41FA40(g_61C308(0, 0x7f02));
    g_panel_system_66ea48.Clear_49FFC0();
    int v = field_204;
    field_200 = 0;
    if (v != 0)
    {
        if (g_61C324())
            g_61C320();
        g_61C31C(field_204);
    }
}

MATCH_FUNC(0x421EC0)
void RGE_Base_Game::Hook_421EC0()
{
    if (field_204)
    {
        if (g_61C324())
            g_61C320();
    }
    g_panel_system_66ea48.Set_49FFB0();
    field_200 = 1;
    if (field_1f4)
        SetCursor_41FA40(g_61C308(0, 0x7f00));
}

MATCH_FUNC(0x421F20)
void RGE_Base_Game::M_421F20()
{
    ProgInfo* s = (ProgInfo*)progInfo_24;
    fullScreen_5C = 1;
    Resize_421FC0(s->width_8f4, s->height_8fc);
}

MATCH_FUNC(0x421F40)
void RGE_Base_Game::M_421F40()
{
    ProgInfo* s = (ProgInfo*)progInfo_24;
    fullScreen_5C = 0;
    Resize_421FC0(s->field_8ec, s->field_8f0);
}

MATCH_FUNC(0x421F60)
void RGE_Base_Game::M_421F60(int a, int b)
{
    progInfo_24->width_8f4 = a;
    progInfo_24->height_8fc = b;
    if (fullScreen_5C != 0)
        Resize_421FC0(a, b);
}

MATCH_FUNC(0x421F90)
void RGE_Base_Game::M_421F90(int v)
{
    g_65E3C0 = v;
    progInfo_24->field_8f8 = v;
}

MATCH_FUNC(0x421FB0)
int RGE_Base_Game::Get_421FB0()
{
    return progInfo_24->field_8f8;
}

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
MATCH_FUNC(0x421FC0)
void RGE_Base_Game::Resize_421FC0(int w, int h)
{
#ifndef MATCHED_NATIVE
    AppFC0* app = (AppFC0*)this;
    if (app->dim_6c->w == w && app->dim_6c->h == h)
        return;
    if (app->draw_68->draw_type_3c == 2 && app->draw_68->screen_mode_3d == 2)
    {
        SetCursor(0);
        SetClassLongA(app->hwnd_28, -12, 0);
        app->f1e8->Detach_48A610();
        app->draw_68->SetMode_45E7E0(w, h, 8);
        app->draw_68->Restore_45E930();
        app->draw_68->Clear_45EA60();
        Mark_422420();
        g_6645AC = 1;
    }
    else
    {
        RectFC0 wr;
        RectFC0 cr;
        int sw = 0;
        int sh = 0;
        void* dc = CreateICA(g_str_display_64DAA0, 0, 0, 0);
        if (dc)
        {
            sw = GetDeviceCaps(dc, 8);
            sh = GetDeviceCaps(dc, 10);
            DeleteDC(dc);
        }
        if (w > sw || h > sh)
            return;
        if (sw == w && sh == h)
        {
            app->style_3c = 0x92080000;
            SetWindowLongA(app->hwnd_28, -16, app->style_3c);
            SetWindowLongA(app->hwnd_28, -20, app->style_3c);
        }
        else
        {
            app->style_3c = 0x12ca0000;
            SetWindowLongA(app->hwnd_28, -20, app->style_3c);
            SetWindowLongA(app->hwnd_28, -16, app->style_3c);
        }
        SetWindowPos(app->hwnd_28, 0, 0, 0, w, h, 0);
        GetWindowRect(app->hwnd_28, &wr);
        GetClientRect(app->hwnd_28, &cr);
        if (cr.right != w || cr.bottom != h)
            SetWindowPos(app->hwnd_28, 0, wr.left, wr.top, wr.right - wr.left - cr.right + w,
                         wr.bottom - wr.top - cr.bottom + h, 0);
    }
    g_panel_system_66ea48.DestroyPanel_49F960(g_str_status_screen_64D90C);
#else
    (void)w; (void)h;
#endif
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

// 0x422180 — compare a trimmed +0x518 string of the basegame object with a1.
MATCH_FUNC(0x422180)
bool RGE_Base_Game::M_422180(const char* a1)
{
    char buf[0x100];
    strncpy_5FCB40(buf, progInfo_24->str_518, 0xff);
    buf[0xff] = 0;
    g_61C2D8(buf);
    if (strstr_5FCC80(buf, a1))
        return 1;
    return 0;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4221E0)
int RGE_Base_Game::M_4221E0(char* name)
{
    T4221E0Obj* o = (T4221E0Obj*)M_41CC10(name, 0);
    if (!o)
        return 0;
    int v = o->field_0c;
    o->Delete(1);
    return v;
}
#endif

MATCH_FUNC(0x422210)
int RGE_Base_Game::Get_422210(int index)
{
    return array_9E4[index];
}

MATCH_FUNC(0x422220)
void RGE_Base_Game::Set_422220(int index, int v)
{
    array_9E4[index] = v;
}

MATCH_FUNC(0x422240)
void RGE_Base_Game::Clear_422240(int index)
{
    array_A10[index] = -1;
}

// 0x422260 — raise/seed the bound: store v when the slot exceeds it or is
// unset (<0). The range check is the original's always-true `>= 0 || < 9`.
MATCH_FUNC(0x422260)
void RGE_Base_Game::SetBound_422260(int index, int v)
{
    if (array_A10[index] > v || array_A10[index] < 0) {
        if (index >= 0 || index < 9)
            array_A10[index] = v;
    }
}

MATCH_FUNC(0x422290)
void RGE_Base_Game::GetBounds_422290(int index, int* out)
{
    if (index < 0 || index >= 9)
        *out = 0;
    else
        *out = array_A10[index];
}

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
MATCH_FUNC(0x4222C0)
int RGE_Base_Game::PlaySound_4222C0(int id, int a2, int a3)
{
#ifndef MATCHED_NATIVE
    TSound4222C0** tab = ((TSound4222C0**)this->sounds_8C);
    if (!tab)
        return 0;
    if (!tab[id])
        return 0;
    tab[id]->SetPan_520C10(a2);
    (((TSound4222C0**)this->sounds_8C))[id]->SetVolume_520BE0(a3);
    return (((TSound4222C0**)this->sounds_8C))[id]->Play_520A80(1);
#else
    (void)id; (void)a2; (void)a3;
    return 0;
#endif
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

MATCH_FUNC(0x422320)
int RGE_Base_Game::Get_422320() { return field_1090; }

MATCH_FUNC(0x422330)
void RGE_Base_Game::Set_422330(int v) { field_1090 = v; }

#ifndef MATCHED_NATIVE
#define CFG41D6A0 ((char*)progInfo_24)
#endif
#ifndef MATCHED_NATIVE
#define CI41D6A0(o) (*(int*)(CFG41D6A0 + (o)))
#endif
#ifndef MATCHED_NATIVE
#define APPV ((AppView*)this)
#endif
// 0x422340 (slot +0x154) — allocate the 0x208 screen/state object with the
// 0x64DAA8 name, store it at +0x10A0, then run the 0x45FB60 five-argument mode
// call with +0x68; a zero result destroys/frees the object, clears +0x10A0 and
// returns 0, otherwise returns 1.
MATCH_FUNC(0x422340)
int RGE_Base_Game::SetupMapSaveArea_422340()
{
    T422340Screen* p = new T422340Screen(g_str_diamond_map_save_area_64DAA8, 0);
    *(int*)((char*)this + 0x10a0) = (int)(size_t)p;
    if (p == 0)
        return 0;
    if (!p->M_45FB60(((int)this->drawSystem_68), 0x18a, 0xc6, 0, 0))
    {
        T422340Screen* old = (T422340Screen*)(size_t)*(int*)((char*)this + 0x10a0);
        if (old != 0)
        {
            old->M_45FA20();
            free_5F90B0(old);
        }
        *(int*)((char*)this + 0x10a0) = 0;
        return 0;
    }
    return 1;
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

MATCH_FUNC(0x422420)
void RGE_Base_Game::Mark_422420()
{
    redrawPending_420 = 1;
    ((TPanelSystem*)0x66ea48)->Mark_4A00B0();
}

MATCH_FUNC(0x422440)
int RGE_Base_Game::M_422440()
{
    char* p = ((char *)this->comm_1B0);
    if (p == 0)
        return -1;
    return *(int*)(p + 0x10e0);
}
