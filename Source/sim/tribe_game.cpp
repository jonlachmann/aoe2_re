// tribe_game.cpp: TU275 of the original link order (0x5B0EC0-0x5BD520), low confidence; name: inferred: core vt:0x62C1E0 TRIBE_Game.
// Classes: vt:0x62C1E0 nv:0x5B4530 nv:0x5B4420 nv:0x5B4540 nv:0x5B50D0; TRIBE_Game
// Assembled by Scripts/tu_move.py from Source/sim/C_cluster_5B4530.cpp, Source/sim/C_cluster_5B4540.cpp, Source/sim/C_vt62C1E0.cpp; functions in address order (docs/source_layout.md).
// Left in their files (boundary not settled by the evidence): 0x5BD500, 0x5BD510.

// ---- from Source/sim/C_vt62C1E0.cpp
#include "C_vt62C1E0.hpp"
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
extern "C" void sub_5FCB40(char* dst, char* src, int size);   // unresolved callee at 0x5FCB40

extern int g_66459C;
extern void (__stdcall *g_61C284)(int a1);
extern void (__stdcall *g_61C288)(void* a1, int a2, int a3);
extern void __stdcall Hook_421FC0(int a1, int a2);
extern void (__stdcall *g_61C2F4)(void* a1, int a2, int a3, int a4);
extern int __stdcall sub_41FAC0(TRIBE_Game* a1, int a2, int a3, int a4, int a5);

// Menu-idle tick 0x5BB2D0 (vtable slot +0xD0) dependencies.
extern int g_comm_handler_664520;                         // host config pointer slot (0x664520)
extern unsigned int (__stdcall *cv_61c3c8)(); // timeGetTime trampoline
#include "ui/S50GetBulk.hpp"
#include "ui/C_cluster_49F630.hpp"
#include "sim/C_cluster_520CE0.hpp"
#include "ui/S4FFDE0.hpp"   // S4FFDE0 / S4FFE00 (screen text forwarders)
#include "game/S42D490.hpp"
#include "game/C_cluster_42A9F0.hpp"
// 0x48F970 (return +0x04) is COMDAT-folded; not a RGE_Action_Object view here.
#include "app/S48F970Get.hpp"

extern "C" void __stdcall Hook_5F8F60(int size);
extern "C" void __stdcall Receive_433ED0(void* obj);
extern "C" void __stdcall MessageBox_4A5D40(int obj, char* text, int a3, int a4, int a5);
extern "C" int __stdcall Hook_42F640(void* obj);
extern "C" void __stdcall Hook_5B9DF0(void* obj);
extern "C" int __stdcall IsHumanPlayer_42D610(void* obj, int index);
extern "C" char* __stdcall PlayerLabel_425530(void* obj, int index);
extern "C" void* __stdcall FindPanel_49F630(int id);
extern "C" int __stdcall IsPlaying_520C40(void* obj);
extern "C" void __stdcall Stop_520BA0(void* obj);
extern "C" void __stdcall Stop_5200A0();
extern "C" void __stdcall InitScripts_5C9A50(void* obj);
extern "C" void __stdcall ResetScripts_5C9DC0();
extern "C" void __stdcall Tick_4DB890();
extern "C" void __stdcall Hook_Vt16(void* obj);
extern "C" int __stdcall Hook_SendMessageA(void* hwnd, unsigned msg, int wp, int lp);

#ifdef MATCHED_NATIVE
extern "C" int g_cvt_idle_hits;   // defined in Source/sim/C_vt62C1E0.cpp
#endif

static void* GuestPtr(unsigned va)
{
    unsigned v = *(unsigned int*)ADDR(va);
    return v == 0 ? 0 : ADDR((void*)(unsigned long)v);
}

// 0x421DB0 — sum the three per-player totals (player 0x4AC180) over the world.
#include "types/ui/C_cluster_4AC180.h"

// 0x5B2C60 — slot +0xC8 override: new the 0x2A8-byte tribe world (ctor 0x5C85D0).
class C_World5C85D0 {
public:
    C_World5C85D0();
    char pad[0x2A8];
};

// 0x5B2D00 — slot +0x14 override: switch the viewed player. Recount the
// player's type-0x50 units by their +0x1EE id into the seven +0x1C68 counters
// (stamping +0x1C70 with timeGetTime), push the flags to the 0x75FC5C panel
// (0x5A72E0) and tell the game screen the old / new player (0x4DF230).
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) unsigned int __stdcall timeGetTime();
#include "ui/C_vt621200.hpp"   // folded: T5B2D00Master
class T5B2D00Unit {
public:
    char pad_00[8];
    RGE_Master_Static_Object* master_8;       // +0x08
    char pad_0c[0x1ee - 0xc];
    short id_1ee;                  // +0x1EE
};
class T5B2D00List { public: char pad_00[4]; T5B2D00Unit** items_4; int count_8; };
class T5B2D00Player { public: char pad_00[0x78]; T5B2D00List* list_78; };
class T5B2D00Panel { public: void SetRowFlag_5A72E0(int k, int on); };
class T5B2D00Scr { public: void SetPlayer_4DF230(int old_id, int id); };
extern T5B2D00Panel* g_75fc5c;
#endif

// 0x5B2F20 — slot +0x28 override: text for (kind, id) into buf. Kinds 1 and
// 0x64..0x69 are the game's own string tables (kind 0x66 id 0x7F..0x86 format
// a3 into a string); anything else goes to the basegame 0x41C970.
extern "C" int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);      // sprintf

// 0x62C1E0 accessors (the TRIBE game object).
#include "sim/C_vt62C1E0.hpp"

// 0x5B42F0 / 0x5B4350 / 0x5B43B0 — slot +0x38 / +0x34 / +0x3C overrides: new
// the tribe-specific objects (ctors 0x5C09E0, 0x5C0950, 0x5C0BB0(a, 0)).
class C_New5C09E0 { public: C_New5C09E0(int a1); char pad[0x1c]; };
class C_New5C0950 { public: C_New5C0950(int a1); char pad[0x1c]; };
class C_New5C0BB0 { public: C_New5C0BB0(int a1, int a2); char pad[0x61f8]; };

// 0x5B4420 — show the "Status Screen" with text: reuse the registered one
// (0x51D400) or create it (0x51CFE0, "scr2", 0xC384), then activate it.
class T5B4420Screen {
public:
    T5B4420Screen(char* name, char* text, char* pic, int id, int a5);   // 0x51CFE0
    void Set_51D400(char* text, int a2);
    char pad_00[0x840];
};

// 0x5B4520 — call the global object method with argument 1.
#include "ui/C_cluster_49F630.hpp"   // the panel system g_panel_system_66ea48

#include "sim/C_vt62C1E0.hpp"

// 0x5B5360 — game over: leave the session (0x5BC8A0), clear the eight
// player records, and for a won campaign scenario note whether it was the
// last one (profile 0x464D90/0x464DB0/0x464F00). Then end the world
// (+0xCC) and show the follow-up screen (0x5B50D0 id 1..4), or chain into
// the +0x1254 next scenario ("%s.scn" through 0x5BA080).
#ifndef MATCHED_NATIVE
class T5B5360Prof {
public:
    char M_464D90(int campaign);
    char SelectCampaign_464DB0(int scenario);
    int ScenarioNames_464F00(char*** names, int* cur);
};
class T5B5360World : public RGE_Game_World {};
class T5B5360Comm { public: int M_42DBB0(); void SetPlayerState_42D5B0(int slot, int type); };
extern "C" void __cdecl sub_5F90B0(void* p);
extern "C" int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);      // sprintf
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

// 0x5B5AB0 — format the frame-timing stats: +0x19B8 gets the avg (0x75FF48 == 0,
// sums / +0x534 count) or max line, +0x430 the avg view time (+0x618 / +0x538).
extern "C" __declspec(dllimport) unsigned int __stdcall timeGetTime();
#define U_5B5AB0(o) (*(unsigned long*)((char*)this + (o)))
#undef U_5B5AB0

// 0x5B5C70 — the name string of entry `i` of the world's +0x1F4 table
// (0x58FF79 gives its string id); 0 without a world or table.
#include "sim/C_cluster_58F260.hpp"

// 0x5B5CB0 — the name string of the current player's +0x74 entry `i`
// (its +0x0C short is the string id); 0 when out of range.
struct T5B5CB0Entry {
    char pad_00[0xc];
    short name_c;                 // +0x0C
};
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
extern int g_chat_log_664524;
extern int g_75fe04[9];
extern unsigned char g_75fdf8[9], g_75fdec[9], g_75fde0[9];
extern unsigned char g_65e3c7;
extern unsigned char g_772224;
#define PL_5B5D00(i) (((T5B5D00Player**)world_41C->players_4c)[i])
#define SCR_5B5D00 ((T5B5D00Scr*)screen_game_149c)
#define COMM_5B5D00 ((T5B5D00Comm*)g_comm_handler_664520)
#define LOG_5B5D00 ((TChatLog*)g_chat_log_664524)
#undef PL_5B5D00
#undef SCR_5B5D00
#undef COMM_5B5D00
#undef LOG_5B5D00
#endif
// 0x5BAB10 — apply a game-settings block (the caller passes it as an int) to
// the game object through its setters: the leading scalars and name string,
// the nine per-player byte/int/byte/byte rows, then the trailing option bytes.
struct T5BAB10Settings {
    int f00;                      // +0x00
    int f04;                      // +0x04
    int f08;                      // +0x08
    int f0c;                      // +0x0C
    int f10;                      // +0x10
    int f14;                      // +0x14
    int f18;                      // +0x18
    unsigned char b1c[9];         // +0x1C
    char pad_25[3];
    int i28[9];                   // +0x28
    unsigned char b4c[9];         // +0x4C
    unsigned char b55[9];         // +0x55
    unsigned char b5e;            // +0x5E
    unsigned char b5f;            // +0x5F
    unsigned char b60;            // +0x60
    unsigned char b61;            // +0x61
    int f64;                      // +0x64
    int f68;                      // +0x68
    unsigned char b6c;            // +0x6C
    unsigned char b6d;            // +0x6D
    unsigned char b6e;            // +0x6E
    unsigned char b6f;            // +0x6F
    char name_70[1];              // +0x70
};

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
extern int __cdecl sub_5FCFDC(char* s);          // atol
extern int __cdecl sub_5FD067(char* s);          // atoi
extern "C" int __cdecl sub_5FCA45();             // rand

// 0x5BC480 — subclassed video window proc: hide the cursor on mouse move,
// end the video on a click, else chain to the saved +0x1468 WndProc.
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) void* __stdcall SetCursor(void* cursor);
extern "C" __declspec(dllimport) long __stdcall CallWindowProcA(void* prev, void* hwnd, unsigned msg, unsigned wp, long lp);
#endif

extern int g_65C928;
extern int g_65C92C;
extern int g_65B480;
extern int g_65B484;
extern char g_65B488;
extern char g_65BED8;
extern char g_659FE0;
extern char g_65AA30;
extern void __cdecl sub_5FCB40(char* dst, char* src, int n);

// 0x5BC550 — start the video: "Blank Screen", 0x41F920, remember the palette;
// in full-screen mode hide the cursor, save the display size and switch to
// 640x480 / 800x600 (16 bpp, else 8 bpp; "8BITVIDEO" forces 8 bpp), noting
// whether the mode changed (+0x147C) and the double-size flag (+0x1478 /
// +0x1480). Logs the result, state 1, slot +0xB8, +0x1474 = 1.
#ifndef MATCHED_NATIVE
#include "ui/C_mouseptr.hpp"
#include "gfx/C_cluster_45DF20.hpp"
extern "C" __declspec(dllimport) unsigned long __stdcall SetClassLongA(void* hwnd, int index, long v);
extern int g_669558;
extern "C" void __cdecl sub_4378C0(int h, char* fmt, ...);   // debug log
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
extern "C" __declspec(dllimport) int __stdcall InvalidateRect(void* hwnd, const void* rc, int erase);
extern int (__stdcall *g_61c308)(int a1, int a2);                         // LoadCursorA
#endif

#include "ui/C_cluster_49F630.hpp"   // the panel system g_panel_system_66ea48
// 0x5BC8A0 — leave a multiplayer game: in game modes 4..7 save the world when
// the comm object asks (0x42DBB0 -> 0x5CD6B0), say goodbye (0x42A9F0), show
// string 0x4C0 and pump the comm object (0x4271C0) until the world reaches
// state 1, nobody is left (0x42AF40, checked every 500 ms) or 15 s pass;
// then 0x425490 and 0x42D020(5). Without the +0x9AA flag only 0x425490.
extern int g_75ff38;
class T5BC8A0Comm {                   // [this+0x1B0] (game/C_global_66451C.hpp)
public:
    void M_425490();
    void M_4271C0();
    void M_42A9F0();
    int Count_42AF40();
    void UnlinkToLevel_42D020(int a1);
    int M_42DBB0();
};
// The pump loop is `while (1)` with a top test and `continue` back edges (a
// `while (cond)` loop gets rotated).

#include "sim/C_vt62C1E0.hpp"

// 0x5BC9C0 — slot +0x68 override: ask the slot +0x2C object (0x5DB240(a1, 0)).
class T5BC9C0Obj { public: unsigned char Visible_5DB240(int a1, int a2); };

#include "sim/S5BSetBulk.hpp"

// A short vtable subobject reaching slot +0x50 (index 20) through [object].
class T5BCA10Sub {
public:
    virtual void s_000();
    virtual void s_001();
    virtual void s_002();
    virtual void s_003();
    virtual void s_004();
    virtual void s_005();
    virtual void s_006();
    virtual void s_007();
    virtual void s_008();
    virtual void s_009();
    virtual void s_010();
    virtual void s_011();
    virtual void s_012();
    virtual void s_013();
    virtual void s_014();
    virtual void s_015();
    virtual void s_016();
    virtual void s_017();
    virtual void s_018();
    virtual void s_019();
    virtual void slot_020(int a1, int a2);
};

// 0x5BCA60 / 0x5BCAA0 — set / read the +0x1458 / +0x145C / +0x145D triple
// (the set also tells the +0x1C profile object the +0x145C value).
class T5BCA60Prof { public: void M_464FB0(int v); };

// 0x5BCAD0 — hotkey text for virtual key `key` with the modifier prefixes
// ("Ctrl-" etc. from GetKeyNameText, else strings 0x4CF4..0x4CF6) into the
// static 0x75FC60 buffer: the key's own name from GetKeyNameText (extended
// bit for the cursor block / numpad divide), else string `id` from the key
// table (always for F1..F24 and 0xFB..0xFF, or when 0x65D3E4 is set), else
// the digit/letter itself. Returns the buffer ("" for unknown keys).
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) int __stdcall GetKeyNameTextA(long lparam, char* buf, int size);
extern "C" __declspec(dllimport) unsigned int __stdcall MapVirtualKeyA(unsigned int code, unsigned int type);
extern "C" __declspec(dllimport) int __cdecl wsprintfA(char* buf, const char* fmt, ...);
extern int g_65d3e4;
extern char g_75fc60[];
extern char g_662be0[];
// WIP (first 0x412 bytes match): SP5 cross-jumps the "second GetKeyNameText
// failed" slot08 arm into the id >= 0 arm's identical copy (jumps.sh: L2963 ->
// kept L2974, n=10), the original keeps all three slot08 sprintf arms apart.
// A one-chain if/else (no inner returns) also merges the two name arms the
// wrong way; a second virtual view for slot +0x20 did not stop the merge.
// 2026-12-21 (wave 3): `scan << 16` written in both GetKeyNameText calls (no
// `code` local) gives the original's `mov edi,eax; shl edi,16` (14 -> 12). Left:
// the both-failed arm (GetStringStatic_020(id) after the second call) is still
// cross-jumped into the id >= 0 arm (jumps.sh: its last block is `mov edi,g; jmp`,
// fully matched); returns per arm in the name chain / the 0x6F test / the final
// chain (12 combinations): 12 or 30.
// 2026-12-21 (wave 4, 12 -> 6): prioscan: a ternary temp of the final id >= 0 arm forced 18 -> 13
// gives 6; the source lever is the alt ternary named in that arm (`char* c = alt ? ..`): its code then
// differs from the both-failed arm, so the cross-jump is gone, but alt is evaluated before shift there
// (orig shift/ebx, alt/ebp; ours swapped, blk 6). Naming shift too (the original order) makes the arms
// identical again and they merge (12); naming in the both-failed arm instead: 10-12.
class Cv_5BCAD0 : public TRIBE_Game {   // TU-local view: keeps the shared header unchanged
public:
    char* KeyName_5BCAD0(int key, int ctrl, int alt, int shift);
};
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
extern void* g_664510;                 // global slot at 0x664510
extern char g_66451c[0x1000];          // 0x66451C receives the 0x41DC10 result
extern int g_669558;                   // 0x669558 logger handle (receives the 0x41DC80 object)
extern int __stdcall Hook_473AE0(int a1, int a2, char* a3, int a4);

#ifdef MATCHED_NATIVE
// Native vtable replica for the slots the matched bodies dispatch: +0x00
// (0x5B1170 dtor), +0x04 (0x41CF70 pump), +0x08 (0x5BB240 message dispatch),
// +0x18 (+0x60 status getter), +0x24 (0x41C920 string fill), +0x28 (0x5BB240
// wrapper) and +0xD0 (0x5BB2D0 idle tick). Unmatched slots go to a benign
// zero-returning trap.
static int vt62_trap(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6)
{
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
    return 0;
}
// 0x5B1170 is modelled below as TRIBE_Game::D_5B1170(int flags).
static void* vt62_slot00(void* obj, int flags)
{
    ++g_cvt_slot00_hits;
    return (void*)((TRIBE_Game*)obj)->D_5B1170(flags);
}
static int vt62_slot04(void* obj)
{
    // 0x41CF70 is the window/menu message pump (slot +0x04); run its body.
    return ((RGE_Base_Game*)obj)->RGE_Base_Game::Run_41CF70();
}
static int vt62_slot18(void* obj)
{
    ++g_cvt_slot18_hits;
    return *(int*)((char*)obj + 0x60);
}
static char* vt62_slot24(void* obj, int a1, char* buf, int len)
{
    ++g_cvt_slot24_hits;
    (void)obj;
    if (!Hook_473AE0((int)(size_t)g_664510, a1, buf, len))
        buf[0] = 0;
    buf[len - 1] = 0;
    return buf;
}
static int vt62_slot28(void* obj, int a1, int a2, int a3, char* a4, int a5)
{
    (void)obj; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
    return 0;
}
int __stdcall sub_5BB240(TRIBE_Game* a1, int a2, unsigned int a3, int a4, int a5);   // defined below
static int vt62_slot50(void* obj, int a1, int a2, int a3, int a4, int a5)
{
    return sub_5BB240((TRIBE_Game*)obj, a1, (unsigned int)a2, a3, a4 + a5);
}
static int vt62_slot52(void* obj)
{
    // 0x5BB2D0 is the menu/game idle tick (slot +0xD0).
    return ((TRIBE_Game*)obj)->Idle_5BB2D0();
}
#endif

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
class T42DBC0 { public: int CheckLobbyLaunch_42DBC0(); };                        // [this+0x1B0] screen manager
class T51D140 { public: char pad_00[0x840]; T51D140(int a1, int a2, int a3, int a4, int a5); };
class T4F2390 { public: char pad_00[0xdc]; int field_dc; char pad_e0[0x7f0 - 0xe0]; T4F2390(); };
class T4A5D40 { public: void MessageBox_4A5D40(char* text, int a2, int a3, int a4, int a5); };
class T4F4920 : public T4A5D40 { public: char pad_00[0xdbc]; T4F4920(); };
class T4F3460 : public T4A5D40 { public: char pad_00[0x1c24]; T4F3460(int a1); };
class T15F0 { public: char pad_00[0x17c]; int field_17c; };
class T1B0 { public: char pad_00[0x15f0]; T15F0* field_15f0; T15F0* Get15F0() { return field_15f0; } };

extern int g_664514, g_664518, g_comm_handler_664520, g_chat_log_664524, g_664528, g_66452c, g_saved_game_list_66450c;
extern int g_64d4c0, g_75ff18, g_6645b0, g_6645b4, g_75fddc, g_75fdd8, g_75fdd4, g_75fdd0;
extern unsigned char g_75ff35;
extern int g_75fe04[9];
extern unsigned char g_75fdf8[9], g_75fdec[9], g_75fde0[9];
extern int g_75ff44, g_65d3e4, g_664538;
extern int (__stdcall *g_61c308)(int a1, int a2);                         // LoadCursorA
extern unsigned long (__stdcall *g_61c1b4)(unsigned long n, char* buf);  // GetCurrentDirectoryA
extern int (__stdcall *g_61c398)(int ex, char* cls, char* name, int style, int x, int y,
                                  int w, int h, int parent, int menu, int inst, void* param); // CreateWindowExA
extern unsigned int (__stdcall *g_61c3c8)();                              // timeGetTime
extern "C" void __cdecl sub_4BE0F0(char* a1, char* a2, char* a3, int a4);    // registry write
extern "C" int __stdcall ICInfo_5ECE38(int fccType, int fccHandler, void* info); // MSVFW32 thunk
extern char* __cdecl sub_5FCC80(char* a1, char* a2);                      // strstr

#ifdef _MSC_VER
#pragma intrinsic(memset, strcpy)     // these bodies inline memset/strcpy
#endif

#ifdef MATCHED_NATIVE
extern void __cdecl sub_5F90B0(void* p);
#else
#endif
class Td5b1190 {
public:
    void Other_5b1190();
};

// 0x5B1190 — TRIBE_Game destructor: save the two registry toggles
// ("Advanced Buttons" +0x1C8C, "One Click Garrisoning" +0x1C90), destroy the
// +0x204 and 0x75FDD0 windows, unregister every screen/dialog panel, drop the
// five DRS archives and the +0x10A4 object, then the base dtor 0x41C330.
// Written as a real C++ dtor of a view whose base dtor is the external
// 0x41C330 so VC6 emits the EH frame (state 0 = base subobject).
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) int __stdcall IsWindow(void* hwnd);
extern "C" __declspec(dllimport) int __stdcall DestroyWindow(void* hwnd);
void __cdecl sub_4BE300(char* name);
class CvAppBase_41C330 { public: virtual void v00(); ~CvAppBase_41C330(); };   // 0x41C330 base dtor
// local view kept: the +0x10A4 object's deleting-dtor slot (T5B1CD0Field comes later in the TU)
class T5B1190Obj { public: virtual void Vt_00(int flag); };
class CvApp_5B1190 : public CvAppBase_41C330 { public: ~CvApp_5B1190(); };
#endif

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

// 0x5B1CD0 — reset the +0x10A4 object: release the current one through its
// vtable slot 0 (argument 1), then replace it with a freshly `new`ed 0x1C-byte
// C_539A60(0,0) (the matched 0x627D48 constructor); the `new` EH frame is
// reproduced because C_539A60 has a non-trivial base destructor.
class T5B1CD0Field {
public:
    virtual void Vt_00(int a1);
};

// 0x5B1D40 — vtable slot +0x78 override of 0x41D070: upper-cases the command
// line, expands it through 0x41B700, writes a "c:\\<n>.id" marker on a hidden
// switch, NOTERRAINSOUND -> 0x75FF18, a "...=N" speed clamped to 25..200 into
// 0x5BB200, then runs the base parser.
extern "C" __declspec(dllimport) char* __stdcall CharUpperA(char* s);
extern int __cdecl sub_41B700(char* a1, char* a2, int a3);
extern void* __cdecl sub_5FCE01_fopen(const char* name, const char* mode); // fopen
extern int __cdecl sub_6001EB(int c, void* f);                           // fputc
extern int __cdecl sub_5FCD00(void* f);                                  // fclose

// 0x5BB840 — slot +0x104 override: in video mode 1 repaint the MCI window
// (0x476) unless +0x1480 is set and swallow the call; else the base 0x420E40.
#ifndef MATCHED_NATIVE
extern "C" __declspec(dllimport) int __stdcall SendMessageA(void* hwnd, unsigned msg, int wp, int lp);
#endif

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
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
#include "sim/C_cluster_520720.hpp"
#include "sim/C_cluster_5207B0.hpp"
class T5B1EB0Sound {
public:
    char pad_00[0x20];             // 0x20 entry, initialized by 0x520720
    T5B1EB0Sound(int a1, const char* a2, int a3);
};

// 0x5B1EA0 — nonzero test on the helper result.
extern int __cdecl sub_41DA70();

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
extern "C" __declspec(dllimport) long __stdcall GetWindowLongA(void* hwnd, int index);
extern "C" __declspec(dllimport) long __stdcall SetWindowLongA(void* hwnd, int index, long v);
extern "C" __declspec(dllimport) int __stdcall GetClientRect(void* hwnd, void* rc);
extern "C" __declspec(dllimport) int __stdcall MoveWindow(void* hwnd, int x, int y, int w, int h, int repaint);
extern "C" void* __cdecl MCIWndCreate_5ECE3E(void* parent, int inst, int style, char* file); // MSVFW32 thunk
extern "C" int __cdecl sub_5FDCD4(const char* path, int flags, int mode);  // _open
extern "C" long __stdcall WndProc_5B4AE0(void* hwnd, unsigned msg, unsigned wp, long lp);
class T5B4B10Obj;
extern T5B4B10Obj* g_75ff3c;
extern int g_75ff40;
extern int g_75ff44;
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_
class T5B4590Desc { public: unsigned dwSize, dwFlags, dwHeight, dwWidth; char rest[0x6c - 0x10]; };
class T5B4590Surf {                                   // IDirectDrawSurface
public:
    virtual void __stdcall v00(); virtual void __stdcall v04(); virtual void __stdcall v08();
    virtual void __stdcall v0C(); virtual void __stdcall v10(); virtual void __stdcall v14();
    virtual void __stdcall v18(); virtual void __stdcall v1C(); virtual void __stdcall v20();
    virtual void __stdcall v24(); virtual void __stdcall v28(); virtual void __stdcall v2C();
    virtual void __stdcall v30(); virtual void __stdcall v34(); virtual void __stdcall v38();
    virtual void __stdcall v3C(); virtual void __stdcall v40(); virtual void __stdcall v44();
    virtual void __stdcall v48(); virtual void __stdcall v4C(); virtual void __stdcall v50();
    virtual void __stdcall v54();
    virtual long __stdcall GetSurfaceDesc(T5B4590Desc* d);   // +0x58
};
class T5B4590Prim { public: char pad_00[0x1c]; T5B4590Surf* surf_1c; };
class T5B4590DD { public: T5B4590Prim* prim_00; };    // [this+0x6C]
class T5B4590Media {                                  // 0x75FF3C multimedia screen
public:
    char pad_00[0xb90];
    T5B4590Media(char* name);                         // 0x501120
    T5B4590Media(int a, int b, int c);                // 0x500940
};
class T5B4590Reg { public: char* M_4BE010(int a1, char* name); };   // [this+0x1D4]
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
class T5B4B10View { public: void Clear_45E8F0(); void SetPalette_45F5C0(int a1); };   // [this+0x68]
class T5B4B10Obj { public: virtual ~T5B4B10Obj(); };                     // *0x75FF3C
class T5B4B10Scen {                                                       // [+0x41C]+0x6C
public:
    char pad_00[0x19f0];
    int field_19f0;                // +0x19F0
    char* M_4CE690();
    char* GetStr_4CFA00(int a1);
};
class T4CFC10 { public: char pad_00[0xc9c]; T4CFC10(int a1); void PlayMusic_4D3970(); };
class T51E060 { public: char pad_00[0x808]; T51E060(char* a1, int a2, int a3); };
class T4D3C60 { public: char pad_00[0x7f4]; T4D3C60(); };
class T4E91A0 { public: char pad_00[0x978]; T4E91A0(int a1, int a2, int a3, int a4); };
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
class T5B50D0Screen {
public:
    virtual ~T5B50D0Screen();
    char pad_04[0xdc - 0x04];
    int field_dc;                  // +0xDC construction error
    char* M_4A2060();
    void MessageBox_4A5D40(char* text, int a2, int a3, int a4, int a5);
};
class T5B50D0Menu : public T5B50D0Screen { public: char pad_e0[0xd2c - 0xe0]; T5B50D0Menu(); };      // 0x4EB4B0
class T5B50D0Open : public T5B50D0Screen { public: char pad_e0[0x98c - 0xe0]; T5B50D0Open(); };      // 0x4E8620
class T5B50D0List : public T5B50D0Screen {                                                         // 0x4E91A0
public:
    char pad_e0[0x978 - 0xe0];
    T5B50D0List(char* a1, int a2, int a3, int a4);
};
class T5B50D0Save : public T5B50D0Screen { public: char pad_e0[0x838 - 0xe0]; T5B50D0Save(); };      // 0x4D53F0
#define PANELS_5B50D0 (&g_panel_system_66ea48)
#define PANELREM_5B50D0 (&g_panel_system_66ea48)

#undef PANELS_5B50D0
#undef PANELREM_5B50D0
#endif // !MATCHED_NATIVE

// 0x5B7B60 — slot +0x44 override: a message for the current player beeps
// (0x4222C0 id 3) and goes to the game screen's chat box (0x4DF960) in the
// 0x65E3C7 / 0x772224 colours.
#ifndef MATCHED_NATIVE
class T5B7B60Scr { public: void SetStatusText_4DF960(int a, char* text, unsigned char c, unsigned char d); };
#endif

// 0x5B7BC0 — start a game: pick the scr2/scr3 background (+ string base) from
// option +0x9A9, stop sounds, show "Blank Screen", drop "Status Screen", run
// the 0x5B4420 progress text, create the world (0x5B57F0) if needed and start
// it (0x5B88C0). a1 != 0 continues into 0x5B9430; else the multimedia screen
// 3 with the world's +0x6C name. Returns 0 on failure.
#ifndef MATCHED_NATIVE
extern unsigned char g_664544;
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
class T5B7D90Panel { public: char* M_4A2060(); };
class T5B7D90Snd { public: char pad_00[5]; unsigned char busy_5; };
extern int g_64d4c8;
extern int g_6645b0, g_6645b4;
extern unsigned char g_75ff35;
extern "C" char* __cdecl sub_5FF4EC(char* s, int c);   // strchr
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
class T41CB00Saved {                // 0x41CB00 result
public:
    virtual void v00();
    virtual void Delete(int flag);
    char* Ref_4CED60(int index);
    int Get_4CED80(int index);      // 1 = human slot
    int Get_4CEDA0(int index);
    int Get_4CEDC0(int index);      // slot active
};
#include "game/C_cluster_423AC0.hpp"
class T5B8260Cfg { public: char pad_00[0x1610]; TCommandLog* field_1610; };
class T5B8260Comm { public: void SetPlayerState_42D5B0(int slot, int type); };
typedef int (__cdecl* Fn5B8260Sprintf)(char*, const char*, char*);

// 0x5B84F0 — load a saved game: end a running game, blank screen, progress
// strings 0x44D / 0x452, create the world (0x5B57F0) and load name through
// world +0xE4 (mode 3 = restore with a2, else 6). Then the speed tick
// (0x64D4C8), clear the three 9-byte chat tables, name the game after the
// file (up to the '.') and start it (0x5B9240 unless a2, then 0x5B9430).
// Any failure goes back to the screen that was current (or 0x5B4520).
class T5B84F0Panel { public: char* M_4A2060(); };
class T5B84F0Snd { public: char pad_00[5]; unsigned char busy_5; };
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
class T5B88C0Setup {
public:
    char names[9][0x41];           // +0x000
    unsigned char cflag[9];        // +0x249
    char civ[9];                   // +0x252
    short color[9];                // +0x25C
    int team[9];                   // +0x270
    short count;                   // +0x294
    char* file;                    // +0x298
    void* scen;                    // +0x29C
    short s2a0;                    // +0x2A0
    short s2a2;                    // +0x2A2
    short s2a4;                    // +0x2A4
    short pad_2a6;
    char b2a8;                     // +0x2A8
    char path[0x107];              // +0x2A9
};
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
class T5B88C0WorldVt {
public:
    virtual void w00();
    virtual void w04();
    virtual void w08();
    virtual void w0C();
    virtual void w10();
    virtual void w14();
    virtual void w18();
    virtual void w1C();
    virtual void w20();
    virtual void w24();
    virtual void w28();
    virtual void w2C();
    virtual void w30();
    virtual void w34();
    virtual void w38();
    virtual void w3C();
    virtual void w40();
    virtual void w44();
    virtual void w48();
    virtual void w4C();
    virtual void w50();
    virtual void w54();
    virtual void w58();
    virtual void w5C();
    virtual void w60();
    virtual void w64();
    virtual void w68();
    virtual void w6C();
    virtual void w70();
    virtual void w74();
    virtual void w78();
    virtual void w7C();
    virtual void w80();
    virtual void w84();
    virtual void w88();
    virtual void w8C();
    virtual void w90();
    virtual void w94();
    virtual void w98();
    virtual void w9C();
    virtual void wA0();
    virtual void wA4();
    virtual void wA8();
    virtual void wAC();
    virtual void wB0();
    virtual void wB4();
    virtual void wB8();
    virtual void wBC();
    virtual void wC0();
    virtual void wC4();
    virtual void wC8();
    virtual void Fail_CC();                                      // +0xCC
    virtual void wD0();
    virtual void wD4();
    virtual void wD8();
    virtual void wDC();
    virtual void wE0();
    virtual void wE4();
    virtual unsigned char Start_E8(T5B88C0Setup* setup, int player); // +0xE8
};
class T5B88C0Cfg { public: char pad_00[0x1610]; class TCommandLog* field_1610; int GetRandomSeed_42D440(); };
#include "game/C_cluster_423AC0.hpp"
class T5B88C0Name { public: char* Other_464FD0(); };
class T5B88C0Flag { public: char pad_00[5]; unsigned char field_5; };
extern int g_664568, g_64d4c8, g_75ff4c;
extern "C" void __cdecl Set_5FCA3B(int v);       // srand
extern "C" int __cdecl sub_5FCA45();             // rand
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
extern "C" __declspec(dllimport) int __stdcall GetDateFormatA(unsigned long locale, unsigned long flags,
    const void* date, const char* fmt, char* out, int len);
extern "C" __declspec(dllimport) int __stdcall GetTimeFormatA(unsigned long locale, unsigned long flags,
    const void* time, const char* fmt, char* out, int len);
extern int g_664530;
extern int g_64d4b8;
extern "C" long __cdecl time_5FD3A5(long* t);
extern "C" void* __cdecl localtime_5FD245(long* t);
extern "C" int __cdecl remove_5FCC68(const char* path);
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
class T5B9430Wait {
public:
    T5B9430Wait();
    void SetTextId_4FFE00(int v);
    char pad[0x7f0];
};
class T5B9430Rec {
public:
    T5B9430Rec(void* game);
    char pad[0x820];
};
class T5B9430Slots { public: int M_42F640(); };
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
#ifndef MATCHED_NATIVE
extern "C" char* __cdecl sub_60020F(char* s);       // _strlwr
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
extern "C" __declspec(dllimport) int __stdcall IsIconic(void* hwnd);
class T5B9DF0Snd {
public:
    char pad_00[0x104];
    unsigned char state_104;      // +0x104
    char pad_105[0x128 - 0x105];
    unsigned char busy_128;       // +0x128
    char pad_129[0x248 - 0x129];
    int track_248;                // +0x248
    void PlayRange_499020(int a, int b, int c, int d, int e);
};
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
#define CHAT_5B9DF0 ((S422D50*)g_chat_log_664524)
#undef CFG_5B9DF0
#undef CHAT_5B9DF0

class T5BA080Edit {
public:
    T5BA080Edit(char* name, int a2);   // 0x505C60
    char pad_00[0xdc];
    int field_dc;                      // +0xDC nonzero = construction failed
    char pad_e0[0xed4 - 0xe0];
};
#include "types/ui/C_cluster_498AD0.h"
#endif // !MATCHED_NATIVE

// 0x5BA220 — pack the game options (0x4215B0) and settings (0x5BAC30) into a
// 0x34-byte bitfield record plus the optional name and hand it to the +0x1B0
// slot manager (0x42FAE0). Speed 1.0/2.0/other -> 1/3/2. The two read-back
// blocks sit in one local struct: as separate locals VC6 swaps their frame slots.
#ifndef MATCHED_NATIVE
extern "C" void* __cdecl sub_5F8F80(int size);   // malloc
struct T5BA220Pack;
class T5BA220Sink { public: void SetHostOptions_42FAE0(char* buf, int size); T5BA220Pack* GetHostOptions_42FB70(unsigned int* size); };
struct T5BA220Opts {                 // 0x4215B0 record
    float f00;
    unsigned char b04;
    char name_05[0x80];
    unsigned char b85, b86, b87, b88, b89, b8a, b8b, b8c, b8d, b8e, b8f, b90;
    unsigned char b91[9];
    unsigned char b9a, b9b;
    unsigned char b9c[9];
    unsigned char ba5, ba6;
    char pad_a7;
    float fa8;
    unsigned char bac;
};
struct T5BA220Set {                  // 0x5BAC30 record (T5BAB10Settings + name)
    int f00; int f04; int f08; int f0c; int f10; int f14; int f18;
    unsigned char b1c[9]; char pad_25[3];
    int i28[9];
    unsigned char b4c[9]; unsigned char b55[9];
    unsigned char b5e, b5f, b60, b61;
    int f64; int f68;
    unsigned char b6c, b6d, b6e, b6f;
    char name_70[0x14];
};
struct T5BA220Read { T5BA220Opts o; T5BA220Set s; };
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
class T5BB930Setup {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01c(); virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c(); virtual void v040(); virtual void v044();
    virtual void v048(); virtual void v04c(); virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c(); virtual void v070(); virtual void v074();
    virtual void v078(); virtual void v07c(); virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08c();
    virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09c(); virtual void v0a0(); virtual void v0a4();
    virtual void v0a8(); virtual void v0ac(); virtual void v0b0(); virtual void v0b4(); virtual void v0b8(); virtual void v0bc();
    virtual void v0c0(); virtual void v0c4(); virtual void v0c8(); virtual void v0cc(); virtual void v0d0(); virtual void v0d4();
    virtual void v0d8(); virtual void v0dc(); virtual void v0e0(); virtual void v0e4(); virtual void v0e8(); virtual void v0ec();
    virtual void v0f0(); virtual void v0f4(); virtual void v0f8(); virtual void v0fc(); virtual void v100(); virtual void v104();
    virtual void v108(); virtual void v10c(); virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11c();
    virtual void v120(); virtual void v124(); virtual void v128(); virtual void v12c(); virtual void v130(); virtual void v134();
    virtual void v138(); virtual void v13c(); virtual void v140(); virtual void v144(); virtual void v148(); virtual void v14c();
    virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15c();
    virtual void slot_160();
    void UpdateSummary_4FB500();
    void StoreSettings_4FED00();
    void Load_4F3560(char* game);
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
class T5BBD40Status { public: char pad_00[0x840]; T5BBD40Status(char* a1, char* a2, char* a3, int a4, int a5); };
class T5BBD40Cfg { public: char pad_00[0x1610]; char* field_1610; };
class T5BBD40Slots { public: void M_4321B0(); };
class T5BBD40Msg { public: void AddChat_44EC60(int a1); };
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

// ---- from Source/sim/C_cluster_5B4530.cpp
#include "C_cluster_5B4530.hpp"

#include "sim/S5BSetBulk.hpp"

// ---- from Source/sim/C_cluster_5B4540.cpp
#include "C_cluster_5B4540.hpp"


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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#pragma intrinsic(memset)
MATCH_FUNC(0x5B0EC0)
CvApp_5B0EC0::CvApp_5B0EC0(void* parent, int flag) : CvAppBase(parent, 0)
{
    TRIBE_Game* self = (TRIBE_Game*)this;
    int i;
#ifdef MATCHED_NATIVE
    ++g_cvt_ctor5b_hits;
#endif
    CV_I32(0x1460) = 0;
    CV_I32(0x1464) = -1;
    CV_I32(0x1468) = 0;
    CV_I32(0x146c) = 0;
    CV_I32(0x1470) = 0;
    CV_I32(0x1474) = 0;
    CV_I32(0x1478) = 0;
    CV_I32(0x147c) = 0;
    CV_I32(0x1480) = 0;
    CV_I32(0x1484) = 0;
    CV_I32(0x1488) = 0;
    CV_I32(0x148c) = 0;
    CV_I32(0x1494) = 0;
    CV_I32(0x1498) = 0;
    CV_I32(0x149c) = 0;
    CV_I32(0x1c54) = 0;
    CV_I32(0x1c8c) = 0;
    CV_I32(0x1c90) = 0;
    *(unsigned int*)this = 0x62c1e0;
    g_64d4c0 = 1;
    CV_I32(0x200) = 1;
    CV_I32(0x204) = 0;
    CV_U8(0x1254) = 0;
    CV_I32(0x10a4) = 0;
    CV_U8(0x14a0) = 0;
    CV_U8(0x15a4) = 0;
    CV_U8(0x16a8) = 0;
    CV_U8(0x17b0) = 0;
    CV_U8(0x18b4) = 0;
    CV_I32(0x17ac) = 0;
    CV_U8(0x19b8) = 0;
    CV_U8(0x1358) = 0;
    g_75ff18 = 0;
    g_6645b0 = 0;
    g_6645b4 = 0;
    g_75ff35 = 0;
    g_75fddc = 0;
    g_75fdd8 = 0;
    g_75fdd4 = 0;
    g_75fdd0 = 0;
    CV_I32(0x1c58) = 0;
    CV_I32(0x11c0) = 0;
    CV_I32(0x11c4) = 0;
    CV_I32(0x11c8) = 0;
    CV_I32(0x11cc) = 0;
    CV_I32(0x11d4) = 2;
    self->M_5BAD80(1);
    self->M_5BAEC0(2);
    self->SetInt_5BAD60(0);
    self->M_5BAEE0(g_str_empty_662BE0);
    self->SetInt_5BAF20(1);
    self->SetInt_5BAF40(1);
    self->Set_5BAF70(1, 1);
    self->SetByte_5BB170(1);
    self->SetByte_5BB180(0);
    self->SetByte_5BB190(0);
    self->SetByte_5BB1A0(0);
    self->SetInt_5BB1B0(0);
    self->SetInt_5BB1C0(0);
    self->SetByte_5BB1D0(0);
    self->SetByte_5BB1E0(0);
    self->SetByte_5BB1F0(0);
    self->SetByte_5BB200(0x4b);
    self->SetByte_5BB210(0);
    self->SetInt_5BB220(-1);
    CV_I32(0x1458) = 0;
    CV_U8(0x145c) = 0;
    CV_U8(0x145d) = 0;
    for (i = 0; i < 9; i++)
    {
        self->SetByte_5BAFA0(i, 1);
        self->SetInt_5BAFD0(i, i);
        self->Set_5BB000(i, 1);
        self->SetByte2_5BB040(i, 0);
        self->SetRecord_5BB080(i, 0);
        g_75fe04[i] = 0;
        g_75fdf8[i] = 0;
        g_75fdec[i] = 0;
        g_75fde0[i] = 0;
    }
    for (i = 0; i < 9; i++)
        CV_I32(0x1ab8 + i * 4) = 0;
    self->Set9B3_421B90(4);
    self->Clear_5BC460();
    if (flag != 0 && !self->SetupGame_5B17D0() && CV_I32(0x60) == 0)
        CV_I32(0x60) = 1;
#ifdef MATCHED_NATIVE
    // Host replica of the five vtable slots WinMain dispatches (see above).
    static void* s_vt62[87];
    static int s_vt62_ready;
    if (!s_vt62_ready)
    {
        int k;
        for (k = 0; k < 87; ++k)
            s_vt62[k] = (void*)vt62_trap;
        s_vt62[0] = (void*)vt62_slot00;
        s_vt62[1] = (void*)vt62_slot04;
        s_vt62[2] = (void*)vt62_slot50;
        s_vt62[6] = (void*)vt62_slot18;
        s_vt62[9] = (void*)vt62_slot24;
        s_vt62[10] = (void*)vt62_slot28;
        s_vt62[52] = (void*)vt62_slot52;
        s_vt62_ready = 1;
    }
    *(void**)this = s_vt62;
#endif
}
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#pragma function(memset)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#pragma intrinsic(memset)
MATCH_FUNC(0x5B1170)
TRIBE_Game* TRIBE_Game::D_5B1170(int flags)
{
    ((Td5b1190*)this)->Other_5b1190();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#pragma function(memset)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#pragma intrinsic(memset)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B1190)
CvApp_5B1190::~CvApp_5B1190()
{
    TRIBE_Game* self = (TRIBE_Game*)this;
    self->field_1C54 = 0;
    ((S4BDF50*)self->registry_1D4)->WriteInt_4BDF50(1, (int)"Advanced Buttons", self->field_1C8C ? 1 : 2);
    ((S4BDF50*)self->registry_1D4)->WriteInt_4BDF50(1, (int)"One Click Garrisoning", self->field_1C90 ? 1 : 2);
    self->gameMode_1D8 = 0;
    if (self->field_204) {
        if (IsWindow((void*)self->field_204))
            DestroyWindow((void*)self->field_204);
        self->field_204 = 0;
    }
    if (g_75fdd0) {
        DestroyWindow((void*)g_75fdd0);
        g_75fdd0 = 0;
    }
    self->UnregisterPanels_5B1560(1);
    g_panel_system_66ea48.DestroyPanel_49F960("Video Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("PlayerName Dialog");
    g_panel_system_66ea48.DestroyPanel_49F960("Address List Dialog");
    g_panel_system_66ea48.DestroyPanel_49F960("Restore Games Dialog");
    g_panel_system_66ea48.DestroyPanel_49F960("Combat Comparison Run Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Create Dialog");
    g_panel_system_66ea48.DestroyPanel_49F960("Credits Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Campaign Editor Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Game Setup Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Game Settings Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Select Scenario Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Campaign Selection Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Campaign Game Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Load Saved Game Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Load Multiplayer Saved Game Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Multiplayer Save Game Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("MP Startup Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("MP Setup Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Main Error Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Connecting Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Join Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Main Menu");
    g_panel_system_66ea48.DestroyPanel_49F960("Player Select");
    g_panel_system_66ea48.DestroyPanel_49F960("Options");
    g_panel_system_66ea48.DestroyPanel_49F960("Save Game Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("End Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Scenario Editor Menu");
    g_panel_system_66ea48.DestroyPanel_49F960("Scenario Editor Open");
    g_panel_system_66ea48.DestroyPanel_49F960("Scenario Editor Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Single Player Menu");
    g_panel_system_66ea48.DestroyPanel_49F960("Combat Comparison Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Sprite Editor Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("New Name Dialog");
    g_panel_system_66ea48.DestroyPanel_49F960("Name Selection Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Status Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Temp Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("ScenarioEditorInfo");
    g_panel_system_66ea48.DestroyPanel_49F960("FeaturesInfo");
    g_panel_system_66ea48.DestroyPanel_49F960("QuotesInfo");
    g_panel_system_66ea48.DestroyPanel_49F960("Logo1Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Logo2Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Multimedia Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Custom Multimedia Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("History Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Game Mission Dialog");
    sub_4BE300("sounds.drs");
    sub_4BE300("graphics.drs");
    sub_4BE300("terrain.drs");
    sub_4BE300("interfac.drs");
    sub_4BE300("gamedata.drs");
    if (self->hotkeys_10A4)
        ((T5B1190Obj*)self->hotkeys_10A4)->Vt_00(1);
}
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#pragma function(memset)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#ifndef MATCHED_NATIVE
#define PANELS_5B1560 (&g_panel_system_66ea48)
#endif
#pragma intrinsic(memset)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B1560)
void TRIBE_Game::UnregisterPanels_5B1560(int a1)
{
    PANELS_5B1560->DestroyPanel_49F960("OKDialog");
    PANELS_5B1560->DestroyPanel_49F960("YesNoDialog");
    PANELS_5B1560->DestroyPanel_49F960("RestartDialog");
    PANELS_5B1560->DestroyPanel_49F960("QuitGameDialog");
    PANELS_5B1560->DestroyPanel_49F960("CloseProgramDialog");
    PANELS_5B1560->DestroyPanel_49F960("QuitAndLoadDialog");
    PANELS_5B1560->DestroyPanel_49F960("ResignDialog");
    PANELS_5B1560->DestroyPanel_49F960("Quit Dialog");
    PANELS_5B1560->DestroyPanel_49F960("New Dialog");
    PANELS_5B1560->DestroyPanel_49F960("Open Dialog");
    PANELS_5B1560->DestroyPanel_49F960("Load Dialog");
    PANELS_5B1560->DestroyPanel_49F960("NewSaveDialog");
    PANELS_5B1560->DestroyPanel_49F960("OpenSaveDialog");
    PANELS_5B1560->DestroyPanel_49F960("QuitSaveDialog");
    PANELS_5B1560->DestroyPanel_49F960("RestartReplayDialog");
    PANELS_5B1560->DestroyPanel_49F960("SessionCancelledOKDialog");
    PANELS_5B1560->DestroyPanel_49F960("Cancel Dialog");
    PANELS_5B1560->DestroyPanel_49F960("Help Dialog");
    PANELS_5B1560->DestroyPanel_49F960("About Dialog");
    PANELS_5B1560->DestroyPanel_49F960("Send Quick Message Dialog");
    PANELS_5B1560->DestroyPanel_49F960("Mission Dialog");
    PANELS_5B1560->DestroyPanel_49F960("Send Message Dialog");
    PANELS_5B1560->DestroyPanel_49F960("Vote System Dialog");
    PANELS_5B1560->DestroyPanel_49F960("Diplomacy Dialog");
    PANELS_5B1560->DestroyPanel_49F960("Menu Dialog");
    PANELS_5B1560->DestroyPanel_49F960("Objective Dialog");
    PANELS_5B1560->DestroyPanel_49F960("Object List Dialog");
    PANELS_5B1560->DestroyPanel_49F960("Save Game Screen");
    PANELS_5B1560->DestroyPanel_49F960("Load Saved Game Screen");
    PANELS_5B1560->DestroyPanel_49F960("Load Multiplayer Saved Game Screen");
    PANELS_5B1560->DestroyPanel_49F960("End Screen");
    PANELS_5B1560->DestroyPanel_49F960("Aftermath Screen");
    PANELS_5B1560->DestroyPanel_49F960("Achievements Screen");
    PANELS_5B1560->DestroyPanel_49F960("Multiplayer Wait Screen");
    PANELS_5B1560->DestroyPanel_49F960("Multiplayer Disconnect Screen");
    PANELS_5B1560->DestroyPanel_49F960("Multiplayer Save Game Screen");
    PANELS_5B1560->DestroyPanel_49F960("One Button Tech Tree Screen");
    if (a1 != 0)
    {
        PANELS_5B1560->DestroyPanel_49F960("Game Screen");
        PANELS_5B1560->DestroyPanel_49F960("Combat Comparison Run Screen");
        screen_game_149c = 0;
    }
}
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#undef PANELS_5B1560
#pragma function(memset)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#pragma intrinsic(memset)
// 0x5B17D0 — vtable 0x62C1E0 slot +0x74 (override of 0x41BC80): game-session
// bring-up. Five 0x4BE0F0 registry writes, the base 0x41BC80, a hidden
// CreateWindowExA child at +0x204, ICInfo('vidc','iv50'), two registry flags
// into +0x1C8C/+0x1C90, the 0x63 string check, the command-line strstr bail
// (status 4), then either the 0x422180 multiplayer path (0x51D140 / 0x42DBC0
// result: -1 -> 0x4F2390 dialog, 1 -> 0x4F4920/0x4F3460 screens) or the
// scenario/campaign/saved-game launch through 0x5B8260/0x5BA080/0x5B84F0.
// The catalog's 862 bytes stop mid-function; the whole 0x4F9-byte body matches.
// The [+0x1B0]->+0x15F0 load needs the inline getter (raw casts pick ecx).
MATCH_FUNC(0x5B17D0)
int TRIBE_Game::SetupGame_5B17D0()
{
    char info[0x238];                   // ICINFO filled by ICInfo('vidc','iv50')
    int i;
    int r;
#ifdef MATCHED_NATIVE
    ++g_cvt_5b17d0_hits;
    // ponytail: native boot keeps the pre-match path (0x41BC80 only); the full
    // body below faults on virtual calls through 32-bit guest vtables
    // (0x62C220). Drop this when those slots are native.
    if (CV_I32(0x60) != 0)
        return 0;
    return ((RGE_Base_Game*)(void*)this)->RGE_Base_Game::Setup_41BC80() ? 1 : 0;
#endif
    if (CV_I32(0x60) != 0)
        return 0;
    sub_4BE0F0(g_str_sounds_drs_65D43C, g_str_tribe_65D5D8, CV_CFG() + 0x1467, 1);
    sub_4BE0F0(g_str_graphics_drs_65D42C, g_str_tribe_65D5D8, CV_CFG() + 0x1467, 0);
    sub_4BE0F0(g_str_terrain_drs_65D420, g_str_tribe_65D5D8, CV_CFG() + 0x1467, 0);
    sub_4BE0F0(g_str_interfac_drs_65D410, g_str_tribe_65D5D8, CV_CFG() + 0x1467, 0);
    sub_4BE0F0(g_str_gamedata_drs_65D400, g_str_tribe_65D5D8, CV_CFG() + 0x1467, 0);
    if (!((RGE_Base_Game*)(void*)this)->RGE_Base_Game::Setup_41BC80())
        return 0;
    for (i = 0; i < 7; i++)
    {
        CV_U8(0x1c68 + i) = 0;
        CV_I32(0x1c70 + i * 4) = 0;
    }
    CV_I32(0x204) = g_61c398(0, g_str_static_65D5BC, g_str_inputdisabledwindow_65D5C4, 0x40000000,
                             0, 0, 1, 1, CV_I32(0x28), 0, *(int*)(CV_CFG() + 0x410), 0);
    g_75ff44 = ICInfo_5ECE38(0x63646976, 0x30357669, info);
    if (CV_REGCTX()->ReadInt_4BE080(1, (int)(size_t)g_str_advanced_buttons_65D570) == 1)
        CV_I32(0x1c8c) = 1;
    else
        CV_I32(0x1c8c) = 0;
    if (CV_REGCTX()->ReadInt_4BE080(1, (int)(size_t)g_str_one_click_garrisoning_65D558) == 1)
        CV_I32(0x1c90) = 1;
    else
        CV_I32(0x1c90) = 0;
    char* s = GetStringStatic_020(0x63);
    if (s != 0 && *s == '0')
        g_65d3e4 = 0;
    if (sub_5FCC80(CV_CFG() + 0x518, g_str_loaddb_65D5B4) != 0
        || sub_5FCC80(CV_CFG() + 0x518, g_str_loaddb_65D5AC) != 0)
    {
        TestLoadWorld_5B5740();
        CV_I32(0x60) = 4;
        return 0;
    }
    if (M_422180((int)(size_t)g_str_lobby_64D8E8))
    {
        new T51D140((int)(size_t)g_str_status_screen_64D90C, 0x4bf, (int)(size_t)g_str_scr1_6547AC, 0xc383, 0);
        g_panel_system_66ea48.SetCurrentPanel_49F770(g_str_status_screen_64D90C, 0);
        r = ((T42DBC0*)CV_PTR(0x1b0))->CheckLobbyLaunch_42DBC0();
        if (r == -1)
        {
            T4F2390* p = new T4F2390();
            if (p == 0 || p->field_dc != 0)
                return 0;
            ((S4FFE00*)p)->SetTextId_4FFE00(0x96a);
            g_panel_system_66ea48.SetCurrentPanel_49F770(g_str_main_error_screen_6547B4, 0);
            g_panel_system_66ea48.DestroyPanel_49F960(g_str_status_screen_64D90C);
        }
        else if (r != 1)
        {
            M_41F5F0();
            return 1;
        }
        else
        {
            CV_I32(0x1c58) = 1;
            CV_I32(0x1c5c) = g_61c3c8();
            if (((T1B0*)CV_PTR(0x1b0))->Get15F0()->field_17c == 1)
            {
                ((S4320E0*)(size_t)g_comm_handler_664520)->M_4320E0(0);
                Set9BF_421710(0);
                M_421AF0(1);
                T4F4920* scr = new T4F4920();
                if (g_664538 != 0)
                {
                    if (scr != 0)
                        scr->MessageBox_4A5D40(GetStringStatic_020(0x7df), 0, 400, 0xbe, 1);
                    g_664538 = 0;
                }
            }
            else
            {
                ((S4320E0*)(size_t)g_comm_handler_664520)->M_4320E0(1);
                Set9BF_421710(1);
                M_421AF0(1);
                T4F3460* scr = new T4F3460(0);
                if (g_664538 != 0)
                {
                    if (scr != 0)
                        scr->MessageBox_4A5D40(GetStringStatic_020(0x7df), 0, 400, 0xbe, 1);
                    g_664538 = 0;
                }
            }
        }
    }
    else
    {
        if (CV_U8(0x14a0) != 0)
        {
            if (!M_5B8260((char*)this + 0x14a0, 1))
            {
                if (!OpenEditor_5B50D0(0))
                    return 0;
                C_cluster_4A5CE0* w = (C_cluster_4A5CE0*)g_panel_system_66ea48.FindPanel_49F630(g_str_main_menu_652338);
                if (w != 0)
                    w->MessageBoxId_4A5CE0(0x961, 0, 0x1c2, 0x64, 1);
            }
        }
        else if (CV_U8(0x15a4) != 0)
        {
            if (!M_5BA080((char*)this + 0x15a4, 0))
            {
                if (!OpenEditor_5B50D0(0))
                    return 0;
                C_cluster_4A5CE0* w = (C_cluster_4A5CE0*)g_panel_system_66ea48.FindPanel_49F630(g_str_main_menu_652338);
                if (w != 0)
                    w->MessageBoxId_4A5CE0(0x961, 0, 0x1c2, 0x64, 1);
            }
        }
        else if (CV_U8(0x16a8) != 0)
        {
            if (!M_5B84F0((char*)this + 0x16a8, 0))
            {
                if (!OpenEditor_5B50D0(0))
                    return 0;
                C_cluster_4A5CE0* w = (C_cluster_4A5CE0*)g_panel_system_66ea48.FindPanel_49F630(g_str_main_menu_652338);
                if (w != 0)
                    w->MessageBoxId_4A5CE0(0x961, 0, 0x1c2, 0x64, 1);
            }
        }
        else if (*(int*)(CV_CFG() + 0x890) == 0)
            StartMovie_5B4590(0, g_str_mslogo_65D5A4);
        else if (!OpenEditor_5B50D0(0))
            return 0;
    }
    slot86_4378C0();
    M_5B1CD0();
    return 1;
}
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#pragma function(memset)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#pragma intrinsic(memset)
MATCH_FUNC(0x5B1CD0)
void TRIBE_Game::M_5B1CD0()
{
    if (hotkeys_10A4 != 0)
        ((T5B1CD0Field*)hotkeys_10A4)->Vt_00(1);
    hotkeys_10A4 = (SGNameTbl*)new C_539A60(0, 0);
}
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#pragma function(memset)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#pragma intrinsic(memset)
MATCH_FUNC(0x5B1D40)
int TRIBE_Game::CmdLine_5B1D40()
{
#ifdef MATCHED_NATIVE
    return ((RGE_Base_Game*)(void*)this)->RGE_Base_Game::ParseCommandLine_41D070();
#else
    char name[0x64];
    char buf[0x100];
    char num[0x100];
    char dec[0x200];
    sub_5FCB40(buf, CV_CFG() + 0x518, 0xff);
    buf[0xff] = 0;
    CharUpperA(buf);
    sub_41B700(buf, dec, 0x200);
    if (sub_5FCC80(dec, g_str_a_m_tamhx_j_1_am_jm_65D60C))
    {
        sub_5FCE14(name, g_str_c_c_c_d_c_c_65D5FC, 'c', ':', '\\', *(int*)g_str_l_661200, 'i', 'd');
        void* f = sub_5FCE01_fopen(name, g_str_w_64D5A8);
        if (f != 0)
        {
            sub_6001EB(10, f);
            sub_5FCD00(f);
        }
    }
    if (sub_5FCC80(buf, g_str_noterrainsound_65D5EC))
        g_75ff18 = 1;
    char* p = sub_5FCC80(dec, g_str_l_c_l_65D5E0);
    if (p != 0)
    {
        while (*p != '=')
            p++;
        p++;
        int i = 0;
        while (*p != ' ' && *p != 0)
        {
            num[i] = *p;
            i++;
            p++;
        }
        num[i] = 0;
        int v = sub_5FCFDC(num);
        if (v <= 25)
            v = 25;
        else if (v > 200)
            v = 200;
        SetByte_5BB200(v);
    }
    return ((RGE_Base_Game*)(void*)this)->RGE_Base_Game::ParseCommandLine_41D070();
#endif
}
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#pragma function(memset)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#pragma function(strcpy)
MATCH_FUNC(0x5B1EA0)
int __cdecl sub_5B1EA0()
{
    return sub_41DA70() != 0;
}
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#pragma intrinsic(strcpy)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#define SND_5B1EB0(slot, name, id) \
    { T5B1EB0Sound* p = new T5B1EB0Sound(((int)this->soundSystem_80), name, id); \
      ((int*)(size_t)sounds_8C)[slot] = (int)(size_t)p; }
#pragma function(strcpy)
MATCH_FUNC(0x5B1EB0)
int TRIBE_Game::LoadSounds_5B1EB0()
{
    soundCount_88 = 0x31;
    sounds_8C = (int)(size_t)sub_5F8FF0(0x31, 4);
    if (sounds_8C == 0)
        return 0;
    {
        int i = 0;
        for (; i < soundCount_88; i++)
            ((int*)(size_t)sounds_8C)[i] = 0;
    }
    SND_5B1EB0(0, "button1.wav", 0xc47c);
    SND_5B1EB0(1, "button2.wav", 0xc47d);
    SND_5B1EB0(28, "button3.wav", 0xc49b);
    SND_5B1EB0(29, "button4.wav", 0xc49c);
    SND_5B1EB0(30, "button5.wav", 0xc49d);
    SND_5B1EB0(31, "button6.wav", 0xc49e);
    SND_5B1EB0(32, "button7.wav", 0xc49f);
    SND_5B1EB0(33, "button8.wav", 0xc4a0);
    SND_5B1EB0(34, "button9.wav", 0xc4a1);
    SND_5B1EB0(35, "rollover.wav", 0xc4a2);
    SND_5B1EB0(2, "chatrcvd.wav", 0xc47e);
    SND_5B1EB0(3, "cantdo.wav", 0xc47f);
    SND_5B1EB0(4, "tribute.wav", 0xc480);
    SND_5B1EB0(5, "resdone.wav", 0xc481);
    SND_5B1EB0(6, "pkilled.wav", 0xc482);
    SND_5B1EB0(7, "pdropped.wav", 0xc483);
    SND_5B1EB0(8, "mstart.wav", 0xc484);
    SND_5B1EB0(9, "mdone.wav", 0xc485);
    SND_5B1EB0(10, "mkilled.wav", 0xc486);
    SND_5B1EB0(11, "artheld.wav", 0xc487);
    SND_5B1EB0(12, "artlost.wav", 0xc488);
    SND_5B1EB0(13, "convwarn.wav", 0xc489);
    SND_5B1EB0(14, "convdone.wav", 0xc48a);
    SND_5B1EB0(15, "atakwarn.wav", 0xc48b);
    SND_5B1EB0(16, "enemwarn.wav", 0xc48c);
    SND_5B1EB0(17, "flare.wav", 0xc48d);
    SND_5B1EB0(18, "needres.wav", 0xc48e);
    SND_5B1EB0(19, "housing.wav", 0xc492);
    SND_5B1EB0(20, "loosebld.wav", 0xc493);
    SND_5B1EB0(21, "takebld.wav", 0xc494);
    SND_5B1EB0(22, "archupg.wav", 0xc495);
    SND_5B1EB0(23, "fortupg.wav", 0xc496);
    SND_5B1EB0(24, "flaresnd.wav", 0xc497);
    SND_5B1EB0(25, "farmdied.wav", 0xc498);
    SND_5B1EB0(26, "gather.wav", 0xc499);
    SND_5B1EB0(27, "resdone2.wav", 0xc49a);
    SND_5B1EB0(36, "needhous.wav", 0xc4b2);
    SND_5B1EB0(37, "capsheep.wav", 0xc4b3);
    SND_5B1EB0(38, "capgaia.wav", 0xc4b4);
    SND_5B1EB0(39, "townbell.wav", 0xc4b5);
    SND_5B1EB0(40, "townrcal.wav", 0xc4b6);
    SND_5B1EB0(41, "buy.wav", 0xc4b8);
    SND_5B1EB0(42, "sell.wav", 0xc4b9);
    SND_5B1EB0(43, "gatel.wav", 0xc4ba);
    SND_5B1EB0(44, "gateu.wav", 0xc4bb);
    SND_5B1EB0(45, "objctive.wav", 0xc4bc);
    SND_5B1EB0(46, "puprelic.wav", 0xc4bd);
    SND_5B1EB0(47, "wolfwarn.wav", 0xc4be);
    SND_5B1EB0(48, "spies.wav", 0xc4bf);
    for (int i = 0; i < 3; i++)
    {
        C_cluster_5207B0** arr = (C_cluster_5207B0**)(size_t)sounds_8C;
        if (arr[i] != 0)
            arr[i]->M_5207B0(0, -1, 0);
    }
    return 1;
}
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#undef SND_5B1EB0
#pragma intrinsic(strcpy)

MATCH_FUNC(0x5B2C60)
RGE_Game_World* TRIBE_Game::NewWorld_5B2C60()
{
#ifndef MATCHED_NATIVE
    return (RGE_Game_World*)new C_World5C85D0;
#else
    return 0;
#endif
}

// 0x5B2CC0 — slot +0x10 override: base state set (0x41F610), then tell the
// +0x149C screen object the old and new +0x1DC state.
MATCH_FUNC(0x5B2CC0)
void TRIBE_Game::Set_5B2CC0(int a, int b)
{
    int old = field_1DC;
    Set_41F610(a, b);
    if (screen_game_149c != 0)
        ((T4DF8F0*)screen_game_149c)->SetMode_4DF1A0(old, field_1DC);
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B2D00)
void TRIBE_Game::SetViewPlayer_5B2D00(short player)
{
    if (world_41C == 0 || player >= world_41C->player_count_48)
        return;
    short old = world_41C->curr_player_94;
    SelectPlayer_41F630(player);
    int i;
    for (i = 0; i < 7; i++) {
        ((unsigned char*)this)[0x1c68 + i] = 0;
        ((int*)((char*)this + 0x1c70))[i] = 0;
    }
    T5B2D00Player* p = ((T5B2D00Player**)world_41C->players_4c)[player];
    if (p->list_78) {
        for (int j = 0; j < p->list_78->count_8; j++) {
            T5B2D00Unit* u = p->list_78->items_4[j];
            if (u->master_8->type_04 == 0x50) {
                int k;
                switch (u->id_1ee) {
                case 4: k = 0; break;
                case 32: k = 1; break;
                case 0: k = 2; break;
                case 1: k = 3; break;
                case 2: k = 4; break;
                case 3: k = 5; break;
                case 56: k = 6; break;
                default: continue;
                }
                ((unsigned char*)this)[0x1c68 + k]++;
                ((int*)((char*)this + 0x1c70))[k] = timeGetTime();
            }
        }
    }
    if (g_75fc5c) {
        for (i = 0; i < 7; i++) {
            if (((unsigned char*)this)[0x1c68 + i] > 0)
                g_75fc5c->SetRowFlag_5A72E0(i, 1);
            else
                g_75fc5c->SetRowFlag_5A72E0(i, 0);
        }
    }
    if (world_41C && screen_game_149c)
        ((T5B2D00Scr*)screen_game_149c)->SetPlayer_4DF230(old, world_41C->curr_player_94);
}
#endif

// 0x5B2EA0 / 0x5B2EE0 — copy a name into +0x17B0 / +0x18B4 (null = empty).
MATCH_FUNC(0x5B2EA0)
void TRIBE_Game::SetName_5B2EA0(char* s)
{
    if (s)
        strcpy(name_17B0, s);
    else
        name_17B0[0] = 0;
}

MATCH_FUNC(0x5B2EE0)
void TRIBE_Game::SetName_5B2EE0(char* s)
{
    if (s)
        strcpy(name_18B4, s);
    else
        name_18B4[0] = 0;
}

MATCH_FUNC(0x5B2F20)
char* TRIBE_Game::Text_5B2F20(int kind, int id, int a3, char* buf, int len)
{
    buf[0] = 0;
    switch (kind) {
    case 0x64:
        switch (id) {
        case 0x0: case 0xf: case 0x10: case 0x11:
            return GetString_41C920(0x10cd, buf, len);
        case 0x1:
            return GetString_41C920(0x10ce, buf, len);
        case 0x2:
            return GetString_41C920(0x10cf, buf, len);
        case 0x3:
            return GetString_41C920(0x10d0, buf, len);
        case 0x38:
            return GetString_41C920(0x10dd, buf, len);
        case 0x9:
            return GetString_41C920(0x10db, buf, len);
        case 0x4:
            return GetString_41C920(0x10de, buf, len);
        }
        break;
    case 0x65:
        switch (id) {
        case 0x1:
            return GetString_41C920(0x1069, buf, len);
        case 0x2:
            return GetString_41C920(0x106a, buf, len);
        case 0x3:
            return GetString_41C920(0x106b, buf, len);
        case 0x4:
            return GetString_41C920(0x106c, buf, len);
        }
        break;
    case 0x69:
        if (id >= 1 && id <= 0x12)
            GetString_41C920(id + 0x27f6, buf, len);
        else
            GetString_41C920(0x27f7, buf, len);
        break;
    case 0x66:
        switch (id) {
        case 0x1:
            return GetString_41C920(0x1005, buf, len);
        case 0x2:
            return GetString_41C920(0x1006, buf, len);
        case 0x3:
            return GetString_41C920(0x1007, buf, len);
        case 0x4:
            return GetString_41C920(0x1008, buf, len);
        case 0x5:
            return GetString_41C920(0x1009, buf, len);
        case 0x6:
            return GetString_41C920(0x100a, buf, len);
        case 0x7:
            return GetString_41C920(0x100b, buf, len);
        case 0x8:
            return GetString_41C920(0x100c, buf, len);
        case 0x9:
            return GetString_41C920(0x100d, buf, len);
        case 0xa:
            return GetString_41C920(0x100e, buf, len);
        case 0xb: case 0x89:
            return GetString_41C920(0x100f, buf, len);
        case 0xc:
            return GetString_41C920(0x1010, buf, len);
        case 0xd:
            return GetString_41C920(0x1011, buf, len);
        case 0xe:
            return GetString_41C920(0x1012, buf, len);
        case 0xf:
            return GetString_41C920(0x1013, buf, len);
        case 0x10:
            return GetString_41C920(0x1014, buf, len);
        case 0x11:
            return GetString_41C920(0x1015, buf, len);
        case 0x13:
            return GetString_41C920(0x1017, buf, len);
        case 0x14:
            return GetString_41C920(0x1018, buf, len);
        case 0x15:
            return GetString_41C920(0x9cad, buf, len);
        case 0x16:
            return GetString_41C920(0x101a, buf, len);
        case 0x17:
            return GetString_41C920(0x101b, buf, len);
        case 0x18:
            return GetString_41C920(0x1024, buf, len);
        case 0x1c:
            return GetString_41C920(0x101c, buf, len);
        case 0x1d:
            return GetString_41C920(0x101d, buf, len);
        case 0x1e:
            return GetString_41C920(0x101e, buf, len);
        case 0x1f:
            return GetString_41C920(0x101f, buf, len);
        case 0x96:
            return GetString_41C920(0x1034, buf, len);
        case 0x21:
            return GetString_41C920(0x1025, buf, len);
        case 0x22:
            return GetString_41C920(0x1026, buf, len);
        case 0x23:
            return GetString_41C920(0x1027, buf, len);
        case 0x24:
            return GetString_41C920(0x1028, buf, len);
        case 0x25:
            return GetString_41C920(0x1029, buf, len);
        case 0x26:
            return GetString_41C920(0x102a, buf, len);
        case 0x27:
            return GetString_41C920(0x102b, buf, len);
        case 0x28:
            return GetString_41C920(0x9c72, buf, len);
        case 0x29:
            return GetString_41C920(0x9c73, buf, len);
        case 0x2a:
            return GetString_41C920(0x9c74, buf, len);
        case 0x2b:
            return GetString_41C920(0x9c75, buf, len);
        case 0x32:
            return GetString_41C920(0x102c, buf, len);
        case 0x31:
            return GetString_41C920(0x102d, buf, len);
        case 0x30:
            return GetString_41C920(0x1033, buf, len);
        case 0x33:
            return GetString_41C920(0x1030, buf, len);
        case 0x34:
            return GetString_41C920(0x1032, buf, len);
        case 0x4f:
            return GetString_41C920(0x102f, buf, len);
        case 0x35:
            return GetString_41C920(0x9c40, buf, len);
        case 0x36:
            return GetString_41C920(0x9c41, buf, len);
        case 0x37:
            return GetString_41C920(0x9c42, buf, len);
        case 0x38:
            return GetString_41C920(0x9c43, buf, len);
        case 0x39:
            return GetString_41C920(0x9c44, buf, len);
        case 0x3a:
            return GetString_41C920(0x9c45, buf, len);
        case 0x3b:
            return GetString_41C920(0x9c46, buf, len);
        case 0x3c:
            return GetString_41C920(0x9c47, buf, len);
        case 0x47:
            return GetString_41C920(0x9c48, buf, len);
        case 0x48:
            return GetString_41C920(0x9c49, buf, len);
        case 0x49:
            return GetString_41C920(0x9c4a, buf, len);
        case 0x4a:
            return GetString_41C920(0x9c4b, buf, len);
        case 0x4b:
            return GetString_41C920(0x9c4c, buf, len);
        case 0x4c:
            return GetString_41C920(0x9c4d, buf, len);
        case 0x4d: case 0x4e:
            return GetString_41C920(0x9c4e, buf, len);
        case 0xab:
            return GetString_41C920(0x9c4f, buf, len);
        case 0x50:
            return GetString_41C920(0x9c50, buf, len);
        case 0x51:
            return GetString_41C920(0x9c51, buf, len);
        case 0x52:
            return GetString_41C920(0x9c52, buf, len);
        case 0x53:
            return GetString_41C920(0x9c53, buf, len);
        case 0x54:
            return GetString_41C920(0x9c54, buf, len);
        case 0x55:
            return GetString_41C920(0x9c55, buf, len);
        case 0x56:
            return GetString_41C920(0x9c56, buf, len);
        case 0x57:
            return GetString_41C920(0x9c57, buf, len);
        case 0x58:
            return GetString_41C920(0x9c58, buf, len);
        case 0x6e:
            return GetString_41C920(0x9c77, buf, len);
        case 0x6f:
            return GetString_41C920(0x9c78, buf, len);
        case 0x70:
            return GetString_41C920(0x9c79, buf, len);
        case 0x72:
            return GetString_41C920(0x9c7c, buf, len);
        case 0x73:
            return GetString_41C920(0x9c7d, buf, len);
        case 0x74:
            return GetString_41C920(0x9c7e, buf, len);
        case 0x75:
            return GetString_41C920(0x9c7f, buf, len);
        case 0x77:
            return GetString_41C920(0x9c81, buf, len);
        case 0x79:
            return GetString_41C920(0x9c82, buf, len);
        case 0x7a:
            return GetString_41C920(0x9c83, buf, len);
        case 0x7b:
            return GetString_41C920(0x9c84, buf, len);
        case 0x7c:
            return GetString_41C920(0x9c85, buf, len);
        case 0x7d:
            return GetString_41C920(0x9c86, buf, len);
        case 0x7e:
            return GetString_41C920(0x9c87, buf, len);
        case 0x7f:
            sub_5FCE14(buf, GetStringStatic_020(0x9c88), a3);
            break;
        case 0x80:
            sub_5FCE14(buf, GetStringStatic_020(0x9c89), a3);
            break;
        case 0x81:
            sub_5FCE14(buf, GetStringStatic_020(0x9c8a), a3);
            break;
        case 0x82:
            sub_5FCE14(buf, GetStringStatic_020(0x9c8b), a3);
            break;
        case 0x83:
            sub_5FCE14(buf, GetStringStatic_020(0x9c8c), a3);
            break;
        case 0x84:
            sub_5FCE14(buf, GetStringStatic_020(0x9c8d), a3);
            break;
        case 0x85:
            sub_5FCE14(buf, GetStringStatic_020(0x9c8e), a3);
            break;
        case 0x86:
            sub_5FCE14(buf, GetStringStatic_020(0x9c8f), a3);
            break;
        case 0x87:
            return GetString_41C920(0x9c90, buf, len);
        case 0x88:
            return GetString_41C920(0x9c91, buf, len);
        case 0x98:
            return GetString_41C920(0x1035, buf, len);
        case 0x99:
            return GetString_41C920(0x1036, buf, len);
        case 0x95:
            return GetString_41C920(0x9ca5, buf, len);
        case 0x9b:
            return GetString_41C920(0x9ca6, buf, len);
        case 0x9c:
            return GetString_41C920(0x9ca7, buf, len);
        case 0x9d:
            return GetString_41C920(0x9ca8, buf, len);
        case 0x9e:
            return GetString_41C920(0x9ca9, buf, len);
        case 0x9f:
            return GetString_41C920(0x9caa, buf, len);
        case 0xa0:
            return GetString_41C920(0x9cab, buf, len);
        case 0xa1:
            return GetString_41C920(0x9cac, buf, len);
        case 0xa2:
            return GetString_41C920(0x9cae, buf, len);
        case 0xa3:
            return GetString_41C920(0x9caf, buf, len);
        case 0xa4:
            return GetString_41C920(0x9cb0, buf, len);
        case 0xa6:
            return GetString_41C920(0x1020, buf, len);
        case 0xa7:
            return GetString_41C920(0x1022, buf, len);
        case 0x2f: case 0xa8:
            return GetString_41C920(0x1031, buf, len);
        case 0xa9:
            return GetString_41C920(0x1021, buf, len);
        case 0x12: case 0xaa:
            return GetString_41C920(0x1016, buf, len);
        }
        break;
    case 1:
        switch (id) {
        case 0x64: case 0x65: case 0x66:
            return GetString_41C920(0x961, buf, len);
        case 0x67:
            return GetString_41C920(0x962, buf, len);
        case 0x68:
            return GetString_41C920(0x963, buf, len);
        case 0x69:
            return GetString_41C920(0x964, buf, len);
        case 0x6a:
            return GetString_41C920(0x965, buf, len);
        default:
            return GetMessageText_41C970(kind, id, a3, buf, len);
        }
    case 0x67:
        switch (id) {
        case 1:
            switch (a3) {
            case 0x4:
                return GetString_41C920(0xbbd, buf, len);
            case 0x0:
                return GetString_41C920(0xbb9, buf, len);
            case 0x1:
                return GetString_41C920(0xbba, buf, len);
            case 0x2:
                return GetString_41C920(0xbbb, buf, len);
            case 0x3:
                return GetString_41C920(0xbbc, buf, len);
            case 0x38:
                return GetString_41C920(0xc0b, buf, len);
            case 0x20:
                return GetString_41C920(0xbe6, buf, len);
            }
            break;
        case 0x65:
            return GetString_41C920(0xbbe, buf, len);
        case 0x66:
            return GetString_41C920(0xbbf, buf, len);
        case 0x67:
            return GetString_41C920(0xbc0, buf, len);
        case 0x68:
            return GetString_41C920(0xbc1, buf, len);
        case 0x6a:
            return GetString_41C920(0xbca, buf, len);
        case 0x69:
            return GetString_41C920(0xbc3, buf, len);
        case 0x6e:
            return GetString_41C920(0xc16, buf, len);
        case 0x3e8:
            return GetString_41C920(0xbc2, buf, len);
        }
        break;
    case 0x68:
        switch (id) {
        case 0x2:
            return GetString_41C920(0x10d1, buf, len);
        case 0x3:
            return GetString_41C920(0x10d2, buf, len);
        case 0x4:
            return GetString_41C920(0x10d3, buf, len);
        case 0x1:
            return GetString_41C920(0x10d4, buf, len);
        case 0x5:
            return GetString_41C920(0x10d5, buf, len);
        case 0x6:
            return GetString_41C920(0x10d6, buf, len);
        case 0x7:
            return GetString_41C920(0x10d7, buf, len);
        case 0x8:
            return GetString_41C920(0x10d8, buf, len);
        case 0x9:
            return GetString_41C920(0x10d9, buf, len);
        case 0xa:
            return GetString_41C920(0x10da, buf, len);
        case 0xb:
            return GetString_41C920(0x10dc, buf, len);
        }
        break;
    default:
        return GetMessageText_41C970(kind, id, a3, buf, len);
    }
    buf[len - 1] = 0;
    return buf;
}

// 0x5B4240 / 0x5B4290 — slots +0x2C / +0x30: in game modes 4/5/6 the +0x149C
// screen object's +0x1064 / +0x1068, in mode 7 the scenario editor's
// +0x908 / +0x90C; else 0.
MATCH_FUNC(0x5B4240)
int TRIBE_Game::Get_5B4240()
{
    int mode = gameMode_1D8;
    if (mode == 4 || mode == 6 || mode == 5) {
        if (screen_game_149c != 0)
            return ((T4DF8F0*)screen_game_149c)->field_1064;
    }
    if (mode == 7) {
        char* p = (char*)g_panel_system_66ea48.FindPanel_49F630("Scenario Editor");
        if (p != 0)
            return *(int*)(p + 0x908);
    }
    return 0;
}

MATCH_FUNC(0x5B4290)
int TRIBE_Game::Get_5B4290()
{
    int mode = gameMode_1D8;
    if (mode == 4 || mode == 6 || mode == 5) {
        if (screen_game_149c != 0)
            return ((T4DF8F0*)screen_game_149c)->field_1068;
    }
    if (mode == 7) {
        char* p = (char*)g_panel_system_66ea48.FindPanel_49F630("Scenario Editor");
        if (p != 0)
            return *(int*)(p + 0x90c);
    }
    return 0;
}

MATCH_FUNC(0x5B42E0)
char* TRIBE_Game::Get_5B42E0()
{
    return this->name_17B0;
}

MATCH_FUNC(0x5B42F0)
void* TRIBE_Game::New_5B42F0(int a1)
{
#ifndef MATCHED_NATIVE
    return new C_New5C09E0(a1);
#else
    return 0;
#endif
}

MATCH_FUNC(0x5B4350)
void* TRIBE_Game::New_5B4350(int a1)
{
#ifndef MATCHED_NATIVE
    return new C_New5C0950(a1);
#else
    return 0;
#endif
}

MATCH_FUNC(0x5B43B0)
void* TRIBE_Game::New_5B43B0(int a1)
{
#ifndef MATCHED_NATIVE
    return new C_New5C0BB0(a1, 0);
#else
    return 0;
#endif
}

MATCH_FUNC(0x5B4420)
void TRIBE_Game::M_5B4420(char* text, char* name, int a3, int a4)
{
    T5B4420Screen* s = (T5B4420Screen*)g_panel_system_66ea48.FindPanel_49F630("Status Screen");
    if (s) {
        s->Set_51D400(text, a4);
        M_41F8A0();
    } else {
        new T5B4420Screen("Status Screen", text, "scr2", 0xc384, a4);
    }
    g_panel_system_66ea48.SetCurrentPanel_49F770("Status Screen", 0);
}

// 0x5B44D0 — load string id into a 256-byte buffer (slot +0x24), pass on to 0x5B4420.
MATCH_FUNC(0x5B44D0)
void TRIBE_Game::M_5B44D0(int id, char* name, int a3, int a4)
{
    char buf[0x100];
    GetString_41C920(id, buf, 0x100);
    M_5B4420(buf, name, a3, a4);
}

MATCH_FUNC(0x5B4520)
void __cdecl sub_5B4520()
{
    g_panel_system_66ea48.ReturnFromPanel_49F7C0(1);
}

MATCH_FUNC(0x5B4530)
void C_cluster_5B4530::SetInt_5B4530(int v)
{
    this->field_1458 = v;
}

MATCH_FUNC(0x5B4540)
int C_cluster_5B4540::Get_5B4540()
{
    return this->field_1458;
}

MATCH_FUNC(0x5B4550)
void C_cluster_5B4530::SetByte_5B4550(unsigned char v)
{
    this->field_145C = v;
}

MATCH_FUNC(0x5B4560)
unsigned char TRIBE_Game::Get_5B4560()
{
    return this->f_145c;
}

MATCH_FUNC(0x5B4570)
void S5BSetBulk::SetByte_5B4570(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x145d) = v;
}

MATCH_FUNC(0x5B4580)
unsigned char TRIBE_Game::Get_5B4580()
{
    return this->f_145d;
}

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#ifndef MATCHED_NATIVE
#define PANELS_5B4590 (&g_panel_system_66ea48)
#endif
#ifndef MATCHED_NATIVE
#define VIEW_5B4590 (((T5B4590View *)this->drawSystem_68))
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B4590)
int TRIBE_Game::StartMovie_5B4590(int id, char* name)
{
    TRect rc;
    char path[260];
    if (videoWnd_1460 != 0)
    {
        char buf[100];
        SendMessageA(videoWnd_1460, 0x46a, 100, (int)buf);
        if (buf[0] != 0 && strcmp(buf, "stopped") != 0)
            SendMessageA(videoWnd_1460, 0x808, 0, 0);
        SendMessageA(videoWnd_1460, 0x10, 0, 0);
        videoWnd_1460 = 0;
    }
    if (Get_5B4540() != 0)
    {
        SetGameMode_00C(2);
        if (g_75ff3c == 0)
        {
            int a = Get_5B4560();
            int b = Get_5B4580();
            int custom = 0;
            if (Get_5BCA00() == 3)
            {
                if (a == 8 && b == 1 && g_75ff40 == 0)
                {
                    g_75ff3c = (T5B4B10Obj*)new T5B4590Media("intro");
                    custom = 1;
                }
                else
                    g_75ff3c = (T5B4B10Obj*)new T5B4590Media(a, b, 1);
            }
            else if (CurrentPlayer_41F840()->field_a2 == 1)
                g_75ff3c = (T5B4B10Obj*)new T5B4590Media(a, b, 0);
            if (g_75ff3c != 0)
            {
                if (((S50GetBulk*)g_75ff3c)->Get_501950() != 0)
                    goto fail;
                if (custom)
                {
                    PANELS_5B4590->SetCurrentPanel_49F770("Custom Multimedia Screen", 0);
                    return 1;
                }
                PANELS_5B4590->SetCurrentPanel_49F770("Multimedia Screen", 0);
                return 1;
            }
        }
    }
    CV_I32(0x1464) = id;
    if (field_9AA == 1 || name == 0 || *name == 0)
        goto fail;
    sub_5FCE14(path, "%s%s.avi", CV_CFG() + 0x1671, name);
    if (sub_5FDCD4(path, 0, 0x100) == -1)
    {
        char* cd = ((T5B4590Reg*)CV_REGCTX())->M_4BE010(0, "CDPath");
        if (cd == 0)
            goto fail;
        sub_5FCE14(path, "%sgame\\avi\\%s.avi", cd, name);
        if (sub_5FDCD4(path, 0, 0x100) == -1)
            goto fail;
    }
    if (g_75ff44 == 0)
        goto fail;
    if (CV_I32(0x1474) == 0 && StartVideo_5BC550() == 0)
        goto fail;
    videoWnd_1460 = MCIWndCreate_5ECE3E(hwnd_28, *(int*)(CV_CFG() + 0x410), 0x50001f0a, path);
    if (videoWnd_1460 == 0)
        goto fail;
    CV_I32(0x1468) = GetWindowLongA(videoWnd_1460, -4);
    SetWindowLongA(videoWnd_1460, -4, (long)WndProc_5B4AE0);
    if (CV_I32(0x1480) == 0)
        VIEW_5B4590->SetPalette_45F5C0(SendMessageA(videoWnd_1460, 0x47e, 0, 0));
    if (*(int*)(CV_CFG() + 0x894) == 1)
    {
        T5B4590Desc desc;
        desc.dwSize = 0x6c;
        ((T5B4590DD*)drawArea_6C)->prim_00->surf_1c->GetSurfaceDesc(&desc);
        GetClientRect(videoWnd_1460, &rc);
        if (CV_I32(0x1478) != 0)
        {
            rc.right *= 2;
            rc.bottom *= 2;
        }
        MoveWindow(videoWnd_1460, (desc.dwWidth >> 1) - rc.right / 2,
                   (desc.dwHeight >> 1) - rc.bottom / 2, rc.right, rc.bottom, 0);
    }
    else
    {
        GetClientRect(videoWnd_1460, &rc);
        if (CV_I32(0x1478) != 0)
        {
            rc.right *= 2;
            rc.bottom *= 2;
        }
        MoveWindow(videoWnd_1460, *(int*)(CV_CFG() + 0x8e4) / 2 - rc.right / 2,
                   *(int*)(CV_CFG() + 0x8e8) / 2 - rc.bottom / 2, rc.right, rc.bottom, 0);
    }
    Mark_422420();
    InvalidateRect(hwnd_28, 0, 1);
    SendMessageA(hwnd_28, 0xf, 0, 0);
    VIEW_5B4590->Clear_45E8F0();
    field_146c = 0;
    pollStamp_1470 = timeGetTime();
    SendMessageA(videoWnd_1460, 0x806, 0, 0);
    Hook_421EC0();
    SetCursor(0);
    SetClassLongA(hwnd_28, -12, 0);
    return 1;
fail:
    Hook_5B4B10(1);
    return 0;
}
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#undef PANELS_5B4590
#undef VIEW_5B4590
#pragma intrinsic(strcpy)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
// 0x5B4AE0 — the MCI video window's subclass proc: forward to the game
// object's 0x5BC480.
MATCH_FUNC(0x5B4AE0)
extern "C" long __stdcall WndProc_5B4AE0(void* hwnd, unsigned msg, unsigned wp, long lp)
{
    return g_game_6645c4->VideoWndProc_5BC480(hwnd, msg, wp, lp);
}
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#pragma intrinsic(strcpy)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#ifndef MATCHED_NATIVE
#define PANELS_5B4B10 (&g_panel_system_66ea48)
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B4B10)
void TRIBE_Game::Hook_5B4B10(int a1)
{
    char buf[100];
    int prev = CV_I32(0x1464);
    CV_I32(0x1464) = -1;
    if (videoWnd_1460 != 0)
    {
        SendMessageA(videoWnd_1460, 0x46a, 100, (int)buf);
        if (buf[0] != 0 && strcmp(buf, "stopped") != 0)
            SendMessageA(videoWnd_1460, 0x808, 0, 0);
        SendMessageA(videoWnd_1460, 0x10, 0, 0);
        videoWnd_1460 = 0;
        (((T5B4B10View *)this->drawSystem_68))->Clear_45E8F0();
        (((T5B4B10View *)this->drawSystem_68))->SetPalette_45F5C0(CV_I32(0x34));
        Mark_422420();
        InvalidateRect(hwnd_28, 0, 1);
        SendMessageA(hwnd_28, 0xf, 0, 0);
        (((T5B4B10View *)this->drawSystem_68))->Clear_45E8F0();
    }
    if (Get_5B4540() != 0)
    {
        if (g_75ff3c != 0)
        {
            PANELS_5B4B10->SetCurrentPanel_49F770("Blank Screen", 0);
            delete g_75ff3c;
            g_75ff3c = 0;
        }
        if (Get_5B4560() == 8 && Get_5B4580() == 1 && g_75ff40 == 0)
        {
            g_75ff40 = 1;
            StartMovie_5B4590(3, g_str_empty_662BE0);
            return;
        }
        if (Get_5BCA00() == 4)
        {
            if (world_41C != 0 && Get_5B4560() != 8)
            {
                PANELS_5B4B10->SetCurrentPanel_49F770("Blank Screen", 0);
                M_421F40();
                UnregisterPanels_5B1560(0);
                if (new T4CFC10(M_5BC350(2)) == 0)
                {
                    GameOver_5B5360();
                    return;
                }
                PANELS_5B4B10->SetCurrentPanel_49F770("Achievements Screen", 0);
                return;
            }
            GameOver_5B5360();
            return;
        }
        M_5B9430();
        return;
    }
    switch (prev)
    {
    case 0:
        if ((char)a1)
        {
            StartMovie_5B4590(1, "eslogo");
            return;
        }
        if (OpenEditor_5B50D0(0) == 0)
        {
            M_41F5F0();
            return;
        }
        break;
    case 1:
        if ((char)a1)
        {
            StartMovie_5B4590(10, "age2");
            return;
        }
        if (OpenEditor_5B50D0(0) == 0)
        {
            M_41F5F0();
            return;
        }
        break;
    case 10:
        if (CV_I32(0x1474) != 0)
            EndVideo_5BC7C0();
    case 2:
    case 5:
        if (OpenEditor_5B50D0(0) == 0)
        {
            M_41F5F0();
            return;
        }
        break;
    case 3:
    {
        if (CV_I32(0x1474) != 0)
            EndVideo_5BC7C0();
        T5B4B10Scen* scen = ((T5B4B10Scen*)world_41C->obj_6c);
        char* name = scen->M_4CE690();
        if (name == 0 || *name == 0 || Get9AA_4217C0() != 0 || Get928_421760() == 0)
        {
            M_5B9430();
            break;
        }
        new T51E060(name, 0, ((T5B4B10Scen*)world_41C->obj_6c)->field_19f0);
        PANELS_5B4B10->SetCurrentPanel_49F770("Mission Dialog", 0);
        break;
    }
    case 4:
    {
        if (CV_I32(0x1474) != 0)
            EndVideo_5BC7C0();
        if (world_41C == 0)
            break;
        PANELS_5B4B10->SetCurrentPanel_49F770("Blank Screen", 0);
        M_421F40();
        UnregisterPanels_5B1560(0);
        T4CFC10* scr = new T4CFC10(M_5BC350(2));
        if (scr == 0)
        {
            GameOver_5B5360();
            return;
        }
        if (Get_5B4540() == 0 && Get928_421760() != 0)
        {
            char* n;
            if (CurrentPlayer_41F840()->field_a2 == 1)
                n = ((T5B4B10Scen*)world_41C->obj_6c)->GetStr_4CFA00(2);
            else
                n = ((T5B4B10Scen*)world_41C->obj_6c)->GetStr_4CFA00(3);
            if (n != 0 && *n != 0 && new T4D3C60() != 0)
            {
                PANELS_5B4B10->SetCurrentPanel_49F770("Aftermath Screen", 0);
                scr->PlayMusic_4D3970();
                return;
            }
        }
        PANELS_5B4B10->SetCurrentPanel_49F770("Achievements Screen", 0);
        break;
    }
    case 6:
        if (CV_I32(0x1474) != 0)
            EndVideo_5BC7C0();
        if (world_41C != 0)
        {
            new T4E91A0(0, 0, 0, 0);
            PANELS_5B4B10->SetCurrentPanel_49F770("Game Mission Dialog", 0);
        }
        else
        {
            new T4E91A0(0, 0, 0, 0);
            PANELS_5B4B10->SetCurrentPanel_49F770("Game Mission Dialog", 0);
        }
        break;
    case 8:
    case 9:
        if (CV_I32(0x1474) != 0)
            EndVideo_5BC7C0();
        PANELS_5B4B10->SetCurrentPanel_49F770("Campaign Game Screen", 0);
        break;
    }
}
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#undef PANELS_5B4B10
#pragma intrinsic(strcpy)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#ifndef MATCHED_NATIVE
#define PANELS_5B50D0 (&g_panel_system_66ea48)
#endif
#ifndef MATCHED_NATIVE
#define PANELREM_5B50D0 (&g_panel_system_66ea48)
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B50D0)
int TRIBE_Game::OpenEditor_5B50D0(int a1)
{
    T5B50D0Screen* s;
    if (CV_I32(0x1474) != 0)
        EndVideo_5BC7C0();
    PANELS_5B50D0->SetCurrentPanel_49F770("Blank Screen", 0);
    UnregisterPanels_5B1560(1);
    PANELREM_5B50D0->DestroyPanel_49F960("Scenario Editor Menu");
    PANELREM_5B50D0->DestroyPanel_49F960("Scenario Editor Open");
    PANELREM_5B50D0->DestroyPanel_49F960("Save Game Screen");
    PANELREM_5B50D0->DestroyPanel_49F960("Scenario Editor Screen");
    M_421F40();
    if (a1 == 1)
        s = new T5B50D0Menu();
    else if (a1 == 2)
    {
        if (Get_5BCA00() == 1)
            s = new T5B50D0Open();
        else if (Get_5BCA00() == 3)
            s = new T5B50D0List("King Scenarios", 0, 0, 0);
        else
            s = new T5B50D0Save();
    }
    else if (a1 == 4)
        s = new T5B50D0List("King Scenarios", 0, 0, 0);
    else if (a1 == 3)
        s = new T5B50D0Open();
    else
        s = new T5B50D0Menu();
    if (s == 0)
        return 0;
    if (s->field_dc != 0)
    {
        delete s;
        return 0;
    }
    PANELS_5B50D0->SetCurrentPanel_49F770(s->M_4A2060(), 0);
    SetGameMode_00C(2);
    if (g_664538 != 0)
    {
        s->MessageBox_4A5D40(GetStringStatic_020(0x7df), 0, 400, 0xbe, 1);
        g_664538 = 0;
    }
    return 1;
}
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#undef PANELS_5B50D0
#undef PANELREM_5B50D0
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B5360)
void TRIBE_Game::GameOver_5B5360()
{
    char buf[260];
    char** names;
    int cur;
    char won = 0;
    char last = 0;
    LeaveSession_5BC8A0();
    gameMode_1D8 = 0;
    for (int i = 0; i < 8; i++)
        SetRecord_5BB080(i, 0);
    if (Get9A9_4217B0() == 1 && world_41C != 0 && world_41C->field_c4 > -1
        && ((T5B5360Prof*)playerProfile_1C)->M_464D90(world_41C->field_c8)
        && playerProfile_1C->SelectCampaign_464DB0(world_41C->field_c4)) {
        won = 1;
        if (CurrentPlayer_41F840() != 0 && CurrentPlayer_41F840()->field_a2 == 1) {
            int n = ((T5B5360Prof*)playerProfile_1C)->ScenarioNames_464F00(&names, &cur);
            for (int j = 0; j < n; j++)
                sub_5F90B0(names[j]);
            sub_5F90B0(names);
            if (cur == n - 1)
                last = 1;
        }
    }
    if (world_41C != 0)
        world_41C->Shutdown_0cc();
    if (Get9A9_4217B0() == 1) {
        if (won) {
            if (Get_5B4540() != 0) {
                if (last) {
                    if (OpenEditor_5B50D0(3) == 0) {
                        M_41F5F0();
                        return;
                    }
                } else {
                    if (OpenEditor_5B50D0(4) == 0) {
                        M_41F5F0();
                        return;
                    }
                }
            } else {
                if (OpenEditor_5B50D0(2) == 0) {
                    M_41F5F0();
                    return;
                }
            }
        } else {
            char* next = (char*)this + 0x1254;
            if (*next != 0) {
                UnregisterPanels_5B1560(0);
                screen_game_149c = 0;
                g_panel_system_66ea48.DestroyPanel_49F960("Game Screen");
                ((Fn5B5360Sprintf)sub_5FCE14)(buf, "%s.scn", next);
                *next = 0;
                if (M_5BA080(buf, 0)) {
                    *next = 0;
                    return;
                }
                if (OpenEditor_5B50D0(1) == 0) {
                    M_41F5F0();
                    return;
                }
            } else {
                if (OpenEditor_5B50D0(1) == 0) {
                    M_41F5F0();
                    return;
                }
            }
        }
    } else {
        if (((T5B5360Comm*)comm_1B0)->M_42DBB0()) {
            M_41F5F0();
            return;
        }
        if (OpenEditor_5B50D0(1) == 0) {
            M_41F5F0();
            return;
        }
    }
cleanup:
    UnregisterPanels_5B1560(0);
    screen_game_149c = 0;
    g_panel_system_66ea48.DestroyPanel_49F960("Game Screen");
    *((char*)this + 0x1254) = 0;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B55A0)
void TRIBE_Game::Restart_5B55A0()
{
    char path[260];
    int ok;
    g_panel_system_66ea48.SetCurrentPanel_49F770("Blank Screen", 0);
    g_panel_system_66ea48.DestroyPanel_49F960("Status Screen");
    UnregisterPanels_5B1560(0);
    screen_game_149c = 0;
    g_panel_system_66ea48.DestroyPanel_49F960("Game Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Combat Comparison Run Screen");
    gameMode_1D8 = 0;
    world_41C->Shutdown_0cc();
    for (int i = 1; i < 9; i++)
        ((T5B5360Comm*)comm_1B0)->SetPlayerState_42D5B0(i, ((int*)((char*)this + 0x1abc))[i - 1]);
    if (Get9D8_421790()) {
        ((Fn5B5360Sprintf)sub_5FCE14)(path, "%s.gam", name_18B4);
        if (M_5B84F0(path, 0))
            return;
        ((Fn5B5360Sprintf)sub_5FCE14)(path, "%s.mgl", name_18B4);
        ok = M_5B84F0(path, 3);
    } else {
        int saved = 0;
        if (IsZero928_421770() == 1 && !Get9D4_421780()) {
            saved = *(int*)((char*)this + 0x44);
            *(int*)((char*)this + 0x44) = *(int*)((char*)this + 0x4c);
        }
        ok = StartGame_5B7BC0(1);
        if (IsZero928_421770() && !Get9D4_421780())
            *(int*)((char*)this + 0x44) = saved;
    }
    if (ok)
        return;
    if (!OpenEditor_5B50D0(1)) {
        M_41F5F0();
        return;
    }
    TEasy_Panel* p = (TEasy_Panel*)g_panel_system_66ea48.FindPanel_49F630("Main Menu");
    if (p)
        p->MessageBoxId_4A5CE0(0x961, 0, 0x1c2, 0x64, 1);
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B5740)
int TRIBE_Game::TestLoadWorld_5B5740()
{
    Hook_421E60();
    M_5B44D0(0x44d, 0, -1, 0);
    int ok = 0;
    if (world_41C) {
        world_41C->Destroy_0b4(1);
        world_41C = 0;
    }
    world_41C = slot50_NewWorld();
    if (world_41C) {
        if (world_41C->Load_0c0(progInfo_24->name_1f8, progInfo_24->str_0f3))
            ok = 1;
        if (world_41C)
            world_41C->Destroy_0b4(1);
        world_41C = 0;
    }
    M_5B4520();
    Hook_421EC0();
    return ok;
}
#endif

// 0x5B57F0 — create the game world (vtable +0xC8) if there is none and load
// it from the config dir (+0x24 +0x1F8); a failed load deletes it again.
MATCH_FUNC(0x5B57F0)
int TRIBE_Game::CreateWorld_5B57F0()
{
    if (world_41C == 0) {
        world_41C = slot50_NewWorld();
        if (world_41C == 0)
            return 0;
        if (!world_41C->Load_0c4(progInfo_24->name_1f8, soundSystem_80, comm_1B0)) {
            if (world_41C)
                world_41C->Destroy_0b4(1);
            world_41C = 0;
            return 0;
        }
    }
    return 1;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B5860)
int TRIBE_Game::Save_5B5860(char* name, int a2)
{
    char buf[260];
    int mode = gameMode_1D8;
    if (mode != 4 && mode != 6 && mode != 7 && mode != 5)
        return 0;
    Hook_421E60();
    M_5B44D0(0x453, 0, -1, 0);
    int old = GetB44_421730();
    SetB44_421720(0);
    int ok = (unsigned char)world_41C->Save_0f0(name, a2 != 0, 0);
    SetB44_421720(old);
    g_6539ac = 1;
    if (!ok) {
        M_5B4520();
        Hook_421EC0();
        return 0;
    }
    int i;
    for (i = 0; i < 260; i++) {
        char c = name[i];
        buf[i] = c;
        if (c == 0)
            break;
    }
    if (i > 3)
        buf[i - 4] = 0;
    SetName_5B2EA0(buf);
    if (Get9A9_4217B0() == 1 && field_B3C == 0)
        Hook_41F730(0, 0);
    g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
    g_panel_system_66ea48.DestroyPanel_49F960("Save Game Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Status Screen");
    Hook_421EC0();
    return 1;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B59C0)
int TRIBE_Game::Save_5B59C0(char* name)
{
    int mode = gameMode_1D8;
    if (mode != 4 && mode != 6 && mode != 7 && mode != 5)
        return 0;
    Hook_421E60();
    M_5B44D0(0x450, 0, -1, 0);
    for (int i = 1; i < world_41C->player_count_48; i++)
        ((S4CE590*)world_41C->obj_6c)->Set_4CE590(i - 1, 1);
    if (!world_41C->Save_0fc(name)) {
        Hook_421EC0();
        return 0;
    }
    if (Get9A9_4217B0() == 1)
        Hook_41F730(0, 0);
    g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
    g_panel_system_66ea48.DestroyPanel_49F960("Save Game Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Status Screen");
    Hook_421EC0();
    return 1;
}
#endif

#define U_5B5AB0(o) (*(unsigned long*)((char*)this + (o)))
MATCH_FUNC(0x5B5AB0)
void TRIBE_Game::TimingStats_5B5AB0()
{
#ifndef MATCHED_NATIVE
    static unsigned int s_t = timeGetTime();
    s_t = timeGetTime();
    unsigned long n = U_5B5AB0(0x534);
    if (n == 0)
        n = 1;
    if (g_75FF48 == 0)
        sub_5FCE14((char*)this + 0x19b8, g_str_t_u_f_u_avg_r_v_u_m_u_o_u_s_65D95C, U_5B5AB0(0x54c), U_5B5AB0(0x550),
            U_5B5AB0(0x618) / n, U_5B5AB0(0x638) / n, U_5B5AB0(0x7f8) / n, U_5B5AB0(0x5b8) / n,
            U_5B5AB0(0x578) / n, U_5B5AB0(0x718) / n, U_5B5AB0(0x6d8) / n, U_5B5AB0(0x698) / n,
            U_5B5AB0(0x738) / n, U_5B5AB0(0x758) / n, U_5B5AB0(0x6f8) / n, U_5B5AB0(0x5d8) / n,
            U_5B5AB0(0x778) / n);
    else
        sub_5FCE14((char*)this + 0x19b8, g_str_t_u_f_u_max_r_v_u_m_u_o_u_s_65D904, U_5B5AB0(0x54c), U_5B5AB0(0x550),
            U_5B5AB0(0x630), U_5B5AB0(0x650), U_5B5AB0(0x810), U_5B5AB0(0x5d0), U_5B5AB0(0x590),
            U_5B5AB0(0x730), U_5B5AB0(0x6f0), U_5B5AB0(0x6b0), U_5B5AB0(0x750), U_5B5AB0(0x770),
            U_5B5AB0(0x710), U_5B5AB0(0x5f0), U_5B5AB0(0x790));
    n = U_5B5AB0(0x538);
    if (n == 0)
        n = 1;
    sub_5FCE14(this->text_430, g_str_avg_view_time_u_count_u_65D8E4, U_5B5AB0(0x618) / n, U_5B5AB0(0x538));
#endif
}
#undef U_5B5AB0

MATCH_FUNC(0x5B5C50)
void TRIBE_Game::Wrap_5B5C50()
{
    if (this->screen_game_149c)
        (((T4DF8F0 *)this->screen_game_149c))->SetChatText_4DF8F0(
            this->text_430, (char*)this + 0x19b8);
}

MATCH_FUNC(0x5B5C70)
char* TRIBE_Game::Title_5B5C70(int i)
{
    if (world_41C != 0 && ((TRIBE_World*)world_41C)->obj_1f4 != 0)
        return GetStringStatic_020(((C_cluster_58F260*)((TRIBE_World*)world_41C)->obj_1f4)->M_58FF79((short)i));
    return 0;
}

MATCH_FUNC(0x5B5CB0)
char* TRIBE_Game::Name_5B5CB0(int i)
{
    if (world_41C != 0 && world_41C->curr_player_94 != 0) {
        RGE_Player* p = world_41C->players_4c[world_41C->curr_player_94];
        if (i < p->obj_count && i > -1 && ((T5B5CB0Entry**)p->masters_74) != 0)
            return GetStringStatic_020(((T5B5CB0Entry**)p->masters_74)[i]->name_c);
    }
    return 0;
}

#ifndef MATCHED_NATIVE
#define PL_5B5D00(i) (((T5B5D00Player**)world_41C->players_4c)[i])
#endif
#ifndef MATCHED_NATIVE
#define SCR_5B5D00 ((T5B5D00Scr*)screen_game_149c)
#endif
#ifndef MATCHED_NATIVE
#define COMM_5B5D00 ((T5B5D00Comm*)g_comm_handler_664520)
#endif
#ifndef MATCHED_NATIVE
#define LOG_5B5D00 ((TChatLog*)g_chat_log_664524)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B5D00)
void TRIBE_Game::Notify_5B5D00(int msg, int player, int a3, int a4, int a5)
{
    char fmt[0x100];
    char buf[0x100];
    T5B5D00Player* p;
    T5B5D00Player* cur;
    RGE_Static_Object* o;
    T5B5D00Map* m;
    int i;

    if (player == world_41C->curr_player_94 && screen_game_149c != 0)
        __asm nop
    switch (msg) {
    case 100:
        if ((a3 == 0x65 || a3 == 0x66 || a3 == 0x67) && screen_game_149c != 0) {
            if (player != world_41C->curr_player_94)
                PlaySound_4222C0(2, 0, 0);
            sub_5FCE14(buf, GetStringStatic_020(a3 + 0xb77), PL_5B5D00(player)->name_98);
            SCR_5B5D00->Sound_4DCB10(buf, 1);
        }
        if (player != world_41C->curr_player_94 || screen_game_149c == 0)
            break;
        if (a3 == 0x65 || a3 == 0x66 || a3 == 0x67)
            PlaySound_4222C0(5, 0, 0);
        else
            PlaySound_4222C0(0x1b, 0, 0);
        if (PL_5B5D00(world_41C->curr_player_94)->state_a2 != 2) {
            if (helpMode_B48) {
                sub_5FCE14(fmt, "%s", GetStringStatic_020(0x29125));
                sub_5FCE14(buf, fmt, Title_5B5C70(a3));
                LOG_5B5D00->AddLine_422A80(0, buf, -1, 1);
            }
            o = world_41C->GetObject_5EA420(a4);
            if (o && SCR_5B5D00->map_1068)
                SCR_5B5D00->map_1068->AddPing_5C3260(o, 1);
        }
        SCR_5B5D00->TrackSelected_4DF6B0();
        return;
    case 102:
    case 105:
        if (player != world_41C->curr_player_94 || screen_game_149c == 0)
            break;
        o = world_41C->GetObject_5EA420(a4);
        if (o && o->master_08->cls_16 != 0x32 && o->master_08->cls_16 != 0x1b
            && PL_5B5D00(world_41C->curr_player_94)->state_a2 != 2) {
            if (msg == 0x69) {
                if (helpMode_B48) {
                    if (o->master_08->id_10 == 0x165) {
                        sub_5FCE14(fmt, "%s", GetStringStatic_020(0x2912a));
                        LOG_5B5D00->AddLine_422A80(0, fmt, -1, 1);
                    } else if (o->master_08->id_10 == 0x116) {
                        sub_5FCE14(fmt, "%s", GetStringStatic_020(0x2912b));
                        LOG_5B5D00->AddLine_422A80(0, fmt, -1, 1);
                    } else {
                        sub_5FCE14(fmt, "%s", GetStringStatic_020(0x29126));
                        sub_5FCE14(buf, fmt, Name_5B5CB0(a3));
                        LOG_5B5D00->AddLine_422A80(0, buf, -1, 1);
                    }
                }
            } else if (msg == 0x66 && helpMode_B48) {
                sub_5FCE14(fmt, "%s", GetStringStatic_020(0x29127));
                sub_5FCE14(buf, fmt, Name_5B5CB0(a3));
                LOG_5B5D00->AddLine_422A80(0, buf, -1, 1);
            }
            if (SCR_5B5D00->map_1068)
                SCR_5B5D00->map_1068->AddPing_5C3260(o, 0);
        }
        SCR_5B5D00->TrackSelected_4DF6B0();
        return;
    case 138:
        if (screen_game_149c == 0)
            break;
        PlaySound_4222C0(0x2d, 0, 0);
        LOG_5B5D00->AddLine_422A80(0, GetStringStatic_020(0xc1a), -1, 1);
        SCR_5B5D00->TrackSelected_4DF6B0();
        return;
    case 136:
        o = world_41C->GetObject_5EA420(a4);
        if (player == world_41C->curr_player_94 && screen_game_149c != 0) {
            PlaySound_4222C0(3, 0, 0);
            GetMessageText_028(0x67, 0x6e, a3, (int)buf, 0x100);
            SCR_5B5D00->SetStatusText_4DF960(1, buf, g_65e3c7, g_772224);
            if (o && SCR_5B5D00->map_1068)
                SCR_5B5D00->map_1068->AddPing_5C3260(o, 1);
        }
        PL_5B5D00(o->owner_0c->player_id)->Notify_11C(o->owner_0c->player_id, o->owner_0c->player_id, msg, o->id_04, 0, 0);
        return;
    case 104:
        o = world_41C->GetObject_5EA420(a4);
        if (player == world_41C->curr_player_94 && screen_game_149c != 0) {
            PlaySound_4222C0(3, 0, 0);
            GetMessageText_028(0x67, 0x3e8, a3, (int)buf, 0x100);
            SCR_5B5D00->SetStatusText_4DF960(1, buf, g_65e3c7, g_772224);
            if (o && SCR_5B5D00->map_1068)
                SCR_5B5D00->map_1068->AddPing_5C3260(o, 1);
        }
        PL_5B5D00(o->owner_0c->player_id)->Notify_11C(o->owner_0c->player_id, o->owner_0c->player_id, msg, o->id_04, 0, 0);
        return;
    case 107:
        slot_017(0xbca, player);
        return;
    case 1:
        slot_017(0xbbf, player);
        return;
    case 3:
        slot_017(0xbc3, player);
        return;
    case 2:
        slot_017(0xbc0, player);
        return;
    case 4:
        if (Get_422210(player) == world_41C->curr_player_94 || screen_game_149c == 0 || g_75fe04[player])
            break;
        g_75fe04[player] = 1;
        if (Get_422210(player) <= 0 || g_75fdf8[player])
            break;
        g_75fdf8[player] = 1;
        PlaySound_4222C0(7, 0, 0);
        GetString_41C920(0xbc4, fmt, 0x100);
        sub_5FCE14(buf, fmt, PL_5B5D00(Get_422210(player))->name_98);
        SCR_5B5D00->Sound_4DCB10(buf, 1);
        return;
    case 5:
        if (player == world_41C->curr_player_94 && COMM_5B5D00->field_1610->count_4 <= 0)
            break;
        if (screen_game_149c == 0 || player <= 0 || g_75fdf8[player])
            break;
        g_75fdf8[player] = 1;
        PlaySound_4222C0(6, 0, 0);
        if (a3)
            GetString_41C920(0xbc4, fmt, 0x100);
        else
            GetString_41C920(0xbc5, fmt, 0x100);
        buf[0] = 0;
        if (a4) {
            if (COMM_5B5D00->PlayerName_42DB70(a4))
                sub_5FCE14(buf, fmt, COMM_5B5D00->PlayerName_42DB70(a4));
        } else {
            sub_5FCE14(buf, fmt, PL_5B5D00(player)->name_98);
        }
        if (buf[0] == 0)
            break;
        SCR_5B5D00->Sound_4DCB10(buf, 1);
        return;
    case 9:
        if (player == world_41C->curr_player_94 && a4 == COMM_5B5D00->GetMe_42D470())
            break;
        if (screen_game_149c == 0 || a4 <= 0 || g_75fde0[a4])
            break;
        g_75fde0[a4] = 1;
        PlaySound_4222C0(6, 0, 0);
        GetString_41C920(0xbc5, fmt, 0x100);
        buf[0] = 0;
        if (!COMM_5B5D00->PlayerName_42DB70(a4))
            break;
        sub_5FCE14(buf, fmt, COMM_5B5D00->PlayerName_42DB70(a4));
        SCR_5B5D00->Sound_4DCB10(buf, 1);
        return;
    case 6:
        if (player == world_41C->curr_player_94 && COMM_5B5D00->field_1610->count_4 <= 0)
            break;
        if (screen_game_149c == 0)
            break;
        PlaySound_4222C0(6, 0, 0);
        if (player <= 0 || g_75fdec[player])
            break;
        g_75fdec[player] = 1;
        GetString_41C920(0xbc6, fmt, 0x100);
        sub_5FCE14(buf, fmt, PL_5B5D00(player)->name_98);
        SCR_5B5D00->Sound_4DCB10(buf, 1);
        return;
    case 7:
        if (a3 != world_41C->curr_player_94 || screen_game_149c == 0)
            break;
        PlaySound_4222C0(4, 0, 0);
        switch (a4) {
        case 0:
            GetString_41C920(0xbc8, fmt, 0x100);
            break;
        case 1:
            GetString_41C920(0xbc7, fmt, 0x100);
            break;
        case 3:
            GetString_41C920(0xbc1, fmt, 0x100);
            break;
        default:
            GetString_41C920(0xbc9, fmt, 0x100);
            break;
        }
        sub_5FCE14(buf, fmt, PL_5B5D00(player)->name_98, a5);
        SCR_5B5D00->Sound_4DCB10(buf, 1);
        return;
    case 8:
        if (screen_game_149c != 0)
            SCR_5B5D00->FillScores_4E0110();
        if (a3 != world_41C->curr_player_94 || screen_game_149c == 0)
            break;
        switch (a4) {
        case 0:
            GetString_41C920(0xbd2, fmt, 0x100);
            break;
        case 1:
            GetString_41C920(0xbd1, fmt, 0x100);
            break;
        case 3:
            GetString_41C920(0xbd3, fmt, 0x100);
            break;
        }
        sub_5FCE14(buf, fmt, PL_5B5D00(player)->name_98);
        SCR_5B5D00->Sound_4DCB10(buf, 0);
        return;
    case 108:
        if (screen_game_149c == 0)
            break;
        PlaySound_4222C0(8, 0, 0);
        if (player == world_41C->curr_player_94) {
            GetString_41C920(0xbf2, buf, 0x100);
            SCR_5B5D00->Sound_4DCB10(buf, 1);
        } else {
            p = PL_5B5D00(player);
            GetString_41C920(0xbcb, fmt, 0x100);
            sub_5FCE14(buf, fmt, p->name_98);
            SCR_5B5D00->Sound_4DCB10(buf, 1);
        }
        o = world_41C->GetObject_5EA420(a4);
        if (!o)
            break;
        if (PL_5B5D00(world_41C->curr_player_94)->state_a2 != 2 && SCR_5B5D00->map_1068)
            SCR_5B5D00->map_1068->AddPing_5C3260(o, 1);
        if (((TRIBE_World*)world_41C)->field_200)
            break;
        for (i = 1; i < world_41C->player_count_48; i++)
            PL_5B5D00(i)->Notify_11C(o->owner_0c->player_id, i, 0x6c, o->id_04, 0, 0);
        return;
    case 109:
        if (screen_game_149c == 0)
            break;
        p = PL_5B5D00(player);
        cur = PL_5B5D00(world_41C->curr_player_94);
        PlaySound_4222C0(9, 0, 0);
        if (p == cur) {
            if (!((TRIBE_World*)world_41C)->field_200) {
                GetString_41C920(0xbcc, fmt, 0x100);
                sub_5FCE14(buf, fmt, a3 / 10);
            } else {
                GetString_41C920(0xbee, buf, 0x100);
            }
        } else if (p->b154 && !p->M_4AD440(cur->id_9c) && cur->b154 && !cur->M_4AD440(p->id_9c)) {
            if (!((TRIBE_World*)world_41C)->field_200) {
                GetString_41C920(0xbcd, fmt, 0x100);
                sub_5FCE14(buf, fmt, p->name_98, a3 / 10);
            } else {
                GetString_41C920(0xbef, fmt, 0x100);
                sub_5FCE14(buf, fmt, p->name_98);
            }
        } else if (!((TRIBE_World*)world_41C)->field_200) {
            GetString_41C920(0xbce, fmt, 0x100);
            sub_5FCE14(buf, fmt, p->name_98, a3 / 10);
            SCR_5B5D00->Set_4E8290(p->id_9c, 1);
        } else {
            GetString_41C920(0xbef, fmt, 0x100);
            sub_5FCE14(buf, fmt, p->name_98);
        }
        if (!((TRIBE_World*)world_41C)->field_200)
            for (i = 1; i < world_41C->player_count_48; i++)
                PL_5B5D00(i)->Notify_11C(p->id_9c, i, 0x6d, 0, 0, 0);
        SCR_5B5D00->Sound_4DCB10(buf, 1);
        SCR_5B5D00->FillScores_4E0110();
        if (PL_5B5D00(world_41C->curr_player_94)->state_a2 == 2)
            break;
        o = world_41C->GetObject_5EA420(a4);
        if (o && SCR_5B5D00->map_1068)
            SCR_5B5D00->map_1068->AddPing_5C3260(o, 1);
        return;
    case 110:
        if (screen_game_149c == 0 || ((TRIBE_World*)world_41C)->field_200)
            break;
        PlaySound_4222C0(10, 0, 0);
        p = PL_5B5D00(player);
        cur = PL_5B5D00(world_41C->curr_player_94);
        if (p == cur) {
            GetString_41C920(0xbcf, buf, 0x100);
        } else if (p->b154 && !p->M_4AD440(cur->id_9c) && cur->b154 && !cur->M_4AD440(p->id_9c)) {
            GetString_41C920(0xbd0, fmt, 0x100);
            sub_5FCE14(buf, fmt, p->name_98);
        } else {
            GetString_41C920(0xbd0, fmt, 0x100);
            sub_5FCE14(buf, fmt, p->name_98);
        }
        for (i = 1; i < world_41C->player_count_48; i++)
            PL_5B5D00(i)->Notify_11C(p->id_9c, i, 0x6e, 0, 0, 0);
        SCR_5B5D00->Sound_4DCB10(buf, 1);
        SCR_5B5D00->FillScores_4E0110();
        if (PL_5B5D00(world_41C->curr_player_94)->state_a2 == 2)
            break;
        o = world_41C->GetObject_5EA420(a4);
        if (o && SCR_5B5D00->map_1068)
            SCR_5B5D00->map_1068->AddPing_5C3260(o, 1);
        return;
    case 141:
    case 142:
        if (screen_game_149c == 0)
            break;
        p = PL_5B5D00(player);
        cur = PL_5B5D00(world_41C->curr_player_94);
        if (p == cur)
            break;
        if (p->b154 && !p->M_4AD440(cur->id_9c) && cur->b154 && !cur->M_4AD440(p->id_9c))
            break;
        PlaySound_4222C0(0xb, 0, 0);
        sub_5FCE14(buf, GetString_41C920(0xc20, fmt, 0x100), a3 / 10);
        SCR_5B5D00->Sound_4DCB10(buf, 1);
        return;
    case 143:
    case 144:
        if (screen_game_149c == 0)
            break;
        PlaySound_4222C0(0xb, 0, 0);
        sub_5FCE14(buf, GetString_41C920(0xc24, fmt, 0x100), a3 / 10);
        SCR_5B5D00->Sound_4DCB10(buf, 1);
        return;
    case 114:
        if (screen_game_149c == 0)
            break;
        PlaySound_4222C0(0xb, 0, 0);
        p = PL_5B5D00(player);
        cur = PL_5B5D00(world_41C->curr_player_94);
        if (!((TRIBE_World*)world_41C)->field_200) {
            if (p == cur)
                sub_5FCE14(buf, GetString_41C920(0xbd4, fmt, 0x100), a3 / 10);
            else if (p->b154 && !p->M_4AD440(cur->id_9c) && cur->b154 && !cur->M_4AD440(p->id_9c))
                sub_5FCE14(buf, GetString_41C920(0xbd4, fmt, 0x100), a3 / 10);
            else
                sub_5FCE14(buf, GetString_41C920(0xbd5, fmt, 0x100), a3 / 10);
        } else {
            sub_5FCE14(buf, GetString_41C920(0xbf0, fmt, 0x100));
        }
        SCR_5B5D00->Sound_4DCB10(buf, 1);
        SCR_5B5D00->FillScores_4E0110();
        for (i = 1; i < world_41C->player_count_48; i++)
            PL_5B5D00(i)->Notify_11C(p->id_9c, i, 0x72, 0, 0, 0);
        if (((TRIBE_World*)world_41C)->field_200)
            break;
        {
            for (int pl = 1; pl < world_41C->player_count_48; pl++) {
                T5B5D00List* l = PL_5B5D00(pl)->list_78;
                RGE_Static_Object** items = l->items_4;
                int n = l->count_8;
                for (int k = 0; k < n; k++) {
                    if (items[k]->master_08->id_10 == 0x68 && ((TRIBE_Building_Object*)items[k])->field_1F0 > 0)
                        for (int j = 1; j < world_41C->player_count_48; j++)
                            PL_5B5D00(j)->M_A4(0xc9, items[k]->world_x_38, items[k]->world_y_3c, items[k]->world_z_40, 0);
                }
            }
        }
        return;
    case 115:
        if (screen_game_149c == 0 || ((TRIBE_World*)world_41C)->field_200)
            break;
        PlaySound_4222C0(0xc, 0, 0);
        p = PL_5B5D00(player);
        GetString_41C920(0xbd6, buf, 0x100);
        SCR_5B5D00->Sound_4DCB10(buf, 1);
        SCR_5B5D00->FillScores_4E0110();
        for (i = 1; i < world_41C->player_count_48; i++)
            PL_5B5D00(i)->Notify_11C(p->id_9c, i, 0x73, 0, 0, 0);
        for (i = 1; i < world_41C->player_count_48; i++) {
            T5B5D00List* l = PL_5B5D00(i)->list_78;
            RGE_Static_Object** items = l->items_4;
            int n = l->count_8;
            int k;
            for (k = 0; k < n; k++)
                if (items[k]->master_08->id_10 == 0xc9)
                    items[k]->ZeroHp_74();
            l = PL_5B5D00(i)->list_7c;
            items = l->items_4;
            for (k = l->count_8 - 1; k >= 0; k--)
                if (items[k]->master_08->id_10 == 0xc9)
                    items[k]->ZeroHp_74();
        }
        return;
    case 116:
        if (screen_game_149c == 0)
            break;
        PlaySound_4222C0(0xb, 0, 0);
        p = PL_5B5D00(player);
        cur = PL_5B5D00(world_41C->curr_player_94);
        if (!((TRIBE_World*)world_41C)->field_200) {
            if (p == cur)
                GetString_41C920(0xbd9, buf, 0x100);
            else if (p->b154 && !p->M_4AD440(cur->id_9c) && cur->b154 && !cur->M_4AD440(p->id_9c))
                GetString_41C920(0xbd9, buf, 0x100);
            else
                GetString_41C920(0xbda, buf, 0x100);
        } else {
            GetString_41C920(0xbf1, buf, 0x100);
        }
        SCR_5B5D00->Sound_4DCB10(buf, 1);
        SCR_5B5D00->FillScores_4E0110();
        for (i = 1; i < world_41C->player_count_48; i++)
            PL_5B5D00(i)->Notify_11C(p->id_9c, i, 0x74, 0, 0, 0);
        return;
    case 117:
        if (screen_game_149c == 0 || ((TRIBE_World*)world_41C)->field_200)
            break;
        PlaySound_4222C0(0xc, 0, 0);
        GetString_41C920(0xbdb, buf, 0x100);
        SCR_5B5D00->Sound_4DCB10(buf, 1);
        SCR_5B5D00->FillScores_4E0110();
        return;
    case 118:
        slot_017(0xbe7, player);
        return;
    case 119:
        if (player != world_41C->curr_player_94 || screen_game_149c == 0)
            break;
        PlaySound_4222C0(3, 0, 0);
        switch (a3) {
        default:
            GetString_41C920(0xbe8, buf, 0x100);
            break;
        case 2:
            GetString_41C920(0xc0e, buf, 0x100);
            break;
        case 1:
            GetString_41C920(0xc0f, buf, 0x100);
            break;
        }
        SCR_5B5D00->SetStatusText_4DF960(1, buf, g_65e3c7, g_772224);
        return;
    case 120:
        slot_017(0xbe9, player);
        return;
    case 121:
        slot_017(0xbea, player);
        return;
    case 122:
        slot_017(0xbeb, player);
        return;
    case 123:
        if (screen_game_149c == 0 || player == world_41C->curr_player_94 || a3 != world_41C->curr_player_94)
            break;
        PlaySound_4222C0(0xe, 0, 0);
        o = world_41C->GetObject_5EA420(a4);
        if (!o || PL_5B5D00(world_41C->curr_player_94)->state_a2 == 2)
            break;
        m = (T5B5D00Map*)slot_012();
        if (!m)
            break;
        m->AddPing_5C3260(o, 1);
        return;
    case 137:
        if (screen_game_149c == 0 || a3 != world_41C->curr_player_94)
            break;
        PlaySound_4222C0(0xd, 0, 0);
        o = world_41C->GetObject_5EA420(a4);
        if (!o || PL_5B5D00(world_41C->curr_player_94)->state_a2 == 2)
            break;
        m = (T5B5D00Map*)slot_012();
        if (!m)
            break;
        m->AddPing_5C3260(o, 1);
        return;
    case 139:
        if (screen_game_149c == 0)
            break;
        if (!PL_5B5D00(player)->M_18(world_41C->curr_player_94))
            break;
        PlaySound_4222C0(0x30, 0, 0);
        SCR_5B5D00->Sound_4DCB10(GetStringStatic_020(0xc1b), 1);
        return;
    case 145:
        if (screen_game_149c == 0)
            break;
        if (!PL_5B5D00(player)->M_18(world_41C->curr_player_94))
            break;
        PlaySound_4222C0(0x30, 0, 0);
        SCR_5B5D00->Sound_4DCB10(GetStringStatic_020(0x2912e), 1);
        return;
    case 130:
    case 131:
        if (screen_game_149c == 0)
            break;
        p = PL_5B5D00(player);
        cur = PL_5B5D00(world_41C->curr_player_94);
        if (p == cur)
            break;
        if (p->b154 && !p->M_4AD440(cur->id_9c) && cur->b154 && !cur->M_4AD440(p->id_9c))
            break;
        PlaySound_4222C0(0xb, 0, 0);
        sub_5FCE14(buf, GetStringStatic_020(0xc21), p->name_98, a3 / 10);
        SCR_5B5D00->Sound_4DCB10(buf, 1);
        return;
    case 133:
        slot_017(0xc11, player);
        return;
    case 134:
        slot_017(0xc12, player);
        return;
    case 132:
        slot_017(0xc10, player);
        return;
    case 124:
    case 125: {
        int k;
        int id;
        unsigned char c;
        if (player != world_41C->curr_player_94)
            break;
        switch (a3) {
        case 4: k = 0; id = 0xc03; break;
        case 32: k = 1; id = 0xc04; break;
        case 0: k = 2; id = 0xc05; break;
        case 1: k = 3; id = 0xc06; break;
        case 2: k = 4; id = 0xc07; break;
        case 3: k = 5; id = 0xc08; break;
        case 56: k = 6; id = 0xc09; break;
        default: return;
        }
        if (msg == 0x7c) {
            c = ((unsigned char*)this)[0x1c68 + k];
            if (!c) {
                if (k == 0 || k == 1)
                    PlaySound_4222C0(0x24, 0, 0);
                else
                    PlaySound_4222C0(0x12, 0, 0);
                if (screen_game_149c != 0) {
                    GetString_41C920(id, buf, 0x100);
                    SCR_5B5D00->SetStatusText_4DF960(1, buf, g_65e3c7, g_772224);
                    if (g_75fc5c)
                        g_75fc5c->SetRowFlag_5A72E0(k, 1);
                }
            }
            ((unsigned char*)this)[0x1c68 + k]++;
            ((int*)((char*)this + 0x1c70))[k] = timeGetTime();
        } else {
            c = ((unsigned char*)this)[0x1c68 + k];
            if (c > 0) {
                c--;
                ((unsigned char*)this)[0x1c68 + k] = c;
                if (c == 0 && g_75fc5c)
                    g_75fc5c->SetRowFlag_5A72E0(k, 0);
            }
            ((int*)((char*)this + 0x1c70))[k] = timeGetTime();
        }
        return;
    }
    case 126:
        if (player != world_41C->curr_player_94 || screen_game_149c == 0)
            break;
        PlaySound_4222C0(3, 0, 0);
        GetMessageText_028(0x67, 1, 1, (int)buf, 0x100);
        SCR_5B5D00->SetStatusText_4DF960(1, buf, g_65e3c7, g_772224);
        return;
    case 140:
        if (player != world_41C->curr_player_94 || screen_game_149c == 0)
            break;
        PlaySound_4222C0(0x2e, 0, 0);
        if (helpMode_B48)
            LOG_5B5D00->AddLine_422A80(0, GetStringStatic_020(0x2912c), -1, 1);
        o = world_41C->GetObject_5EA420(a3);
        if (o && SCR_5B5D00->map_1068)
            SCR_5B5D00->map_1068->AddPing_5C3260(o, 1);
        return;
    case 127:
        if (player != world_41C->curr_player_94 || screen_game_149c == 0)
            break;
        PlaySound_4222C0(0x19, 0, 0);
        if (PL_5B5D00(world_41C->curr_player_94)->state_a2 == 2)
            break;
        if (helpMode_B48)
            LOG_5B5D00->AddLine_422A80(0, GetStringStatic_020(0x290a4), -1, 1);
        o = world_41C->GetObject_5EA420(a3);
        if (o && SCR_5B5D00->map_1068)
            SCR_5B5D00->map_1068->AddPing_5C3260(o, 1);
        return;
    case 128:
        if (screen_game_149c == 0)
            break;
        if (player == 3) {
            SCR_5B5D00->RefreshResource_4E1850(1);
            SCR_5B5D00->RefreshResource_4E1850(0);
            SCR_5B5D00->RefreshResource_4E1850(2);
            SCR_5B5D00->RefreshResource_4E1850(0x38);
        } else {
            SCR_5B5D00->RefreshResource_4E1850(player);
        }
        return;
    case 129:
        slot_017(0xbf7, player);
        return;
    case 135:
        slot_017(0xc15, player);
        return;
    }
}
#endif
#undef PL_5B5D00
#undef SCR_5B5D00
#undef COMM_5B5D00
#undef LOG_5B5D00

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B7B60)
void TRIBE_Game::M_5B7B60(int a1, int player)
{
    if (player == world_41C->curr_player_94 && screen_game_149c != 0) {
        PlaySound_4222C0(3, 0, 0);
        ((T5B7B60Scr*)screen_game_149c)->SetStatusText_4DF960(1, GetStringStatic_020(a1), g_65e3c7, g_772224);
    }
}
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#pragma intrinsic(strcpy)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
#pragma intrinsic(strcpy)
MATCH_FUNC(0x5B7BC0)
int TRIBE_Game::StartGame_5B7BC0(int a1)
{
    char name[0x100];
    int id;
    g_75ff38 = 0;
    if (Get9A9_4217B0()) {
        strcpy(name, "scr2");
        id = 0xc384;
    } else {
        strcpy(name, "scr3");
        id = 0xc385;
    }
    if (soundManager_90 != 0)
        soundManager_90->StopAll_520F10();
    if (g_664544 == 0 || g_75ff34 != 0)
        Hook_421E60();
    g_panel_system_66ea48.SetCurrentPanel_49F770("Blank Screen", 0);
    g_panel_system_66ea48.DestroyPanel_49F960("Status Screen");
    M_5B4420(g_662be0, name, id, Get9AA_4217C0());
    if (world_41C == 0) {
        if (g_664544 == 0 || g_75ff34 != 0)
            M_5B44D0(0x44d, name, id, Get9AA_4217C0());
        if (!CreateWorld_5B57F0())
            goto fail;
    }
    if (g_664544 == 0 || g_75ff34 != 0)
        M_5B44D0(0x451, name, id, Get9AA_4217C0());
    if (!LaunchGame_5B88C0(0)) {
fail:
        M_5B4520();
        Hook_421EC0();
        return 0;
    }
    SetName_5B2EA0(0);
    SetName_5B2EE0(0);
    if (a1 != 0)
        return M_5B9430();
    StartMovie_5B4590(3, (char*)(((int)world_41C->obj_6c) + 0x156c));
    return 1;
}
#pragma function(strcpy)
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#pragma intrinsic(strcpy)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
#pragma intrinsic(strcpy)
MATCH_FUNC(0x5B7D90)
int TRIBE_Game::LoadGame_5B7D90(char* name)
{
    char saved[9];
    char buf[260];
    int i;
    int ok;
    M_5B4420(g_662be0, 0, -1, 0);
    g_75ff38 = 0;
    field_1C54 = 0;
    T5B7D90Panel* prev = (T5B7D90Panel*)g_panel_system_66ea48.GetCurrentPanel_49F620();
    Hook_421E60();
    g_6645b0 = 0;
    g_6645b4 = 0;
    g_75ff35 = 0;
    int mode = gameMode_1D8;
    if (mode == 4 || mode == 6 || mode == 5) {
        gameMode_1D8 = 0;
        world_41C->Shutdown_0cc();
        screen_game_149c = 0;
        g_panel_system_66ea48.DestroyPanel_49F960("Game Screen");
        g_panel_system_66ea48.DestroyPanel_49F960("Combat Comparison Run Screen");
    }
    g_panel_system_66ea48.SetCurrentPanel_49F770("Blank Screen", 0);
    g_panel_system_66ea48.DestroyPanel_49F960("Status Screen");
    M_5B44D0(0x44d, 0, -1, 0);
    if (!CreateWorld_5B57F0())
        goto fail;
    M_5B44D0(0x452, 0, -1, 0);
    if (soundSystem_80)
        ((T5B7D90Snd*)soundSystem_80)->busy_5 = 1;
    Set9D8_421AC0(1);
    for (i = 0; i < world_41C->player_count_48; i++)
        Clear_422240(i);
    ok = world_41C->Load_0e4(name, 5);
    g_6539ac = 1;
    if (soundSystem_80)
        ((T5B7D90Snd*)soundSystem_80)->busy_5 = 0;
    if (!ok) {
fail:
        if (prev && prev->M_4A2060() && *prev->M_4A2060()) {
            g_panel_system_66ea48.SetCurrentPanel_49F770(prev->M_4A2060(), 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Status Screen");
            Hook_421EC0();
            return 0;
        }
        M_5B4520();
        Hook_421EC0();
        return 0;
    }
    field_9DC = 0;
    switch (Get9AF_421A30()) {
    case 1:
        g_64d4c8 = 5000;
        break;
    case 2:
        g_64d4c8 = 7500;
        break;
    default:
        g_64d4c8 = 2500;
        break;
    }
    for (i = 0; i < 9; i++) {
        Set_422220(i, 0);
        saved[i] = array_1095[i];
        array_1095[i] = 0;
        g_75fdf8[i] = 0;
        g_75fdec[i] = 0;
        g_75fde0[i] = 0;
    }
    for (i = 1; i < 9; i++) {
        if (((C_cluster_42E2F0*)comm_1B0)->M_42D580(i) == 2 || ((C_cluster_42E2F0*)comm_1B0)->M_42D580(i) == 4)
            Set_422220(i, ((C_cluster_42E2F0*)comm_1B0)->M_432070(i));
    }
    for (int p = 1; p < world_41C->player_count_48; p++) {
        int j;
        for (j = 1; j < 9; j++) {
            if (Get_422210(j) == p)
                goto next;
        }
        if (world_41C->players_4c[p] == 0)
            continue;
        for (j = 1; j < 9; j++) {
            if (Get_422210(j) <= 0) {
                Set_422220(j, p);
                ((C_cluster_42E2F0*)comm_1B0)->SetName_42E360(j, world_41C->players_4c[p]->str_98);
                if (!world_41C->players_4c[p]->Get_48F970()) {
                    array_1095[j] = 1;
                    ((C_cluster_42E2F0*)comm_1B0)->SetPlayerState_42D5B0(j, 3);
                } else if (world_41C->players_4c[p]->b_a2) {
                    ((C_cluster_42E2F0*)comm_1B0)->SetPlayerState_42D5B0(j, 3);
                    array_1095[j] = 1;
                } else {
                    ((C_cluster_42E2F0*)comm_1B0)->SetPlayerState_42D5B0(j, 4);
                }
                break;
            }
        }
        if (!world_41C->players_4c[p]->Get_48F970())
            world_41C->players_4c[p]->M_4AAE60(1);
    next:;
    }
    SelectPlayer_014(((C_cluster_42E2F0*)comm_1B0)->Get2C44_432060());
    ((C_cluster_42E2F0*)g_comm_handler_664520)->M_432430();
    g_75ff35 = 1;
    strcpy(buf, name);
    char* dot = sub_5FF4EC(buf, '.');
    if (dot)
        *dot = 0;
    UnregisterPanels_5B1560(0);
    return M_5B9430();
}
#pragma function(strcpy)
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#pragma intrinsic(strcpy)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
#pragma intrinsic(strcpy)
MATCH_FUNC(0x5B81B0)
int TRIBE_Game::StartScenario_5B81B0(char* name)
{
    char* buf = (char*)this + 0x1254;
    strcpy(buf, name);
    g_panel_system_66ea48.DestroyPanel_49F960("Scenario Editor Screen");
    SetGameMode_00C(0);
    if (g_664544) {
        g_65d3f8 = g_64d4c0;
        g_64d4c0 = 0;
    }
    if (M_5B8260(buf, 1))
        return 1;
    if (!M_5BA080(buf, 0) && !OpenEditor_5B50D0(1))
        M_41F5F0();
    return 0;
}
#pragma function(strcpy)
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#pragma intrinsic(strcpy)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B8260)
int TRIBE_Game::M_5B8260(char* name, int a2)
{
    char path[260];
    g_75ff35 = 0;
    if (g_664544 == 0 || g_75ff34 != 0)
        Hook_421E60();
    M_421AD0(1);
    Set9D4_421AB0(0);
    Set9D8_421AC0(0);
    Set928_421A60(1);
    M_421A80(name);
    Set_5BAF70(0, 0);
    SetInt_5BAD60(0);
    Set9B1_421B70(1);
    Set9AE_421B40(1);
    SetByte_5BB190(0);
    SetByte_5BB180(0);
    SetByte_5BB170(1);
    SetByte_5BB1A0(0);
    SetInt_5BB1B0(0);
    SetInt_5BB1C0(0);
    SetByte_5BB1D0(0);
    SetByte_5BB1E0(0);
    SetByte_5BB1F0(0);
    SetByte_5BB200(0x4b);
    Set9BE_421C20(Get_422320());
    SetByte_5BB210(0);
    ((T5B8260Cfg*)g_comm_handler_664520)->field_1610->Reset_423AC0();
    int n = 0;
    int found = -1;
    ((Fn5B8260Sprintf)sub_5FCE14)(path, "%s.scn", name);
    T41CB00Saved* s = LoadGame_41CB00(path, 0);
    if (s == 0) {
        Hook_421EC0();
        return 0;
    }
    int i;
    for (i = 0; i < 9; i++) {
        if (s->Get_4CEDC0(i)) {
            SetInt_5BAFD0(n, i);
            SetByte_5BAFA0(i, s->Get_4CEDA0(i));
            Set_5BB000(i, i + 1);
            Set_421C30(i, 1);
            SetByte2_5BB040(i, 0);
            SetRecord_5BB080(i, 0);
            n++;
            if (found == -1 && s->Get_4CED80(i) == 1)
                found = i;
        }
    }
    s->Delete(1);
    if (n == 0) {
        Hook_421EC0();
        return 0;
    }
    Set9B3_421B90(n);
    if (found != -1) {
        for (i = 1; i < n; i++) {
            if (Get_5BAFC0(i) == found) {
                SetInt_5BAFD0(i, Get_5BAFC0(0));
                break;
            }
        }
        SetInt_5BAFD0(0, found);
    }
    ((T5B8260Comm*)comm_1B0)->SetPlayerState_42D5B0(1, 2);
    for (i = 2; i <= n; i++)
        ((T5B8260Comm*)comm_1B0)->SetPlayerState_42D5B0(i, 4);
    for (i = n + 1; i <= 9; i++)
        ((T5B8260Comm*)comm_1B0)->SetPlayerState_42D5B0(i, 0);
    return StartGame_5B7BC0(a2);
}
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#pragma intrinsic(strcpy)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
#pragma intrinsic(memset)
#pragma intrinsic(strcpy)
// 2026-12-21 (wave 3): MATCH. `ok` is an int (the original zero-extends the
// Load_0e4 byte with `and eax,0xff` and keeps it in ecx; 9 -> 3), and each of the
// three "back to the previous screen" copies is `if (prev..) {Set; Destroy;} else
// M_5B4520(); Hook_421EC0(); return 0;` (3 -> 0): with the shared Hook/return the
// cross-jump keeps the first copy like the original (script over 3^3 forms of the
// copies: return-per-arm / if-else / inverted; only all-if-else matches).
MATCH_FUNC(0x5B84F0)
int TRIBE_Game::M_5B84F0(char* name, int a2)
{
    char buf[260];
    field_1C54 = 0;
    T5B84F0Panel* prev = (T5B84F0Panel*)g_panel_system_66ea48.GetCurrentPanel_49F620();
    Hook_421E60();
    g_6645b0 = 0;
    g_6645b4 = 0;
    g_75ff35 = 0;
    int mode = gameMode_1D8;
    if (mode == 4 || mode == 6 || mode == 5) {
        gameMode_1D8 = 0;
        world_41C->Shutdown_0cc();
        screen_game_149c = 0;
        g_panel_system_66ea48.DestroyPanel_49F960("Game Screen");
        g_panel_system_66ea48.DestroyPanel_49F960("Combat Comparison Run Screen");
    }
    g_panel_system_66ea48.SetCurrentPanel_49F770("Blank Screen", 0);
    g_panel_system_66ea48.DestroyPanel_49F960("Status Screen");
    M_5B44D0(0x44d, 0, -1, 0);
    if (!CreateWorld_5B57F0()) {
        if (prev && prev->M_4A2060() && *prev->M_4A2060()) {
            g_panel_system_66ea48.SetCurrentPanel_49F770(prev->M_4A2060(), 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Status Screen");
        } else
            M_5B4520();
        Hook_421EC0();
        return 0;
    }
    M_5B44D0(0x452, 0, -1, 0);
    ((T5B8260Cfg*)g_comm_handler_664520)->field_1610->Reset_423AC0();
    if (soundSystem_80)
        ((T5B84F0Snd*)soundSystem_80)->busy_5 = 1;
    Set9D8_421AC0(1);
    for (int i = 0; i < world_41C->player_count_48; i++)
        Clear_422240(i);
    int ok = world_41C->Load_0e4(name, a2 ? 3 : 6);
    g_6539ac = 1;
    if (soundSystem_80)
        ((T5B84F0Snd*)soundSystem_80)->busy_5 = 0;
    if (!ok) {
        if (prev && prev->M_4A2060() && *prev->M_4A2060()) {
            g_panel_system_66ea48.SetCurrentPanel_49F770(prev->M_4A2060(), 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Status Screen");
        } else
            M_5B4520();
        Hook_421EC0();
        return 0;
    }
    Set9AE_421B40(1);
    field_9DC = 0;
    switch (Get1094_421A20()) {
    case 1:
        g_64d4c8 = 5000;
        break;
    case 2:
        g_64d4c8 = 7500;
        break;
    default:
        g_64d4c8 = 2500;
        break;
    }
    memset(g_75fde0, 0, 9);
    memset(g_75fdec, 0, 9);
    memset(g_75fdf8, 0, 9);
    strcpy(buf, name);
    char* dot = sub_5FF4EC(buf, '.');
    if (dot)
        *dot = 0;
    SetName_5B2EA0(buf);
    SetName_5B2EE0(buf);
    if (a2 == 0 && QuickSave_5B9240() == 0) {
        if (prev && prev->M_4A2060() && *prev->M_4A2060()) {
            g_panel_system_66ea48.SetCurrentPanel_49F770(prev->M_4A2060(), 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Status Screen");
        } else
            M_5B4520();
        Hook_421EC0();
        return 0;
    }
    UnregisterPanels_5B1560(0);
    return M_5B9430();
}
#pragma function(memset)
#pragma function(strcpy)
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#pragma function(memset)
#pragma intrinsic(strcpy)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B8800)
void TRIBE_Game::QuitGame_5B8800()
{
    if (music_84)
        ((C_cluster_498AD0*)music_84)->Forget_499660();
    LeaveSession_5BC8A0();
    if (*((char*)this + 0x1254) != 0) {
        GameOver_5B5360();
        return;
    }
    int mode = gameMode_1D8;
    if (mode == 4 || mode == 6 || mode == 5 || mode == 3) {
        gameMode_1D8 = 0;
        if (world_41C != 0) {
            M_421CB0();
            g_panel_system_66ea48.SetCurrentPanel_49F770("Blank Screen", 0);
            M_421F40();
            if (CurrentPlayer_41F840()->field_a2 == 1)
                StartMovie_5B4590(4, (char*)(((int)world_41C->obj_6c) + 0x164c));
            else
                StartMovie_5B4590(4, (char*)(((int)world_41C->obj_6c) + 0x172c));
        }
    }
}
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#pragma intrinsic(strcpy)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#ifndef MATCHED_NATIVE
#define SLOTS_5B88C0 ((C_cluster_42E2F0*)CV_PTR(0x1b0))
#endif
#ifndef MATCHED_NATIVE
#define WORLD_5B88C0 ((T5B88C0World*)CV_PTR(0x41c))
#endif
#pragma intrinsic(memset)
#ifndef MATCHED_NATIVE
// WIP: structure and size match (frame 0xA24); remaining diffs are spill-slot
// numbering of the scalar locals (count/nextId, anyHuman/dup, p/ptype/k/idx and
// the strength-reduced names/team/colour pointers), the shared "return 0" block
// (original sits after the 0x41CB00(0,1) test; ours at the end), the second
// [+0x20]->0x4CED60 call caching `saved` in edi, and the 0x5BB060 strcpy not
// cross-jumped into the cflag==0 strcpy.
// Bucket RA-SPILL (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// blk-near 2026-12-18: 3 tries + guided_search baseline --force no gain (blk 57);
// direct returns merged/shifted fail block (49/72 instr), keeping fail + direct count (60),
// only second Load direct (60); fail block placement stays at end vs orig early.
// slots 2026-12-18: frame size equal; orig slots (pre-push) 0 {count, names ptr},
// 4 {dup +6, anyHuman +7}, 8 {map ptr, cflag ptr}, 0xC {nextId, p}, 0x10 saved,
// 0x14 {idx, speed}, 0x18 team ptr, 0x1C k, 0x20 colour ptr, 0x24 ptype, 0x28 s+1.
// Ours swaps count/nextId and the two bytes and has k/colour/ptype/idx/p at
// 0x14..0x24. Separate names per loop (k, ptype, p) change nothing (separate webs);
// dup loop on j: 236; nextId = 0 after count: 58; nextId++ split: 78. Still 57.
WIP_FUNC(0x5B88C0)
int TRIBE_Game::LaunchGame_5B88C0(int a1)
{
    T5B88C0Setup setup;
    char file[0x104];
    char scen[0x520];
    int map[9];
    T41CB00Saved* saved;
    int count;
    int nextId;
    int i;
    int p;
    int j;
    int q;
    int found;
    int s;
    int ptype;
    int idx;
    int k;
    char anyHuman;
    char dup;
    int ok;
    int player;
    unsigned char speed;

    CV_I32(0x1c54) = 0;
    CV_I32(0x9dc) = 0;
    CV_I32(0x914) = 0;
    CV_I32(0x918) = 0;
    CV_I32(0x91c) = 0;
    M_421C70(0);
    M_421C90(0);
    if (Get9A9_4217B0() && Get9D4_421780())
        ClearCA_421D40();
    if (Get9A9_4217B0())
    {
        ClearC9_421D30();
        Set9AE_421B40(1);
    }
    ((T5B88C0Cfg*)g_comm_handler_664520)->field_1610->Reset_423AC0();
    for (i = 1; i < 9; i++)
    {
        CV_U8(0x1095 + i) = 0;
        g_75fe04[i] = 0;
        g_75fdf8[i] = 0;
        g_75fdec[i] = 0;
        g_75fde0[i] = 0;
    }
    g_6645b0 = 0;
    g_6645b4 = 0;
    g_75ff35 = 0;
    g_75ff4c = 0;
    if (Get_5B4540() && Get_5B4560() == 8)
    {
        Set108C_421CE0(1.5f);
        SetC9_421CF0();
    }
    memset(&setup, 0, sizeof(setup));
    memset(scen, 0, sizeof(scen));
    strcpy(setup.path, Get_5BAEB0());
    if (Get9D4_421780())
        setup.b2a8 = 1;
    else if (Get928_421760())
    {
        if (!Ptr9A9_4217A0())
            return 0;
        ((Fn5B88C0Sprintf)sub_5FCE14)(file, g_str_s_scn_654ADC, Ptr9A9_4217A0());
        setup.file = file;
    }
    else
    {
        setup.scen = scen;
        setup.s2a0 = Get_5BAEA0();
        setup.s2a2 = Get9AB_4217D0();
        setup.s2a4 = Get9AC_4217E0();
    }
    setup.count = 0;
    for (i = 0; i < 9; i++)
    {
        setup.cflag[i] = 0xff;
        setup.names[i][0] = 0;
        setup.team[i] = i;
        setup.civ[i] = 1;
        setup.color[i] = -1;
    }
    if (Get9D4_421780())
    {
        if ((saved = LoadGame_41CB00(0, 1)) == 0)
        {
fail:
            return 0;
        }
    }
    else if (Get928_421760())
    {
        if ((saved = LoadGame_41CB00(setup.file, 0)) == 0)
            goto fail;
    }
    else
        saved = 0;
    memset(map, 0xff, sizeof(map));
    for (i = 0; i < 9; i++)
        Set_422220(i, 0);
    nextId = 0;
    if (IsZero928_421770() && !Get9D4_421780())
        count = 8;
    else
        count = Get9B3_4219F0();
    for (p = 1; p <= count; p++)
    {
        if (SLOTS_5B88C0->M_42D580(p) == 2)
        {
            k = Get_5BAFF0(p - 1) - 1;
            if (map[k] == -1)
                map[k] = nextId++;
            Set_422220(p, map[k] + 1);
        }
        else if (SLOTS_5B88C0->M_42D580(p) == 4)
        {
            for (j = 0; j < 8; j++)
            {
                if (map[j] == -1)
                {
                    found = 0;
                    for (q = 1; q < 9; q++)
                    {
                        if (SLOTS_5B88C0->M_42D580(q) == 2 && Get_5BAFF0(q - 1) - 1 == j)
                        {
                            found = 1;
                            break;
                        }
                    }
                    if (!found)
                    {
                        Set_5BB000(p - 1, j + 1);
                        map[j] = nextId++;
                        Set_422220(p, map[j] + 1);
                        break;
                    }
                }
            }
        }
    }
    if (g_game_6645c4->Get9AA_4217C0())
        Set_5FCA3B(((T5B88C0Cfg*)g_comm_handler_664520)->GetRandomSeed_42D440());
    else
        Set_5FCA3B(g_61c3c8());
    Clear_5BC460();
    anyHuman = 0;
    for (i = 0; i < 8; i++)
    {
        ptype = SLOTS_5B88C0->M_42D580(i + 1);
        if ((ptype == 2 || ptype == 4) && setup.civ[i] != 0x1e)
            anyHuman = 1;
    }
    for (s = 0; s < 8; s++)
    {
        p = 0;
        for (i = 1; i < 9; i++)
        {
            if (Get_422210(i) == s + 1)
            {
                p = i;
                break;
            }
        }
        if (p == 0)
            continue;
        ptype = SLOTS_5B88C0->M_42D580(p);
        idx = p - 1;
        k = Get_5BAFF0(idx) - 1;
        if (ptype == 4 || g_664568 == 1 || (g_664568 == 2 && s > 0))
            setup.cflag[s] = 4;
        else
            setup.cflag[s] = 0;
        if (Get9D4_421780())
            setup.civ[s] = saved->Get_4CEDA0(k);
        else
            setup.civ[s] = GetId_5BAF90(idx);
        if (setup.civ[s] == 0x1e)
        {
            do
            {
                setup.civ[s] = sub_5FCA45() % 13 + 1;
                if (setup.civ[s] > 13)
                    setup.civ[s] = 1;
                dup = 0;
                for (i = 0; i < 8; i++)
                {
                    if (!anyHuman || GetIndexed9C0_421A00(s) == GetIndexed9C0_421A00(i))
                    {
                        if (setup.civ[s] == setup.civ[i])
                            dup = 1;
                    }
                }
            } while (dup);
        }
        if (Get9AA_4217C0() && ptype == 2)
            sub_5FCB40(setup.names[s], SLOTS_5B88C0->PlayerName_42DB70(p), 0x40);
        else
        {
            if (Get9D4_421780() && setup.cflag[s] == 0)
            {
                if (((T5B88C0Name*)CV_PTR(0x1c))->Other_464FD0())
                    strcpy(setup.names[s], ((T5B88C0Name*)CV_PTR(0x1c))->Other_464FD0());
            }
            else
            {
                char* src;
                if (!Get9D4_421780() && IsZero928_421770() && setup.cflag[s] == 0)
                {
                    if (!((T5B88C0Name*)CV_PTR(0x1c))->Other_464FD0())
                        goto named;
                    src = ((T5B88C0Name*)CV_PTR(0x1c))->Other_464FD0();
                }
                else if (Get9D4_421780() || Get928_421760())
                {
                    if (!saved->Ref_4CED60(k))
                        goto named;
                    src = saved->Ref_4CED60(k);
                }
                else
                    goto named;
                strcpy(setup.names[s], src);
            }
named:
            if (setup.names[s][0] == 0)
            {
                if (setup.cflag[s] == 0)
                {
                    if (!((T5B88C0Name*)CV_PTR(0x1c))->Other_464FD0())
                        GetString_41C920(0x286d, setup.names[s], 0x41);
                    else
                        strcpy(setup.names[s], ((T5B88C0Name*)CV_PTR(0x1c))->Other_464FD0());
                }
                else if (Get9D4_421780())
                    GetString_41C920(M_5BC3A0(setup.civ[s]) + 0x1130, setup.names[s], 0x41);
                else if (*M_5BB060(idx) != 0)
                    strcpy(setup.names[s], M_5BB060(idx));
                else if (Get_5BB030(idx) == 0)
                    GetString_41C920(M_5BC3A0(setup.civ[s]) + 0x1130, setup.names[s], 0x41);
                else
                    GetString_41C920(Get_5BB030(idx) + 0x1130, setup.names[s], 0x41);
            }
            SLOTS_5B88C0->SetName_42E360(p, setup.names[s]);
        }
        setup.team[s + 1] = k + 1;
        setup.color[s] = k;
        setup.count++;
    }
    if (saved != 0)
        saved->Delete(1);
    if (setup.count == 0)
        goto fail;
    for (i = 0; i < WORLD_5B88C0->count_48; i++)
        Clear_422240(i);
    if (CV_PTR(0x80) != 0)
        ((T5B88C0Flag*)CV_PTR(0x80))->field_5 = 1;
    if (Get9AA_4217C0())
        player = Get_422210(SLOTS_5B88C0->Get_42D470());
    else
        player = Get_422210(1);
    ok = ((T5B88C0WorldVt*)CV_PTR(0x41c))->Start_E8(&setup, player);
    if (ok && WORLD_5B88C0->count_48 < 2)
    {
        ok = 0;
        ((T5B88C0WorldVt*)CV_PTR(0x41c))->Fail_CC();
    }
    if (CV_PTR(0x80) != 0)
        ((T5B88C0Flag*)CV_PTR(0x80))->field_5 = 0;
    WORLD_5B88C0->UpdateAllies_5EA9D0();
    M_421C70(0);
    M_421C90(Get9B1_421830());
    if (Get_5BAD50())
    {
        if (Get_5BAD50() != 3)
        {
            for (i = 1; i < WORLD_5B88C0->count_48; i++)
            {
                if (!WORLD_5B88C0->players_4c[i]->Get_48F970())
                    WORLD_5B88C0->players_4c[i]->field_88->ExploreAll_5DDC60();
            }
        }
        if (Get_5BAD50() == 2 || Get_5BAD50() == 3)
            M_421C90(0);
    }
    if (Get9AA_4217C0())
        speed = Get9AF_421A30();
    else
        speed = Get1094_421A20();
    switch (speed)
    {
    case 1:
        g_64d4c8 = 5000;
        break;
    case 2:
        g_64d4c8 = 7500;
        break;
    default:
        g_64d4c8 = 2500;
        break;
    }
    for (i = 1; i < 9; i++)
        CV_I32(0x1ab8 + i * 4) = SLOTS_5B88C0->M_42D580(i);
    return QuickSave_5B9240() ? ok : 0;
}
#pragma function(memset, strcpy)
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#undef SLOTS_5B88C0
#undef WORLD_5B88C0
#pragma function(memset)
#pragma intrinsic(strcpy)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B9240)
int TRIBE_Game::QuickSave_5B9240()
{
    long t;
    char name[260];
    char path[260];
    char date[256];
    char who[260];
    char clock[256];
    char stamp[1024];
    if (Get9D0_421820()) {
        int old = g_664530;
        g_664530 = 1;
        g_64d4b8 = 100;
        world_41C->Update_0d0();
        g_664530 = old;
        time_5FD3A5(&t);
        localtime_5FD245(&t);
        ((FnSpr5B9240_2)sub_5FCE14)(who, g_662be0);
        GetDateFormatA(0x400, 0, 0, "dd'-'MMM'-'yyyy", date, 0x100);
        GetTimeFormatA(0x400, 0, 0, "HH'`'mm'`'ss", clock, 0x100);
        ((FnSpr5B9240_4)sub_5FCE14)(stamp, "%s %s", date, clock);
        ((FnSpr5B9240_5)sub_5FCE14)(name, "%s - %s %s.mgl", GetStringStatic_020(0x2646), who, stamp);
        ((FnSpr5B9240_4)sub_5FCE14)(path, "%s%s", progInfo_24->dir_b3a, name);
        if (!world_41C->Save_0f0(name, Get9D0_421820() != 0, 0))
        {
            remove_5FCC68(path);    // cross-jumped into `fail`; its pick aligns the round-robin
            return 0;
        }
        int keep = Get9D8_421790();
        Set9D8_421AC0(1);
        if (!world_41C->Load_0e4(name, Get9D0_421820() ? 4 : 6)) {
            Set9D8_421AC0(0);
            goto fail;
        }
        Set9D8_421AC0(keep);
        if (!Get9D0_421820())
            remove_5FCC68(path);
    }
    return 1;
fail:
    remove_5FCC68(path);
    return 0;
}
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#pragma intrinsic(strcpy)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#ifndef MATCHED_NATIVE
#define GAME_5B9430 ((T5B9430Game*)screen_game_149c)
#endif
#ifndef MATCHED_NATIVE
#define WORLD_5B9430 ((T5B9430World*)world_41C)
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B9430)
int TRIBE_Game::M_5B9430()
{
    if (g_664544 == 0 || g_75ff34 != 0)
        Hook_421E60();
    slot_004(0, 0);
    for (int i = 0; i < 7; i++) {
        ((unsigned char*)this)[0x1c68 + i] = 0;
        ((int*)((char*)this + 0x1c70))[i] = 0;
    }
    g_66bda4 = 0;
    screen_game_149c = (TRIBE_Screen_Game*)new T5B9430Game;
    if (screen_game_149c == 0 || GAME_5B9430->field_dc != 0) {
        if (screen_game_149c != 0) {
            delete GAME_5B9430;
            screen_game_149c = 0;
        }
        WORLD_5B9430->Fail_CC();
        M_5B4520();
        Hook_421EC0();
        return 0;
    }
    if (((T5B9430Slots*)comm_1B0)->M_42F640() == 0) {
        T5B9430Wait* w = new T5B9430Wait;
        if (w != 0) {
            w->SetTextId_4FFE00(0x454);
            g_panel_system_66ea48.SetCurrentPanel_49F770("Multiplayer Wait Screen", 0);
            g_panel_system_66ea48.DestroyPanel_49F960("Status Screen");
            SetGameMode_00C(3);
        } else {
            if (screen_game_149c != 0)
                delete GAME_5B9430;
            screen_game_149c = 0;
            WORLD_5B9430->Fail_CC();
            M_5B4520();
            Hook_421EC0();
            return 0;
        }
    }
    g_panel_system_66ea48.DestroyPanel_49F960("One Button Tech Tree Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Single Player Menu");
    g_panel_system_66ea48.DestroyPanel_49F960("Combat Comparison Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Game Setup Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Select Scenario Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Game Settings Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Load Saved Game Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Load Multiplayer Saved Game Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("MP Setup Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Join Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("MP Startup Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Main Menu");
    g_panel_system_66ea48.DestroyPanel_49F960("Player Select");
    g_panel_system_66ea48.DestroyPanel_49F960("Campaign Selection Screen");
    if (gameMode_1D8 != 3)
        M_5B9DF0();
    if (Get9AA_4217C0() == 0 && ((unsigned char*)this)[0x1254] == 0 && Get9D8_421790() == 0
        && Get_5B4540() != 0 && world_41C != 0 && WORLD_5B9430->field_6c != 0) {
        char* name = WORLD_5B9430->field_6c->M_4CE690();
        if (name != 0 && *name != 0) {
            Hook_41F730(1, 0);
            new T5B9430Rec(screen_game_149c);
        }
    }
    SetByte_5BC9F0(4);
    return 1;
}
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#undef GAME_5B9430
#undef WORLD_5B9430
#pragma intrinsic(strcpy)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
#pragma intrinsic(strcpy)
MATCH_FUNC(0x5B9740)
int TRIBE_Game::Cheat_5B9740(int player, char* text)
{
    char buf[0x200];
    char line[0x100];
    if (!text || player < 0 || player >= world_41C->player_count_48)
        return 0;
    strcpy(line, text);
    sub_60020F(line);
    sub_41B700(line, buf, 0x200);
    if (!Get9AE_421800())
        return 0;
    if (!strcmp(buf, "#L %% 43#LdWdWAm%%") && Get9A9_4217B0()) {
        ((TRIBE_World*)world_41C)->SimQuery_5CD1A0(0x72);
        return 1;
    }
    if (Get9A9_4217B0()) {
        if (!strcmp(buf, "*_+!hx3CcW \?>Amhx ^@)")) {
            ((TRIBE_World*)world_41C)->SimQuery_5CD1A0(0x69);
            return 1;
        }
        if (!strcmp(buf, " ^%^%%w>Am\?>%^1")) {
            ((TRIBE_World*)world_41C)->SimQuery_5CD1A0(0x6a);
            return 1;
        }
        if (!strcmp(buf, " ^%^%%w>Am\?>%^2")) {
            ((TRIBE_World*)world_41C)->SimQuery_5CD1A0(0x6b);
            return 1;
        }
        if (!strcmp(buf, " ^%^%%w>Am\?>%^3")) {
            ((TRIBE_World*)world_41C)->SimQuery_5CD1A0(0x6c);
            return 1;
        }
        if (!strcmp(buf, " ^%^%%w>Am\?>%^4")) {
            ((TRIBE_World*)world_41C)->SimQuery_5CD1A0(0x6d);
            return 1;
        }
        if (!strcmp(buf, " ^%^%%w>Am\?>%^5")) {
            ((TRIBE_World*)world_41C)->SimQuery_5CD1A0(0x6e);
            return 1;
        }
        if (!strcmp(buf, " ^%^%%w>Am\?>%^6")) {
            ((TRIBE_World*)world_41C)->SimQuery_5CD1A0(0x6f);
            return 1;
        }
        if (!strcmp(buf, " ^%^%%w>Am\?>%^7")) {
            ((TRIBE_World*)world_41C)->SimQuery_5CD1A0(0x70);
            return 1;
        }
        if (!strcmp(buf, " ^%^%%w>Am\?>%^8")) {
            ((TRIBE_World*)world_41C)->SimQuery_5CD1A0(0x71);
            return 1;
        }
    }
    if (!strcmp(buf, " ^%^ 1$%c#L ^@)Am%%AmAmdW1$")) {
        ((TRIBE_World*)world_41C)->SimQuery_5CD1A0(0x7c);
        return 1;
    }
    if (!strcmp(buf, "@)%^43 \?>%^ ::%^_j  ^_j%%dW  ^@)#L1$ %^dW")) {
        ((TRIBE_World*)world_41C)->SimQuery_5CD1A0(0x7a);
        return 1;
    }
    if (!strcmp(buf, "#L +!%^&TAm  ^@)Am %c%^dWcWAm:: @)Amhx\?>")) {
        ((TRIBE_World*)world_41C)->SimQuery_5CD1A0(0x7b);
        return 1;
    }
    if (!strcmp(buf, "43#L%cw>::43#L%cw>::43#L%cw>::")) {
        ((TRIBE_World*)world_41C)->SimQuery_5CD1A0(0x73);
        return 1;
    }
    if (!strcmp(buf, "%%Am1$#L1ZdW")) {
        ((TRIBE_World*)world_41C)->SimQuery_5CD1A0(0x74);
        return 1;
    }
    if (!strcmp(buf, "dWhx ^_j%%hx+! 43%^dW\?>Am%%1$")) {
        ((TRIBE_World*)world_41C)->SimQuery_5CD1A0(0x64);
        return 1;
    }
    if (!strcmp(buf, "3C@)AmAm1$Am 1$ ^AmhxcW }{#L%c%c::'1$")) {
        ((TRIBE_World*)world_41C)->SimQuery_5CD1A0(0x66);
        return 1;
    }
    if (!strcmp(buf, "%%%^*_#LdW @)%^%^\?>")) {
        ((TRIBE_World*)world_41C)->SimQuery_5CD1A0(0x67);
        return 1;
    }
    if (!strcmp(buf, "+!_j%c*_Am%%}{hx3CcW")) {
        ((TRIBE_World*)world_41C)->SimQuery_5CD1A0(0x65);
        return 1;
    }
    if (!strcmp(buf, "%%%^3CcW %^dW")) {
        ((TRIBE_World*)world_41C)->SimQuery_5CD1A0(0x68);
        return 1;
    }
    if (!strcmp(buf, "hxAm1Z#L1$")) {
        ((TRIBE_World*)world_41C)->SimQuery_5CD1A0(0x77);
        return 1;
    }
    if (!strcmp(buf, "%chx%%3C%^")) {
        ((TRIBE_World*)world_41C)->SimQuery_5CD1A0(0x75);
        return 1;
    }
    if (!strcmp(buf, "w>%^+!%^")) {
        ((TRIBE_World*)world_41C)->SimQuery_5CD1A0(0x76);
        return 1;
    }
    return 0;
}
#pragma function(strcpy)
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#pragma intrinsic(strcpy)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#ifndef MATCHED_NATIVE
#define CFG_5B9DF0 ((T5B9DF0Cfg*)g_comm_handler_664520)
#endif
#ifndef MATCHED_NATIVE
#define CHAT_5B9DF0 ((S422D50*)g_chat_log_664524)
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5B9DF0)
void TRIBE_Game::M_5B9DF0()
{
    g_panel_system_66ea48.SetCurrentPanel_49F770("Blank Screen", 0);
    if (M_422180((int)"FORCE800")) {
        fullScreen_5C = 1;
        Resize_421FC0(800, 600);
    } else
        M_421F20();
    InvalidateRect(hwnd_28, 0, 1);
    M_41F8A0();
    if (g_664544) {
        if (g_75ff34)
            g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
        else
            g_panel_system_66ea48.SetCurrentPanel_49F770("Combat Comparison Run Screen", 0);
    } else {
        T5B9DF0Snd* s = (T5B9DF0Snd*)music_84;
        if (s && !s->busy_128) {
            unsigned char st = s->state_104;
            if (st == 1)
                s->PlayRange_499020(2, s->track_248 - 1, 1, 0, 0);
            else if (st == 2)
                s->PlayRange_499020(1, s->track_248, 1, 0, 0);
            else if (st == 3)
                s->PlayRange_499020(1, s->track_248, 1, 0, 0);
            else if (st == 4)
                s->PlayRange_499020(1, s->track_248, 1, 0, 0);
            field_1494 = 0;
        }
        g_panel_system_66ea48.SetCurrentPanel_49F770("Game Screen", 0);
        g_panel_system_66ea48.DestroyPanel_49F960("Multiplayer");
    }
    g_panel_system_66ea48.DestroyPanel_49F960("Status Screen");
    SetGameMode_00C(4);
    int i;
    if (Get9AA_4217C0() && CFG_5B9DF0->M_42D490()) {
        for (i = 1; i < 9; i++) {
            if (CFG_5B9DF0->M_42D580(i) == 3 || CFG_5B9DF0->M_42D580(i) == 0) {
                int p = Get_422210(i);
                if (p > 0 && p < world_41C->player_count_48)
                    world_41C->players_4c[p]->CmdResign_4AE350(i, 1);
            }
        }
    }
    Clear_41C7A0();
    if (Get9A9_4217B0() == 1)
        Hook_41F730(0, 0);
    pausedByFocus_B38 = 0;
    if (!CFG_5B9DF0->Get1E31_432100() && CFG_5B9DF0->field_1610->count_4 <= 0) {
        CHAT_5B9DF0->ClearLines_422D00();
        for (i = 0; i < 9; i++) {
            int p = Get_422210(i);
            if (p > 0 && p == world_41C->curr_player_94)
                CHAT_5B9DF0->SetChatTo_422D50(i, 1);
        }
    }
    if (!g_664544 && CFG_5B9DF0->field_1610->count_4 <= 0 && mousePtr_1E8 && appActive_30
        && !IsIconic(hwnd_28))
        mousePtr_1E8->Center_48B540();
    Get9AA_4217C0();
    Hook_421EC0();
}
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#undef CFG_5B9DF0
#undef CHAT_5B9DF0
#pragma intrinsic(strcpy)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5BA080)
int TRIBE_Game::M_5BA080(char* name, int a2)
{
    Hook_421E60();
    g_75ff35 = 0;
    g_panel_system_66ea48.SetCurrentPanel_49F770("Blank Screen", 0);
    M_421F20();
    g_panel_system_66ea48.DestroyPanel_49F960("Scenario Editor Screen");
    g_panel_system_66ea48.DestroyPanel_49F960("Main Menu");
    T5BA080Edit* ed = new T5BA080Edit(name, a2);
    if (ed == 0 || ed->field_dc != 0) {
        g_panel_system_66ea48.DestroyPanel_49F960("Scenario Editor Screen");
        g_panel_system_66ea48.DestroyPanel_49F960("Status Screen");
        Hook_421EC0();
        if (OpenEditor_5B50D0(0) == 0)
            M_41F5F0();
        return 0;
    }
    if (music_84) {
        ((C_cluster_498AD0*)music_84)->Forget_499660();
        field_1494 = 0;
    }
    g_panel_system_66ea48.SetCurrentPanel_49F770("Scenario Editor Screen", 0);
    g_panel_system_66ea48.DestroyPanel_49F960("Scenario Editor Open");
    g_panel_system_66ea48.DestroyPanel_49F960("Scenario Editor Menu");
    g_panel_system_66ea48.DestroyPanel_49F960("Status Screen");
    if (mousePtr_1E8 && appActive_30 && !IsIconic(hwnd_28))
        mousePtr_1E8->Center_48B540();
    Hook_421EC0();
    return 1;
}
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#pragma intrinsic(strcpy)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5BA220)
void TRIBE_Game::PackOptions_5BA220()
{
    T5BA220Pack p;
    T5BA220Read r;
    if (comm_1B0 == 0)
        return;
    GetOptions_4215B0((int)&r.o);
    ReadSettings_5BAC30((int)&r.s);
    p.b04 = r.o.b04;
    p.b8a = r.o.b8a;
    p.b9a = r.o.b9a;
    p.b9b = r.o.b9b;
    p.ba5 = r.o.ba5;
    p.ba6 = r.o.ba6;
    p.bac = r.o.bac;
    p.f00 = r.s.f00;
    p.f04 = r.s.f04;
    p.f08 = r.s.f08;
    p.f14 = r.s.f14;
    p.f18 = r.s.f18;
    p.b5f = r.s.b5f;
    p.b60 = r.s.b60;
    p.b61 = r.s.b61;
    p.f64 = r.s.f64;
    p.f68 = r.s.f68;
    p.b6d = r.s.b6d;
    p.b6e = r.s.b6e;
    p.b6f = r.s.b6f;
    int i;
    for (i = 0; i < 8; i++) {
        p.b91[i] = r.o.b91[i];
        p.b1c[i] = r.s.b1c[i];
        p.b55[i] = r.s.b55[i];
    }
    p.i28[0].lo = r.s.i28[0];
    p.i28[0].hi = r.s.i28[1];
    p.i28[1].lo = r.s.i28[2];
    p.i28[1].hi = r.s.i28[3];
    p.i28[2].lo = r.s.i28[4];
    p.i28[2].hi = r.s.i28[5];
    p.i28[3].lo = r.s.i28[6];
    p.i28[3].hi = r.s.i28[7];
    p.b4c[0].lo = r.s.b4c[0];
    p.b4c[0].hi = r.s.b4c[1];
    p.b4c[1].lo = r.s.b4c[2];
    p.b4c[1].hi = r.s.b4c[3];
    p.b4c[2].lo = r.s.b4c[4];
    p.b4c[2].hi = r.s.b4c[5];
    p.b4c[3].lo = r.s.b4c[6];
    p.b4c[3].hi = r.s.b4c[7];
    p.b9c[0] = r.o.b9c[0];
    p.b9c[1] = r.o.b9c[1];
    p.b9c[2] = r.o.b9c[2];
    p.b9c[3] = r.o.b9c[3];
    p.b9c[4] = r.o.b9c[4];
    p.b9c[5] = r.o.b9c[5];
    p.b9c[6] = r.o.b9c[6];
    p.b9c[7] = r.o.b9c[7];
    if (r.o.fa8 == 1.0f)
        p.speed = 1;
    else if (r.o.fa8 == 2.0f)
        p.speed = 3;
    else
        p.speed = 2;
    if (p.b04) {
        p.name_off = 0x34;
        p.name_len = (unsigned char)strlen(r.o.name_05);
    } else {
        p.name_len = 0;
        p.name_off = 0;
    }
    int size = p.name_len + 0x35;
    char* buf = (char*)sub_5F8F80(size);
    if (buf == 0)
        return;
    memcpy(buf, &p, 0x34);
    if (p.name_len > 0)
        memcpy(buf + p.name_off, r.o.name_05, p.name_len + 1);
    ((T5BA220Sink*)comm_1B0)->SetHostOptions_42FAE0(buf, size);
    sub_5F90B0(buf);
}
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#pragma intrinsic(strcpy)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5BA5C0)
void TRIBE_Game::ApplyOptions_5BA5C0()
{
    char name[260];
    unsigned int size;
    if (comm_1B0 == 0)
        return;
    size = 0;
    T5BA220Pack* p = ((T5BA220Sink*)comm_1B0)->GetHostOptions_42FB70(&size);
    if (p == 0 || size < 0x34)
        return;
    Set928_421A60(p->b04);
    Set9AE_421B40(p->b8a);
    Set9BE_421C20(p->b9a);
    Set9BF_421710(p->b9b);
    if (p->ba5)
        SetC9_421CF0();
    else
        ClearC9_421D30();
    if (p->ba6)
        SetCA_421D00();
    else
        ClearCA_421D40();
    Set9D0_421B60(p->bac);
    M_5BAD80(p->f00);
    M_5BAEC0(p->f04);
    int id = 0;
    switch (field_11D4) {
    case 9: id = 0x2a7b; break;
    case 10: id = 0x2a7c; break;
    case 11: id = 0x2a7d; break;
    case 12: id = 0x2a7e; break;
    case 13: id = 0x2a7f; break;
    case 14: id = 0x2a80; break;
    case 15: id = 0x2a81; break;
    case 16: id = 0x2a82; break;
    case 17: id = 0x2a83; break;
    case 18: id = 0x2a84; break;
    case 19: id = 0x2a85; break;
    case 20: id = 0x2a86; break;
    case 21: id = 0x2a87; break;
    case 22: id = 0x2a88; break;
    case 23: id = 0x2a89; break;
    case 24: id = 0x2a8a; break;
    }
    if (id)
        M_5BAEE0(GetStringStatic_020(id));
    else
        M_5BAEE0(g_662be0);
    SetInt_5BAD60(p->f08);
    Set_5BAF70(p->f14, (short)p->f18);
    SetByte_5BB180(p->b5f);
    SetByte_5BB190(p->b60);
    SetByte_5BB1A0(p->b61);
    SetInt_5BB1B0(p->f64);
    SetInt_5BB1C0(p->f68);
    SetByte_5BB1E0(p->b6d);
    SetByte_5BB1F0(p->b6e);
    SetByte_5BB200(p->b6f);
    for (int i = 0; i < 8; i++) {
        Set_421C00(i, p->b91[i]);
        SetByte_5BAFA0(i, p->b1c[i]);
        SetByte2_5BB040(i, p->b55[i]);
    }
    SetInt_5BAFD0(0, p->i28[0].lo);
    SetInt_5BAFD0(1, p->i28[0].hi);
    SetInt_5BAFD0(2, p->i28[1].lo);
    SetInt_5BAFD0(3, p->i28[1].hi);
    SetInt_5BAFD0(4, p->i28[2].lo);
    SetInt_5BAFD0(5, p->i28[2].hi);
    SetInt_5BAFD0(6, p->i28[3].lo);
    SetInt_5BAFD0(7, p->i28[3].hi);
    Set_5BB000(0, p->b4c[0].lo);
    Set_5BB000(1, p->b4c[0].hi);
    Set_5BB000(2, p->b4c[1].lo);
    Set_5BB000(3, p->b4c[1].hi);
    Set_5BB000(4, p->b4c[2].lo);
    Set_5BB000(5, p->b4c[2].hi);
    Set_5BB000(6, p->b4c[3].lo);
    Set_5BB000(7, p->b4c[3].hi);
    Set_421C30(0, p->b9c[0]);
    Set_421C30(1, p->b9c[1]);
    Set_421C30(2, p->b9c[2]);
    Set_421C30(3, p->b9c[3]);
    Set_421C30(4, p->b9c[4]);
    Set_421C30(5, p->b9c[5]);
    Set_421C30(6, p->b9c[6]);
    Set_421C30(7, p->b9c[7]);
    if (p->speed == 1)
        Set9CC_421CD0(1.0f);
    else if (p->speed == 3)
        Set9CC_421CD0(2.0f);
    else
        Set9CC_421CD0(1.5f);
    Set928_421A60(p->b04);
    if (p->b04) {
        if (p->name_len > 0) {
            if (size >= (unsigned)(p->name_len + p->name_off)) {
                unsigned int len = p->name_len;
                memcpy(name, (char*)p + p->name_off, len);
                name[len] = 0;
                M_421A80(name);
                return;
            }
        }
        M_421A80(g_662be0);
    }
}
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#pragma intrinsic(strcpy)

MATCH_FUNC(0x5BAB10)
void TRIBE_Game::M_5BAB10(int a1)
{
    T5BAB10Settings* s = (T5BAB10Settings*)a1;
    M_5BAD80(s->f00);
    M_5BAEC0(s->f04);
    SetInt_5BAD60(s->f08);
    M_5BAEE0(s->name_70);
    SetInt_5BAF20(s->f0c);
    SetInt_5BAF40(s->f10);
    Set_5BAF70(s->f14, s->f18);
    for (int i = 0; i < 9; i++) {
        SetByte_5BAFA0(i, s->b1c[i]);
        SetInt_5BAFD0(i, s->i28[i]);
        Set_5BB000(i, s->b4c[i]);
        SetByte2_5BB040(i, s->b55[i]);
    }
    SetByte_5BB170(s->b5e);
    SetByte_5BB180(s->b5f);
    SetByte_5BB190(s->b60);
    SetByte_5BB1A0(s->b61);
    SetInt_5BB1B0(s->f64);
    SetInt_5BB1C0(s->f68);
    SetByte_5BB1D0(s->b6c);
    SetByte_5BB1E0(s->b6d);
    SetByte_5BB1F0(s->b6e);
    SetByte_5BB200(s->b6f);
}

// 0x5BAC30 — read the game settings back into a 0x5BAB10 block via the getters.
MATCH_FUNC(0x5BAC30)
void TRIBE_Game::ReadSettings_5BAC30(int a1)
{
    T5BAB10Settings* s = (T5BAB10Settings*)a1;
    s->f00 = Get_5BAD70();
    s->f04 = Get_5BAEA0();
    s->f08 = Get_5BAD50();
    strcpy(s->name_70, Get_5BAEB0());
    s->f0c = Get_5BAF10();
    s->f10 = Get_5BAF30();
    s->f14 = Get_5BAF50();
    s->f18 = Get_5BAF60();
    for (int i = 0; i < 9; i++) {
        s->b1c[i] = GetId_5BAF90(i);
        s->i28[i] = Get_5BAFC0(i);
        s->b4c[i] = Get_5BAFF0(i);
        s->b55[i] = Get_5BB030(i);
    }
    s->b5e = Get_5BB0D0();
    s->b5f = Get_5BB0E0();
    s->b60 = Get_5BB0F0();
    s->b61 = Get_5BB100();
    s->f64 = Get_5BB110();
    s->f68 = Get_5BB120();
    s->b6c = Get_5BB130();
    s->b6d = Get_5BB140();
    s->b6e = Get_5BB150();
    s->b6f = Get_5BB160();
}

MATCH_FUNC(0x5BAD50)
int TRIBE_Game::Get_5BAD50()
{
    return this->field_11D8;
}

MATCH_FUNC(0x5BAD60)
void TRIBE_Game::SetInt_5BAD60(int v)
{
    this->field_11D8 = v;
}

MATCH_FUNC(0x5BAD70)
int TRIBE_Game::Get_5BAD70()
{
    return this->field_11D0;
}

// 0x5BAD80 — grouped nested switch: the +0x11D4 value offset by 0xA selects
// one of two inner dimension switches on the argument; cases map a1 0..5 to
// byte-written dimension triples through +0x11D0.
// Byte-exact already: all 288 COMDAT bytes (213 code + padding + the 14-byte
// switch index table + both jump tables) equal the original at 0x5BAD80, and
// every jump-table / $L relocation resolves to the original target (checked
// 2026-11 against the obj's relocs). It stays WIP only because match.py's tail
// check accepts masked relocs or nop/cc padding after the catalog size, and
// the index table bytes (00 01 01 ...) are neither. Promote once match.py
// compares the tail against the original bytes.
MATCH_FUNC(0x5BAD80)
void TRIBE_Game::M_5BAD80(int a1)
{
    int v = field_11D4 - 0xa;
    field_11D0 = a1;
    switch (v)
    {
    case 0:
    case 6:
    case 9:
    case 11:
    case 13:
        switch (a1)
        {
        case 0: M_421B10(0x90, 0x90, 8); return;
        case 1: M_421B10(0xa8, 0xa8, 8); return;
        case 2: M_421B10(0xc8, 0xc8, 8); return;
        case 3: M_421B10(0xdc, 0xdc, 8); return;
        case 4: M_421B10(0xf0, 0xf0, 8); return;
        case 5: M_421B10(0xff, 0xff, 8); return;
        default: return;
        }
    default:
        switch (a1)
        {
        case 0: M_421B10(0x78, 0x78, 8); return;
        case 1: M_421B10(0x90, 0x90, 8); return;
        case 2: M_421B10(0xa8, 0xa8, 8); return;
        case 3: M_421B10(0xc8, 0xc8, 8); return;
        case 4: M_421B10(0xdc, 0xdc, 8); return;
        case 5: M_421B10(0xf0, 0xf0, 8); return;
        default: return;
        }
    }
}

MATCH_FUNC(0x5BAEA0)
int TRIBE_Game::Get_5BAEA0()
{
    return this->field_11D4;
}

MATCH_FUNC(0x5BAEB0)
char* TRIBE_Game::Get_5BAEB0()
{
    return (char*)this + 0x1240;
}

MATCH_FUNC(0x5BAEC0)
void TRIBE_Game::M_5BAEC0(int a1)
{
    int old = field_11D0;
    field_11D4 = a1;
    M_5BAD80(old);
}

MATCH_FUNC(0x5BAEE0)
void TRIBE_Game::M_5BAEE0(char* src)
{
    strcpy((char*)this + 0x1240, src);
}

MATCH_FUNC(0x5BAF10)
int TRIBE_Game::Get_5BAF10()
{
    return this->field_11DC;
}

MATCH_FUNC(0x5BAF20)
void TRIBE_Game::SetInt_5BAF20(int v)
{
    this->field_11DC = v;
}

MATCH_FUNC(0x5BAF30)
int TRIBE_Game::Get_5BAF30()
{
    return this->field_11E0;
}

MATCH_FUNC(0x5BAF40)
void TRIBE_Game::SetInt_5BAF40(int v)
{
    this->field_11E0 = v;
}

MATCH_FUNC(0x5BAF50)
int TRIBE_Game::Get_5BAF50()
{
    return this->field_11E4;
}

MATCH_FUNC(0x5BAF60)
int TRIBE_Game::Get_5BAF60()
{
    return this->field_11E8;
}

MATCH_FUNC(0x5BAF70)
void TRIBE_Game::Set_5BAF70(int a, int b)
{
    field_11E4 = a;
    field_11E8 = b;
}

MATCH_FUNC(0x5BAF90)
int TRIBE_Game::GetId_5BAF90(int index)
{
    return *(unsigned char*)((char*)this + 0x11ec + index);
}

MATCH_FUNC(0x5BAFA0)
void TRIBE_Game::SetByte_5BAFA0(int index, int v)
{
    array_11EC[index] = v;
}

MATCH_FUNC(0x5BAFC0)
int TRIBE_Game::Get_5BAFC0(int index)
{
    return array_11F8[index];
}

MATCH_FUNC(0x5BAFD0)
void TRIBE_Game::SetInt_5BAFD0(int index, int v)
{
    array_11F8[index] = v;
}

MATCH_FUNC(0x5BAFF0)
int TRIBE_Game::Get_5BAFF0(int index)
{
    return *(unsigned char*)((char*)this + 0x121c + index);
}

// 0x5BB000: reassigning the int parameter a3 gives the full-register copy.
MATCH_FUNC(0x5BB000)
int TRIBE_Game::Set_5BB000(int a2, int a3)
{
    if (a2 == 1) {
        if (a3 == 1)
            a3 = a2;
    }
    ((char*)this)[a2 + 4636] = a3;
    return a2;
}

MATCH_FUNC(0x5BB030)
int TRIBE_Game::Get_5BB030(int index)
{
    return *(unsigned char*)((char*)this + 0x1225 + index);
}

MATCH_FUNC(0x5BB040)
void TRIBE_Game::SetByte2_5BB040(int index, int v)
{
    *((unsigned char*)this + 0x1225 + index) = v;
}

MATCH_FUNC(0x5BB060)
char* TRIBE_Game::M_5BB060(int index)
{
    return (char*)this + 0x10a8 + index * 31;
}

// 0x5BB080 — clear or copy the 0x1F-stride record at +0x10A8.
MATCH_FUNC(0x5BB080)
void TRIBE_Game::SetRecord_5BB080(int a1, char* a2)
{
    if (a2 == 0) {
        *((char*)this + a1 * 0x1f + 0x10a8) = 0;
    } else {
        char* rec = (char*)this + a1 * 0x1f;
        sub_5FCB40(rec + 0x10a8, a2, 0x1e);
        *(rec + 0x10c6) = 0;
    }
}

MATCH_FUNC(0x5BB0D0)
int TRIBE_Game::Get_5BB0D0()
{
    return this->f_122e;
}

MATCH_FUNC(0x5BB0E0)
int TRIBE_Game::Get_5BB0E0()
{
    return this->f_122f;
}

MATCH_FUNC(0x5BB0F0)
int TRIBE_Game::Get_5BB0F0()
{
    return this->f_1230;
}

MATCH_FUNC(0x5BB100)
int TRIBE_Game::Get_5BB100()
{
    return this->f_1231;
}

MATCH_FUNC(0x5BB110)
int TRIBE_Game::Get_5BB110()
{
    return this->f_1234;
}

MATCH_FUNC(0x5BB120)
int TRIBE_Game::Get_5BB120()
{
    return this->f_1238;
}

MATCH_FUNC(0x5BB130)
int TRIBE_Game::Get_5BB130()
{
    return this->f_123c;
}

MATCH_FUNC(0x5BB140)
unsigned char TRIBE_Game::Get_5BB140()
{
    return this->f_123d;
}

MATCH_FUNC(0x5BB150)
unsigned char TRIBE_Game::Get_5BB150()
{
    return this->f_123e;
}

MATCH_FUNC(0x5BB160)
unsigned char TRIBE_Game::Get_5BB160()
{
    return this->f_123f;
}

MATCH_FUNC(0x5BB170)
void TRIBE_Game::SetByte_5BB170(int v)
{
    this->f_122e = v;
}

MATCH_FUNC(0x5BB180)
void TRIBE_Game::SetByte_5BB180(int v)
{
    this->f_122f = v;
}

MATCH_FUNC(0x5BB190)
void TRIBE_Game::SetByte_5BB190(int v)
{
    this->f_1230 = v;
}

MATCH_FUNC(0x5BB1A0)
void TRIBE_Game::SetByte_5BB1A0(int v)
{
    this->f_1231 = v;
}

MATCH_FUNC(0x5BB1B0)
void TRIBE_Game::SetInt_5BB1B0(int v)
{
    this->f_1234 = v;
}

MATCH_FUNC(0x5BB1C0)
void TRIBE_Game::SetInt_5BB1C0(int v)
{
    this->f_1238 = v;
}

MATCH_FUNC(0x5BB1D0)
void TRIBE_Game::SetByte_5BB1D0(int v)
{
    this->f_123c = v;
}

MATCH_FUNC(0x5BB1E0)
void TRIBE_Game::SetByte_5BB1E0(unsigned char v)
{
    this->f_123d = v;
}

MATCH_FUNC(0x5BB1F0)
void TRIBE_Game::SetByte_5BB1F0(unsigned char v)
{
    this->f_123e = v;
}

MATCH_FUNC(0x5BB200)
void TRIBE_Game::SetByte_5BB200(unsigned char v)
{
    this->f_123f = v;
}

MATCH_FUNC(0x5BB210)
void TRIBE_Game::SetByte_5BB210(unsigned char v)
{
    this->field_1ADC = v;
}

MATCH_FUNC(0x5BB220)
void TRIBE_Game::SetInt_5BB220(int v)
{
    this->field_1AE0 = v;
}

MATCH_FUNC(0x5BB230)
unsigned char* TRIBE_Game::Clear_5BB230()
{
    g_75fdc4 = 0;
    return &g_75fdc4;
}

// 0x5BB240 — message-id dispatch on the object passed as the first argument:
// ids 0x201/0x204 call 0x5B4B10(1) and return 0 when the +0x1D8 state is 1;
// id 7 runs one of 0x421E60/0x421EC0 based on the +0x200 flag; id 0x200
// prints code 0 through 0x61C284 when the state is 1; every other path falls
// through to 0x41FAC0 with the same five arguments and returns its result.
MATCH_FUNC(0x5BB240)
int __stdcall sub_5BB240(TRIBE_Game* a1, int a2, unsigned int a3, int a4, int a5)
{
    switch (a3)
    {
    case 0x201:
    case 0x204:
        if (a1->gameMode_1D8 == 1)
        {
            a1->Hook_5B4B10(1);
            return 0;
        }
        break;
    case 7:
        if (a1->field_200 == 0)
            a1->Hook_421E60();
        else
            a1->Hook_421EC0();
        break;
    case 0x200:
        if (a1->gameMode_1D8 == 1)
            g_61C284(0);
        break;
    }
    return sub_41FAC0(a1, a2, a3, a4, a5);
}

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#pragma intrinsic(memset)
// 0x5BB2D0 (vtable slot +0xD0) — the menu/game idle tick. (1) When the
// 0x75FF3C media object reports done (0x501950), end it via 0x5B4B10(1).
// (2) Lobby gate +0x1C58: within 30 s of +0x1C5C refresh the game's +0x15F0
// config block (0x433ED0); past it clear the gate and either open a new
// 0x7F0-byte 0x4F2390 screen (message 0x3338, panels 0x6547B4/0x64D90C) when
// config +0x17C is 0, or switch panels 0x6504E8/0x64D90C and post the 0x7DF
// string on the 0x49F620 screen when 0x664538 is set. (3) Run the base tick
// 0x420450; if it fired and +0x1C54 isn't already set, set it and by mode
// +0x1D8: 1 = poll the +0x1460 window once a second (message 0x46A) and end
// the video on "" / 0x65D8BC or forward 0x855 on 0x65DBC8; 3 = 0x5B9DF0 when
// the menu is busy, else every 0.5 s rebuild the player-list text (string
// 0x454 + names of players 1..8) into the 0x655084 panel; 4/5/6 = one-shot
// 0x75FF35 scene rescan, then the +0x149C 0x4DB890 refresh. Clears +0x1C54
// and returns the tick result. The native build keeps its own host path.
// `i = 1` sits just before the +0x1C54 store: that's what keeps the constant
// 1 in ebx for the whole function as VC6 did.
MATCH_FUNC(0x5BB2D0)
int TRIBE_Game::Idle_5BB2D0()
{
#ifdef MATCHED_NATIVE
    ++g_cvt_idle_hits;
    char* self = (char*)this;
    int v2 = 1;
    void* bulk = GuestPtr(0x75ff3c);
    if (bulk != 0 && ((S50GetBulk*)bulk)->Get_501950() != 0)
        Hook_5B4B10(1);

    if (*(int*)(self + 0x1c58) != 0)
    {
        if ((int)cv_61c3c8() - *(int*)(self + 0x1c5c) <= 0x7530)
        {
            int cfg = g_comm_handler_664520 != 0 ? *(int*)(g_comm_handler_664520 + 1404 * 4) : 0;
            if (cfg != 0)
                Receive_433ED0((void*)(size_t)cfg);
        }
        else
        {
            *(int*)(self + 0x1c58) = 0;
            int cfg = g_comm_handler_664520 != 0 ? *(int*)(g_comm_handler_664520 + 1404 * 4) : 0;
            if (cfg != 0 && *(int*)(cfg + 380) == 0)
                Hook_5F8F60(2032);
            g_panel_system_66ea48.SetCurrentPanel_49F770((const char*)*(int*)g_str_mp_setup_screen_6504E8, 0);
            g_panel_system_66ea48.DestroyPanel_49F960((const char*)*(int*)g_str_status_screen_64D90C);
            if (g_low_memory_664538 != 0)
            {
                if (g_panel_system_66ea48.GetCurrentPanel_49F620() != 0)
                {
                    char* v3 = ((RGE_Base_Game*)(void*)this)->RGE_Base_Game::GetStringStatic_41C900((int)(size_t)this);
                    MessageBox_4A5D40((int)(size_t)v3, (char*)ADDR(0x7df), 0, 400, 190);
                }
                g_low_memory_664538 = 0;
            }
        }
    }

    int result = ((RGE_Base_Game*)(void*)this)->RGE_Base_Game::Idle_420450();
    int v15 = result;
    if (result != 0)
    {
        if (*(int*)(self + 0x1c54) != 0)
            return 0;
        int v6 = *(int*)(self + 0x1d8);
        *(int*)(self + 0x1c54) = 1;
        if (v6 != 1 || *(int*)(self + 0x1460) == 0)
        {
            if (v6 == 3)
            {
                if (Hook_42F640(*(void**)(self + 0x1b0)) != 0)
                {
                    Hook_5B9DF0(this);
                }
                else if ((int)cv_61c3c8() - g_75FF50 >= 0x1f4)
                {
                    char v17[2304];
                    ((RGE_Base_Game*)(void*)this)->RGE_Base_Game::GetString_41C920(
                        1108, v17, 2304);
                    strcat(v17, g_str_x_652D84);
                    do
                    {
                        void* sub = *(void**)(self + 0x1b0);
                        if (v2 != ((C_cluster_42A9F0*)sub)->GetMe_42D470()
                            && IsHumanPlayer_42D610(sub, v2) != 0)
                        {
                            strcat(v17, g_str_x_652D84);
                            strcat(v17, PlayerLabel_425530(sub, v2));
                        }
                        ++v2;
                    } while (v2 < 9);
                    void* v7 = FindPanel_49F630(*(int*)g_str_multiplayer_wait_screen_655084);
                    if (v7 != 0)
                        ((S4FFDE0*)v7)->SetText_4FFDE0((int)(size_t)v17);
                    g_75FF50 = (int)cv_61c3c8();
                }
            }
            else if ((v6 == 4 || v6 == 6 || v6 == 5)
                     && g_6645B4 == 0)
            {
                if (g_75ff35 != 0)
                {
                    g_75ff35 = 0;
                    int base = g_comm_handler_664520;
                    if (base != 0 && ((S42D490*)base)->IsHost_42D490() != 0)
                    {
                        int v8 = *(int*)(self + 0x41c);
                        if (v8 != 0 && *(int*)(v8 + 504) == 0)
                        {
                            Hook_421E60();
                            int v9 = *(int*)(self + 0x41c);
                            if (*(short*)(v9 + 72) > 1)
                            {
                                do
                                {
                                    void* v10 = *(void**)(*(int*)(v9 + 76) + 4 * v2);
                                    if (((S48F970Get*)v10)->Get_48F970() != 0
                                        && *(int*)((char*)v10 + 1050 * 4) == 0)
                                    {
                                        if (*(int*)(*(int*)(self + 0x41c) + 504) == 0)
                                        {
                                            int i;
                                            for (i = 0; i < *(short*)(self + 0x88); ++i)
                                            {
                                                void* v12 = *(void**)(*(int*)(self + 0x8c) + 4 * i);
                                                if (v12 != 0 && IsPlaying_520C40(v12) != 0)
                                                    Stop_520BA0(v12);
                                            }
                                            int v13 = *(int*)(self + 0x41c);
                                            int j;
                                            for (j = 0; j < *(short*)(v13 + 56); ++j)
                                            {
                                                if (*(void**)(*(int*)(v13 + 60) + 4 * j) != 0)
                                                    Stop_5200A0();
                                                v13 = *(int*)(self + 0x41c);
                                            }
                                            InitScripts_5C9A50((void*)(size_t)*(int*)(self + 0x41c));
                                        }
                                        Hook_Vt16(v10);
                                    }
                                    v9 = *(int*)(self + 0x41c);
                                    ++v2;
                                } while (v2 < *(short*)(v9 + 72));
                            }
                            if (*(int*)(*(int*)(self + 0x41c) + 504) != 0)
                                ResetScripts_5C9DC0();
                        }
                    }
                }
                if (*(int*)(self + 0x149c) != 0)
                    Tick_4DB890();
            }
        }
        else
        {
            if ((int)cv_61c3c8() - *(int*)(self + 0x1470) >= 0x3e8)
            {
                char lParam[100];
                void* hwnd = *(void**)(self + 0x1460);
                Hook_SendMessageA(hwnd, 0x46a, 0x64, (int)(size_t)lParam);
                char* expect = (char*)GuestPtr(0x65d8bc);
                if (lParam[0] == 0 || strcmp(lParam, expect) == 0)
                {
                    Hook_5B4B10(1);
                }
                else if (*(int*)(self + 0x146c) == 0
                         && strcmp(lParam, (char*)GuestPtr(0x65dbc8)) == 0)
                {
                    Hook_SendMessageA(hwnd, 0x855, 0, 0);
                    *(int*)(self + 0x1470) = (int)cv_61c3c8();
                    goto idle_done;
                }
                *(int*)(self + 0x1470) = (int)cv_61c3c8();
            }
        }
    idle_done:
        result = v15;
        *(int*)(self + 0x1c54) = 0;
    }
    return result;
#else
    int i;
    if (g_75ff3c != 0 && ((S50GetBulk*)g_75ff3c)->Get_501950() != 0)
        Hook_5B4B10(1);
    if (field_1C58 != 0)
    {
        if (timeGetTime() - lobbyTick_1C5C > 0x7530)
        {
            field_1C58 = 0;
            if (((T1B0*)g_comm_handler_664520)->Get15F0()->field_17c == 0)
            {
                T4F2390* p = new T4F2390();
                if (p != 0 && p->field_dc == 0)
                {
                    ((S4FFE00*)p)->SetTextId_4FFE00(0x3338);
                    g_panel_system_66ea48.SetCurrentPanel_49F770(g_str_main_error_screen_6547B4, 0);
                    g_panel_system_66ea48.DestroyPanel_49F960(g_str_status_screen_64D90C);
                }
            }
            else
            {
                g_panel_system_66ea48.SetCurrentPanel_49F770(g_str_mp_setup_screen_6504E8, 0);
                g_panel_system_66ea48.DestroyPanel_49F960(g_str_status_screen_64D90C);
                if (g_664538 != 0)
                {
                    T4A5D40* scr = (T4A5D40*)PANELS_5BB->GetCurrentPanel_49F620();
                    if (scr != 0)
                        scr->MessageBox_4A5D40(GetStringStatic_020(0x7df), 0, 400, 0xbe, 1);
                    g_664538 = 0;
                }
            }
        }
        else
        {
            T15F0* cfg = ((T1B0*)g_comm_handler_664520)->Get15F0();
            if (cfg != 0)
                ((T5BB_Cfg*)cfg)->Receive_433ED0();
        }
    }
    int result = ((RGE_Base_Game*)(void*)this)->RGE_Base_Game::Idle_420450();
    if (result == 0)
        return result;
    if (field_1C54 != 0)
        return 0;
    i = 1;
    field_1C54 = 1;
    if (gameMode_1D8 == 1 && videoWnd_1460 != 0)
    {
        if (timeGetTime() - pollStamp_1470 >= 1000)
        {
            char reply[100];
            SendMessageA(videoWnd_1460, 0x46a, 100, (int)reply);
            if (reply[0] == 0 || strcmp(reply, g_str_stopped_65D8BC) == 0)
                Hook_5B4B10(1);
            else if (field_146c == 0 && strcmp(reply, g_str_paused_65DBC8) == 0)
            {
                SendMessageA(videoWnd_1460, 0x855, 0, 0);
                pollStamp_1470 = timeGetTime();
                goto done;
            }
            pollStamp_1470 = timeGetTime();
        }
    }
    else if (gameMode_1D8 == 3)
    {
        if (MENU_5BB->M_42F640() != 0)
            M_5B9DF0();
        else if (timeGetTime() - g_75ff50 >= 500)
        {
            char text[2304];
            GetString_41C920(0x454, text, 0x900);
            strcat(text, g_str_x_652D84);
            do
            {
                if (i != MENU_5BB->Get_42D470() && MENU_5BB->IsHumanPlayer_42D610(i) != 0)
                {
                    strcat(text, g_str_x_652D84);
                    strcat(text, MENU_5BB->PlayerLabel_425530(i));
                }
                i++;
            } while (i < 9);
            T5BB_Text* t = (T5BB_Text*)PANELS_5BB->FindPanel_49F630(g_str_multiplayer_wait_screen_655084);
            if (t != 0)
                t->SetText_4FFDE0(text);
            g_75ff50 = timeGetTime();
        }
    }
    else if ((gameMode_1D8 == 4 || gameMode_1D8 == 6 || gameMode_1D8 == 5) && g_6645b4 == 0)
    {
        if (g_75ff35 != 0)
        {
            g_75ff35 = 0;
            if (GAME_5BB != 0 && GAME_5BB->M_42D490() != 0
                && SCENE_5BB != 0 && SCENE_5BB->field_1f8 == 0)
            {
                Hook_421E60();
                for (; i < SCENE_5BB->count_48; i++)
                {
                    T5BB_Player* pl = SCENE_5BB->players_4c[i];
                    if (pl->Get_48F970() != 0 && *(int*)((char*)pl + 0x1068) == 0)
                    {
                        if (SCENE_5BB->field_1f8 == 0)
                        {
                            int k;
                            for (k = 0; k < soundCount_88; k++)
                            {
                                T5BB_Unit* u = ((T5BB_Unit**)sounds_8C)[k];
                                if (u != 0 && u->IsPlaying_520C40() != 0)
                                    ((T5BB_Unit**)sounds_8C)[k]->Stop_520BA0();
                            }
                            for (k = 0; k < SCENE_5BB->count_38; k++)
                            {
                                if (SCENE_5BB->objs_3c[k] != 0)
                                    SCENE_5BB->objs_3c[k]->Stop_5200A0();
                            }
                            SCENE_5BB->InitScripts_5C9A50();
                        }
                        pl->Update_10();
                    }
                }
                if (SCENE_5BB->field_1f8 != 0)
                    SCENE_5BB->ResetScripts_5C9DC0();
            }
        }
        if (screen_game_149c != 0)
            ((T5BB_Ui*)screen_game_149c)->Tick_4DB890();
    }
done:
    field_1C54 = 0;
    return result;
#endif
}
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#pragma function(memset)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#pragma intrinsic(memset)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5BB840)
int TRIBE_Game::Repaint_5BB840(int a1, int a2, int a3, int a4)
{
    int r = 1;
    if (gameMode_1D8 == 1) {
        if (videoWnd_1460 != 0 && field_1480 == 0)
            SendMessageA(videoWnd_1460, 0x476, 0, 0);
    } else
        r = OnQueryNewPalette_420E40(a1, a2, a3, a4);
    return r;
}
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#pragma function(memset)

// 0x5BB8A0 — 4-argument reset handler: forward the arguments to the base
// 0x420BE0 init, then when the +0x1D8 state is 1 and the +0x1460 handle is
// present, toggle the +0x146C flag through the 0x61C2F4 printer with code
// 0x855 when the third argument is 1 (clearing the flag) or 0x809 otherwise
// (setting it); every path returns 1.
MATCH_FUNC(0x5BB8A0)
int TRIBE_Game::OnActivateApp_5BB8A0(int a1, int a2, int a3, int a4)
{
    OnActivateApp_420BE0(a1, a2, a3, a4);
    if (gameMode_1D8 != 1)
        return 1;
    if (videoWnd_1460 == 0)
        return 1;
    if (a3 == 1)
    {
        if (field_146c == 0)
            return 1;
        g_61C2F4(videoWnd_1460, 0x855, 0, 0);
        field_146c = 0;
    }
    else
    {
        if (field_146c != 0)
            return 1;
        g_61C2F4(videoWnd_1460, 0x809, 0, 0);
        field_146c = 1;
    }
    return 1;
}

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#ifndef MATCHED_NATIVE
#define COMM_5BB930 ((T5BB930Comm*)g_comm_handler_664520)
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
// Matched 2026-12-17 (Scripts/guided_search.py, blk 4 -> 0): the restore arm ends
// with its own `UpdateAllPlayers(); return;`. VC6 cross-jumps it into the shared
// tail, but the extra copy keeps `push esi` in the entry block and the restore
// test on memory (`cmp byte [p],bl`); with one shared call the prologue was
// shrink-wrapped below the +0x1C58 early exit.
#pragma intrinsic(memset, strcpy)
MATCH_FUNC(0x5BB930)
void TRIBE_Game::LobbyLaunch_5BB930(char restore)
{
    T5BB930Settings s;
    R439840Hdr hdr;
    T5BB930Setup* p;
    if (field_1C58 == 0)
        return;
    if (restore != 0) {
        if (COMM_5BB930->field_15f0->field_17c == 1)
            M_41F5F0();
        ((Log5BB930a)sub_4378C0)(COMM_5BB930->field_160c, 8, "Got COMM_LOBBY_RESTORE_GAME");
        memset(s.flags_00, 1, sizeof(s.flags_00));
        field_1C58 = 0;
        s.field_0f = 0;
        s.field_10 = 0;
        s.field_11 = 0;
        strcpy(s.name_12, g_662be0);
        s.field_126 = 0;
        memset(s.flags_116, 1, sizeof(s.flags_116));
        s.field_127 = 2;
        s.field_128 = 0;
        s.field_157 = 3;
        s.field_155 = 1;
        s.field_156 = 0;
        s.field_129 = 2;
        s.field_12a = 0;
        s.field_12b = 0;
        s.field_12c = 0;
        s.field_130 = 100;
        s.field_134 = 0;
        s.field_135 = 1;
        s.field_136 = 0;
        s.field_137 = 0;
        s.field_138 = 0;
        s.field_139 = 0;
        s.field_13a = 0;
        s.field_13c = 0;
        s.field_140 = 0;
        s.field_141 = 0;
        s.field_142 = 0;
        s.field_143 = 0;
        s.field_144 = 0;
        s.field_147 = 0;
        s.field_148 = 0;
        s.field_145 = 0;
        s.field_146 = 0;
        s.field_149 = 0;
        s.field_14a = 0;
        s.field_14b = 0;
        s.field_14c = 0;
        s.field_14d = 0;
        s.field_14e = 0;
        s.field_14f = 0xe;
        s.field_150 = 0;
        s.field_151 = 1;
        s.field_152 = 0;
        s.field_153 = 1;
        s.field_154 = 0;
        COMM_5BB930->field_15f0->Presets_434530(&s);
        ((Log5BB930b)sub_4378C0)(COMM_5BB930->field_160c, 8, "Attempting to load header %s", s.name_12);
        int ok = ((TSavedGameList*)g_saved_game_list_66450c)->Load_439C90(&hdr, s.name_12);
        if (!hdr.field_14 || !ok) {
            ((Log5BB930c)sub_4378C0)(COMM_5BB930->field_160c, 8, "Failed: hi.valid %d, hi.validSaveGame %d, retval %d",
                hdr.field_14, hdr.valid_18, ok);
            M_41F5F0();
        }
        if (!hdr.valid_18)
            COMM_5BB930->M_4328E0(1);
        else
            COMM_5BB930->M_4328E0(0);
        char* name = hdr.players_5c4[hdr.me_590].name_10;
        int idx = M_41CE50();
        SetProfileName_41CE90(idx, name);
        COMM_5BB930->SetMyName_42E2F0(name);
        COMM_5BB930->M_4320E0(1);
        Set9BF_421710(1);
        COMM_5BB930->M_432110(s.name_12);
        M_421AF0(1);
        p = (T5BB930Setup*)g_panel_system_66ea48.FindPanel_49F630("MP Setup Screen");
        if (p) {
            p->slot_160();
            p->UpdateSummary_4FB500();
        }
        g_panel_system_66ea48.SetCurrentPanel_49F770("MP Setup Screen", 0);
        g_panel_system_66ea48.DestroyPanel_49F960("Status Screen");
        p = (T5BB930Setup*)g_panel_system_66ea48.FindPanel_49F630("MP Setup Screen");
        if (p)
            p->Load_4F3560(s.name_12);
        COMM_5BB930->UpdateAllPlayers_42F0E0();
        return;
    } else {
        field_1C58 = 0;
        ((Log5BB930a)sub_4378C0)(COMM_5BB930->field_160c, 8, "Got COMM_LOBBY_GAME");
        Set9BF_421710(0);
        M_421AF0(1);
        p = (T5BB930Setup*)g_panel_system_66ea48.FindPanel_49F630("MP Setup Screen");
        if (p) {
            p->slot_160();
            if (COMM_5BB930->M_42D490())
                p->StoreSettings_4FED00();
            p->UpdateSummary_4FB500();
        }
        g_panel_system_66ea48.SetCurrentPanel_49F770("MP Setup Screen", 0);
        g_panel_system_66ea48.DestroyPanel_49F960("Status Screen");
    }
    COMM_5BB930->UpdateAllPlayers_42F0E0();
}
#pragma function(memset, strcpy)
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#undef COMM_5BB930
#pragma function(memset)
#pragma intrinsic(strcpy)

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#ifndef MATCHED_NATIVE
#define COMM_5BB930 ((T5BB930Comm*)g_comm_handler_664520)
#endif
#ifndef MATCHED_NATIVE
#define GAME_5BBD40 ((C_global_664524*)screen_game_149c)
#endif
#ifndef MATCHED_NATIVE
// Matches only in this TU: compiled alone, VC6 duplicates the EH epilogue on
// the mode-3 exits instead of jumping into the shared epilogue tail.
MATCH_FUNC(0x5BBD40)
int TRIBE_Game::CommNotify_5BBD40(int id, int arg)
{
    char text[0x100];
    char msg[0x100];
    char name[0x104];
    C_cluster_4A5CE0* p;
    if (gameMode_1D8 == 3) {
        switch (id) {
        case 0x17B1:
        case 0x17B2:
        case 0x17B3:
        case 0x17B4:
        case 0x17BB:
        case 0x17BF:
            GameOver_5B5360();
            g_panel_system_66ea48.DestroyPanel_49F960("Multiplayer Wait Screen");
            g_panel_system_66ea48.DestroyPanel_49F960("Status Screen");
            p = (C_cluster_4A5CE0*)g_panel_system_66ea48.GetCurrentPanel_49F620();
            if (p != 0)
                p->MessageBoxId_4A5CE0(0x25c9, 0, 0x1c2, 100, 1);
            break;
        case 0x17C8:
            GameOver_5B5360();
            g_panel_system_66ea48.DestroyPanel_49F960("Multiplayer Wait Screen");
            g_panel_system_66ea48.DestroyPanel_49F960("Status Screen");
            p = (C_cluster_4A5CE0*)g_panel_system_66ea48.GetCurrentPanel_49F620();
            if (p != 0)
                p->MessageBoxId_4A5CE0(0x25f6, 0, 0x1c2, 100, 1);
            break;
        case 0x17B5:
        case 0x17C0:
            RebuildScreens_048();
            M_421AD0(1);
            GameOver_5B5360();
            g_panel_system_66ea48.DestroyPanel_49F960("Multiplayer Wait Screen");
            g_panel_system_66ea48.DestroyPanel_49F960("Status Screen");
            p = (C_cluster_4A5CE0*)g_panel_system_66ea48.GetCurrentPanel_49F620();
            if (p != 0)
                p->MessageBoxId_4A5CE0(0x25c9, 0, 0x1c2, 100, 1);
            break;
        }
        return 1;
    }
    if (gameMode_1D8 == 4 || gameMode_1D8 == 6 || gameMode_1D8 == 5) {
        switch (id) {
        case 0x17BB:
            if (screen_game_149c == 0)
                break;
            SCENE_5BB->players_4c[SCENE_5BB->field_94]->SetTwo_4ACBA0();
            QuitGame_5B8800();
            p = (C_cluster_4A5CE0*)g_panel_system_66ea48.GetCurrentPanel_49F620();
            if (p != 0)
                p->MessageBoxId_4A5CE0(0x25c9, 0, 0x1c2, 100, 1);
            break;
        case 0x17CB:
            new T5BBD40Status("Status Screen", "Reloading Demo", "scr1", 0xc383, 0);
            g_panel_system_66ea48.SetCurrentPanel_49F770("Status Screen", 0);
            strcpy(name, ((T5BBD40Cfg*)g_comm_handler_664520)->field_1610 + 0x429);
            M_5B84F0(name, 3);
            break;
        case 0x17C8:
            GameOver_5B5360();
            g_panel_system_66ea48.DestroyPanel_49F960("Multiplayer Wait Screen");
            g_panel_system_66ea48.DestroyPanel_49F960("Status Screen");
            p = (C_cluster_4A5CE0*)g_panel_system_66ea48.GetCurrentPanel_49F620();
            if (p != 0)
                p->MessageBoxId_4A5CE0(0x25f6, 0, 0x1c2, 100, 1);
            break;
        case 0x17B9:
            if (g_6645b0 != 0)
                break;
            g_6645b0 = 1;
            g_6645b4 = 1;
            if (screen_game_149c != 0)
                GAME_5BBD40->Sound_4DCB10("Out of sync detected by comm...", 0);
            ((T5BBD40Slots*)comm_1B0)->M_4321B0();
            GameOver_5B5360();
            g_panel_system_66ea48.DestroyPanel_49F960("Multiplayer Wait Screen");
            g_panel_system_66ea48.DestroyPanel_49F960("Status Screen");
            p = (C_cluster_4A5CE0*)g_panel_system_66ea48.GetCurrentPanel_49F620();
            if (p != 0)
                p->MessageBoxId_4A5CE0(0x2648, 0, 0x1c2, 100, 1);
            break;
        case 0x17A2:
            if (screen_game_149c != 0)
                GAME_5BBD40->ShowChat_4DC7D0();
            break;
        case 0x17A3:
            if (screen_game_149c != 0)
                GAME_5BBD40->HideChat_4DC820();
            break;
        case 0x17D5:
        case 0x17D6: {
            T5BBD40Msg* m = (T5BBD40Msg*)g_panel_system_66ea48.FindPanel_49F630("Send Message Dialog");
            if (m != 0)
                m->AddChat_44EC60(arg);
            TRIBE_Dialog_Vote* v = (TRIBE_Dialog_Vote*)g_panel_system_66ea48.FindPanel_49F630("Vote System Dialog");
            if (v != 0)
                v->AddChat_45CE10(arg);
            if (screen_game_149c == 0)
                break;
            if (id != 0x17D6)
                PlaySound_4222C0(2, 0, 0);
            GAME_5BBD40->AddChat_4DC860(arg);
            break;
        }
        case 0x17C6:
            if (Get_422210(arg) == SCENE_5BB->field_94)
                break;
            if (screen_game_149c == 0)
                break;
            if (Get_422210(arg) <= 0)
                break;
            if (g_75fe04[arg] != 0)
                break;
            GetString_41C920(0x4c1, text, 0x100);
            ((Fn5BBD40Sprintf)sub_5FCE14)(msg, text, SCENE_5BB->players_4c[Get_422210(arg)]->field_98);
            GAME_5BBD40->Sound_4DCB10(msg, 0);
            ((Fn5BBD40Log)sub_4378C0)(g_669558, "$$$ PROBLEM COMMUNICATING WITH %s",
                SCENE_5BB->players_4c[Get_422210(arg)]->field_98);
            break;
        case 0x17BA:
            g_75ff35 = 1;
            break;
        }
    }
    return 1;
}
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#undef COMM_5BB930
#undef GAME_5BBD40

// 0x5BC2E0 — slot +0x118 override: while a video plays (mode 1) Esc ends it
// and Enter/Space end it too (0x5B4B10 flag 0 / 1); else pass (1).
MATCH_FUNC(0x5BC2E0)
int TRIBE_Game::HandleKey_5BC2E0(int key, int a2, int a3, int a4, int a5)
{
    if (gameMode_1D8 == 1) {
        switch (key) {
        case 0x1b:
            Hook_5B4B10(0);
            return 0;
        case 0xd:
        case 0x20:
            Hook_5B4B10(1);
            return 0;
        }
    }
    return 1;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5BC320)
int TRIBE_Game::M_5BC320()
{
    if (comm_1B0 != 0) {
        LeaveSession_5BC8A0();
        gameMode_1D8 = 0;
    }
    return 1;
}
#endif

MATCH_FUNC(0x5BC350)
char* TRIBE_Game::Title_5BC350()
{
    if (world_41C->players_4c[world_41C->curr_player_94]->b_a2 == 1) {
        GetString_41C920(0x47e, g_75fcc4, 0x100);
        return g_75fcc4;
    }
    GetString_41C920(0x47f, g_75fcc4, 0x100);
    return g_75fcc4;
}

MATCH_FUNC(0x5BC3A0)
int TRIBE_Game::M_5BC3A0(int civ)
{
    char buf[10];
    GetString_41C920((civ * 5 + 0x447) * 4, buf, 10);
    int n = sub_5FD067(buf);
    if (n == 0)
        return -1;
    unsigned char (*used)[20] = (unsigned char (*)[20])((char*)this + 0x1ae5);
    int r;
    int tries = 0;
    do {
        r = sub_5FCA45() % n;
        if (r > n - 1)
            r = n - 1;
        if (!used[civ][r])
            break;
        tries++;
    } while (tries < 40);
    if (used[civ][r] == 1) {
        for (int i = 0; i < 20; i++) {
            if (!used[civ][i]) {
                r = i;
                break;
            }
        }
    }
    used[civ][r] = 1;
    return civ * 20 + r - 19;
}

MATCH_FUNC(0x5BC460)
void TRIBE_Game::Clear_5BC460()
{
    int* p = (int*)((char*)this + 0x1ae5);
    for (int i = 0; i < 0x5a; ++i)
        p[i] = 0;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5BC480)
long TRIBE_Game::VideoWndProc_5BC480(void* hwnd, unsigned msg, unsigned wp, long lp)
{
    switch (msg) {
    case 0x200:
        SetCursor(0);
        return 0;
    case 0x201:
    case 0x204:
        Hook_5B4B10(1);
        return 0;
    }
    return CallWindowProcA(videoProc_1468, hwnd, msg, wp, lp);
}
#endif

MATCH_FUNC(0x5BC4D0)
void TRIBE_Game::Set_5BC4D0(int a, int b, int c, int d)
{
    this->field_11C0 = a;
    this->field_11C4 = b;
    this->field_11C8 = c;
    this->field_11CC = d;
}

// 0x5BC500 — branch on the basegame +0x8E0 flag and load one 4-dword set.
MATCH_FUNC(0x5BC500)
void TRIBE_Game::M_5BC500()
{
    if (this->progInfo_24->mode_8e0 == 1)
        this->Set_5BC4D0((int)&g_65B488, g_65C928, (int)&g_65BED8, g_65C92C);
    else
        this->Set_5BC4D0((int)&g_659FE0, g_65B480, (int)&g_65AA30, g_65B484);
}

#ifndef MATCHED_NATIVE
#define DRAW_5BC550 ((TDrawSystem*)drawSystem_68)
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5BC550)
int TRIBE_Game::StartVideo_5BC550()
{
    if (videoPlaying_1474)
        return 1;
    g_panel_system_66ea48.SetCurrentPanel_49F770("Blank Screen", 0);
    M_41F920();
    videoDouble_1478 = 1;
    modeSwitched_147c = 0;
    field_1480 = 0;
    savedPalette_148c = DRAW_5BC550->gdi_pal_08;
    if (DRAW_5BC550->screen_mode_3d == 2) {
        SetCursor(0);
        SetClassLongA(hwnd_28, -12, 0);
        mousePtr_1E8->Detach_48A610();
        savedWidth_1484 = DRAW_5BC550->width_2c;
        savedHeight_1488 = DRAW_5BC550->height_30;
        if (!M_422180((int)"8BITVIDEO")) {
            if (!modeSwitched_147c) {
                if (DRAW_5BC550->HasMode_45E2C0(640, 480, 16)) {
                    modeSwitched_147c = DRAW_5BC550->SetMode_45E7E0(640, 480, 16);
                    if (modeSwitched_147c) {
                        videoDouble_1478 = 1;
                        field_1480 = 1;
                    }
                }
            }
            if (!modeSwitched_147c) {
                if (DRAW_5BC550->HasMode_45E2C0(800, 600, 16)) {
                    modeSwitched_147c = DRAW_5BC550->SetMode_45E7E0(800, 600, 16);
                    if (modeSwitched_147c) {
                        videoDouble_1478 = 1;
                        field_1480 = 1;
                    }
                }
            }
            if (!modeSwitched_147c) {
                if (DRAW_5BC550->HasMode_45E2C0(800, 600, 8)) {
                    modeSwitched_147c = DRAW_5BC550->SetMode_45E7E0(800, 600, 8);
                    if (modeSwitched_147c) {
                        videoDouble_1478 = 1;
                        field_1480 = 0;
                    }
                }
            }
        } else {
            if (DRAW_5BC550->HasMode_45E2C0(640, 480, 8)) {
                modeSwitched_147c = DRAW_5BC550->SetMode_45E7E0(640, 480, 8);
                if (modeSwitched_147c)
                    videoDouble_1478 = 1;
            }
            if (!modeSwitched_147c) {
                if (DRAW_5BC550->HasMode_45E2C0(800, 600, 8)) {
                    modeSwitched_147c = DRAW_5BC550->SetMode_45E7E0(800, 600, 8);
                    if (modeSwitched_147c)
                        videoDouble_1478 = 1;
                }
            }
        }
    }
    ((Fn5BC550Log)sub_4378C0)(g_669558, "video_changed_res=%d, double_size=%d", modeSwitched_147c, videoDouble_1478);
    SetGameMode_00C(1);
    Shutdown_0B8();
    videoPlaying_1474 = 1;
    return 1;
}
#endif
#undef DRAW_5BC550

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5BC7C0)
void TRIBE_Game::EndVideo_5BC7C0()
{
    if (videoPlaying_1474 == 0)
        return;
    if (modeSwitched_147c != 0) {
        drawSystem_68->SetMode_45E7E0(savedWidth_1484, savedHeight_1488, 8);
        drawSystem_68->Clear_45E8F0();
        drawSystem_68->SetPalette_45F5C0(savedPalette_148c);
        modeSwitched_147c = 0;
        drawSystem_68->Restore_45E930();
        drawSystem_68->Clear_45EA60();
        M_41F470();
        g_6645AC = 1;
    }
    drawSystem_68->Clear_45E8F0();
    drawSystem_68->SetPalette_45F5C0(savedPalette_148c);
    Mark_422420();
    InvalidateRect(hwnd_28, 0, 1);
    SetGameMode_00C(2);
    slot_047();
    SetCursor_41FA40(g_61c308(0, 0x7f00));
    M_41F8B0();
    videoPlaying_1474 = 0;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5BC8A0)
void TRIBE_Game::LeaveSession_5BC8A0()
{
    g_75ff38 = 1;
    if (Get9AA_4217C0() != 0) {
        int mode = gameMode_1D8;
        if (mode == 4 || mode == 6 || mode == 7 || mode == 5) {
            if (((T5BC8A0Comm*)comm_1B0)->M_42DBB0() && world_41C)
                world_41C->SendZoneScore_5CD6B0();
            ((T5BC8A0Comm*)comm_1B0)->M_42A9F0();
            ((T5BC8A0Comm*)comm_1B0)->M_4271C0();
            Hook_421E60();
            M_5B44D0(0x4c0, 0, -1, 0);
            if (((T5BC8A0Comm*)comm_1B0)->Count_42AF40() > 0) {
                unsigned int start = timeGetTime();
                unsigned int last = start;
                while (1) {
                    if (!world_41C || world_41C->game_state_29 == 1)
                        break;
                    ((T5BC8A0Comm*)comm_1B0)->M_4271C0();
                    if (timeGetTime() - last < 500)
                        continue;
                    if (!((T5BC8A0Comm*)comm_1B0)->Count_42AF40())
                        break;
                    last = timeGetTime();
                    if (last - start < 15000)
                        continue;
                    break;
                }
            }
            ((T5BC8A0Comm*)comm_1B0)->M_425490();
            ((T5BC8A0Comm*)comm_1B0)->UnlinkToLevel_42D020(5);
        }
    } else
        ((T5BC8A0Comm*)comm_1B0)->M_425490();
}
#endif

MATCH_FUNC(0x5BC9B0)
int TRIBE_Game::Get_5BC9B0()
{
    return ((int)this->hotkeys_10A4);
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5BC9C0)
int TRIBE_Game::M_5BC9C0(int a1)
{
    T5BC9C0Obj* p = (T5BC9C0Obj*)slot_011();
    if (p)
        return p->Visible_5DB240(a1, 0);
    return 0;
}
#endif

MATCH_FUNC(0x5BC9F0)
void S5BSetBulk::SetByte_5BC9F0(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x1ae4) = v;
}

MATCH_FUNC(0x5BCA00)
unsigned char TRIBE_Game::Get_5BCA00()
{
    return this->f_1ae4;
}

// 0x5BCA10 — position change: refresh the +0x6C object's +0x18/+0x1C pair,
// run the base handler with the two arguments, and when either value moved,
// notify the +0x149C subobject through slot +0x50.
MATCH_FUNC(0x5BCA10)
void TRIBE_Game::M_5BCA10(int a1, int a2)
{
    int e = this->drawArea_6C;
    int b = *(int*)(e + 0x18);
    int c = *(int*)(e + 0x1c);
    Hook_421FC0(a1, a2);
    if (a1 != b || a2 != c)
    {
        int o = ((int)this->screen_game_149c);
        if (o != 0)
            ((T5BCA10Sub*)o)->slot_020(a1, a2);
    }
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5BCA60)
char TRIBE_Game::Set_5BCA60(int a1, unsigned char a2, unsigned char a3)
{
    SetInt_5B4530(a1);
    SetByte_5B4550(a2);
    SetByte_5B4570(a3);
    playerProfile_1C->M_464FB0(a2);
    return 1;
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5BCAA0)
void TRIBE_Game::Get_5BCAA0(int* a1, unsigned char* a2, unsigned char* a3)
{
    *a1 = Get_5B4540();
    *a2 = Get_5B4560();
    *a3 = Get_5B4580();
}
#endif

#ifndef MATCHED_NATIVE
WIP_FUNC(0x5BCAD0)
char* Cv_5BCAD0::KeyName_5BCAD0(int key, int ctrl, int alt, int shift)
{
    char shift_s[24];
    char alt_s[24];
    char ctrl_s[24];
    char tmp[20];
    char name[128];
    int id = -1;
    g_75fc60[0] = 0;
    switch (key) {
    case 0x8:
        id = 0x4c2c;
        break;
    case 0x9:
        id = 0x4c2d;
        break;
    case 0xd:
        id = 0x4c2f;
        break;
    case 0x20:
        id = 0x4c36;
        break;
    case 0x21:
        id = 0x4c37;
        break;
    case 0x22:
        id = 0x4c38;
        break;
    case 0x23:
        id = 0x4c39;
        break;
    case 0x24:
        id = 0x4c3a;
        break;
    case 0x25:
        id = 0x4c3b;
        break;
    case 0x26:
        id = 0x4c3c;
        break;
    case 0x27:
        id = 0x4c3d;
        break;
    case 0x28:
        id = 0x4c3e;
        break;
    case 0x2d:
        id = 0x4c43;
        break;
    case 0x2e:
        id = 0x4c44;
        break;
    case 0x60:
        id = 0x4c49;
        break;
    case 0x61:
        id = 0x4c4a;
        break;
    case 0x62:
        id = 0x4c4b;
        break;
    case 0x63:
        id = 0x4c4c;
        break;
    case 0x64:
        id = 0x4c4d;
        break;
    case 0x65:
        id = 0x4c4e;
        break;
    case 0x66:
        id = 0x4c4f;
        break;
    case 0x67:
        id = 0x4c50;
        break;
    case 0x68:
        id = 0x4c51;
        break;
    case 0x69:
        id = 0x4c52;
        break;
    case 0x6a:
        id = 0x4c53;
        break;
    case 0x6b:
        id = 0x4c54;
        break;
    case 0x6c:
        id = 0x4c55;
        break;
    case 0x6d:
        id = 0x4c56;
        break;
    case 0xbe:
        id = 0x4c92;
        break;
    case 0x6e:
        id = 0x4c57;
        break;
    case 0x6f:
        id = 0x4c58;
        break;
    case 0x70:
        id = 0x4c59;
        break;
    case 0x71:
        id = 0x4c5a;
        break;
    case 0x72:
        id = 0x4c5b;
        break;
    case 0x73:
        id = 0x4c5c;
        break;
    case 0x74:
        id = 0x4c5d;
        break;
    case 0x75:
        id = 0x4c5e;
        break;
    case 0x76:
        id = 0x4c5f;
        break;
    case 0x77:
        id = 0x4c60;
        break;
    case 0x78:
        id = 0x4c61;
        break;
    case 0x7a:
        id = 0x4c63;
        break;
    case 0x7b:
        id = 0x4c64;
        break;
    case 0x7c:
        id = 0x4c65;
        break;
    case 0x7d:
        id = 0x4c66;
        break;
    case 0x7e:
        id = 0x4c67;
        break;
    case 0x7f:
        id = 0x4c68;
        break;
    case 0x80:
        id = 0x4c69;
        break;
    case 0x81:
        id = 0x4c6a;
        break;
    case 0x82:
        id = 0x4c6b;
        break;
    case 0x83:
        id = 0x4c6c;
        break;
    case 0x84:
        id = 0x4c6d;
        break;
    case 0x85:
        id = 0x4c6e;
        break;
    case 0x86:
        id = 0x4c6f;
        break;
    case 0x87:
        id = 0x4c70;
        break;
    case 0xbd:
        id = 0x4c91;
        break;
    case 0xbb:
        id = 0x4c90;
        break;
    case 0xc0:
        id = 0x4d09;
        break;
    case 0xdb:
        id = 0x4cf7;
        break;
    case 0xdd:
        id = 0x4cf8;
        break;
    case 0xdc:
        id = 0x4cf9;
        break;
    case 0xba:
        id = 0x4cfa;
        break;
    case 0xde:
        id = 0x4cfb;
        break;
    case 0xbc:
        id = 0x4cfc;
        break;
    case 0xbf:
        id = 0x4c93;
        break;
    case 0xff:
        id = 0x4cfe;
        break;
    case 0xfe:
        id = 0x4cff;
        break;
    case 0xfd:
        id = 0x4d00;
        break;
    case 0xfc:
        id = 0x4d07;
        break;
    case 0xfb:
        id = 0x4d08;
        break;
    default:
        break;
    }
    ctrl_s[0] = 0;
    alt_s[0] = 0;
    shift_s[0] = 0;
    if (!g_65d3e4) {
        if (GetKeyNameTextA(MapVirtualKeyA(0x11, 0) << 16, tmp, 20) && tmp[0])
            wsprintfA(ctrl_s, "%s-", tmp);
        if (GetKeyNameTextA(MapVirtualKeyA(0x12, 0) << 16, tmp, 20) && tmp[0])
            wsprintfA(alt_s, "%s-", tmp);
        if (GetKeyNameTextA(MapVirtualKeyA(0x10, 0) << 16, tmp, 20) && tmp[0])
            wsprintfA(shift_s, "%s-", tmp);
    }
    if (!ctrl_s[0])
        GetString_41C920(0x4cf4, ctrl_s, 0x14);
    if (!alt_s[0])
        GetString_41C920(0x4cf5, alt_s, 0x14);
    if (!shift_s[0])
        GetString_41C920(0x4cf6, shift_s, 0x14);
    if (!g_65d3e4) {
        if (id >= 0 && !(key >= 0xfb && key <= 0xff) && !(key >= 0x70 && key <= 0x87)) {
            int ext = 0;
            int scan = MapVirtualKeyA(key, 0);
            if (scan) {
                switch (key) {
                case 0x21: case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28:
                case 0x2d: case 0x2e: case 0x6f:
                    ext = 0x1000000;
                    break;
                }
                if (GetKeyNameTextA((scan << 16) | ext, name, 0x80))
                    sub_5FCE14(g_75fc60, "%s%s%s%s", ctrl ? ctrl_s : g_662be0, alt ? alt_s : g_662be0,
                               shift ? shift_s : g_662be0, name);
                else if (GetKeyNameTextA(scan << 16, name, 0x80))
                    sub_5FCE14(g_75fc60, "%s%s%s%s", ctrl ? ctrl_s : g_662be0, alt ? alt_s : g_662be0,
                               shift ? shift_s : g_662be0, name);
                else
                    sub_5FCE14(g_75fc60, "%s%s%s%s", ctrl ? ctrl_s : g_662be0, alt ? alt_s : g_662be0,
                               shift ? shift_s : g_662be0, GetStringStatic_020(id));
                return g_75fc60;
            }
            if (key == 0x6f)
                sub_5FCE14(g_75fc60, "%s%s%s%s", ctrl ? ctrl_s : g_662be0, alt ? alt_s : g_662be0,
                           shift ? shift_s : g_662be0, GetStringStatic_020(id));
            return g_75fc60;
        }
    }
    if (id >= 0) {
        char* c = alt ? alt_s : g_662be0;
        sub_5FCE14(g_75fc60, "%s%s%s%s", ctrl ? ctrl_s : g_662be0, c,
                   shift ? shift_s : g_662be0, GetStringStatic_020(id));
    }
    else if (key >= '0' && key <= '9')
        sub_5FCE14(g_75fc60, "%s%s%s%c", ctrl ? ctrl_s : g_662be0, alt ? alt_s : g_662be0,
                   shift ? shift_s : g_662be0, (char)key);
    else if (key >= 'A' && key <= 'Z')
        sub_5FCE14(g_75fc60, "%s%s%s%c", ctrl ? ctrl_s : g_662be0, alt ? alt_s : g_662be0,
                   shift ? shift_s : g_662be0, (char)key);
    return g_75fc60;
}
#endif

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#ifndef MATCHED_NATIVE
#define COMM_5BB930 ((T5BB930Comm*)g_comm_handler_664520)
#endif
#ifndef MATCHED_NATIVE
#define GAME_5BBD40 ((C_global_664524*)screen_game_149c)
#endif
#ifndef MATCHED_NATIVE
// 0x5BD3E0 — true unless the +0x11D8 status is 2 or 3.
MATCH_FUNC(0x5BD3E0)
char TRIBE_Game::Check_5BD3E0()
{
    int v = Get_5BAD50();
    if (v >= 2 && v <= 3)
        return 0;
    return 1;
}
#endif
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#undef COMM_5BB930
#undef GAME_5BBD40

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
#define CV_REGCTX() ((S4BE080*)cv_regctx)
#endif
#ifndef MATCHED_NATIVE
#define CV_REGCTX() (((S4BE080 *)this->registry_1D4))
#endif
#ifndef MATCHED_NATIVE
#define COMM_5BB930 ((T5BB930Comm*)g_comm_handler_664520)
#endif
#ifndef MATCHED_NATIVE
#define GAME_5BBD40 ((C_global_664524*)screen_game_149c)
#endif
#pragma function(strcpy)
// 0x5BD400 — rebuild the radian and degree trigonometric lookup tables on the
// 0x75FF58 object. The radian pass fills 4096 entries at +0x0000 (sin),
// +0x4000 (cos), +0x8000 (tan) and +0xC000 (atan) from angle = i * 2*pi/4096;
// tan is forced 0 at 1024/3072 and atan at 0/2048. The degree pass fills 360
// entries at +0x10000/+0x105A0/+0x10B40/+0x111C0 from angle = i * pi/180; tan
// is forced 0 at 90/270 and atan at 0/180. Returns this.
MATCH_FUNC(0x5BD400)
TRIBE_Game* TRIBE_Game::Other_5BD400()
{
    int i;
    float* p;
    for (i = 0, p = (float*)this + 0x2000; i < 4096; i++, p++)
    {
        double a = (double)i * 0.001533980788;
        p[-0x2000] = (float)sin(a);
        p[-0x1000] = (float)cos(a);
        if (i == 1024 || i == 3072)
            *p = 0.0f;
        else
            *p = (float)tan(a);
        if (i == 0 || i == 2048)
            p[0x1000] = 0.0f;
        else
            p[0x1000] = (float)atan(a);
    }
    p = (float*)this + 17104;
    for (i = 0; i < 360; i++, p++)
    {
        double a = (double)i * 0.01745329252;
        p[-720] = (float)sin(a);
        p[-360] = (float)cos(a);
        if (i == 90 || i == 270)
            *p = 0.0f;
        else
            *p = (float)tan(a);
        if (i == 0 || i == 180)
            p[360] = 0.0f;
        else
            p[360] = (float)atan(a);
    }
    return this;
}
#undef CV_I32
#undef CV_U16
#undef CV_U8
#undef CV_PTR
#undef CV_CFG
#undef CV_REGCTX
#undef COMM_5BB930
#undef GAME_5BBD40
#pragma intrinsic(strcpy)
