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
extern void __cdecl sub_5F90B0(void* p);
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

// 0x4B9F70 — TTextPanel constructor. Call the base ctor at 0x4A0270 (installing
// the 0x621F6C base vtable), zero the +0xF8..+0x1A4 extension in the observed
// order, then install the TTextPanel vtable 0x623318 at +0 and set +0xF2 = 1.
MATCH_FUNC(0x4B9F70)
C_pnl_txt_4B9F70::C_pnl_txt_4B9F70()
{
    field_f8 = 0;
    field_fc = 0;
    field_fe = 0;
    field_100 = 0;
    field_102 = 0;
    field_104 = 0;
    field_106 = 0;
    field_118 = 0;
    field_11c = 0;
    field_120 = 0;
    field_124 = 0;
    field_128 = 7;
    field_12c = 0;
    field_130 = 2;
    field_134 = 2;
    field_138 = 0xffffff;
    field_13c = 0;
    field_140 = 0xffff;
    field_144 = 0;
    field_148 = 0;
    field_14c = 0;
    field_150 = 0;
    field_154 = 0;
    field_158 = 0;
    field_15c = 0;
    field_160 = 0;
    field_162 = 0;
    field_164 = 0;
    field_16c = 0;
    field_170 = 0;
    field_174 = 0;
    field_178 = 0;
    field_17c = 0;
    field_180 = 0;
    field_184 = 0;
    field_188 = 0;
    field_18c = 0;
    field_18d = 0;
    field_18e = 0;
    field_18f = 0;
    field_190 = 0;
    field_191 = 0;
    field_194 = 0;
    field_198 = 0;
    field_19c = 0;
    field_1a4 = 0;
    handle_mouse_80 = 0;
    field_108 = 0;
    field_10c = 0;
    field_110 = 0;
    field_114 = 0;
    field_168 = 0xff;
    field_00 = 0x623318;
    panel_type_f2 = 1;
}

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
extern void __cdecl sub_5F90B0(void* p);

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
