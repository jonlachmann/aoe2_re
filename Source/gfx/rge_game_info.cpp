// rge_game_info.cpp: TU085 of the original link order (0x464A30-0x465490), medium confidence; name: inferred: 24 of 25 functions are RGE_Game_Info.
// Classes: none
// Assembled by Scripts/tu_move.py from Source/app/C_vt61DF78.cpp, Source/gfx/T464FD0.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/gfx/T464FD0.cpp
// RGE_Game_Info — player profile list (app +0x1C; ctor 0x4647C0, methods
// 0x464980..0x465140), moved out of free_gfx.cpp. Layout: gfx/T464FD0.hpp.
#include "Function.hpp"
#include "game/C_global_66451C.hpp"   // structure pass 2: the global
#include "globals.hpp"   // structure pass 2: named guest data
#include "matched_mem.h"
#include "gfx/T464FD0.hpp"
#include "gfx/T463320.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

extern void __cdecl sub_4BE980(int fd, void* buf, int size);
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
extern void __cdecl sub_5F90B0(void* p);
extern void __cdecl sub_499C40(int* slot, char* src);
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
typedef void (__cdecl *Fn4378C0_4)(int a1, int a2, int a3, int a4);
extern int g_669558;
extern int g_652a54;   // "1.04"
extern int g_652a5c;   // "1.03"
extern int g_652a64;   // "1.02"
// 0x43FAB0 — the folded "return this" getter, used as a record's name.
#include "game/S43FAB0.hpp"   // T43FAB0

// 0x4647C0 — constructor body (returns this) of the record-table file: clear the header, copy the
// file name to +0x14, open it (0x4BE760, 0x8000), read the version tag and
// accept "1.0x" tags 0x652ACC/0x652A64/0x652A5C/0x652A54. Then read +0x118,
// +0x00 and the record count +0x04, allocate +0x08 (0x5F8FF0) and construct
// count 0x140-byte records (0x463320), logging through the empty 0x4378C0,
// and close the file (0x4BE860). A bad open/tag leaves {-1, 0, 0}.
extern int __cdecl sub_4BE760(char* name, int mode);
extern int __cdecl sub_4BE860(int fd, ...);
extern void __cdecl sub_4378C0(int a1, int a2, int a3, ...);
typedef void (__cdecl *Fn4378C0_3)(int a1, int a2, int a3);
extern int g_652acc;

// ---- RGE_Game_Info (profile list at app +0x1C): 0x464980..0x465070 ----
// Records are TPlayerProfile (0x140 bytes), campaign files are 0x20c-byte objects
// built by 0x422460 and released by the folded 0x462F00 body.
class T464AF0Cpn {
public:
    char pad_000[0x20c];
    T464AF0Cpn(char* fname);
};
typedef void (__cdecl *Fn4378C0_2)(int a1, int a2);
extern int __cdecl sub_4BE7E0(char* name, int flags, int mode);
extern void* __cdecl sub_5F8F60(int n);
typedef int (__cdecl *Sprintf1_464AF0)(char* buf, const char* fmt, char* a);
extern "C" int __cdecl sub_5FCE14_sprintf(char* buf, const char* fmt, ...);
struct Find_464AF0 {
    unsigned attrib;
    int time_create;
    int time_access;
    int time_write;
    unsigned size;
    char name[260];
};
extern "C" int __cdecl _findfirst(const char* spec, Find_464AF0* fd);
extern "C" int __cdecl _findnext(int h, Find_464AF0* fd);

// 0x464FD0/0x464FF0: the current record's name (0x43FAB0, the folded
// "return this" getter: name_00 is at +0) and profile id (0x464290); both
// bail out when the index is negative.

// ---- from Source/app/C_vt61DF78.cpp
#include "app/C_vt61DF78.hpp"
#include "sim/C_vt62C1E0.hpp"   // g_game_6645c4
#include "globals.hpp"
#include "matched_mem.h"
#include "ui/C_cluster_49F630.hpp"

// Side globals are compiled in both the VC6 match TU and the native host TU so
// the WIP bodies can use the full host pointers the 32-bit guest fields cannot
// carry. They are read-only declarations for the VC6 object; the native link
// resolves them to this file's definition.
extern "C" { extern void* cv_config_ptr; }   // native config object from +0x24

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
#include "ui/C_cluster_4BDE90.hpp"   // S4BDE90/S4BDF50/S4BE010/S4BE080 registry-key views

extern int __cdecl sub_465270();
extern char g_61c3c8[0x1000];    // timeGetTime
extern int g_664510;
extern int g_664514;
extern int g_664518;
extern int g_664528;
extern int g_65E3C0;

#include "gfx/C_cluster_462B50.hpp"

extern int (__stdcall *g_61C2D8)(char* a1);
extern unsigned char g_664544;
extern int g_6645c8;

// Subobject at 0x110 built by 0x4BDE90 (handles +0x00/+0x04/+0x08/+0x0C):
// S4BDE90 in ui/C_cluster_4BDE90.hpp (included above).

extern unsigned char g_6642f0;

// 0x41C330 — base game destructor body: save the options to the registry,
// close the profile log, delete the owned subsystems, restore the screen-saver
// settings, close the help window and free the DLL / sound tables.
#ifndef MATCHED_NATIVE
#include "app/ProgInfo.hpp"   // folded: S447E00Cfg, E5DF_Cfg, E5DF_KCfg, T459400Cfg, T451A60Cfg, V62CEE8_Cfg, S421FSub, SGOpts, T4ECF80Deep, T4EE340Cfg, T4EF220Cfg, T41C330Cfg, CfgE2D0
#include "engine-late/C_vt62D238.hpp"   // folded: M6213PlayerInfo, PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750, TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630
#include "game/C_global_66451C.hpp"
#include "gfx/C_cluster_45DF20.hpp"   // folded: T41C330Map, TDraw4208F0, TDrawFC0
class T41C330G50c { public: void D_438F00(); };
#include "game/C_cluster_422A40.hpp"   // folded: T41C330G524, T41EB60Obj
typedef int (__cdecl *Sprintf3_41C330)(char* buf, const char* fmt, int n);
extern void* g_664580;
extern T41C330G50c* g_saved_game_list_66450c;
extern TChatLog* g_chat_log_664524;
extern void* g_664514_41C330;
extern void* g_6645c4_41C330;
#endif

#ifndef MATCHED_NATIVE
// 0x41CC10 — build an object from a saved file: name under the game
// directory (config +0xD44), or (a2) from the profile list's current entry;
// skip the version dword and let slot +0x38 read the rest.
extern "C" int __cdecl sub_5FCE14(char* buf, char* fmt, char* a, char* b);   // sprintf
#endif

#ifndef MATCHED_NATIVE
#include "engine-late/C_vt62D238.hpp"   // folded: M6213PlayerInfo, PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750, TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630
#endif

// Family at 0x41CE50: three forwards on the pointer field at +0x1c. Null gives
// -1 (M_41CE50) or 0 (M_41CE60); the arg-taking variant just forwards.
#include "gfx/T464FD0.hpp"
// T5BFBF0: see host/matched_pe_aliases.hpp
// T464D90: see host/matched_pe_aliases.hpp

#ifndef MATCHED_NATIVE
// 0x41EB60 — shut the game objects down: the 0x664524 object, the panel
// system, the world's sounds (0x51FDD0(0)), the +0x8C sound table, slot
// +0x64, the +0x90 sound manager (its 5-entry name list first), the five
// sound ids, and the +0x80 screen (registry value saved, then deleted).
#include "game/C_cluster_422A40.hpp"   // folded: T41C330G524, T41EB60Obj
#include "types/ui/C_vt621F64.h"
#include "ui/C_cluster_51FB60.hpp"
#include "engine-late/C_vt62D238.hpp"   // folded: M6213PlayerInfo, PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750, TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630
extern TChatLog* g_664524_41EB60;   // 0x664524
#endif

#ifndef MATCHED_NATIVE
#include "engine-late/C_vt62D238.hpp"   // folded: M6213PlayerInfo, PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750, TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630

struct T41ED90Fields {
    char pad_00[0x94];
    int f94, f98, f9c, fa0;       // +0x94..+0xA0
    char name_a4[0x1a8 - 0xa4];   // +0xA4
    int f1a8, f1ac;               // +0x1A8, +0x1AC
};
#define F41ED90 ((T41ED90Fields*)this)

#undef F41ED90

#endif

#ifndef MATCHED_NATIVE
// 0x41F630 — select world player a1 (when in range): +0x94, then the map's
// 0x47C800 refresh.
#include "ui/C_vt6213C0.hpp"   // folded: T47C800_41F630
#include "engine-late/C_vt62D238.hpp"   // folded: M6213PlayerInfo, PTab_4A7900, S5EA3D0, S5EA3F0, T41C330World, T421CB0, T426740Opt, T4284B0Opt, T531BF0Map, TWorld43A750, TWorld8C6299, View524F30, W403490, W4090D0, W4093F0, W41CCC0, W41EB60, W41ECF0, W41F630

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

// 0x421EC0 — early-exit cleanup: run the two 0x61C3xx callbacks when the
// +0x204 flag is set, dispatch the 0x66EA48 object's 0x49FFB0 method, mark
// +0x200 active, then forward the 0x61C308(0,0x7F00) result to +0x1F4.
extern int (__stdcall *g_61c324)();
extern int (__stdcall *g_61c320)();
extern int (__stdcall *g_61c308)(int a1, int a2);
extern int (__stdcall *g_61c31c)(int a1);

#include "app/ProgInfo.hpp"   // folded: S447E00Cfg, E5DF_Cfg, E5DF_KCfg, T459400Cfg, T451A60Cfg, V62CEE8_Cfg, S421FSub, SGOpts, T4ECF80Deep, T4EE340Cfg, T4EF220Cfg, T41C330Cfg, CfgE2D0

// sub_422440 (VA 0x422440, 0x15 bytes) - member getter: dword at
// [+0x1b0]->+0x10e0, or -1 when null.

#ifdef MATCHED_NATIVE
#else
#endif

extern int g_664540;

// MATCH: the loops are plain `while (!sub_5FD716((unsigned char)*s) && *s)`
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

// 0x41D670 — the static window procedure (0x41D5D0 stores it as the
// class's WndProc): forward (hwnd, msg, wparam, lparam) to the app object's
// vtable slot +0x08.
typedef int (__stdcall* T41D670Fn)(void* obj, int a1, int a2, int a3, int a4);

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
#endif

// 0x41DAA0 — post-window startup chain. WIP success contract.
// 0x48A410's 0x268 registry/edit object; the real ctor is lifted, so the stub
// below keeps a non-trivial hook ctor to preserve the original VC6 EH frame.
// 0x48A6F0 (its five-argument setup) and 0x41F920 (the +0x1E8-based teardown)
// are modelled as success-contract stubs here; 0x41F920 itself is matched in
// Source/app/C_cluster_48B300_member_1E8.cpp (RGE_Base_Game::M_41F920).
extern void __cdecl Hook_41DAA0Ctor(void* p, int a1);

extern void __cdecl Hook_422980Init(void* p, int a1);

// 0x41DBA0 (slot +0x098) — allocate the 0x12C object and construct it with the
// window handle at +0x28, store the constructed pointer at 0x664524, and report
// whether construction succeeded. `new` reproduces the original VC6 EH frame
// and the operator-new/ctor/free-unwind sequence.
#ifdef MATCHED_NATIVE
extern void* g_chat_log_664524;   // the guest declaration (T41C330G524*) is above, guest-only
#endif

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
class T5E4610 { public: void SetGame_5E4610(T425750* s); };
class T5200F0 {                     // 0x7B0 game/options screen
public:
    char pad[0xc]; int fc; char pad2[0x7b0 - 0x10];
    T5200F0(int hwnd, char* name);  // 0x5200F0
    ~T5200F0();                     // 0x520120
    int M_520400();
    void M_520410(int v, int b);
};
class TRegApp { public: int M_4BE080(int a, const char* s); char* M_4BE010(int a, const char* s); void WriteInt_4BDF50(int a, const char* s, int v); };
class T4647C0 { public: char pad[0x11c]; T4647C0(char* s); };
class T4CFAC0 { public: char pad[0x10c]; T4CFAC0(char* s); };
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
    TRegApp* reg_1d4;               // +0x1D4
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

// 0x41E2D0 (slot +0x60) — music/sound object setup. Gated on config +0x8A4:
// read the registry volume (0x64D85C); at or below -9900 disable +0x8A4 and
// destroy the +0x84 object. Otherwise, if +0x84 is unset, pick the mode from
// config +0x8AC/+0x8B0/+0x8B4/+0x8B8 (1/2/3/4, default 1), format the path from
// +0x210 and config +0xF4E, `new` the 0x3FC 0x498700 object, try 0x498DC0(2)
// then (3) in mode 1, and apply the volume through 0x498E00.
#ifndef MATCHED_NATIVE
typedef int (__cdecl *Sprintf4E2D0)(char* buf, const char* fmt, char* a, char* b);
#endif

// 0x41E4A0 — dialogue/panel bootstrap. WIP success contract.
// 0x51E7F0's 0x1C entry object: three of them are installed into the array at
// +0x7C. The real constructor is lifted, so the shape below uses a non-trivial
// stub ctor to keep the original VC6 EH frame on each `new`.
extern void __cdecl Hook_51E7F0Ctor(void* p, char* a1, int a2);

// 0x41E5D0 — font/panel construction. WIP success contract.
// 0x520720 is the real matched init method of the 0x20 entry object; the stub
// ctor below forwards to it so the native bring-up builds real entries while
// the original VC6 EH frame is preserved on `new`. 0x5207B0 (the entry cleanup)
// is still lifted and gets a no-op stub.
#include "sim/C_cluster_520720.hpp"
#include "sim/C_cluster_5207B0.hpp"
extern void __cdecl Hook_41E5D0Ctor(void* p, int a1, char* a2, int a3);
// Native-only: a body visible to VC6 lets it prove the 0x41E5D0 cleanup loop
// cannot throw and drop the original's final EH-state (-1) store.

// 0x41EA60 — post-screen init. WIP success contract.
// 0x4B9B30 constructs the 0x7E4 dialog object and installs vtable 0x622F54; its
// real body is matched in Source/ui/free_ui.cpp, so the stub ctor below only
// keeps the VC6 EH frame by calling an external hook (the hook is empty here).
extern void __cdecl Hook_41EA60Ctor(void* p, char* a1);

// Minimal shapes of the shared owner classes whose matched methods are called
// from 0x41EA60: the 0x49F770 registration manager (the 0x422420 +0x420
// marker is RGE_Base_Game::Mark_422420).
extern void (__stdcall *g_61C2F4)(int a1, int a2, int a3, int a4);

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
#endif

// 0x420D10 — window child/scroll init. WIP success contract.
// 0x45EDE0's owner object, shared with Source/gfx/free_gfx.cpp: only the two
// pair fields and the four-argument method are needed by 0x420D10.
#include "gfx/C_cluster_45DF20.hpp"   // S45EDE0 (display device view)

// 0x422340's 0x208 screen/state object: the ctor at 0x45F8E0 and the two
// member calls at 0x45FB60/0x45FA20 are still lifted, so this TU models the
// class shape with a non-trivial ctor (to keep the original VC6 EH frame) and
// success-contract stubs. M_45FB60 returns 1 here so the native bring-up takes
// the original success branch.
extern void __cdecl Hook_422340Ctor(void* p, char* a1, int a2);

// 0x421FC0 (slot +0x58) — resize the game surface to w x h. No-op when the
// +0x6C dimensions already match. Full-screen draw mode (+0x68 bytes 0x3C/0x3D
// == 2): hide the cursor, rebuild the draw area via 0x45E7E0(w,h,8) and set
// 0x6645AC. Windowed: refuse sizes above the display (CreateICA "DISPLAY"),
// pick the popup or overlapped style at +0x3C, SetWindowPos, and grow the
// window by the non-client border until the client rect is w x h. Both paths
// end in the 0x66EA48 0x49F960 notification.
#ifndef MATCHED_NATIVE
typedef TRect RectFC0;    // GetWindowRect/GetClientRect/SetWindowPos declared above
#endif

// 0x4222C0 — play sound `id` from the +0x8C sound table: 0 without a table
// or entry, else set its two parameters (0x520C10, 0x520BE0) and return the
// 0x520A80(1) play result.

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
// 0x41F0C0 — CD check (config +0x408 enables it; else 1). With a1 > 0: count
// the slots 1..9 where the +0x1B0 object's 0x42D580(slot) == 2 and this
// object's 0x421860(slot-1) holds, and return a1 <= count * cfg +0x40C.
// Otherwise 1 when 0x66456C is set; else read the CD root from the registry
// (+0x1D4 -> 0x4BE010 with 0x64D83C), require GetDriveTypeA == DRIVE_CDROM
// and GetVolumeInformationA, and return whether the volume label equals
// config +0x2FD (0x5FF460 _stricmp).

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
struct TFixedFileInfo465 {
    unsigned long sig, strucVer, fileVerMS, fileVerLS;
};
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);
// Called through the 0x5ECE26..0x5ECE4A import thunks, so not dllimport.
extern "C" long __stdcall DirectPlayCreate(TGuid465* guid, TDPlay465** dp, void* outer);
extern "C" unsigned long __stdcall GetFileVersionInfoSizeA(char* file, unsigned long* handle);
extern "C" int __stdcall GetFileVersionInfoA(char* file, unsigned long handle,
                                             unsigned long len, void* data);
extern "C" int __stdcall VerQueryValueA(void* block, char* sub, void** buf, unsigned int* len);
extern "C" __declspec(dllimport) void* __stdcall GetModuleHandleA(char* name);
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameA(void* mod, char* buf,
                                                                          unsigned long size);
extern "C" __declspec(dllimport) void* __stdcall GlobalAlloc(unsigned int flags, unsigned long size);
extern "C" __declspec(dllimport) void* __stdcall GlobalLock(void* mem);
extern "C" __declspec(dllimport) int __stdcall GlobalUnlock(void* mem);
extern "C" __declspec(dllimport) void* __stdcall GlobalFree(void* mem);
#endif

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
extern int g_664304_4206A0;       // 0x664304 key
extern int g_664300_4206A0;       // 0x664300 repeat count
extern int g_6642fc_4206A0;       // 0x6642FC Ctrl down
extern int g_6642f8_4206A0;       // 0x6642F8 Alt down
extern int g_6642f4_4206A0;       // 0x6642F4 Shift down
#include "types/game/C_global_669558.h"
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

// ---- 0x420FA0 per-second timing roll-over --------------------------------
// Thirty 0x20-byte timing slots live at +0x554 (slot 0 = whole frame, the
// 0x41C800 accumulator adds into .cur). Every unfrozen slot moves cur->last,
// cur2->last2 and restamps; the frame slot's last becomes the wall time since
// its stamp (or the summed slots). Slot 4 = frame minus summed, slot 9 =
// slot 2 minus slots 6+7; +0x548/+0x550/+0x54C become per-second rates of the
// +0x530/+0x538/+0x534 counters, slot 81 is dispatched, and with the 0x66457C
// timing log open on game state 4 one line of per-frame averages is written.
// Then the counters move to +0x53C..+0x544 and reset.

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

#ifdef MATCHED_NATIVE
#else
#endif
#ifdef MATCHED_NATIVE
#else
#endif

extern unsigned int (__stdcall *cv_61c3c8)();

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

#include "engine-late/C_vt62D238.hpp"

#include "ui/C_vt622368.hpp"   // folded: T4207F0Player
#include "game/C_global_66451C.hpp"
extern int g_6645b0;

// ---- RGE_Base_Game members moved from app/free_app.cpp (address order) ----

// 0x41EFE0 — six-argument dialog font setup. Retrieve the dialog text into
// buf[0x100] through vtable slot +0x24 (0x65,buf,0x100), convert its charset
// byte via the matched 0x5FD067, build the 0x3C-byte LOGFONT-like font
// (height = -g_61c1a4(a3,0x60,0x48); width/escapement/orientation 0; weight
// a4; italic a6; underline 0; strikeout a5; charset the converted byte;
// out/clip precision 0; quality/pitch 2; facename copied from a2), then pass
// &font to g_61c03c.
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
extern int (__stdcall *g_61c1a4)(int a1, int a2, int a3);
extern int (__stdcall *g_61c03c)(T41EFE0Font* a1);

// sub_41F5F0 (VA 0x41F5F0, 0x11 bytes) - member: calls the global function
// pointer 0x61C2F4 with (field_28, 0x10, 0, 0).
extern void (__stdcall *g_61C2F4)(int, int, int, int);

// 0x41F6A0 — 12-byte record table lookup.

// sub_41F6E0 (VA 0x41F6E0) - member getter over the int array at +0x8c, bounded
// by the signed word count at +0x88; 0 when null/out of range.

// 0x41F840 — validated short index into a record's pointer array.

// 0x41F880 — search a fixed nine-entry integer slot set.

// 0x41F8A0 — pass the window handle at +0x28 to the global API slot.
extern int (__stdcall *g_61C2CC)(void* hwnd);

extern void (__stdcall *g_61C284)(int a1);
extern void (__stdcall *g_61C288)(int a1, int a2, int a3);

#undef F41ED90
#undef U421320
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV

// 0x464A30 — write the list file: "1.04" tag, next id, selection, count and
// every record (0x463DF0).
#pragma intrinsic(strcpy)
MATCH_FUNC(0x464A30)
void RGE_Game_Info::Save_464A30(char* name)
{
    ((Fn4378C0_2)sub_4378C0)(g_669558, 0x652ad4);
    strcpy(name_14, name);
    int fd = sub_4BE7E0(name, 0x8309, 0x180);
    if (fd != -1) {
        sub_4BEBD0(fd, &g_652a54, 4);
        sub_4BEBD0(fd, &next_id_118, 4);
        sub_4BEBD0(fd, &index_0, 4);
        sub_4BEBD0(fd, &count_4, 4);
        if (count_4 > 0)
            for (int i = 0; i < count_4; i++)
                ((TPlayerProfile*)items_8[i])->Save_463DF0(fd);
        sub_4BE860(fd);
    }
}
#pragma function(strcpy)
#pragma intrinsic(strcpy)

#pragma function(strcpy)
// 0x464AF0 — rescan the campaign directory: count the matches, build one
// campaign file object per match and rebind every record to the new list.
MATCH_FUNC(0x464AF0)
void RGE_Game_Info::Scan_464AF0()
{
#ifndef MATCHED_NATIVE   // game object path field is an int
    if (tables_10) {
        for (int i = 0; i < count_c; i++) {
            TCampaignProgress* p = (TCampaignProgress*)tables_10[i];
            if (p) {
                p->Free_462F00();
                sub_5F90B0(p);
            }
        }
        sub_5F90B0(tables_10);
        tables_10 = 0;
    }
    Find_464AF0 fdata;
    char path[260];
    ((Sprintf1_464AF0)sub_5FCE14_sprintf)(path, g_str_s_cpn_652AF4,
                                          g_game_6645c4->progInfo_24->dir_e49);
    int h = _findfirst(path, &fdata);
    count_c = 0;
    if (h != -1) {
        do {
            count_c++;
        } while (_findnext(h, &fdata) != -1);
    }
    if (count_c > 0) {
        tables_10 = (char**)sub_5F8FF0(count_c, 4);
        ((Sprintf1_464AF0)sub_5FCE14_sprintf)(path, g_str_s_cpn_652AF4,
                                              g_game_6645c4->progInfo_24->dir_e49);
        h = _findfirst(path, &fdata);
        if (h != -1) {
            int i = 0;
            for (;;) {
                tables_10[i] = (char*)new T464AF0Cpn(fdata.name);
                if (_findnext(h, &fdata) == -1)
                    break;
                i++;
            }
        }
    } else
        tables_10 = 0;
    for (int j = 0; j < count_4; j++)
        ((TPlayerProfile*)items_8[j])->SetCampaigns_464240((int)tables_10, count_c);
#endif
}
#pragma intrinsic(strcpy)

#pragma function(strcpy)
// 0x464CA0 — append a fresh record named `name` (next id, current campaign
// files) and select it.
#pragma intrinsic(memcpy)
MATCH_FUNC(0x464CA0)
char RGE_Game_Info::Add_464CA0(char* name)
{
#ifndef MATCHED_NATIVE   // record ctor (0x463AC0) is guest-only
    next_id_118++;
    char** nb = (char**)sub_5F8FF0(count_4 + 1, 4);
    memcpy(nb, items_8, count_4 * 4);
    sub_5F90B0(items_8);
    items_8 = nb;
    items_8[count_4] = (char*)new TPlayerProfile(name, next_id_118, tables_10, count_c);
    index_0 = count_4;
    count_4++;
#endif
    return 1;
}
#pragma function(memcpy)
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x464D70)
char RGE_Game_Info::SetName_464D70(char* a1)
{
    int i = index_0;
    if (i < 0)
        return 0;
    ((TPlayerProfile*)items_8[i])->SetName_4642A0(a1);
    return 1;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x464D90)
bool RGE_Game_Info::Set_464D90(int value)
{
    if (value < count_4) {
        index_0 = value;
        return true;
    }
    index_0 = -1;
    return false;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x464DB0)
char RGE_Game_Info::SelectCampaign_464DB0(int a1)
{
    int i = index_0;
    if (i < count_4 && i >= 0)
        return ((TPlayerProfile*)items_8[i])->SelectCampaign_4642D0(a1);
    return 0;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x464DE0)
char RGE_Game_Info::SelectScenario_464DE0(int a1, int a2)
{
    int i = index_0;
    if (i >= 0 && i < count_4)
        return ((TPlayerProfile*)items_8[i])->SelectScenario_4644C0(a1, a2);
    return 0;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
// 0x464E10 — copy every record name into a new string table at *out and
// report the selection.
MATCH_FUNC(0x464E10)
int RGE_Game_Info::Names_464E10(char*** out, int* sel)
{
    if (count_4 > 0) {
        *out = (char**)sub_5F8FF0(count_4, 4);
        for (int i = 0; i < count_4; i++)
            sub_499C40((int*)&(*out)[i], ((T43FAB0*)items_8[i])->Other_43FAB0());
        *sel = index_0;
    }
    return count_4;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
// 0x464E80 — copy every campaign file name into a new string table at *out
// and report the selected record's campaign (0x464420).
MATCH_FUNC(0x464E80)
int RGE_Game_Info::Tables_464E80(char*** out, int* sel)
{
    if (count_c > 0) {
        *out = (char**)sub_5F8FF0(count_c, 4);
        for (int i = 0; i < count_c; i++)
            sub_499C40((int*)&(*out)[i], ((TCampaignFile*)tables_10[i])->Name_4228E0());
        int k = index_0;
        if (k < count_4 && k >= 0)
            *sel = ((TPlayerProfile*)items_8[k])->CampaignIndex_464420();
    }
    return count_c;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x464F00)
int RGE_Game_Info::ScenarioNames_464F00(int a1, int* sel)
{
    int i = index_0;
    if (i < count_4 && i >= 0) {
        *sel = ((TPlayerProfile*)items_8[i])->GetScenario_464490();
        return ((TPlayerProfile*)items_8[index_0])->ScenarioNames_464500(a1, (int)sel);
    }
    *sel = -1;
    return -1;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x464F50)
int RGE_Game_Info::GetScenario_464F50()
{
    int i = index_0;
    if (i < count_4 && i >= 0)
        return ((TPlayerProfile*)items_8[i])->GetScenario_464490();
    return -1;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x464F70)
int RGE_Game_Info::CampaignIndex_464F70()
{
    int i = index_0;
    if (i < count_4 && i >= 0)
        return ((TPlayerProfile*)items_8[i])->CampaignIndex_464420();
    return -1;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x464F90)
int RGE_Game_Info::ScenarioCount_464F90()
{
    int i = index_0;
    if (i < count_4 && i >= 0)
        return ((TCampaignFile*)items_8[i])->Count_5AC760();
    return -1;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x464FB0)
void RGE_Game_Info::M_464FB0(int v)
{
    int i = index_0;
    if (i < count_4 && i >= 0)
        ((TPlayerProfile*)items_8[i])->SetInt_464480(v);
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x464FD0)
char* RGE_Game_Info::Other_464FD0()
{
    if (index_0 < 0)
        return 0;
    return ((T43FAB0*)items_8[index_0])->Other_43FAB0();
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x464FF0)
int RGE_Game_Info::ProfileId_464FF0()
{
    if (index_0 < 0)
        return -1;
    return ((TPlayerProfile*)items_8[index_0])->Get_464290();
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x465010)
void RGE_Game_Info::CompleteScenario_465010()
{
    int i = index_0;
    if (i < count_4 && i >= 0)
        ((TPlayerProfile*)items_8[i])->CompleteScenario_464530();
    Save_464A30(name_14);
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x465040)
char RGE_Game_Info::IsScenarioDone_465040(int a1)
{
    int i = index_0;
    if (i < count_4 && i >= 0)
        return ((TPlayerProfile*)items_8[i])->IsScenarioDone_464550(a1);
    return 0;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
MATCH_FUNC(0x465070)
int RGE_Game_Info::OpenScenario_465070()
{
    int i = index_0;
    if (i < count_4 && i >= 0)
        return ((TPlayerProfile*)items_8[i])->OpenScenario_464580();
    return -1;
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
// 0x465090 — delete record `idx` (0x463D60 + free), close the gap in +0x08
// and pull the current index back when it pointed past the new end.
MATCH_FUNC(0x465090)
void RGE_Game_Info::Remove_465090(int idx)
{
    if (idx >= 0 && idx < count_4) {
        TPlayerProfile* it = (TPlayerProfile*)items_8[idx];
        if (it) {
            it->Free_463D60();
            sub_5F90B0(it);
        }
        for (int i = idx; i < count_4 - 1; i++)
            items_8[i] = items_8[i + 1];
        count_4--;
        if (index_0 == count_4)
            index_0 = count_4 - 1;
    }
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
// 0x465100 — dispatch through the array at +8 using the index at +0.
MATCH_FUNC(0x465100)
void RGE_Game_Info::ReadSetup_465100()
{
    ((TPlayerProfile*)items_8[index_0])->Other_4645A0();
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
// 0x465110 — dispatch through the array at +8 using the index at +0.
MATCH_FUNC(0x465110)
void RGE_Game_Info::ApplySetup_465110()
{
    ((TPlayerProfile*)items_8[index_0])->Other_464610();
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
// 0x465120 — dispatch unless the index is -1.
MATCH_FUNC(0x465120)
void RGE_Game_Info::ReadSetup2_465120()
{
    if (index_0 == -1)
        return;
    ((TPlayerProfile*)items_8[index_0])->Other_4646D0();
}
#pragma intrinsic(memcpy)
#pragma intrinsic(strcpy)

#pragma function(memcpy)
#pragma function(strcpy)
// 0x465140 — apply the current record's game settings (0x464720); with no
// record, apply a default 0x84-byte settings block through the game object
// (0x5BAB10) while keeping its two bytes 0x5BB140/0x5BB150.
MATCH_FUNC(0x465140)
void RGE_Game_Info::Apply_465140()
{
    ((Fn4378C0_4)sub_4378C0)(g_comm_handler_664520->log_160c, 5, 0x652afc, index_0);
    if (index_0 == -1) {
        T463320Slot* s = (T463320Slot*)sub_5F8F60(0x84);
        s->field_00 = 1;
        s->field_04 = 0xd;
        s->field_08 = 0;
        s->field_0c = 1;
        s->field_10 = 1;
        s->field_14 = 0;
        s->field_18 = 0;
        s->b_5e = 1;
        s->b_5f = 0;
        s->b_60 = 0;
        s->b_61 = 0;
        s->field_64 = 0;
        s->field_68 = 0;
        s->b_6c = 0;
        s->b_6d = 0;
        s->b_6e = 0;
        s->b_6f = 0x4b;
        s->name_70[0] = 0;
        for (int i = 0; i < 9; i++) {
            s->b_1c[i] = 0x1e;
            s->f_28[i] = 0x1e;
            s->b_4c[i] = i + 1;
            s->b_55[i] = 0;
        }
        unsigned char b1 = g_game_6645c4->Get_5BB140();
        unsigned char b2 = g_game_6645c4->Get_5BB150();
        g_game_6645c4->M_5BAB10((int)s);
        g_game_6645c4->SetByte_5BB1E0(b1);
        g_game_6645c4->SetByte_5BB1F0(b2);
        sub_5F90B0(s);
        return;
    }
    ((TPlayerProfile*)items_8[index_0])->M_464720();
}
#pragma intrinsic(memcpy)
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
MATCH_FUNC(0x465270)
int sub_465270()
{
#ifdef MATCHED_NATIVE
    return 1;
#else
    unsigned char ok;
    TDPlay465* dp;
    TFixedFileInfo465* info;
    TDPlay465* dp2;
    unsigned long handle;
    unsigned int len;
    void* mem;
    TGuid465 guid;
    char path[0x100];
    char text[0x100];

    dp2 = 0;
    guid = g_642f88;
    if (DirectPlayCreate(&guid, &dp, 0) != 0)
        return 0;
    if (dp != 0)
    {
        if (dp->QueryInterface(&g_62e378, (void**)&dp2) != 0)
            return 0;
        dp->Release();
    }
    ok = 0;
    len = 0;
    info = 0;
    void* mod = GetModuleHandleA(g_str_dplayx_652BB0);
    if (mod != 0)
    {
        GetModuleFileNameA(mod, path, 0x100);
        unsigned long size = GetFileVersionInfoSizeA(path, &handle);
        if (size != 0)
        {
            mem = GlobalAlloc(2, size);
            if (mem != 0)
            {
                void* data = GlobalLock(mem);
                if (data != 0)
                {
                    GetFileVersionInfoA(path, handle, size, data);
                    if (VerQueryValueA(data, g_str_x_651100, (void**)&info, &len))
                    {
                        unsigned short build = (unsigned short)info->fileVerLS;
                        unsigned short major = (unsigned short)(info->fileVerMS >> 16);
                        unsigned short minor = (unsigned short)info->fileVerMS;
                        unsigned short rel = (unsigned short)(info->fileVerLS >> 16);
                        sub_5FCE14(text, g_str_dplay_version_found_d_d_d_d_652B3C, major, minor, rel, build);
                        if (major > 5)
                            ok = 1;
                        if (major == 5)
                        {
                            if (minor > 0 || rel >= 0x7fe)
                                ok = 1;
                            else
                                ok = 0;
                        }
                        else if (major == 4)
                        {
                            if (minor > 7)
                                ok = 1;
                            if (minor == 7)
                            {
                                if (rel > 0 || build > 0xb1)
                                    ok = 1;
                                else
                                    ok = 0;
                            }
                            else if (minor == 6)
                            {
                                if ((rel == 3 && build >= 0x204) || rel > 3)
                                    ok = 1;
                                else
                                    ok = 0;
                            }
                        }
                        else if (major == 1)
                        {
                            if (minor == 2 && rel == 3 && build == 0xc)
                                ok = 1;
                        }
                    }
                    GlobalUnlock(mem);
                }
                GlobalFree(mem);
            }
        }
    }
    dp2->Release();
    return ok;
#endif
}
#undef CFG41D6A0
#undef CI41D6A0
#undef APPV
