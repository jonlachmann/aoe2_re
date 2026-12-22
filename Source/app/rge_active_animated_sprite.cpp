// rge_active_animated_sprite.cpp: TU039 of the original link order (0x41B020-0x41B760), medium confidence; name: inferred: core vt:0x61DEB8 RGE_Active_Animated_Sprite.
// Classes: vt:0x61DEB8
// Assembled by Scripts/tu_move.py from Source/app/C_vt61DE70.cpp, Source/app/C_vt61DEB8.cpp, Source/sim/C_vt62C1E0.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/app/C_vt61DEB8.cpp
#include "C_vt61DEB8.hpp"
#include "C_vt61DE70.hpp"

extern int g_74079c;

// 0x41B020 — constructor: base 0x41AC60 without the shadow, then pick the
// frame rate and (for random-start graphics) a random first frame.
extern int __cdecl rand_5FCA45();
#define G41B020 ((C_vt61DEB8_Gfx*)field_04)
#undef G41B020

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

#ifndef MATCHED_NATIVE
// 0x41B190 — load ctor: base sprite 0x41AD20(fd, a2), then the animation state.
extern void __cdecl sub_4BE980(int fd, void* buf, int n);
class B41B190 {
public:
    B41B190(int fd, int a2);      // 0x41AD20
    ~B41B190();                   // 0x41ADA0
    void* vtbl_00;                // +0x00
    int field_04;                 // +0x04
    unsigned char field_08;       // +0x08
    char pad_09[0x18 - 9];
};
class T_41B190 : public B41B190 {
public:
    float rate_18;                // +0x18
    float accum_1c;               // +0x1c
    short field_20;               // +0x20
    unsigned char field_22;       // +0x22
    char field_23;                // +0x23
    unsigned char field_24;       // +0x24
    char pad_25[3];
    float speed_28;               // +0x28
    T_41B190(int fd, int a2);
};
#endif

// 0x41B250 — save: the base sprite (0x41ADD0), then the animation state.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);

#undef G41B020

// ---- from Source/app/C_vt61DE70.cpp
#include "C_vt61DE70.hpp"
#include "C_vt61DEB8.hpp"

// ---- from Source/sim/C_vt62C1E0.cpp
#include "sim/C_vt62C1E0.hpp"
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

#include "ui/S50GetBulk.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "sim/C_cluster_520CE0.hpp"
#include "ui/S4FFDE0.hpp"   // S4FFDE0 / S4FFE00 (screen text forwarders)
#include "game/S42D490.hpp"
#include "game/C_cluster_42A9F0.hpp"
// 0x48F970 (return +0x04) is COMDAT-folded; not a RGE_Action_Object view here.
#include "app/S48F970Get.hpp"

// 0x421DB0 — sum the three per-player totals (player 0x4AC180) over the world.
#include "types/ui/C_cluster_4AC180.h"

// 0x5B2D00 — slot +0x14 override: switch the viewed player. Recount the
// player's type-0x50 units by their +0x1EE id into the seven +0x1C68 counters
// (stamping +0x1C70 with timeGetTime), push the flags to the 0x75FC5C panel
// (0x5A72E0) and tell the game screen the old / new player (0x4DF230).
#ifndef MATCHED_NATIVE
#include "ui/C_vt621200.hpp"   // folded: T5B2D00Master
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
#include "sim/C_vt627094.hpp"   // folded: T5B5D00Obj
#undef V4_5B5D00
#include "game/C_cluster_422A40.hpp"   // folded: T422A80, T422D70, T42A6E0Log, T5B5D00Log, T62AAE0XCfg
#define PL_5B5D00(i) (((T5B5D00Player**)world_41C->players_4c)[i])
#define SCR_5B5D00 ((T5B5D00Scr*)screen_game_149c)
#define COMM_5B5D00 ((T5B5D00Comm*)g_comm_handler_664520)
#define LOG_5B5D00 ((TChatLog*)g_chat_log_664524)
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

#include "ui/C_vt622368.hpp"   // folded: T5B7D90Player, T5BC350Player, T5B9DF0Player

// 0x5BC480 — subclassed video window proc: hide the cursor on mouse move,
// end the video on a click, else chain to the saved +0x1468 WndProc.

// 0x5BC550 — start the video: "Blank Screen", 0x41F920, remember the palette;
// in full-screen mode hide the cursor, save the display size and switch to
// 640x480 / 800x600 (16 bpp, else 8 bpp; "8BITVIDEO" forces 8 bpp), noting
// whether the mode changed (+0x147C) and the double-size flag (+0x1478 /
// +0x1480). Logs the result, state 1, slot +0xB8, +0x1474 = 1.
#ifndef MATCHED_NATIVE
#include "ui/C_mouseptr.hpp"
#include "gfx/C_cluster_45DF20.hpp"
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
#define CV_CFG() ((char*)cv_config_ptr)
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#else
#define CV_CFG() (*(char**)((char*)this + 0x24))
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif

// Callees of 0x41B760/0x5B0EC0/0x5B17D0 that are byte-verified members of
// local classes in other TUs (same class names, so the symbols resolve).
#include "ui/C_cluster_4BDE90.hpp"
#include "game/S4320E0.hpp"
// Unresolved callees (lifted only).
#include "types/ui/C_cluster_4A5CE0.h"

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

extern int __cdecl sub_41B700(char* a1, char* a2, int a3);

// 0x5BB840 — slot +0x104 override: in video mode 1 repaint the MCI window
// (0x476) unless +0x1480 is set and swallow the call; else the base 0x420E40.

#include "sim/C_cluster_520720.hpp"
#include "sim/C_cluster_5207B0.hpp"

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
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_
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

// 0x5B7D90 — load the saved game <name> as a restored multiplayer game: like
// 0x5B84F0 (status text, end a running game, create the world, world +0xE4
// mode 5), then reset the 9 player-slot tables, refill the human/computer
// slot owners from the comm object and give each world player without a slot
// the first free one (named after the player; AI players flagged in +0x1095).
// Starts through 0x5B9430. Failure goes back to the previous screen.
#ifndef MATCHED_NATIVE
#include "types/game/C_cluster_42E2F0.h"   // folded: T5B7D90Comm, T5B88C0Slots
#endif // !MATCHED_NATIVE

// 0x5B81B0 — start the scenario <name> (copied into +0x1254): drop the
// "Scenario Editor Screen", set state 0; in campaign-test mode hand the
// 0x64D4C0 flag over to 0x65D3F8. Try 0x5B8260, then 0x5BA080, then the
// scenario editor menu (0x5B50D0); if all fail, 0x41F5F0.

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
#include "game/C_cluster_423AC0.hpp"
#define SLOTS_5B88C0 ((C_cluster_42E2F0*)CV_PTR(0x1b0))
#define WORLD_5B88C0 ((T5B88C0World*)CV_PTR(0x41c))

#undef SLOTS_5B88C0
#undef WORLD_5B88C0
#endif // !MATCHED_NATIVE

#ifndef MATCHED_NATIVE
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
#ifndef MATCHED_NATIVE
int __cdecl sub_41B700(char* a1, char* a2, int a3);
#endif // !MATCHED_NATIVE

// 0x5B9DF0 — leave a game for the menus: show the blank screen, restore the
// display mode (FORCE800 = 800x600 full screen), repaint, reset the scenario
// sound slot (+0x84 state 1..4 via 0x499020) and switch to the game /
// combat-comparison screen, drop "Multiplayer" and "Status Screen", set
// state 4, mark absent players' AI (vtable +0xD8), reset counters and the
// chat recipients, and re-centre the mouse pointer when the window is shown.
// The catalog splits this body at 0x5B9F0F (size_overrides: 649 bytes).
// The state test is an if/else chain (a switch gives a jump table).
#ifndef MATCHED_NATIVE
#include "game/S422D50.hpp"
#include "ui/C_mouseptr.hpp"
#define CFG_5B9DF0 ((T5B9DF0Cfg*)g_comm_handler_664520)
#define CHAT_5B9DF0 ((S422D50*)g_chat_log_664524)
#undef CFG_5B9DF0
#undef CHAT_5B9DF0

#include "types/ui/C_cluster_498AD0.h"
#endif // !MATCHED_NATIVE

// 0x5BA220 — pack the game options (0x4215B0) and settings (0x5BAC30) into a
// 0x34-byte bitfield record plus the optional name and hand it to the +0x1B0
// slot manager (0x42FAE0). Speed 1.0/2.0/other -> 1/3/2. The two read-back
// blocks sit in one local struct: as separate locals VC6 swaps their frame slots.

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
#define COMM_5BB930 ((T5BB930Comm*)g_comm_handler_664520)
#endif

// 0x5BBD40 — slot +0x11C override: comm/session notification ids. In mode 3
// (lobby) a lost-connection id tears down the wait/status screens and shows a
// message box (0x25C9 / 0x25F6); in game modes 4/5/6 it routes chat, sync and
// player-drop notifications to the +0x149C game screen.
#ifndef MATCHED_NATIVE
#include "types/game/C_global_664524.h"
#include "gfx/C_vt6203EC.hpp"
#define GAME_5BBD40 ((C_global_664524*)screen_game_149c)

#endif // !MATCHED_NATIVE (reopened below)

// ---- 0x5BD400-0x5BD510: trig-table init on the 0x75FF58 object (formerly
// sim/free_sim.cpp); natively built.
#include <math.h>

#ifndef MATCHED_NATIVE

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

#define G41B020 ((C_vt61DEB8_Gfx*)field_04)
MATCH_FUNC(0x41B020)
RGE_Active_Animated_Sprite* RGE_Active_Animated_Sprite::Ctor_41B020(int gfx, int a2, int a3)
{
    ((RGE_Active_Sprite*)this)->Ctor_41AC60(gfx, a2, a3, 0);
    speed_28 = 0;
    *(int*)this = 0x61deb8;
    field_08 = 2;
    field_20 = 0;
    rate_18 = G41B020->frame_time;
    if (rate_18 < 0.001)
        rate_18 = 0.001f;
    if (G41B020->flags & 4) {
        if (G41B020->frame_time <= 0.0f) {
            field_14 = rand_5FCA45() * G41B020->frames / 0x7fff;
        } else {
            float total = G41B020->frames * G41B020->frame_time + G41B020->f6c;
            float t = rand_5FCA45() * total * 3.0518509e-05f;
            field_14 = (short)(t / G41B020->frame_time);
            if (field_14 >= G41B020->frames) {
                field_14 = G41B020->frames - 1;
                rate_18 = t - field_14 * G41B020->frame_time;
            }
        }
        field_20 = field_14;
    } else
        field_14 = 0;
    accum_1c = 0;
    field_22 = 0;
    field_23 = 0;
    field_24 = 1;
    return this;
}
#undef G41B020

MATCH_FUNC(0x41B170)
RGE_Active_Animated_Sprite* RGE_Active_Animated_Sprite::D_41B170(int flags)
{
    Init_41B240();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x41B190)
T_41B190::T_41B190(int fd, int a2) : B41B190(fd, a2)
{
    vtbl_00 = (void*)0x61deb8;
    field_08 = 2;
    sub_4BE980(fd, &rate_18, 4);
    sub_4BE980(fd, &accum_1c, 4);
    sub_4BE980(fd, &field_20, 2);
    sub_4BE980(fd, &field_22, 1);
    sub_4BE980(fd, &field_23, 1);
    sub_4BE980(fd, &field_24, 1);
    sub_4BE980(fd, &speed_28, 4);
}
#endif

MATCH_FUNC(0x41B240)
void RGE_Active_Animated_Sprite::Init_41B240()
{
    *(int*)((char*)this) = 0x61deb8;
    ((RGE_Active_Sprite*)this)->Init_41ADA0();
}

MATCH_FUNC(0x41B250)
void RGE_Active_Animated_Sprite::Save_41B250(int fd)
{
    ((RGE_Active_Sprite*)this)->Save_41ADD0(fd);
    sub_4BEBD0(fd, &rate_18, 4);
    sub_4BEBD0(fd, &accum_1c, 4);
    sub_4BEBD0(fd, &field_20, 2);
    sub_4BEBD0(fd, &field_22, 1);
    sub_4BEBD0(fd, &field_23, 1);
    sub_4BEBD0(fd, &field_24, 1);
    sub_4BEBD0(fd, &speed_28, 4);
}

// Advance the animation by dt at the given speed; sets field_22 when the frame
// changed and field_23 when it ran past the last frame.
MATCH_FUNC(0x41B2C0)
void RGE_Active_Animated_Sprite::Update_41B2C0(float dt, float spd)
{
    C_vt61DEB8_Gfx* g = (C_vt61DEB8_Gfx*)field_04;
    field_22 = 0;
    field_23 = 0;
    if (g && field_24) {
        if (field_14 >= g->frames)
            field_14 = g->frames - 1;
        if (g->flags & 1) {
            float acc = accum_1c += dt;
            if (speed_28 != spd) {
                if (g->f64 != 0.0 && spd != 0.0)
                    rate_18 = g->frame_time * g->f64 / spd;
                else
                    rate_18 = g->frame_time;
                if (rate_18 < 0.001)
                    rate_18 = 0.001f;
                speed_28 = spd;
            }
            if (acc >= rate_18) {
                field_22 = 1;
                field_20 = field_14;
                short n = (short)(acc / rate_18);
                accum_1c = acc - n * rate_18;
                if (spd > 0.0 || g->f64 == 0.0) {
                    field_14 += (unsigned char)n;
                    if (field_14 >= g->frames)
                        field_23 = 1;
                }
                if (g->f64 != 0.0 && spd != 0.0)
                    rate_18 = g->f64 * g->frame_time / spd;
                else
                    rate_18 = g->frame_time;
                if (rate_18 < 0.001)
                    rate_18 = 0.001f;
                speed_28 = spd;
                if (!field_23)
                    return;
                if (g->f6c > 0.0 && field_24 != 2) {
                    rate_18 = g->f6c - (field_14 - g->frames) * g->frame_time;
                    field_14 = g->frames - 1;
                    field_24 = 2;
                    field_23 = 0;
                } else {
                    field_24 = 1;
                    while (field_14 >= g->frames)
                        field_14 -= g->frames;
                }
            }
        }
    }
    if (field_23 && (g->flags & 8)) {
        field_24 = 0;
        field_14 = g->frames - 1;
    }
}

// Draw the current frame at the given offset (owner-only when field_16), then
// redraw the shadow/trail once after a frame change (unless g_74079c).
MATCH_FUNC(0x41B4D0)
void RGE_Active_Animated_Sprite::Draw_41B4D0(short facing, int x, int y, int a4, int a5,
                             int a6, int a7, C_vt61DEB8_View* view)
{
    C_vt61DEB8_Drawer* d = (C_vt61DEB8_Drawer*)field_04;
    if (!d)
        return;
    if (!field_16 ||
        (view && view->own_0c->id_9c == view->own_0c->plr_8c->id_94))
        d->Draw_525D20(facing, field_14, x_0c + x, y_10 + y, a4, a5, a6,
                       a7, 0);
    if (field_22) {
        if (!g_74079c)
            ((C_vt61DEB8_Drawer*)field_04)->Shadow_525880(field_20, field_14,
                                                         facing, view, 0, 0);
        field_22 = 0;
    }
}

// 0x41B580 — slot +0x14: the 0x525E50 draw at the offset, then the shadow
// redraw once after a frame change.
MATCH_FUNC(0x41B580)
void RGE_Active_Animated_Sprite::M_41B580(short a1, int x, int y, int a4, int a5,
                          C_vt61DEB8_View* view)
{
    if (!field_04)
        return;
    ((C_vt61DEB8_Drawer*)field_04)->Draw_525E50(a1, field_14, x_0c + x, y_10 + y,
                                             a4, a5);
    if (field_22) {
        ((C_vt61DEB8_Drawer*)field_04)->Shadow_525880(field_20, field_14, a1,
                                                     view, 0, 0);
        field_22 = 0;
    }
}

MATCH_FUNC(0x41B5F0)
unsigned short RGE_Active_Sprite::Get_41B5F0()
{
    return this->field_14;
}

MATCH_FUNC(0x41B600)
void RGE_Active_Animated_Sprite::M_41B600(short v)
{
    this->field_14 = v;
    this->field_20 = v;
}

MATCH_FUNC(0x41B610)
bool RGE_Active_Animated_Sprite::Check_41B610()
{
    int v1 = this->field_04;
    if (!v1)
        return false;
    return this->field_24 != 0 && (*(unsigned char*)(v1 + 0x70) & 1) != 0;
}

// 0x41B630 — 1 when the frame changed and either wrapped or the word `p` lies
// in the half-open frame interval (current, previous].
MATCH_FUNC(0x41B630)
int RGE_Active_Animated_Sprite::M_41B630(short p)
{
    if (field_22 != 0 &&
        (field_23 != 0 || (field_14 >= p && field_20 < p)))
        return 1;
    return 0;
}

MATCH_FUNC(0x41B660)
char RGE_Active_Animated_Sprite::Get_41B660()
{
    return this->field_23;
}

MATCH_FUNC(0x41B670)
short RGE_Active_Animated_Sprite::Get_41B670(short a1)
{
    short r = 0;
    if (field_04)
        ((C_vt61DEB8_Drawer*)field_04)->Frame_525A40(a1, field_14, &r);
    return r;
}

MATCH_FUNC(0x41B6A0)
char RGE_Active_Animated_Sprite::M_41B6A0(int a1, int a2, int a3, int a4, int a5)
{
    if (!field_04)
        return 0;
    return ((C_vt61DEB8_Drawer*)field_04)->Box_526160(a1, a2, a3, a4, a5, field_14);
}

MATCH_FUNC(0x41B6E0)
void RGE_Active_Animated_Sprite::Move_41B6E0()
{
    unsigned short v = field_14;
    field_22 = 1;
    field_20 = v;
    field_14 = 0;
}

MATCH_FUNC(0x41B700)
int __cdecl sub_41B700(char* a1, char* a2, int a3)
{
    char* sp = a1;
    char* dp = a2;
    char c = *sp;
    sp++;
    int n = 0;
    while (c != 0 && n < a3) {
        if (c >= 'A' && c <= '_') {
            int v = g_64d3f4[c];
            *dp++ = (char)(v >> 8);
            *dp++ = (char)v;
            n += 2;
        } else {
            *dp++ = c;
            n++;
        }
        c = *sp++;
    }
    *dp = 0;
    return (int)dp;
}
