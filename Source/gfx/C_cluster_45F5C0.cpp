#include "C_cluster_45F5C0.hpp"
#include "gfx/C_cluster_45DF20.hpp"

#include "crt/win32_imports.hpp"

// 0x45F5C0 — store the palette handle at +0x08; with a nonzero handle read its
// 256 entries via GetPaletteEntries (IAT 0x61C05C), otherwise zero all 256
// 4-byte entries; then force entry 0 to black/flags 0 and entry 255 to white
// with flags 0, and run 45F6F0(0, 0x100, entries).
MATCH_FUNC(0x45F5C0)
void TDrawSystem::SetPalette_45F5C0(void* a1)
{
    PaletteEntry pal[0x100];
    gdi_pal_08 = a1;
    if (a1 != 0)
        GetPaletteEntries(a1, 0, 0x100, pal);
    else
    {
        for (int i = 0; i < 0x100; i++)
        {
            pal[i].peRed = 0;
            pal[i].peGreen = 0;
            pal[i].peBlue = 0;
            pal[i].peFlags = 0;
        }
    }
    pal[0].peRed = 0;
    pal[0].peGreen = 0;
    pal[0].peBlue = 0;
    pal[0].peFlags = 0;
    pal[0xff].peRed = 0xff;
    pal[0xff].peGreen = 0xff;
    pal[0xff].peBlue = 0xff;
    pal[0xff].peFlags = 0;
    Hook_45F6F0(0, 0x100, pal);
}

// Palette-derived lookup tables refreshed by 0x45F6F0.
struct T45F6F0Rgb { int rg; int b; };
extern int g_75ff1c;
extern int g_75ff20;
extern int g_75ff24;
extern T45F6F0Rgb g_pal_rgb_66c1b0[0x100];   // (r << 16 | g, b) per entry
extern int g_pal_rgb555_66bdb0[0x100];          // RGB555 per entry
extern int g_remap_dirty_772238;                 // nonzero: rebuild the remap tables
extern unsigned char** g_icm_tables_771600;     // 9 remap tables indexed by RGB555
extern unsigned char g_icm_palette_771604[9][0x100];

typedef void (__stdcall *T45F6F0Slot18)(void* self, int flags, int start,
                                        int count, PaletteEntry* entries);

// 0x45F6F0 — copy entries [start, start+count) into +0xB8, refresh the
// per-entry RGB/RGB555 tables (and the 9 remap tables when enabled), then
// push the entries to the DirectDraw palette (slot +0x18 = SetEntries)
// unless the draw system is in GDI mode.
MATCH_FUNC(0x45F6F0)
void TDrawSystem::Hook_45F6F0(int start, int count, PaletteEntry* pal)
{
    g_75ff1c = -99;
    if (count == 0x100)
        g_75ff24++;
    int end = start + count;
    int i;
    for (i = start; i < end; i++)
        pal_entries_b8[i] = pal[i - start];
    for (i = start; i < start + count; i++)
    {
        g_pal_rgb_66c1b0[i].rg = (pal[i - start].peRed << 16) | pal[i - start].peGreen;
        g_pal_rgb_66c1b0[i].b = pal[i - start].peBlue;
        int c = ((pal[i - start].peRed >> 3) << 10) | ((pal[i - start].peGreen >> 3) << 5) | (pal[i - start].peBlue >> 3);
        g_pal_rgb555_66bdb0[i] = c;
        if (g_remap_dirty_772238)
        {
            for (int j = 0; j < 9; j++)
                for (int k = 0; k < 0x100; k++)
                    g_icm_palette_771604[j][i] = g_icm_tables_771600[j][g_pal_rgb555_66bdb0[i]];
        }
    }
    if (draw_type_3c != 1 && palette_24 != 0)
    {
        if (count == 7)
            g_75ff20++;
        palette_24->lpVtbl->SetEntries(palette_24, 0, start, count, pal);
    }
}
