// C_diam_map — recovered diamond-map class (skeleton: Source/skeleton/sim/
// C_diam_map_<vtable>.h). This TU carries the sim-side 5-byte tail-jump thunk
// into the thiscall target at 0x443A70. The target is a placeholder until its
// class TU carries the body.
#pragma once

#include "Function.hpp"

class C_vt61E8A0;   // game/C_vt61E8A0.hpp (world +0x68 command issuer)
struct DmWorld;

class T443A70 {
public:
    void Init_443A70();
};

class DmPlayer;

// Shapes seen by draw_objects 0x5C3730 (layout from that body only).
struct DmMaster {
    char pad_00[4];
    unsigned char kind_04;        // +0x04
    char pad_05[0x10 - 5];
    short id_10;                  // +0x10
    char pad_12[0x16 - 0x12];
    short type_16;                // +0x16
    char pad_18[0x6d - 0x18];
    unsigned char show_fogged_6d; // +0x6D draw when only explored
    char pad_6e[0x96 - 0x6e];
    unsigned char kind_96;        // +0x96 (4 = wall-like: tints the minimap tile)
    unsigned char class_97;       // +0x97
    unsigned char color_98;       // +0x98
    char pad_99[0x200 - 0x99];
    unsigned char flags_200;      // +0x200
};

class DmSub24 {
public:
    int pad_00;
    int count_04;
    int Collect_49AEB0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9);
};

// Action object returned by a unit's 0x52BDA0 getter.
class DmAct { public: int Order_412BD0(); };
// Record returned by the world's 0x5EB0F0 lookup.
struct DmGroup { char pad_00[0x33c]; int kind_33c; };

class DmObj {
public:
    virtual void Del();
    virtual void v004();
    virtual void Destroy_526CA0();
    virtual void Draw_0C();
    virtual void DrawShadow_10();
    virtual void DrawObj_14();
    virtual void DrawPost_18();
    virtual void DrawPre_1C();
    virtual void DrawBox_20();
    virtual void Update_4088C0();
    virtual void UpdateDamage_28();
    virtual void v02c();
    virtual void v030();
    virtual void Unplace_34();
    virtual void SetLocation_48CF00();
    virtual void SetZ_52A340();
    virtual void SetGraphic_52A380();
    virtual void SpriteGraphic_44();
    virtual void v048();
    virtual void v04c();
    virtual void SetHp_50();
    virtual void AddHp_54();
    virtual void MulHp_58();
    virtual void v05c();
    virtual void v060();
    virtual void SetState_52AC50();
    virtual void NotifyVis_68();
    virtual void TrackVis_6C();
    virtual void v070();
    virtual void ZeroHp_74();
    virtual void Damage_78();
    virtual void Sum_7C();
    virtual void Turn_48E940();
    virtual void v084();
    virtual void Set_52B330();
    virtual void SetAttr_52B350();
    virtual void v090();
    virtual void Heal_94();
    virtual void v098();
    virtual void v09c();
    virtual void v0a0();
    virtual void v0a4();
    virtual void v0a8();
    virtual void v0ac();
    virtual void v0b0();
    virtual void v0b4();
    virtual void Wrap_408660();
    virtual void Wrap_408670();
    virtual void v0c0();
    virtual void Corpse_529AB0();
    virtual void v0c8();
    virtual void AddWorker_CC();
    virtual void Dec_41A410();
    virtual void v0d4();
    virtual void v0d8();
    virtual void CanAttach_DC();
    virtual void Attach_E0();
    virtual void v0e4();
    virtual void Attach_E8();
    virtual void Detach_EC();
    virtual void Explore_F0();
    virtual void Unexplore_F4();
    virtual void Spans_F8();
    virtual void v0fc();
    virtual void v100();
    virtual char V104();
    virtual void SetByte_52BC90();
    virtual void Get_407B90();
    virtual void Get_407C70();
    virtual void Angle_407C80();
    virtual void Get_48E2D0();
    virtual void Get_474800();
    virtual void Get_4747F0();
    virtual void v124();
    virtual void v128();
    virtual void v12c();
    virtual void CanStand_48D680();
    virtual void CanStand_48D580();
    virtual void v138();
    virtual void Get_407BB0();
    virtual void v140();
    virtual void v144();
    virtual void SetByte_48E330();
    virtual void v14c();
    virtual char V150();
    virtual void v154();
    virtual void v158();
    virtual void v15c();
    virtual void Get_408BC0();
    virtual char V164();
    int id_04;                    // +0x04
    DmMaster* master_08;          // +0x08
    DmPlayer* owner_0c;    // +0x0C
    char pad_10[0x1c - 0x10];
    void* tile_1c;              // +0x1C
    char pad_20[0x24 - 0x20];
    DmSub24* sub_24;              // +0x24
    char pad_28[0x36 - 0x28];
    unsigned char selected_36;       // +0x36
    char pad_37[0x38 - 0x37];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    char pad_44[0x48 - 0x44];
    unsigned char object_state_48;      // +0x48
    char pad_49[0x4e - 0x49];
    unsigned char kind_4e;        // +0x4E (0x19 = player-tinted marker)
    char pad_4f[0x78 - 0x4f];
    int group_78;                 // +0x78 group id (-1 = none)
    char pad_7c[0xc0 - 0x7c];
    int vis_mask_c0;              // +0xC0
    unsigned char kind_c4;        // +0xC4
    unsigned char color_c5;       // +0xC5
    char pad_c6[0x1f0 - 0xc6];
    int garrison_1f0;             // +0x1F0
    char pad_1f4[0x1fc - 0x1f4];
    int target_1fc;               // +0x1FC
    float tx_200;                 // +0x200
    float ty_204;                 // +0x204
    char pad_208[0x218 - 0x208];
    float f218;                   // +0x218
    DmAct* Act_52BDA0();
};

struct DmList {
    int pad_00;
    DmObj** items_04;             // +0x04
    int count_08;                 // +0x08
};

struct DmColorInfo {
    char pad_00[0x1c];
    union {
        unsigned char color_1c;   // +0x1C
        int color_1c_i;           // +0x1C (read as a dword by 0x5C4880)
    };
};

class DmPlayer {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual int V18(int idx);
    virtual int V1C(int idx);
    virtual int V20(int idx);
    char pad_04[0x78 - 4];
    DmList* objects_78;           // +0x78
    DmList* list_7c;              // +0x7C
    DmList* list_80;              // +0x80
    char pad_84[0x88 - 0x84];
    int fog_88;                   // +0x88 (0 = everything visible)
    DmWorld* world_8c;            // +0x8C
    char pad_90[0x9c - 0x90];
    int team_9c;                  // +0x9C
    char pad_a0[0xfc - 0xa0];
    int diplomacy_fc[9];          // +0xFC per player id
    int vis_mask_120;             // +0x120 bit tested against g_77227C[y][x]
    int explored_mask_124;        // +0x124
    char pad_128[0x158 - 0x128];
    DmColorInfo* color_158;       // +0x158
    char pad_15c[0x1a4 - 0x15c];
    DmObj* sel_1a4;               // +0x1A4 current selection
    DmObj* sel_1a8[40];           // +0x1A8
    int pad_248;
    int sel_count_24c;            // +0x24C
};

struct DmWorld {
    char pad_00[0x48];
    short num_players_48;         // +0x48
    char pad_4a[0x4c - 0x4a];
    DmPlayer** players_4c;        // +0x4C
    char pad_50[0x68 - 0x50];
    C_vt61E8A0* cmd_68;           // +0x68 command issuer (0x43E480 targets)
    char pad_6c[0x70 - 0x6c];
    class C_cluster_524360* fx_70; // +0x70 sprite effects (0x5247E0)
    char pad_74[0x94 - 0x74];
    short cur_player_94;          // +0x94
    char pad_96[0x28a - 0x96];
    unsigned char b28a;           // +0x28A
    struct DmGroup* Find_5EB0F0(int id);
};

class DmArea {
public:
    void FrameRect_461130(int x0, int y0, int x1, int y1, unsigned char color);
    void Line_4611D0(int x0, int y0, int x1, int y1, unsigned char color);
    int Lock_45FD90(const char* who, int flags);
    void Unlock_45FE10(const char* who);
    void SetPixel_460F20(int x, int y, unsigned char color);
};

// Shapes seen by draw_tile 0x5C42D0.
struct DmTile {                   // 28 bytes
    char pad_00[4];
    unsigned char shape_04;       // +0x04 elevation shape (0 flat)
    unsigned char terrain_05;     // +0x05
    char pad_06[0x0d - 6];
    unsigned char obj_count_0d;   // +0x0D
    char pad_0e[0x14 - 0x0e];
    DmObj** objs_14;              // +0x14
    char pad_18[0x1c - 0x18];
};

struct DmTerrain {                // 0x1A0 bytes, array at map +0x8C
    char pad_00[0x30];
    unsigned char color_hi_30;    // map +0xBC
    unsigned char color_mid_31;   // map +0xBD
    unsigned char color_lo_32;    // map +0xBE
    char pad_33[0x1a0 - 0x33];
};

struct DmMap {
    char pad_00[0x8c];
    DmTerrain terrain_8c[32];     // +0x8C
    char pad_348c[0x8e8c - 0x348c];
    DmTile** rows_8e8c;           // +0x8E8C
    char pad_8e90[0x8ecd - 0x8e90];
    unsigned char all_visible_8ecd; // +0x8ECD
    unsigned char explored_8ece;  // +0x8ECE
};

struct DmRow {                    // 36 bytes, one per minimap diagonal
    short line_00;                // +0x00
    unsigned char used_02;        // +0x02
    char pad_03[0x14 - 3];
    short count_14;               // +0x14 pixels per tile
    char pad_16[0x18 - 0x16];
    float scale_18;               // +0x18
    char pad_1c[0x20 - 0x1c];
    float step_20;                // +0x20
};

struct DmCol {                    // 6 bytes
    short f0;
    short x_02;                   // +0x02
    short f4;
};

class DmParent {                  // game screen at panel +0x40
public:
    void ShowGroup_4DA590(int v);
};

// engine: diam_map ("diam_map::draw*" asserts in 0x444370..0x444D30 and 0x5C3730)
class C_diam_map {
public:
    char pad_000[0x0c];
    int org_x_0c;                 // +0x0C
    int org_y_10;                 // +0x10
    char pad_014[0x20 - 0x14];
    DmArea* area_20;              // +0x20
    char pad_024[0x40 - 0x24];
    DmParent* parent_40;          // +0x40
    char pad_044[0x6c - 0x44];
    int active_6c;                // +0x6C
    int visible_70;               // +0x70
    char pad_074[0xf8 - 0x74];
    DmWorld* world_f8;            // +0xF8
    DmPlayer* player_fc;          // +0xFC (viewing player)
    DmMap* map_100;               // +0x100
    char pad_104_2[0x4];
    int full_108;  // +0x108
    int press_x_10c;  // +0x10C
    int press_y_110;  // +0x110
    int f_114;  // +0x114
    int view_x0_118;  // +0x118
    int view_y0_11c;  // +0x11C
    int view_x1_120;  // +0x120
    int view_y1_124;  // +0x124
    int f_128;  // +0x128
    DmCol* cols_12c;              // +0x12C
    DmRow* rows_130;              // +0x130
    short width_134;              // +0x134
    short height_136;             // +0x136
    short top_138;                // +0x138
    short max_w_13a;  // +0x13A
    short h_13c;  // +0x13C
    short diag_13e;  // +0x13E
    float step_140;  // +0x140
    float tile_w_144;  // +0x144
    float tile_h_148;  // +0x148
    short lines_14c;              // +0x14C
    short f_14e;  // +0x14E aka n_14e
    short last_x_150;  // +0x150
    short last_y_152;  // +0x152
    class C_vt62C7CC* view_154;   // +0x154 game view (flares, waypoints)
    char pad_158[0x15c - 0x158];
    unsigned char color_15c;      // +0x15C
    char pad_15d[0x160 - 0x15d];
    int pass_160;                 // +0x160 draw pass (1,2,3,4,100)
    int mask_164;                 // +0x164
    char pad_168[0x16c - 0x168];
    DmArea* area_16c;             // +0x16C
    int mode_170;                 // +0x170 map mode (0,1,2,3)
    unsigned char b_174;          // +0x174
    char pad_175[3];
    unsigned long blink_time_178; // +0x178
    int blink_17c;                // +0x17C toggles every 333 ms
    int f_180;                    // +0x180
    int f_184;                    // +0x184
    int f_188;                    // +0x188
    unsigned char b_18c;          // +0x18C
    unsigned char b_18d;          // +0x18D
    unsigned char b_18e;          // +0x18E
    unsigned char b_18f;          // +0x18F
    char pad_190[0x194 - 0x190];
    float ping_x_194;             // +0x194 last ping
    float ping_y_198;             // +0x198
    int ping_19c;                 // +0x19C
    char pad_1a0[0x1ac - 0x1a0];
    int f_1ac;                    // +0x1AC
    int ping_on_1b0[5];           // +0x1B0 map pings (flare/attack signals)
    int pad_1c4[5];
    unsigned long ping_time_1d8[5]; // +0x1D8
    float ping_x_1ec[5];          // +0x1EC
    float ping_y_200[5];          // +0x200
    int ping_214[5];              // +0x214
    void SetRedraw_4441E0(int v);
    void Init_5DE810();
    C_diam_map* Init_5C3170();
    void Mark_4450E0(short x, short y, unsigned char color, short shape, DmObj* obj);
    void SetRedraw_5C3210(int v);
    void DrawPings_5C3420();
    void Mark_5C40B0(short x, short y, unsigned char color, short shape, DmObj* obj);
    void M_5C3200();
    void AddPing_5C3260(DmObj* obj, int notify);
    void JumpPing_5C3660();
    void DrawX_5C41F0(short x, short y, int color, short size);
    void DrawTile_5C42D0(short x, short y, int direct, unsigned char color);
    void DrawGatherer_5C47E0(DmObj* obj, unsigned char color, int c2, int c3);
    void DrawObj_5C4880(DmObj* obj, unsigned char c1, unsigned char c2, int flag);
    void DrawObjects_5C3730();    // "diam_map::draw_objects"
    int Click_5C4C00(int left, int a1, int a2, int a3, int a4); // 0x5C4C00
    int Slot40_5DE9E0(int a1, int a2, int a3, int a4);   // base left-click
    int Slot45_5DEB80(int a1, int a2, int a3, int a4);   // base right-click
    int LeftDown_5C4B20(int a1, int a2, int a3, int a4);
    int RightDown_5C4B90(int a1, int a2, int a3, int a4);
    C_diam_map* D_5DE830(int flags);   // 0x5DE830 scalar deleting dtor (slot 0)
    void Draw_444370();
    void Draw_5DED00();
};
