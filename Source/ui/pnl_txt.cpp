// pnl_txt.cpp: TU139 of the original link order (0x4B9F70-0x4BD970), low confidence; name: stem.
// Classes: vt:0x623318 nv:0x4BAE20 nv:0x4BA190 nv:0x4BA250 nv:0x4BCFE0 nv:0x4BD5A0; pnl_txt/pnl_lst (views)
// Assembled by Scripts/tu_move.py from Source/ui/C_cluster_4BAE20.cpp, Source/ui/C_cluster_4BD5A0.cpp, Source/ui/C_pnl_inp.cpp, Source/ui/C_pnl_lst.cpp, Source/ui/C_pnl_txt.cpp, Source/ui/C_vt621F6C.cpp, Source/ui/C_vt6251E4.cpp; functions in address order (docs/source_layout.md).
// Left in their files (boundary not settled by the evidence): 0x4BD5E0, 0x4BD5F0, 0x4BD680, 0x4BD6A0, 0x4BD710, 0x4BD760, 0x4BD7A0, 0x4BD7C0, 0x4BD7E0, 0x4BD830.

// ---- from Source/ui/C_vt621F6C.cpp
#include "C_vt621F6C.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "matched_mem.h"
#include "C_cluster_49F630.hpp"
#include "C_cluster_4A3BB0.hpp"
#include "ui/S4AGetBulk.hpp"
#include "ui/S4ASetBulk.hpp"

// 0x4A0250 — panel base deleting dtor: dtor 0x4A03B0, free when flags & 1.

// 0x4A03B0 — panel base destructor body. Reinstall the 0x621F6C vtable word,
// release mouse capture (0x4A1CD0), drop the panel from the panel system
// (unlink its named node when registered, then clear the slots naming it),
// unlink and free its node in the parent chain, delete the clip region, ask
// the parent for a full redraw and free the name. No members with dtors, so
// no EH frame; the raw vtable store keeps the native layout (see 0x4A2C00).
#include "crt/win32_imports.hpp"

// 0x4A05D0 — detach a doubly-linked node: fix the +0x58/+0x5C head/tail when
// it is either end, relink its neighbours, clear the +0x3C owner slot when it
// matches, then zero the node's own links.
#include "ui/C_vt621F6C.hpp"   // folded: T4A05D0Node, T4A1440Node

// 0x4A08C0 — mode store at +0x38 with guarded 0x61C30C/0x61C278 replays only
// when the +0x20 subtree and the +0x6C/+0x70 pair are all present.
#include "ui/C_vt621F6C.hpp"

// 0x4A1CD0 — if the +0x68 registration is set, detach it from the manager at
// 0x66EA48 only when that manager reports this exact object, then clear it.
extern void (*g_pfn_61c320)();
#include "ui/C_TRIBE_Screen_Options.hpp"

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

extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);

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

#include "gfx/TDrawArea.hpp"

typedef int (__cdecl *Sprintf3_4A2D50)(char* dst, const char* fmt, int a1);

// 0x4A2F30 — thiscall forwarder to 0x4A0C10.
#include "ui/S4A0C10.hpp"   // T4A0C10

extern int __cdecl sub_4BE490(int a1, int a2, int* a3, int* a4);
extern int __cdecl sub_5FCD56(char* str, char* fmt, ...);
extern int __cdecl sub_5FDCD4(char* path, int flags);

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))

// 0x4A33C0 — name setter at +0x100 (0x103-byte buffer terminated at +0x203)
// and the +0x204 value; a null source clears the first byte.

// 0x4A3710 — record the two selector bytes and publish a counter from the
// 0x61C040 allocator after notifying slot +0x10.

// 0x4A39F0 — set the +0x354 name from a1 (strcpy intrinsic) and the +0x458
// value from a2; a null name clears the first byte only.
#pragma intrinsic(strcpy)

// T4A5C10: ui/C_vt621F6C.hpp

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
// Helpers for 0x4A5C10; the palette/mixer subobjects are reached through the
// object at +0x20 and the g_game_6645c4 app fields at +0x1E8/+0x34.
#include "ui/C_TribePopUpHelp.hpp"
#include "gfx/C_cluster_45F5C0.hpp"
// The panel system 0x66EA48 (ui/C_cluster_49F630.hpp) as 0x4A5C10 calls it:
// 0x49FE60/0x49FE90 are void there, but 0x4A5C10 returns whatever they leave
// in EAX, so this TU uses the int-returning view T4A5C10Panels
// (ui/C_vt621F6C_views.hpp; native forwarding aliases in host/matched_pe_aliases.cpp).

// Callees of 0x4A6290: the 0x6645C4 app (cursor set 0x41FA40, 0x41FAA0) and
// its +0x1E8 object (0x48A850 stores the +0x488 cursor id).
#include "app/C_vt61DF78.hpp"   // basegame object (0x6645C4)
// The 0x622060 vtable as seen by 0x4A6290 (+0xDC builds the pending text).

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

// ---- from Source/ui/C_pnl_txt.cpp
#include "C_pnl_txt.hpp"
#include "crt/win32_imports.hpp"
#include "crt/crt_callees.hpp"

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.

class Td4ba100 {
public:
    void Other_4ba100();
};

// 0x4BA100 — pnl_txt destructor: reinstall the 0x623318 vtable, tear down the
// +0xF8 node chain (0x4BD5F0), delete the +0x15C background shape, release the
// +0x194 GDI object (DeleteObject), then the panel-base destructor 0x4A03B0.
// As in 0x4A2C00, the vtable store must be compiler-emitted ahead of the EH
// state store, so under VC6 a local vptr-carrying base (dtor = 0x4A03B0) is used.
#include "ui/C_pnl_inp.hpp"
#ifndef MATCHED_NATIVE
class B4BA100 {
public:
    virtual void vslot_00(int a1);
    ~B4BA100();                    // 0x4A03B0
};
class C_pnl_txt_4BA100 : public B4BA100 {
public:
    virtual void vslot_00(int a1);
    ~C_pnl_txt_4BA100();
    char pad_04[0x15c - 4];
    TShape* field_15c;       // +0x15C
    char pad_160[0x194 - 0x160];
    void* field_194;               // +0x194
};
#else
class C_pnl_txt_4BA100 {
public:
    ~C_pnl_txt_4BA100();
    char pad_00[0x15c];
    int field_15c;                 // +0x15C (guest pointer)
    char pad_160[0x194 - 0x160];
    int field_194;                 // +0x194 (guest handle)
};
#endif

// 0x4BB930 — look up the 12-byte app colour record a1 (10 when negative;
// 0x41F6A0) and apply its first word to all four +0x108 colours and the
// other two as the +0x118/+0x11C pair (0x4BB990); zeros when absent.
struct T4BB930Rec {
    int c0, c1, c2;
};
#ifndef MATCHED_NATIVE   // g_game_6645c4 is declared guest-only in this TU
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#endif

// 0x4BB9E0 — store two arguments then vtable call with constant one.
struct VT4BB9E0 {
    char pad_00[0x20];
    void (__stdcall *slot_20)(int a1);
};

// Family at 0x4BBA00: two setters that store adjacent fields +0x128/+0x12c and
// then call virtual slot 0x20 with 1.
// S4BBA00: ui/C_pnl_txt.hpp

// 0x4BBA80 — store two arguments then vtable call with constant one.
struct VT4BBA80 {
    char pad_00[0x20];
    void (__stdcall *slot_20)(int a1);
};

// 0x4BBAA0 — store two arguments then vtable call with constant one.
struct VT4BBAA0 {
    char pad_00[0x20];
    void (__stdcall *slot_20)(int a1);
};

// ---- from Source/ui/C_pnl_lst.cpp
#include "C_pnl_lst.hpp"
#include "crt/crt_callees.hpp"
#include "ui/C_pnl_txt.hpp"
#include "C_cluster_4BAE20.hpp"
#include "C_cluster_4AF360.hpp"
#include "ui/C_cluster_49F630.hpp"

// TDropDownPanel — the 0x622744 panel object whose rows are rewritten by the
// 0x4F4Dxx loader. It shares the row geometry offsets with TListPanel but keeps
// a different +0x100/+0x168 layout (pointer and dword).
#include "ui/C_pnl_txt.hpp"
#include "ui/C_cluster_4B8B20.hpp"
#include "ui/S4BD5A0.hpp"
#include "ui/S4BD5E0.hpp"
// TDropDownPanel authoritative class lives in ui/C_vt6258F8.hpp now: its row
// bodies here use the class's fields and matched method signatures.
#include "ui/C_vt6258F8.hpp"
#include "ui/C_pnl_scbr.hpp"

// 0x4B1310 — TDropDownPanel destructor (vtable 0x622744): release the +0xFC/+0x100/
// +0x104/+0xF8 child objects through the member-shaped 4A2120 (passed the field's
// address), then the automatic panel-base dtor 4A03B0. The helper name carries
// the address suffix; the shadow base gives the automatic vptr store + EH frame.
class SdBaseB1310 {
public:
    virtual void Vt_00();
    ~SdBaseB1310();
    char pad_04[0xf8 - 4];
};
class C_vt622744_4B1310 : public SdBaseB1310 {
public:
    void* f8;                     // +0xF8
    void* fc;                     // +0xFC
    void* f100;                   // +0x100
    void* f104;                   // +0x104
    ~C_vt622744_4B1310();
    void Destroy_4A2120_4A2120(void* p);
};

// 0x4B1390 children: text panel (0x1A8, ctor 0x4B9F70), button (0x2D8, ctor
// 0x4B2C00(owner)), list panel (0x1CC, ctor 0x4B5950), scroll bar (0x1C8,
// ctor 0x4B8730).
class T4B1390Txt {
public:
    T4B1390Txt();
    int Setup_4BA310(int a1, void* a2, int a3, int a4, int a5, int a6, int a7,
                     int a8, int a9, int a10, int a11, int a12, int a13,
                     unsigned char a14, int a15, int a16);
    void SetAlign_4BB9E0(int a1, int a2);
    char pad_00[0x1a8];
};
class T4B1390Btn {
public:
    T4B1390Btn(void* owner);
    int Setup_4AF2E0(int a1, void* a2, int a3, int a4, int a5, int a6, int a7,
                     int a8, int a9, int a10);
    char pad_00[0x2d8];
};
class T4B1390Lst {
public:
    T4B1390Lst();
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05(int a1);
    int Setup_4BA390(int a1, void* a2, int a3, int a4, int a5, int a6, int a7,
                     int a8, int a9, int a10, int a11, int a12, int a13,
                     unsigned char a14, int a15, int* a16, int a17);
    void SetInt_4B5A00(int a1);
    void M_4BCE70(int a1);
    void SetScrollbar_4BA530(void* a1, int a2);
    char pad_04[0x1cc - 4];
};
class T4B1390Scb {
public:
    T4B1390Scb();
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05(int a1);
    int Setup_4B88B0(void* a1, void* a2, int a3, int a4, int a5, int a6,
                     char* a7, char* a8, char* a9, char* a10, int a11, int a12,
                     void* a13, int a14, int a15);
    char pad_04[0x1c8 - 4];
};
extern char g_662be0[];

class Td4b1310 {
public:
    void Other_4b1310();
};

// 0x4B1B80 — set the colour scheme: store the mode (+0x14C) and the six
// colour bytes (+0x150..+0x155), then for each child (+0xF8 text, +0x100 list,
// +0x104 scroll bar, +0xFC button) map the mode to the child's own scheme id
// in +0x14C and forward it with the six colours.
class T4B1B80Pnl {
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
    virtual void slot_61();
    virtual void slot_62();
    virtual void slot_63();
    virtual void slot_64();
    virtual void slot_65();
    virtual void slot_66();
    virtual void SetColors_67(int mode, unsigned char c0, unsigned char c1,
                              unsigned char c2, unsigned char c3, unsigned char c4,
                              unsigned char c5);   // +0x10C
};
class T4B1B80Scb {
public:
    void SetColors_4B8C70(int mode, unsigned char c0, unsigned char c1, unsigned char c2,
                          unsigned char c3, unsigned char c4, unsigned char c5);
};

// 0x4B1E60 helpers: the child/parent panel view (slot +0x14 show, +0x18 tab
// links, +0x1C set rect, +0x20 redraw, +0xC4 notify; the 0x47DA00/0x49F620/
// 0x5C07A0/0x5C05A0 x/y/w/h getters; the pnl_lst row-count getters
// 0x4BCE40/0x4BCE50 and its +0x198 border / +0x19C row gap).
class T4B1E60Pnl {
public:
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05(int a1);
    virtual void slot_06(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                         int a8, int a9, void* a10, void* a11, void* a12, void* a13);
    virtual void slot_07(int x, int y, int w, int h);
    virtual void slot_08(int a1);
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
    virtual void slot_49(void* from, int a2, int a3, int a4);
    int GetX_47DA00();
    int GetY_49F620();
    int GetW_5C07A0();
    int GetH_5C05A0();
    int M_4BCE40();
    int GetVisibleLines_4BCE50();
    void SetCurrChild_4A1DD0(void* child);
    void M_4A1E50(int a1, int a2);
    char pad_04[0x40 - 4];
    T4B1E60Pnl* field_40;         // +0x40
    char pad_44[0x6c - 0x44];
    int field_6c;                 // +0x6C
    char pad_70[0x198 - 0x70];
    int field_198;                // +0x198
    int field_19c;                // +0x19C
};

#include "ui/C_cluster_4BD5A0.hpp"

#include "ui/S4BD400.hpp"   // S4BD400 / Tc4BD400

class Tc4BD430 {
public:
    int FindText_4BD430(int a1);
};

// 0x4B6330 — draw (slot +0x30): background (0x4BC360), the visible rows
// (slot +0x114, highlighted when focused/held/+0x1C8 and the row is the
// selection), then a two-pixel separator (colour +0x1C4) under every empty
// row when +0x1C0 is set, the border (0x4BC560) and the selection frame.

// S4BSetBulk: ui/C_pnl_lst.hpp

// S4BGetBulk: ui/C_pnl_lst.hpp

// S4BCE50: ui/C_pnl_lst.hpp

// 0x4BCED0 — select the first line whose text (node +0x00) equals a1 (inline
// strcmp; the +0x104 selection stays when none does), then refresh (0x4BBD30).
extern "C" int __cdecl strcmp(const char* a, const char* b);

// 0x4BCE70 — stdcall forwarder to 0x4BCEB0.
extern int __stdcall sub_4BCEB0(__int16 a1);

#include "ui/C_pnl_lst.hpp"

// 0x51E7F0's 0x1C entry object: the ctor (0x51E7F0) takes (char*, int), the
// accessor (matched 0x51EB90) fills four outputs from the +0x10 entry array at
// index 0, and the destructor (matched 0x51EAE0) releases the +0x0C/+0x08
// buffers.
#include "ui/T51E7F0Entry.hpp"

#include "ui/C_cluster_4B8B20.hpp"
class T4BBDSlot {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual int Vt_05(int a1);   // slot +0x14
};

// 0x4BBAE0 — rebuild the +0x15C entry object. Release the current pointer
// (0x51EAE0 then 0x5F90B0) and zero +0x15C/+0x160/+0x162 when present. Then,
// when a2 is not -1 or a1 is a non-empty string, allocate a 0x1C entry via
// 0x5F8F60, construct it (0x51E7F0(a1,a2)), store it at +0x15C, and fill the
// entry's index-0 rectangle through the matched 0x51EB90 accessor into a
// rect local; +0x160 becomes (l - t + 1) and +0x162 (r - b + 1), the
// accessor writing (t, b, l, r). The four outputs are one 16-byte local
// (struct/array): four separate ints shrink the frame to 0xC and park one of
// them in the dead a2 arg slot, where the original keeps the new'd temp.
// (A batched run once "matched" with separate ints in order c,d,b,a: VC6's cl
// carries state across TUs in one invocation, so re-check single TUs.)
struct R4BBAE0 { int l, t, r, b; };

#undef S16
#undef I32

#include "crt/win32_imports.hpp"

// The +0x40 owner/notify target of a list: slot +0xC4 takes (list, 1, row, 0).
class T4B60B0Owner {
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
    virtual void Vt_48();
    virtual __int16 Vt_49(TListPanel* from, int a2, int row, int a4);  // +0xC4
};

// 0x4B60B0 — move the selected row (+0x104) by the low byte of a1: 1 = set to
// a2 (clamped to 0..+0xFC-1, scrolling the +0x100/+0x102 window into view),
// 2/3 = next/previous row, 4/5 = page down/up, 6/7 = home/end. The scroll
// itself goes through 0x4BBF20 with the same codes; then slot +0x20(1) and,
// when the row changed and is valid, the +0x40 owner's slot +0xC4, whose eax is
// returned on that path; otherwise the new row (`ret 0xc`). Matched with the
// 4/5 store duplicated in both arms and +0x40 read in the condition, not hoisted.
#define Owner40() (((T4B60B0Owner *)this->parent_40))
#undef Owner40

class S4BD7C0 {
public:
    int field_0;
    int field_4;
    int field_8;
    S4BD7C0* Init_4BD7C0(int a, int b, int c);
};

#include "ui/Tc4BD7A0.hpp"

// One 0x28-byte line node of the +0xF8 chain.
struct TLstNode {
    char* text_00;                // +0x00 owned text
    char* text_04;                // +0x04 owned second text
    int value_08;                 // +0x08
    int field_0c;                 // +0x0C
    unsigned char colored_10;     // +0x10 own colours set
    char pad_11[3];
    int color_14;                 // +0x14..+0x20 colours
    int color_18;
    int color_1c;
    int color_20;
    TLstNode* next_24;            // +0x24
};

// sub_4BD400 (VA 0x4BD400) - member: index of the +0xf8 list node whose +8
// dword equals the arg (following +0x24), or -1.

#undef Owner40

// ---- from Source/ui/C_pnl_inp.cpp
#include "C_pnl_inp.hpp"
#include "crt/crt_callees.hpp"

extern unsigned char g_73e355;

#include "ui/T51E7F0Entry.hpp"

#include "ui/S5C07A0.hpp"

// 0x4BA580 — classify a string's first byte: 2 when the 0x61C0D0 predicate
// accepts it, 1 in the 0xA1..0xDF range, otherwise 0.
extern int (__stdcall *g_pfn_61c0d0)(char a1);

#include "ui/C_pnl_inp_views.hpp"   // T4BD6A0Registry / TPnlInpParent49F620

#ifndef MATCHED_NATIVE
// 0x4B4570 — pnl_inp constructor: pnl_txt ctor 0x4B9F70, caret blink time,
// empty text state, then the 0x622A28 vtable word, panel kind 7 and +0x124 = 5.
// The class name carries the address for the ctor symbol.
#endif

// 0x4B4630 — pnl_inp destructor: reinstall the 0x622A28 vtable, free both text
// buffers (+0x1C4/+0x1C8), clear the current-buffer pointer, re-enable the
// mouse (+0x80 = 1), then the pnl_txt dtor 0x4BA100 (shadow base B4B4630).

#include "sim/C_cluster_520720.hpp"
extern char s_10_653700[];                                  // "10"
#include "ui/C_pnl_txt.hpp"
#include "crt/win32_imports.hpp"

#pragma function(memset)

// 0x4BAE80 — slot +0x108: expand the <tag> markup of `text` (0x4BAFB0) into
// the shared 0x73E358 buffer, or a heap buffer of twice the length when that
// would not fit, and hand the result plus its style-run list to slot +0xFC.
extern char g_73E358[];
extern void* __cdecl New_5F8F60_inp(unsigned int n);

// 0x4BAFB0 — tooltip markup expander. Copies `src` into `dst`, replacing
// <cost>, <hp>, <attack>, <range>, <armor>, <piercearmor>, <garrison> with the
// unit/tech values (mode 1: tech costs by id; else the player's object id) and
// turning <b>/<i> into a 12-byte style-run list {pos, style, next}. Returns the
// list head, or 0 when no style run was added.
struct T4BAFB0Run {
    int pos;
    int style;
    T4BAFB0Run* next;
};
struct T4BAFB0Obj {
    char pad_00[4];
    char type_04;
    char pad_05[0x2a - 5];
    short hp_2a;
    char pad_2c[0x30 - 0x2c];
    unsigned char garrison_30;
    char pad_31[0x15c - 0x31];
    short armor_15c;
    short attack_15e;
    float range_160;
    char pad_164[0x16c - 0x164];
    struct { short type; short amount; short flag; } cost_16c[3];
    char pad_17e[0x184 - 0x17e];
    short piercearmor_184;
};
#include "types/sim/T59C600Tech.h"
struct T4BAFB0ObjList {
    char pad_00[0x18];
    short count_18;
    char pad_1a[0x1c - 0x1a];
    T4BAFB0Obj** objs_1c;
};
struct T4BAFB0Master {
    char pad_00[0x54];
    T4BAFB0ObjList** lists_54;
    char pad_58[0x1f4 - 0x58];
    T59C600Tech* techs_1f4;
};
struct T4BAFB0Player {
    char pad_00[0x70];
    int count_70;
    T4BAFB0Obj** objs_74;
    char pad_78[0x102c - 0x78];
    T59C600Tech* techs_102c;
};
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "ui/C_pnl_txt.hpp"
void __cdecl Append_4BAF80(char** out, char* s);   // defined below
extern void __cdecl Append_4BAF80(char** out, char* s);
typedef int (__cdecl *Sprintf1_4BAFB0)(char* dst, const char* fmt, int v);

#pragma intrinsic(memset)

#pragma function(memset)

// Callee owners reached from the +0x40 subobject (duplicated as minimal class
// declarations so the mangled symbols resolve to the matched bodies).
#include "ui/C_cluster_47DA00.hpp"
// 0x49F620 is a linker-folded "return [this+0x10]" body: here it reads the
// parent panel's +0x10 (y) word, not the 0x66EA48 panel system that owns the
// name (TPanelSystem::GetCurrentPanel_49F620). View TPnlInpParent49F620 in
// ui/C_pnl_inp_views.hpp; host/matched_pe_aliases.cpp forwards it to the matched body.

// 0x4BA410 — panel-input update. Seed +0x0C/+0x10/+0x14/+0x18 through
// SetPosSize_4A0630, copy +0x14 into +0x17C (unconditionally: the store sits before
// the +0x14C test). When +0x14C and the +0x148 subobject are set, notify its
// slot +0x14 with 0 and clear +0x184; compute the +0xC and +0x10 deltas
// through the +0x40 subobject when present (else use the raw values), then
// dispatch the +0x148 slot +0x1C with (span, delta10, +0x180, +0x18).
// Afterwards call 0x4BBD30(1). When +0x178 is set, release +0x194 through
// 0x61C098 and clear it; with +0x70 set, copy the +0x24 rect into a local
// (the copy keeps the dead stack store of .r), set .r = +0x90 + +0x178 - 0xA
// clamped to the original .r, and allocate it through 0x61C088 into +0x194.
struct R4BA410 { int l, t, r, b; };

#include "ui/C_cluster_4BAE20.hpp"

// 0x4BA810 — pnl_txt::word_wrap_append (Hook_ name kept for the existing
// callers). Time the whole call into 0x73F35C (0x73F360 accumulates the 0x4BA6E0
// share). Take the +0x20 surface DC (else a screen DC), select the +0x108 font,
// read the metrics (charset 0x80 = DBCS) and, with a2, select the +0x10C/+0x108
// font. Then split a1 into lines no wider than (+0x14C ? +0x17C - +0x180 : +0x14)
// - 10: grow the line char by char until it would not fit or a '\n' ends it
// ('\r' marks the line for the space fix-up); a line that does not fit scans back
// (_mbsdec) to a break point: a space, or with DBCS a 0x4BA580 class boundary.
// Each line is copied into a 0x100 buffer and fed to 0x4BA6E0, then appended
// through 0x4BD000 (a3: indexed by the running counter) or 0x4BCF90. The last
// line goes out unbuffered; restore the font and release the DC.
// WIP: control flow, frame size, stack contents and every call match; VC6 picks
// a rotated register set (orig: s=esi p=edi i=ebx prev=ebp, timeGetTime cached
// in ebx; ours: s=ebp p=esi i=edi prev=ebx) and a different slot order for the
// spilled locals. Declaration order, scoping, for/while, text copies, nested
// early-out and brk/i splitting do not move it.
// timeGetTime now goes through the dllimport prototype: the original caches
// the IAT slot in ebx (mov ebx,[__imp_timeGetTime]; call ebx), ours caches it
// in edi under the same rotation. `?: - 10` gives add -10 vs orig sub 10, but
// the if/else form worsens the allocation (batch 12).
struct T4BA810Metrics {           // TEXTMETRICA (0x38 bytes)
    int l[11];
    unsigned char ch[4];
    unsigned char italic, underlined, struck, pitch, charset;   // charset +0x34
    unsigned char pad[3];
};

extern int g_73F360;
extern int g_73F35C;
#include "globals.hpp"

#define I32(o) (*(int*)((char*)this + o))

// Guest-only for now: the bodies need lifted-only callees (0x4BA6E0, 0x4BCBC0)
// and CRT entries the native link lacks; natively Hook_4BA810 stays the weak
// stub it was, and nothing native calls DrawRow_4BC750.
#ifndef MATCHED_NATIVE

// 0x4BC750 — slot +0x114: draw one row (a3) on DC a1. Fetch the row's text and
// font-run list through 0x4BD4E0 (colours seeded from +0x140/+0x144/+0x134 when
// a4 is set, else +0x138/+0x13C/+0x130) and the second-column text through
// 0x4BD560; return when both are empty. Place the row through 0x4BCBC0 into a
// rect (+5 when +0x124 is neither 0 nor 6), clip to +0x194 when present, then
// draw the first column run by run: each run selects its +0x108 font, is drawn in
// style 0..3 (plain / shadow c1 under c2 / shadow c2 under c1 / two-sided c2
// outline) and advances x by its extent; the tail without a run is drawn whole.
// The second column sits at +0x178 + x, or at its own 0x4BCBC0 rect (a6 = 1) when
// +0x128 is not 7, and is drawn the same way after restoring the +0x8C clip.
// WIP: frame, slot layout, calls and flow match; x and y swap roles (orig: y in
// ebx, x spilled to the a1 slot; ours the reverse) and the prologue keeps this
// in ebx (orig ebp). A single x (no inner copy) fixes the prologue but breaks the
// slot order.
struct T4BC750Run {
    int end_0;                    // +0x00 last character index of the run
    int font_4;                   // +0x04 font table index (+0x108)
    T4BC750Run* next_8;           // +0x08
};
struct R4BC750 { int l, t, r, b; };

// 0x4BD030 — slot +0x118: insert a row. Allocate a 0x28-byte node, copy the
// row text (clipped to the +0x150 width when set, else whole; an empty string
// when null) and the optional second-column text, store a4/a5 at +0x08/+0x0C
// and link it into the +0xF8 chain: as head when empty, by CompareStringA
// order when +0x174 (sorted) is set, else at `index` (0 = head, >= +0xFC =
// tail). Bump the +0xFC row count, refresh through 0x4BBD30 and slot +0x20.
// Returns 0 when an allocation fails (freeing what was taken), else 1.
// The sorted walk restarts from field_f8 (a reload VC6 CSEs) so the loop keeps
// its own null test; the tail/index walks are top-tested `while (1)` loops.
struct T4BD030Node {
    char* text_0;                 // +0x00
    char* text_4;                 // +0x04
    int value_8;                  // +0x08
    int value_c;                  // +0x0C
    unsigned char flag_10;        // +0x10
    char pad_11[0x24 - 0x11];
    T4BD030Node* next_24;         // +0x24
};

#endif  // MATCHED_NATIVE

#undef I32

#undef I32
#pragma function(memset)

// ---- from Source/ui/C_cluster_4BAE20.cpp
#include "C_cluster_4BAE20.hpp"

// 0x4BD260 deliberately returns the residual eax of its last call, so VC6's
// "must return a value" check is disabled for that body.
#pragma warning(disable: 4716)

extern "C" int __stdcall sub_4A2140(int a1, char* a2, int a3);

// Local thiscall alias for the stdcall 0x4A2140 body: the original caller sets
// ecx to this object, so the wrapper keeps that this-edge visible.
void C_cluster_4BAE20::Other_4A2140(int a1, char* a2, int a3)
{
    sub_4A2140(a1, a2, a3);
}

// ---- from Source/ui/C_cluster_4BD5A0.cpp
#include "C_cluster_4BD5A0.hpp"

// 0x4BD560 — walk the +0xF8 node chain for index a1 and return its +0x04 slot
// value; when absent, clear the first byte of the 0x73E354 fallback and return
// its address.
extern char g_73e354[];
struct T4BD560Node {
    int field_00;
    int field_04;                 // +0x04 returned slot
    char pad_08[0x24 - 0x08];
    T4BD560Node* next;            // +0x24
};

// 0x4BD5A0 — sign-extend the word at +0x104 and pass it to 0x4BD5B0.
extern int __stdcall sub_4BD5B0(int a1);
#include "ui/S4BD5A0.hpp"

// 0x4BD5E0 — jump through the vtable slot at +0x120.
struct VT4BD5E0 {
    char pad_00[0x120];
    void (__stdcall *slot_120)();
};
#include "ui/S4BD5E0.hpp"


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

MATCH_FUNC(0x4BA0E0)
TTextPanel* TTextPanel::D_4BA0E0(int flags)
{
    ((Td4ba100*)this)->Other_4ba100();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

MATCH_FUNC(0x4BA100)
C_pnl_txt_4BA100::~C_pnl_txt_4BA100()
{
#ifdef MATCHED_NATIVE
    *(int*)((char*)this + 0) = 0x623318;
#endif
    ((TInputPanel*)this)->ClearLines_4BD5F0();
    if (field_15c != 0)
    {
        delete (TShape*)(long)field_15c;
        field_15c = 0;
    }
    if (field_194 != 0)
    {
        g_61C098((void*)(long)field_194);
        field_194 = 0;
    }
}

#pragma function(strcmp)
// 0x4BA190 — the sixteen-argument sibling of 0x4BA250: same 0x4A0460 seed and
// field stores, then the +0xFC slot with (a16,0) instead of the +0xF4 slot,
// zero arguments for 0x4BB9E0, and 0x4BBAE0(a10,-1).
MATCH_FUNC(0x4BA190)
int TListPanel::Setup16_4BA190(int a1, int a2, int a3, int a4, int a5, int a6, int* a7,
                        int a8, int a9, int a10, int a11, int a12, int a13,
                        int a14, int a15, int a16)
{
    Setup_4A0460(a1, a2, a3, a4, a5, a6, 0);
    bgMode_164 = a11;
    fillColor_168 = (unsigned char)a12;
    field_16c = a13;
    frameColor_170 = (unsigned char)a14;
    field_150 = (short)a15;
    if (a13 != 0)
        bevelType_188 = 1;
    SetTextLines_FC(a16, 0);
    SetFont_4BB990(a7, a8, a9);
    SetAlign_4BB9E0(0, 0);
    SetBackgroundShape_4BBAE0(a10, -1);
    return 1;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4BA250 — seventeen-argument sibling: the +0x4A0460 seed/store block, the
// +0xF4 slot with (a16,a17), 0x4BB990(a7,a8,a9), 0x4BB9E0(3,1) and
// 0x4BBAE0(a10,-1); returns 1 (the caller 0x4BA390 ignores it).
MATCH_FUNC(0x4BA250)
int TListPanel::Setup17_4BA250(int a1, int a2, int a3, int a4, int a5, int a6,
                          int* a7, int a8, int a9, int a10, int a11, int a12,
                          int a13, int a14, int a15, int a16, int a17)
{
    Setup_4A0460(a1, a2, a3, a4, a5, a6, 0);
    bgMode_164 = a11;
    fillColor_168 = (unsigned char)a12;
    field_16c = a13;
    frameColor_170 = (unsigned char)a14;
    field_150 = (short)a15;
    if (a13 != 0)
        bevelType_188 = 1;
    SetTextArray_F4(a16, a17);
    SetFont_4BB990(a7, a8, a9);
    SetAlign_4BB9E0(3, 1);
    SetBackgroundShape_4BBAE0(a10, -1);
    return 1;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4BA310 — sixteen-argument sibling of 0x4BA390: fill a four-int temporary
// with a7 and forward to 0x4BA190.
MATCH_FUNC(0x4BA310)
void TListPanel::SetupColor16_4BA310(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                         int a8, int a9, int a10, int a11, int a12, int a13,
                         int a14, int a15, int a16)
{
    int tmp[4];
    for (int i = 0; i < 4; i++)
        tmp[i] = a7;
    Setup16_4BA190(a1, a2, a3, a4, a5, a6, tmp, a8, a9, a10, a11, a12, a13,
             a14, a15, a16);
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4BA390 — fill a four-int temporary with the seventh argument (a loop:
// the unrolled stores schedule differently), then forward to the thiscall
// 0x4BA250 with the temporary in place of a7 and a8..a17 unchanged.
MATCH_FUNC(0x4BA390)
void TListPanel::SetupColor17_4BA390(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                         int a8, int a9, int a10, int a11, int a12, int a13,
                         int a14, int a15, int a16, int a17)
{
    int tmp[4];
    for (int i = 0; i < 4; i++)
        tmp[i] = a7;
    Setup17_4BA250(a1, a2, a3, a4, a5, a6, tmp, a8, a9, a10, a11, a12, a13,
                a14, a15, a16, a17);
}
#pragma intrinsic(strcmp)

MATCH_FUNC(0x4BA410)
void TInputPanel::SetPosition_4BA410(int a1, int a2, int a3, int a4)
{
    SetPosSize_4A0630(a1, a2, a3, a4);
    *(int*)((char*)this + 0x17c) = this->width_14;
    if (field_14c != 0 && scrollbar_148 != 0)
    {
        scrollbar_148->SetActive_14(0);
        this->field_184 = 0;
        int d0c;
        int d10;
        if (parent_40 != 0)
        {
            d0c = this->x_0c -
                  parent_40->GetX_47DA00();
            d10 = this->y_10 -
                  parent_40->GetY_49F620();
        }
        else
        {
            d0c = this->x_0c;
            d10 = this->y_10;
        }
        int base = *(int*)((char*)this + 0x180);
        scrollbar_148->slot_07(*(int*)((char*)this + 0x17c) - base + d0c, d10, base,
                          this->height_18);
    }
    UpdateScroll_4BBD30(1);
    if (this->array_158[8] != 0)
    {
        if (this->field_194 != 0)
        {
            g_61C098((void*)this->field_194);
            this->field_194 = 0;
        }
        if (this->visible_70 != 0)
        {
            R4BA410 r = *(R4BA410*)((char*)this + 0x24);
            r.r = this->rect_l_90 + this->array_158[8] - 0xa;
            if (r.r > this->clip_rect_24[2])
                r.r = this->clip_rect_24[2];
            this->field_194 = g_61C088(r.l, r.t, r.r, r.b);
        }
    }
}

// 0x4BA530 (pnl_txt) — bind an optional source at +0x148 and its value at +0x14C;
// when the source exists, cache its result at +0x180 and notify slot +0x0C.
MATCH_FUNC(0x4BA530)
void TTextPanel::SetScrollbar_4BA530(S5C07A0* a1, int a2)
{
    scrollbar_148 = a1;
    field_14c = a2;
    if (a1)
    {
        field_180 = a1->Get_5C07A0();
        this->SetPosSize_0C(x_0c, y_10, width_14, height_18);
    }
}

MATCH_FUNC(0x4BA580)
int __stdcall sub_4BA580(unsigned char* a1)
{
    if (a1 != 0)
    {
        if (*a1 != 0)
        {
            if (g_pfn_61c0d0(*a1))
                return 2;
            if (*a1 >= 0xa1 && *a1 <= 0xdf)
                return 1;
        }
    }
    return 0;
}

// 0x4BA5C0 — text splitter over the input buffer. Bump +0xE4, notify the +0x40
// subobject slot 8 with 1, then dispatch slot +0x120. With a null a1 it returns
// when the +0x150 word is zero, else feeds (0x662BE0, 0, 0) to 0x4BCF90; with an
// empty a1 it feeds the same. Otherwise, when +0x12C is clear and +0x124 is not
// 6, it splits a1 on '\n' (mbschr_5FF4EC): each segment is copied into a 0x100
// buffer (strncpy_5FCB40), terminated, and fed to 0x4BCF90(buffer, 0, 0); after the
// last segment it feeds (remainder, 0, a2). When +0x12C is set or +0x124 is 6,
// it word-wraps a1 through Hook_4BA810(a1, a2, 0) and frees a2's +0x08 chain.
MATCH_FUNC(0x4BA5C0)
void TInputPanel::SetTextLines_4BA5C0(char* a1, char* a2)
{
    char buf[0x100];
    this->field_e4 = this->field_e4 + 1;
    if (parent_40 != 0)
        parent_40->SetRedraw_20(1);
    ClearLines_120();
    if (a1 == 0)
    {
        if (*(short*)((char*)this + 0x150) == 0)
            return;
        ((C_cluster_4BAE20*)this)->AddLine_4BCF90(0x662be0, 0, 0);
        return;
    }
    if (*a1 == 0)
    {
        ((C_cluster_4BAE20*)this)->AddLine_4BCF90(0x662be0, 0, 0);
        return;
    }
    if (this->f_12c == 0 &&
        this->f_124 != 6)
    {
        // while (1) + if (!nl) break keeps the top-tested loop with the
        // jmp back; for (;;)/while ((nl = ...)) rotate it into a guarded
        // do-while, and an int n flips the register assignment.
        while (1)
        {
            char* nl = mbschr_5FF4EC(a1, 0xa);
            if (!nl)
                break;
            short n = (short)(nl - a1);
            strncpy_5FCB40(buf, a1, n);
            buf[n] = 0;
            ((C_cluster_4BAE20*)this)->AddLine_4BCF90((int)buf, 0, 0);
            a1 = nl + 1;
        }
        ((C_cluster_4BAE20*)this)->AddLine_4BCF90((int)a1, 0, (int)a2);
        return;
    }
    WordWrapAppend_4BA810(a1, a2, 0);
    while (a2 != 0)
    {
        char* next = *(char**)(a2 + 8);
        free_5F90B0(a2);
        a2 = next;
    }
}

// 0x4BA6E0 — slice the a2 style-run list (T4BAFB0Run) to the n-character line
// at offset: copy the last run at or before offset and every later run that
// starts before offset + n - 1, rebased to the line. Returns the new list.
// WIP (20 diff lines): the two identical "p->pos > offset / else" prev==0
// guards after the scan are merged by VC6 (orig keeps both, else-block inline
// before the copy), and the append loop writes through the new node in eax
// instead of the tail in edi. Tried while/for/do scans, goto/if forms,
// nn/tail->next variants; batch 12: swapped if/else arms, a `start` local
// (ternary or if/else), explicit `goto copy`, else-inline free+return, and
// `if (nn == 0)` / pos-before-tail store orders -- all 23+ diff lines.
// Bucket LAYOUT (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// W3-H: jumps.sh shows no cross-jump merge; ours places the else-arm guard
// after the returns (`jle 0xc7`, `test; jne copy`). The `if (p && pos >
// offset) {..} if (!prev) goto fail;` forms, `offset < pos`, `<=` with arms
// swapped, a `copy:` label and per-arm free+return (38) all compile the same
// or worse; `tail = tail->next` / `if (nn == 0)` keep the eax stores (or
// switch to a &tail->next IV, 29).
// W5-06: the orig is plain if/else layout (`jle else; test; je fail; jmp copy;
// else: test; je fail; copy:`); ours moves the else arm next to fail. Not fixed.
// W8-6: an inline SetRun(tail, q, off) helper for the loop stores: same 20.
WIP_FUNC(0x4BA6E0)
int TInputPanel::SliceStyleRuns_4BA6E0(char* text, char* s, int n, int a2, int offset)
{
    T4BAFB0Run* src = (T4BAFB0Run*)a2;
    if (src != 0)
    {
        int end = n + offset - 1;
        T4BAFB0Run* head = (T4BAFB0Run*)New_5F8F60_inp(0xc);
        if (head != 0)
        {
            T4BAFB0Run* prev = 0;
            T4BAFB0Run* p = src;
            while (p != 0 && p->pos <= offset)
            {
                prev = p;
                p = p->next;
            }
            if (p == 0 && prev == 0)
            {
                free_5F90B0(head);
                head = 0;
            }
            else
            {
                if (p != 0)
                {
                    if (p->pos > offset) { if (prev == 0) goto fail; }
                    else { if (prev == 0) goto fail; }
                }
                T4BAFB0Run* tail = head;
                head->pos = prev->pos - offset;
                head->style = prev->style;
                head->next = 0;
                for (T4BAFB0Run* q = prev->next; q != 0 && q->pos < end; q = q->next)
                {
                    T4BAFB0Run* nn = (T4BAFB0Run*)New_5F8F60_inp(0xc);
                    tail->next = nn;
                    if (tail->next == 0)
                        goto out;
                    tail = nn;
                    tail->pos = q->pos - offset;
                    tail->style = q->style;
                    tail->next = 0;
                }
            }
            return (int)head;
fail:
            free_5F90B0(head);
        }
    }
out:
    return 0;
}

// 0x4BA7C0 — string-table id variant of word_wrap_append (0x4BA810): fetch
// string a1 into a 0x1000-byte stack buffer and append it with a2/a3.
MATCH_FUNC(0x4BA7C0)
int TInputPanel::WordWrapAppendId_4BA7C0(int a1, void* a2, int a3)
{
    char buffer[0x1000];
    Other_4A2140(a1, buffer, 0x1000);
    return WordWrapAppend_4BA810(buffer, a2, a3);
}

#define I32(o) (*(int*)((char*)this + o))
#ifndef MATCHED_NATIVE
#pragma intrinsic(memset)
// Bucket RA-CS (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// W3-H ralog: p web 1/2 (prio 200) is coloured before s (191) and takes esi;
// s then gets ebp. The orig needs s first (s=esi, p=edi): raise s or cut p's
// web-1 weight by ~10 (ebx carries +600 from ownDC's only-ebx term).
// wave 6 2026-12-21 (blk 196 -> 106): the "too long" width sentinel `width + 1` as one named local of the
// measuring block (C5 namesub2.py; any one of the three later sites alone also 106, the first alone 196).
// The j-loop as `while (1) { if (!(j < n)) break; ..}` gives 108 alone and 112 together with it.
// Left: the frame slots of this/hdc and the hdc register (ebx vs ebp), `sub eax,0xa` for the width - 10
// (ours `add eax,-0xa`), and the original caches SelectObject in esi (a dllimport call); a local
// `__declspec(dllimport) SelectObject` for the three calls here gives that but 134.
WIP_FUNC(0x4BA810)
int TInputPanel::WordWrapAppend_4BA810(char* a1, void* a2, int a3)
{
    int t0 = (int)timeGetTime();
    int offset = 0;
    int cnt = 0;
    g_73F360 = 0;
    if (a1 == 0)
    {
        g_73F35C = (int)timeGetTime() - t0;
        return 1;
    }
    if (*a1 == 0)
    {
        g_73F35C = (int)timeGetTime() - t0;
        return 1;
    }
    int width = (I32(0x14c) ? I32(0x17c) - I32(0x180) : I32(0x14)) - 10;
    char ownDC = 0;
    int hdc = ((TDrawArea*)I32(0x20))->GetDC_45FE50("pnl_txt::word_wrap_append");
    if (hdc == 0)
    {
        hdc = (int)g_61C2B0(0);
        if (hdc == 0)
            return 0;
        ownDC = 1;
    }
    int oldFont = g_61C038((void*)hdc, I32(0x108));
    T4BA810Metrics tm;
    g_61C0A0(hdc, &tm);
    int dbcs = tm.charset == 0x80;
    if (a2)
    {
        if (I32(0x1a4))
            g_61C038((void*)hdc, I32(0x10c));
        else
            g_61C038((void*)hdc, I32(0x108));
    }
    char* s = a1;
    int size[2];
    char buf[0x100];
    short n;
    short i;
    int nl;
    int cr;
    int hasCR;
    short len;
    short j;
    char* prev;
    while (1)
    {
        i = 0;
        n = mbslen_5FF6C5(s);
        nl = 0;
        cr = 0;
        hasCR = 0;
        char* p = s;
        if (*s == '\n')
        {
            n = 0;
            nl = 1;
            goto copy;
        }
        {
        int limit = width + 1;
        i = 1;
        len = mbsinc_5FF5E6(s) - s;
        if (len > 0x100)
            size[0] = limit;
        else
            g_61C080(hdc, s, len, size);
        prev = 0;
        while (i <= n && size[0] >= 0 && size[0] < width)
        {
            if (*p == '\n')
                goto found_nl;
            if (*p == '\r')
                hasCR = 1;
            prev = p;
            p = mbsinc_5FF5E6(p);
            i++;
            if (*p == '\n')
                goto found_nl;
            if (*p == '\r')
                hasCR = 1;
            len = mbsinc_5FF5E6(p) - s;
            if (len > 0x100)
                size[0] = limit;
            else
                g_61C080(hdc, s, len, size);
        }
        len = strlen(s);
        if (len > 0x100)
            size[0] = limit;
        else
            g_61C080(hdc, s, len, size);
        if (size[0] >= 0 && size[0] <= width)
            break;
        i = 1;
        p = s;
        j = 1;
        while (j < n)
        {
            len = mbsinc_5FF5E6(p) - s;
            if (len > 0x100)
                size[0] = limit;
            else
                g_61C080(hdc, s, len, size);
            if (size[0] < 0 || size[0] > width)
                break;
            i = j - 1;
            p = mbsinc_5FF5E6(p);
            j++;
        }
        if (j > 1)
        {
            n = j;
            do
            {
                char* next = p;
                p = mbsdec_5FF5FD(s, p);
                n--;
                if (dbcs)
                {
                    int k1 = CharClass_4BA580(p);
                    int k2 = CharClass_4BA580(next);
                    if (k1 == 0)
                    {
                        if (k2 == 0)
                        {
                            if (ismbcspace_5FD716((unsigned char)*p))
                                goto copy;
                        }
                        else if (k2 == 2 || k2 == 1)
                            goto copy;
                    }
                    else if (k1 == 2)
                    {
                        if (k2 == k1 || k2 == 0)
                            goto copy;
                    }
                    else if (k1 == 1)
                    {
                        if (k2 == k1 || k2 == 0)
                            goto copy;
                    }
                }
                else if (ismbcspace_5FD716((unsigned char)*p))
                    goto copy;
            } while (n > 1);
        }
        n = i;
        goto copy;
found_nl:
        nl = 1;
        n = --i;
        if (prev != 0 && *prev == '\r')
        {
            cr = 1;
            n = --i;
        }
        }
copy:
        {
        int k = n;
        memset(buf, 0, sizeof(buf));
        mbsncpy_5FF645(buf, s, k);
        if (hasCR)
            mbscat_5FF710(buf, g_str_x_64DB20);
        if (nl)
            mbscat_5FF710(buf, g_str_x_64DB20);
        if (hasCR)
        {
            char* q = buf;
            if (*q != 0)
            {
                do
                {
                    if (*q == '\r')
                        *q = ' ';
                    q = mbsinc_5FF5E6(q);
                } while (*q != 0);
            }
        }
        int t = (int)timeGetTime();
        int r = SliceStyleRuns_4BA6E0((char*)a1, s, k, (int)a2, offset);
        g_73F360 += (int)timeGetTime() - t;
        if (a3)
        {
            ((C_cluster_4BAE20*)this)->InsertLineText_4BD000(cnt, (int)buf, 0, r);
            cnt++;
        }
        else
            ((C_cluster_4BAE20*)this)->AddLine_4BCF90((int)buf, 0, r);
        s = mbsninc_5FD7A5(s, k);
        offset += k;
        if (cr)
        {
            s = mbsinc_5FF5E6(s);
            offset++;
        }
        if (nl)
        {
            s = mbsinc_5FF5E6(s);
            offset++;
        }
        }
    }
    int t = (int)timeGetTime();
    int r = SliceStyleRuns_4BA6E0((char*)a1, s, n, (int)a2, offset);
    g_73F360 += (int)timeGetTime() - t;
    if (a3)
        ((C_cluster_4BAE20*)this)->InsertLineText_4BD000(cnt, (int)s, 0, r);
    else
        ((C_cluster_4BAE20*)this)->AddLine_4BCF90((int)s, 0, r);
    g_61C038((void*)hdc, oldFont);
    if (ownDC)
        g_61C2B4(0, (void*)hdc);
    else
        ((TDrawArea*)I32(0x20))->ReleaseDC_45FEA0("pnl_txt::word_wrap_append");
    g_73F35C = (int)timeGetTime() - t0;
    return 1;
}
#pragma function(memset)
#endif
#undef I32
#pragma function(memset)

// 0x4BADD0 — build a 0x1000-byte stack buffer, pass it through the 0x4A2140
// capture helper, then hand it to vtable slot 0xFC with the zero mode.
MATCH_FUNC(0x4BADD0)
void TInputPanel::SetTextLinesId_4BADD0(int a1)
{
    char buffer[0x1000];
    Other_4A2140(a1, buffer, 0x1000);
    SetTextLines_FC(buffer, 0);
}

#pragma function(strcmp)
// 0x4BAE20 — panel-list slot +0xF4: drive slot +0x120, then either re-add the
// +0x662BE0 registration when +0x150 is clear or re-add each element of an
// incoming array for the short count.
MATCH_FUNC(0x4BAE20)
void TListPanel::SetTextArray_4BAE20(int* a1, short a2)
{
    ClearLines_120();
    if (a2 == 0)
    {
        if (field_150 != 0)
            AddLine_4BCF90(0x662be0, 0, 0);
        return;
    }
    if (a2 <= 0)
        return;
    while (a2 > 0)
    {
        AddLine_4BCF90(*a1, 0, 0);
        a1++;
        a2--;
    }
}
#pragma intrinsic(strcmp)

MATCH_FUNC(0x4BAE80)
void TInputPanel::SetMarkupText_4BAE80(char* text, int id, int mode)
{
    int len = strlen(text) * 2;
    if (len < 0x1000)
    {
        int runs = ExpandMarkup_4BAFB0(text, g_73E358, id, mode);
        SetTextLines_FC(g_73E358, runs);
        return;
    }
    char* buf = (char*)New_5F8F60_inp(len);
    if (buf != 0)
    {
        int runs = ExpandMarkup_4BAFB0(text, buf, id, mode);
        SetTextLines_FC(buf, runs);
        free_5F90B0(buf);
    }
}

// 0x4BAF10 — string-table id variant of slot +0x108.
MATCH_FUNC(0x4BAF10)
void TInputPanel::SetMarkupTextId_4BAF10(int a1, int a2, int a3)
{
    char buffer[0x1000];
    Other_4A2140(a1, buffer, 0x1000);
    SetMarkupText_108(buffer, a2, a3);
}

MATCH_FUNC(0x4BAF60)
void TInputPanel::SetTextArrayFwd_4BAF60(int a, int b, int c, int d)
{
    (void)c; (void)d;
    SetTextArray_F4(a, b);
}

// 0x4BAF80 — append s at the cursor *out (_mbscat) and advance the cursor by
// its character count (_mbslen / _mbsninc); a null s is ignored.
MATCH_FUNC(0x4BAF80)
void __cdecl Append_4BAF80(char** out, char* s)
{
    if (s)
    {
        mbscat_5FF710(*out, s);
        *out = mbsninc_5FD7A5(*out, mbslen_5FF6C5(s));
    }
}

// WIP: full body, same block structure; remaining diff is register allocation.
// The parse loop walks its own cursor `p` (two defs, so not coalesced with src):
// src's cold entry range then outranks style/this and takes ebp like the
// original (style ebx, this spilled; 573 -> 159). The tech paths are else-arms
// (not `goto parse`), so the first one jumps to the second one's store block
// like the original (-> 156). Left, root cause: VC6 threads `o == 0` (init and
// the two range-fail `o = 0`) straight to the parse code; the original keeps
// o in esi from the init (xor esi,esi) and tests it on every path, so o is a
// long esi range there, which pushes the accumulators to food/wood memory +
// stone/gold ebx/edi and orders the frame slots (obj,this,wood,food,head).
// An opaque o test (out-of-line call) gave 107; no source form that keeps the
// inline test unthreaded was found (ternary, goto-shared `o = 0`, inline
// helper, nested ifs, bool flag, register, copy init, SP3 c2: all threaded).
// The tag-branch cross-jumps (hp/piercearmor tails merge in ours) follow the
// round-robin from there.
// Batch 28: the catalog size (496) stopped at 0x4BB1A0, which is this body's
// tail (now data/not_functions.json; real size 2343 in size_overrides.json), so
// the whole body is compared now: 975 diff lines. Original homes differ from
// the prologue on: tech-path accumulators food/wood/stone/gold = esi/edx/ebx/edi
// (stored to +0x28/+0x24/+0x38/+0x3C), obj-cost loop walks a pointer from
// o+0x16E with a 3-count (food/wood in memory). permute --pragmas: best 794 ("a",on).
// Bucket RA-CS (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// WIP: 139 instructions differ (was 156; permute: swapped wood=0/food=0 init, split reassigned wood into wood_s1/wood_s2 in two loops, pre/post ++ i, field ptr fp1; cleaned/inlined fp1). Left: register/scheduling differences.
// logic-check 2026-12-16: calls 67/65 = codegen: two `sprintf; 0x4BAF80` tails the original keeps inline are cross-jumped in ours (0x4BAF80 25/24, 0x5FCE14 8/7)
WIP_FUNC(0x4BAFB0)
int TInputPanel::ExpandMarkup_4BAFB0(char* src, char* dst, int id, int mode)
{
    char* out;
    short amount[3];
    T4BAFB0Obj* obj;
    short wood;
    short food;
    T4BAFB0Run* head;
    short type[3];
    short stone;
    short gold;
    T4BAFB0Run* cur;
    char tag[0x200];
    char num[0x1000];
    int inTag;
    int style;
    int i;
    int v;

    if (src == 0 || dst == 0)
        return 0;
    obj = 0;
    wood = 0;
    food = 0;
    stone = 0;
    gold = 0;
    T4BAFB0Obj* o = 0;
    T4BAFB0Player* player = (T4BAFB0Player*)g_game_6645c4->CurrentPlayer_41F840();
    if (player == 0)
    {
        if (mode == 1)
        {
            if (g_game_6645c4->world_41C != 0 && ((T4BAFB0Master*)g_game_6645c4->world_41C)->techs_1f4 != 0 &&
                id >= 0 && id < ((T4BAFB0Master*)g_game_6645c4->world_41C)->techs_1f4->count_04)
            {
                ((T4BAFB0Master*)g_game_6645c4->world_41C)->techs_1f4->GetCosts_58FFB4(id, &type[0], &amount[0],
                    &type[1], &amount[1], &type[2], &amount[2]);
                short wood_s2 = wood;
                for (i = 0; i < 3; i++)
                {
                    switch (type[i])
                    {
                    case 0: food += amount[i]; break;
                    case 1: wood_s2 += amount[i]; break;
                    case 2: stone += amount[i]; break;
                    case 3: gold += amount[i]; break;
                    }
                }
                wood = wood_s2;
            }
        }
        else if (g_game_6645c4->world_41C != 0)
        {
            T4BAFB0ObjList* l = *((T4BAFB0Master*)g_game_6645c4->world_41C)->lists_54;
            if (id >= 0 && id < l->count_18)
                o = l->objs_1c[id];
            else
                o = 0;
        }
    }
    else
    {
        if (mode == 1)
        {
            if (player->techs_102c != 0 && id >= 0 && id < player->techs_102c->count_04)
            {
                player->techs_102c->Costs_59088F(id, &type[0], &amount[0], &type[1], &amount[1],
                            &type[2], &amount[2]);
                short wood_s1 = wood;
                for (i = 0; i < 3; i++)
                {
                    switch (type[i])
                    {
                    case 0: food += amount[i]; break;
                    case 1: wood_s1 += amount[i]; break;
                    case 2: stone += amount[i]; break;
                    case 3: gold += amount[i]; break;
                    }
                }
                wood = wood_s1;
            }
        }
        else if (id >= 0 && id < player->count_70)
            o = player->objs_74[id];
        else
            o = 0;
    }
    if (o != 0 && (o->type_04 == 0x46 || o->type_04 == 0x50))
    {
        obj = o;
        for (i = 0; i < 3; i++)
        {
            switch (o->cost_16c[i].type)
            {
            case 0: food += o->cost_16c[i].amount; break;
            case 1: wood += o->cost_16c[i].amount; break;
            case 2: stone += o->cost_16c[i].amount; break;
            case 3: gold += o->cost_16c[i].amount; break;
            }
        }
    }

    for (i = 0; i < 0x80; ++i)
        ((int*)tag)[i] = 0;
    out = dst;
    inTag = 0;
    *out = 0;
    head = (T4BAFB0Run*)New_5F8F60_inp(12);
    if (head == 0)
        return 0;
    style = 0;
    cur = head;
    head->pos = 0;
    head->style = 0;
    head->next = 0;
    char* p = src;
    while (*p != 0)
    {
        if (*p == '<')
        {
            for (i = 0; i < 0x80; i++)
                ((int*)tag)[i] = 0;
            inTag = 1;
        }
        else if (*p == '>')
        {
            if (mbsicmp_5FF828(tag, "cost") == 0)
            {
                bool any;
                Append_4BAF80(&out, GetString_4A2180(0x4ee8));
                any = false;
                if (food > 0)
                {
                    ((Sprintf1_4BAFB0)sub_5FCE14)(num, "%d ", food);
                    Append_4BAF80(&out, num);
                    char* s = GetString_4A2180(0x10cd);
                    if (s != 0)
                        Append_4BAF80(&out, s);
                    any = true;
                }
                if (wood > 0)
                {
                    if (any)
                        Append_4BAF80(&out, ", ");
                    ((Sprintf1_4BAFB0)sub_5FCE14)(num, "%d ", wood);
                    Append_4BAF80(&out, num);
                    char* s = GetString_4A2180(0x10ce);
                    if (s != 0)
                        Append_4BAF80(&out, s);
                    any = true;
                }
                if (stone > 0)
                {
                    if (any)
                        Append_4BAF80(&out, ", ");
                    ((Sprintf1_4BAFB0)sub_5FCE14)(num, "%d ", stone);
                    Append_4BAF80(&out, num);
                    char* s = GetString_4A2180(0x10cf);
                    if (s != 0)
                        Append_4BAF80(&out, s);
                    any = true;
                }
                if (gold > 0)
                {
                    if (any)
                        Append_4BAF80(&out, ", ");
                    ((Sprintf1_4BAFB0)sub_5FCE14)(num, "%d ", gold);
                    Append_4BAF80(&out, num);
                    char* s = GetString_4A2180(0x10d0);
                    if (s != 0)
                        Append_4BAF80(&out, s);
                }
            }
            else if (mbsicmp_5FF828(tag, "hp") == 0)
            {
                if (mode == 0 && obj != 0)
                {
                    char* s = GetString_4A2180(0x4ee9);
                    if (s != 0)
                        Append_4BAF80(&out, s);
                    ((Sprintf1_4BAFB0)sub_5FCE14)(num, "%d", obj->hp_2a);
                    Append_4BAF80(&out, num);
                }
                else
                    Append_4BAF80(&out, "<invalid tag>");
            }
            else if (mbsicmp_5FF828(tag, "attack") == 0)
            {
                if (mode == 0 && obj != 0)
                {
                    char* s = GetString_4A2180(0x4eea);
                    if (s != 0)
                        Append_4BAF80(&out, s);
                    ((Sprintf1_4BAFB0)sub_5FCE14)(num, "%d", obj->attack_15e);
                    Append_4BAF80(&out, num);
                }
                else
                    Append_4BAF80(&out, "<invalid tag>");
            }
            else if (mbsicmp_5FF828(tag, "range") == 0)
            {
                if (mode == 0 && obj != 0)
                {
                    char* s = GetString_4A2180(0x4eeb);
                    if (s != 0)
                        Append_4BAF80(&out, s);
                    ((Sprintf1_4BAFB0)sub_5FCE14)(num, "%d", (int)obj->range_160);
                    Append_4BAF80(&out, num);
                }
                else
                    Append_4BAF80(&out, "<invalid tag>");
            }
            else if (mbsicmp_5FF828(tag, "armor") == 0)
            {
                if (mode == 0 && obj != 0)
                {
                    char* s = GetString_4A2180(0x4eec);
                    if (s != 0)
                        Append_4BAF80(&out, s);
                    ((Sprintf1_4BAFB0)sub_5FCE14)(num, "%d", obj->armor_15c);
                    Append_4BAF80(&out, num);
                }
                else
                    Append_4BAF80(&out, "<invalid tag>");
            }
            else if (mbsicmp_5FF828(tag, "piercearmor") == 0)
            {
                if (mode == 0 && obj != 0)
                {
                    char* s = GetString_4A2180(0x4eed);
                    if (s != 0)
                        Append_4BAF80(&out, s);
                    ((Sprintf1_4BAFB0)sub_5FCE14)(num, "%d", obj->piercearmor_184);
                    Append_4BAF80(&out, num);
                }
                else
                    Append_4BAF80(&out, "<invalid tag>");
            }
            else if (mbsicmp_5FF828(tag, "garrison") == 0)
            {
                if (mode == 0 && obj != 0)
                {
                    char* s = GetString_4A2180(0x4eee);
                    if (s != 0)
                        Append_4BAF80(&out, s);
                    ((Sprintf1_4BAFB0)sub_5FCE14)(num, "%d", obj->garrison_30);
                    Append_4BAF80(&out, num);
                }
                else
                    Append_4BAF80(&out, "<invalid tag>");
            }
            else if (mbsicmp_5FF828(tag, "b") == 0)
            {
                switch (style)
                {
                case 0: style = 1; break;
                case 1: style = 0; break;
                case 2: style = 3; break;
                case 3: style = 2; break;
                }
            addRun:
                cur->next = (T4BAFB0Run*)New_5F8F60_inp(12);
                if (cur->next == 0)
                    return 0;
                cur->next->pos = mbslen_5FF6C5(dst) - 1;
                cur->next->style = style;
                cur->next->next = 0;
                cur = cur->next;
            }
            else if (mbsicmp_5FF828(tag, "i") == 0)
            {
                switch (style)
                {
                case 0: style = 2; break;
                case 1: style = 3; break;
                case 2: style = 0; break;
                case 3: style = 1; break;
                }
                goto addRun;
            }
            else
                Append_4BAF80(&out, "<unknown tag>");
            inTag = 0;
        }
        else if (inTag == 0)
        {
            mbsncat_5FD66E(out, p, 1);
            out = mbsinc_5FF5E6(out);
        }
        else if (inTag == 1)
        {
            if (mbslen_5FF6C5(tag) < 0xfe)
                mbsncat_5FD66E(tag, p, inTag);
        }
        p = mbsinc_5FF5E6(p);
    }
    if (head->next == 0)
    {
        free_5F90B0(head);
        head = 0;
    }
    return (int)head;
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4BB930)
void TTextPanel::SetFontId_4BB930(int index)
{
    int v[4];
    T4BB930Rec* r;
    if (index >= 0)
        r = (T4BB930Rec*)g_game_6645c4->Font_41F6A0(index);
    else
        r = (T4BB930Rec*)g_game_6645c4->Font_41F6A0(10);
    int a = 0, b = 0, c = 0;
    if (r)
    {
        a = r->c0;
        b = r->c1;
        c = r->c2;
    }
    v[0] = a;
    v[1] = a;
    v[2] = a;
    v[3] = a;
    SetFont_4BB990(v, b, c);
}
#endif

// 0x4BB990 — copy four dwords into +0x108, store the +0x118/+0x11C pair,
// then drive 0x4BBD30 and vtable slot 0x20 with the constant one.
MATCH_FUNC(0x4BB990)
void TTextPanel::SetFont_4BB990(int* a1, int a2, int a3)
{
    int i;
    for (i = 0; i < 4; i++)
        (&font_108)[i] = a1[i];   // +0x108..+0x114
    field_118 = a2;
    lineHeight_11c = a3;
    UpdateScroll_4BBD30(1);
    SetRedraw_20(1);
}

// S4BB9E0: ui/C_pnl_txt.hpp
MATCH_FUNC(0x4BB9E0)
void S4BB9E0::SetAlign_4BB9E0(int a1, int a2)
{
    this->field_120 = a1;
    this->field_124 = a2;
    ((VT4BB9E0*)*(void**)this)->slot_20(1);
}

MATCH_FUNC(0x4BBA00)
void S4BBA00::M_4BBA00(int v)
{
    field_128 = v;
    Vat_20(1);
}

MATCH_FUNC(0x4BBA20)
void S4BBA00::M_4BBA20(int v)
{
    field_12c = v;
    Vat_20(1);
}

MATCH_FUNC(0x4BBA40)
void S4BBA00::M_4BBA40(int v)
{
    field_130 = v;
    Vat_20(1);
}

MATCH_FUNC(0x4BBA60)
void S4BBA00::M_4BBA60(int v)
{
    field_134 = v;
    Vat_20(1);
}

MATCH_FUNC(0x4BBA80)
void S4BBA00::SetTextColors_4BBA80(int a1, int a2)
{
    textColor_138 = a1;
    shadowColor_13c = a2;
    ((VT4BBA80*)*(void**)this)->slot_20(1);
}

MATCH_FUNC(0x4BBAA0)
void TTextPanel::M_4BBAA0(int a1, int a2)
{
    this->field_140 = a1;
    this->field_144 = a2;
    ((VT4BBAA0*)*(void**)this)->slot_20(1);
}

MATCH_FUNC(0x4BBAC0)
void S4BBA00::SetBackground_4BBAC0(int a, unsigned char b)
{
    bgMode_164 = a;
    fillColor_168 = b;
}

#pragma function(strcmp)
MATCH_FUNC(0x4BBAE0)
void TListPanel::SetBackgroundShape_4BBAE0(int a1, int a2)
{
    TShape* old = bgShape_15c;
    if (old != 0)
    {
        old->Dtor_51EAE0();
        free_5F90B0(old);
        bgShape_15c = 0;
        bgTileW_160 = 0;
        bgTileH_162 = 0;
    }
    if (a2 != -1 || (a1 != 0 && *(char*)a1 != 0))
    {
        R4BBAE0 rc;
        TShape* entry = new TShape((char*)a1, a2);
        bgShape_15c = entry;
        entry->FrameRect_51EB90(&rc.t, &rc.b, &rc.l, &rc.r, 0);
        bgTileW_160 = (short)(rc.l - rc.t + 1);
        bgTileH_162 = (short)(rc.r - rc.b + 1);
    }
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4BBBD0 — store the +0x16C value, derive the +0x188 bevel flag, store the
// +0x170 byte and ask the +0x20 slot to redraw.
MATCH_FUNC(0x4BBBD0)
void TListPanel::SetFrame_4BBBD0(int a1, unsigned char a2)
{
    field_16c = a1;
    if (a1)
        bevelType_188 = 1;
    else
        bevelType_188 = 0;
    frameColor_170 = a2;
    SetRedraw_20(1);
}
#pragma intrinsic(strcmp)

// 0x4BBC20 — store the first argument at +0x188, the six byte arguments at
// +0x18C/+0x18D/+0x18E/+0x18F/+0x190/+0x191, then select +0x198 from the
// (a1-1) switch: 1 for indices 0/1/4, 2 for 2/5, 3 for 3/6 and 0 otherwise;
// finish by pushing 1 through 0x4BBD30.
MATCH_FUNC(0x4BBC20)
void TInputPanel::SetBevel_4BBC20(int a1, char a2, char a3, char a4, char a5, char a6, char a7)
{
    bevelType_188 = a1;
    bevelColor0_18c = a2;
    bevelColor1_18d = a3;
    bevelColor2_18e = a4;
    bevelColor3_18f = a5;
    bevelColor4_190 = a6;
    bevelColor5_191 = a7;
    switch (a1 - 1)
    {
    case 0:
    case 1:
    case 4:
        borderWidth_198 = 1;
        break;
    case 2:
    case 5:
        borderWidth_198 = 2;
        break;
    case 3:
    case 6:
        borderWidth_198 = 3;
        break;
    default:
        borderWidth_198 = 0;
        break;
    }
    UpdateScroll_4BBD30(1);
}

MATCH_FUNC(0x4BBCE0)
void TInputPanel::SetActive_4BBCE0(int a1)
{
    this->SetActive_4A07A0(a1);
    if (field_14c != 0 && scrollbar_148 != 0) {
        TPanel* sub = scrollbar_148;
        if (active_6c != 0)
            sub->SetActive_14(field_184);
        else
            sub->SetActive_14(0);
    }
}

#pragma function(strcmp)
// 0x4BBD30 — recompute the +0xFE row height and the +0x100/+0x102/+0x104
// visible window from +0x11C, then update the list child at +0x148. The divisor
// is (+0x11C + 2), enlarged by 2*(+0x19C) - 1 when the +0x19C mode is set; when
// +0x11C is zero the height is forced to 1. The height divides
// (+0x18 - 2*+0x198). Clamp height to >=1; clamp +0x100 to <= +0xFC-1, then to
// <= +0xFC - height, then >=0. Set +0x102 = +0x100 + height - 1, clamp to
// [0, +0xFC-1]; clamp +0x104 to [0, +0xFC-1]. With a +0x148 child and v nonzero,
// run 0x4B8C10(child, v6-v7+1, v10). When +0x14C is set: if +0xFC <= +0xFE and
// +0x184 is already set, run 0x4A0630(this,+0xC,+0x10,+0x17C,+0x18) and clear
// +0x184, then when +0x6C is set dispatch child slot +0x14 with 0. If +0xFC >
// +0xFE and +0x184 is clear, run 0x4A0630(this,+0xC,+0x10,+0x17C-+0x180,+0x18),
// set +0x184, and when +0x6C is set dispatch child slot +0x14 with 1. Every exit
// stores +0x14 into +0x154 and returns it. Matching needs: the +0x19C split as
// two full divisions (if/else, not a pre-adjusted divisor), the +0xFC > +0xFE
// branch first, and +0x148 re-read at every use (no cached child local).
MATCH_FUNC(0x4BBD30)
int TListPanel::UpdateScroll_4BBD30(int v)
{
#define S16(o) (*(short*)((char*)this + o))
#define I32(o) (*(int*)((char*)this + o))
    int v3 = I32(0x11c);
    int v4 = v3 + 2;
    I32(0x158) = v4;
    if (v3 == 0)
        S16(0xfe) = 1;
    else
    {
        int v5 = I32(0x19c);
        if (v5 == 0)
            S16(0xfe) = (short)((I32(0x18) - 2 * I32(0x198)) / v4);
        else
            S16(0xfe) = (short)((I32(0x18) - 2 * I32(0x198)) / (v4 + 2 * v5 - 1));
    }
    if (S16(0xfe) < 1)
        S16(0xfe) = 1;
    short v6 = S16(0xfc);
    if (S16(0x100) >= v6)
        S16(0x100) = v6 - 1;
    short v7 = S16(0xfe);
    if (v6 - S16(0x100) < v7)
        S16(0x100) = v6 - v7;
    if (S16(0x100) < 0)
        S16(0x100) = 0;
    short v10 = S16(0x100);
    S16(0x102) = v10 + v7 - 1;
    if (S16(0x102) < 0)
        S16(0x102) = 0;
    if (S16(0x102) >= v6)
        S16(0x102) = v6 - 1;
    if (S16(0x104) < 0)
        S16(0x104) = 0;
    if (S16(0x104) >= v6)
        S16(0x104) = v6 - 1;
    if (I32(0x148))
    {
        if (v != 0)
            ((C_cluster_4B8B20*)I32(0x148))->SetRange_4B8C10(v6 - v7 + 1, v10);
        if (I32(0x14c))
        {
            if (S16(0xfc) > S16(0xfe))
            {
                if (!I32(0x184))
                {
                    SetPosSize_4A0630(I32(0xc), I32(0x10), I32(0x17c) - I32(0x180), I32(0x18));
                    I32(0x184) = 1;
                    if (I32(0x6c))
                        ((T4BBDSlot*)I32(0x148))->Vt_05(1);
                }
            }
            else if (I32(0x184))
            {
                SetPosSize_4A0630(I32(0xc), I32(0x10), I32(0x17c), I32(0x18));
                I32(0x184) = 0;
                if (I32(0x6c))
                    ((T4BBDSlot*)I32(0x148))->Vt_05(0);
            }
        }
    }
    I32(0x154) = I32(0x14);
    return I32(0x154);
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4BBF20 — switch on the low byte of the first argument to adjust the
// +0x100 word (adding/assigning the second short for 0/1, stepping it for 2/3,
// applying the +0xFE-derived deltas for 4/5, zeroing for 6 and clamping to
// +0xFC-1 for 7), then re-sync through 0x4BBD30(a3) and notify slot +0x20.
// The body is followed by the VC6 `lea ecx,[ecx]` (8D 49 00) jump-table
// alignment pad and the 8-entry table at 0x4BBFBC, as in the original.
MATCH_FUNC(0x4BBF20)
void TListPanel::Scroll_4BBF20(int a1, short a2, int a3)
{
    switch (a1 & 0xff)
    {
    case 0:
        topLine_100 += a2;
        break;
    case 1:
        topLine_100 = a2;
        break;
    case 2:
        topLine_100++;
        break;
    case 3:
        topLine_100--;
        break;
    case 4:
        topLine_100 += visibleLines_fe - 1;
        break;
    case 5:
        topLine_100 += 1 - visibleLines_fe;
        break;
    case 6:
        topLine_100 = 0;
        break;
    case 7:
        topLine_100 = lineCount_fc - 1;
        break;
    }
    UpdateScroll_4BBD30(a3);
    SetRedraw_20(1);
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4BBFE0 — slot +0x58 key: Down/Up/PgDn/PgUp scroll through 0x4BBF20(2..5)
// and are passed to the parent's key slot (+0xBC) when it accepts them
// (+0x74); Home/End (6/7) only scroll; other keys are not handled.
MATCH_FUNC(0x4BBFE0)
int TListPanel::Key_4BBFE0(unsigned key, int a5, int alt, int ctrl, int shift)
{
    switch (key) {
    case 0x28:
        Scroll_4BBF20(2, 0, 1);
        break;
    case 0x26:
        Scroll_4BBF20(3, 0, 1);
        break;
    case 0x22:
        Scroll_4BBF20(4, 0, 1);
        break;
    case 0x21:
        Scroll_4BBF20(5, 0, 1);
        break;
    case 0x24:
        Scroll_4BBF20(6, 0, 1);
        return 1;
    case 0x23:
        Scroll_4BBF20(7, 0, 1);
        return 1;
    default:
        return 0;
    }
    if (parent_40 && tab_stop_74)
        parent_40->OwnKey_BC(key, a5, alt, ctrl, shift);
    return 1;
}
#pragma intrinsic(strcmp)

// 0x4BC0B0 — child notify (slot +0xC4): messages from the +0x148 scrollbar
// scroll the view (codes 0..3 step, 4 jumps to id1); else 0x4A1BE0.
MATCH_FUNC(0x4BC0B0)
int TInputPanel::Notify_4BC0B0(TPanel* who, int code, int id1, int id2)
{
    if (scrollbar_148 != 0 && who == scrollbar_148)
    {
        switch (code)
        {
        case 0:
            Scroll_4BBF20(3, 0, 1);
            return 1;
        case 1:
            Scroll_4BBF20(2, 0, 1);
            return 1;
        case 2:
            Scroll_4BBF20(5, 0, 1);
            return 1;
        case 3:
            Scroll_4BBF20(4, 0, 1);
            return 1;
        case 4:
            Scroll_4BBF20(1, id1, 0);
            return 1;
        }
    }
    return Forward_4A1BE0(who, code, id1, id2);
}

// 0x4BC170 — the rows-only draw (called directly from 0x457760): like
// 0x4BC260 without the +0x6C gate, background and 0x4BC560 passes; DC marker
// 0x653860.
MATCH_FUNC(0x4BC170)
void TTextPanel::ForceDraw_4BC170()
{
    int i = 0;
    need_redraw_38 = 0;
    if (render_area_20 == 0)
        return;
    if (visible_70 == 0)
        return;
    BeginDraw_28(i);
    int dc = render_area_20->GetDC_45FE50("pnl_txt::force_draw");
    if (dc != 0)
    {
        g_61C06C(dc, clip_rgn_8c);
        int saved = g_61C038((void*)dc, font_108);
        g_61C074(dc, 1);
        short bx = topLine_100;
        while (bx <= bottomLine_102)
        {
            if ((tab_stop_74 != 0 && have_focus_78 != 0) || mouse_captured_68 != 0)
                DrawRow_114(dc, i, bx, 1);
            else
                DrawRow_114(dc, i, bx, 0);
            bx++;
            i++;
        }
        g_61C038((void*)dc, saved);
        g_61C06C(dc, 0);
        render_area_20->ReleaseDC_45FEA0("pnl_txt::force_draw");
    }
    EndDraw_2C();
}

// 0x4BC260 — slot 12 (pnl_txt::draw). Zero the +0x38 result; return when the
// +0x20 surface, +0x70 or +0x6C gates are clear. Otherwise run slot 10 and the
// +0x4BC360 background, take the surface DC (0x653874 marker), and when the DC
// is valid bind it (+0x8C), save the +0x108 mapping, then iterate the
// +0x100..+0x102 index range: when (+0x74 and +0x78) or +0x68 is set, dispatch
// slot 69 (4BC750) with the DC, row counter and 1, otherwise with 0. Restore the
// DC mapping, unbind, release the DC, then run +0x4BC560 and slot 11.
MATCH_FUNC(0x4BC260)
void TTextPanel::draw_4BC260()
{
    int i = 0;
    need_redraw_38 = 0;
    if (render_area_20 == 0)
        return;
    if (visible_70 == 0)
        return;
    if (active_6c == 0)
        return;
    BeginDraw_28(i);
    DrawBackground_4BC360();
    int dc = render_area_20->GetDC_45FE50("pnl_txt::draw");
    if (dc != 0)
    {
        g_61C06C(dc, clip_rgn_8c);
        int saved = g_61C038((void*)dc, font_108);
        g_61C074(dc, 1);
        short bx = topLine_100;
        while (bx <= bottomLine_102)
        {
            if ((tab_stop_74 != 0 && have_focus_78 != 0) || mouse_captured_68 != 0)
                DrawRow_114(dc, i, bx, 1);
            else
                DrawRow_114(dc, i, bx, 0);
            bx++;
            i++;
        }
        g_61C038((void*)dc, saved);
        g_61C06C(dc, 0);
        render_area_20->ReleaseDC_45FEA0("pnl_txt::draw");
    }
    DrawBorder_4BC560();
    EndDraw_2C();
}

// 0x4BC360 — draw the panel background. With a +0x15C shape: save the draw
// area clip rect, clip to the panel, tile the shape (+0x160/+0x162 tile size)
// across it, restore the clip. Mode +0x164 == 1 fills with +0x168; modes 2/3
// draw nothing; otherwise the parent draws it (bevel types 2..7 via +0x3C, else
// +0x34 when parent +0x84 is clear).
MATCH_FUNC(0x4BC360)
void TTextPanel::DrawBackground_4BC360()
{
    if (bgShape_15c != 0)
    {
        int c0 = render_area_20->ClipLeft;
        int c1 = render_area_20->ClipTop;
        int c2 = render_area_20->ClipRight;
        int c3 = render_area_20->ClipBottom;
        render_area_20->SetClipBounds_460740(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1);
        if (render_area_20->Lock_45FD90("pnl_txt::draw_background", 1))
        {
            short cols;
            short rows;
            if (bgTileW_160 >= width_14)
                cols = 1;
            else
            {
                cols = width_14 / bgTileW_160;
                if (cols * bgTileW_160 < width_14)
                    cols++;
            }
            if (bgTileH_162 >= height_18)
                rows = 1;
            else
            {
                rows = height_18 / bgTileH_162;
                if (rows * bgTileH_162 < height_18)
                    rows++;
            }
            for (short r = 0; r < rows; r++)
                for (short c = 0; c < cols; c++)
                    bgShape_15c->Draw_51EFF0(render_area_20, x_0c + bgTileW_160 * c, y_10 + bgTileH_162 * r, 0, 0);
            render_area_20->Unlock_45FE10("pnl_txt::draw_background");
        }
        render_area_20->ClipLeft = c0;
        render_area_20->ClipTop = c1;
        render_area_20->ClipRight = c2;
        render_area_20->ClipBottom = c3;
    }
    else if (bgMode_164 == 1)
    {
        if (render_area_20->Lock_45FD90("pnl_txt::draw_background2", 1))
        {
            render_area_20->FillRect_461490(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, fillColor_168);
            render_area_20->Unlock_45FE10("pnl_txt::draw_background2");
        }
    }
    else if (bgMode_164 != 2 && bgMode_164 != 3)
    {
        TPanel* p = parent_40;
        if (p != 0)
        {
            if (bevelType_188 >= 2 && bevelType_188 <= 7)
                p->DrawBackground_3C(clip_rect_24);
            else if (p->just_drawn_84 == 0)
                p->DrawBackground_34(clip_rect_24);
        }
    }
}

// 0x4BC560 — draw the panel border. Bevel type +0x188 (0 = none) picks the
// draw-area primitive: 1 frame (+0x170), 2/5 two-colour, 3/6 four-colour and
// 4/7 six-colour bevels from +0x18C..+0x191 (raised = reversed colour order).
// Unlock runs even when Lock fails.
MATCH_FUNC(0x4BC560)
void TTextPanel::DrawBorder_4BC560()
{
    if (bevelType_188 == 0)
        return;
    if (render_area_20->Lock_45FD90("pnl_txt::draw_border", 1))
    {
        switch (bevelType_188)
        {
        case 1:
            render_area_20->FrameRect_461130(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, frameColor_170);
            render_area_20->Unlock_45FE10("pnl_txt::draw_border");
            return;
        case 2:
            render_area_20->Bevel2_461590(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, bevelColor5_191, bevelColor0_18c);
            render_area_20->Unlock_45FE10("pnl_txt::draw_border");
            return;
        case 3:
            render_area_20->Bevel4_461640(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, bevelColor5_191, bevelColor4_190, bevelColor1_18d, bevelColor0_18c);
            render_area_20->Unlock_45FE10("pnl_txt::draw_border");
            return;
        case 4:
            render_area_20->Bevel6_461760(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, bevelColor5_191, bevelColor4_190, bevelColor3_18f, bevelColor2_18e, bevelColor1_18d, bevelColor0_18c);
            break;
        case 5:
            render_area_20->Bevel2_461590(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, bevelColor0_18c, bevelColor5_191);
            render_area_20->Unlock_45FE10("pnl_txt::draw_border");
            return;
        case 6:
            render_area_20->Bevel4_461640(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, bevelColor0_18c, bevelColor1_18d, bevelColor4_190, bevelColor5_191);
            render_area_20->Unlock_45FE10("pnl_txt::draw_border");
            return;
        case 7:
            render_area_20->Bevel6_461760(x_0c, y_10, x_0c + width_14 - 1, y_10 + height_18 - 1, bevelColor0_18c, bevelColor1_18d, bevelColor2_18e, bevelColor3_18f, bevelColor4_190, bevelColor5_191);
            break;
        }
    }
    render_area_20->Unlock_45FE10("pnl_txt::draw_border");
}

#define I32(o) (*(int*)((char*)this + o))
#ifndef MATCHED_NATIVE
// Bucket RA-CS (docs/wip_analysis.md). Scripts/permute.py: no exact form.
// W3-H ralog (277 diff lines): dc esi (452), p ebp (290), cnt edi, x ebx
// (136), `this` split piece ebx (127), y ebp (76): ebx is the "only" choice
// of a dozen low-prio neighbours (+26200), so x/this/y order decides it.
// WIP: 208 instructions differ (was 210; permute: swapped len2/style decls, moved run=0 declaration earlier, pre/post --n, comm swap 0==str2, parens y+1; rejected candidate that moved x2=pt.l before MeasureRow_4BCBC0 (reads stale pt.l), restored order; cleaned y paren). Left: register/scheduling differences.
// big-WIP 2026-12-17 (no change, 208): the original has one x (x0 in the dc home,
// [esp+0x5C]; `simple` in the flag home; y in ebx); single x gives the right slots
// for x but x0 (prio 140) still beats y (131) for ebx: 298, permuter 280. Colour
// pass, not rr (pickwhatif finds no single shift).
// wave 6 2026-12-21 (blk 112 -> 108): the character-skip loop with its exit test at the top of an
// endless `while (1)` (A5 loopx.py; `for (;;)` with the same test stays at 112).
WIP_FUNC(0x4BC750)
void TInputPanel::DrawRow_4BC750(int dc, int a2, short row, unsigned char flag)
{
    int c1;
    int c2;
    short len2 = 0;
    int style;
    int size[2];
    if (flag)
    {
        c1 = I32(0x140);
        c2 = I32(0x144);
        style = I32(0x134);
    }
    else
    {
        c1 = I32(0x138);
        c2 = I32(0x13c);
        style = I32(0x130);
    }
    char* str1;
    T4BC750Run* runs;
    GetLineInfo_4BD4E0(row, &str1, &runs, &c1, &c2, flag);
    char* str2 = GetLineText2_4BD560(row);
    if (str1 == 0 && str2 == 0)
        return;
    if (str2 != 0)
        len2 = strlen(str2);
    R4BC750 pt;
    MeasureRow_4BCBC0(dc, a2, row, &pt, 0, 0);
    int x0 = pt.l;
    if (I32(0x124) != 0 && I32(0x124) != 6)
        x0 += 5;
    int x2 = I32(0x178) + x0;
    int y = pt.t;
    if (I32(0x194) != 0)
        g_61C06C(dc, I32(0x194));
    if (str1 != 0)
    {
        char* p = str1;
        T4BC750Run* run = 0;
        int x = x0;
        int off = 0;
        if (runs != 0)
        {
            g_61C038((void*)dc, I32(0x108 + runs->font_4 * 4));
            run = runs->next_8;
        }
        char simple = 0;
        while (1)
        {
            int n;
            int cnt;
            if (run == 0)
            {
                n = mbslen_5FF6C5(p);
                simple = 1;
                cnt = strlen(p);
            }
            else
            {
                n = run->end_0 - off + 1;
                char* q = p;
                for (int k = n; k != 0; k--)
                    q = mbsinc_5FF5E6(q);
                cnt = q - p + 1;
            }
            switch (style)
            {
            case 0:
                g_61C07C(dc, c1);
                g_61C078(dc, x, y, p, cnt);
                break;
            case 1:
                g_61C07C(dc, c1);
                g_61C078(dc, x - 1, y + 1, p, cnt);
                g_61C07C(dc, c2);
                g_61C078(dc, x, y, p, cnt);
                break;
            case 2:
                g_61C07C(dc, c2);
                g_61C078(dc, x - 1, y + 1, p, cnt);
                g_61C07C(dc, c1);
                g_61C078(dc, x, y, p, cnt);
                break;
            case 3:
                g_61C07C(dc, c2);
                g_61C078(dc, x - 1, y + 1, p, cnt);
                g_61C078(dc, x + 1, y - 1, p, cnt);
                g_61C07C(dc, c1);
                g_61C078(dc, x, y, p, cnt);
                break;
            }
            if (simple)
                break;
            off += n;
            char* start = p;
            while (1)
            {
                if (n == 0)
                    break;
                p = mbsinc_5FF5E6(p);
                --n;
            }
            g_61C080(dc, start, p - start, size);
            x += size[0];
            if (run != 0)
            {
                g_61C038((void*)dc, I32(0x108 + run->font_4 * 4));
                run = run->next_8;
            }
        }
    }
    if (I32(0x128) != 7)
    {
        MeasureRow_4BCBC0(dc, a2, row, &pt, 0, 1);
        x2 = pt.l;
        if (I32(0x128) != 0 && I32(0x128) != 6)
            x2 += 5;
    }
    if (0 == str2)
        return;
    if (I32(0x194) != 0)
        g_61C06C(dc, I32(0x8c));
    switch (style)
    {
    case 0:
        g_61C07C(dc, c1);
        g_61C078(dc, x2, y, str2, len2);
        break;
    case 1:
        g_61C07C(dc, c1);
        g_61C078(dc, x2 - 1, y + 1, str2, len2);
        g_61C07C(dc, c2);
        g_61C078(dc, x2, y, str2, len2);
        break;
    case 2:
        g_61C07C(dc, c2);
        g_61C078(dc, x2 - 1, y + 1, str2, len2);
        g_61C07C(dc, c1);
        g_61C078(dc, x2, y, str2, len2);
        break;
    case 3:
        g_61C07C(dc, c2);
        g_61C078(dc, x2 - 1, y + 1, str2, len2);
        g_61C078(dc, x2 + 1, y - 1, str2, len2);
        g_61C07C(dc, c1);
        g_61C078(dc, x2, y, str2, len2);
        break;
    }
}
#endif
#undef I32

#define I32(o) (*(int*)((char*)this + o))
#ifndef MATCHED_NATIVE
// 0x4BCBC0 — place row `row` (a2 = visible slot index) into the 16-byte rect
// a4. Column 2 (a6) takes the +0x128 alignment and the 0x4BD560 text, column 1
// the +0x124 alignment and the slot +0x11C text (both picked by ternaries:
// an if/else pair schedules the mode load differently). When +0x106 limits the
// width, measure the clipped prefix (copied through 0x5FF645) into *a5 (+5 for
// alignments other than 0/6); the rect width is the whole string's extent.
// x follows the alignment (1 left, 2 right, 5 left with overflow pull-back,
// else centred), y the +0x120 vertical mode (3 top, 4 bottom, else centred on
// the +0xFC row count) with a row pitch of +0x158 (+2*+0x19C-1 when set).
// The unused second _mbslen result is kept as a local (the original calls it).
#pragma intrinsic(memset)
MATCH_FUNC(0x4BCBC0)
void TInputPanel::MeasureRow_4BCBC0(int dc, short a2, short row, void* rect, int a5, int a6)
{
    int mode;
    char* str;
    int w1;
    int w2;
    int x;
    int y;
    int h;
    int size[2];
    char buf[256];
    mode = (char)a6 ? I32(0x128) : I32(0x124);
    str = (char)a6 ? GetLineText2_4BD560(row) : GetLineText_11C(row);
    if (str != 0)
    {
        if (*(short*)((char*)this + 0x106) != 0)
        {
            short n = mbslen_5FF6C5(str);
            if (*(short*)((char*)this + 0x106) > n)
                g_61C080(dc, str, (short)strlen(str), size);
            else
            {
                memset(buf, 0, sizeof(buf));
                mbsncpy_5FF645(buf, str, *(short*)((char*)this + 0x106));
                g_61C080(dc, str, (short)strlen(buf), size);
            }
            w1 = size[0];
        }
        else
            w1 = 0;
        short n2 = mbslen_5FF6C5(str);
        g_61C080(dc, str, (short)strlen(str), size);
        w2 = size[0];
    }
    else
    {
        w1 = 0;
        w2 = 0;
    }
    if (mode != 0 && mode != 6)
        w1 += 5;
    switch (mode)
    {
    case 1:
        x = I32(0x198) + I32(0xc);
        break;
    case 2:
        x = I32(0x14) - I32(0x198) + I32(0xc) - w2 - 7;
        break;
    case 5:
        x = I32(0x198) + I32(0xc);
        if (w1 + 1 >= I32(0x14))
            x += I32(0x14) - w1 - 2;
        break;
    default:
        x = I32(0x14) / 2 - w2 / 2 + I32(0xc);
        break;
    }
    if (I32(0x19c) == 0)
        h = I32(0x158);
    else
        h = I32(0x158) + I32(0x19c) * 2 - 1;
    switch (I32(0x120))
    {
    case 3:
        y = (short)a2 * h + I32(0x198) + I32(0x10) + I32(0x19c);
        break;
    case 4:
        y = I32(0x18) - (field_fc - (short)a2) * h - I32(0x198) + I32(0x10) - I32(0x19c) - 1;
        break;
    default:
        y = (short)a2 * h - field_fc * h / 2 + I32(0x18) / 2 + I32(0x10);
        break;
    }
    R4BC750* r = (R4BC750*)rect;
    r->l = x;
    r->t = y;
    r->r = x + w2 - 1;
    r->b = I32(0x158) + y;
    if (a5)
        *(int*)a5 = w1;
}
#pragma function(memset)
#endif
#undef I32
#pragma function(memset)

MATCH_FUNC(0x4BCE20)
int TInputPanel::LeftDown_4BCE20(int a, int b, int c, int d)
{
    (void)a; (void)b; (void)c; (void)d;
    TPanel* s = parent_40;
    if (s)
        s->Notify_C4(this, 1, 0, 0);
    return 0;
}

MATCH_FUNC(0x4BCE40)
int S4BCE40::GetLineCount_4BCE40()
{
    return *(short*)((char*)this + 0xfc);
}

MATCH_FUNC(0x4BCE50)
int S4BCE50::GetVisibleLines_4BCE50()
{
    return *(short*)((char*)this + 0xfe);
}

// 0x4BCE60 — sign-extended read of the +0x104 row word.
MATCH_FUNC(0x4BCE60)
int TListPanel::GetCurLine_4BCE60()
{
    return curLine_104;
}

#pragma function(strcmp)
MATCH_FUNC(0x4BCE70)
int __stdcall sub_4BCE70(__int16 a1)
{
    return sub_4BCEB0(a1);
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4BCE80 — alternate entry thunk: tail-jump to the 0x4BD490 slot dispatcher.
MATCH_FUNC(0x4BCE80)
int TListPanel::GetCurLineValueThunk_4BCE80()
{
    return GetCurLineValue_4BD490();
}
#pragma intrinsic(strcmp)

// S4BCE90: ui/C_pnl_lst.hpp
MATCH_FUNC(0x4BCE90)
void S4BCE90::Set_4BCE90(unsigned short v)
{
    *(unsigned short*)((char*)this + 0x102) = v;
}

// S4BCEA0: ui/C_pnl_lst.hpp
MATCH_FUNC(0x4BCEA0)
void S4BCEA0::Set_4BCEA0(unsigned short v)
{
    *(unsigned short*)((char*)this + 0x100) = v;
}

MATCH_FUNC(0x4BCEB0)
void TListPanel::SetCurLine_4BCEB0(short v)
{
    curLine_104 = v;
    UpdateScroll_4BBD30(1);
}

#pragma intrinsic(strcmp)
MATCH_FUNC(0x4BCED0)
void TListPanel::SelectByText_4BCED0(int a1)
{
    int sel = curLine_104;
    int i = 0;
    for (int n = lines_f8; n; n = *(int*)(n + 0x24), i++)
    {
        if (strcmp(*(char**)n, (char*)a1) == 0)
        {
            sel = i;
            break;
        }
    }
    curLine_104 = (short)sel;
    UpdateScroll_4BBD30(1);
}
#pragma function(strcmp)
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4BCF50 — find the +0xF8 node whose dword key at +8 equals a2. Each miss
// advances through the +0x24 next link and increments the running index; a null
// link returns -1. A hit stores the index into the +0x104 word via 0x4BCEB0 and
// returns the index. One stack argument (`ret 4`). The natural node walk
// (`for (n = head; n; n = n->next, i++) if (hit) ...`) matches; the earlier
// guard-loop + post-test shape hoisted a2 into edi.
MATCH_FUNC(0x4BCF50)
int TListPanel::FindValueIndex_4BCF50(int a2)
{
    int i = 0;
    for (int n = lines_f8; n; n = *(int*)(n + 0x24), i++)
    {
        if (*(int*)(n + 8) == a2)
        {
            SetCurLine_4BCEB0((short)i);
            return i;
        }
    }
    return -1;
}
#pragma intrinsic(strcmp)

MATCH_FUNC(0x4BCF90)
void C_cluster_4BAE20::AddLine_4BCF90(int a1, int a2, int a3)
{
    InsertLineText_4BD000(lineCount_fc, a1, a2, a3);
}

#pragma function(strcmp)
// 0x4BCFB0 — append a line: slot +0x118 at index +0xFC (the line count).
MATCH_FUNC(0x4BCFB0)
int TListPanel::AppendLine_4BCFB0(int text, int a2, int a3)
{
    return InsertLine_118(lineCount_fc, text, a2, a3, 0);
}
#pragma intrinsic(strcmp)

// 0x4BCFE0 — re-seat the +0xFC row word as the capture id and pass the pair
// through 0x4BD260 with the zero mode.
MATCH_FUNC(0x4BCFE0)
int C_cluster_4BAE20::AppendLineId_4BCFE0(int a1, int a2)
{
    return InsertLineId_4BD260(lineCount_fc, a1, a2, 0);
}

MATCH_FUNC(0x4BD000)
void C_cluster_4BAE20::InsertLineText_4BD000(int a, int b, int c, int d)
{
    InsertLine_118(a, b, 0, c, d);
}

#define I32(o) (*(int*)((char*)this + o))
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4BD030)
int TInputPanel::InsertLine_4BD030(int index, char* text, char* text2, int a4, int a5)
{
    T4BD030Node* node = (T4BD030Node*)calloc_5F8FF0(1, 0x28);
    if (node == 0)
        return 0;
    if (*(short*)&field_150 != 0)
        node->text_0 = (char*)calloc_5F8FF0(*(short*)&field_150 + 1, 1);
    else if (text == 0)
        node->text_0 = (char*)calloc_5F8FF0(1, 1);
    else
        node->text_0 = (char*)calloc_5F8FF0(strlen(text) + 1, 1);
    if (node->text_0 == 0)
    {
        free_5F90B0(node);
        return 0;
    }
    if (text2 != 0)
    {
        node->text_4 = (char*)calloc_5F8FF0(strlen(text2) + 1, 1);
        if (node->text_4 == 0)
        {
            free_5F90B0(node->text_0);
            free_5F90B0(node);
            return 0;
        }
    }
    if (text == 0)
        *node->text_0 = 0;
    else if (*(short*)&field_150 != 0)
    {
        strncpy_5FCB40(node->text_0, text, *(short*)&field_150);
        node->text_0[*(short*)&field_150] = 0;
    }
    else
        strcpy(node->text_0, text);
    if (text2 != 0)
        strcpy(node->text_4, text2);
    node->value_8 = a4;
    node->next_24 = 0;
    node->value_c = a5;
    node->flag_10 = 0;
    T4BD030Node* p = (T4BD030Node*)lines_f8;
    if (p == 0)
        lines_f8 = (T4BD4B0Node*)node;
    else if (I32(0x174) != 0)
    {
        T4BD030Node* prev = 0;
        for (p = (T4BD030Node*)lines_f8; p; prev = p, p = p->next_24)
        {
            if (CompareStringA(0x400, 1, node->text_0, -1, p->text_0, -1) == 1)
            {
                node->next_24 = p;
                if (prev)
                    prev->next_24 = node;
                else
                    lines_f8 = (T4BD4B0Node*)node;
                break;
            }
        }
        if (p == 0)
            prev->next_24 = node;
    }
    else if (index == 0)
    {
        node->next_24 = p;
        lines_f8 = (T4BD4B0Node*)node;
    }
    else if (index >= field_fc)
    {
        while (1)
        {
            T4BD030Node* n = p->next_24;
            if (n == 0)
                break;
            p = n;
        }
        p->next_24 = node;
    }
    else
    {
        int i = 0;
        while (1)
        {
            if (i == index - 1)
                break;
            p = p->next_24;
            i++;
        }
        node->next_24 = p->next_24;
        p->next_24 = node;
    }
    field_fc++;
    UpdateScroll_4BBD30(1);
    SetRedraw_20(1);
    return 1;
}
#endif
#undef I32

// 0x4BD260 — capture a 0x100-byte string for string id a2, then feed that
// buffer to slot +0x118 (via 0x4BD000) under row a1 with the pair a3/a4.
MATCH_FUNC(0x4BD260)
int C_cluster_4BAE20::InsertLineId_4BD260(int a1, int a2, int a3, int a4)
{
    char buffer[0x100];
    Other_4A2140(a2, buffer, 0x100);
    InsertLineText_4BD000(a1, (int)buffer, a3, a4);
}

#pragma function(strcmp)
// 0x4BD2B0 — replace line index: insert the new line there (slot +0x118, with
// the +0x174 bulk flag cleared for the call) and remove the old one now at
// index + 1; the flag is restored either way.
MATCH_FUNC(0x4BD2B0)
int TListPanel::ReplaceLine_4BD2B0(int index, int text, int a3, int a4)
{
    int saved = bulkAdd_174;
    bulkAdd_174 = 0;
    if (InsertLine_118(index, text, a3, a4, 0) == 0)
    {
        bulkAdd_174 = saved;
        return 0;
    }
    RemoveLine_4BD310(index + 1);
    bulkAdd_174 = saved;
    return 1;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4BD310 — unlink and free line index (both texts and the node), shrink
// the +0xFC count, clamp the +0x104 selection, refresh and redraw.
MATCH_FUNC(0x4BD310)
int TListPanel::RemoveLine_4BD310(int index)
{
    TLstNode* n;
    if (index < 0 || index > lineCount_fc - 1)
        return 0;
    if (index == 0)
    {
        n = (TLstNode*)lines_f8;
        lines_f8 = (int)n->next_24;
    }
    else
    {
        TLstNode* p = (TLstNode*)lines_f8;
        int i = 0;
        while (1)
        {
            if (i == index - 1)
                break;
            i++;
            p = p->next_24;
        }
        n = p->next_24;
        p->next_24 = n->next_24;
    }
    if (n == 0)
        return 0;
    if (n->text_00)
        free_5F90B0(n->text_00);
    if (n->text_04)
        free_5F90B0(n->text_04);
    free_5F90B0(n);
    lineCount_fc--;
    if (lineCount_fc == 0)
        curLine_104 = lineCount_fc;
    else if (curLine_104 >= lineCount_fc)
        curLine_104 = lineCount_fc - 1;
    UpdateScroll_4BBD30(1);
    SetRedraw_20(1);
    return 1;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4BD3E0 — -1 when the +0xFC row word is 0, else the signed +0x104 word.
MATCH_FUNC(0x4BD3E0)
int TListPanel::GetSelection_4BD3E0()
{
    if (lineCount_fc == 0)
        return -1;
    return curLine_104;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
MATCH_FUNC(0x4BD400)
int S4BD400::FindValue_4BD400(int v)
{
    char* n = list_f8;
    int i = 0;
    while (n != 0) {
        if (*(int*)(n + 8) == v)
            return i;
        n = *(char**)(n + 0x24);
        i++;
    }
    return -1;
}
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4BD430 — index of the first line whose text equals text, or -1.
#pragma intrinsic(strcmp)
MATCH_FUNC(0x4BD430)
int TListPanel::FindText_4BD430(char* text)
{
    int i = 0;
    for (TLstNode* n = (TLstNode*)lines_f8; n; n = n->next_24, i++)
    {
        if (strcmp(n->text_00, text) == 0)
            return i;
    }
    return -1;
}
#pragma function(strcmp)
#pragma intrinsic(strcmp)

#pragma function(strcmp)
// 0x4BD490 — dispatch the +0x104 row word through virtual slot +0x11C.
MATCH_FUNC(0x4BD490)
int TListPanel::GetCurLineValue_4BD490()
{
    return (int)GetLineText_11C(curLine_104);
}
#pragma intrinsic(strcmp)

MATCH_FUNC(0x4BD4B0)
char* TInputPanel::GetLineText_4BD4B0(int index)
{
    int i = 0;
    for (T4BD4B0Node* node = lines_f8; node; node = node->next_24)
    {
        if (i == index)
            return node->field_0;
        i++;
    }
    g_73e355 = 0;
    return (char*)&g_73e355;
}

// 0x4BD4E0 — walk the +0xF8 indexed node chain to the matching index and copy
// the +0x00/+0x0C results; when the +0x10 flag is set and both optional output
// pointers exist, copy one of the two +0x14/+0x18 or +0x1C/+0x20 pairs.
MATCH_FUNC(0x4BD4E0)
void TInputPanel::GetLineInfo_4BD4E0(int index, void* a2, void* a3, int* a4, int* a5,
                         unsigned char flag)
{
    *(void**)a2 = 0;
    *(void**)a3 = 0;
    int i = 0;
    for (T4BD4B0Node* node = lines_f8; node; node = node->next_24)
    {
        if (i == index)
        {
            *(void**)a2 = node->field_0;
            *(void**)a3 = node->field_c;
            if (node->field_10 != 0 && a4 != 0 && a5 != 0)
            {
                if (flag != 0)
                {
                    *a4 = node->field_1c;
                    *a5 = node->field_20;
                }
                else
                {
                    *a4 = node->field_14;
                    *a5 = node->field_18;
                }
            }
        }
        i++;
    }
}

MATCH_FUNC(0x4BD560)
int C_cluster_4BD5A0::GetLineText2_4BD560(int a1)
{
    int i = 0;
    for (T4BD560Node* n = (*(T4BD560Node **)&list_F8); n; n = n->next, i++)
        if (i == a1)
            return n->field_04;
    g_73e354[0] = 0;
    return (int)g_73e354;
}

MATCH_FUNC(0x4BD5A0)
int S4BD5A0::GetSelectedValue_4BD5A0()
{
    return sub_4BD5B0(*(__int16*)((char*)this + 0x104));
}

MATCH_FUNC(0x4BD5B0)
int C_cluster_4BD5A0::GetLineValue_4BD5B0(int idx)
{
    int i = 0;
    for (N4BD5B0* n = list_F8; n; n = n->next_24) {
        if (i == idx)
            return n->value_8;
        i++;
    }
    return -1;
}
