// panel_ez.cpp: TU122 of the original link order (0x4A2370-0x4A6930), low confidence; name: stem.
// Classes: vt:0x622060 nv:0x4A3370; debug name "panel_ez" (TEasy_Panel in the Genie naming, unconfirmed)
// Assembled by Scripts/tu_move.py from Source/ui/C_TRIBE_Screen_Options.cpp, Source/ui/C_cluster_4A3BB0.cpp, Source/ui/C_vt621F6C.cpp, Source/ui/S4A68A0.cpp; functions in address order (docs/source_layout.md).
// Left in their files (boundary not settled by the evidence): 0x4A68A0, 0x4A68C0.

// ---- from Source/ui/C_vt621F6C.cpp
#include "C_vt621F6C.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "matched_mem.h"
#include "C_cluster_49F630.hpp"
#include "C_cluster_4A3BB0.hpp"
#include "ui/S4AGetBulk.hpp"
#include "ui/S4ASetBulk.hpp"

// 0x4A0250 — panel base deleting dtor: dtor 0x4A03B0, free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td4a03b0 {
public:
    void Other_4a03b0();
};

// 0x4A03B0 — panel base destructor body. Reinstall the 0x621F6C vtable word,
// release mouse capture (0x4A1CD0), drop the panel from the panel system
// (unlink its named node when registered, then clear the slots naming it),
// unlink and free its node in the parent chain, delete the clip region, ask
// the parent for a full redraw and free the name. No members with dtors, so
// no EH frame; the raw vtable store keeps the native layout (see 0x4A2C00).
extern "C" __declspec(dllimport) int __stdcall DeleteObject(void* h);
class C_vt621F6C_4A03B0 {
public:
    int field_00;
    ~C_vt621F6C_4A03B0();
};

// 0x4A05D0 — detach a doubly-linked node: fix the +0x58/+0x5C head/tail when
// it is either end, relink its neighbours, clear the +0x3C owner slot when it
// matches, then zero the node's own links.
#include "ui/C_vt621F6C.hpp"   // folded: T4A05D0Node, T4A1440Node

// 0x4A08C0 — mode store at +0x38 with guarded 0x61C30C/0x61C278 replays only
// when the +0x20 subtree and the +0x6C/+0x70 pair are all present.
extern int (__stdcall *g_61c30c)(int a1);
extern void (__stdcall *g_61c278)(int a1, int a2, int a3);
#include "ui/C_vt621F6C.hpp"

// 0x4A1CD0 — if the +0x68 registration is set, detach it from the manager at
// 0x66EA48 only when that manager reports this exact object, then clear it.
extern void (*g_pfn_61c320)();
#include "ui/C_TRIBE_Screen_Options.hpp"

// 0x4A1E50 — when the +0x40 subobject exists, forward through its 0x4A1EA0
// method; otherwise map the masked a1 selector to the +0xE0 value.
class T4A1EA0 {
public:
    void SetChildOrder_4A1EA0(void* a1, int a2, short a3);
};
// S4A1E50: ui/C_vt621F6C.hpp

// 0x4A2060 — panel name pointer (+0x1C).
#include "ui/C_vt621F6C_views.hpp"   // S4A2060 / T4A5C10Panels

// S4A2100: ui/C_vt621F6C.hpp

// Minimal owners of the callees reached at the end of the ctor. Both bodies are
// already matched elsewhere (0x4A2070, 0x49F650); only the mangled symbols are
// needed here so the relocatable calls resolve.
#include "ui/C_vt622060.hpp"
#include "C_cluster_49F630.hpp"

#include "ui/T45F5C0Entry.hpp"

extern int (__stdcall *cv_61C05C)(void* a1, int a2, int a3, void* a4);
extern int __cdecl sub_5FF460(char* a1, char* a2);
extern char* __cdecl sub_5FEE50(char* a1, int a2);
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);

class Td4a2c00 {
public:
    void Other_4a2c00();
};

// 0x4A2C00 — release the 0x622060 object: reinstall the derived vtable word,
// run the 0x4A2C70 teardown (which frees the +0x480/+0x478/+0x208.. owned
// blocks) and let the base destructor at 0x4A03B0 finish. Carries the dtor
// address in the class name so the VC6 destructor symbol is byte-comparable.
// The vtable store must be compiler-emitted (before the EH state = 0 store),
// so under VC6 the dtor uses a local vptr-carrying base (B4A2C00, dtor =
// 0x4A03B0) with the guest layout; natively the raw-store form is kept.
#ifndef MATCHED_NATIVE
class B4A2C00 {
public:
    virtual void vslot_00(int a1);
    ~B4A2C00();                    // 0x4A03B0
    char pad_04[0x58 - 4];
    void* first_child_58;       // +0x58 child chain head (TPanel)
};
class C_vt622060_4A2C00 : public B4A2C00 {
public:
    virtual void vslot_00(int a1);
    ~C_vt622060_4A2C00();
};
#else
class C_vt622060_4A2C00 : public C_vt621F6C_4A00E0 {
public:
    ~C_vt622060_4A2C00();
};
#endif
class T4A2C00Node {
public:
    virtual void vslot_00(int a1);
};

#include "gfx/TDrawArea.hpp"

// 0x4A2D50 — (re)build the shadow draw area (+0x480) when missing or when
// forced: with the draw system's +0x28 flags temporarily masked to bit 0,
// create the "<name> Shadow Panel" area, size it to the background picture
// (clamped to the panel), fill it with +0x468, draw the picture into it and
// remap the whole area through the +0x460 shadow table.
struct T4A2D50Sys {
    char pad_00[0x28];
    int flags_28;                 // +0x28
};
typedef int (__cdecl *Sprintf3_4A2D50)(char* dst, const char* fmt, int a1);

// 0x4A2F30 — thiscall forwarder to 0x4A0C10.
#include "ui/S4A0C10.hpp"   // T4A0C10

// 0x4A2F40 — two flag bytes at +0xF6/+0xF7: reset the +0x480 subobject on
// the first flag, then drive vtable slot 0xFC from the second. S4A2F40 is a
// call-only view for the one-argument +0xFC slot (local view kept: the
// header's slot_63 takes no argument).
class S4A2F40 {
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
    virtual void Vt_62();
    virtual void Dispatch_fc(int a1);
};

// The parent panel: only its +0x18/+0x1C extent is read.
struct T4A23E0Parent {
    char pad_00[0x18];
    int width;   // +0x18
    int height;  // +0x1C
};

extern int __cdecl sub_4BE490(int a1, int a2, int* a3, int* a4);
extern int __cdecl sub_5FCD56(char* str, char* fmt, ...);
extern int __cdecl sub_5FDCD4(char* path, int flags);
extern int __cdecl sub_5FDFB5(int fh, int off, int whence);
extern int __cdecl sub_5FDFA4(int fh);
extern void* __cdecl sub_5F8FF0(int n, int size);
extern int __cdecl sub_5FDADE(int fh, void* buf, int n);
extern int __cdecl sub_5FDA2B(int fh);

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))

// 0x4A33C0 — name setter at +0x100 (0x103-byte buffer terminated at +0x203)
// and the +0x204 value; a null source clears the first byte.
extern void __cdecl sub_5FCB40(void* dst, void* src, int n);

// 0x4A3710 — record the two selector bytes and publish a counter from the
// 0x61C040 allocator after notifying slot +0x10.
extern int (__stdcall *g_61C040)(int a1);

// 0x4A39F0 — set the +0x354 name from a1 (strcpy intrinsic) and the +0x458
// value from a2; a null name clears the first byte only.
#pragma intrinsic(strcpy)

// 0x4A55F0 — eight-argument virtual dispatch at slot 0x13C: reject a zero
// result, otherwise push the +0x40 subobject's first dword and one into
// a2's 0x4BA530 method and report success. S4A55F0: call-only view for slot
// +0x13C (local view kept: TEasy_Panel declares slots up to +0x134 only).
class S4A55F0 {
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
    virtual void Vt_62();
    virtual void Vt_63();
    virtual void Vt_64();
    virtual void Vt_65();
    virtual void Vt_66();
    virtual void Vt_67();
    virtual void Vt_68();
    virtual void Vt_69();
    virtual void Vt_70();
    virtual void Vt_71();
    virtual void Vt_72();
    virtual void Vt_73();
    virtual void Vt_74();
    virtual void Vt_75();
    virtual void Vt_76();
    virtual void Vt_77();
    virtual void Vt_78();
    virtual int Dispatch_13c(int a1, int a2, int a3, int a4, int a5,
                            int a6, int a7, int a8);
};

class T4BA530_4A55F0 {
public:
    void SetScrollbar_4BA530(int a1, int a2);
};

// T4A5C10: ui/C_vt621F6C.hpp

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
// Helpers for 0x4A5C10; the palette/mixer subobjects are reached through the
// object at +0x20 and the g_game_6645c4 app fields at +0x1E8/+0x34.
#include "ui/C_TribePopUpHelp.hpp"
class T48A8C0Call {
public:
    int LoadCursors_48A8C0(char* a2, int a3, int a4);
};
class T45EF10Call {
public:
    void Present_45EF10(long* a2);
};
#include "gfx/C_cluster_45F5C0.hpp"
// The panel system 0x66EA48 (ui/C_cluster_49F630.hpp) as 0x4A5C10 calls it:
// 0x49FE60/0x49FE90 are void there, but 0x4A5C10 returns whatever they leave
// in EAX, so this TU uses the int-returning view T4A5C10Panels
// (ui/C_vt621F6C_views.hpp; native forwarding aliases in host/matched_pe_aliases.cpp).

// Callees of 0x4A6290: the 0x6645C4 app (cursor set 0x41FA40, 0x41FAA0) and
// its +0x1E8 object (0x48A850 stores the +0x488 cursor id).
#include "app/C_vt61DF78.hpp"   // basegame object (0x6645C4)
class T4A62901E8 {
public:
    void SetInt_48A850(int v);
};
// The 0x622060 vtable as seen by 0x4A6290 (+0xDC builds the pending text).
extern "C" __declspec(dllimport) void* __stdcall LoadCursorA(void* inst, const char* name);

// Owners of the 0x4A6360 callees: the panel name accessor 0x4A2060 and the
// 0x66EA48 screen registry's remove-by-name 0x49F960.
class T4A6360Panel {
public:
    char* Get_4A2060();
};

// Layout/vtables used by 0x4A6570: the +0x498 hot-spot panels (slot +0xCC hit
// test), their +0x5B0 help-string ids and +0x6C8 sound ids, the +0x490 help
// panel (+0x14 show, +0xFC set text, +0x104 set string id, +0x6C visible).
class T4A6570Spot {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50();
    virtual int HitTest_CC(int x, int y);   // +0xCC
};
class T4A6570Help {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04();
    virtual void Show_14(int v);            // +0x14
    virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
    virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21();
    virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25();
    virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29();
    virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33();
    virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37();
    virtual void s38(); virtual void s39(); virtual void s40(); virtual void s41();
    virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45();
    virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49();
    virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53();
    virtual void s54(); virtual void s55(); virtual void s56(); virtual void s57();
    virtual void s58(); virtual void s59(); virtual void s60(); virtual void s61();
    virtual void s62();
    virtual void SetText_FC(char* text, int a2);           // +0xFC
    virtual void s64();
    virtual void SetStringId_104(int id, int a2, int a3);  // +0x104
    char pad_04[0x6c - 4];
    int field_6c;                 // +0x6C
};
class T4A6570App {
public:
    void PlaySound_4222C0(int id, int a2, int a3);
};
struct T4A6570Self {
    char pad_00[0x48c];
    int field_48c;                // +0x48C keep help visible
    T4A6570Help* field_490;       // +0x490 help panel
    int field_494;                // +0x494 hot-spot count
    T4A6570Spot* field_498[(0x5b0 - 0x498) / 4];  // +0x498
    int field_5b0[(0x6c8 - 0x5b0) / 4];           // +0x5B0 help string ids
    int field_6c8[(0x7e0 - 0x6c8) / 4];           // +0x6C8 sound ids
    T4A6570Spot* field_7e0;       // +0x7E0 current hot spot
};

// pnl_txt setter view (bodies 0x4BBA00..0x4BBAC0 in ui/C_pnl_txt.cpp), kept
// here for 0x4A66F0.
#include "ui/C_pnl_txt.hpp"

// 0x4A6730 — slot +0x154: create the 0x27C-byte TRIBE screen (TRIBE_Panel_Timeline)
// on `parent`'s draw area with four colour records from the game object
// (index 13 when negative), then enter it through 0x5B0530. A failed
// allocation/setup flags this panel's +0xDC.
#include "sim/C_vt62C064.hpp"
#include "gfx/C_cluster_45DF20.hpp"

#undef RGB_4A23E0
#pragma intrinsic(strcpy)

// ---- from Source/ui/C_TRIBE_Screen_Options.cpp
#include "globals.hpp"   // structure pass 2: named guest data
#include "gfx/C_vt6203EC.hpp"
#include "gfx/C_vt61FB64.hpp"
#include "gfx/C_vt61F900.hpp"
#include "gfx/C_vt61F5B8.hpp"
#include "gfx/C_vt61EEA0.hpp"
#include "gfx/C_vt61EAD8.hpp"
#include "gfx/C_TribeTechHelpScreen.hpp"
#include "gfx/C_vt61FEAC.hpp"
#include "gfx/C_vt61FD48.hpp"
#include "gfx/C_vt61F71C.hpp"
#include "gfx/C_vt61F268.hpp"
#include "gfx/C_vt61F084.hpp"
#include "C_TRIBE_Screen_Options.hpp"
#include "matched_mem.h"
#include "ui/C_pnl_lst.hpp"
#include "game/C_global_6645C4.hpp"
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

extern void __cdecl Free_5F90B0(void* p);

extern void (__stdcall *g_61C06C)(void* a1, int a2);
extern int (__stdcall *g_61C098)(void* a1);
extern int (__stdcall *g_61C088)(int a1, int a2, int a3, int a4);

class Td447530 {
public:
    void Other_447530();
};

class Td448960 {
public:
    void Other_448960();
};

class Td44c170 {
public:
    void Other_44c170();
};

class Td45c8b0 {
public:
    void Other_45c8b0();
};
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
extern char g_662be0[];
// 0x503350 — options screen default constructor ("Options", "scr6"): the
// title, the 0x3EA back button, four numbered tab buttons (+0x800..+0x80C)
// and the hotkey info text (+0x7F0), the hotkey group list (+0x81C, with
// scroll bar) and key list (+0x828, with scroll bar) with their labels, the
// "waiting for key" note (+0x830, hidden); help ids, hotkeys loaded
// (0x5047A0), tab ring. Address-suffixed EH ctor view over the screen base
// (0x4B9B30 / 0x4B9B50), like 0x500940.
class T503350Ctl {
public:
    int SetTextId_4AF720(short state, int stringId);
    void SetTextColors_4BBA80(int color, int shadow);
    void M_4BBA40(int v);
    void M_4BBA00(int v);
    void M_4BD680(int v);
};
class B503350 {                   // local view kept: real screen-base ctor/dtor for the EH frame
public:
    virtual void vslot_00(int a1);
    B503350(char* name);          // 0x4B9B30
    ~B503350();                   // 0x4B9B50
    int M_4B9B60(int a1, char* a2, int a3, int a4);
    void SetF8_4A3410(int a, int b);
    void Set_4A39C0(int a, int b);
    void SetInt_4A39E0(int v);
    int M_4A4570(void* parent, TPanel** out, int id, int x, int y, int w, int h,
                 int font, int a9, int a10, int a11);
    int M_4A3D40(void* parent, TPanel** out, int id, int a4, int x, int y, int w,
                 int h, int a9, int a10, int a11);
    int M_4A3DE0(void* parent, TPanel** out, char* text, int a4, int x, int y, int w,
                 int h, int a9, int a10, int a11);
    int M_4A4830(void* parent, TPanel** out, char* text, int a4, int x, int y, int w,
                 int h, int a9, int a10, int a11);
    int CreateList_4A5230(void* parent, TPanel** out, int x, int y, int w, int h, int font);
    int M_4A55F0(TPanel** out, TPanel* list, int w);
    void SetInt_4A6500(TPanel* p);
    void M_4A6520(TPanel* child, int id, int a3);
    void SetCurrChild_4A1DD0(TPanel* p);
    void M_4A1FF0(TPanel** list, short n);
    char pad_04[0x14 - 4];
    int field_14;                 // +0x14
    int field_18;                 // +0x18
    char pad_1c[0xdc - 0x1c];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x330 - 0xe0];
    int field_330;                // +0x330
    int field_334;                // +0x334
    char pad_338[0x7e4 - 0x338];
};
class C_TRIBE_Screen_Options_503350 : public B503350 {
public:
    virtual void vslot_00(int a1);
    C_TRIBE_Screen_Options_503350();
    void Reload_5047A0();
    int mode_7e4;                 // +0x7E4
    unsigned char waiting_7e8;    // +0x7E8
    char pad_7e9[3];
    TPanel* title_7ec;        // +0x7EC
    TPanel* info_7f0;         // +0x7F0
    TPanel* field_7f4;        // +0x7F4
    TPanel* field_7f8;        // +0x7F8
    TPanel* btn_7fc[5];       // +0x7FC back + 4 tabs
    TPanel* field_810;        // +0x810
    TPanel* field_814;        // +0x814
    TPanel* group_lbl_818;    // +0x818
    TPanel* group_list_81c;   // +0x81C
    TPanel* group_bar_820;    // +0x820
    TPanel* key_lbl_824;      // +0x824
    TPanel* key_list_828;     // +0x828
    TPanel* key_bar_82c;      // +0x82C
    TPanel* note_830;         // +0x830
    unsigned char field_834;      // +0x834 rebinding (byte: 0x504720)
    char pad_835[3];
    int group_838;                // +0x838
    void* hotkeys_83c;            // +0x83C
    int caret_840;                // +0x840
    unsigned last_844;            // +0x844
    unsigned interval_848;        // +0x848
};
#define CTL503350(p) ((T503350Ctl*)(p))

// 0x446EA0 — TRIBE_Dialog_About constructor ("About Dialog"): a 580x502 frame with
// the parent's picture, two background text panels (+0x824/+0x828), the title,
// the version line, the product-id block (registry "PID", circle picture
// +0x834 when the 0x2424 string is empty), the copyright text, the logos
// picture (+0x838) and the Credits / OK buttons (Esc on OK) in a tab ring.
// local view kept: an EH ctor needs a real base class with the 0x4B0F30 ctor.
#include <stdio.h>
#include <string.h>
#include "ui/S4AGetBulk.hpp"
#include "ui/T4A5920Ctl.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
extern int g_64d4b0;
extern int g_64d4b4;
extern unsigned char g_64d4ac;
extern void* g_66451c;
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_
class T446EA0Panel {
public:
    virtual void Vt_00(); virtual void Vt_01(); virtual void Vt_02(); virtual void Vt_03();
    virtual void Vt_04(); virtual void Vt_05(); virtual void Vt_06(); virtual void Vt_07();
    virtual void Vt_08(); virtual void Vt_09(); virtual void Vt_10(); virtual void Vt_11();
    virtual void Vt_12(); virtual void Vt_13(); virtual void Vt_14(); virtual void Vt_15();
    virtual void Vt_16(); virtual void Vt_17(); virtual void Vt_18(); virtual void Vt_19();
    virtual void Vt_20(); virtual void Vt_21(); virtual void Vt_22(); virtual void Vt_23();
    virtual void Vt_24(); virtual void Vt_25(); virtual void Vt_26(); virtual void Vt_27();
    virtual void Vt_28(); virtual void Vt_29(); virtual void Vt_30(); virtual void Vt_31();
    virtual void Vt_32(); virtual void Vt_33(); virtual void Vt_34(); virtual void Vt_35();
    virtual void Vt_36(); virtual void Vt_37(); virtual void Vt_38(); virtual void Vt_39();
    virtual void Vt_40(); virtual void Vt_41(); virtual void Vt_42(); virtual void Vt_43();
    virtual void Vt_44(); virtual void Vt_45(); virtual void Vt_46(); virtual void Vt_47();
    virtual void Vt_48(); virtual void Vt_49(); virtual void Vt_50(); virtual void Vt_51();
    virtual void Vt_52(); virtual void Vt_53(); virtual void Vt_54(); virtual void Vt_55();
    virtual void Vt_56(); virtual void Vt_57(); virtual void Vt_58(); virtual void Vt_59();
    virtual void Vt_60(); virtual void Vt_61(); virtual void Vt_62(); virtual void Vt_63();
    virtual void Vt_64(); virtual void Vt_65(); virtual void Vt_66();
    virtual void SetBevel_10C(int a1, int c0, int c1, int c2, int c3, int c4, int c5);  // +0x10C
    void SetBackground_4BBAC0(int a, unsigned char b);
    int GetTextRect_4BD6A0(TRect* r);
    char pad_04[0x2a8 - 4];
    int hotkey_2a8;               // +0x2A8 (button hotkey: key, shift, ctrl, alt)
    int hotkeyShift_2ac;
    int hotkeyCtrl_2b0;
    int hotkeyAlt_2b4;
};
class T446EA0Pic {
public:
    T446EA0Pic();                 // 0x4B7F20
    int Setup_4B8040(void* area, void* parent, int x, int y, int w, int h, char* name,
                     int id, int a9, int a10);
    void M_4B81A0(int a1, int a2);
    int GetX_47DA00();
    int GetWidth_5C07A0();
    char pad_00[0x244];
};
#include "types/game/C_cluster_421880.h"
class T446EA0Reg { public: char* M_4BE010(int a1, char* name); };
class B446EA0_4B0F30 {
public:
    B446EA0_4B0F30(char* name);   // 0x4B0F30
    ~B446EA0_4B0F30();            // 0x4B11A0
    char pad_00[0x0c];
    int x_0c;                     // +0x0C
    char pad_10[0x20 - 0x10];
    void* area_20;                // +0x20 draw area
    char pad_24[0x328 - 0x24];
    unsigned char colors_328[6];  // +0x328 text colours
    char pad_32e[0x800 - 0x32e];
};
class C_vt61EAD8_446EA0 : public B446EA0_4B0F30 {
public:
    T446EA0Panel* title_800;      // +0x800
    T446EA0Panel* version_804;    // +0x804
    T446EA0Panel* pidLabel_808;   // +0x808
    T446EA0Panel* pidText_80c;    // +0x80C
    T446EA0Panel* label_810;      // +0x810
    T446EA0Panel* text_814;       // +0x814
    T446EA0Panel* label_818;      // +0x818
    T446EA0Panel* pid_81c;        // +0x81C
    T446EA0Panel* copyright_820;  // +0x820
    T446EA0Panel* back_824;       // +0x824
    T446EA0Panel* back_828;       // +0x828
    T446EA0Panel* credits_82c;    // +0x82C
    T446EA0Panel* ok_830;         // +0x830
    T446EA0Pic* circle_834;       // +0x834
    T446EA0Pic* logos_838;        // +0x838
    C_vt61EAD8_446EA0(TPanel* parent);
    int Setup_4B0FA0(void* area, TPanel* parent, int w, int h, char* pic, int pal, int a7);
    int Text_4A4830(void* parent, T446EA0Panel** out, char* text, int x, int y, int w, int h,
                    int font, int a9, int a10, int a11);
    int Label_4A4570(void* parent, T446EA0Panel** out, int id, int x, int y, int w, int h,
                     int font, int a9, int a10, int a11);
    int Pic_4A5920(void* parent, T446EA0Pic** out, char* name, int id, int x, int y, int w,
                   int h, int a9, int a10, int a11, int a12, int a13);
    int Add_4A3D40(void* parent, T446EA0Panel** out, int text, int text2, int x, int y, int w,
                   int h, int a9, int a10, int id);
    char* GetString_4A2180(int id);
    void GetString_4A2140(int id, char* buf, int len);
    void Link_4A1FF0(T446EA0Panel** list, short n);
    void SetCurrChild_4A1DD0(T446EA0Panel* child);
};
#endif
#ifndef MATCHED_NATIVE
// 0x447530 — TRIBE_Dialog_About destructor body: drop the fifteen child panels
// (0x4A2120), then the screen base dtor 0x4B11A0.
// local view kept: an EH dtor needs a real base class with the 0x4B11A0 dtor.
class B447530_4B11A0 {
public:
    virtual void vslot_00();
    ~B447530_4B11A0();            // 0x4B11A0
    void Destroy_4A2120(void* slot);
    char pad_04[0x800 - 4];
};
class C_vt61EAD8_447530 : public B447530_4B11A0 {
public:
    void* f_800[15];              // +0x800..+0x838 child panels
    virtual void vslot_00();
    ~C_vt61EAD8_447530();
};
#endif

#ifndef MATCHED_NATIVE
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_cluster_498F00.hpp"
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
class T447650Credits { public: T447650Credits(); char pad_00[0xc28]; };   // 0x4D6120
#endif
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#include "engine-late/C_vt62D238.hpp"
#include "ui/C_pnl_scbr.hpp"
#include "ui/C_vt621F6C_views.hpp"
#include "gfx/C_cluster_45DF20.hpp"
// 0x447E00 — TRIBE_Dialog_Config constructor ("Config Dialog", dlg_gam): the 724x506 frame,
// title, game speed radio group (+0x818), sound / music / scroll-speed sliders
// (+0x84C, +0x85C, +0x86C), mouse-button radio group (+0x834), screen-size radio
// group (+0x884, modes the display lacks disabled), hotkey group (+0x8A0), the
// +0x8AC check box and the OK / Cancel / Help buttons with a tab ring.
// WIP: 2880/2880 B, one instruction out of order: the mouse-button loop preheader
// sets its induction variables as i, &mouse_834[i], y (xor ebp; lea ebx; mov edi,0x73),
// ours as i, y, ptr. Tried inline/pre-computed y, pointer locals, do/while, y-driven
// loops, block-scoped counters and permute.py (6x60): no change. Batch 48
// (sched.sh window 55, IL order): `0x73 + i * 0x23` / `0x23 * i` in either or
// both calls, `&text_824[1 + i]`, `text_824 + i + 1` / `mouse_834 + i`,
// `&(text_824 + 1)[i]`, `&mouse_834[i + 0]`: the IL order stays i, y, ptr.
// local view kept: an EH ctor needs a real base class with the 0x4B0F30 ctor.
class B447E00_4B0F30 {
public:
    B447E00_4B0F30(char* name);   // 0x4B0F30
    ~B447E00_4B0F30();            // 0x4B11A0
    char pad_00[0x20];
    TDrawArea* field_20;        // +0x20 draw area
    char pad_24[0x800 - 0x24];
};
#include "app/ProgInfo.hpp"   // folded: S447E00Cfg, E5DF_Cfg, E5DF_KCfg, T459400Cfg, T451A60Cfg, V62CEE8_Cfg, S421FSub, SGOpts, T4ECF80Deep, T4EE340Cfg, T4EF220Cfg, T41C330Cfg, CfgE2D0
struct S447E00Snd {
    char pad_00[0x254];
    int volume_254;               // +0x254
};
class C_vt61EEA0_447E00 : public B447E00_4B0F30 {
public:
    int field_800;                // +0x800
    void* title_804;              // +0x804
    void* text_808[4];            // +0x808 game speed label + 3 captions
    TButtonPanel* speed_818[3];      // +0x818
    void* text_824[4];            // +0x824 mouse label + 3 captions
    TButtonPanel* mouse_834[3];      // +0x834
    void* text_840[3];            // +0x840 sound label, low/high
    TScrollBarPanel* sound_84c;        // +0x84C
    void* text_850[3];            // +0x850 music label, low/high
    TScrollBarPanel* music_85c;        // +0x85C
    void* text_860[3];            // +0x860 scroll label, low/high
    TScrollBarPanel* scroll_86c;       // +0x86C
    void* text_870[5];            // +0x870 screen size label + 3 captions
    TButtonPanel* size_884[4];       // +0x884
    void* text_894[3];            // +0x894 hotkey label + 2 captions
    TButtonPanel* hotkey_8a0[2];     // +0x8A0
    void* text_8a8;               // +0x8A8
    TButtonPanel* check_8ac;         // +0x8AC
    void* field_8b0[4];           // +0x8B0
    void* field_8c0[3];           // +0x8C0
    TButtonPanel* ok_8cc;            // +0x8CC
    TButtonPanel* cancel_8d0;        // +0x8D0
    TButtonPanel* help_8d4;          // +0x8D4
    int sound_8d8;                // +0x8D8
    int music_8dc;                // +0x8DC
    float speed_8e0;              // +0x8E0
    int scroll_8e4;               // +0x8E4
    int sound_8e8;                // +0x8E8
    int music_8ec;                // +0x8EC
    C_vt61EEA0_447E00(int a1, TPanel* parent);
    int Setup_4B0FA0(void* area, TPanel* parent, int w, int h, char* pic, int pal, int a7);
    void M_4A0890(int x, int y, int w, int h);
    int Label_4A4570(void* parent, void** out, int text, int x, int y, int w, int h, int a8,
                     int a9, int a10, int a11);
    int Button_4A4270(void* parent, TButtonPanel** out, int x, int y, int w, int h, int a7, int a8);
    int Check_4A4010(void* parent, TButtonPanel** out, int x, int y, int w, int h, int a7, int a8);
    int Scroll_4A5640(void* parent, TScrollBarPanel** out, int a3, int a4, int a5, int x, int y,
                      int w, int h);
    int Add_4A3D40(void* parent, TButtonPanel** out, int text, int text2, int x, int y, int w,
                   int h, int a9, int a10, int id);
    void SetCurrChild_4A1DD0(TButtonPanel* child);
    void Link_4A1FF0(TButtonPanel** list, short n);
    void SetInt_4A38F0(int v);
};
#endif
#ifndef MATCHED_NATIVE
// 0x448960 — TRIBE_Dialog_Config destructor body: drop every child panel group
// (0x4A2120), then the screen base dtor 0x4B11A0.
// local view kept: an EH dtor needs a real base class with the 0x4B11A0 dtor.
class B448960_4B11A0 {
public:
    virtual void vslot_00();
    ~B448960_4B11A0();            // 0x4B11A0
    void Destroy_4A2120(void* slot);
    char pad_04[0x804 - 4];
};
class C_vt61EEA0_448960 : public B448960_4B11A0 {
public:
    void* f_804;
    void* a_808[4];
    void* a_818[3];
    void* a_824[4];
    void* a_834[3];
    void* a_840[3];
    void* f_84c;
    void* a_850[3];
    void* f_85c;
    void* a_860[3];
    void* f_86c;
    void* a_870[5];
    void* a_884[4];
    void* a_894[3];
    void* a_8a0[2];
    void* f_8a8;
    void* f_8ac;
    void* a_8b0[4];
    void* a_8c0[3];
    void* f_8cc;
    void* f_8d0;
    void* f_8d4;
    virtual void vslot_00();
    ~C_vt61EEA0_448960();
};
#ifndef MATCHED_NATIVE
C_vt61EEA0_448960::~C_vt61EEA0_448960();   // moved to Source/ui/tribe_dialog_config.cpp
#endif
#endif
#ifndef MATCHED_NATIVE
// 0x448B70 — Config Dialog notify (slot +0xC4): OK applies hotkeys, the
// check box, game speed, mouse buttons, volumes and the screen size, then
// returns to the game screen (or the main menu); the sliders apply volume
// and scroll speed live; Cancel restores the values saved on open; Help
// opens the options (hotkey) screen. The radio-button checks are six
// separate `return 1` ifs: one || condition makes a single return block
// with six jumps, which cross-jumping merges into Help's return instead of
// the music slider's.
#include "ui/S498DC0.hpp"
#include "game/C_global_66451C.hpp"
#include "ui/C_cluster_4BDE90.hpp"
#include "sim/C_cluster_5200F0.hpp"
#include "sim/C_vt62AAE0.hpp"
#include "ui/C_vt6213C0.hpp"
#include <stdio.h>
extern int g_6542c0;
extern unsigned char g_6645d8;
#endif
#ifndef MATCHED_NATIVE
// 0x44BD30 — TRIBE_Dialog_Menu constructor ("Menu Dialog", dlg_men.sin): pick the
// optional rows from the game state (multiplayer / scenario / host flags),
// centre the 316x326 frame, then one 220x30 button per row from y (0x18,
// shrunk per hidden row), Esc on the last one, focus the first, tab ring,
// 0x4A38F0(0).
// WIP: register choice only: the original keeps all four flags on the stack and 0 in
// ebx (cmp byte [..], bl; push ebx); ours puts the mp flag in ebx and pushes immediate 0.
// Tried struct/array flags, init orders, if/else for the ternary, short n.
// local view kept: an EH ctor needs a real base class with the 0x4B0F30 ctor.
#include "sim/C_vt62C1E0.hpp"
#include "game/C_global_66451C.hpp"
#include "game/C_cluster_423AC0.hpp"
#include "engine-late/C_vt62D238.hpp"
class B44BD30_4B0F30 {
public:
    B44BD30_4B0F30(char* name);   // 0x4B0F30
    ~B44BD30_4B0F30();            // 0x4B11A0
    char pad_00[0x800];
};
class C_vt61F5B8_44BD30 : public B44BD30_4B0F30 {
public:
    TButtonPanel* f_800[11];
    C_vt61F5B8_44BD30(TPanel* parent);
    int Setup_4B0FA0(void* area, TPanel* parent, int w, int h, char* pic, int pal, int a7);
    void M_4A0890(int x, int y, int w, int h);
    int Add_4A3D40(void* parent, TButtonPanel** out, int text, int text2, int x, int y, int w,
                   int h, int a9, int a10, int id);
    void SetCurrChild_4A1DD0(TButtonPanel* child);
    void Link_4A1FF0(TButtonPanel** list, short n);
    void SetInt_4A38F0(int v);
};
#endif
#ifndef MATCHED_NATIVE
// 0x44C170 — TRIBE_Dialog_Menu destructor body: drop the eleven child panels at
// +0x800 (0x4A2120), then the screen base dtor 0x4B11A0.
// local view kept: an EH dtor needs a real base class with the 0x4B11A0 dtor.
class B44C170_4B11A0 {
public:
    virtual void vslot_00();
    ~B44C170_4B11A0();            // 0x4B11A0
    void Destroy_4A2120(void* slot);
    char pad_04[0x800 - 4];
};
class C_vt61F5B8_44C170 : public B44C170_4B11A0 {
public:
    void* f_800[11];
    virtual void vslot_00();
    ~C_vt61F5B8_44C170();
};
#ifndef MATCHED_NATIVE
C_vt61F5B8_44C170::~C_vt61F5B8_44C170();   // moved to Source/ui/tribe_dialog_menu.cpp
#endif
#endif

#ifndef MATCHED_NATIVE
// 0x44C1E0 — menu button handler: save (1, 13 = save and quit; the
// multiplayer save screen outside 0x4217B0 mode), load (2), quit-and-load
// (3), back to the game (8), quit (4), options (5, 0x447E00), achievements
// (7), help (10, 0x446EA0), restart (11), resume (6), resign (12); every
// screen built with new (EH states 0..7).
#include "ui/C_cluster_49F630.hpp"
#include "ui/C_scr_game.hpp"
extern int g_74067C;
class T44C1E0Load { public: T44C1E0Load(int a1, int a2, int a3, int a4); char pad_00[0xa18]; };  // 0x504EB0
class T44C1E0Opts { public: T44C1E0Opts(int a1, TPanel* parent); char pad_00[0x8f0]; };     // 0x447E00
class T44C1E0Ach { public: T44C1E0Ach(char* title, int a2); char pad_00[0xc9c]; };              // 0x4CFC10
class T44C1E0Help { public: T44C1E0Help(TPanel* parent); char pad_00[0x83c]; };             // 0x446EA0
class T44C1E0MpSave { public: T44C1E0MpSave(char* name, int quit); char pad_00[0xa10]; };       // 0x4FFE70
#endif

class T4A0C90Surface {
public:
    void Present_45EF10(int* rect);
};

// Global app object at 0x6645C4 as used by 0x4A3DE0: font lookup and the
// text colour table.
struct T4A3DE0Color {
    int c0;
    int c1;
    int c2;
};
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x4A0460 — seven-argument init: store the +0x40 subobject pointer, conditionally
// seed the +0xA0..+0xBC block only when +0x34 is clear, set +0x20 and dispatch
// slot +0x50 with the +0x20 subobject's (field_18, field_1C) pair (or zeros),
// notify slot +0x04 with a7, clear +0x68, and lazily allocate the +0x54
// 0xC-byte node through 0x5F8FF0(1,0xC); on success set node->this/0/0 and run
// the +0x40 object's 0x4A0530(node,0,0) when +0x40 is set. Returns 1, or 0 when
// the node allocation fails.
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
#include "ui/C_cluster_49F630.hpp"
// 0x4A1C10 is called as a thiscall member here (ecx = this, unused by it).
struct TSplit { int Split_4A1C10(int flags, int packed, int* pt, int* ctrl, int* shift); };

// ---- 0x4A4010 / 0x4A4270 / 0x4A4600 / 0x4A5230: scaled child-panel creators.
// Each scales the (x, y, w, h) design rectangle by +0x14/+0xF8 and
// +0x18/+0xFC, news the child panel into *out and configures it from the
// screen's colour/font fields (+0x320..+0x350, +0x45C). Any failure sets the
// +0xDC error flag and returns 0.
extern char g_64DB20[];           // "" (0x64DB20)
extern char g_653680[];           // 0x653680

// 0x1A8-byte text panel (ctor 0x4B9F70).
class T4A4600Txt {
public:
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual void slot_33();
    virtual void slot_34();
    virtual void slot_35();
    virtual void slot_36();
    virtual void slot_37();
    virtual void slot_38();
    virtual void slot_39();
    virtual void slot_40();
    virtual void slot_41();
    virtual void slot_42();
    virtual void slot_43();
    virtual void slot_44();
    virtual void slot_45();
    virtual void slot_46();
    virtual void slot_47();
    virtual void slot_48();
    virtual void slot_49();
    virtual void slot_50();
    virtual void slot_51();
    virtual void slot_52();
    virtual void slot_53();
    virtual void slot_54();
    virtual void slot_55();
    virtual void slot_56();
    virtual void slot_57();
    virtual void slot_58();
    virtual void slot_59();
    virtual void slot_60();
    virtual void SetText_61(int a1, int a2);                  // +0xF4
    virtual void slot_62();
    virtual void SetText_63(int a1, int a2);                  // +0xFC
    virtual void SetText_64(int a1, int a2, int a3, int a4);  // +0x100
    virtual void slot_65();
    virtual void SetText_66(int a1, int a2, int a3);          // +0x108
    virtual void SetColors_67(int a1, int a2, int a3, int a4, int a5,
                              int a6, int a7);                // +0x10C
    T4A4600Txt();
    int Setup_4BA190(void* a1, int a2, int x, int y, int w, int h, int* fonts,
                     int a8, int a9, int a10, int a11, int a12, int a13,
                     int a14, int a15, int a16);
    void SetAlign_4BB9E0(int a1, int a2);
    void M_4BBA20(int a1);
    void SetTextColors_4BBA80(int a1, int a2);
    void M_4BBA40(int a1);
    void M_4BBAA0(int a1, int a2);
    void Scroll_4BBF20(int a1, int a2, int a3);
    char pad_04[0xdc - 4];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x1a8 - 0xe0];
};

// 0x1CC-byte list panel (ctor 0x4B5950).
class T4A5230Lst : public T4A4600Txt {
public:
    T4A5230Lst();
    int Setup_4BA390(void* a1, int a2, int x, int y, int w, int h, int a7,
                     int a8, int a9, int a10, int a11, int a12, int a13,
                     int a14, int a15, char** a16, int a17);
    short MoveSelection_4B60B0(int a1, short a2, int a3);
    char pad_1a8[0x1cc - 0x1a8];
};

// 0x1D8-byte text-derived panel created by 0x4A4B20 (ctor 0x4B4570).
class T4A4B20Txt : public T4A4600Txt {
public:
    T4A4B20Txt();
    int Setup_4B46C0(void* a1, int a2, int x, int y, int w, int h, int f0,
                     int f1, int f2, int a10, int a11, int a12, int a13,
                     int a14, int a15, int a16, int a17, int a18, int a19);
    char pad_1a8[0x1d8 - 0x1a8];
};

// 0x1C-byte shape entry (ctor 0x51E7F0, dtor 0x51EAE0); +0x14 = loaded.
class T4A3A50Shape {
public:
    char pad_00[0x14];
    unsigned char field_14;       // +0x14 loaded flag
    char pad_15[0x1c - 0x15];
    T4A3A50Shape(char* name, int id);
    ~T4A3A50Shape();
};

// 0x174-byte edit panel (ctor 0x4B2D50).
class T4A4CE0Edit {
public:
    T4A4CE0Edit();
    int Setup_4B2F60(void* a1, int a2, int x, int y, int w, int h, int font,
                     int a8, int a9, int a10, int a11);
    void SetDisplay_4B3760(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    void M_4B3740(int a1, int a2);
    void M_408050(int a1, int a2);
    void M_409CB0(int a1, int a2, unsigned char a3);
    void M_4B3830(int a1, int a2, int a3);
    char pad_00[0xdc];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x174 - 0xe0];
};

// 0x170-byte drop-down list panel (vtable 0x622744, ctor 0x4B1230); its +0xF8
// text and +0x100 list children are text panels.
class T4A4ED0Drop {
public:
    T4A4ED0Drop();
    int Setup_4B1390(void* a1, int a2, int a3, int a4, int a5, int a6, int a7,
                     int a8, int a9, int x, int y, int w, int h, int a14,
                     int a15, int a16, int a17, int a18, int a19, int a20,
                     char** a21, int a22, int a23, int a24, int a25, int a26,
                     int a27, int a28, int a29);
    void M_4B1E00(int a1, int a2, int a3, int a4, int a5, int a6);
    void SetColorScheme_4B1B80(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    void SetTextColors_4B1AB0(int a1, int a2);
    void Clear_4B2AD0();
    void M_4A1E50(int a1, int a2);
    char pad_00[0xdc];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0xf8 - 0xe0];
    T4A4600Txt* field_f8;         // +0xF8 text child
    char pad_fc[0x100 - 0xfc];
    T4A4600Txt* field_100;        // +0x100 list child
    char pad_104[0x170 - 0x104];
};

// 0x1C8-byte scrollbar panel (ctor 0x4B8730) and its 0x1D0-byte siblings
// (ctors 0x4B9D20 / 0x4B9E20) sharing the 0x4B8C30 shape / 0x4B8C70 bevel setters.
#include "ui/T4A57B0Scroll.hpp"   // T4A5480Scroll, T4A57B0Scroll
class T4A5640Scroll : public T4A5480Scroll {
public:
    T4A5640Scroll();
    int Setup_4B9D80(void* a1, int a2, int x, int y, int w, int h, int a7,
                     int a8, int a9, int a10, int a11, int a12, int a13,
                     int a14);
    char pad_1c8[0x1d0 - 0x1c8];
};
// Panel the 0x4A5480 scrollbar is attached to (0x4BA530).
class T4A5480Owner {
public:
    void SetScrollbar_4BA530(T4A5480Scroll* bar, int a2);
};

// 0x1D0-byte scroll panel created by 0x4A57B0 (ctor 0x4B9E20, setup 0x4B9E70):
// T4A57B0Scroll, ui/T4A57B0Scroll.hpp.

// 0x244-byte value control created by 0x4A5920/0x4A5A60 (ctor 0x4B7F20).
#include "ui/T4A5920Ctl.hpp"

#ifndef MATCHED_NATIVE
// 0x4A5CE0..0x4A6160 — the message-box family: look the message up by
// string id (0x4A2140, 0x200 bytes) or take it as text, create the named
// dialog screen (0x814 bytes, ctor 0x44C790; default names "OKDialog",
// "YesNoDialog", "YesNoCancelDialog") and set it up (0x44C870) with this
// screen's button shape (+0x354/+0x458), the a3/a4 size, the button set
// (0 = OK, 2 = yes/no, 4 = yes/no/cancel) and the message.
class T4A5D40Dlg {
public:
    T4A5D40Dlg(char* name);       // 0x44C790
    int Setup_44C870(TEasy_Panel* parent, char* shape, int shapeId, int a4, int a5,
                     int buttons, char* text, int w, int h, int a10);
    char pad_00[0x814];
};
class T4A6160Dlg {
public:
    T4A6160Dlg(TEasy_Panel* parent, int a1, char* name, int a3, int a4, int a5); // 0x44B400
    char pad_00[0x914];
};

// 0x4A61E0 / 0x4A6240 — busy cursor on/off: flag +0x470, load the wait
// (IDC_WAIT) or arrow cursor into the game, cursor set 6/0, and save/restore
// the mouse pointer's +0x144 setting in +0x488.
class T4A61E0Ptr {
public:
    int GetHotRect_48A860();
    void SetInt_48A850(int v);
};

#endif  // MATCHED_NATIVE

#pragma intrinsic(abs)

// Text child at +0x828 of the options screen (pnl_txt layout: +0x100/+0x104
// shorts, +0x108 font; 0x4BCBC0 measures the text into a rect).
class T503FE0Txt {
public:
    virtual void Delete_00(int flags);
    char pad_04[0x100 - 4];
    short field_100;              // +0x100
    short pad_102;
    short field_104;              // +0x104
    short pad_106;
    int field_108;                // +0x108 font
    int GetFont() { return field_108; }
    void MeasureRow_4BCBC0(int dc, short a2, short a3, int* rect, int a5, int a6);
};
#include "gfx/TDrawArea.hpp"   // folded: T503FE0Area, S5AC4Effect, S4B6AAEffect, S461CA0, T45EDE0Sub, S5AC4Draw, S4B69C0Draw, S4B6AADraw

#ifndef MATCHED_NATIVE
#include "globals.hpp"
#include "ui/C_pnl_btn.hpp"

// 0x5038A0 — options screen constructor with a mode (+0x7E4; 1 returns to
// the "Game Screen"): as 0x503350, but the panel is set up centred on the
// 800x600 screen (0x4A23E0) and made the focus panel (0x4A1E50, 0x49F850);
// the cancel-side tab (+0x804) uses text 0x4D06.
struct T5038A0Dd {                // DirectDraw object (g->+0x6C)
    char pad_00[0x18];
    int w_18;                     // +0x18 screen width
    int h_1c;                     // +0x1C screen height
};
class C_TRIBE_Screen_Options_5038A0 : public B503350 {
public:
    virtual void vslot_00(int a1);
    C_TRIBE_Screen_Options_5038A0(int mode);
    void Reload_5047A0();
    int mode_7e4;                 // +0x7E4
    unsigned char waiting_7e8;    // +0x7E8
    char pad_7e9[3];
    TPanel* title_7ec;        // +0x7EC
    TPanel* info_7f0;         // +0x7F0
    TPanel* field_7f4;        // +0x7F4
    TPanel* field_7f8;        // +0x7F8
    TPanel* btn_7fc[5];       // +0x7FC back + 4 tabs
    TPanel* field_810;        // +0x810
    TPanel* field_814;        // +0x814
    TPanel* group_lbl_818;    // +0x818
    TPanel* group_list_81c;   // +0x81C
    TPanel* group_bar_820;    // +0x820
    TPanel* key_lbl_824;      // +0x824
    TPanel* key_list_828;     // +0x828
    TPanel* key_bar_82c;      // +0x82C
    TPanel* note_830;         // +0x830
    unsigned char field_834;      // +0x834 rebinding (byte: 0x504720)
    char pad_835[3];
    int group_838;                // +0x838
    void* hotkeys_83c;            // +0x83C
    int caret_840;                // +0x840
    unsigned last_844;            // +0x844
    unsigned interval_848;        // +0x848

    int M_4A23E0(T5038A0Dd* dd, int a2, char* name, int id, int a5, int x, int y,
                 int w, int h, int a10);
    void M_4A1E50(int a1, short a2);
};
#endif

// 0x503E00 — options screen destructor: drop the 0x5047D0 hook, refresh the
// "Game Screen" panel (0x4DA260), release the child panels (0x4A2120 on
// +0x7EC/+0x7F4/+0x7FC[5]/+0x814), delete +0x828/+0x82C and the cleared
// +0x818..+0x824/+0x7F0 objects, then the screen base dtor 0x4B9B50.
// Written as an address-suffixed dtor view over a local vptr-carrying screen
// base (like 0x4ED7C0) so the vtable and EH-state stores are compiler-emitted.
class T503E00Obj {
public:
    virtual ~T503E00Obj();
};
class T503E00Game {
public:
    void RefreshHelp_4DA260();
};
class B503E00 {
public:
    virtual void vslot_00(int a1);
    ~B503E00();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    void M_5047D0();
    char pad_04[0x7ec - 4];
};
class C_TRIBE_Screen_Options_503E00 : public B503E00 {
public:
    virtual void vslot_00(int a1);
    ~C_TRIBE_Screen_Options_503E00();
    T503E00Obj* field_7ec;        // +0x7EC
    T503E00Obj* field_7f0;        // +0x7F0
    T503E00Obj* field_7f4;        // +0x7F4
    char pad_7f8[0x7fc - 0x7f8];
    T503E00Obj* field_7fc[5];     // +0x7FC
    char pad_810[0x814 - 0x810];
    T503E00Obj* field_814;        // +0x814
    T503E00Obj* field_818;        // +0x818
    T503E00Obj* field_81c;        // +0x81C
    T503E00Obj* field_820;        // +0x820
    T503E00Obj* field_824;        // +0x824
    T503E00Obj* field_828;        // +0x828
    T503E00Obj* field_82c;        // +0x82C
};
class Td503e00 {
public:
    void Other_503e00();
};

#ifndef MATCHED_NATIVE
#include "ui/C_cluster_472E50.hpp"
#include "ui/C_vt621F6C_views.hpp"
// 0x504110 — slot +0xC4 (child notify): a click on the key list starts
// waiting for a key, a group-list pick refills the key list, "YesNoDialog"
// yes (0) restores all default hotkeys; the screen's buttons (type 3, code 1)
// by id: 0 quit (0x41F5F0), 1 reset the selected key to its default (clearing
// the line that already uses it), 2 back to the Game Screen (re-opening the
// Config Dialog) or the Main Menu, 3 wait for a key, 4 ask to reset all.
// Id 1 writes the default key back with the OLD ctrl/alt/shift flags (as
// the original does). Case bodies are in original body-address order.
class T504110Hk {                 // 0x472EF0 with byte flags (pushed as dwords)
public:
    void SetHotkey_472EF0(int row, int col, int key, unsigned char ctrl,
                          unsigned char alt, unsigned char shift, int id);
};
#define Hk504110(p) ((T504110Hk*)(p))
#endif

// 0x504560 — fill the selected-line list (+0x828) with the hotkeys of a
// group: one line per named entry, value (group << 16) + index, text the key
// name (with the ctrl/alt/shift bits cleared) or "???" when unbound; keep the
// selection.
class T504560Hk {
public:
    int Count_4731E0(int group);
    int Key_472E50(int row, int col, unsigned char* a, unsigned char* b,
                   unsigned char* c);
};
#define Lst504560(p) ((TListPanel*)(p))
#define Hk504560(p) ((T504560Hk*)(p))

// 0x5047D0 — two-argument thiscall on the pointer field at +0x83c.
class T472CC0 {
public:
    void Save_472CC0(int a1, int a2);
};

#ifdef MATCHED_NATIVE
#define TRACE_NOP_504970
#else
#define TRACE_NOP_504970 __asm nop
#endif

// 0x5049E0 — bind the key to the selected hotkey line: clear the hotkey
// that already uses it (and blank its line), store it, rewrite the selected
// line with the key name, stop waiting and redraw.
// WIP: 45 diff lines. Original keeps `col` (sel & 0xFF) memory-only (computed
// in eax) with spill slots line=+4, col=+8; ours computes col via edi and
// swaps the two slots. Tried hit[3]/hit[2] arrays, sel reuse as line,
// in-place row/col, declaration order, permute.py; w6: separate v/row/col
// locals (45 lines). w6 also fixed `#ifndef MATCHED_NATIVE#pragma intrinsic`
// on one line (the strcpy pragma was swallowed; strcpy is now inline).
#ifndef MATCHED_NATIVE
#pragma intrinsic(strcpy)
#define Lst5049E0(p) ((TListPanel*)(p))
#endif

// 0x504BB0 — slot +0x58 (key): Enter starts waiting for a key; while
// waiting, Esc, an unnamed key, F10 and 0..9 cancel, Ctrl/Alt/Shift pass to
// the base handler, any other key is bound to the selected hotkey line (as
// 0x5049E0 does) and returns -1.

// 0x505380 — "commandlog - <day>.<month>.<year> - <hour>.<min>" for now.
struct T505380Tm {
    int sec, min, hour, mday, mon, year;
};

#undef CTL503350
#undef Hk504110
#undef Lst504560
#undef Hk504560
#undef TRACE_NOP_504970
#undef Lst5049E0
#pragma intrinsic(abs)
#pragma intrinsic(strcpy)
#pragma intrinsic(strlen)

// ---- from Source/ui/C_cluster_4A3BB0.cpp
#include "C_cluster_4A3BB0.hpp"


// 0x4A2370 — one-argument constructor of the 0x622060-vtable object. Forward
// a1 to the base constructor at 0x4A00E0 (which installs the 0x621F6C base
// vtable), install the derived vtable word 0x622060 at +0, then run the
// 0x4A2AC0 setup on this object and return this.
MATCH_FUNC(0x4A2370)
C_vt622060_4A2370::C_vt622060_4A2370(char* a1)
    : C_vt621F6C_4A00E0(a1)
{
    this->field_00 = 0x622060;
    ((TEasy_Panel*)this)->Init_4A2AC0();
}

MATCH_FUNC(0x4A23C0)
TEasy_Panel* TEasy_Panel::D_4A23C0(int flags)
{
    ((Td4a2c00*)this)->Other_4a2c00();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
// 0x4A23E0 — panel setup from an info script. Store a10 at +0x484, set the
// name/id (0x4A33C0), size the panel (full parent extent when a5, else
// a8 x a9 centred on the parent when a6/a7 are -1), run the 0x4A0460 base
// init and the +0x100 resize, then read the info text: "<name>.sin" from disk
// when +0x204 is -1, else the 'bina' resource +0x204. sscanf it into the three
// resolution background pairs, palette, cursor, the +0x460/+0x464 shade, the
// two string tables, the scalars and six colour pairs, and apply them.
MATCH_FUNC(0x4A23E0)
int TEasy_Panel::M_4A23E0(int a1, int a2, char* a3, int a4, int a5,
                         int a6, int a7, int a8, int a9, int a10)
{
    char label[256] = "";
    int mustFree;
    char path[260];
    char bg2Pic[260], bg3Pal[260], bg1Pal[260], palName[260], bg2Pal[260];
    char cursorName[260], bg3Pic[260], strName[260], bg1Pic[260], str2Name[260];
    int size;
    int bg1PicId, bg1PalId, bg2PicId, bg2PalId, bg3PicId, bg3PalId;
    int palId, cursorId, shadeId, strId, str2Id, scalar1, scalar2;
    int b1, b2, b3, b4, b5, b6;
    int c1r, c1g, c1b, c2r, c2g, c2b, c3r, c3g, c3b;
    int c4r, c4g, c4b, c5r, c5g, c5b, c6r, c6g, c6b;
    char* buf;
    T4A23E0Parent* parent = (T4A23E0Parent*)a1;

    *(int*)((char*)this + 0x484) = a10;
    mustFree = -1;
    SetBackground_4A33C0(a3, a4);
    if (a5 != 0)
    {
        a6 = 0;
        a7 = 0;
        if (parent != 0)
        {
            a8 = parent->width;
            a9 = parent->height;
        }
        else
        {
            a8 = 0;
            a9 = 0;
        }
    }
    else if (a8 > 0 && a9 > 0 && parent != 0)
    {
        if (a6 == -1)
            a6 = parent->width / 2 - a8 / 2;
        if (a7 == -1)
            a7 = parent->height / 2 - a9 / 2;
    }
    if (Setup_4A0460(a1, a2, a6, a7, a8, a9,
                                                  0) == 0)
        return 0;
    slot_64(a8, a9);
    if (a5 != 0)
        SetPositioning_18(1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

    buf = 0;
    if (this->bg_id_204 == -1)
    {
        char* name = this->name_100;
        if (name != 0 && *name != 0)
        {
            if (sub_5FEE50(name, '.') == 0)
                sub_5FCE14(path, "%s.sin", name);
            else
                sub_5FCE14(path, "%s", name);
            int fh = sub_5FDCD4(path, 0x8000);
            if (fh != -1)
            {
                sub_5FDFB5(fh, 0, 2);
                int len = sub_5FDFA4(fh);
                buf = (char*)sub_5F8FF0(len + 1, 1);
                if (buf != 0)
                {
                    sub_5FDFB5(fh, 0, 0);
                    sub_5FDADE(fh, buf, len);
                    mustFree = 1;
                }
                sub_5FDA2B(fh);
            }
        }
    }
    if (buf == 0)
    {
        if (this->bg_id_204 == -1)
            return 1;
        buf = (char*)sub_4BE490(0x62696e61, this->bg_id_204,
                                &mustFree, &size);
        if (buf == 0)
            return 1;
    }

    if (sub_5FCD56(buf,
            "%s %s %s %d %d   %s %s %s %d %d   %s %s %s %d %d   %s %s %d   "
            "%s %s %d   %s %s %d   %s %s %d   %s %s %d   %s %d   %s %d    "
            "%s %d %d %d %d %d %d   %s %d %d %d   %s %d %d %d   %s %d %d %d   "
            "%s %d %d %d  %s %d %d %d  %s %d %d %d",
            label, bg1Pic, bg1Pal, &bg1PicId, &bg1PalId,
            label, bg2Pic, bg2Pal, &bg2PicId, &bg2PalId,
            label, bg3Pic, bg3Pal, &bg3PicId, &bg3PalId,
            label, palName, &palId,
            label, cursorName, &cursorId,
            label, label, &shadeId,
            label, strName, &strId,
            label, str2Name, &str2Id,
            label, &scalar1,
            label, &scalar2,
            label, &b1, &b2, &b3, &b4, &b5, &b6,
            label, &c1r, &c1g, &c1b,
            label, &c2r, &c2g, &c2b,
            label, &c3r, &c3g, &c3b,
            label, &c4r, &c4g, &c4b,
            label, &c5r, &c5g, &c5b,
            label, &c6r, &c6g, &c6b) != -1)
    {
        SetInt_4A38F0(1);
        SetInt_4A3900(0);
        if (*(int*)(((int)this->render_area_20) + 0x18) >= 0x400 &&
            sub_5FF460(bg2Pic, "none") != 0)
        {
            if (*(int*)(((int)this->render_area_20) + 0x18) < 0x500)
            {
                M_4A3430(bg2Pic, bg2PicId);
                M_4A35A0(bg2Pal, bg2PalId);
            }
            else
            {
                M_4A3430(bg3Pic, bg3PicId);
                M_4A35A0(bg3Pal, bg3PalId);
            }
        }
        else
        {
            M_4A3430(bg1Pic, bg1PicId);
            M_4A35A0(bg1Pal, bg1PalId);
        }
        ((C_cluster_4A3BB0*)this)->SetCount_4A3BB0(shadeId);
        M_4A3760(palName, palId);
        SetAltBackground_4A38A0(cursorName, cursorId);
        SetInt_4A3910(scalar1);
        M_4A3710(scalar2, scalar2);
        Set_4A3920(b1, b2, b3, b4, b5, b6);
        Set_4A3960(RGB_4A23E0(c1r, c1g, c1b),
                                     RGB_4A23E0(c2r, c2g, c2b));
        Set_4A3980(RGB_4A23E0(c3r, c3g, c3b),
                                     RGB_4A23E0(c4r, c4g, c4b));
        Set_4A39A0(RGB_4A23E0(c5r, c5g, c5b),
                                     RGB_4A23E0(c6r, c6g, c6b));
        Set_4A39C0(RGB_4A23E0(c1r, c1g, c1b),
                                     RGB_4A23E0(c2r, c2g, c2b));
        SetInt_4A39E0(2);
        LoadButtonShape_4A3A50(strName, strId);
        SetButtonShape_4A39F0(str2Name, str2Id);
    }
    if (mustFree == 1)
        sub_5F90B0(buf);
    return 1;
}
#undef RGB_4A23E0

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
// 0x4A2AC0 — initialize the 0x622060 object's extension fields. No calls and
// no arguments; the stores follow the binary order exactly, including the
// split -1/0 defaults at +0x204/+0x318/+0x458, the 0xFFFFFF triple block, the
// +0x328..+0x32D byte range, the +0x350 = 2 default and the late +0x464/+0x480/
// +0x488/+0x490/+0x494/+0x7E0/+0x48C zeroing.
MATCH_FUNC(0x4A2AC0)
void TEasy_Panel::Init_4A2AC0()
{
    this->design_w_F8 = 0x280;
    this->design_h_FC = 0x1e0;
    *(unsigned char*)&this->name_100[0] = 0;
    this->bg_id_204 = -1;
    this->bg_pic_208 = 0;
    this->bg_pic_alt_20C = 0;
    this->palette_210 = 0;
    *(unsigned char*)&this->name_214[0] = 0;
    this->alt_bg_id_318 = -1;
    this->bg_mode_31C = 0;
    this->draw_fill_320 = 0;
    this->draw_bevel_324 = 0;
    this->bevel_colors_328[0] = 0;
    this->bevel_colors_328[1] = 0;
    this->bevel_colors_328[2] = 0;
    this->bevel_colors_328[3] = 0;
    this->bevel_colors_328[4] = 0;
    this->bevel_colors_328[5] = 0;
    this->btn_color0_330 = 0xffffff;
    this->btn_color0b_334 = 0;
    this->btn_color1_338 = 0xffff;
    this->btn_color1b_33C = 0;
    this->btn_color2_340 = 0xffffff;
    this->btn_color2b_344 = 0;
    this->text_color_348 = 0xffffff;
    this->text_color2_34C = 0;
    this->text_style_350 = 2;
    *(unsigned char*)&this->name_354[0] = 0;
    this->btn_shape_id_458 = -1;
    this->btn_shape_45C = 0;
    this->bg_remap_460 = 0;
    this->fill_color_468 = 0;
    this->fill_color_alt_469 = 0;
    this->f_46c = 0;
    this->modal_470 = 0;
    this->field_474 = 0;
    this->edit_color_478 = 0;
    this->edit_color2_47C = 0;
    *(int*)((char*)this + 0x464) = 0;
    this->bg_shape_480 = 0;
    *(int*)((char*)this + 0x488) = 0;
    *(int*)((char*)this + 0x490) = 0;
    *(int*)((char*)this + 0x494) = 0;
    *(int*)((char*)this + 0x7e0) = 0;
    *(int*)((char*)this + 0x48c) = 0;
}
#undef RGB_4A23E0

MATCH_FUNC(0x4A2C00)
C_vt622060_4A2C00::~C_vt622060_4A2C00()
{
#ifdef MATCHED_NATIVE
    *(int*)((char*)this + 0) = 0x622060;
#endif
    ((TEasy_Panel*)this)->Teardown_4A2C70();
    int* head;
    while ((head = (int*)first_child_58) != 0)
    {
        T4A2C00Node* n = *(T4A2C00Node**)head;
        if (n)
            n->vslot_00(1);
    }
}

// 0x4A2C70 — panel_ez teardown: delete the shadow draw area (+0x480), the
// edit brush (+0x478, only when not shared: +0x474 == 0), both background
// pictures, release the cached palette (+0x210), destroy the shadow remap
// object (+0x460, virtual deleting dtor) and the button shape (+0x45C).
MATCH_FUNC(0x4A2C70)
void TEasy_Panel::Teardown_4A2C70()
{
    if (bg_shape_480 != 0) {
        delete (TDrawArea*)bg_shape_480;
        bg_shape_480 = 0;
    }
    if (edit_color_478 != 0) {
        if (field_474 == 0)
            DeleteObject((void*)edit_color_478);
        edit_color_478 = 0;
    }
    if (bg_pic_208 != 0) {
        delete bg_pic_208;
        bg_pic_208 = 0;
    }
    if (bg_pic_alt_20C != 0) {
        delete bg_pic_alt_20C;
        bg_pic_alt_20C = 0;
    }
    if (palette_210 != 0) {
        g_panel_system_66ea48.ReleasePalette_49FE00(palette_210);
        palette_210 = 0;
    }
    if (bg_remap_460 != 0) {
        ((T4A2C00Node*)bg_remap_460)->vslot_00(1);
        bg_remap_460 = 0;
    }
    if (btn_shape_45C != 0) {
        delete (TShape*)btn_shape_45C;
        btn_shape_45C = 0;
    }
}

// WIP: 72 diff lines, same size (467). The flags re-read inside the branch
// needs the volatile read of `saved` (a plain read is CSE'd into ebp). What's
// left is a one-step eax->ecx->edx register rotation from the first temp on
// (orig: sys in edx then `mov eax,edx`; ours: sys in eax), which also moves the
// sprintf/FrameRect_51EB90/M_45FB60/Draw_51EFF0 argument preloads. Tried: sys local,
// s2 copy, volatile field, `x = x & 1`, all 24 orders of x0/y0/x1/y1 (no effect).
// Bucket RA-SCR (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// W5-05: without the volatile every form CSEs the re-read into ebp (52-53 lines):
// inline mask helper/getter, int* and char* typed reads, sys/s2 pointer copies.
// W8: a float-typed `saved` copy (int <-> float views) gives 30 lines but CSEs the re-read
// (mov edi,edx): still wrong; kept the volatile form.
// 2026-12-21 wave 3: MATCH without the volatile: the masking store goes through a slot pointer
// (`T4A2D50Sys** ps = &render_area_20->DrawSystem_0; (*ps)->flags_28 &= 1;`). C2 does not CSE
// the +0x28 load through *ps with the `saved` read, so flags is re-read (edi) like the original.
MATCH_FUNC(0x4A2D50)
void TEasy_Panel::SetupShadowArea_4A2D50(int force)
{
#ifndef MATCHED_NATIVE
    char name[256];
    if (bg_shape_480 != 0 && force == 0)
        return;
    if (bg_pic_208 == 0 || bg_remap_460 == 0)
        return;
    int saved = ((T4A2D50Sys*)render_area_20->DrawSystem_0)->flags_28;
    if (bg_shape_480 == 0) {
        T4A2D50Sys** ps = (T4A2D50Sys**)&render_area_20->DrawSystem_0;
        (*ps)->flags_28 &= 1;
        ((Sprintf3_4A2D50)sub_5FCE14)(name, "%s Shadow Panel", (int)name_1c);
        bg_shape_480 = (T4A2F90Shape*)new TDrawArea(name, 0);
    }
    if (bg_shape_480 != 0) {
        int x0, y0, x1, y1;
        bg_pic_208->FrameRect_51EB90(&x0, &y0, &x1, &y1, 0);
        int w = x1 - x0 + 1;
        int h = y1 - y0 + 1;
        if (w > width_14)
            w = width_14;
        if (h > height_18)
            h = height_18;
        if (((TDrawArea*)bg_shape_480)->Attach_45FB60(((int)render_area_20->DrawSystem_0), w, h, 0, 0) != 0) {
            ((TDrawArea*)bg_shape_480)->Fill_460180(0, fill_color_468);
            if (((TDrawArea*)bg_shape_480)->Lock_45FD90("panel_ez::setup_shadow_area", 1) != 0) {
                bg_pic_208->Draw_51EFF0((TDrawArea*)bg_shape_480, 0, 0, 0, 0);
                ((TDrawArea*)bg_shape_480)->Set_461B40(bg_remap_460);
                ((TDrawArea*)bg_shape_480)->RemapRect_461B50(0, 0, w - 1, h - 1);
                ((TDrawArea*)bg_shape_480)->Unlock_45FE10("panel_ez::setup_shadow_area");
            }
        }
    }
    ((T4A2D50Sys*)render_area_20->DrawSystem_0)->flags_28 = saved;
#endif
}

MATCH_FUNC(0x4A2F30)
void TEasy_Panel::M_4A2F30(int a1)
{
    ((T4A0C10*)this)->Other_4A0C10(a1);
}

MATCH_FUNC(0x4A2F40)
void TEasy_Panel::Draw_4A2F40()
{
    if (need_restore_f7)
    {
        if (bg_shape_480)
            SetupShadowArea_4A2D50(1);
        need_restore_f7 = 0;
    }
    if (draw_rect2_f6)
        ((S4A2F40*)this)->Dispatch_fc(1);
    else
        ((S4A2F40*)this)->Dispatch_fc(0);
}

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
// 0x4A2F90 — panel_ez::draw_background(alt). Open the draw cycle (slot +0x28),
// then either draw the +0x480 shape (alt set and a shape present: at the
// panel origin, centred or tiled per +0x31C, after an optional +0x469 fill
// when +0x38 is 2) or the +0x20C/+0x208 picture (fill with +0x469/+0x468
// first when there is no picture or +0x38 is 2; blit at origin/centred/tiled
// and remap through +0x460 when alt is set). A +0x320/+0x324 panel gets the
// six-colour bevel at +0x328. Closes with slot +0x2C. w/h/x/y are shared
// function-scope locals: per-branch locals give a different frame layout.
MATCH_FUNC(0x4A2F90)
void TEasy_Panel::DrawBackground_4A2F90(int alt)
{
    TShape* pic;
    int w;
    int h;
    int x;
    int y;

    BeginDraw_28(0);
    if (alt && bg_shape_480)
    {
        if (need_redraw_38 == 2 && draw_fill_320)
            render_area_20->Fill_460180(clip_rect_24, fill_color_alt_469);
        w = bg_shape_480->field_18;
        h = bg_shape_480->field_1c;
        switch (bg_mode_31C)
        {
        case 0:
            bg_shape_480->Blt_460880(render_area_20, x_0c, y_10, 0, 0);
            break;
        case 1:
            bg_shape_480->Blt_460880(render_area_20, (short)(x_0c + (width_14 / 2 - w / 2)),
                                (short)(y_10 + (height_18 / 2 - h / 2)), 0, 0);
            break;
        case 2:
            for (y = 0; y <= height_18; y += h)
                for (x = 0; x <= width_14; x += w)
                    bg_shape_480->Blt_460880(render_area_20, x_0c + x, y_10 + y, 0, 0);
            break;
        }
    }
    else
    {
        if (alt && bg_pic_alt_20C)
            pic = bg_pic_alt_20C;
        else
            pic = bg_pic_208;
        if (need_redraw_38 == 2 || !pic)
        {
            if (draw_fill_320)
            {
                if (alt)
                    render_area_20->Fill_460180(clip_rect_24, fill_color_alt_469);
                else
                    render_area_20->Fill_460180(clip_rect_24, fill_color_468);
            }
        }
        if (pic && render_area_20->Lock_45FD90("panel_ez::draw_background", 1))
        {
            int x0, y0, x1, y1;
            pic->FrameRect_51EB90(&x0, &y0, &x1, &y1, 0);
            w = x1 - x0 + 1;
            h = y1 - y0 + 1;
            switch (bg_mode_31C)
            {
            case 1:
                x = (short)(x_0c + (width_14 / 2 - w / 2));
                y = (short)(y_10 + (height_18 / 2 - h / 2));
                pic->Draw_51EFF0(render_area_20, x, y, 0, 0);
                if (alt && bg_remap_460)
                {
                    render_area_20->Set_461B40(bg_remap_460);
                    render_area_20->RemapRect_461B50(x, y, x + w - 1, y + h - 1);
                }
                break;
            case 2:
                for (y = 0; y <= height_18; y += h)
                    for (x = 0; x <= width_14; x += w)
                        pic->Draw_51EFF0(render_area_20, x_0c + x, y_10 + y, 0, 0);
                if (alt && bg_remap_460)
                {
                    render_area_20->Set_461B40(bg_remap_460);
                    render_area_20->RemapRect_461B50(x_0c, y_10,
                                               x_0c + width_14 - 1,
                                               y_10 + height_18 - 1);
                }
                break;
            default:
                pic->Draw_51EFF0(render_area_20, x_0c, y_10, 0, 0);
                if (alt && bg_remap_460)
                {
                    render_area_20->Set_461B40(bg_remap_460);
                    render_area_20->RemapRect_461B50(x_0c, y_10,
                                               x_0c + w - 1, y_10 + h - 1);
                }
                break;
            }
            render_area_20->Unlock_45FE10("panel_ez::draw_background");
        }
    }
    if (draw_fill_320 && draw_bevel_324
        && render_area_20->Lock_45FD90("panel_ez::draw_background2", 1))
    {
        render_area_20->Bevel6_461760(x_0c, y_10, x_0c + width_14 - 1,
                                y_10 + height_18 - 1, bevel_colors_328[0],
                                bevel_colors_328[1], bevel_colors_328[2], bevel_colors_328[3],
                                bevel_colors_328[4], bevel_colors_328[5]);
        render_area_20->Unlock_45FE10("panel_ez::draw_background2");
    }
    EndDraw_2C();
}
#undef CTL503350

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
// 0x4A3370 — mouse dispatch (slot +0x70): give the +0x470 pending-cursor
// check 0x4A6290 (a1..a3) the first look; otherwise forward all five args to
// the 0x4A16C0 base handler.
MATCH_FUNC(0x4A3370)
int TEasy_Panel::M_4A3370(int a1, int a2, int a3, int a4, int a5)
{
    if (M_4A6290((char)a1, a2, a3))
        return 1;
    return MouseDown_4A16C0(a1, a2, a3, a4, a5);
}
#undef RGB_4A23E0

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
MATCH_FUNC(0x4A33C0)
void TEasy_Panel::SetBackground_4A33C0(char* a1, int a2)
{
    if (a1)
    {
        sub_5FCB40(name_100, a1, 0x103);
        field_203 = 0;
        bg_id_204 = a2;
    }
    else
    {
        name_100[0] = 0;
        bg_id_204 = a2;
    }
}
#undef RGB_4A23E0

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
MATCH_FUNC(0x4A3410)
void TEasy_Panel::SetDesignSize_4A3410(int a, int b)
{
    design_w_F8 = a;
    design_h_FC = b;
}
#undef CTL503350

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
// 0x4A3430 — load the object's +0x208 entry. Release any old entry (0x51EAE0
// then 0x5F90B0), seed the 0x104-byte name buffer, and, when a1 names a
// non-empty entry containing "none", build "%s" or "%s.shp" and allocate a
// 0x1C entry with (Buffer, FileHandle). Otherwise, when FileHandle != -1,
// allocate the entry from the empty default name and FileHandle. Store the new
// entry at +0x208; if it has not been marked valid at +0x14, delete it and
// clear the field. Return whether the field is still non-null.
MATCH_FUNC(0x4A3430)
int TEasy_Panel::M_4A3430(char* Str, int FileHandle)
{
    char Buffer[260];
    TShape* old = this->bg_pic_208;
    if (old != 0)
    {
        old->~TShape();
        sub_5F90B0(old);
        this->bg_pic_208 = 0;
    }
    if (Str != 0 && *Str != 0 && sub_5FF460(Str, g_str_none_653520) != 0)
    {
        if (sub_5FEE50(Str, '.') == 0)
            sub_5FCE14(Buffer, "%s.shp", Str);
        else
            sub_5FCE14(Buffer, "%s", Str);
        this->bg_pic_208 =
            new TShape(Buffer, FileHandle);
    }
    else if (FileHandle != -1)
    {
        this->bg_pic_208 =
            new TShape(g_str_empty_662BE0, FileHandle);
    }
    if (this->bg_pic_208 != 0 &&
        (this->bg_pic_208)->valid_14 == 0)
    {
        delete this->bg_pic_208;
        this->bg_pic_208 = 0;
    }
    return ((int)this->bg_pic_208) != 0;
}
#undef RGB_4A23E0

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
// 0x4A35A0 — sibling of 0x4A3430 for the +0x20C entry. Same release/load/build/
// allocate/validate sequence; the only difference is the entry field offset.
MATCH_FUNC(0x4A35A0)
int TEasy_Panel::M_4A35A0(char* Str, int FileHandle)
{
    char Buffer[260];
    TShape* old = this->bg_pic_alt_20C;
    if (old != 0)
    {
        old->~TShape();
        sub_5F90B0(old);
        this->bg_pic_alt_20C = 0;
    }
    if (Str != 0 && *Str != 0 && sub_5FF460(Str, g_str_none_653520) != 0)
    {
        if (sub_5FEE50(Str, '.') == 0)
            sub_5FCE14(Buffer, "%s.shp", Str);
        else
            sub_5FCE14(Buffer, "%s", Str);
        this->bg_pic_alt_20C =
            new TShape(Buffer, FileHandle);
    }
    else if (FileHandle != -1)
    {
        this->bg_pic_alt_20C =
            new TShape(g_str_empty_662BE0, FileHandle);
    }
    if (this->bg_pic_alt_20C != 0 &&
        (this->bg_pic_alt_20C)->valid_14 == 0)
    {
        delete this->bg_pic_alt_20C;
        this->bg_pic_alt_20C = 0;
    }
    return ((int)this->bg_pic_alt_20C) != 0;
}
#undef RGB_4A23E0

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
MATCH_FUNC(0x4A3710)
void TEasy_Panel::M_4A3710(int a1, int a2)
{
    this->slot_04(*(unsigned char*)&a1);
    fill_color_468 = a1;
    fill_color_alt_469 = a2;
    edit_color_478 = g_61C040(4);
    field_474 = 1;
    edit_color2_47C = 0;
}
#undef RGB_4A23E0

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
// 0x4A3760 — rebuild the +0x210/+0x460 pair. Clear +0x210 through the
// 0x66EA48 record remover, release a +0x460 object through its slot 0 with 1,
// then when Delimiter != -1 (or a valid "none" string names it) build the
// +0x210 record via 0x49FB60(String1, Delimiter, 1). Store the result; if it is
// present and +0x464 is positive, read 256 palette entries through 0x61C05C
// and, only on success, allocate a 0x38 object constructed with (+0x20,
// +0x464, 0, entries) into +0x460. That populated path always returns 1.
MATCH_FUNC(0x4A3760)
int TEasy_Panel::M_4A3760(char* String1, int Delimiter)
{
    PaletteEntry pPalEntries[0x100];
    if (this->palette_210 != 0)
    {
        ((TPanelSystem*)0x66ea48)->ReleasePalette_49FE00(this->palette_210);
        this->palette_210 = 0;
    }
    T460Obj* old = (T460Obj*)((void*)this->bg_remap_460);
    if (old != 0)
    {
        old->slot_000(1);
        this->bg_remap_460 = 0;
    }
    if (Delimiter == -1 &&
        (String1 == 0 || *String1 == 0 ||
         sub_5FF460(String1, g_str_none_653520) == 0))
        return 1;
    int v = ((TPanelSystem*)0x66ea48)->GetPalette_49FB60(String1, Delimiter, 1);
    this->palette_210 = v;
    if (v != 0 && *(int*)((char*)this + 0x464) > 0)
    {
        if (cv_61C05C((void*)v, 0, 0x100, pPalEntries) != 0)
        {
            T4233E0_4233E0* obj =
                new T4233E0_4233E0(((int)this->render_area_20),
                                   *(int*)((char*)this + 0x464), 0,
                                   (char*)pPalEntries);
            *(void**)&this->bg_remap_460 = obj;
        }
        return 1;
    }
    return 0;
}
#undef RGB_4A23E0

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
// 0x4A38A0 — copy the name into +0x214, store the value at +0x318, return 1.
MATCH_FUNC(0x4A38A0)
int TEasy_Panel::SetAltBackground_4A38A0(char* a1, int a2)
{
    strcpy(name_214, a1);
    alt_bg_id_318 = a2;
    return 1;
}
#undef RGB_4A23E0

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
MATCH_FUNC(0x4A38F0)
void TEasy_Panel::SetInt_4A38F0(int v)
{
    draw_fill_320 = v;
}
#undef RGB_4A23E0

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
MATCH_FUNC(0x4A3900)
void TEasy_Panel::SetInt_4A3900(int v)
{
    draw_bevel_324 = v;
}
#undef RGB_4A23E0

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
MATCH_FUNC(0x4A3910)
void TEasy_Panel::SetInt_4A3910(int v)
{
    bg_mode_31C = v;
}
#undef RGB_4A23E0

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
MATCH_FUNC(0x4A3920)
void TEasy_Panel::Set_4A3920(unsigned char a, unsigned char b, unsigned char c,
                            unsigned char d, unsigned char e, unsigned char f)
{
    bevel_colors_328[0] = a;
    bevel_colors_328[1] = b;
    bevel_colors_328[2] = c;
    bevel_colors_328[3] = d;
    bevel_colors_328[4] = e;
    bevel_colors_328[5] = f;
}
#undef RGB_4A23E0

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
MATCH_FUNC(0x4A3960)
void TEasy_Panel::Set_4A3960(int a, int b)
{
    btn_color0_330 = a;
    btn_color0b_334 = b;
}
#undef RGB_4A23E0

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
MATCH_FUNC(0x4A3980)
void TEasy_Panel::Set_4A3980(int a, int b)
{
    btn_color1_338 = a;
    btn_color1b_33C = b;
}
#undef RGB_4A23E0

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
MATCH_FUNC(0x4A39A0)
void TEasy_Panel::Set_4A39A0(int a, int b)
{
    btn_color2_340 = a;
    btn_color2b_344 = b;
}
#undef RGB_4A23E0

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
MATCH_FUNC(0x4A39C0)
void TEasy_Panel::Set_4A39C0(int a, int b)
{
    text_color_348 = a;
    text_color2_34C = b;
}
#undef RGB_4A23E0

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
MATCH_FUNC(0x4A39E0)
void TEasy_Panel::SetInt_4A39E0(int v)
{
    text_style_350 = v;
}
#undef RGB_4A23E0

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
MATCH_FUNC(0x4A39F0)
void TEasy_Panel::SetButtonShape_4A39F0(char* a1, int a2)
{
    if (a1)
    {
        strcpy(name_354, a1);
        btn_shape_id_458 = a2;
        return;
    }
    name_354[0] = 0;
    btn_shape_id_458 = a2;
}
#pragma function(strcpy)
#undef RGB_4A23E0
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
// 0x4A3A50 — load the +0x45C button shape (sibling of 0x4A3430/0x4A35A0 for
// +0x208/+0x20C, but void): release the old one, build "%s.shp"/"%s" from a
// non-empty name other than 0x653520 ("none"), else use the default name when
// id != -1; drop the shape again when it did not load.
MATCH_FUNC(0x4A3A50)
void TEasy_Panel::LoadButtonShape_4A3A50(char* name, int id)
{
    char buf[260];
    T4A3A50Shape* old = btn_shape_45C;
    if (old != 0)
    {
        old->~T4A3A50Shape();
        Free_5F90B0(old);
        btn_shape_45C = 0;
    }
    if (name != 0 && *name != 0 && sub_5FF460(name, g_str_none_653520) != 0)
    {
        if (sub_5FEE50(name, '.') == 0)
            sub_5FCE14(buf, "%s.shp", name);
        else
            sub_5FCE14(buf, "%s", name);
        btn_shape_45C = (T4A3A50Shape*)(int)new T4A3A50Shape(buf, id);
    }
    else if (id != -1)
    {
        btn_shape_45C = (T4A3A50Shape*)(int)new T4A3A50Shape(g_str_empty_662BE0, id);
    }
    if (btn_shape_45C != 0 && btn_shape_45C->field_14 == 0)
    {
        delete btn_shape_45C;
        btn_shape_45C = 0;
    }
}
#undef CTL503350
#pragma intrinsic(strcpy)

// 0x4A3BB0 — rebuild the +0x460 owned object. Store a1 at +0x464 (0 when a1 is
// -1); release an existing +0x460 object through its slot 0 with 1 and clear
// it. Then, when +0x210 is present and the +0x464 count is positive, format
// through the 0x61C05C import into a local buffer; on success allocate a 0x38
// object, construct it with (+0x20, +0x464, 0, buffer) and store the result at
// +0x460. Finally, when +0x78 is set, dispatch slot 8 with 2.
MATCH_FUNC(0x4A3BB0)
void C_cluster_4A3BB0::SetCount_4A3BB0(int a1)
{
    char buf[0x400];
    if (a1 == -1)
        count_464 = 0;
    else
        count_464 = a1;
    T460Obj* old = (T460Obj*)owned_460;
    if (old != 0)
    {
        old->slot_000(1);
        owned_460 = 0;
    }
    if (field_210 != 0 && count_464 > 0)
    {
        if (cv_61C05C(field_210, 0, 0x100, buf) != 0)
        {
            T4233E0_4233E0* obj = new T4233E0_4233E0(field_20, count_464, 0, buf);
            owned_460 = obj;
        }
    }
    if (field_78 != 0)
        SetRedraw_20(2);
}

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
#pragma function(strcpy)
MATCH_FUNC(0x4A3CB0)
char* S4AGetBulk::Get_4A3CB0()
{
    return (char*)this + 0x100;
}
#undef RGB_4A23E0
#pragma intrinsic(strcpy)

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
#pragma function(strcpy)
MATCH_FUNC(0x4A3CC0)
int S4AGetBulk::Get_4A3CC0()
{
    return *(int*)((char*)this + 0x204);
}
#undef RGB_4A23E0
#pragma intrinsic(strcpy)

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
#pragma function(strcpy)
MATCH_FUNC(0x4A3CD0)
int S4AGetBulk::Get_4A3CD0()
{
    return *(int*)((char*)this + 0x208);
}
#undef RGB_4A23E0
#pragma intrinsic(strcpy)

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
#pragma function(strcpy)
MATCH_FUNC(0x4A3CE0)
int S4AGetBulk::Get_4A3CE0()
{
    return *(int*)((char*)this + 0x210);
}
#undef RGB_4A23E0
#pragma intrinsic(strcpy)

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
#pragma function(strcpy)
MATCH_FUNC(0x4A3CF0)
void TEasy_Panel::Get_4A3CF0(int* a, int* b)
{
    *a = text_color_348;
    *b = text_color2_34C;
}
#undef RGB_4A23E0
#pragma intrinsic(strcpy)

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
#pragma function(strcpy)
MATCH_FUNC(0x4A3D10)
int S4AGetBulk::Get_4A3D10()
{
    return *(int*)((char*)this + 0x350);
}
#undef RGB_4A23E0
#pragma intrinsic(strcpy)

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
#pragma function(strcpy)
MATCH_FUNC(0x4A3D20)
char* S4AGetBulk::Get_4A3D20()
{
    return (char*)this + 0x354;
}
#undef RGB_4A23E0
#pragma intrinsic(strcpy)

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
#pragma function(strcpy)
MATCH_FUNC(0x4A3D30)
int S4AGetBulk::Get_4A3D30()
{
    return *(int*)((char*)this + 0x458);
}
#undef RGB_4A23E0
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
// 0x4A3D40 — format the third and fourth arguments into two 0x78-byte local
// buffers through 0x4A2140, then dispatch slot +0x108 (slot 66) with both
// buffers following the first two arguments.
MATCH_FUNC(0x4A3D40)
void TEasy_Panel::M_4A3D40(int a1, int a2, int a3, int a4, int a5,
                                      int a6, int a7, int a8, int a9, int a10,
                                      int a11)
{
    char buf1[0x78];
    char buf2[0x78];
    Hook_4A2140(a3, buf1, 0x78);
    Hook_4A2140(a4, buf2, 0x78);
    slot_66(a1, a2, (int)buf1, (int)buf2, a5, a6, a7, a8, a9, a10, a11);
}
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
// 0x4A3DE0 — panel_ez::create_button. Scale the design-space rectangle by the
// panel size over the +0xF8/+0xFC design size, allocate a 0x2D4-byte button
// (ctor 0x4AF0E0) into *out, init it with (+0x20, parent, rect, 3, font, 1,
// id) where font comes from the app's font table when a10 >= 0, set its
// sound/font id, its text with colour-table entry a9 (default 10), an
// optional second text, the +0x328 bevel colours when +0x320 is set and the
// +0x330..+0x344 colour pairs. On failure set +0xDC and return 0. The two
// Color_41F6A0 call sites are cross-jumped (push a9 / push 10).
MATCH_FUNC(0x4A3DE0)
int TEasy_Panel::CreateButton_4A3DE0(int parent, T4A3DE0Button** out,
                                                int text, int text2, int x,
                                                int y, int w, int h, int style,
                                                int font, int id)
{
    int fontObj = 0;
    int sx = x * width_14 / design_w_F8;
    int sy = y * height_18 / design_h_FC;
    int sw = w * width_14 / design_w_F8;
    int sh = h * height_18 / design_h_FC;
    *out = new T4A3DE0Button();
    if (*out == 0 || (*out)->field_dc != 0)
    {
        error_dc = 1;
        return 0;
    }
    if (font >= 0)
        fontObj = g_game_6645c4->Sound_41F6E0(font);
    if (!(*out)->M_4AF2E0(render_area_20, parent, sx, sy, sw, sh, 3, fontObj, 1, id))
    {
        error_dc = 1;
        return 0;
    }
    (*out)->M_4B0EA0(font);
    T4A3DE0Color* c;
    if (style >= 0)
        c = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(style);
    else
        c = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(10);
    (*out)->Setup_4AF3A0(text, c->c0, c->c1, c->c2, -1, -1);
    if (text2)
        (*out)->SetText_4AF510_4AF510(1, text2);
    if (draw_fill_320)
        (*out)->SetBevel_4AF930(4, bevel_colors_328[0], bevel_colors_328[1], bevel_colors_328[2],
                         bevel_colors_328[3], bevel_colors_328[4], bevel_colors_328[5]);
    for (int i = 0; i < 9; i++)
    {
        (*out)->SetTextColors_4AF800(i, btn_color0_330, btn_color0b_334);
        (*out)->SetHiTextColors_4AF830(i, btn_color1_338, btn_color1b_33C);
    }
    (*out)->SetTextColors_4AF800(1, btn_color2_340, btn_color2b_344);
    (*out)->SetHiTextColors_4AF830(1, btn_color1_338, btn_color1b_33C);
    return 1;
}
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
// 0x4A4010 — create a style-6 button panel: font a7 (0 when negative) for
// 0x4AF2E0, then font slot, state 2, the 0x41F6A0(0) colour triple, the
// shape/colour setup and the +0x330..+0x33C pairs for both states.
MATCH_FUNC(0x4A4010)
int TEasy_Panel::CreateShapeButton_4A4010(int a1, T4A3DE0Button** out, int x, int y,
                                     int w, int h, int font, int a8)
{
    int fnt = 0;
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sw = width_14 * w / design_w_F8;
    int sh = height_18 * h / design_h_FC;
    *out = new T4A3DE0Button();
    if (*out == 0 || (*out)->field_dc != 0)
    {
        error_dc = 1;
        return 0;
    }
    if (font >= 0)
        fnt = g_game_6645c4->Sound_41F6E0(font);
    if ((*out)->M_4AF2E0(render_area_20, a1, sx, sy, sw, sh, 6, fnt, 1, a8))
    {
        (*out)->M_4B0EA0(font);
        (*out)->SetMultiState_4AF490(2);
        T4A3DE0Color* f = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(0);
        (*out)->Setup_4AF3A0((int)g_64DB20, f->c0, f->c1, f->c2, -1, -1);
        (*out)->SetText_4AF510_4AF510(1, (int)g_653680);
        (*out)->SetInt_5AED50(3);
        if (btn_shape_45C)
        {
            (*out)->SetInt_5AED50(6);
            (*out)->SetShape_4AF4D0(0, (int)btn_shape_45C, 0);
            (*out)->SetShape_4AF4D0(1, (int)btn_shape_45C, 2);
        }
        if (draw_fill_320)
            (*out)->SetBevel_4AF930(4, bevel_colors_328[0], bevel_colors_328[1],
                             bevel_colors_328[2], bevel_colors_328[3],
                             bevel_colors_328[4], bevel_colors_328[5]);
        (*out)->SetTextColors_4AF800(0, btn_color0_330, btn_color0b_334);
        (*out)->SetHiTextColors_4AF830(0, btn_color1_338, btn_color1b_33C);
        (*out)->SetTextColors_4AF800(1, btn_color0_330, btn_color0b_334);
        (*out)->SetHiTextColors_4AF830(1, btn_color1_338, btn_color1b_33C);
        return 1;
    }
    error_dc = 1;
    return 0;
}
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
// 0x4A4270 — style-2 sibling of 0x4A4010: with a +0x45C shape it uses
// shape frames 4/6, otherwise the 0x41F6A0(0) colour triple and 0x653680.
MATCH_FUNC(0x4A4270)
int TEasy_Panel::CreateShapeButton_4A4270(int a1, T4A3DE0Button** out, int x, int y,
                                     int w, int h, int font, int a8)
{
    int fnt = 0;
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sw = width_14 * w / design_w_F8;
    int sh = height_18 * h / design_h_FC;
    *out = new T4A3DE0Button();
    if (*out == 0 || (*out)->field_dc != 0)
    {
        error_dc = 1;
        return 0;
    }
    if (font >= 0)
        fnt = g_game_6645c4->Sound_41F6E0(font);
    if ((*out)->M_4AF2E0(render_area_20, a1, sx, sy, sw, sh, 2, fnt, 1, a8))
    {
        (*out)->M_4B0EA0(font);
        if (btn_shape_45C)
        {
            (*out)->SetInt_5AED50(6);
            (*out)->SetShape_4AF4D0(0, (int)btn_shape_45C, 4);
            (*out)->SetShape_4AF4D0(1, (int)btn_shape_45C, 6);
        }
        else
        {
            (*out)->SetInt_5AED50(3);
            T4A3DE0Color* f = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(0);
            (*out)->Setup_4AF3A0((int)g_64DB20, f->c0, f->c1, f->c2, -1, -1);
            (*out)->SetText_4AF510_4AF510(1, (int)g_653680);
        }
        if (draw_fill_320)
            (*out)->SetBevel_4AF930(4, bevel_colors_328[0], bevel_colors_328[1],
                             bevel_colors_328[2], bevel_colors_328[3],
                             bevel_colors_328[4], bevel_colors_328[5]);
        (*out)->SetTextColors_4AF800(0, btn_color0_330, btn_color0b_334);
        (*out)->SetHiTextColors_4AF830(0, btn_color1_338, btn_color1b_33C);
        (*out)->SetTextColors_4AF800(1, btn_color0_330, btn_color0b_334);
        (*out)->SetHiTextColors_4AF830(1, btn_color1_338, btn_color1b_33C);
        return 1;
    }
    error_dc = 1;
    return 0;
}
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
// 0x4A44D0 — slot +0x114: create a text panel from string id `id`: load
// it into a 0x200 buffer (0x4A2140) and forward to slot +0x11C (0x4A4600).
MATCH_FUNC(0x4A44D0)
int TEasy_Panel::M_4A44D0(int a1, void* out, int id, int a4, int a5, int a6,
                         int a7, int* a8, int a9, int a10, int a11, int a12,
                         int a13)
{
#ifndef MATCHED_NATIVE
    char buf[0x200];
    Hook_4A2140(id, buf, 0x200);
    return slot_71(a1, (int)out, (int)buf, a4, a5, a6, a7, a8, a9, a10, a11,
                   a12, a13);
#else
    return 0;
#endif
}
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
// 0x4A4570 — format the third argument into a 0x200-byte local buffer through
// 0x4A2140 (which returns 1 on success), then dispatch slot +0x128 with the
// eleven arguments, substituting the buffer for the fourth position.
MATCH_FUNC(0x4A4570)
void TEasy_Panel::M_4A4570(int a1, int a2, int a3, int a4, int a5,
                                      int a6, int a7, int a8, int a9, int a10,
                                      int a11)
{
    char buf[0x200];
    Hook_4A2140(a3, buf, 0x200);
    slot_74(a1, a2, (int)buf, a4, a5, a6, a7, a8, a9, a10, a11);
}
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
// 0x4A4600 — create a text panel: resolve the four a8[] font slots through
// 0x41F6A0 (10 when negative) into a local font table, tracking the largest
// +4/+8 metrics, set it up through 0x4BA190, pick the 0x4BB9E0 alignment from
// a9/a10, set a11, then the text (slot +0xFC with id a3, or +0x108 with
// a12/a13), and the +0x348/+0x350/+0x338 colours.
MATCH_FUNC(0x4A4600)
int TEasy_Panel::CreateText_4A4600(int a1, T4A4600Txt** out, int a3, int x,
                                     int y, int w, int h, int* a8, int a9,
                                     int a10, int a11, int a12, int a13)
{
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sw = width_14 * w / design_w_F8;
    int sh = height_18 * h / design_h_FC;
    int fonts[4];
    *out = new T4A4600Txt;
    if (*out != 0 && (*out)->field_dc == 0)
    {
        int m4 = 0;
        int m8 = 0;
        for (int i = 0; i < 4; i++)
        {
            T4A3DE0Color* f;
            if (a8[i] >= 0)
                f = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(a8[i]);
            else
                f = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(10);
            if (f)
            {
                fonts[i] = f->c0;
                if (m4 <= f->c1)
                    m4 = f->c1;
                if (m8 <= f->c2)
                    m8 = f->c2;
            }
            else
                fonts[i] = 0;
        }
        if ((*out)->Setup_4BA190(render_area_20, a1, sx, sy, sw, sh, fonts, m4, m8,
                                 0, 0, 0, 0, 0, 0, 0))
        {
            if (a9)
            {
                if (a10)
                    (*out)->SetAlign_4BB9E0(0, 0);
                else
                    (*out)->SetAlign_4BB9E0(3, 0);
            }
            else if (a10)
                (*out)->SetAlign_4BB9E0(0, 1);
            else
                (*out)->SetAlign_4BB9E0(3, 1);
            (*out)->M_4BBA20(a11);
            if (a12 < 0)
                (*out)->SetText_63(a3, 0);
            else
                (*out)->SetText_66(a3, a12, a13);
            (*out)->SetTextColors_4BBA80(text_color_348, text_color2_34C);
            (*out)->M_4BBA40(text_style_350);
            (*out)->M_4BBAA0(btn_color1_338, btn_color1b_33C);
            return 1;
        }
    }
    error_dc = 1;
    return 0;
}
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
// 0x4A4830 — fill a four-int local block with a8 (a loop: explicit stores
// sink below the pushes) and dispatch it with a1..a7, a9..a11 and the trailing
// -1/0 to the +0x11C slot.
MATCH_FUNC(0x4A4830)
void TEasy_Panel::M_4A4830(int a1, int a2, int a3, int a4, int a5,
                                      int a6, int a7, int a8, int a9, int a10,
                                      int a11)
{
    int block[4];
    for (int i = 0; i < 4; i++)
        block[i] = a8;
    slot_71(a1, a2, a3, a4, a5, a6, a7, block, a9, a10, a11, -1, 0);
}
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
// 0x4A4890 — slot +0x118: like 0x4A4600 (text panel, four fonts from a9
// with the largest +4/+8 metrics) but the text comes from the a3/a4 pair:
// slot +0xF4(a3, a4) when a12 < 0, else +0x100(a3, a4, a12, a13); then
// 0x4BBF20(6, 0, 1), the a10/a11 alignment and the +0x348/+0x350/+0x338
// colours.
MATCH_FUNC(0x4A4890)
int TEasy_Panel::M_4A4890(int a1, T4A4600Txt** out, int a3, int a4, int x,
                         int y, int w, int h, int* a9, int a10, int a11,
                         int a12, int a13)
{
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sw = width_14 * w / design_w_F8;
    int sh = height_18 * h / design_h_FC;
    int fonts[4];
    *out = new T4A4600Txt;
    if (*out != 0 && (*out)->field_dc == 0)
    {
        int m4 = 0;
        int m8 = 0;
        for (int i = 0; i < 4; i++)
        {
            T4A3DE0Color* f;
            if (a9[i] >= 0)
                f = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(a9[i]);
            else
                f = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(10);
            if (f)
            {
                fonts[i] = f->c0;
                if (m4 <= f->c1)
                    m4 = f->c1;
                if (m8 <= f->c2)
                    m8 = f->c2;
            }
            else
                fonts[i] = 0;
        }
        if ((*out)->Setup_4BA190(render_area_20, a1, sx, sy, sw, sh, fonts, m4, m8,
                                 0, 0, 0, 0, 0, 0, 0))
        {
            if (a12 < 0)
                (*out)->SetText_61(a3, a4);
            else
                (*out)->SetText_64(a3, a4, a12, a13);
            (*out)->Scroll_4BBF20(6, 0, 1);
            if (a10)
            {
                if (a11)
                    (*out)->SetAlign_4BB9E0(0, 0);
                else
                    (*out)->SetAlign_4BB9E0(3, 0);
            }
            else if (a11)
                (*out)->SetAlign_4BB9E0(0, 1);
            else
                (*out)->SetAlign_4BB9E0(3, 1);
            (*out)->SetTextColors_4BBA80(text_color_348, text_color2_34C);
            (*out)->M_4BBA40(text_style_350);
            (*out)->M_4BBAA0(btn_color1_338, btn_color1b_33C);
            return 1;
        }
    }
    error_dc = 1;
    return 0;
}
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
// 0x4A4AC0 — slot +0x124: 0x4A4890 with one font (a9) for all four slots
// and the trailing -1/0 text pair.
MATCH_FUNC(0x4A4AC0)
int TEasy_Panel::M_4A4AC0(int a1, void* out, int a3, int a4, int x, int y,
                         int w, int h, int font, int a10, int a11)
{
    int block[4];
    for (int i = 0; i < 4; i++)
        block[i] = font;
    return slot_70(a1, out, a3, a4, x, y, w, h, block, a10, a11, -1, 0);
}
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
// 0x4A4B20 — slot +0x12C: create the 0x1D8-byte panel with a scaled rect,
// the font (10 when negative) triple, set it up through 0x4B46C0 with
// a3/a4/a5, then the +0x328 bevel colours and +0x330..+0x33C pairs.
MATCH_FUNC(0x4A4B20)
int TEasy_Panel::M_4A4B20(int a1, T4A4B20Txt** out, int a3, int a4, int a5,
                         int x, int y, int w, int h, int font)
{
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sw = width_14 * w / design_w_F8;
    int sh = height_18 * h / design_h_FC;
    *out = new T4A4B20Txt;
    if (*out != 0 && (*out)->field_dc == 0)
    {
        T4A3DE0Color* f;
        if (font >= 0)
            f = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(font);
        else
            f = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(10);
        if ((*out)->Setup_4B46C0(render_area_20, a1, sx, sy, sw, sh, f->c0, f->c1,
                                 f->c2, 0, 0, 0, 1, 0xff, 0xff, a4, 0, a3,
                                 a5))
        {
            if (draw_fill_320)
                (*out)->SetColors_67(3, bevel_colors_328[0], bevel_colors_328[1],
                                     bevel_colors_328[2], bevel_colors_328[3],
                                     bevel_colors_328[4], bevel_colors_328[5]);
            (*out)->SetTextColors_4BBA80(btn_color0_330, btn_color0b_334);
            (*out)->M_4BBAA0(btn_color1_338, btn_color1b_33C);
            return 1;
        }
    }
    error_dc = 1;
    return 0;
}
#undef CTL503350

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
// 0x4A4CE0 — create an edit panel: scale x/y/w (h is a line count), new the
// 0x174-byte panel, set it up through 0x4B2F60 with font a10 (10 when
// negative), the +0x328 bevel / +0x330/+0x338 colours, +0x478/+0x47C/+0x468,
// then 0x4B3830(a11, a12, a13) when string 100 starts with '1', else zeros.
MATCH_FUNC(0x4A4CE0)
int TEasy_Panel::CreateEdit_4A4CE0(int a1, T4A4CE0Edit** out, int a3,
                                     int a4, int a5, int x, int y, int w,
                                     int h, int font, int a11, int a12,
                                     int a13)
{
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sw = width_14 * w / design_w_F8;
    *out = new T4A4CE0Edit;
    if (*out != 0 && (*out)->field_dc == 0)
    {
        T4A3DE0Color* f;
        if (font >= 0)
            f = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(font);
        else
            f = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(10);
        if ((*out)->Setup_4B2F60(render_area_20, a1, sx, sy, sw, h, f->c0, a4, a3,
                                 a5, a5 != 7))
        {
            if (draw_fill_320)
                (*out)->SetDisplay_4B3760(3, bevel_colors_328[0], bevel_colors_328[1],
                                 bevel_colors_328[2], bevel_colors_328[3],
                                 bevel_colors_328[4], bevel_colors_328[5]);
            (*out)->M_4B3740(btn_color0_330, btn_color0b_334);
            (*out)->M_408050(btn_color1_338, btn_color1b_33C);
            (*out)->M_409CB0(edit_color_478, edit_color2_47C, fill_color_468);
            char* s = GetString_4A2180(100);
            if (s && *s == '1')
                (*out)->M_4B3830(a11, a12, a13);
            else
                (*out)->M_4B3830(0, 0, 0);
            return 1;
        }
    }
    error_dc = 1;
    return 0;
}
#undef CTL503350
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
// 0x4A4ED0 — panel_ez slot +0x134: create a drop-down list. Scale x/y/w/h and
// the a3/a4 list extents plus an 18-unit item height, build a one-entry " "
// string table (as 0x4A5230), new the 0x170-byte panel and set it up through
// 0x4B1390 with the font a9, then apply the +0x45C shape, +0x328 bevel and
// +0x330..+0x33C colours to it and its two children, clear and activate it.
#pragma intrinsic(strcpy)
MATCH_FUNC(0x4A4ED0)
int TEasy_Panel::CreateDropDown_4A4ED0(int a1, T4A4ED0Drop** out, int a3, int a4, int x,
                         int y, int w, int h, int font)
{
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sw = width_14 * w / design_w_F8;
    int sh = height_18 * h / design_h_FC;
    int ih = width_14 * 18 / design_w_F8;
    int lw = width_14 * a3 / design_w_F8;
    int lh = height_18 * a4 / design_h_FC;
    if (font >= 0)
        (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(font);
    else
        (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(10);
    char** list = (char**)sub_5F8FF0(1, 4);
    if (list == 0)
    {
        error_dc = 1;
        return 0;
    }
    *list = (char*)sub_5F8FF0(0x14, 1);
    if (*list == 0)
        return 0;
    strcpy(*list, g_64DB20);
    if (error_dc == 0)
    {
        *out = new T4A4ED0Drop;
        if (*out != 0 && (*out)->field_dc == 0)
        {
            T4A3DE0Color* f = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(font);
            if ((*out)->Setup_4B1390(render_area_20, a1, f->c0, f->c1, f->c2, 0, 0,
                                     1, 0xff, sx, sy, sw, sh, 0, 0, ih, sh, 0,
                                     lw, lh, list, 1, ih, 0, 0, 0, 0, ih, ih))
            {
                if (btn_shape_45C)
                    (*out)->M_4B1E00((int)btn_shape_45C, 0xe, -1, 8, 10, 12);
                if (draw_fill_320)
                    (*out)->SetColorScheme_4B1B80(3, bevel_colors_328[0], bevel_colors_328[1],
                                     bevel_colors_328[2], bevel_colors_328[3],
                                     bevel_colors_328[4], bevel_colors_328[5]);
                (*out)->SetTextColors_4B1AB0(btn_color0_330, btn_color0b_334);
                (*out)->field_f8->M_4BBAA0(btn_color1_338, btn_color1b_33C);
                T4A4600Txt* l = (*out)->field_100;
                l->SetTextColors_4BBA80(btn_color0_330, btn_color0b_334);
                l->M_4BBAA0(btn_color1_338, btn_color1b_33C);
                (*out)->field_f8->SetColors_67(3, bevel_colors_328[0], bevel_colors_328[1],
                                               bevel_colors_328[2], bevel_colors_328[3],
                                               bevel_colors_328[4], bevel_colors_328[5]);
                (*out)->Clear_4B2AD0();
                (*out)->M_4A1E50(1, 0);
            }
            else
                error_dc = 1;
        }
        else
            error_dc = 1;
    }
    if (*list)
    {
        Free_5F90B0(*list);
        *list = 0;
    }
    Free_5F90B0(list);
    return error_dc == 0;
}
#pragma function(strcpy)
#undef CTL503350
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
// 0x4A5230 — create a list panel with one empty entry: allocate a one-slot
// string table (failure sets +0xDC) holding a 0x14-byte "" string, then,
// unless +0xDC is already set, new the list panel, set it up through 0x4BA390
// with the a7 font metrics and select entry 0 via 0x4B60B0. The temporary
// table is freed either way; colours from +0x320/+0x328 and +0x330..+0x33C.
#pragma intrinsic(strcpy)
MATCH_FUNC(0x4A5230)
int TEasy_Panel::CreateList_4A5230(int a1, T4A5230Lst** out, int x, int y,
                                     int w, int h, int font)
{
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sw = width_14 * w / design_w_F8;
    int sh = height_18 * h / design_h_FC;
    if (font >= 0)
        (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(font);
    else
        (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(10);
    char** list = (char**)sub_5F8FF0(1, 4);
    if (list == 0)
    {
        error_dc = 1;
        return 0;
    }
    *list = (char*)sub_5F8FF0(0x14, 1);
    if (*list == 0)
        return 0;
    strcpy(*list, g_64DB20);
    if (error_dc == 0)
    {
        *out = new T4A5230Lst;
        if (*out != 0 && (*out)->field_dc == 0)
        {
            T4A3DE0Color* f = (T4A3DE0Color*)g_game_6645c4->Font_41F6A0(font);
            if ((*out)->Setup_4BA390(render_area_20, a1, sx, sy, sw, sh, f->c0,
                                     f->c1, f->c2, 0, 0, 0, 1, 0xff, 0, list, 1))
                (*out)->MoveSelection_4B60B0(1, 0, 1);
            else
                error_dc = 1;
        }
        else
            error_dc = 1;
    }
    if (*list)
    {
        Free_5F90B0(*list);
        *list = 0;
    }
    Free_5F90B0(list);
    if (draw_fill_320)
        (*out)->SetColors_67(3, bevel_colors_328[0], bevel_colors_328[1],
                             bevel_colors_328[2], bevel_colors_328[3],
                             bevel_colors_328[4], bevel_colors_328[5]);
    (*out)->SetTextColors_4BBA80(btn_color0_330, btn_color0b_334);
    (*out)->M_4BBAA0(btn_color1_338, btn_color1b_33C);
    return 1;
}
#pragma function(strcpy)
#undef CTL503350
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
// 0x4A5480 — create a scrollbar (fixed width w, scaled x/y/h) for the
// owner panel a3, attach it to the owner, then apply the +0x45C shape and the
// +0x328 bevel colours. No +0xDC on failure.
MATCH_FUNC(0x4A5480)
int TEasy_Panel::CreateScrollbar_4A5480(int a1, T4A5480Scroll** out,
                                     T4A5480Owner* owner, int a4, int x,
                                     int y, int w, int h)
{
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sh = height_18 * h / design_h_FC;
    *out = new T4A5480Scroll;
    if (*out == 0 || (*out)->error_dc != 0)
        return 0;
    if (!(*out)->Setup_4B88B0(render_area_20, a1, sx, sy, w, sh, 0, 0, 0, 0, w, w,
                              owner, a4, 0))
        return 0;
    if (owner)
        owner->SetScrollbar_4BA530(*out, 0);
    if (btn_shape_45C)
        (*out)->SetFrames_4B8C30((int)btn_shape_45C, -1, 8, 10, 12);
    if (draw_fill_320)
        (*out)->SetBevel_4B8C70(3, bevel_colors_328[0], bevel_colors_328[1], bevel_colors_328[2],
                         bevel_colors_328[3], bevel_colors_328[4], bevel_colors_328[5]);
    return 1;
}
#undef CTL503350
#pragma intrinsic(strcpy)

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
#pragma function(strcpy)
MATCH_FUNC(0x4A55F0)
int TEasy_Panel::M_4A55F0(void* out, void* list, int w)
{
    int sub = *(int*)((char*)list + 0x40);
    if (((S4A55F0*)this)->Dispatch_13c(sub, (int)out, (int)list, 0, 0, 0, w, 0) == 0)
        return 0;
    ((T4BA530_4A55F0*)list)->SetScrollbar_4BA530(*(int*)out, 1);
    return 1;
}
#undef RGB_4A23E0
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
// 0x4A5640 — create the 0x1D0-byte scroll panel with a scaled rectangle,
// set it up through 0x4B9D80(a3, a4, a5, 1, 0), then the +0x45C shape and
// +0x328 bevel colours.
MATCH_FUNC(0x4A5640)
int TEasy_Panel::CreateScrollbar_4A5640(int a1, T4A5640Scroll** out, int a3,
                                     int a4, int a5, int x, int y, int w,
                                     int h)
{
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sw = width_14 * w / design_w_F8;
    int sh = height_18 * h / design_h_FC;
    *out = new T4A5640Scroll;
    if (*out == 0 || (*out)->error_dc != 0)
        return 0;
    if (!(*out)->Setup_4B9D80(render_area_20, a1, sx, sy, sw, sh, 0, 0, 0, a3, a4,
                              a5, 1, 0))
        return 0;
    if (btn_shape_45C)
        (*out)->SetFrames_4B8C30((int)btn_shape_45C, -1, 8, 10, 12);
    if (draw_fill_320)
        (*out)->SetBevel_4B8C70(3, bevel_colors_328[0], bevel_colors_328[1], bevel_colors_328[2],
                         bevel_colors_328[3], bevel_colors_328[4], bevel_colors_328[5]);
    return 1;
}
#undef CTL503350
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
// 0x4A57B0 — slot +0x148: 0x4A5640 for the 0x4B9E20 scroll panel.
MATCH_FUNC(0x4A57B0)
int TEasy_Panel::CreateScrollbar_4A57B0(int a1, T4A57B0Scroll** out, int a3, int a4,
                         int a5, int x, int y, int w, int h)
{
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sw = width_14 * w / design_w_F8;
    int sh = height_18 * h / design_h_FC;
    *out = new T4A57B0Scroll;
    if (*out == 0 || (*out)->error_dc != 0)
        return 0;
    if (!(*out)->Setup_4B9E70(render_area_20, a1, sx, sy, sw, sh, 0, 0, 0, a3, a4,
                              a5, 1, 0))
        return 0;
    if (btn_shape_45C)
        (*out)->SetFrames_4B8C30((int)btn_shape_45C, -1, 8, 10, 12);
    if (draw_fill_320)
        (*out)->SetBevel_4B8C70(3, bevel_colors_328[0], bevel_colors_328[1], bevel_colors_328[2],
                         bevel_colors_328[3], bevel_colors_328[4], bevel_colors_328[5]);
    return 1;
}
#undef CTL503350
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
// 0x4A5920 — slot +0x150: create the 0x244-byte control (setup a3/a4),
// range a9..a10 step a11 (0x4B84A0) or a single value a9 (0x4B8440), the
// +0x208 picture and the a12/a13 pair (0x4B81A0).
MATCH_FUNC(0x4A5920)
int TEasy_Panel::M_4A5920(int a1, T4A5920Ctl** out, int a3, int a4, int x,
                         int y, int w, int h, int a9, int a10, int a11,
                         int a12, int a13)
{
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sw = width_14 * w / design_w_F8;
    int sh = height_18 * h / design_h_FC;
    *out = new T4A5920Ctl;
    if (*out == 0 || (*out)->error_dc != 0)
        return 0;
    if (!(*out)->Setup_4B8040(render_area_20, a1, sx, sy, sw, sh, a3, a4, 0, 1))
        return 0;
    if (a10 > a9)
        (*out)->M_4B84A0(a9, a10, a11);
    else
        (*out)->SetFrame_4B8440(a9);
    (*out)->M_4B84F0(bg_pic_208);
    (*out)->M_4B81A0(a12, a13);
    return 1;
}
#undef CTL503350
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
// 0x4A5A60 — slot +0x14C: 0x4A5920 with setup (0, -1) and the a3 value
// set through 0x4B8160(a3, -1).
MATCH_FUNC(0x4A5A60)
int TEasy_Panel::M_4A5A60(int a1, T4A5920Ctl** out, int a3, int x, int y,
                         int w, int h, int a8, int a9, int a10, int a11,
                         int a12)
{
    int sx = width_14 * x / design_w_F8;
    int sy = height_18 * y / design_h_FC;
    int sw = width_14 * w / design_w_F8;
    int sh = height_18 * h / design_h_FC;
    *out = new T4A5920Ctl;
    if (*out == 0 || (*out)->error_dc != 0)
        return 0;
    if (!(*out)->Setup_4B8040(render_area_20, a1, sx, sy, sw, sh, 0, -1, 0, 1))
        return 0;
    (*out)->M_4B8160(a3, -1);
    if (a9 > a8)
        (*out)->M_4B84A0(a8, a9, a10);
    else
        (*out)->SetFrame_4B8440(a8);
    (*out)->M_4B84F0(bg_pic_208);
    (*out)->M_4B81A0(a11, a12);
    return 1;
}
#undef CTL503350
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
// 0x4A5BB0 — slot +0x158: place a child at a rect given in the +0xF8/+0xFC
// design resolution, scaled to this panel's size (+0x14/+0x18).
MATCH_FUNC(0x4A5BB0)
void TEasy_Panel::Place_4A5BB0(TPanel* child, int x, int y, int w, int h)
{
    child->slot_07(x * width_14 / design_w_F8, y * height_18 / design_h_FC,
                   w * width_14 / design_w_F8, h * height_18 / design_h_FC);
}
#undef CTL503350
#pragma intrinsic(strcpy)

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
#pragma function(strcpy)
// 0x4A5C10 — refresh the pop-up help state through 4A1E20, then when +0x78 is
// set optionally reload the cursor set (g_game_6645c4+0x1E8 through 48A8C0 when the
// +0x214 flag or +0x318 index permits), and repaint the +0x20 draw object: if
// the palette at +0x210 (or g_game_6645c4+0x34 fallback) differs from the draw
// object's current +0x08 palette, run 460180(rect), 45EF10(release), 45F5C0
// (set palette) and vtable slot +0x20 with 2. Finally return the +0x46C result:
// when set and +0x78 is set the 49FE90 manager call, otherwise 49FE60; zero
// leaves 0. The +0x20 draw pointer is re-read through self at every use (a
// cached local makes VC6 pin it in EBX).
MATCH_FUNC(0x4A5C10)
void* T4A5C10::Other_4A5C10(int a2)
{
    char* self = (char*)this;
    ((TribePopUpHelp*)this)->SetFocus_4A1E20(a2);
    if (*(int*)(self + 0x78) != 0)
    {
        if (*(unsigned char*)(self + 0x214) != 0
            || *(int*)(self + 0x318) >= 0)
        {
            int v3 = ((int)g_game_6645c4->mousePtr_1E8);
            if (v3 != 0)
                ((T48A8C0Call*)(size_t)v3)->LoadCursors_48A8C0(
                    (self + 0x214), *(int*)(self + 0x318), 0);
        }
        if (*(int**)(self + 0x20) != 0 && **(int**)(self + 0x20) != 0)
        {
            void* v5 = *(void**)(self + 0x210);
            if (v5 == 0)
                v5 = ((void*)g_game_6645c4->palette_34);
            if (v5 != 0 && *(void**)(**(int**)(self + 0x20) + 8) != v5)
            {
                (*(TDrawArea**)(self + 0x20))->Fill_460180(0, 0);
                ((T45EF10Call*)**(int**)(self + 0x20))->Present_45EF10(0);
                ((TDrawSystem*)**(int**)(self + 0x20))->SetPalette_45F5C0(v5);
                this->Vt_08(2);
            }
        }
    }
    void* result = *(void**)(self + 0x46c);
    if (result != 0)
    {
        if (*(int*)(self + 0x78) != 0)
            return (void*)(size_t)((T4A5C10Panels*)&g_panel_system_66ea48)->ReleaseHandle_49FE90();
        return (void*)(size_t)((T4A5C10Panels*)&g_panel_system_66ea48)->M_49FE60();
    }
    return result;
}
#undef RGB_4A23E0
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4A5CE0)
void TEasy_Panel::MessageBoxId_4A5CE0(int text, int a2, int a3, int a4, int a5)
{
    char buf[0x200];
    Hook_4A2140(text, buf, 0x200);
    MessageBox_4A5D40(buf, a2, a3, a4, a5);
}
#endif
#undef CTL503350
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
#pragma intrinsic(strcpy)
MATCH_FUNC(0x4A5D40)
void TEasy_Panel::MessageBox_4A5D40(char* text, int a2, int a3, int a4, int a5)
{
    char name[0x100];
    if (a2 && *(char*)a2)
        strcpy(name, (char*)a2);
    else
        strcpy(name, "OKDialog");
    if (g_panel_system_66ea48.FindPanel_49F630(name))
        g_panel_system_66ea48.DestroyPanel_49F960(name);
    T4A5D40Dlg* d = new T4A5D40Dlg(name);
    d->Setup_44C870(this, name_354, btn_shape_id_458, a3, a4, 0, text, 0x78, 0x1e, a5);
}
#pragma function(strcpy)
#endif
#undef CTL503350
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4A5E50)
int TEasy_Panel::YesNoBoxId_4A5E50(int text, char* name, int w, int h)
{
    char buf[0x200];
    Hook_4A2140(text, buf, 0x200);
    return YesNoBox_4A5EA0(buf, name, w, h);
}
#endif
#undef CTL503350
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4A5EA0)
int TEasy_Panel::YesNoBox_4A5EA0(char* text, char* name, int w, int h)
{
    T4A5D40Dlg* d;
    if (name && *name)
        d = new T4A5D40Dlg(name);
    else
        d = new T4A5D40Dlg("YesNoDialog");
    return d->Setup_44C870(this, name_354, btn_shape_id_458, w, h, 2, text, 0x78, 0x1e, 1);
}
#endif
#undef CTL503350
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4A5F70)
int TEasy_Panel::M_4A5F70(char* text, int a2, char* name, int w, int h)
{
    T4A5D40Dlg* d;
    if (name && *name)
        d = new T4A5D40Dlg(name);
    else
        d = new T4A5D40Dlg("YesNoDialog");
    return d->Setup_44C870(this, name_354, btn_shape_id_458, w, h, 2, text, 0x78, 0x1e, 1);
}
#endif
#undef CTL503350
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4A6040)
int TEasy_Panel::YesNoCancelId_4A6040(int text, char* name, int w, int h)
{
    char buf[0x200];
    Hook_4A2140(text, buf, 0x200);
    return YesNoCancel_4A6090(buf, name, w, h);
}
#endif
#undef CTL503350
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4A6090)
int TEasy_Panel::YesNoCancel_4A6090(char* text, char* name, int w, int h)
{
    T4A5D40Dlg* d;
    if (name && *name)
        d = new T4A5D40Dlg(name);
    else
        d = new T4A5D40Dlg("YesNoCancelDialog");
    return d->Setup_44C870(this, name_354, btn_shape_id_458, w, h, 4, text, 0x78, 0x1e, 1);
}
#endif
#undef CTL503350
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4A6160)
void TEasy_Panel::M_4A6160(int a1, char* a2, int a3, int a4, int a5)
{
    if (a2 && *a2)
        new T4A6160Dlg(this, a1, a2, a3, a4, a5);
}
#endif
#undef CTL503350
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4A61E0)
void TEasy_Panel::BusyOn_4A61E0()
{
    *((unsigned char*)this + 0x470) = 1;
    g_game_6645c4->SetCursor_41FA40((int)LoadCursorA(0, (const char*)0x7f8b));
    g_game_6645c4->M_41FAA0(6);
    *(int*)((char*)this + 0x488) = g_game_6645c4->mousePtr_1E8->GetHotRect_48A860();
    ((T4A61E0Ptr*)g_game_6645c4->mousePtr_1E8)->SetInt_48A850(0);
}
#endif
#undef CTL503350
#pragma intrinsic(strcpy)

#ifndef MATCHED_NATIVE
#define CTL503350(p) ((T503350Ctl*)(p))
#endif
#pragma function(strcpy)
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4A6240)
void TEasy_Panel::BusyOff_4A6240()
{
    *((unsigned char*)this + 0x470) = 0;
    g_game_6645c4->SetCursor_41FA40((int)LoadCursorA(0, (const char*)0x7f00));
    g_game_6645c4->M_41FAA0(0);
    ((T4A61E0Ptr*)g_game_6645c4->mousePtr_1E8)->SetInt_48A850(*(int*)((char*)this + 0x488));
}
#endif
#undef CTL503350
#pragma intrinsic(strcpy)

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
#pragma function(strcpy)
// 0x4A6290 — consume the +0x470 pending-cursor flag: when set, clear it,
// restore the arrow cursor through the app (0x41FA40 with LoadCursorA
// IDC_ARROW, 0x41FAA0(0), +0x1E8 0x48A850 with +0x488) and, for a1 == 1, let
// slot +0xDC fill a 1000-byte text buffer and hand it to 0x4A6160 with +0x1C.
// Returns 1 when the flag was set, else 0.
MATCH_FUNC(0x4A6290)
int TEasy_Panel::M_4A6290(char a1, int a2, int a3)
{
    int n;
    char* p;
    char buf[1000];
    p = buf;
    if (*((unsigned char*)this + 0x470) == 1) {
        *((unsigned char*)this + 0x470) = 0;
        ((RGE_Base_Game*)g_game_6645c4)->SetCursor_41FA40((int)LoadCursorA(0, (const char*)0x7f00));
        ((RGE_Base_Game*)g_game_6645c4)->M_41FAA0(0);
        (*(T4A62901E8**)((char*)g_game_6645c4 + 0x1e8))
            ->SetInt_48A850(*(int*)((char*)this + 0x488));
        if (a1 == 1) {
            if (this->HelpAt_DC(&p, &n, a2, a3))
                M_4A6160((int)this->name_1c, buf, n, a2, a3);
        }
        return 1;
    }
    return 0;
}
#undef RGB_4A23E0
#pragma intrinsic(strcpy)

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
#pragma function(strcpy)
// 0x4A6360 — child-action handler (slot +0xC4). A child named "OKDialog" or
// "YesNoDialog" closes that dialog for action 0/1, "YesNoCancelDialog" for
// 0/1/2, and the event is consumed. Anything else goes to the 0x4A1BE0 base.
MATCH_FUNC(0x4A6360)
int TEasy_Panel::M_4A6360(T4A6360Panel* a1, int a2, int a3, int a4)
{
    if (a1) {
        if (a1->Get_4A2060() && !strcmp(a1->Get_4A2060(), "OKDialog")) {
            if (a2 == 0 || a2 == 1)
                g_panel_system_66ea48.DestroyPanel_49F960("OKDialog");
            return 1;
        }
        if (a1->Get_4A2060() && !strcmp(a1->Get_4A2060(), "YesNoDialog")) {
            if (a2 == 0 || a2 == 1)
                g_panel_system_66ea48.DestroyPanel_49F960("YesNoDialog");
            return 1;
        }
        if (a1->Get_4A2060() && !strcmp(a1->Get_4A2060(), "YesNoCancelDialog")) {
            if (a2 == 0 || a2 == 1 || a2 == 2)
                g_panel_system_66ea48.DestroyPanel_49F960("YesNoCancelDialog");
            return 1;
        }
    }
    return Forward_4A1BE0((TPanel*)a1, a2, a3, a4);
}
#undef RGB_4A23E0
#pragma intrinsic(strcpy)

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
#pragma function(strcpy)
MATCH_FUNC(0x4A64F0)
void TEasy_Panel::Set_4A64F0()
{
    *(int*)((char*)this + 0x494) = 0x0;
}
#undef RGB_4A23E0
#pragma intrinsic(strcpy)

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
#pragma function(strcpy)
MATCH_FUNC(0x4A6500)
void S4ASetBulk::SetInt_4A6500(int v)
{
    *(int*)((char*)this + 0x490) = v;
}
#undef RGB_4A23E0
#pragma intrinsic(strcpy)

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
#pragma function(strcpy)
MATCH_FUNC(0x4A6510)
void S4ASetBulk::SetInt_4A6510(int v)
{
    *(int*)((char*)this + 0x48c) = v;
}
#undef RGB_4A23E0
#pragma intrinsic(strcpy)

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
#pragma function(strcpy)
// 0x4A6520 — append one triple into the three +0x498/+0x5B0/+0x6C8 tables.
MATCH_FUNC(0x4A6520)
void TEasy_Panel::M_4A6520(TPanel* child, int a2, int a3)
{
    int& field_494 = *(int*)((char*)this + 0x494);   // next index, cap 0x46
    if (field_494 == 0x46)
        return;
    *(TPanel**)((char*)this + field_494 * 4 + 0x498) = child;
    *(int*)((char*)this + field_494 * 4 + 0x5b0) = a2;
    *(int*)((char*)this + field_494 * 4 + 0x6c8) = a3;
    field_494++;
}
#undef RGB_4A23E0
#pragma intrinsic(strcpy)

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
#pragma function(strcpy)
// 0x4A6570 — mouse-move (slot +0x74): find the first +0x498 hot spot whose
// +0xCC hit test accepts (a1, a2). A new hot spot becomes +0x7E0, plays its
// +0x6C8 sound through 0x4222C0 and shows its +0x5B0 help string on the
// +0x490 panel. No hit clears +0x7E0 and blanks/hides the help. Always ends in
// the 0x4A1830 base handler.
MATCH_FUNC(0x4A6570)
int TEasy_Panel::M_4A6570(int a1, int a2, int a3, int a4)
{
    T4A6570Self* s = (T4A6570Self*)this;
    if (s->field_494 > 0) {
        int i;
        for (i = 0; i < s->field_494; i++) {
            if (s->field_498[i]->HitTest_CC(a1, a2)) {
                if (s->field_7e0 && s->field_7e0 == s->field_498[i])
                    break;
                s->field_7e0 = s->field_498[i];
                if (s->field_6c8[i] != -1)
                    ((T4A6570App*)g_game_6645c4)->PlaySound_4222C0(s->field_6c8[i], 0, 0);
                if (s->field_490 && s->field_5b0[i] != -1) {
                    s->field_490->SetStringId_104(s->field_5b0[i], 0, 0);
                    if (s->field_490->field_6c == 0)
                        s->field_490->Show_14(1);
                }
                break;
            }
        }
        if (i == s->field_494 && s->field_7e0) {
            s->field_7e0 = 0;
            if (s->field_490) {
                s->field_490->SetText_FC(g_str_empty_662BE0, 0);
                if (s->field_48c == 0)
                    s->field_490->Show_14(0);
            }
        }
    }
    return MouseMove_4A1830(a1, a2, a3, a4);
}
#undef RGB_4A23E0
#pragma intrinsic(strcpy)

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
#pragma function(strcpy)
// 0x4A66A0 — apply the +0x348/+0x34C text colours and the +0x350 style to a
// text panel.
MATCH_FUNC(0x4A66A0)
void TEasy_Panel::ApplyTextColors_4A66A0(S4BBA00* a1)
{
    if (!a1)
        return;
    a1->SetTextColors_4BBA80(text_color_348, text_color2_34C);
    a1->M_4BBA40(text_style_350);
    a1->M_4BBA60(text_style_350);
}
#undef RGB_4A23E0
#pragma intrinsic(strcpy)

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
#pragma function(strcpy)
// 0x4A66F0 — apply the +0x330/+0x334 pair and two flags to a subobject.
MATCH_FUNC(0x4A66F0)
void TEasy_Panel::M_4A66F0(S4BBA00* a1)
{
    if (!a1)
        return;
    a1->SetTextColors_4BBA80(btn_color0_330, btn_color0b_334);
    a1->M_4BBA40(2);
    a1->M_4BBA60(2);
}
#undef RGB_4A23E0
#pragma intrinsic(strcpy)

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))
#pragma function(strcpy)
MATCH_FUNC(0x4A6730)
int TEasy_Panel::M_4A6730(TPanel* parent, TRIBE_Panel_Timeline** out, int a3, int a4,
                         int a5, int a6, int c7, int c8, int c9, int c10,
                         int a11, int a12)
{
    *out = new TRIBE_Panel_Timeline;
    if (*out == 0 || (*out)->error_dc != 0) {
        error_dc = 1;
        return 0;
    }
    void* e7 = c7 >= 0 ? g_game_6645c4->Font_41F6A0(c7) : g_game_6645c4->Font_41F6A0(13);
    void* e8 = c8 >= 0 ? g_game_6645c4->Font_41F6A0(c8) : g_game_6645c4->Font_41F6A0(13);
    void* e9 = c9 >= 0 ? g_game_6645c4->Font_41F6A0(c9) : g_game_6645c4->Font_41F6A0(13);
    void* e10 = c10 >= 0 ? g_game_6645c4->Font_41F6A0(c10) : g_game_6645c4->Font_41F6A0(13);
    if (!(*out)->Setup_5AD5E0(parent->GetRenderArea_460650(), parent, a3, a4, a5, a6,
                              e7, e8, e9, e10, 0, 0, 0, 0, 0, 0, 0)) {
        error_dc = 1;
        return 0;
    }
    (*out)->Rebuild_5B0530();
    return 1;
}
#undef RGB_4A23E0
#pragma intrinsic(strcpy)
