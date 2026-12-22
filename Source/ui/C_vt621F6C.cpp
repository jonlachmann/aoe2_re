#include "C_vt621F6C.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "matched_mem.h"
#include "C_cluster_49F630.hpp"
#include "C_cluster_4A3BB0.hpp"
#include "ui/S4AGetBulk.hpp"
#include "ui/S4ASetBulk.hpp"

// 0x4A0250 — panel base deleting dtor: dtor 0x4A03B0, free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);

// 0x4A03B0 — panel base destructor body. Reinstall the 0x621F6C vtable word,
// release mouse capture (0x4A1CD0), drop the panel from the panel system
// (unlink its named node when registered, then clear the slots naming it),
// unlink and free its node in the parent chain, delete the clip region, ask
// the parent for a full redraw and free the name. No members with dtors, so
// no EH frame; the raw vtable store keeps the native layout (see 0x4A2C00).
extern "C" __declspec(dllimport) int __stdcall DeleteObject(void* h);
extern void __cdecl sub_5F90B0(void* p);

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
extern "C" __declspec(dllimport) void* __stdcall LoadCursorA(void* inst, const char* name);

// pnl_txt setter view (bodies 0x4BBA00..0x4BBAC0 in ui/C_pnl_txt.cpp), kept
// here for 0x4A66F0.
#include "ui/C_pnl_txt.hpp"

// 0x4A6730 — slot +0x154: create the 0x27C-byte TRIBE screen (TRIBE_Panel_Timeline)
// on `parent`'s draw area with four colour records from the game object
// (index 13 when negative), then enter it through 0x5B0530. A failed
// allocation/setup flags this panel's +0xDC.
#include "sim/C_vt62C064.hpp"
#include "gfx/C_cluster_45DF20.hpp"
