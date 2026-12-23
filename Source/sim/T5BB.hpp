// T5BB — authoritative view header for the multi-player game's scene, player,
// menu and unit/obj subobjects. Previously declared twice in
// sim/C_vt62C1E0.cpp: the T5BB_* set (scene at +0x41C, menu at +0x1B0) and the
// duplicate T5BBD40World/T5BBD40Player views, which are merged here.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "globals.hpp"

class TPanelSystem;

#include "crt/win32_imports.hpp"
class T5BB_Cfg { public: void Receive_433ED0(); };
#include "game/C_global_66451C.hpp"   // folded: C_cluster_42A6A0, T5B88C0Cfg, T5B8260Cfg, T5BB_Game, T5BBD40Cfg
class T5BB_Text { public: void SetText_4FFDE0(char* text); };
class T5BB_Menu {
public:
    int M_42F640();
    int Get_42D470();
    int IsHumanPlayer_42D610(PTRINT index);
    char* PlayerLabel_425530(int index);
};
class T5BB_Player {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void Update_10();
    int Get_48F970();
    void M_5A19A0();
    void SetTwo_4ACBA0();
    char pad_04[PAD(0x98 - 0x04, 184)];
    char* field_98;               // +0x98 (session player name)
};
extern "C" void sub_556D50(int a1, int a2, PTRINT a3);
class T5BB_Unit { public: int IsPlaying_520C40(); void Stop_520BA0(); };
#include "ui/C_cluster_51FB60.hpp"   // folded: T5BB_Obj
class T5BB_Scene {
public:
    char pad_00[PAD(0x38, 72)];
    short count_38;               // +0x38
    RGE_Sound** objs_3c;           // +0x3C
    char pad_40[PAD(0x48 - 0x40, 16)];
    short count_48;               // +0x48
    T5BB_Player** players_4c;     // +0x4C
    char pad_50[PAD(0x94 - 0x50, 116)];
    short field_94;               // +0x94 local player index
    char pad_96[PAD(0x1f8 - 0x96, 450)];
    PTRINT field_1f8;                // +0x1F8
    void InitScripts_5C9A50();
    void UnpackScripts_5C9B90();
    void ResetScripts_5C9DC0();
};
class T5BB_Ui { public: void Tick_4DB890(); };
class T5B4B10Obj;
extern T5B4B10Obj* g_movie_75ff3c;
#define GAME_5BB g_comm_handler_664520
#define PANELS_5BB (&g_panel_system_66ea48)
#define MENU_5BB ((T5BB_Menu*)comm_1B0)
#define SCENE_5BB ((T5BB_Scene*)world_41C)
