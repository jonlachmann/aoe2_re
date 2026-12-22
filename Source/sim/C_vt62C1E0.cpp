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
extern "C" int g_cvt_idle_hits = 0;
#endif

static void* GuestPtr(unsigned va)
{
    unsigned v = *(unsigned int*)ADDR(va);
    return v == 0 ? 0 : ADDR((void*)(unsigned long)v);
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

MATCH_FUNC(0x421A80)
void RGE_Base_Game::M_421A80(char* src)
{
    sub_5FCB40(this->text_929, src, 0x80);
    ((unsigned char*)this)[0x9a8] = 0;
}

MATCH_FUNC(0x421750)
float RGE_Base_Game::Get924_421750() { return field_924; }

MATCH_FUNC(0x421760)
int RGE_Base_Game::Get928_421760() { return field_928; }

MATCH_FUNC(0x421780)
int RGE_Base_Game::Get9D4_421780() { return field_9D4; }

MATCH_FUNC(0x4217A0)
char* RGE_Base_Game::Ptr9A9_4217A0() { return this->text_929; }

MATCH_FUNC(0x4217B0)
int RGE_Base_Game::Get9A9_4217B0() { return field_9A9; }

MATCH_FUNC(0x4217C0)
int RGE_Base_Game::Get9AA_4217C0() { return field_9AA; }

MATCH_FUNC(0x421A60)
void RGE_Base_Game::Set928_421A60(int v) { field_928 = v; }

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

MATCH_FUNC(0x421B10)
void RGE_Base_Game::M_421B10(unsigned char a, unsigned char b, unsigned char c)
{
    field_9AB = a;
    field_9AC = b;
    field_9AD = c;
}

MATCH_FUNC(0x421B40)
void RGE_Base_Game::Set9AE_421B40(int v) { field_9AE = v; }

MATCH_FUNC(0x421B70)
void RGE_Base_Game::Set9B1_421B70(unsigned char v) { field_9B1 = v; }

MATCH_FUNC(0x421C20)
void RGE_Base_Game::Set9BE_421C20(int v) { field_9BE = (unsigned char)v; }

MATCH_FUNC(0x421CF0)
void RGE_Base_Game::SetC9_421CF0() { field_9C9 = 1; }

MATCH_FUNC(0x421D00)
void RGE_Base_Game::SetCA_421D00() { field_9CA = 1; }

MATCH_FUNC(0x421D30)
void RGE_Base_Game::ClearC9_421D30() { field_9C9 = 0; }

MATCH_FUNC(0x421D40)
void RGE_Base_Game::ClearCA_421D40() { field_9CA = 0; }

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

// 0x421DB0 — sum the three per-player totals (player 0x4AC180) over the world.
#include "types/ui/C_cluster_4AC180.h"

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

MATCH_FUNC(0x422320)
int RGE_Base_Game::Get_422320() { return field_1090; }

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
extern "C" int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);      // sprintf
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

int __stdcall sub_5BB240(TRIBE_Game* a1, int a2, unsigned int a3, int a4, int a5);   // moved to Source/sim/tribe_game.cpp

#ifdef MATCHED_NATIVE
extern "C" int g_cvt_ctor41_hits = 0;   // proof counters for the native boot
extern "C" int g_cvt_ctor5b_hits = 0;
extern "C" int g_cvt_5b17d0_hits = 0;
extern "C" void* cv_config_ptr = 0;
extern "C" int g_cvt_dc10_status = 0;
extern "C" int g_cvt_slot18_hits = 0;
extern "C" int g_cvt_slot24_hits = 0;
extern "C" int g_cvt_slot00_hits = 0;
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
static int vt62_slot50(void* obj, int a1, int a2, int a3, int a4, int a5)
{
    return sub_5BB240((TRIBE_Game*)obj, a1, (unsigned int)a2, a3, a4 + a5);
}
static int vt62_slot52(void* obj)
{
    // 0x5BB2D0 is the menu/game idle tick (slot +0xD0).
    return ((TRIBE_Game*)obj)->Idle_5BB2D0();
}
extern "C" int Native_MenuIdleTicks(void* obj, int count)
{
    int n = 0;
    if (obj != 0)
    {
        while (n < count)
        {
            ((TRIBE_Game*)obj)->Idle_5BB2D0();
            ++n;
        }
    }
    return n;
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
extern "C" void __cdecl sub_4BE650(int tag, int id, char* name);          // animation-name registry
extern "C" int __stdcall ICInfo_5ECE38(int fccType, int fccHandler, void* info); // MSVFW32 thunk
extern char* __cdecl sub_5FCC80(char* a1, char* a2);                      // strstr

#ifdef _MSC_VER
#pragma intrinsic(memset, strcpy)     // these bodies inline memset/strcpy
#endif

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
    g_664510 = 0;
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
    CV_I32(0x1fc) = g_61c308(0, 0x7f00);
    CV_U16(0x208) = 0;
    CV_I32(0x20c) = 0;
    g_61c1b4(0x105, this->installDir_210);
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
    *(int*)g_66451c = 0;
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
    *(int*)g_66451c = CV_I32(0x1d4);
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

#ifdef MATCHED_NATIVE
extern void __cdecl sub_5F90B0(void* p);
#else
extern "C" void __cdecl sub_5F90B0(void* p);   // free (C linkage as declared below)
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
extern int __cdecl sub_5FCFDC(char* s);                                  // atoi
extern void* __cdecl sub_5FCE01_fopen(const char* name, const char* mode); // fopen
extern int __cdecl sub_6001EB(int c, void* f);                           // fputc
extern int __cdecl sub_5FCD00(void* f);                                  // fclose
extern "C" int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);      // sprintf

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
CvAppBase::~CvAppBase() {}

// Entry used by TRIBE_Game::M_5B0EC0 (inline in the header; WinMain's
// TWinMainObj::Init_5B0EC0 forwards there): construct in place.
TRIBE_Game* TRIBE_Game::NewApp(void* parent, int flag)
{
    return (TRIBE_Game*)(void*)new (this) CvApp_5B0EC0(parent, flag);
}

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
T5B1EB0Sound::T5B1EB0Sound(int a1, const char* a2, int a3)
{
    ((C_cluster_520720*)this)->M_520720(a1, (int)(size_t)a2, a3);
}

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
extern "C" __declspec(dllimport) int __stdcall SendMessageA(void* hwnd, unsigned msg, int wp, int lp);
extern "C" __declspec(dllimport) int __stdcall InvalidateRect(void* hwnd, const void* rc, int erase);
extern "C" __declspec(dllimport) long __stdcall GetWindowLongA(void* hwnd, int index);
extern "C" __declspec(dllimport) long __stdcall SetWindowLongA(void* hwnd, int index, long v);
extern "C" __declspec(dllimport) int __stdcall GetClientRect(void* hwnd, void* rc);
extern "C" __declspec(dllimport) int __stdcall MoveWindow(void* hwnd, int x, int y, int w, int h, int repaint);
extern "C" __declspec(dllimport) void* __stdcall SetCursor(void* cursor);
extern "C" __declspec(dllimport) unsigned long __stdcall SetClassLongA(void* hwnd, int index, long v);
extern "C" __declspec(dllimport) unsigned int __stdcall timeGetTime();
extern "C" void* __cdecl MCIWndCreate_5ECE3E(void* parent, int inst, int style, char* file); // MSVFW32 thunk
extern "C" int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);   // sprintf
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
extern "C" __declspec(dllimport) int __stdcall SendMessageA(void* hwnd, unsigned msg, int wp, int lp);
extern "C" __declspec(dllimport) int __stdcall InvalidateRect(void* hwnd, const void* rc, int erase);
class T5B4B10View { public: void Clear_45E8F0(); void SetPalette_45F5C0(int a1); };   // [this+0x68]
class T5B4B10Obj { public: virtual ~T5B4B10Obj(); };                     // *0x75FF3C
extern T5B4B10Obj* g_75ff3c;
extern int g_75ff40;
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
extern unsigned char g_65e3c7;
extern unsigned char g_772224;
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
extern char g_662be0[];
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
extern int g_75ff38;
extern int g_6539ac;
extern int g_64d4c8;
extern int g_6645b0, g_6645b4;
extern unsigned char g_75ff35;
extern unsigned char g_75fdf8[9], g_75fdec[9], g_75fde0[9];
extern "C" char* __cdecl sub_5FF4EC(char* s, int c);   // strchr
extern char g_662be0[];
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
extern int g_6539ac;
extern int g_64d4c8;
extern "C" char* __cdecl sub_5FF4EC(char* s, int c);   // strchr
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
extern char g_662be0[];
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
extern unsigned char g_664544;
extern unsigned char g_75ff34;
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

// 0x5BA080 — open the scenario editor on a file: blank screen, restore the
// display, drop the old editor / main menu, new the 0xED4 editor screen
// (0x505C60(name, a2)); a failed one (+0xDC) falls back to screen 0. Else stop
// the scenario sound, show it, drop the editor dialogs and re-centre the mouse.
extern unsigned char g_75ff35;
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
extern "C" void __cdecl sub_5F90B0(void* p);     // free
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
extern "C" void __cdecl sub_4378C0(int h, char* fmt, ...);   // debug log
typedef void (__cdecl *Log5BB930a)(int h, int lvl, char* fmt);
typedef void (__cdecl *Log5BB930b)(int h, int lvl, char* fmt, char* a);
typedef void (__cdecl *Log5BB930c)(int h, int lvl, char* fmt, int a, int b, int c);
#endif

// 0x5BBD40 — slot +0x11C override: comm/session notification ids. In mode 3
// (lobby) a lost-connection id tears down the wait/status screens and shows a
// message box (0x25C9 / 0x25F6); in game modes 4/5/6 it routes chat, sync and
// player-drop notifications to the +0x149C game screen.
#ifndef MATCHED_NATIVE
extern int g_669558;
extern "C" void __cdecl sub_4378C0(int h, char* fmt, ...);   // debug log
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

void sub_5BD510();

MATCH_FUNC(0x5BD500)
void sub_5BD500()
{
    sub_5BD510();
}

// 0x5BD510 — forward through the global object at 0x75FF58.
extern char g_75FF58;
MATCH_FUNC(0x5BD510)
void __cdecl sub_5BD510()
{
    ((TRIBE_Game*)&g_75FF58)->Other_5BD400();
}

#ifndef MATCHED_NATIVE
#pragma intrinsic(strcpy)

// 0x5C9B90 — scene helper: register 27 animation-name records through the
// cdecl 0x4BE650(name, id, tag) writer. VC6 batches the three-argument pops
// across groups of six calls (0x48) and the final three (0x24).
MATCH_FUNC(0x5C9B90)
void T5BB_Scene::RegisterAnims_5C9B90()
{
    sub_4BE650(0x62696e61, 0xea61, g_str_data_load_ai_petersen_rules_65E1B4);
    sub_4BE650(0x62696e61, 0xea62, g_str_data_load_petersen_deathmatc_65E190);
    sub_4BE650(0x62696e61, 0xea63, g_str_data_load_petersen_upgrades_65E170);
    sub_4BE650(0x62696e61, 0xea64, g_str_data_load_petersen_fishboat_65E150);
    sub_4BE650(0x62696e61, 0xea65, g_str_data_load_petersen_dip_liar_65E130);
    sub_4BE650(0x62696e61, 0xea66, g_str_data_load_petersen_warboat_p_65E110);
    sub_4BE650(0x62696e61, 0xea67, g_str_data_load_petersen_supplemen_65E0EC);
    sub_4BE650(0x62696e61, 0xea68, g_str_data_load_petersen_difficult_65E0C4);
    sub_4BE650(0x62696e61, 0xea69, g_str_data_load_petersen_full_tech_65E0A0);
    sub_4BE650(0x62696e61, 0xea6a, g_str_data_load_petersen_map_loads_65E07C);
    sub_4BE650(0x62696e61, 0xea6b, g_str_data_load_petersen_civ_loads_65E058);
    sub_4BE650(0x62696e61, 0xea6c, g_str_data_load_petersen_tower_per_65E038);
    sub_4BE650(0x62696e61, 0xea6d, g_str_data_load_petersen_diplomacy_65E014);
    sub_4BE650(0x62696e61, 0xea6e, g_str_data_load_petersen_castle_pe_65DFF4);
    sub_4BE650(0x62696e61, 0xea6f, g_str_data_load_petersen_resign_pe_65DFD4);
    sub_4BE650(0x62696e61, 0xea70, g_str_data_load_petersen_wonder_pe_65DFB4);
    sub_4BE650(0x62696e61, 0xea71, g_str_data_load_petersen_market_pe_65DF94);
    sub_4BE650(0x62696e61, 0xea72, g_str_data_load_petersen_dip_boome_65DF70);
    sub_4BE650(0x62696e61, 0xea73, g_str_data_load_petersen_gather_pe_65DF50);
    sub_4BE650(0x62696e61, 0xea74, g_str_data_load_petersen_dip_feede_65DF2C);
    sub_4BE650(0x62696e61, 0xea75, g_str_data_load_petersen_groups_pe_65DF0C);
    sub_4BE650(0x62696e61, 0xea76, g_str_data_load_petersen_dip_insul_65DEE8);
    sub_4BE650(0x62696e61, 0xea77, g_str_data_load_petersen_dip_bully_65DEC4);
    sub_4BE650(0x62696e61, 0xea78, g_str_data_load_petersen_warboat_i_65DE9C);
    sub_4BE650(0x62696e61, 0xea79, g_str_data_load_petersen_rush_per_65DE80);
    sub_4BE650(0x62696e61, 0xea7a, g_str_data_load_randomgame_per_65DE64);
    sub_4BE650(0x62696e61, 0xea7b, g_str_data_load_petersen_constants_65DE40);
}

// 0x5C9DC0 — scene 0x41C hook helper: reset the 0x556D50 dynamic state, run
// RegisterAnims_5C9B90 (0x5C9B90), then for players 1..count_48 call the 0x48F970
// presence getter and, when it answers nonzero, M_5A19A0 (+0x1068 refresh).
MATCH_FUNC(0x5C9DC0)
void T5BB_Scene::ResetScripts_5C9DC0()
{
    sub_556D50(0, 0, 0);
    RegisterAnims_5C9B90();
    for (int i = 1; i < count_48; i++)
    {
        if (players_4c[i]->Get_48F970() != 0)
            players_4c[i]->M_5A19A0();
    }
}
#pragma function(strcpy)
#undef GAME_5BBD40
#endif // !MATCHED_NATIVE
