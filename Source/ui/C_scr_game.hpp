// C_scr_game — recovered game-screen class (skeleton: Source/skeleton/ui/
// C_scr_game_<vtable>.h). This TU carries the 5-byte tail-jump thunk into the
// thiscall target at 0x4A22A0. The target is a placeholder until its class TU
// carries the body.
#pragma once

#include "Function.hpp"
#include "ui/T4A22A0.hpp"
#include "ui/T51E7F0Entry.hpp"

// Views of the objects 0x4DB890 (per-frame game-screen tick) touches.
#define VS4(n) virtual void n##a(); virtual void n##b(); virtual void n##c(); virtual void n##d();

struct SGPlayer {
    char pad_00[0xa2];
    char type_a2;                 // +0xA2
    char pad_a3[0xa8 - 0xa3];
    struct { char pad[0x18]; float f18; }* attr_a8; // +0xA8
    char pad_ac[0x1a4 - 0xac];
    int id_1a4;                   // +0x1A4
    char pad_1a8[0x24c - 0x1a8];
    int val_24c;                  // +0x24C
};

struct SGOpts { char pad[0x8a8]; int f8a8; };

class SGSound {
public:
    SGSound(int a, const char* name, int id);   // 0x520720
    ~SGSound();                           // 0x520740
    void Play_5207B0(int a, int b, int c);
    void Set_520A80(int a);
    char pad[0x20];
};

class SGRpt {
public:
    void M_520F10();
    int M_521090(char* name, int a, int b, int c);   // 0x521090
    void M_521470(int id);                           // 0x521470
    void M_5215F0(int id);                           // 0x5215F0
    void M_521720(int id);                           // 0x521720
};

struct SGPoint { int x; int y; };


#include "game/C_global_66451C.hpp"   // g_664520 (SGWorld view merged)
#include "game/C_cluster_423AC0.hpp"   // its +0x1610 object (SGPly2 view merged)
#include "game/S438120.hpp"            // its +0x15F8 object (SGTbl view merged)

class SGObj { public: char pad[0x98]; int f98; char pad_9c[0xa2 - 0x9c]; char state_a2; };
struct SGGameData { char pad[0x8ea8]; short count_8ea8; char pad_8eaa[0x8ecd - 0x8eaa]; unsigned char b8ecd; unsigned char b8ece; };
class SGCiv { public: char* Name_520030(); };
// Player records at SGGameData+0 (stride 0x1A0), used by 0x4E1E10.
struct SGPlyRec { char pad[0x8c]; char active_8c; char pad_8d[0xb0 - 0x8d]; SGCiv* civ_b0; char pad_b4[0xd9 - 0xb4]; unsigned char terr_d9; char pad_da[0x1a0 - 0xda]; };

class SGGame {
public:
    VS4(s0) VS4(s1) VS4(s2) VS4(s3) VS4(s4) VS4(s5) VS4(s6) VS4(s7) VS4(s8) VS4(s9) VS4(s10) VS4(s11)
    VS4(s12)
    virtual char V_D0();
    void M_5CD6B0();
    char pad_04[0x18 - 4];
    unsigned f18;                 // +0x18
    char pad_1c[0x34 - 0x1c];
    SGGameData* data_34;          // +0x34
    char pad_38[0x48 - 0x38];
    short count_48;               // +0x48
    char pad_4a[0x4c - 0x4a];
    SGObj** objs_4c;          // +0x4C
    char pad_50[0x94 - 0x50];
    short cur_94;                 // +0x94
};

class SGPnl {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04();
    virtual void V_14(int a);
    virtual void s06(); virtual void V_1C(int x, int y, int w, int h);
    virtual void V_20(int a);
    virtual void s09(); virtual void s0a(); virtual void s0b();
    VS4(s1) VS4(s2) VS4(s3) VS4(s4) VS4(s5) VS4(s6) VS4(s7) VS4(s8) VS4(s9) VS4(s10) VS4(s11) VS4(s12) virtual void sx3c();
    virtual void V_F4(int a);
    virtual void V_F8(int a);
    virtual void sfc();
    virtual void s100();
    virtual void V_104();
    virtual void V_108(char* text, int id, int flag);
    void M_4B6C60(int a, char* text, int c, int d, int e, int f, int g, int h, int i, int j);
    void M_5D40F0(int a, int b, int c, int d);
    int M_40B630();
    void M_4AF980(int a);
    void M_4B70F0();
    void M_5A78A0(int a);
    void M_4A1CD0();
    void M_4A1E50(int a, int b);
    int M_4AF9F0();
    void M_4AF870();
    void M_4B2AD0();
    void M_4B2910(int a, int b);
    int M_4B28B0(int a);
    char pad_04[0x38 - 4];
    int f38;                      // +0x38
    char pad_3c[0xf8 - 0x3c];
    void* field_f8;               // +0xF8 child panel
    void* field_fc;               // +0xFC
    void* field_100;              // +0x100 row owner
};

#include "ui/C_cluster_49F630.hpp"   // the panel system g_66EA48

#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
extern int g_6542C4;
extern int g_740684;
extern int g_6645B4;
extern const char g_6543C4[];       // "lost.wav" (same literal; see 0x4DB890)

// Views used by the help-text lookup 0x4E2370.
class SGHelpPnl {
public:
    VS4(s0) VS4(s1) VS4(s2) VS4(s3) VS4(s4) VS4(s5) VS4(s6) VS4(s7) VS4(s8) VS4(s9) VS4(s10) VS4(s11)
    virtual void s30(); virtual void s31(); virtual void s32();
    virtual int HitTest_CC(int x, int y);
    VS4(s13) VS4(s14)
    virtual int HelpAt_F0(int x, int y, int* a, int* b, int* mode, int* page, char* buf, int len);
    virtual int HelpAt_F4(int x, int y, int* a, int* b, int* mode, int* page, int* c, char* buf, int len);
    virtual int HitTest_F8(int x, int y);
    int Type_4AFA00();
    int Id_4AFA10();
    int HelpId_4A21A0();
    char pad_04[0x6c - 4];
    int active_6c;                // +0x6C
    char pad_70[0x2a8 - 0x70];
    int id_2a8;                   // +0x2A8
    char pad_2ac[0x2f4 - 0x2ac];
    char text_2f4[0x3fc - 0x2f4]; // +0x2F4
    char name_3fc[0x614 - 0x3fc]; // +0x3FC
    int id_614;                   // +0x614
};

class SGHelpMap {
public:
    int Hit_445560(int x, int y, short* col, short* row, int* tile);
};


// Views used by the screen draw 0x4DB5A0 / key handler 0x4DC1E0.
struct SGWin { void* pad_00; void* hwnd_4; };
class SGDrawPnl {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void V_20(int a);
    virtual void V_24(void* a, void* b, int c);
    virtual void s0a(); virtual void s0b();
    virtual void V_30();
    virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void V_54();
    char pad_04[0x7c - 4];
    int f7c;                      // +0x7C
};
struct SGDrawNode { SGDrawPnl* obj; void* prev; SGDrawNode* next; };

// Game screen (vtable 0x624914, ptr at app+0x149C). The vptr lives in pad_00.
class SGOvPanel_4DA4B0;
class C_scr_game {
public:
    void M_4A1DD0(SGPnl* p);
    void Overlap_4DA4B0(SGOvPanel_4DA4B0* p, int unused, int arg);
    void M_4E4080();
    void M_4E0110();
    void M_4E40D0();
    void M_4DF6B0();
    int M_4E85F0();
    void M_4E2C00();
    void M_4DF830();
    void M_4E1800();
    int Draw_4DB5A0();
    void Tick_4DB890();
    int HandleInput_4DC1E0(int hwnd, unsigned msg, unsigned wp, int lp);
    int M_4A0CD0(int hwnd, unsigned msg, unsigned wp, int lp);
    void M_4A5E50(int str, const char* name, int a, int b);
    void M_4E36B0();
    void M_4E3850();
    void TerrainMusic_4E1E10();
    void UpdateTip_4E1FD0();
    void GetHelpInfo_4E2370(int x, int y);
    int GetString_4A2140(int id, char* buf, int len);
    char* GetString_4A2180(int id);
    void TypeName_4DFCC0(int id, int type, char* out);
    void M_4E45B0();
    void Flash_4E6480();
    void M_4E6430();
    int Update_4DB730();
    void Draw_4E1AC0();
    void SetActive_514410(int a);
    void M_4E3020();
    void M_4E4140();
    void Layout_4E45C0(int show, int width, int height);

    char pad_00[0x14];
    int w_14;                     // +0x14
    int h_18;                     // +0x18
    char pad_1c[0x20 - 0x1c];
    SGWin* win_20;                // +0x20 render area (hwnd at +4)
    char pad_24[0x38 - 0x24];
    int redraw_38;                // +0x38
    int f3c;                      // +0x3C focused child panel
    SGDrawPnl* parent_40;         // +0x40
    char pad_44[0x58 - 0x44];
    SGDrawNode* children_58;      // +0x58
    char pad_5c[0x6c - 0x5c];
    int active_6c;                // +0x6C
    int visible_70;               // +0x70
    char pad_74[0x78 - 0x74];
    int f78;                      // +0x78
    char pad_7c[0x84 - 0x7c];
    int drawing_84;               // +0x84
    char pad_88[0x1008 - 0x88];
    T51E7F0Entry* shape_1008;     // +0x1008 background shape (0x4E1AC0)
    char pad_100c[0x1044 - 0x100c];
    int f1044;                    // +0x1044 (0x4E6480 button value)
    char pad_1048[0x1050 - 0x1048];
    T51E7F0Entry* shape_1050;     // +0x1050 overlay shape (0x4E1AC0)
    char pad_1054[0x1064 - 0x1054];
    SGPnl* view_1064;         // +0x1064
    SGPnl* map_1068;          // +0x1068
    SGPnl* pnl_106c;          // +0x106C
    SGPnl* pnl_1070;          // +0x1070
    SGHelpPnl* btn_1074[29];  // +0x1074
    SGHelpPnl* pnl_10e8;      // +0x10E8
    SGPnl* pnl_10ec;          // +0x10EC
    SGHelpPnl* pnl_10f0;      // +0x10F0
    SGHelpPnl* pnl_10f4;
    SGHelpPnl* pnl_10f8;
    SGHelpPnl* pnl_10fc;
    SGHelpPnl* pnl_1100;
    SGHelpPnl* pnl_1104;
    char pad_1108[0x1118 - 0x1108];
    SGPnl* pnl_1118;          // +0x1118
    SGPnl* pnl_111c;          // +0x111C
    SGPnl* pnl_1120;          // +0x1120
    SGHelpPnl* pnl_1124;      // +0x1124
    SGPnl* pnl_1128;          // +0x1128
    char pad_112c[0x1130 - 0x112c];
    SGPnl* pnl_1130;          // +0x1130
    SGPnl* pnl_1134;          // +0x1134
    char pad_1138[0x1164 - 0x1138];
    SGPnl* pnl_1164;
    SGPnl* pnl_1168;
    SGPnl* pnl_116c;
    SGPnl* pnl_1170;
    SGPnl* pnl_1174;
    SGPnl* pnl_1178;
    char pad_117c[0x11a4 - 0x117c];
    SGPnl* pnl_11a4;          // +0x11A4 (0x4DF830 age/attr label)
    SGPnl* pnl_11a8;          // +0x11A8
    char pad_11ac[0x11e8 - 0x11ac];
    int f11e8;                    // +0x11E8
    char pad_11ec[0x11f4 - 0x11ec];
    SGPnl* pnl_11f4[3];       // +0x11F4
    SGGame* game_1200;        // +0x1200
    unsigned interval_1204;       // +0x1204
    unsigned last_1208;           // +0x1208
    unsigned interval_120c;       // +0x120C
    unsigned last_1210;           // +0x1210
    int player_1214;              // +0x1214
    short val_1218;               // +0x1218
    char pad_121a[0x12c8 - 0x121a];
    unsigned interval_12c8;       // +0x12C8 terrain-music check interval
    unsigned last_12cc;           // +0x12CC
    int playing_12d0;             // +0x12D0
    unsigned start_12d4;          // +0x12D4
    int tip_x_12d8;               // +0x12D8
    int tip_y_12dc;               // +0x12DC
    unsigned tip_time_12e0;       // +0x12E0
    int tip_shown_12e4;           // +0x12E4
    void* help_obj_12e8;          // +0x12E8 panel under the cursor
    int help_12ec;                // +0x12EC
    int help_12f0;                // +0x12F0
    int help_mode_12f4;           // +0x12F4
    int help_id_12f8;             // +0x12F8
    int help_12fc;                // +0x12FC
    int help_page_1300;           // +0x1300
    int help_1304;                // +0x1304
    char help_text_1308[0x400];   // +0x1308
    int f1708;                    // +0x1708
    char pad_170c[0x1714 - 0x170c];
    unsigned time_1714;           // +0x1714
    int pending_1718;             // +0x1718
    char pad_171c[0x1720 - 0x171c];
    unsigned interval_1720;       // +0x1720
    unsigned last_1724;           // +0x1724
    char pad_1728[0x1730 - 0x1728];
    int f1730;                    // +0x1730
    char pad_1734[0x1794 - 0x1734];
    int f1794;                    // +0x1794
    unsigned interval_1798;       // +0x1798
    unsigned last_179c;           // +0x179C
    int f17a0;                    // +0x17A0
    int over_17a4;                // +0x17A4
    int won_17a8;                 // +0x17A8
    SGSound* sound_17ac;      // +0x17AC
    char pad_17b0[0x17b8 - 0x17b0];
    char f17b8;                   // +0x17B8 (0x4DB730: run 0x4E6430)
    char pad_17b9[0x17c0 - 0x17b9];
    unsigned flash_17c0;          // +0x17C0 last button flash (0x4E6480)
    char pad_17c4[0x1804 - 0x17c4];
    int track_1804;               // +0x1804 terrain music track id
    char pad_1808[0x1818 - 0x1808];
    int f1818;                    // +0x1818
};
