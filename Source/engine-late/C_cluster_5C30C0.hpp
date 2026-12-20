// C_cluster_5C30C0 — cluster anchored at 0x5C30C0 (sim region).
// This TU carries the single byte-verified initializer (method 0x5D0370).
// vtbl_0 stores the vtable constant; owner_c is kept as a pointer field.
#pragma once

#include "Function.hpp"

// Score-item record the base class updates per category (0x5D07A0 switch).
struct ScoreItem5C30C0 {
    unsigned char type;           // +0x00 category 0..6
    unsigned char disabled;       // +0x01
    unsigned char tag_2;          // +0x02 (0x5D17E0 arg 1)
    char pad_03;
    int tag_4;                    // +0x04 (0x5D17E0 arg 2, zero-extended)
    int attr;                     // +0x08 player attribute index
    int attr2;                    // +0x0C second attribute index
    int divisor;                  // +0x10 (category 4: best other player's value)
    int points;                   // +0x14
    int value;                    // +0x18 current points
    float best;                   // +0x1C
    float best2;                  // +0x20
    ScoreItem5C30C0* next_24;     // +0x24 next item of the +0x14 list (0x5D0700)
};

class C_vt62D238;
struct ScorePlayer5C30C0;
class C_cluster_5C30C0;

// Unit master (type record) fields the victory checks read.
struct ScoreMaster5C30C0 {
    char pad_00[8];
    char* name_8;                 // +0x08 type name (0x5D15A0)
    char pad_0c[0x10 - 0x0c];
    short f10;                    // +0x10 (0x56E5E0)
    short id;                     // +0x12 unit type id
    char pad_14[0x34 - 0x14];
    float radius_x;               // +0x34
    float radius_y;               // +0x38
};

// Game object fields the victory checks read.
#include "sim/C_vt627094.hpp"   // folded: ScoreObj5C30C0

// Player object list (+0x78).
struct ScoreObjList5C30C0 {
    char pad_00[4];
    C_vt627094** objs;        // +0x04
    int count;                    // +0x08
    C_vt627094* Find_49AA90(int id);   // 0x49AA90 object by id
};

// +0x88 exploration counter (0x5DDCF0: explored / total).
struct ScoreExplore5C30C0 {
    float Ratio_5DDCF0();
};

// Victory-condition node of the +0x04 list (0x5D0820 switch on type).
struct ScoreNode5C30C0 {
    unsigned char type;           // +0x00 condition kind 0..12 (0x5D0820)
    char pad_01[3];
    int obj_type;                 // +0x04 unit type id
    ScorePlayer5C30C0* player;    // +0x08 target player (0 = any)
    float x0;                     // +0x0C area
    float y0;                     // +0x10
    float x1;                     // +0x14
    float y1;                     // +0x18
    int amount_1c;                // +0x1C count / attribute index
    int amount_20;                // +0x20 count / threshold
    union {
        int attr_24;              // +0x24
        C_vt627094* obj_24;
    };
    union {
        int attr_28;              // +0x28
        C_vt627094* obj_28;
    };
    unsigned char group_2c;       // +0x2C group id (0x5D0620)
    unsigned char allied_2d;      // +0x2D allies count towards it
    unsigned char kind_2e;        // +0x2E 0 open, 1 failed, 2 met, 3 n/a (0x5D0620/0x5D0700)
    unsigned char mark_2f;        // +0x2F visited flag (0x5D0620)
    ScoreNode5C30C0* next_30;     // +0x30
};

// Player fields the score code reads.
struct ScorePlayer5C30C0 {
    char pad_00[0x74];
    ScoreMaster5C30C0** masters_74; // +0x74 unit type table (0x5D15A0)
    ScoreObjList5C30C0* objects;  // +0x78
    char pad_7c[0x84 - 0x7c];
    C_cluster_5C30C0* score;      // +0x84
    ScoreExplore5C30C0* explore;  // +0x88
    C_vt62D238* world;      // +0x8C
    char pad_90[0x9C - 0x90];
    int id;                       // +0x9C
    char pad_a0[0xA2 - 0xA0];
    unsigned char state_a2;       // +0xA2 2 = resigned/defeated
    char pad_a3;
    int num_attributes;           // +0xA4
    float* attributes;            // +0xA8
    char pad_ac[0xd4 - 0xac];
    unsigned char* diplomacy;     // +0xD4 stance to each player (0 = ally)
    char pad_d8[0x154 - 0xd8];
    unsigned char allied_victory; // +0x154
};

#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30

class C_cluster_5C30C0 {
public:
    int vtbl_0;                   // +0x00
    struct ScoreNode5C30C0* head_4; // +0x04 node list (0x5D0760)
    int node_count_8;                  // +0x08
    ScorePlayer5C30C0* owner_C;   // +0x0C
    unsigned char state_10;       // +0x10
    char pad_11[0x14 - 0x11];
    int items_14;                 // +0x14
    int field_18;                 // +0x18
    int total_1C;                 // +0x1C
    int field_20;                 // +0x20
    int field_24;                 // +0x24

    C_cluster_5C30C0* Init_5D0370(ScorePlayer5C30C0* owner);
    C_cluster_5C30C0* Load_5CFFB0(ScorePlayer5C30C0* owner, int fd, int* remap, char has_ver); // 0x5CFFB0 load ctor
    bool Check_5D17D0();          // 0x5D17D0 state +0x10 == 2 (ui S4ACC84 view calls it)
    void Check_5D0620();
    unsigned char Refresh_5D0700();
    void Notify_5D0760(int attr);
    ScoreNode5C30C0* NewNode_5D1230(unsigned char group, unsigned char allied);
    bool AddDestroy_5D1270(unsigned char group, C_vt627094* obj, unsigned char allied);
    bool AddCount_5D12A0(unsigned char group, int obj_type, int count, unsigned char allied);
    bool AddCountArea_5D12D0(unsigned char group, int obj_type, int count, float x0, float y0, float x1, float y1, unsigned char allied);
    bool AddKeep_5D1320(unsigned char group, C_vt627094* obj);
    bool AddLost_5D1350(unsigned char group, int obj_type, int count, ScorePlayer5C30C0* player);
    bool AddNoneLeft_5D1390(unsigned char group, int obj_type, ScorePlayer5C30C0* player);
    bool AddDefeated_5D13C0(unsigned char group, ScorePlayer5C30C0* player);
    bool AddNear_5D13F0(unsigned char group, C_vt627094* a, C_vt627094* b);
    bool AddInArea_5D1430(unsigned char group, C_vt627094* obj, float x0, float y0, float x1, float y1);
    bool AddAttr_5D1470(unsigned char group, int attr, int amount, unsigned char allied);
    bool AddExplored_5D14C0(unsigned char group, int pct, unsigned char allied);
    bool AddScore_5D1510(unsigned char group, int amount, unsigned char allied);
    void Reset_5D03A0();
    void Save_5D03F0(int fd);
    void RemoveItem_5D1840(ScoreItem5C30C0* it);
    void Update_5D1540(ScoreNode5C30C0* n); // 0x5D1540 unlink + free node
    void Clear_5D1580();          // 0x5D1580 remove every node
    void Update_5D07A0(ScoreItem5C30C0* it);
    void Check_5D0820(ScoreNode5C30C0* n);  // 0x5D0820 node-type switch (vslot 1)
    void Destroy_5D08E0(ScoreNode5C30C0* n);
    void Count_5D09A0(ScoreNode5C30C0* n);
    void CountArea_5D0AC0(ScoreNode5C30C0* n);
    void Lost_5D0C80(ScoreNode5C30C0* n);
    void NoneLeft_5D0D60(ScoreNode5C30C0* n);
    void Defeated_5D0E60(ScoreNode5C30C0* n);
    void InArea_5D0E90(ScoreNode5C30C0* n);
    void Near_5D0F00(ScoreNode5C30C0* n);
    void Attr_5D0FD0(ScoreNode5C30C0* n);
    void Explored_5D1080(ScoreNode5C30C0* n);
    void Score_5D1170(ScoreNode5C30C0* n);
    ScoreNode5C30C0* Node_5D17B0(int index);
    char* Describe_5D15A0(ScoreNode5C30C0* n);   // 0x5D15A0 node text (heap copy)
    ScoreItem5C30C0* NewItem_5D17E0(unsigned char tag2, unsigned char tag4);
    bool AddCat0_5D1880(unsigned char tag4, unsigned char tag2, int attr, int divisor, int points);
    bool AddCat7_5D18D0(unsigned char tag4, unsigned char tag2, int attr, int attr2, int divisor, int points);
    bool AddCat3_5D1930(unsigned char tag4, unsigned char tag2, int attr, int divisor, int points);
    bool AddCat4_5D1980(unsigned char tag4, unsigned char tag2, int attr, int divisor, int points);
    void UpdateAttr_5D19D0(ScoreItem5C30C0* it);
    void UpdateDiff_5D1A30(ScoreItem5C30C0* it);
    void UpdateCat1_5D1AC0(ScoreItem5C30C0* it);
    void UpdateCat2_5D1B90(ScoreItem5C30C0* it);
    void UpdateCat3_5D1C80(ScoreItem5C30C0* it);
    void UpdateMost_5D1D70(ScoreItem5C30C0* it);
    void UpdateRatio_5D1E60(ScoreItem5C30C0* it);
    int Sum_5D1ED0(unsigned char tag);
    int Last_5D1F00(char a2);
    int Best_5D1F20(unsigned char tag);
    int Get_4A2060();             // +0x1C total (ui/C_vt621F6C.cpp)
    C_cluster_5C30C0* Init_5C3090(int a1, int a2, int a3, int a4);
    C_cluster_5C30C0* Init_5C30C0(int a1);
};

// C_vt62C5A4 — the tribe score object (vtable 0x62C5A4, ctors 0x5C3090 /
// 0x5C30C0): adds node type 100 "research a tech" (bodies in
// engine-late/C_cluster_5C30C0.cpp).
class C_vt62C5A4 : public C_cluster_5C30C0 {
public:
    void Check_5C30E0(ScoreNode5C30C0* n);
    void Tech_5C3100(ScoreNode5C30C0* n);
    bool AddTech_5C3140(unsigned char group, int tech);
};
