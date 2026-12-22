// Panel system 0x66EA48 (vtable 0x621F64): constructor, list-head allocator,
// palette cache. Class: ui/C_cluster_49F630.hpp.
#include "C_cluster_49F630.hpp"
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
extern int (__stdcall *g_61C098)(void* a1);
extern int (__stdcall *g_61C378)(int a1);
extern void (__stdcall *g_61C2F8)(int a1, int a2, void* a3, int a4);
extern void* __cdecl sub_5F8FF0(int a1, int a2);
extern void __cdecl sub_5F90B0(void* p);
extern "C" __declspec(dllimport) int __stdcall DeleteObject(void* obj);

// 0x49F4E0 — vtable constructor clearing the four ten-entry record arrays.
MATCH_FUNC(0x49F4E0)
TPanelSystem* TPanelSystem::Init_49F4E0()
{
    field_ac4 = 1;
    field_ad4 = 1;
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
    field_ad8 = 0;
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
                n->prev_4->panel_0->Vt_00(1);
            sub_5F90B0(n->prev_4);
        }
        sub_5F90B0(head_14);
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

// 0x49F9F0 — allocate the +0x14 pool and the two +0xADC/+0xAE0 node pools.
MATCH_FUNC(0x49F9F0)
int TPanelSystem::AllocList_49F9F0()
{
    head_14 = (S49FA50Node*)sub_5F8FF0(1, 0xc);
    if (!head_14)
        return 0;
    head_14->panel_0 = 0;
    int (__stdcall *fn)(int) = g_61C378;
    head_14->prev_4 = head_14;
    head_14->next_8 = head_14;
    field_adc = fn(5);
    field_ae0 = fn(8);
    field_ad8 = 1;
    return 1;
}

#include "gfx/PaletteEntry.hpp"   // folded: T45F5C0Entry, TPalEntry446840, DAPalEntry, PalEntry422FF0, T4B9BB0Rgb, TPalEntry44, TPalEntry49
extern "C" __declspec(dllimport) unsigned int __stdcall GetPaletteEntries(void* pal, unsigned int start, unsigned int count, PaletteEntry* entries);
extern "C" __declspec(dllimport) unsigned int __stdcall SetPaletteEntries(void* pal, unsigned int start, unsigned int count, const PaletteEntry* entries);
extern "C" __declspec(dllimport) int __stdcall DeleteObject(void* obj);
extern char* __cdecl sub_5FEE50(char* a1, int a2);
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);
extern char* __cdecl sub_608887(char* s);
extern void* __cdecl sub_4461F0(char* name, int id, int flag);

// 0x49FB60 — palette cache lookup/load. Normalise `name` ("%s.pal" when it
// has no extension, then lower-cased), return the cached HPALETTE of a slot
// whose id (when id != -1) or name matches and bump its +0xA70 count. Else
// load it through 0x4461F0 into the first free slot of ten; when the app
// record's +0x3D option == 2, copy entries 1..9 and 246..254 from an unpatched
// load of the same palette. part[] is 10 entries: the original frame has the
// extra 4 bytes. Matches only after other functions in this TU (VC6 file state).
MATCH_FUNC(0x49FB60)
int TPanelSystem::GetPalette_49FB60(char* name, int id, int flag)
{
    PaletteEntry part[10];
    char path[260];
    PaletteEntry entries[256];
    if (name != 0) {
        if (sub_5FEE50(name, '.') == 0)
            sub_5FCE14(path, g_str_s_pal_653518, name);
        else
            strcpy(path, name);
        sub_608887(path);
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
    palettes_20[slot] = (int)sub_4461F0(path, id, flag);
    if (palettes_20[slot] == 0)
        return 0;
    int rec = *(int*)((char*)ADDR(g_game_6645c4) + 0x68);
    if (rec != 0 && ((char*)ADDR(rec))[0x3d] == 2) {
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

// 0x49FED0 — lazy load of the 0x64 record from the global 0x6645C4 object.
MATCH_FUNC(0x49FED0)
void TPanelSystem::M_49FED0()
{
    if (field_acc != 0)
        return;
    void* r = (((T6645Slot*)ADDR(g_game_6645c4)))->Vt_08(0x64);
    if (r != 0 && *(char*)r == '1') {
        g_61C2F8(0x6e, 0, &field_ad0, 0);
        field_acc = 1;
    }
}

// 0x49FE00 — drop one reference from the indexed +0x20/+0xA70 record pair.
MATCH_FUNC(0x49FE00)
void TPanelSystem::ReleasePalette_49FE00(int a1)
{
    for (int i = 0; i < 10; i++) {
        if (palettes_20[i] == a1) {
            if (--paletteRefs_a70[i] == 0) {
                g_61C098((void*)palettes_20[i]);
                palettes_20[i] = 0;
                palettePaths_48[i * 0x104] = 0;
            }
            return;
        }
    }
}
