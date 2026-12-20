// C_scr_game — recovered game-screen class (skeleton: Source/skeleton/ui/
// C_scr_game_<vtable>.h). This TU carries the 5-byte tail-jump thunk into the
// thiscall target at 0x4A22A0. The target is a placeholder until its class TU
// carries the body.
#pragma once

#include "Function.hpp"
#include "guest_ptr.hpp"
#include "ui/T4A22A0.hpp"
#include "ui/T51E7F0Entry.hpp"
#include "sim/C_tpnl_btn.hpp"

// Views of the objects 0x4DB890 (per-frame game-screen tick) touches.
#define VS4(n) virtual void n##a(); virtual void n##b(); virtual void n##c(); virtual void n##d();

struct SRec1224;
class SGOverlay_11A0 { public: void SelectTool_4CD0F0(int a1, int a2); };   // C_vt623C5C

struct SGPlayer {
#ifndef MATCHED_NATIVE
    VS4(s0) VS4(s1) VS4(s2) VS4(s3) VS4(s4) VS4(s5) VS4(s6) VS4(s7) VS4(s8) VS4(s9)
    virtual void s28(); virtual void s29();
    virtual char V_A8(int* out0, int* out1, int a, int b, int c, int d, char e, int f); // +0xA8
#else
    char vptr_00[4];              // guest layout: no native vptr
#endif
    void M_5A3EE0();              // 0x5A3EE0
    void M_5A3E00();              // 0x5A3E00
    char pad_04[0x74 - 4];
    void** objs_74;               // +0x74 object pointer array indexed by entry word
    struct SGObjList* list_78;    // +0x78 owned objects (0x4E0A40)
    char pad_7c[0x9c - 0x7c];
    int f9c;                      // +0x9C interface loaded
    char pad_a0;
    unsigned char civ_a1;         // +0xA1 interface style (1..3)
    char type_a2;                 // +0xA2
    char pad_a3[0xa8 - 0xa3];
    struct { char pad[0xc]; float fc; char pad_10[0x18 - 0x10]; float f18;
             char pad_1c[0x10c - 0x1c]; float f10c;
             char pad_110[0x148 - 0x110]; float f148;
             char pad_14c[0x17c - 0x14c]; float f17c; }* attr_a8; // +0xA8
    char pad_ac[0x155 - 0xac];
    unsigned char b155;           // +0x155 interface set
    char pad_156[0x158 - 0x156];
    struct { int f0; int id_4; }* color_158; // +0x158 player colour (+4 = colour index, 0x4E1060)
    char pad_15c[0x1a4 - 0x15c];
    int id_1a4;                   // +0x1A4
    GPTR(struct SGSelObj) grp_1a8[41]; // +0x1A8 selected objects
    int val_24c;                  // +0x24C selection count
    char pad_250[0x102c - 0x250];
    class TB5Tech* tech_102c;     // +0x102C tech tree (0x4E6C30)
    char CommonClass_4ADCB0();              // 0x4ADCB0
    int M_4ADC10(int kind);       // 0x4ADC10
    int HasId16_4ADBC0(int kind);       // 0x4ADBC0
    int HasId_4ADB70(int kind);       // 0x4ADB70
    void GetCost_59E300(short id, int a, short* p0, short* p1, short* p2, short* p3, short* p4,
                  short* p5, float f);  // 0x59E300
    void SetPos_4ACA30(float x, float y, int force);   // 0x4ACA30
    void Set_4ACA10(unsigned short a, unsigned short b); // 0x4ACA10
    int Count_5A4E00(int a, int b); // 0x5A4E00
    int Has_5A4D40(unsigned char res, int a, int b); // 0x5A4D40
    int M_5A4D90(int id, int* out, int a, int b);    // 0x5A4D90
    void List_59E910(struct SRec1224** list, short* count, short a); // 0x59E910
    void List_59E740(struct SRec1224** list, short* count, short a); // 0x59E740
};

// Records at this->f1224 (stride 0x28) used by 0x4E68A0.
struct SRec1224 {
    int f0;                       // +0x0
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
    char pad_00[0xc];
    short f_c;                    // +0xC
    short f_e;                    // +0xE
    short id_10;                  // +0x10
    char pad_12[0x5a - 0x12];
    unsigned char b5a;            // +0x5A
    char pad_5b[0x97 - 0x5b];
    unsigned char type_97;        // +0x97
    char pad_98[0xac - 0x98];
    int f_ac;                     // +0xAC
    char pad_b0[0x182 - 0xb0];
    unsigned char id_182;         // +0x182
    char pad_183[0x1c2 - 0x183];
    short f1c2;                   // +0x1C2
};

#include "app/ProgInfo.hpp"   // folded: S447E00Cfg, E5DF_Cfg, E5DF_KCfg, T459400Cfg, T451A60Cfg, V62CEE8_Cfg, S421FSub, SGOpts, T4ECF80Deep, T4EE340Cfg, T4EF220Cfg, T41C330Cfg, CfgE2D0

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
    void StopAll_520F10();
    int LoadEx_521090(char* name, int a, int b, int c);   // 0x521090
    void Release_521470(int id);                           // 0x521470
    void Play_5215F0(int id);                           // 0x5215F0
    void Stop_521720(int id);                           // 0x521720
};

struct SGPoint { int x; int y; };


#include "game/C_global_66451C.hpp"   // g_664520 (SGWorld view merged)
#include "game/C_cluster_423AC0.hpp"   // its +0x1610 object (SGPly2 view merged)
#include "game/S438120.hpp"            // its +0x15F8 object (SGTbl view merged)

class SGScore { public: int Get_4A2060(); };   // the player's +0x84 score object (0x4A2060: +0x1C)
class SGObj { public: char M_4AD440(int index); char pad[0x84]; SGScore* score_84; char pad_88[0x98 - 0x88];
    int f98; char pad_9c[0xa2 - 0x9c]; char state_a2;
    char pad_a3[0x154 - 0xa3]; char b154; char pad_155[0x158 - 0x155];
    struct { int f0; int id_4; }* color_158;   // +0x158 player colour (+4 = colour index)
    char pad_15c[0xa1c - 0x15c]; short sa1c; char pad_a1e[0x166c - 0xa1e]; float f166c; float f1670; };
struct SGGameData { char pad[0x8ea8]; short count_8ea8; char pad_8eaa[0x8ecd - 0x8eaa]; unsigned char b8ecd; unsigned char b8ece; };
class SGCiv { public: char* Name_520030(); };
// Player records at SGGameData+0 (stride 0x1A0), used by 0x4E1E10.
struct SGPlyRec { char pad[0x8c]; char active_8c; char pad_8d[0xb0 - 0x8d]; SGCiv* civ_b0; char pad_b4[0xd9 - 0xb4]; unsigned char terr_d9; char pad_da[0x1a0 - 0xda]; };

class SGObjMgr {
public:
    void Select_58E080(void* obj);
    void SetSpeed_58DF50(float speed);
    void Poll_43A720();
    void M_58E590(void* obj, int id, short n);
    void M_58E990(int obj);
};
class SGCmdMap {
public:
    void Move_5247B0(int a, int x, int y, int z);
    void M_5247E0(int a, int on);
    void Remove_5246F0(int id);   // 0x5246F0
};
// The player's selected object as 0x4DF6B0 reads it.
struct SGSelMaster {
#ifndef MATCHED_NATIVE
    VS4(s0) VS4(s1) VS4(s2)
    virtual void V_30(int a);     // +0x30
#else
    char vptr_00[4];              // guest layout: no native vptr
#endif
    char type_4;                  // +0x04
    char pad_05[0x10 - 0x05];
    short id_10;                  // +0x10 (0x54 = market, 0x4E1850)
    char pad_12[0x16 - 0x12];
    short id_16;                  // +0x16 class (0x4E4CE0)
    char pad_18[0x30 - 0x18];
    unsigned char b30;            // +0x30 (0x4E6C30)
    char pad_31[0x97 - 0x31];
    unsigned char type_97;        // +0x97
    char pad_98[0x200 - 0x98];
    char b200;                    // +0x200
};
struct SGOrder { char pad[0x169]; unsigned char stance_169; };  // 0x52BDA0 record
struct SGSelObj;
struct SGSelList { GPTR(GPTR(SGSelObj)) items; int count; };
struct SGSelObj {
#ifndef MATCHED_NATIVE
    VS4(s00) VS4(s01) VS4(s02) VS4(s03) VS4(s04) VS4(s05) VS4(s06) VS4(s07) VS4(s08) VS4(s09)
    VS4(s10) VS4(s11) VS4(s12) VS4(s13) VS4(s14) VS4(s15) VS4(s16) VS4(s17) VS4(s18) VS4(s19)
    VS4(s20) VS4(s21) VS4(s22) VS4(s23) VS4(s24) VS4(s25) VS4(s26) VS4(s27) VS4(s28) VS4(s29)
    VS4(s30) VS4(s31) VS4(s32) virtual void s84(); virtual void s85();
    virtual int V_218();          // +0x218
    VS4(t00) VS4(t01) VS4(t02) VS4(t03) VS4(t04) VS4(t05) VS4(t06) VS4(t07) VS4(t08) VS4(t09)
    VS4(t10) virtual void t11(); virtual void t12(); virtual void t13();
    virtual int V_2D8();          // +0x2D8
    VS4(u00) VS4(u01) VS4(u02) VS4(u03) VS4(u04) VS4(u05) VS4(u06) VS4(u07) VS4(u08)
    virtual void V_36C(short* a, short* b, short* c, int d, int e);  // +0x36C
#else
    void* vptr;
#endif
    SGOrder* M_52BDA0();          // 0x52BDA0
    int M_52C040();               // 0x52C040
    int f4;                       // +0x04
    SGSelMaster* master_8;        // +0x08
    void* owner_c;                // +0x0C
    char pad_10[0x24 - 0x10];
    GPTR(struct SGSelList) list_24;  // +0x24 {items, count}
    char pad_28[0x48 - 0x28];
    unsigned char b48;            // +0x48 state (0x4E6C30)
    char pad_49[0x184 - 0x49];
    unsigned char b184;           // +0x184
    char pad_185[0x1dc - 0x185];
    struct { short type; short count; }* queue_1dc;  // +0x1DC (0x4E6C30)
    char pad_1e0[0x1e2 - 0x1e0];
    short queue_n_1e2;            // +0x1E2
    char pad_1e4[0x1fc - 0x1e4];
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
    char pad_04[0x18 - 4];
    unsigned f18;                 // +0x18
    char pad_1c[0x24 - 0x1c];
    float speed_24;               // +0x24 game speed (0x4E3140)
    char pad_28[0x34 - 0x28];
    SGGameData* data_34;          // +0x34
    char pad_38[0x48 - 0x38];
    short count_48;               // +0x48
    char pad_4a[0x4c - 0x4a];
    SGObj** objs_4c;          // +0x4C
    char pad_50[0x68 - 0x50];
    class SGObjMgr* mgr_68;       // +0x68 (0x4E2CD0, 0x4E3140)
    char pad_6c[0x70 - 0x6c];
    class SGCmdMap* cmd_70;       // +0x70 (0x4DF6B0)
    char pad_74[0x94 - 0x74];
    short cur_94;                 // +0x94
    char pad_96[0x1f4 - 0x96];
    struct { struct { int f0; char pad_04[0x2c - 4]; short w2c; char pad_2e[0x44 - 0x2e]; }* recs; }*
        tech_1f4;                 // +0x1F4 tech records (0x4E6C30)
    char pad_1f8[0x200 - 0x1f8];
    int f200;                     // +0x200 (0x4E0110)
    char pad_204[0x214 - 0x204];
    char f214;                    // +0x214 map shown
    char f215;                    // +0x215 (0x4E84C0)
};

class C_pnl_lst;
class SGPnl {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04();
    virtual void V_14(int a);
    virtual void V_18(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9,
                      int a10, int a11, int a12, void* a13);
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
    void M_4B6C60(int a, char* text, int c, int d, int e, int f, int g, int h, int i, int j);
    int M_4B7830();
    void Scroll_5C81F0(int cmd);
    void JumpPing_5C3660();       // 0x5C3660 (C_diam_map, the +0x1068 map)
    int Get_5AC760();             // 0x5AC760 (the +0x1138 score panel)
    void SetInt_4B7840(int a);
    void SetRect_5D40F0(int a, int b, int c, int d);
    int M_40B630();
    void SetDisabled_4AF980(int a);
    void Hide_4B70F0();
    void SetObj_5A78A0(int a);
    void M_4A1CD0();
    void M_4A1E50(int a, int b);
    void LoadMask_443B50(char* name, int id);
    void FreeAnims_5DB200();
    int M_5C07A0();
    int M_5C05A0();
    int M_4AF9F0();
    void SelectRadio_4AF870();
    void Clear_4B2AD0();
    void AddText_4B2910(int a, int b);
    int M_4B28B0(int a);
    void SetWorld_5D40C0(void* p);
    void SetPlayer_4441C0(void* p);
    void SetPlayer_5A70E0(void* p);
    void M_5A7870(void* p);
    void M_5A6AA0(int color, int a);
    void SetTextColors_4BBA80(int color, int a);
    void SetTextColors_4AF800(int index, int color, int a3);
    int Mode_5C47D0();
    void SetPlayer_5AC660(int kind, int id);
    void ShowMessage_4B6F80(int a, char* text, int id, int flags, int r, int g, int b, int c, int d, int e, int f);
    void SetInt_5C47C0(int v);
    void Reset_5C53B0();
    void SetMode_5A7920(int a);
    void ClearMarks_5E2850();
    char* GetCurLineValue_4BD490();
    unsigned char Get_5A7940();
    char* Get_4A2060();           // 0x4A2060 panel name (+0x1C)
    int M_4B2A90();               // 0x4B2A90 (the +0x1124 list)
    char pad_04[0x38 - 4];
    int f38;                      // +0x38
    char pad_3c[0x6c - 0x3c];
    int f6c;                      // +0x6C active
    char pad_70[0xf8 - 0x70];
    void* field_f8;               // +0xF8 child panel
    void* field_fc;               // +0xFC
    C_pnl_lst* field_100;              // +0x100 row owner
};

#include "ui/C_cluster_49F630.hpp"   // the panel system g_66EA48

#include "sim/C_vt62C1E0.hpp"   // game object g_6645c4
extern int g_6542C4;
extern int g_740684;
extern int g_6645B4;
extern const char g_6543C4[];       // "lost.wav" (same literal; see 0x4DB890)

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
class SGUnit_4E7A80;
class C_cluster_51F8B0;
class C_scr_game {
public:
    void SetCurrChild_4A1DD0(SGPnl* p);
    void ShowGroup_4DA590(int v);
    void Overlap_4DA4B0(SGOvPanel_4DA4B0* p, int unused, int arg);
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
    void SetChatText_4DF8F0(int a1, char* text);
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
    void Sound_4DCB10(int a1, int a2);
    void SetMessage_4DCB30(char* text, int a2, int secs, int idx);
    void ClearMessage_4DCBD0(int idx);
    int KeyDown_4DCBF0(int key, int count, int alt, int ctrl, int shift);  // key_down_action
    int Action_4DD780(SGPnl* who, int code, int a, int b);  // slot +0xC4
    void Command_4DE050(int cmd, int a, int b);
    void M_4378C0();              // 0x4378C0 (empty, folded)
    void M_408650(int a);         // 0x408650 (empty, folded)
    int M_4A0CD0(int hwnd, unsigned msg, unsigned wp, int lp);
    void YesNoBoxId_4A5E50(int str, const char* name, int a, int b);
    int M_4A6360(SGPnl* who, int code, int a, int b);  // 0x4A6360 panel_ez action
    void M_4E36B0();
    void TogglePause_4E3850();
    void TerrainMusic_4E1E10();
    void UpdateTip_4E1FD0();
    void GetHelpInfo_4E2370(int x, int y);
    int GetString_4A2140(int id, char* buf, int len);
    char* GetString_4A2180(int id);
    int TypeName_4DFCC0(int id, int type, char* out);
    int SetButton_4DFDB0(C_tpnl_btn* btn, int a2, int type, int a4, char* text, int id);
    short Button_4DFF50(int a1, short idx, int frame, int type, int id, int a6, int a7,
                        int a8, int color, char* text, char* text2, int a12);
    void M_4E45B0();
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
    int M_4E8510();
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
    void M_4E2A50(int id);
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
    void M_4E39D0(int id);
    void M_4E3AB0(int idx);
    void M_4E3D00(int id, short n);
    void M_4E4030();
    void M_4E41A0();
    void M_4E4230();
    void M_4E4280(int a);
    void M_4E42B0();
    void M_4E4330();
    void M_4E43A0();
    void M_4E4490();
    void M_4E5E40(int cmd, int arg);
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
    short SetupButton_4DFF50(int a1, short a2, short a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12);
    void M_4E8570();

    char pad_0[0xC];
    int f_c;  // +0xC
    char pad_10[0x4];
    int w_14;                     // +0x14
    int h_18;                     // +0x18
    char pad_1c[0x20 - 0x1c];
    SGWin* win_20;                // +0x20 render area (hwnd at +4)
    char pad_24[0x38 - 0x24];
    int redraw_38;                // +0x38
    int curr_child_3c;                      // +0x3C focused child panel
    SGDrawPnl* parent_40;         // +0x40
    void *f_44;  // +0x44
    void *f_48;  // +0x48
    void *f_4c;  // +0x4C
    void *f_50;  // +0x50
    void *f_54;  // +0x54
    SGDrawNode* children_58;      // +0x58
    char pad_5c[0x6c - 0x5c];
    int active_6c;                // +0x6C
    int visible_70;               // +0x70
    char pad_74[0x78 - 0x74];
    int have_focus_78;                      // +0x78
    char pad_7c[0x84 - 0x7c];
    int drawing_84;               // +0x84
    char pad_88_2[0xCC];
    C_scr_game *f_154;  // +0x154
    char pad_158_2[0xB0];
    void *f_208;  // +0x208
    void *f_20c;  // +0x20C
    char pad_210[0x180];
    C_scr_game *f_390;  // +0x390
    char pad_394_2[0xC8];
    void *f_45c;  // +0x45C
    void *f_460;  // +0x460
    char pad_464[0xC];
    unsigned char modal_470;           // +0x470 modal (0x4E2C00)
    char pad_471[0x1F];
    void *f_490;  // +0x490
    char pad_494[0x350];
    int f_7e4;  // +0x7E4
    int f_7e8;  // +0x7E8
    int f_7ec;  // +0x7EC
    int f_7f0[5];  // +0x7F0
    int f_804[5];  // +0x804
    char pad_818[0x14];
    int mode_82c;                 // +0x82C map mode (0x4E34C0)
    int arr_830[250];             // +0x830 reset table (1000 bytes)
    int field_c18;                // +0xC18
    int arr_c1c[250];             // +0xC1C reset table (1000 bytes)
    int field_1004;               // +0x1004
    T51E7F0Entry* shape_1008;     // +0x1008 background shape (0x4E1AC0)
    T51E7F0Entry* shape_100c;     // +0x100C
    char pad_1010[0x1014 - 0x1010];
    T51E7F0Entry* shape_1014;     // +0x1014
    T51E7F0Entry* shape_1018;     // +0x1018
    int f101c;                    // +0x101C
    int research_shape_1020;                    // +0x1020 research button shape (0x4E6C30)
    int train_shape_1024;                    // +0x1024 train button shape
    int arr_1028[6];              // +0x1028 (0x4E68A0 button index table)
    int btn_bg_shape_1040;                    // +0x1040 button background shape
    int f1044;                    // +0x1044 (0x4E6480 button value)
    char pad_1048[0x104c - 0x1048];
    int f104c;                    // +0x104C (0x4E4CE0 button shape)
    T51E7F0Entry* shape_1050;     // +0x1050 overlay shape (0x4E1AC0)
    T51E7F0Entry* shape_1054;     // +0x1054 ovl2.shp score-row icons (0x4E03B0)
    T51E7F0Entry* shape_1058;     // +0x1058 button shapes for 800 wide
    T51E7F0Entry* shape_105c;     // +0x105C 1024
    T51E7F0Entry* shape_1060;     // +0x1060 1280
    SGPnl* view_1064;         // +0x1064
    SGPnl* map_1068;          // +0x1068
    SGPnl* pnl_106c;          // +0x106C
    SGPnl* pnl_1070;          // +0x1070
    C_tpnl_btn* btn_1074[29];  // +0x1074
    C_tpnl_btn* pnl_10e8;      // +0x10E8
    SGPnl* pnl_10ec;          // +0x10EC
    C_tpnl_btn* pnl_10f0;      // +0x10F0
    C_tpnl_btn* pnl_10f4;
    C_tpnl_btn* pnl_10f8;
    C_tpnl_btn* pnl_10fc;
    C_tpnl_btn* pnl_1100;
    C_tpnl_btn* pnl_1104;
    char pad_1108_2[0x4];
    C_cluster_51F8B0 *shape_110c;  // +0x110C aka f_110c
    int f_1110;  // +0x1110
    char pad_1114[0x4];
    SGPnl* pnl_1118;          // +0x1118
    SGPnl* pnl_111c;          // +0x111C
    SGPnl* pnl_1120;          // +0x1120
    C_tpnl_btn* pnl_1124;      // +0x1124
    SGPnl* pnl_1128;          // +0x1128
    char pad_112c[0x1130 - 0x112c];
    SGPnl* pnl_1130;          // +0x1130
    SGPnl* pnl_1134;          // +0x1134
    SGPnl* pnl_1138;          // +0x1138 (0x4E84C0)
    SGPnl* pnl_113c[10];      // +0x113C player score rows (0x4E0110)
    SGPnl* pnl_1164;
    SGPnl* pnl_1168;
    SGPnl* pnl_116c;
    SGPnl* pnl_1170;
    SGPnl* pnl_1174;
    SGPnl* pnl_1178;
    SGPnl* chat_117c[8];          // +0x117C chat lines (0x4E82B0)
    int chat_n_119c;              // +0x119C chat line count
    SGOverlay_11A0* ovl_11a0;     // +0x11A0 (0x4DF1A0)
    SGPnl* pnl_11a4;          // +0x11A4 (0x4DF830 age/attr label)
    SGPnl* pnl_11a8;          // +0x11A8
    SGPnl* pnl_11ac;          // +0x11AC (0x4E30C0)
    union {
        SGPnl* rows_11b0[15];     // +0x11B0 unit-count rows, filled from [14] down (0x4E0A40)
        struct { char pad_11b0[0x11e8 - 0x11b0]; int f11e8; };  // +0x11E8
    };
    char pad_11ec[0x11f4 - 0x11ec];
    SGPnl* pnl_11f4[3];       // +0x11F4
    SGGame* game_1200;        // +0x1200
    unsigned interval_1204;       // +0x1204
    unsigned last_1208;           // +0x1208
    unsigned interval_120c;       // +0x120C
    unsigned last_1210;           // +0x1210
    int player_1214;              // +0x1214
    short val_1218;               // +0x1218
    char pad_121a[0x121c - 0x121a];
    SRec1224* f121c;              // +0x121C record list (0x4E6C30)
    SRec1224* f1220;              // +0x1220 record list (0x4DCBF0)
    SRec1224* f1224;              // +0x1224 record list (0x4E68A0)
    char pad_1228[0x122c - 0x1228];
    short count_122c;             // +0x122C
    short count_122e;             // +0x122E (+0x1220 count)
    short count_1230;             // +0x1230 (+0x121C count)
    short f_1232;  // +0x1232
    short f_1234;  // +0x1234
    char pad_1236[0x92];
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
    int civ_170c;                 // +0x170C interface style in use
    int width_1710;               // +0x1710 screen width it was built for
    unsigned time_1714;           // +0x1714
    int pending_1718;             // +0x1718
    int chat_shown_171c;          // +0x171C chat lines in use (0x4DC860)
    unsigned interval_1720;       // +0x1720
    unsigned last_1724;           // +0x1724
    int f_1728;  // +0x1728
    unsigned long f_172c;  // +0x172C
    int f1730;                    // +0x1730
    int mapmode_1734;             // +0x1734 (0x4E34C0)
    int f_1738;  // +0x1738
    int f_173c;  // +0x173C
    int f_1740;  // +0x1740
    int f_1744;  // +0x1744
    int f_1748;  // +0x1748
    int f_174c;  // +0x174C
    int f_1750;  // +0x1750
    int f_1754;  // +0x1754
    int f_1758;  // +0x1758
    int cheat_len_175c;           // +0x175C typed cheat length (0x4DCBF0)
    char cheat_1760[0x34];        // +0x1760 typed cheat text
    int f1794;                    // +0x1794
    unsigned interval_1798;       // +0x1798
    unsigned last_179c;           // +0x179C
    int f17a0;                    // +0x17A0
    int over_17a4;                // +0x17A4
    int won_17a8;                 // +0x17A8
    SGSound* sound_17ac;      // +0x17AC
    unsigned time_17b0;           // +0x17B0 last speed change (0x4E3140)
    unsigned time_17b4;           // +0x17B4 last 0x4E3850 run
    char f17b8;                   // +0x17B8 (0x4DB730: run 0x4E6430)
    char pad_17b9[0x17bc - 0x17b9];
    unsigned f17bc;               // +0x17BC last 0x4E6430 toggle
    unsigned flash_17c0;          // +0x17C0 last button flash (0x4E6480)
    int f17c4;                    // +0x17C4
    int chat_end_17c8;            // +0x17C8 scrolled to the end (0x4E82B0)
    int chat_reset_17cc;          // +0x17CC
    char pad_17d0[0x17d4 - 0x17d0];
    int chat_last_17d4;           // +0x17D4 newest chat line
    int f_17d8;  // +0x17D8
    int f_17dc;  // +0x17DC
    int chat_pos_17e0;            // +0x17E0 first shown chat line
    unsigned char chat_jump_17e4; // +0x17E4
    char pad_17E5[0x3];
    int f_17e8;  // +0x17E8
    int last_idle_vill_17ec;                    // +0x17EC last idle villager id (0x4E7A80)
    int last_idle_mil_17f0;                    // +0x17F0 last idle military id (0x4E7CA0)
    int f_17f4;  // +0x17F4
    char f_17f8;  // +0x17F8
    unsigned char field_17f9;   // +0x17F9
    unsigned char field_17fa;   // +0x17FA
    char pad_17FB[0x1];
    int f_17fc;  // +0x17FC
    unsigned long f_1800;  // +0x1800
    int track_1804;               // +0x1804 terrain music track id
    int f_1808;  // +0x1808
    unsigned char f_180c;  // +0x180C
    unsigned char f_180d;  // +0x180D
    unsigned char f_180e;  // +0x180E
    char pad_180F[0x5];
    int f1814;                    // +0x1814
    int f1818;                    // +0x1818
    C_scr_game* D_4D9AF0(int flags);   // 0x4D9AF0 scalar deleting dtor
    void RefreshHelp_4DA260();    // re-apply the button help strings
    void M_4DA4A0(int a1);
    int Resize_4A11F0(int w, int h);
    int M_4DA600(int w, int h);  // slot +0x50 resize
    void M_4DC7B0(int a1, int a2);
    int Get_4E8530();
    int Get_4E8540();
    int Get_4E8550();
    void SetInt_4E8610(int v);
    int Get_4E8270(int index);
    void Set_4E8290(unsigned char a, unsigned char b);
    void ScrollChat_4E82B0(int dir);
    char Check_4E8230(int a2);
};
