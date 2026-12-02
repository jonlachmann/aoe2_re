#include "C_vt621F64.hpp"
#include "matched_mem.h"

extern char g_vt_621F64f;
extern void* g_6645c4;
extern int (__stdcall *g_61C098)(void* a1);
extern int (__stdcall *g_61C378)(int a1);
extern void (__stdcall *g_61C2F8)(int a1, int a2, void* a3, int a4);
extern void* __cdecl sub_5F8FF0(int a1, int a2);

// 0x49F4E0 — vtable constructor clearing the four ten-entry record arrays.
MATCH_FUNC(0x49F4E0)
C_vt621F64* C_vt621F64::Init_49F4E0()
{
    field_ac4 = 1;
    field_ad4 = 1;
    field_4 = 0;
    field_8 = 0;
    field_c = 0;
    field_10 = 0;
    field_14 = 0;
    field_18 = 0;
    field_1c = 0;
    field_ac0 = 0;
    field_ac8 = 0;
    field_acc = 0;
    field_ad0 = 0;
    field_ad8 = 0;
    *(void**)this = &g_vt_621F64f;
    for (int i = 0; i < 10; i++) {
        array_20[i] = 0;
        array_48[i * 0x104] = 0;
        array_a70[i] = 0;
        array_a98[i] = 0;
    }
    this->M_49F9F0();
    return this;
}

// 0x49F9F0 — allocate the +0x14 pool and the two +0xADC/+0xAE0 node pools.
MATCH_FUNC(0x49F9F0)
int C_vt621F64::M_49F9F0()
{
    field_14 = (int)sub_5F8FF0(1, 0xc);
    if (!field_14)
        return 0;
    *(int*)field_14 = 0;
    int (__stdcall *fn)(int) = g_61C378;
    *(int*)(field_14 + 4) = field_14;
    *(int*)(field_14 + 8) = field_14;
    field_adc = fn(5);
    field_ae0 = fn(8);
    field_ad8 = 1;
    return 1;
}

struct TPalEntry49 {
    unsigned char r, g, b, flags;
};
extern "C" __declspec(dllimport) unsigned int __stdcall GetPaletteEntries(void* pal, unsigned int start, unsigned int count, TPalEntry49* entries);
extern "C" __declspec(dllimport) unsigned int __stdcall SetPaletteEntries(void* pal, unsigned int start, unsigned int count, const TPalEntry49* entries);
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
void* C_vt621F64::GetPalette_49FB60(char* name, int id, int flag)
{
    TPalEntry49 part[10];
    char path[260];
    TPalEntry49 entries[256];
    if (name != 0) {
        if (sub_5FEE50(name, '.') == 0)
            sub_5FCE14(path, (char*)ADDR(0x653518), name);
        else
            strcpy(path, name);
        sub_608887(path);
    } else {
        path[0] = 0;
    }
    int slot = -1;
    int i;
    for (i = 0; i < 10; i++) {
        if (array_20[i] != 0) {
            if ((id != -1 && array_a98[i] == id) || strcmp(&array_48[i * 0x104], path) == 0) {
                array_a70[i]++;
                return (void*)array_20[i];
            }
        } else if (slot == -1) {
            slot = i;
        }
    }
    if (slot == -1)
        return 0;
    array_20[slot] = (int)sub_4461F0(path, id, flag);
    if (array_20[slot] == 0)
        return 0;
    int rec = *(int*)((char*)ADDR(g_6645c4) + 0x68);
    if (rec != 0 && ((char*)ADDR(rec))[0x3d] == 2) {
        void* tmp = sub_4461F0(path, id, 0);
        if (tmp != 0) {
            GetPaletteEntries(tmp, 0, 0x100, entries);
            for (i = 0; i < 9; i++) {
                part[i].r = entries[i + 1].r;
                part[i].g = entries[i + 1].g;
                part[i].b = entries[i + 1].b;
                part[i].flags = 0;
            }
            SetPaletteEntries((void*)array_20[slot], 1, 9, part);
            for (i = 0; i < 9; i++) {
                part[i].r = entries[i + 0xf6].r;
                part[i].g = entries[i + 0xf6].g;
                part[i].b = entries[i + 0xf6].b;
                part[i].flags = 0;
            }
            SetPaletteEntries((void*)array_20[slot], 0xf6, 9, part);
            DeleteObject(tmp);
        }
    }
    array_a70[slot]++;
    strcpy(&array_48[slot * 0x104], path);
    array_a98[slot] = id;
    return (void*)array_20[slot];
}

// 0x49FED0 — lazy load of the 0x64 record from the global 0x6645C4 object.
MATCH_FUNC(0x49FED0)
void C_vt621F64::M_49FED0()
{
    if (field_acc != 0)
        return;
    void* r = (((T6645Slot*)ADDR(g_6645c4)))->Vt_08(0x64);
    if (r != 0 && *(char*)r == '1') {
        g_61C2F8(0x6e, 0, (void*)((char*)this + 0xad0), 0);
        field_acc = 1;
    }
}

// 0x49FE00 — drop one reference from the indexed +0x20/+0xA70 record pair.
MATCH_FUNC(0x49FE00)
void C_vt621F64::M_49FE00(int a1)
{
    for (int i = 0; i < 10; i++) {
        if (array_20[i] == a1) {
            if (--array_a70[i] == 0) {
                g_61C098((void*)array_20[i]);
                array_20[i] = 0;
                array_48[i * 0x104] = 0;
            }
            return;
        }
    }
}
