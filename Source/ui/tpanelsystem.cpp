// tpanelsystem.cpp: TU120 of the original link order (0x49F4E0-0x4A00E0), low confidence; name: inferred: core nv:0x49F630 TPanelSystem.
// Classes: vt:0x621F64 nv:0x49F630 nv:0x49F570
// Assembled by Scripts/tu_move.py from Source/ui/C_cluster_49F630.cpp, Source/ui/C_cluster_49FE60.cpp, Source/ui/C_vt621F64.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_vt621F64.cpp
// Panel system 0x66EA48 (vtable 0x621F64): constructor, list-head allocator,
// palette cache. Class: ui/C_cluster_49F630.hpp.
#include "ptrint.h"
#include "C_cluster_49F630.hpp"
#include "ui/C_vt621F6C.hpp"   // TPanel
#include "crt/crt_callees.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "matched_mem.h"

// Global 0x6645C4 object viewed through its +0x20 dispatch slot (index 8).
class T6645Slot {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void* Vt_08(int a1);
};

extern char g_vt_621F64f;
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "gfx/C_cluster_45DF20.hpp"   // TDrawSystem
extern int (__stdcall *g_iat_GetSysColor_61C378)(int a1);
extern void (__stdcall *g_iat_SystemParametersInfoA_61C2F8)(int a1, int a2, void* a3, int a4);
#include "crt/win32_imports.hpp"

#include "gfx/PaletteEntry.hpp"   // folded: T45F5C0Entry, TPalEntry446840, DAPalEntry, PalEntry422FF0, T4B9BB0Rgb, TPalEntry44, TPalEntry49
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);
extern void* __cdecl sub_4461F0(char* name, int id, int flag);

// ---- from Source/ui/C_cluster_49F630.cpp
#include "C_cluster_49F630.hpp"
#pragma intrinsic(strcmp)

// Registered panel view for 0x49F7C0..0x4A0000 (vtable slots +0x08, +0xD0,
// +0xE0, +0xE4; +0x40 help/tooltip owner, +0x74 flag). The folded accessors
// 0x48F970/0x5BE8D0 (+0x04), 0x47D9F0 (+0x08) and 0x5BFB20 (set +0x08)
// are shared bodies.
struct T49FHelp;
class T49FPanel {
public:
#define V49F(n) virtual void v##n();
    V49F(00) V49F(01) V49F(02) V49F(03) V49F(04) V49F(05) V49F(06) V49F(07)
    virtual void Vt_08(int a1);
    V49F(09) V49F(10) V49F(11) V49F(12) V49F(13) V49F(14) V49F(15) V49F(16)
    V49F(17) V49F(18) V49F(19) V49F(20) V49F(21) V49F(22) V49F(23) V49F(24)
    V49F(25) V49F(26) V49F(27) V49F(28) V49F(29) V49F(30) V49F(31) V49F(32)
    V49F(33) V49F(34) V49F(35) V49F(36) V49F(37) V49F(38) V49F(39) V49F(40)
    V49F(41) V49F(42) V49F(43) V49F(44) V49F(45) V49F(46) V49F(47) V49F(48)
    V49F(49) V49F(50) V49F(51)
    virtual void Vt_52(int a1);   // +0xD0
    V49F(53) V49F(54) V49F(55)
    virtual void Vt_E0();         // +0xE0
    virtual int Vt_E4();          // +0xE4
#undef V49F
    char pad_04[PAD(0x40 - 0x04, 80)];
    T49FHelp* help_40;            // +0x40
    char pad_44[PAD(0x74 - 0x44, 84)];
    int f74;                      // +0x74
    T49FPanel* GetId_48F970();
    void Set_5BE8D0(T49FPanel* p);
    T49FPanel* Get_47D9F0();
    void SetInt_5BFB20(T49FPanel* p);
};
struct T49FHelp {
    char pad_00[PAD(0x3c, 80)];
    PTRINT f3c;                      // +0x3C
};

// 0x49F770 — lookup through 0x49FA50, drop the +0x04 registration, clear the
// +0x08/+0x0C pair, then hand the found slot value and a2 to 0x49FB00.
#include "ui/T4A1CD0_49F770.hpp"

// 0x49F8E0 — refresh the +0x0C mirror from +0x10; when the old mirror is a
// different non-zero object, hand it to the +0x10 object's thiscall setter
// 0x5BFB20 (it stores the value at its own +0x08) first.
class T49F8E0Obj {
public:
    void SetInt_5BFB20(PTRINT v);
};

// 0x49FA50 — walk the +0x14 circular list comparing node names to the given
// string via inline strcmp; a NULL input, an empty list or a list without a
// matching node returns 0, and a matching node is re-checked and returned.
// 0x5BE8D0 is code-folded in the binary: three classes alias that one body.
// These PE-named forwarding methods bind their callers to the matched
// S5BE940::SetIndex_5BE8D0 code instead of a host stub. They live in this TU
// (not the owner) so the gate's per-object suffix lookup stays unambiguous.
#include "sim/S5BE940.hpp"
class T49FB00Obj {
public:
    virtual void Vt_00();
    virtual void Vt_01();
    virtual void Vt_02();
    virtual void Vt_03();
    virtual void Vt_04();
    virtual void Vt_05();
    virtual void Vt_06();
    virtual void Vt_07();
    virtual void Vt_08(int a1);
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
    virtual void Vt_52(int a1);
    void SetIndex_5BE8D0(PTRINT a1); // shared 0x5BE8D0 setter
};

// Folded 0x5BE8D0 setter of +0x04. Under VC6 the bodies only have to stay out of line at
// the call sites (a plain store would be inlined); natively they store the class's own member.
#ifdef MATCHED_NATIVE
void T49F650Key::SetIndex_5BE8D0(PTRINT index) { ((TPanel*)this)->prev_panel_04 = (TPanel*)index; }
void T49FB00Obj::SetIndex_5BE8D0(PTRINT index) { ((TPanel*)this)->prev_panel_04 = (TPanel*)index; }
void TPanelSystem::SetCapturePanel_5BE8D0(PTRINT index) { capturePanel_04 = index; }
T49FPanel* T49FPanel::GetId_48F970() { return (T49FPanel*)((TPanel*)this)->prev_panel_04; }
void T49FPanel::Set_5BE8D0(T49FPanel* p) { ((TPanel*)this)->prev_panel_04 = (TPanel*)p; }
T49FPanel* T49FPanel::Get_47D9F0() { return (T49FPanel*)((TPanel*)this)->prev_modal_08; }
void T49FPanel::SetInt_5BFB20(T49FPanel* p) { ((TPanel*)this)->prev_modal_08 = (TPanel*)p; }
void T49F8E0Obj::SetInt_5BFB20(PTRINT v) { ((TPanel*)this)->prev_modal_08 = (TPanel*)v; }
#else
void T49F650Key::SetIndex_5BE8D0(PTRINT index)
{
    SetIndex_5BE8D0(index);
}
void T49FB00Obj::SetIndex_5BE8D0(PTRINT index)
{
    SetIndex_5BE8D0(index);
}
void TPanelSystem::SetCapturePanel_5BE8D0(PTRINT index)
{
    SetCapturePanel_5BE8D0(index);
}
#endif

// 0x49FF20 — when the +0xACC handle is live, clear it, enumerate into the
// third element of a seven-int local block, then loop transforming the block
// through the two 0x61C2E0/0x61C2DC calls until enumeration stops, and finally
// publish +0xAD0 through 0x61C2F8.
extern int (__stdcall *g_iat_PeekMessageA_61C2E8)(void* a1, int a2, int a3, int a4, int a5);
extern int (__stdcall *g_iat_TranslateMessage_61C2E0)(void* a1);
extern int (__stdcall *g_iat_DispatchMessageA_61C2DC)(void* a1);

// 0x4A0040 — restore the window/text system colours captured at init
// (+0xADC/+0xAE0) when they changed.

class S4A00B0Inner {
public:
    char pad_00[0xf7];
    unsigned char field_f7;
};

#pragma intrinsic(strcmp)

// ---- from Source/ui/C_cluster_49FE60.cpp
// Panel system 0x66EA48 method 0x49FE60 (class: ui/C_cluster_49F630.hpp).
// This TU also carries the 6-byte global function-pointer thunk at 0x5ED9D6
// (no relation to the panel system). The target pointer lives in runtime data
// at 0x61C0A8.
#include "C_cluster_49FE60.hpp"
#include "C_cluster_49F630.hpp"

extern void (*g_pfn_61c0a8)();
extern int __stdcall sub_5ED9D6(PTRINT a1, int a2);   // unresolved callee at 0x5ED9D6

// 0x49F4E0 — vtable constructor clearing the four ten-entry record arrays.
MATCH_FUNC(0x49F4E0)
TPanelSystem* TPanelSystem::Init_49F4E0()
{
    field_ac4 = 1;
    flag_ad4 = 1;
    capturePanel_04 = 0;
    field_08 = 0;
    focusPanel_0c = 0;
    current_10 = 0;
    head_14 = 0;
    count_18 = 0;
    field_1c = 0;
    field_ac0 = 0;
    field_ac8 = 0;
    field_acc = 0;
    field_ad0 = 0;
    sys_colors_saved_ad8 = 0;
    *(void**)this = &g_vt_621F64f;
    for (int i = 0; i < 10; i++) {
        palettes_20[i] = 0;
        palettePaths_48[i * 0x104] = 0;
        paletteRefs_a70[i] = 0;
        paletteIds_a98[i] = 0;
    }
    this->AllocList_49F9F0();
    return this;
}

// 0x49F570 — destructor: drop the registered panels and their nodes, free the
// list head, release every cached palette. The original clears +0xA98 (slot 0)
// on every pass, not the slot's own id.
MATCH_FUNC(0x49F570)
void TPanelSystem::Destroy_49F570()
{
    *(void**)this = &g_vt_621F64f;
    M_4A0040();
    if (head_14 != 0) {
        S49FA50Node* n = head_14->next_8;
        while (n != head_14) {
            n = n->next_8;
            if (n->prev_4->panel_0 != 0)
                n->prev_4->panel_0->Delete_00(1);
            free_5F90B0(n->prev_4);
        }
        free_5F90B0(head_14);
        head_14 = 0;
    }
    for (int i = 0; i < 10; i++) {
        if (palettes_20[i] != 0) {
            DeleteObject((void*)palettes_20[i]);
            palettes_20[i] = 0;
            palettePaths_48[i * 0x104] = 0;
            paletteRefs_a70[i] = 0;
            paletteIds_a98[0] = 0;
        }
    }
    ReleaseHandle_49FE90();
}

MATCH_FUNC(0x49F620)
PTRINT TPanelSystem::GetCurrentPanel_49F620()
{
    return current_10;
}

// 0x49F630 — find the registered panel by name and return the node's key
// pointer as an int, or 0 when the scan misses.
MATCH_FUNC(0x49F630)
TPanel* TPanelSystem::FindPanel_49F630(const char* name)
{
    S49FA50Node* n = FindNode_49FA50(name);
    if (n != 0)
        return (TPanel*)n->panel_0;
    return 0;
}

// 0x49F650 — when the 0x49FA50 name scan misses, allocate a 0x0C-byte node,
// record the key object, register it through 0x5BE8D0(0) and splice it into
// the circular list at +0x14 (previous/next pair around the head) before
// bumping the +0x18 count; then, when the second argument is set, hand the key
// and third argument to 0x49FB00. Returns 0 only when the allocation fails.
MATCH_FUNC(0x49F650)
int TPanelSystem::AddPanel_49F650(T49F650Key* key, int a2, int a3)
{
    const char* name = (const char*)key->Get_4A2060();
    if (FindNode_49FA50(name) == 0)
    {
        S49FA50Node* n = (S49FA50Node*)calloc_5F8FF0(1, sizeof(S49FA50Node));
        if (n == 0)
            return 0;
        n->panel_0 = key;
        key->SetIndex_5BE8D0(0);
        n->prev_4 = head_14->prev_4;
        n->next_8 = head_14;
        head_14->prev_4 = n;
        n->prev_4->next_8 = n;
        count_18 = 1 + count_18;
    }
    if (a2 != 0)
        SwitchPanel_49FB00((PTRINT)key, a3);
    return 1;
}

// 0x49F6E0 — unlink the node registered under the given name and free it,
// keeping the panel. 1 when a node was removed.
MATCH_FUNC(0x49F6E0)
int TPanelSystem::UnlinkPanel_49F6E0(const char* name)
{
    if (name == 0)
        return 0;
    S49FA50Node* node = FindNode_49FA50(name);
    if (node == 0)
        return 0;
    count_18--;
    node->prev_4->next_8 = node->next_8;
    node->next_8->prev_4 = node->prev_4;
    free_5F90B0(node);
    return 1;
}

// 0x49F730 — clear every slot word that still names the given panel:
// +0x10 first, then +0x04/+0x08/+0x0C/+0x1C.
MATCH_FUNC(0x49F730)
void TPanelSystem::ForgetPanel_49F730(PTRINT panel)
{
    if (current_10 == panel)
        current_10 = 0;
    if (capturePanel_04 == panel)
        capturePanel_04 = 0;
    if (field_08 == panel)
        field_08 = 0;
    if (focusPanel_0c == panel)
        focusPanel_0c = 0;
    if (field_1c == panel)
        field_1c = 0;
}

MATCH_FUNC(0x49F770)
int TPanelSystem::SetCurrentPanel_49F770(const char* name, int a2)
{
    S49FA50Node* p = FindNode_49FA50(name);
    if (p)
    {
        if (capturePanel_04)
            ((T4A1CD0_49F770*)capturePanel_04)->Other_4A1CD0();
        focusPanel_0c = 0;
        field_08 = 0;
        SwitchPanel_49FB00((PTRINT)p->panel_0, a2);
        return 1;
    }
    return 0;
}

// 0x49F7C0 — return from the current panel to its capture panel (+0x04 of
// the current one). With a1 the current panel is unregistered and destroyed
// (0x49F960), else it becomes the capture panel's own capture.
MATCH_FUNC(0x49F7C0)
int TPanelSystem::ReturnFromPanel_49F7C0(int a1)
{
    T49FPanel* cur = (T49FPanel*)current_10;
    if (cur) {
        T49FPanel* p = cur->GetId_48F970();
        if (p && p != (cur = (T49FPanel*)current_10)) {
            if (a1 == 0) {
                p->Set_5BE8D0(cur);
            } else {
                if (p->GetId_48F970() == cur)
                    p->Set_5BE8D0(0);
                DestroyPanel_49F960((const char*)((TPanel*)cur)->Get_4A2060());
            }
            current_10 = (PTRINT)p;
            p->Vt_52(1);
            ((T49FPanel*)current_10)->Vt_08(2);
            g_iat_UpdateWindow_61C2CC((void*)g_main_hwnd_664528);
            return 1;
        }
    }
    return 0;
}

// 0x49F850 — set the +0x0C focus panel: hand the old one to the new panel
// (0x5BFB20), drop the old tooltip binding (+0x1C via its help owner's
// 0x4A1DD0), then bind the new panel's help owner or activate it (+0xD0).
MATCH_FUNC(0x49F850)
void TPanelSystem::SetFocusPanel_49F850(PTRINT panel)
{
    T49FPanel* p = (T49FPanel*)panel;
    if (focusPanel_0c && p)
        p->SetInt_5BFB20((T49FPanel*)focusPanel_0c);
    T49FPanel* old = (T49FPanel*)focusPanel_0c;
    if (old == 0) {
        T49FPanel* t = (T49FPanel*)field_1c;
        if (t && t->help_40)
            ((TPanel*)t->help_40)->SetCurrChild_4A1DD0((TPanel*)t);
    } else if (old->f74 == 0 && old->help_40) {
        ((TPanel*)old->help_40)->SetCurrChild_4A1DD0((TPanel*)field_1c);
    }
    field_1c = 0;
    focusPanel_0c = (PTRINT)p;
    if (p && p != (T49FPanel*)current_10) {
        T49FHelp* h = p->help_40;
        if (h) {
            field_1c = h->f3c;
            ((TPanel*)h)->SetCurrChild_4A1DD0((TPanel*)p);
            return;
        }
        field_1c = 0;
        p->Vt_52(1);
    }
}

MATCH_FUNC(0x49F8E0)
void TPanelSystem::RefreshFocus_49F8E0()
{
    if (focusPanel_0c != 0 && focusPanel_0c != current_10)
        ((T49F8E0Obj*)current_10)->SetInt_5BFB20(focusPanel_0c);
    focusPanel_0c = current_10;
}

// 0x49F910 — focus the +0x0C panel's child (+0x08): activate it (+0xD0)
// and make it the capture (+0x04), +0x08 and +0x0C panel.
MATCH_FUNC(0x49F910)
int TPanelSystem::FocusChild_49F910()
{
    if (focusPanel_0c == 0)
        return 0;
    T49FPanel* p = ((T49FPanel*)focusPanel_0c)->Get_47D9F0();
    if (p == 0)
        return 0;
    p->Vt_52(1);
    ((T49FPanel*)this)->Set_5BE8D0(p);
    ((T49FPanel*)this)->SetInt_5BFB20(p);
    focusPanel_0c = (PTRINT)p;
    return 1;
}

// 0x49F960 — unlink the node registered under the given name, run the panel's
// deleting destructor and free the node. 1 when a node was removed.
MATCH_FUNC(0x49F960)
int TPanelSystem::DestroyPanel_49F960(const char* name)
{
    if (name == 0)
        return 0;
    S49FA50Node* node = FindNode_49FA50(name);
    if (node == 0)
        return 0;
    count_18--;
    node->prev_4->next_8 = node->next_8;
    node->next_8->prev_4 = node->prev_4;
    if (node->panel_0)
        node->panel_0->Delete_00(1);
    free_5F90B0(node);
    return 1;
}

// 0x49F9C0 — 1 when the key's +0x1C name is present in the +0x14 list, 0 for
// a null key or a missed lookup.
MATCH_FUNC(0x49F9C0)
int TPanelSystem::HasPanel_49F9C0(T49F650Key* key)
{
    if (key != 0)
    {
        const char* name = (const char*)key->Get_4A2060();
        if (FindNode_49FA50(name) != 0)
            return 1;
    }
    return 0;
}

// 0x49F9F0 — allocate the +0x14 pool and the two +0xADC/+0xAE0 node pools.
MATCH_FUNC(0x49F9F0)
int TPanelSystem::AllocList_49F9F0()
{
    head_14 = (S49FA50Node*)calloc_5F8FF0(1, sizeof(S49FA50Node));
    if (!head_14)
        return 0;
    head_14->panel_0 = 0;
    int (__stdcall *fn)(int) = g_iat_GetSysColor_61C378;
    head_14->prev_4 = head_14;
    head_14->next_8 = head_14;
    sys_color_5_adc = fn(5);
    sys_color_8_ae0 = fn(8);
    sys_colors_saved_ad8 = 1;
    return 1;
}

MATCH_FUNC(0x49FA50)
S49FA50Node* TPanelSystem::FindNode_49FA50(const char* name)
{
    if (name == 0)
        return 0;
    S49FA50Node* n = head_14->next_8;
    while (n != head_14)
    {
        if (strcmp((char*)n->panel_0->Get_4A2060(), name) == 0)
            break;
        n = n->next_8;
    }
    if (n != head_14 &&
        strcmp((char*)n->panel_0->Get_4A2060(), name) == 0)
        return n;
    return 0;
}

#pragma function(strcmp)
MATCH_FUNC(0x49FB00)
void TPanelSystem::SwitchPanel_49FB00(PTRINT panel, int a2)
{
    T49FB00Obj* obj = (T49FB00Obj*)panel;
    obj->SetIndex_5BE8D0(current_10);
    if (current_10)
        ((T49FB00Obj*)current_10)->Vt_52(0);
    current_10 = (PTRINT)obj;
    obj->Vt_52(1);
    ((T49FB00Obj*)current_10)->Vt_08(2);
    g_iat_UpdateWindow_61C2CC((void*)g_main_hwnd_664528);
    if (a2)
        RefreshFocus_49F8E0();
}

#pragma intrinsic(strcmp)
// 0x49FB60 — palette cache lookup/load. Normalise `name` ("%s.pal" when it
// has no extension, then lower-cased), return the cached HPALETTE of a slot
// whose id (when id != -1) or name matches and bump its +0xA70 count. Else
// load it through 0x4461F0 into the first free slot of ten; when the app
// record's +0x3D option == 2, copy entries 1..9 and 246..254 from an unpatched
// load of the same palette. part[] is 10 entries: the original frame has the
// extra 4 bytes. Matches only after other functions in this TU (VC6 file state).
MATCH_FUNC(0x49FB60)
PTRINT TPanelSystem::GetPalette_49FB60(char* name, int id, int flag)
{
    PaletteEntry part[10];
    char path[260];
    PaletteEntry entries[256];
    if (name != 0) {
        if (strchr_5FEE50(name, '.') == 0)
            sub_5FCE14(path, g_str_s_pal_653518, name);
        else
            strcpy(path, name);
        strupr_608887(path);
    } else {
        path[0] = 0;
    }
    int slot = -1;
    int i;
    for (i = 0; i < 10; i++) {
        if (palettes_20[i] != 0) {
            if ((id != -1 && paletteIds_a98[i] == id) || strcmp(&palettePaths_48[i * 0x104], path) == 0) {
                paletteRefs_a70[i]++;
                return palettes_20[i];
            }
        } else if (slot == -1) {
            slot = i;
        }
    }
    if (slot == -1)
        return 0;
    palettes_20[slot] = (PTRINT)sub_4461F0(path, id, flag);
    if (palettes_20[slot] == 0)
        return 0;
    TDrawSystem* draw = g_game_6645c4->drawSystem_68;
    if (draw != 0 && draw->screen_mode_3d == 2) {
        void* tmp = sub_4461F0(path, id, 0);
        if (tmp != 0) {
            GetPaletteEntries(tmp, 0, 0x100, entries);
            for (i = 0; i < 9; i++) {
                part[i].peRed = entries[i + 1].peRed;
                part[i].peGreen = entries[i + 1].peGreen;
                part[i].peBlue = entries[i + 1].peBlue;
                part[i].peFlags = 0;
            }
            SetPaletteEntries((void*)palettes_20[slot], 1, 9, part);
            for (i = 0; i < 9; i++) {
                part[i].peRed = entries[i + 0xf6].peRed;
                part[i].peGreen = entries[i + 0xf6].peGreen;
                part[i].peBlue = entries[i + 0xf6].peBlue;
                part[i].peFlags = 0;
            }
            SetPaletteEntries((void*)palettes_20[slot], 0xf6, 9, part);
            DeleteObject(tmp);
        }
    }
    paletteRefs_a70[slot]++;
    strcpy(&palettePaths_48[slot * 0x104], path);
    paletteIds_a98[slot] = id;
    return palettes_20[slot];
}

// 0x49FE00 — drop one reference from the indexed +0x20/+0xA70 record pair.
MATCH_FUNC(0x49FE00)
void TPanelSystem::ReleasePalette_49FE00(PTRINT a1)
{
    for (int i = 0; i < 10; i++) {
        if (palettes_20[i] == a1) {
            if (--paletteRefs_a70[i] == 0) {
                g_iat_DeleteObject_61C098((void*)palettes_20[i]);
                palettes_20[i] = 0;
                palettePaths_48[i * 0x104] = 0;
            }
            return;
        }
    }
}

MATCH_FUNC(0x49FE60)
void TPanelSystem::M_49FE60()
{
    if (field_ac4 != 0) {
        field_ac0 = sub_5ED9D6(g_main_hwnd_664528, 0);
        field_ac4 = 0;
    }
}

// 0x49FE90 — give the +0xAC0 handle back through 0x5ED9D6 when held.
MATCH_FUNC(0x49FE90)
void TPanelSystem::ReleaseHandle_49FE90()
{
    if (field_ac0 != 0 && field_ac4 == 0) {
        sub_5ED9D6(g_main_hwnd_664528, field_ac0);
        field_ac0 = 0;
        field_ac4 = 1;
    }
}

// 0x49FED0 — lazy load of the 0x64 record from the global 0x6645C4 object.
MATCH_FUNC(0x49FED0)
void TPanelSystem::M_49FED0()
{
    if (field_acc != 0)
        return;
    void* r = (((T6645Slot*)ADDR(g_game_6645c4)))->Vt_08(0x64);
    if (r != 0 && *(char*)r == '1') {
        g_iat_SystemParametersInfoA_61C2F8(0x6e, 0, &field_ad0, 0);
        field_acc = 1;
    }
}

#pragma function(strcmp)
MATCH_FUNC(0x49FF20)
void TPanelSystem::M_49FF20()
{
    if (field_acc == 0)
        return;
    int local[7];
    int (__stdcall *pEnum)(void*, int, int, int, int) = g_iat_PeekMessageA_61C2E8;
    field_acc = 0;
    if (pEnum(&local[0], 0, 0, 0, 1) != 0)
    {
        int (__stdcall *pE0)(void*) = g_iat_TranslateMessage_61C2E0;
        int (__stdcall *pDC)(void*) = g_iat_DispatchMessageA_61C2DC;
        do
        {
            pE0(&local[0]);
            pDC(&local[0]);
        } while (pEnum(&local[0], 0, 0, 0, 1) != 0);
    }
    g_iat_SystemParametersInfoA_61C2F8(0x6f, field_ad0, 0, 0);
}

MATCH_FUNC(0x49FFA0)
int TPanelSystem::Get_49FFA0()
{
    return flag_ad4;
}

MATCH_FUNC(0x49FFB0)
void TPanelSystem::Set_49FFB0()
{
    flag_ad4 = 1;
}

MATCH_FUNC(0x49FFC0)
void TPanelSystem::Clear_49FFC0()
{
    flag_ad4 = 0;
}

// 0x49FFD0 — vtable slot +0x00: broadcast panel slot +0xE0 over the list.
MATCH_FUNC(0x49FFD0)
void TPanelSystem::Slot00_49FFD0()
{
    for (S49FA50Node* n = head_14->next_8; n != 0 && n != head_14; n = n->next_8) {
        if (n->panel_0)
            ((T49FPanel*)n->panel_0)->Vt_E0();
    }
}

// 0x4A0000 — vtable slot +0x04: 1 unless some panel's slot +0xE4 says 0.
MATCH_FUNC(0x4A0000)
int TPanelSystem::Slot01_4A0000()
{
    int r = 1;
    for (S49FA50Node* n = head_14->next_8; n != 0 && n != head_14; n = n->next_8) {
        if (n->panel_0 && !((T49FPanel*)n->panel_0)->Vt_E4())
            r = 0;
    }
    return r;
}

MATCH_FUNC(0x4A0040)
void TPanelSystem::M_4A0040()
{
    if (sys_colors_saved_ad8) {
        if (GetSysColor(5) != (unsigned long)sys_color_5_adc || GetSysColor(8) != (unsigned long)sys_color_8_ae0) {
            int elems[2];
            unsigned long vals[2];
            vals[0] = sys_color_5_adc;
            elems[0] = 5;
            elems[1] = 8;
            vals[1] = sys_color_8_ae0;
            SetSysColors(2, elems, vals);
        }
    }
}

MATCH_FUNC(0x4A00B0)
void TPanelSystem::Mark_4A00B0()
{
    S49FA50Node* n = head_14->next_8;
    while (n != head_14) {
        S4A00B0Inner* q = (S4A00B0Inner*)n->panel_0;
        if (q != 0)
            q->field_f7 = 1;
        n = n->next_8;
    }
}
