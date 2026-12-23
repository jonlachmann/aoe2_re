// TPanelSystem — the panel system (single global instance at 0x66EA48,
// vtable 0x621F64), methods 0x49F4E0..0x4A00B0. Constructor 0x49F4E0 (run by
// the static initialiser 0x49F4A0/0x49F4B0), destructor 0x49F570 (registered
// with atexit through 0x49F4C0/0x49F4D0). Size 0xAE4.
//
// Former per-TU views, all the same object (every caller passes 0x66EA48):
// S49F620 / S49F620Global / S49F620Sink, C_vt621F64, S49F770, S49FF20,
// C_cluster_49FE60, T49FB60, C_global_66EA48, S422420Global, T426740Msg,
// T5E5CF0ChatOwner, SGPanelSys, T4B3950Screens, T49F4E0, T49F570, E5DF_Ui,
// T66EA48_421EC0, S49GetBulk.
//
// +0x04..+0x1C are panel slots (0x49F730 clears the ones naming a removed
// panel); +0x14 heads the circular list of registered panels (0x49F650 inserts
// a 0x0C-byte node after a name lookup misses, 0x49FA50 walks it by name,
// 0x49F960 unlinks and destroys one). +0x20..+0xAC0 is a ten-slot palette
// cache (0x49FB60 load/lookup, 0x49FE00 release).
//
// Virtual slots (vtable 0x621F64, two entries; never called through the
// vtable by matched code): +0x00 0x49FFD0 (broadcast panel slot +0xE0),
// +0x04 0x4A0000 (AND of panel slot +0xE4 over the list). They are declared
// as plain methods: a C++ vptr would shift every field by 4 bytes in the
// 64-bit native build, which addresses the guest object at 0x66EA48 with the
// 32-bit layout. field_00 holds the vtable pointer (0x49F4E0 stores it).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

// A registered panel: deleting destructor in slot 0, name pointer at +0x1C
// (read through the 0x4A2060 accessor).
class T49F650Key {
public:
    virtual void Delete_00(int flags);  // slot +0x00 scalar deleting destructor
    PTRINT Get_4A2060();             // unresolved accessor at 0x4A2060 (+0x1C name)
    void SetIndex_5BE8D0(PTRINT v);  // unresolved owner setter at 0x5BE8D0
};

// Circular doubly-linked node: key at +0x00, previous at +0x04, next at +0x08.
struct S49FA50Node {
    T49F650Key* panel_0;          // +0x00 registered panel
    S49FA50Node* prev_4;         // +0x04 previous node
    S49FA50Node* next_8;         // +0x08 next node
};

// was C_cluster_49F630
class TPanelSystem {
public:
    PTRINT field_00;                 // +0x00 vtable 0x621F64 (see above)
    PTRINT capturePanel_04;                 // +0x04 mouse-capture panel (0x48F970 get, 0x5BE8D0 set)
    PTRINT field_08;                 // +0x08 panel slot (0x47D9F0 get)
    PTRINT focusPanel_0c;                 // +0x0C panel slot (0x47DA00 get; 0x49F8E0 mirror of +0x10)
    PTRINT current_10;               // +0x10 current panel (0x49F620 accessor)
    S49FA50Node* head_14;         // +0x14 circular list sentinel head (0x49F9F0)
    int count_18;                 // +0x18 node count
    PTRINT field_1c;                 // +0x1C panel slot (cleared by 0x49F730)
    PTRINT palettes_20[10];             // +0x20 palette cache: HPALETTE per slot
    char palettePaths_48[10 * 0x104];    // +0x48 palette cache: path per slot (0x104 each)
    int paletteRefs_a70[10];            // +0xA70 palette cache: reference count
    int paletteIds_a98[10];            // +0xA98 palette cache: resource id
    int field_ac0;                // +0xAC0 0x5ED9D6 result saved by 0x49FE60
    int field_ac4;                // +0xAC4 1 while +0xAC0 is not held (ctor sets 1)
    int field_ac8;                // +0xAC8
    int field_acc;                // +0xACC set by 0x49FED0, cleared by 0x49FF20
    int field_ad0;                // +0xAD0 value published through 0x61C2F8
    int flag_ad4;                // +0xAD4 flag (0x49FFA0 get, 0x49FFB0/0x49FFC0 set/clear)
    int sys_colors_saved_ad8;                // +0xAD8 1 once 0x49F9F0 captured +0xADC/+0xAE0
    int sys_color_5_adc;                // +0xADC 0x61C378(5) at init
    int sys_color_8_ae0;                // +0xAE0 0x61C378(8) at init
                                  // sizeof == 0xAE4

    // vtable 0x621F64 slots (non-virtual here, see above).
    void Slot00_49FFD0();             // 0x49FFD0 (lifted only)
    int Slot01_4A0000();              // 0x4A0000 (lifted only)

    TPanelSystem* Init_49F4E0();  // 0x49F4E0 constructor
    void Destroy_49F570();            // 0x49F570 destructor (lifted only)
    PTRINT GetCurrentPanel_49F620();                 // 0x49F620 returns current_10
    class TPanel* FindPanel_49F630(const char* name);   // 0x49F630 find registered panel by name
    int AddPanel_49F650(T49F650Key* key, int a2, int a3);
    int UnlinkPanel_49F6E0(const char* name);   // 0x49F6E0 unlink named node, keep panel (lifted only)
    void ForgetPanel_49F730(PTRINT panel);         // 0x49F730 forget a panel in the slots
    int SetCurrentPanel_49F770(const char* name, int a2); // 0x49F770 activate panel by name
    int ReturnFromPanel_49F7C0(int a1);             // 0x49F7C0 return to the capture panel (lifted only)
    void SetFocusPanel_49F850(PTRINT panel);         // 0x49F850 set the +0x0C panel (lifted only)
    void RefreshFocus_49F8E0();                  // 0x49F8E0 refresh the +0x0C mirror
    int FocusChild_49F910();                   // 0x49F910 (lifted only; +0x0C panel's +0x08)
    int DestroyPanel_49F960(const char* name);   // 0x49F960 unlink + destroy named node
    int HasPanel_49F9C0(T49F650Key* key);    // 0x49F9C0 named-node presence check
    int AllocList_49F9F0();                   // 0x49F9F0 allocate the list head
    S49FA50Node* FindNode_49FA50(const char* name); // 0x49FA50 node lookup by name
    void SwitchPanel_49FB00(PTRINT panel, int a2); // 0x49FB00 switch the current panel
    PTRINT GetPalette_49FB60(char* name, int id, int flag); // 0x49FB60 HPALETTE
    void ReleasePalette_49FE00(PTRINT palette);       // 0x49FE00 release a cached palette
    void M_49FE60();                  // 0x49FE60
    void ReleaseHandle_49FE90();                  // 0x49FE90 (lifted only)
    void M_49FED0();                  // 0x49FED0
    void M_49FF20();                  // 0x49FF20
    int Get_49FFA0();                 // 0x49FFA0 returns field_ad4
    void Set_49FFB0();                // 0x49FFB0 field_ad4 = 1
    void Clear_49FFC0();              // 0x49FFC0 field_ad4 = 0
    void M_4A0040();                  // 0x4A0040 (lifted only)
    void Mark_4A00B0();               // 0x4A00B0 flag every registered panel

    // Linker-folded accessors (one body shared with other classes; native
    // forwarding aliases in host/matched_pe_aliases.cpp and
    // ui/C_cluster_49F630.cpp).
    PTRINT GetCapturePanel_48F970();                 // 0x48F970 returns capturePanel_04
    void SetCapturePanel_5BE8D0(PTRINT panel);       // 0x5BE8D0 capturePanel_04 = panel
    PTRINT Get_47D9F0();                 // 0x47D9F0 returns field_08
    PTRINT GetFocusPanel_47DA00();                 // 0x47DA00 returns focusPanel_0c
};

// The one instance (0x66EA48).
extern TPanelSystem g_panel_system_66ea48;
