// ProgInfo — the program-information record the application object keeps at
// RGE_Base_Game +0x24 (passed to the 0x41B760 constructor; WinMain fills it).
// Fields are the offsets the bodies read; types from the binary (x87 = float,
// movsx = short, the 0x8D4 step divisor is converted as unsigned). The 0x105-
// byte strings from +0xB3A on are the data directories the file screens and
// loaders prefix to file names (saved games +0xB3A, scenarios +0xD44,
// campaigns +0xE49, AI scripts +0x156C, ...). It holds no pointers, so the
// native layout is the same.
#pragma once

struct ProgInfoGuid {             // 16-byte session GUID (+0x910 / +0x920)
    int d0, d1, d2, d3;
};

struct ProgInfo {
    char pad_000[0xF3];
    char str_0f3[0x105];          // +0x0F3 (second argument of the world Load_0c0)
    char name_1f8[0x105];         // +0x1F8 game data name (world Load_0c0 / Load_0c4)
    char volume_2fd[0x105];       // +0x2FD CD volume label (compared with GetVolumeInformation)
    char pad_402[0x408 - 0x402];
    int field_408;                // +0x408
    int field_40c;                // +0x40C
    int hInstance_410;            // +0x410 module instance
    int field_414;                // +0x414
    char cmdline_418[0x100];      // +0x418 command line
    char str_518[0x100];          // +0x518 command line, upper-cased copies are searched for options
    int showCmd_618;              // +0x618 WinMain nCmdShow
    char str_61c[0x29];           // +0x61C window class name
    char cfgname_645[0x29];       // +0x645
    char palette_66e[0x105];      // +0x66E palette file
    char str_773[0x105];          // +0x773
    char opt_878;                 // +0x878
    char pad_879[0x87C - 0x879];
    int field_87c;                // +0x87C
    short month_880;              // +0x880 build date
    short day_882;                // +0x882
    short year_884;               // +0x884
    char pad_886[0x888 - 0x886];
    int field_888;                // +0x888 (0x4D70C0 copies it to the game screen's +0x1204)
    int field_88c;                // +0x88C
    int field_890;                // +0x890
    int field_894;                // +0x894
    char pad_898[0x89C - 0x898];
    int field_89c;                // +0x89C
    int field_8a0;                // +0x8A0
    int sound_8a4;                // +0x8A4
    int field_8a8;                // +0x8A8
    int field_8ac;                // +0x8AC
    int field_8b0;                // +0x8B0
    int field_8b4;                // +0x8B4
    int field_8b8;                // +0x8B8
    char pad_8bc[0x8C0 - 0x8BC];
    int scroll_8c0;               // +0x8C0 mouse edge scrolling on
    char pad_8c4[0x8C8 - 0x8C4];
    int border_8c8;               // +0x8C8 edge-scroll border
    int scroll_8cc;               // +0x8CC scroll speed
    float maxStep_8d0;            // +0x8D0 (x87 in 0x5DF040)
    unsigned int stepDiv_8d4;     // +0x8D4 (converted as unsigned in 0x5DF040)
    float maxStep_8d8;            // +0x8D8
    float objStep_8dc;            // +0x8DC
    short mode_8e0;               // +0x8E0 hotkey / mouse mode (1, 2)
    char pad_8e2[0x8E4 - 0x8E2];
    int width_8e4;                // +0x8E4 requested screen width
    int height_8e8;               // +0x8E8
    int field_8ec;                // +0x8EC
    int field_8f0;                // +0x8F0
    int width_8f4;                // +0x8F4 screen width (0x320 / 0x400 / 0x500)
    short field_8f8;              // +0x8F8 (movsx in 0x41BC80)
    short field_8fa;              // +0x8FA
    int height_8fc;               // +0x8FC
    int rect_900[4];              // +0x900
    ProgInfoGuid guid_910;        // +0x910
    ProgInfoGuid guid_920;        // +0x920
    char pad_930[0xB3A - 0x930];
    char dir_b3a[0x105];          // +0xB3A saved games
    char dir_c3f[0x105];          // +0xC3F
    char dir_d44[0x105];          // +0xD44 scenarios
    char dir_e49[0x105];          // +0xE49 campaigns
    char dir_f4e[0x105];          // +0xF4E
    char dir_1053[0x105];         // +0x1053
    char dir_1158[0x105];         // +0x1158
    char dir_125d[0x105];         // +0x125D sounds (.mp3 / .wav)
    char dir_1362[0x105];         // +0x1362
    char dir_1467[0x105];         // +0x1467
    char dir_156c[0x105];         // +0x156C AI scripts (.ai / .cty / .per)
    char dir_1671[0x105];         // +0x1671 movies (.avi)
    char dir_1776[0x105];         // +0x1776 music (.mp3)
    char dir_187b[0x105];         // +0x187B
};

// WinMain (0x47AE20) fills the record by raw offset, so the native layout must stay the original's.
#ifdef MATCHED_NATIVE
static_assert(sizeof(ProgInfo) == 0x1980, "ProgInfo layout");
#endif
