// C_cluster_45F5C0 — gfx cluster anchored at 0x45F5C0. The entry stores the
// argument at +0x08, fills a 0x400-byte stack buffer (direct fill callback or
// zero memset), writes both ends of the buffer and runs the 0x45F6F0 helper.
#pragma once

#include "Function.hpp"

struct T45F5C0Entry {             // PALETTEENTRY
    unsigned char r, g, b, flags;
};

class C_cluster_45F5C0 {
public:
    char pad_00[8];
    void* field_8;                // +0x08 palette handle
    char pad_0c[0x24 - 0x0c];
    void* field_24;               // +0x24 IDirectDrawPalette (vtable at +0x00)
    char pad_28[0x3c - 0x28];
    unsigned char field_3c;       // +0x3C mode byte (1 = GDI)
    char pad_3d[0xb8 - 0x3d];
    int field_b8[0x100];          // +0xB8 current palette entries

    void Hook_45F6F0(int a1, int a2, T45F5C0Entry* a3); // unresolved callee at 0x45F6F0
    void M_45F5C0(void* a1);
};
