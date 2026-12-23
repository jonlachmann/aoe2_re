// TRIBE_Screen_Game — recovered game-screen class (skeleton: Source/skeleton/ui/
// C_scr_game_<vtable>.h). This TU carries the 5-byte tail-jump thunk into the
// thiscall target at 0x4A22A0. The target is a placeholder until its class TU
// carries the body.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/T4A22A0.hpp"
#include "ui/T51E7F0Entry.hpp"
#include "sim/C_tpnl_btn.hpp"
#include "ui/C_vt622060.hpp"     // panel_ez base

// Views of the objects 0x4DB890 (per-frame game-screen tick) touches.
#define VS4(n) virtual void n##a(); virtual void n##b(); virtual void n##c(); virtual void n##d();

struct SRec1224;
class SGOverlay_11A0 { public: void SelectTool_4CD0F0(int a1, int a2); };   // C_vt623C5C

struct SGPlayer {
    VS4(s0) VS4(s1) VS4(s2) VS4(s3) VS4(s4) VS4(s5) VS4(s6) VS4(s7) VS4(s8) VS4(s9)
    virtual void s28(); virtual void s29();
    virtual char V_A8(PTRINT* out0, int* out1, int a, int b, int c, int d, char e, int f); // +0xA8
    void ToggleTownBell_5A3EE0();              // 0x5A3EE0
    void BackToWork_5A3E00();              // 0x5A3E00
    char pad_04[0x74 - 4];
    void** objs_74;               // +0x74 object pointer array indexed by entry word
    struct SGObjList* list_78;    // +0x78 owned objects (0x4E0A40)
    char pad_7c[PAD(0x9c - 0x7c, 64)];
    int f9c;                      // +0x9C interface loaded
    char pad_a0;
    unsigned char civ_a1;         // +0xA1 interface style (1..3)
    char type_a2;                 // +0xA2
    char pad_a3[0xa8 - 0xa3];
    struct { char pad[0xc]; float fc; char pad_10[0x18 - 0x10]; float f18;
             char pad_1c[0x10c - 0x1c]; float f10c;
             char pad_110[0x148 - 0x110]; float f148;
             char pad_14c[0x17c - 0x14c]; float f17c; }* attr_a8; // +0xA8
    char pad_ac[PAD(0x155 - 0xac, 181)];
    unsigned char b155;           // +0x155 interface set
    char pad_156[PAD(0x158 - 0x156, 2)];
    struct { int f0; int id_4; }* color_158; // +0x158 player colour (+4 = colour index, 0x4E1060)
    char pad_15c[PAD(0x1a4 - 0x15c, 80)];
    PTRINT id_1a4;                   // +0x1A4
    struct SGSelObj* grp_1a8[40]; // +0x1A8 selected objects
    char pad_248[4];
    int val_24c;                  // +0x24C selection count
    char pad_250[0x102c - 0x250];
    class TB5Tech* tech_102c;     // +0x102C tech tree (0x4E6C30)
    char CommonClass_4ADCB0();              // 0x4ADCB0
    int M_4ADC10(int kind);       // 0x4ADC10
    int HasId16_4ADBC0(int kind);       // 0x4ADBC0
    int HasId_4ADB70(int kind);       // 0x4ADB70
    void GetCost_59E300(short id, PTRINT a, short* p0, short* p1, short* p2, short* p3, short* p4,
                  short* p5, float f);  // 0x59E300
    void SetPos_4ACA30(float x, float y, int force);   // 0x4ACA30
    void SetView_4ACA10(unsigned short a, unsigned short b); // 0x4ACA10
    int Count_5A4E00(int a, int b); // 0x5A4E00
    int Has_5A4D40(unsigned char res, int a, int b); // 0x5A4D40
    int M_5A4D90(int id, int* out, int a, int b);    // 0x5A4D90
    void List_59E910(struct SRec1224** list, short* count, short a); // 0x59E910
    void List_59E740(struct SRec1224** list, short* count, short a); // 0x59E740
};

// Records at this->f1224 (stride 0x28) used by 0x4E68A0.
struct SRec1224 {
    char* name_0;                 // +0x0 internal name
    short idx_4;                  // +0x4 index into SGPlayer::objs_74
    short f6;                     // +0x6
    short f8;                     // +0x8
    float fc;                     // +0xC
    short f10;                    // +0x10
    float f14;                    // +0x14
    short f18;                    // +0x18
    float f1c;                    // +0x1C
    int f20;                      // +0x20
    int f24;                      // +0x24
};

// Objects fetched through SGPlayer::objs_74 by 0x4E68A0.
struct SEntry68A0 {
    char pad_00[PAD(0xc, 24)];
    short f_c;                    // +0xC
    short f_e;                    // +0xE
    short id_10;                  // +0x10
    char pad_12[PAD(0x5a - 0x12, 108)];
    unsigned char b5a;            // +0x5A
    char pad_5b[0x97 - 0x5b];
    unsigned char type_97;        // +0x97
    char pad_98[PAD(0xac - 0x98, 28)];
    int f_ac;                     // +0xAC
    char pad_b0[PAD(0x182 - 0xb0, 266)];
    unsigned char id_182;         // +0x182
    char pad_183[PAD(0x1c2 - 0x183, 79)];
    short f1c2;                   // +0x1C2
};

#include "app/ProgInfo.hpp"   // folded: S447E00Cfg, E5DF_Cfg, E5DF_KCfg, T459400Cfg, T451A60Cfg, V62CEE8_Cfg, S421FSub, SGOpts, T4ECF80Deep, T4EE340Cfg, T4EF220Cfg, T41C330Cfg, CfgE2D0

class SGSound {
public:
    SGSound(PTRINT a, const char* name, int id);   // 0x520720
    ~SGSound();                           // 0x520740
    void Play_5207B0(int a, int b, int c);
    void Set_520A80(int a);
    char pad[PAD(0x20, 2 * 0x20)];
};

class SGRpt {
public:
    void StopAll_520F10();
    int LoadEx_521090(char* name, int a, int b, int c);   // 0x521090
    void Release_521470(int id);                           // 0x521470
    void Play_5215F0(int id);                           // 0x5215F0
    void Stop_521720(int id);                           // 0x521720
};

struct SGPoint { int x; int y; };


#include "game/C_global_66451C.hpp"   // g_comm_handler_664520 (SGWorld view merged)
#include "game/C_cluster_423AC0.hpp"   // its +0x1610 object (SGPly2 view merged)
#include "game/S438120.hpp"            // its +0x15F8 object (SGTbl view merged)

class SGScore { public: PTRINT Get_4A2060(); };   // the player's +0x84 score object (0x4A2060: +0x1C)
class SGObj { public: char Stance_4AD440(int index); char pad[PAD(0x84, 152)]; SGScore* score_84; char pad_88[PAD(0x98 - 0x88, 32)];
    PTRINT name_98; char pad_9c[0xa2 - 0x9c]; char state_a2;
    char pad_a3[PAD(0x154 - 0xa3, 197)]; char b154; char pad_155[PAD(0x158 - 0x155, 3)];
    struct { int f0; int id_4; }* color_158;   // +0x158 player colour (+4 = colour index)
    char pad_15c[PAD(0xa1c - 0x15c, 2412)]; short sa1c; char pad_a1e[PAD(0x166c - 0xa1e, 3170)]; float f166c; float f1670; };
class SGCiv { public: char* Name_520030(); };

class SGObjMgr {
public:
    void Select_58E080(void* obj);
    void SetSpeed_58DF50(float speed);
    void Poll_43A720();
    void M_58E590(void* obj, PTRINT id, short n);
    void M_58E990(PTRINT obj);
};
class SGCmdMap {
public:
    void Move_5247B0(PTRINT a, int x, int y, int z);
    void M_5247E0(PTRINT a, int on);
    void Remove_5246F0(PTRINT id);   // 0x5246F0
};
// The player's selected object as 0x4DF6B0 reads it.
struct SGSelMaster {
    VS4(s0) VS4(s1) VS4(s2)
    virtual void V_30(int a);     // +0x30
    char type_4;                  // +0x04
    char pad_05[PAD(0x10 - 0x05, 19)];
    short id_10;                  // +0x10 (0x54 = market, 0x4E1850)
    char pad_12[0x16 - 0x12];
    short id_16;                  // +0x16 class (0x4E4CE0)
    char pad_18[PAD(0x30 - 0x18, 44)];
    unsigned char b30;            // +0x30 (0x4E6C30)
    char pad_31[PAD(0x97 - 0x31, 118)];
    unsigned char type_97;        // +0x97
    char pad_98[PAD(0x200 - 0x98, 448)];
    char b200;                    // +0x200
};
struct SGOrder { char pad[PAD(0x169, 397)]; unsigned char stance_169; };  // 0x52BDA0 record
struct SGSelObj;
struct SGSelList { SGSelObj** items; int count; };
struct SGSelObj {
    VS4(s00) VS4(s01) VS4(s02) VS4(s03) VS4(s04) VS4(s05) VS4(s06) VS4(s07) VS4(s08) VS4(s09)
    VS4(s10) VS4(s11) VS4(s12) VS4(s13) VS4(s14) VS4(s15) VS4(s16) VS4(s17) VS4(s18) VS4(s19)
    VS4(s20) VS4(s21) VS4(s22) VS4(s23) VS4(s24) VS4(s25) VS4(s26) VS4(s27) VS4(s28) VS4(s29)
    VS4(s30) VS4(s31) VS4(s32) virtual void s84(); virtual void s85();
    virtual int V_218();          // +0x218
    VS4(t00) VS4(t01) VS4(t02) VS4(t03) VS4(t04) VS4(t05) VS4(t06) VS4(t07) VS4(t08) VS4(t09)
    VS4(t10) virtual void t11(); virtual void t12(); virtual void t13();
    virtual int V_2D8();          // +0x2D8
    VS4(u00) VS4(u01) VS4(u02) VS4(u03) VS4(u04) VS4(u05) VS4(u06) VS4(u07) VS4(u08)
    virtual void V_36C(short* a, short* b, short* c, PTRINT d, int e);  // +0x36C
    SGOrder* M_52BDA0();          // 0x52BDA0
    int HasGroup_52C040();               // 0x52C040
    int f4;                       // +0x04
    SGSelMaster* master_8;        // +0x08
    void* owner_c;                // +0x0C
    char pad_10[PAD(0x24 - 0x10, 40)];
    struct SGSelList* list_24;  // +0x24 {items, count}
    char pad_28[0x48 - 0x28];
    unsigned char b48;            // +0x48 state (0x4E6C30)
    char pad_49[PAD(0x184 - 0x49, 423)];
    unsigned char b184;           // +0x184
    char pad_185[PAD(0x1dc - 0x185, 127)];
    struct { short type; short count; }* queue_1dc;  // +0x1DC (0x4E6C30)
    char pad_1e0[0x1e2 - 0x1e0];
    short queue_n_1e2;            // +0x1E2
    char pad_1e4[PAD(0x1fc - 0x1e4, 28)];
    int f1fc;                     // +0x1FC
    int f200;                     // +0x200
    int f204;                     // +0x204
    int f208;                     // +0x208
    int f20c;                     // +0x20C
};

class SGGame {
public:
    VS4(s0) VS4(s1) VS4(s2) VS4(s3) VS4(s4) VS4(s5) VS4(s6) VS4(s7) VS4(s8) VS4(s9) VS4(s10) VS4(s11)
    VS4(s12)
    virtual char V_D0();
    void SendZoneScore_5CD6B0();
    int GetLimit_5CE640(unsigned char kind);
    char pad_04[PAD(0x18 - 4, 24)];
    unsigned f18;                 // +0x18
    char pad_1c[0x24 - 0x1c];
    float speed_24;               // +0x24 game speed (0x4E3140)
    char pad_28[PAD(0x34 - 0x28, 16)];
    class RGE_Map* data_34;       // +0x34
    char pad_38[PAD(0x48 - 0x38, 32)];
    short count_48;               // +0x48
    char pad_4a[0x4c - 0x4a];
    SGObj** objs_4c;          // +0x4C
    char pad_50[PAD(0x68 - 0x50, 48)];
    class SGObjMgr* mgr_68;       // +0x68 (0x4E2CD0, 0x4E3140)
    char pad_6c[0x70 - 0x6c];
    class SGCmdMap* cmd_70;       // +0x70 (0x4DF6B0)
    char pad_74[PAD(0x94 - 0x74, 44)];
    short cur_94;                 // +0x94
    char pad_96[PAD(0x1f4 - 0x96, 442)];
    struct { struct { char* name_0; char pad_04[0x2c - 4]; short w2c; char pad_2e[PAD(0x44 - 0x2e, 22)]; }* recs; }*
        tech_1f4;                 // +0x1F4 tech records (0x4E6C30)
    char pad_1f8[PAD(0x200 - 0x1f8, 16)];
    int f200;                     // +0x200 (0x4E0110)
    char pad_204[0x214 - 0x204];
    char map_shown_214;                    // +0x214 map shown
    char f215;                    // +0x215 (0x4E84C0)
};

class TListPanel;
class SGPnl {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04();
    virtual void V_14(int a);
    virtual void V_18(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9,
                      void* a10, void* a11, void* a12, void* a13);
    virtual void V_1C(int x, int y, int w, int h);
    virtual void V_20(int a);
    virtual void s09(); virtual void s0a(); virtual void s0b();
    VS4(s1) VS4(s2) VS4(s3) VS4(s4) VS4(s5) VS4(s6) VS4(s7) VS4(s8) VS4(s9) VS4(s10) VS4(s11) VS4(s12) virtual void sx3c();
    virtual void V_F4(int a);
    virtual void V_F8(int a);
    virtual void V_FC(char* text, int a);
    virtual void s100();
    virtual void V_104();
    virtual void V_108(char* text, int id, int flag);
    void M_4B6C60(int a, char* text, int c, int d, int e, int f, int g, int h, PTRINT i, int j);
    int M_4B7830();
    void Scroll_5C81F0(int cmd);
    void JumpPing_5C3660();       // 0x5C3660 (C_diam_map, the +0x1068 map)
    int Get_5AC760();             // 0x5AC760 (the +0x1138 score panel)
    void SetInt_4B7840(int a);
    void SetRect_5D40F0(int a, int b, int c, int d);
    int M_40B630();
    void SetDisabled_4AF980(int a);
    void Hide_4B70F0();
    void SetObj_5A78A0(PTRINT a);
    void M_4A1CD0();
    void M_4A1E50(int a, int b);
    void LoadMask_443B50(char* name, int id);
    void FreeAnims_5DB200();
    int M_5C07A0();
    int M_5C05A0();
    int GetState_4AF9F0();
    void SelectRadio_4AF870();
    void Clear_4B2AD0();
    void AddText_4B2910(PTRINT a, int b);
    void SetWorld_5D40C0(void* p);
    void SetPlayer_4441C0(void* p);
    void SetPlayer_5A70E0(void* p);
    void M_5A7870(void* p);
    void M_5A6AA0(int color, int a);
    void SetTextColors_4BBA80(int color, int a);
    void SetTextColors_4AF800(int index, int color, int a3);
    int Mode_5C47D0();
    void SetPlayer_5AC660(int kind, int id);
    void ShowMessage_4B6F80(int a, char* text, int id, int flags, int r, int g, int b, PTRINT c, int d, PTRINT e, int f);
    void SetInt_5C47C0(int v);
    void Reset_5C53B0();
    void SetMode_5A7920(int a);
    void ClearMarks_5E2850();
    char* GetCurLineValue_4BD490();
    unsigned char Get_5A7940();
    char* Get_4A2060();           // 0x4A2060 panel name (+0x1C)
    int M_4B2A90();               // 0x4B2A90 (the +0x1124 list)
    char pad_04[PAD(0x38 - 4, 68)];
    int f38;                      // +0x38
    char pad_3c[PAD(0x6c - 0x3c, 92)];
    int active_6c;                      // +0x6C active
};

#include "ui/C_cluster_49F630.hpp"   // the panel system g_panel_system_66ea48

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
extern int g_6542C4;
extern int g_740684;
extern const char g_str_lost_wav_6543C4[];       // "lost.wav" (same literal; see 0x4DB890)

// The +0x10A4 string-table object of the game object (0x539A60 class).
struct T473390Key;
class SGNameTbl {
public:
    T473390Key* Key_473390(int v);   // 0x473390 decoded hotkey record
    int Map_53B3D0(int id);
    int Map_53A960(int id);
    int Map_53AE30(int id);
};
class SGNameGame {
public:
    char* Name_5BCAD0(int id, int a, int b, int c);
};

class SGHelpMap {
public:
    int Hit_445560(int x, int y, short* col, short* row, int* tile);
};


// Views used by the screen draw 0x4DB5A0 / key handler 0x4DC1E0.
#include "gfx/TDrawArea.hpp"   // folded: SGWin
#include "ui/C_vt621F6C.hpp"   // folded: SGDrawPnl

// Game screen (vtable 0x624914, ptr at app+0x149C). The vptr lives in pad_00.
class SGOvPanel_4DA4B0;
class SGUnit_4E7A80;
class TShape;   // ui/T51E7F0Entry.hpp (the 0x51F8B0 cluster)
// vtable 0x624914 (was C_scr_game)
class TRIBE_Screen_Game : public TEasy_Panel {   // panel_ez: the +0x00..+0x483 fields and 87 slots
public:
    void SetCurrChild_4A1DD0(SGPnl* p);
    void ShowGroup_4DA590(int v);
    void Overlap_4DA4B0(SGOvPanel_4DA4B0* p, PTRINT unused, int arg);
    void M_4E4080();
    void FillScores_4E0110();
    void CenterOnSelected_4E40D0();
    void SetPlayer_4DF230(int unused, int id);
    void SetMode_4DF1A0(int a, int b);
    void HideMessage_4E8560();
    void M_4DF990();
    void FreeButtons_4E8020();
    void Set_4A3920(unsigned char a, unsigned char b, unsigned char c,
                    unsigned char d, unsigned char e, unsigned char f);
    void TrackSelected_4DF6B0();
    void ResetTooltip_4E00D0();
    void RefreshResource_4E1850(int res);
    void M_4E8180();
    void M_4E4CE0();
    int HelpActive_4E85F0();
    void MenuKey_4E2C00();
    void CacheAge_4DF830();
    void ResetButtons_4DF9A0();
    void ShowButtons_4DFA20();
    void NextIdleVillager_4E7840();
    void NextIdleMilitary_4E7930();
    SGUnit_4E7A80* FindIdleVillager_4E7A80(int id);
    void HistoryAdd_4E7B90(int v, int which);
    char HistoryHas_4E7C10(int v, int which);
    void HistoryReset_4E7C60(int mode);
    SGUnit_4E7A80* FindIdleMilitary_4E7CA0(int id);
    void M_4E7E40(int cmd);
    void RedrawMapOverlay_4E1800();
    void M_4E1060();
    void M_4E0A40();
    int Draw_4DB5A0();
    void ShowPause_4DB790(int show, char* who);
    void SetChatText_4DF8F0(PTRINT a1, char* text);
    void Tick_4DB890();
    int HandleInput_4DC1E0(int hwnd, unsigned msg, unsigned wp, int lp);
    int M_4A3370(char a1, int a2, int a3, int a4, int a5);
    int Mouse_4DC330(char a1, int a2, int a3, int a4, int a5);
    int MouseUp_4DC3A0(int button, int x, int y, int ctrl, int shift);
    int Wheel_4DC3D0(int a1, int a2, int a3);
    int MouseWheel_4DC440(unsigned msg, unsigned wp, int lp);  // slot +0x80
    void ShowChat_4DC7D0();
    void HideChat_4DC820();
    void AddChat_4DC860(int idx);
    void Sound_4DCB10(char* text, int priv);   // 0x4DCB10 add a line to the chat log
    void SetMessage_4DCB30(char* text, PTRINT a2, int secs, int idx);
    void ClearMessage_4DCBD0(int idx);
    int KeyDown_4DCBF0(int key, int count, int alt, int ctrl, int shift);  // key_down_action
    int Action_4DD780(SGPnl* who, int code, int a, PTRINT b);  // slot +0xC4
    void Command_4DE050(int cmd, PTRINT a, int b);
    void M_4378C0();              // 0x4378C0 (empty, folded)
    void M_408650(PTRINT a);         // 0x408650 (empty, folded)
    void YesNoBoxId_4A5E50(int str, const char* name, int a, int b);
    int M_4A6360(SGPnl* who, PTRINT code, int a, PTRINT b);  // 0x4A6360 panel_ez action
    void M_4E36B0();
    void TogglePause_4E3850();
    void TerrainMusic_4E1E10();
    void UpdateTip_4E1FD0();
    void GetHelpInfo_4E2370(int x, int y);
    PTRINT GetString_4A2140(PTRINT id, char* buf, int len);
    char* GetString_4A2180(int id);
    int TypeName_4DFCC0(int id, int type, char* out);
    int SetButton_4DFDB0(TRIBE_Panel_Button* btn, int a2, int type, int a4, char* text, int id);
    short Button_4DFF50(PTRINT a1, short idx, int frame, int type, int id, int a6, int a7,
                        int a8, int color, char* text, char* text2, int a12);
    void AllOk_4E45B0();
    void ShowScores_4E03B0();
    void Flash_4E6480();
    void ToggleButton_4E6430();
    int Update_4DB730();
    void Draw_4E1AC0();
    void SetActive_514410(int a);
    void ToggleExplored_4E3020();
    void M_4E6070(int mode);
    void M_4E7EC0();
    void M_4E7F70();
    void TechTree_4E80B0();
    void M_4E6520();
    void M_4E65D0();
    void SetPanelMode_4E84C0(char on);
    PTRINT M_4E8510();
    void BusyOff_4A6240();
    void SetMode_4E3F50(char mode);
    void M_4E6160(int a1);
    void M_4E61F0();
    void M_4E2A30();
    void M_4E3440();
    void M_4E3CD0();
    int M_4E4510();
    void M_4E4570();
    void ToggleAllVisible_4E4140();
    void Layout_4E45C0(int show, int width, int height);
    void M_4E29E0();
    void M_4E2A50(PTRINT id);
    void M_4E2CD0();
    void M_4E2D80();
    void M_4E2E60();
    void M_4E2F40();
    void M_4E2F90();
    void M_4E3070();
    void M_4E30C0();
    void StepSpeed_4E3140(int faster);
    void M_4E32D0();
    void M_4E3310(int id);
    void M_4E3360();
    void M_4E33B0();
    void M_4E3F10();
    void M_4E63F0(char a);
    void M_4E3400();
    void M_4E3470();
    void Map_4E34C0(int show, int mode);
    void M_4E35D0();
    void SetMapMode_4E3620(int mode);
    void M_4E3650(int a, int b);
    void M_4E3740();
    void M_4E3760();
    void M_4E37F0();
    void M_4E3960(int a);
    void M_4E39D0(PTRINT id);
    void M_4E3AB0(int idx);
    void M_4E3D00(PTRINT id, short n);
    void M_4E4030();
    void M_4E41A0();
    void M_4E4230();
    void M_4E4280(int a);
    void M_4E42B0();
    void M_4E4330();
    void M_4E43A0();
    void M_4E4490();
    void M_4E5E40(int cmd, PTRINT arg);
    void M_4E5F60(int a);
    void M_4E6280();
    void M_4E6340();
    void SetStatusText_4DF960(int a, char* text, int c, int d);
    char* M_4DFA70(char* out, void* rec, int type, int id);
    short SlotIndex_4DFC90(unsigned char id);
    void M_4E68A0();
    void M_4E6680();
    void M_4E6A90();
    void M_4E6BA0();
    void M_4E6C30();
    void ResetButtons_4E6C10();
    short SetupButton_4DFF50(PTRINT a1, short a2, short a3, int a4, int a5, int a6, int a7, int a8, int a9, PTRINT a10, PTRINT a11, int a12);
    void M_4E8570();

#define GS_VIEW SGPnl
#define GS_MAP SGPnl
#define GS_PNL SGPnl
#define GS_BTN TRIBE_Panel_Button
#define GS_BTN_10EC SGPnl
#define GS_PNL_1124 TRIBE_Panel_Button
#define GS_TIM SGPnl
#define GS_OVL SGOverlay_11A0
#define GS_TXT SGPnl
#define GS_WORLD SGGame
#define GS_SOUND SGSound
#define GS_MSG SGPnl
#include "ui/game_screen_fields.inc"
    TRIBE_Screen_Game* D_4D9AF0(int flags);   // 0x4D9AF0 scalar deleting dtor
    void RefreshHelp_4DA260();    // re-apply the button help strings
    void Hook_4DA4A0(int a1);
    int Resize_4A11F0(int w, int h);
    int M_4DA600(int w, int h);  // slot +0x50 resize
    void M_4DC7B0(PTRINT a1, int a2);
    PTRINT Get_4E8530();
    PTRINT Get_4E8540();
    PTRINT Get_4E8550();
    void SetInt_4E8610(int v);
    int Get_4E8270(int index);
    void Set_4E8290(unsigned char a, unsigned char b);
    void ScrollChat_4E82B0(int dir);
    char Check_4E8230(int a2);
};
