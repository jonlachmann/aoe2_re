// C_vt6239A8 — large RMS/parser world-grid class (vtable 0x6239A8, base ctor
// 0x4BF1C0 and base dtor 0x4BF2A0 of C_cluster_4BF6B0). The 0x38 grid prefix is
// the inherited C_cluster_4BF6B0 layout; own fields start at +0x38.
#pragma once

#include "Function.hpp"
#include "C_cluster_4BF6B0.hpp"

// 0x78-byte RMS command/label node (0x4C7540/0x4C7660), kept in a name-sorted
// binary tree at +0x28854 (left +0x70 when the node name is greater). The
// command handlers (0x4C82B0, 0x4C8E20, ...) read its +0x68 id/reference.
struct RmsCmd_4C7900 {
    char name_00[0x64];
    unsigned char kind_64;        // 0 = label, 1/2 = defined constants
    char pad_65[3];
    int id_68;                    // +0x68 command id / category reference
    unsigned char arg_type_6c[4];
    RmsCmd_4C7900* left_70;
    RmsCmd_4C7900* right_74;
};

// View of the game world at +0x140 (C_vt62D238 player_count_48/players_4c) and
// of its players (C_vt622368: slot +0x1C is 0x4AAEE0, which that header
// declares non-virtual). local view kept: the call needs the vtable slot.
class RmsPlayer6239A8 {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18();
    virtual int IsAlly_1C(int p);  // +0x1C 0x4AAEE0
};
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30

// One land of the current RMS (create_land / create_player_lands), 0x34 bytes,
// 99 of them at +0x27414; count at +0x28830.
struct RmsLand6239A8 {
    int area_00;                  // +0x00 land_percent / number_of_tiles
    int terrain_04;               // +0x04 terrain_type
    int x_08;                     // +0x08 land_position x
    int y_0c;                     // +0x0C land_position y
    int base_size_10;                      // +0x10 (0x16)
    int zone_avoid_14;                      // +0x14 (0x1F)
    unsigned char zone_18;            // +0x18 (0x1C/0x1D/0x1E)
    char pad_19[3];
    int clumping_1c;                      // +0x1C (0x49)
    int left_20;                  // +0x20 left_border
    int top_24;                   // +0x24 top_border
    int right_28;                 // +0x28 right_border
    int bottom_2c;                // +0x2C bottom_border
    unsigned char fuzziness_30;            // +0x30 (0x1B)
    char pad_31[3];
};
// Per-land 16-byte entry at +0x2691C (SetLand_4C8A60 sets +8/+0xC).
// The other 99-entry tables PrepareLands_4C5AF0 finalises (scaled by the map size or
// filled from the placed lands):
struct RmsPt6239A8 { int x; int y; };
struct RmsPt3_6239A8 { int x; int y; int c; };
struct RmsQuad6239A8 { int x; int y; int c; int d; };
struct RmsElev6239A8 {            // +0x15C, 0x18 bytes
    int tiles_00;                      // +0x00 (kind 1: scaled)
    int height_04;
    int clumps_08;                      // +0x08 (kind 2: scaled)
    int f0c;
    int f10;
    int base_terrain_14;
};
struct RmsArea6239A8 {            // +0x10DC, 0x59C bytes
    RmsPt6239A8 pts[99];          // +0x000
    int count_318;                // +0x318
    char pad_31c[0x59c - 0x31c];
};
struct RmsTerr6239A8 {            // +0x23C34, 0x2C bytes (create_terrain)
    int amount_00;                // +0x00 land_percent / number_of_tiles (>0: per 10000 of the map, <0: per -100)
    int f04;
    int terrain_08;               // +0x08 create_terrain argument
    int clumps_0c;                // +0x0C number_of_clumps (kind 2: scaled)
    int spacing_10;               // +0x10 spacing_to_other_terrain_types
    int base_terrain_14;          // +0x14 base_terrain
    int clumping_18;              // +0x18 clumping_factor
    int avoid_players_1c;         // +0x1C set_avoid_player_start_areas
    int min_height_20;            // +0x20 height_limits
    int max_height_24;            // +0x24
    int flat_only_28;             // +0x28 set_flat_terrain_only
};
struct RmsObj6239A8 {             // +0x25370, 0x38 bytes (create_object, 0x4C8EF0)
    int type_00;                  // +0x00 create_object argument
    int f04;                      // +0x04 (0x38)
    unsigned char group_08;       // +0x08 (0x36/0x37: 1/2)
    unsigned char b09;            // +0x09 (0x31: 1, 0x57: 2)
    char pad_0a[2];
    int count_0c;                 // +0x0C
    int f10;                      // +0x10 (0x34)
    int count_14;                 // +0x14
    int f18;                      // +0x18 (0x35)
    int f1c;                      // +0x1C (0x39 clears it)
    int f20;                      // +0x20 (0x3A/0x3B; -2 once 0x3C/0x3D set a range)
    int min_24;                   // +0x24 (0x3C)
    int max_28;                   // +0x28 (0x3D)
    int f2c;                      // +0x2C (0x4E)
    int f30;                      // +0x30 (0x5D)
    int f34;                      // +0x34 (0x5B)
};
struct RmsLandPos6239A8 {
    int x_00;                     // +0x00
    int y_04;                     // +0x04
    int land_id_08;                      // +0x08
    int player_0c;                      // +0x0C
};

class C_vt6239A8 : public C_cluster_4BF6B0 {
public:
    char buf_38[0x104];          // +0x38..+0x13C string buffer
    int script_id_13c;               // +0x13C
    C_vt62D238* world_140;   // +0x140 game world
    int elev_gen_144;               // +0x144
    int connect_gen_148;               // +0x148
    int terrain_gen_14c;               // +0x14C
    int object_gen_150;               // +0x150
    int cliff_gen_154;               // +0x154
    int land_gen_158;               // +0x158
    // +0x15C..+0x2691B: the first parser block (0xF80 bytes) and the
    // +0x10DC/+0x23C34/+0x25370 memset regions of Init_4C5A50.
    RmsElev6239A8 elev_15c[99];       // +0x15C
    int elev_count_aa4;               // +0xAA4
    RmsQuad6239A8 quad_aa8[99];       // +0xAA8
    int quad_count_10d8;              // +0x10D8
    RmsArea6239A8 connect_10dc[99];      // +0x10DC
    int connect_count_23c30;             // +0x23C30
    RmsTerr6239A8 terr_23c34[99];     // +0x23C34
    int terr_count_24d38;             // +0x24D38
    RmsQuad6239A8 quad_24d3c[99];     // +0x24D3C
    int quad_count_2536c;             // +0x2536C
    RmsObj6239A8 obj_25370[99];       // +0x25370
    int obj_count_26918;              // +0x26918
    // +0x26924/+0x26928 (land_id_08/clumps_0c): per-index pair selected by SetLand_4C8A60 (`this + a1*16`).
    RmsLandPos6239A8 pos_2691c[99];   // +0x2691C
    int pos_count_26f4c;             // +0x26F4C
    int cliff_min_count_26f50;             // +0x26F50
    int cliff_max_count_26f54;             // +0x26F54
    int cliff_min_len_26f58;             // +0x26F58
    int cliff_max_len_26f5c;             // +0x26F5C
    int cliff_curliness_26f60;             // +0x26F60
    int cliff_terrain_dist_26f64;             // +0x26F64
    int cliff_spacing_26f68;             // +0x26F68
    // +0x27414..+0x2884B: the 52-byte record array filled by SetLand_4C8A60, reset
    // by Init_4C5A50 (0x1438 bytes).
    RmsPt3_6239A8 pt_26f6c[99];  // +0x26F6C land positions (c = 0xF)
    int pt_count_27410;          // +0x27410
    RmsLand6239A8 land_27414[99];  // +0x27414
    int land_count_28830;        // +0x28830
    unsigned char base_terrain_28834;       // +0x28834
    char pad_28835[0x2884c - 0x28835];
    // Sub-generator enables, set by the 0x4C81C0 frames of reference.
    unsigned char use_elev_2884c;    // +0x2884C frame 0x4F (elevation)
    unsigned char use_connect_2884d;    // +0x2884D frame 0x3E (areas)
    unsigned char use_terrain_2884e;    // +0x2884E frame 0x2A (terrain)
    unsigned char use_objects_2884f;    // +0x2884F frame 0x2F (objects)
    unsigned char use_cliffs_28850;    // +0x28850 frame 0x22 (cliffs)
    unsigned char use_lands_28851;    // +0x28851 frame 0x11 (lands)
    char pad_28852[2];
    RmsCmd_4C7900* cmds_28854;   // +0x28854 RMS command name tree root
    RmsCmd_4C7900* label_28858;  // +0x28858 last label hit by 0x4C7420/0x4C74C0
    int frame_2885c;             // +0x2885C current frame of reference
    int remark_depth_28860;      // +0x28860
    int in_brace_28864;          // +0x28864
    int if_state_28868[(0x289f8 - 0x28868) / 4];  // +0x28868 if/elseif nesting
    int if_depth_289f8;          // +0x289F8
    char slot_str_289fc[100][0x104];   // +0x289FC 0x4C6E50 include-guard line slots
    int slot_depth_2ef8c;        // +0x2EF8C bumped while parsing one line
    unsigned char random_depth_2ef90;  // +0x2EF90
    char pad_2ef91[3];
    int random_pct_2ef94[(0x2f124 - 0x2ef94) / 4];   // +0x2EF94
    int random_state_2f124[(0x2f2b4 - 0x2f124) / 4]; // +0x2F124
    int land_first_2f2b4;        // +0x2F2B4 current land range (first, last)
    int land_last_2f2b8;         // +0x2F2B8
    unsigned char player_lands_2f2bc;       // +0x2F2BC create_player_lands
    unsigned char single_land_2f2bd;       // +0x2F2BD create_land
    char pad_2f2be[2];
    int min_dist_2f2c0[99];           // +0x2F2C0 per-land min distance (SetLand_4C8A60 sets -1)
    int terrain_cur_2f44c;             // +0x2F44C
    unsigned char terr_kind_2f450[100];  // +0x2F450
    int elev_first_2f4b4;             // +0x2F4B4
    int elev_last_2f4b8;             // +0x2F4B8
    int elev_kind_2f4bc[99];     // +0x2F4BC
    int obj_cur_2f648;           // +0x2F648 current create_object record (0x4C8EF0)
    int connect_cur_2f64c;             // +0x2F64C
    int connect_kind_2f650[99];     // +0x2F650 (0x3F..0x42)
    // Parsed arguments of the current command (0x4C7900, by argument type).
    int arg_int_2f7dc[4];        // +0x2F7DC int arguments (CliffGeneration_4C8E20 copies [0])
    char arg_str_2f7ec[4][100];  // +0x2F7EC word arguments
    RmsCmd_4C7900* arg_cmd_2f97c[4];   // +0x2F97C command-reference arguments

    char Init_4C5540(char* s, int v);  // member-shaped, helper ctor below
    char Generate_4C56B0();
    char PlaceLands_4C6240();            // slot +0x08 (0x623BA8 override: 0x4CBFC0)
    void Init_4C5A50();
    void PrepareLands_4C5AF0();
    // RMS script parser (0x4C65B0..0x4C81C0).
    void DefineCommands_4C65B0();
    void LoadScript_4C6DE0(int a, char* s);
    int ParseText_4C6E50(char* s, char a);
    char ReadWord_4C70C0(int tok, char* out);
    char ReadLabel_4C70E0(char* tok, RmsCmd_4C7900** out);
    char ReadInt_4C7190(int tok, int* out);
    char ReadString_4C7220(int tok, char* out);
    char ReadName_4C7420(int tok, char* out);
    char ReadCommand_4C74C0(int tok, RmsCmd_4C7900** out);
    void DefineLabel_4C7540(char* s, int a, int b, int c, int d, int e, int f);
    void AddCommand_4C7620(int a, int b, int c, int d, int e, int f);
    void InsertSorted_4C7660(char* s, int a, int b, int c, int d, int e, int f);
    RmsCmd_4C7900* BalanceTree_4C7730(RmsCmd_4C7900* p, int n, char dir);
    int CompareNames_4C77F0(char* a, char* b);
    RmsCmd_4C7900* FindCommand_4C7870(char* s);
    void FreeTree_4C78B0(RmsCmd_4C7900** pp);
    char ParseCommand_4C7900(int tok, RmsCmd_4C7900* cmd);
    void SetFrame_4C81C0(int id);
    char PlayerSetup_4C82B0(RmsCmd_4C7900* a1);
    char LandGeneration_4C82E0(RmsCmd_4C7900* c);    // slot +0x14
    void SetLand_4C8A60(int a1, int a2);
    char TerrainGeneration_4C8B20(RmsCmd_4C7900* a1);
    char CliffGeneration_4C8E20(RmsCmd_4C7900* a1);
    char ObjectGeneration_4C8EF0(RmsCmd_4C7900* a1);
    char ConnectionGeneration_4C94B0(RmsCmd_4C7900* a1);
    char ElevationGeneration_4C96D0(RmsCmd_4C7900* a1);
    char TerrainGeneration_4CC4F0(RmsCmd_4C7900* c);      // slot of the derived 0x623BA8 class
    C_vt6239A8* D_4C5620(int flags);   // 0x4C5620 scalar deleting dtor (slot 0)
    void Init_4C8204(int unused);
    void Init_4C8222(int unused);
};
