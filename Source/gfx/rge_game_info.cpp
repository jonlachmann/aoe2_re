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
class T41C330Reg { public: void WriteInt_4BDF50(int a, const char* s, int v); void D_4BDF10(); };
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
struct T41C330Rec { int obj; int a; int b; };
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
    T41C330Reg* reg_1d4;          // +0x1D4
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
#endif

#ifndef MATCHED_NATIVE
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
class T422DE0 { public: void M_422DE0(void* screen); };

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
extern int (__stdcall *g_61c324)();
extern int (__stdcall *g_61c320)();
extern int (__stdcall *g_61c308)(int a1, int a2);
extern int (__stdcall *g_61c31c)(int a1);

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
class T41DC10Obj {
public:
    char pad_00[0x110];
    T41DC10Obj(int a1);
};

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

// The 0x47C4 / 0x7B0 screen shells (0x5C0 is TSound_Driver). Constructed now through the
// reconstructed 0x425750 / 0x5200F0 entry bodies plus the byte-exact setters.
struct TScreen47C4 { char pad[0x47c4]; };
struct TScreen7B0  { char pad[0x7b0]; };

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
class TRegApp { public: int M_4BE080(int a, const char* s); char* M_4BE010(int a, const char* s); void WriteInt_4BDF50(int a, const char* s, int v); };
class T462B50 { public: char pad[0x274]; T462B50(); };
class T4647C0 { public: char pad[0x11c]; T4647C0(char* s); };
class T4CFAC0 { public: char pad[0x10c]; T4CFAC0(char* s); };
struct MemStatApp { unsigned long dwLength, dwMemoryLoad, dwTotalPhys, dwAvailPhys, dwTotalPageFile, dwAvailPageFile, dwTotalVirtual, dwAvailVirtual; };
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
    TRegApp* reg_1d4;               // +0x1D4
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
class T41EEE0 {
public:
    int CreateFont_41EEE0(int dc, int id, int flag);
};
struct TTextMetric41E {
    int height, ascent, descent, intLeading, extLeading, aveWidth, maxWidth,
        weight, overhang, aspX, aspY;
    char first, last, def, brk, italic, under, strike, pitch, charset;
};
struct TFontEntry41E { int font; int aveWidth; int height; };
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
class T420F20Dev { public: void Present_45EF10(int* a1); };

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
#ifndef MATCHED_NATIVE
struct TTm41F200 { int sec, min, hour, mday, mon, year, wday, yday, isdst; };
class T41F200Reg {
public:
    char pad_00[0x110];
    T41F200Reg(char* key);     // 0x4BDE90
    ~T41F200Reg();             // 0x4BDF10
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

#ifdef MATCHED_NATIVE
#else
#endif
#ifdef MATCHED_NATIVE
#else
#endif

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

// Family at 0x41C860: a table of 32-byte entries starting at +0x554. The
// three dword getters and the setter all index the same entry array:
//   entry+0x00 -> this+0x554 (M_41C8C0)
//   entry+0x04 -> this+0x558 (M_41C880)
//   entry+0x14 -> this+0x568 (M_41C8A0, written by M_41C860)
struct Entry32_554 {
    int field_0;              // +0x00
    int field_4;              // +0x04
    char pad_08[0x14 - 0x08];
    int field_14;             // +0x14
    char pad_18[0x20 - 0x18];
};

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

// 0x41F8B0 — one-shot latch: if +0x1F4 is unset, either run 0x48B4F0 on the
// +0x1E8 object or publish +0x28/-0xC/+0x1FC through the two global calls,
// then mark +0x1F4.
class T41F8B0Obj48B4F0 {
public:
    void Enable_48B4F0();
};
extern void (__stdcall *g_61C284)(int a1);
extern void (__stdcall *g_61C288)(int a1, int a2, int a3);

// 0x41FAA0 — forward an int through the object at +0x1e8.
class T48B3C0 {
public:
    int Other_48B3C0(int a1);
};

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
