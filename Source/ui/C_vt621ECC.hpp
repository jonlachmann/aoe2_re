// C_vt621ECC — growable pointer array (vtable 0x621ECC): items +0x04, count
// +0x08, capacity +0x0C, grow step +0x10, locked flag +0x14. Each item keeps
// a back-pointer to its slot at +0x58 (refreshed on swap-remove). The
// per-item virtual call 0x49A670 is matched in ui/C_vt621ECC.cpp (S49A670 view).
// Authoritative header; the bodies live in ui/C_vt621ECC.cpp.
#pragma once

#include "Function.hpp"

#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
struct TArrItem {
    char pad_00[4];
    int id_4;                             // +0x04

    C_vt621200* info_8;                     // +0x08
    char pad_0c[0x38 - 0x0c];
    float x_38;                           // +0x38
    float y_3c;                           // +0x3C
    char pad_40[8];
    unsigned char owner_48;               // +0x48
    char pad_49[0x58 - 0x49];
    TArrItem** slot_58;                   // +0x58 back-pointer into the array
};
// The reference unit of 0x49A920 (0x52BDB0: the terrain/zone byte at x,y).
class TArrZoneRef {
public:
    unsigned char Zone_52BDB0(int x, int y);
};

// Item saver: virtual slot 0x30 writes the item.
class TArrSaver {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void Save_30(int fd);
};
// The array's own slot 0 (0x49A3A0): load one item of the given kind.
class TArrLoader {
public:
    virtual void LoadItem_0(unsigned char kind, int fd, int arg);
};
// The pathing map (0x483F00 path search) and its point-list output.
class TArrPath {
public:
    TArrPath(int id);                     // 0x4A6E60
    ~TArrPath();                          // 0x4A6ED0
    char pad_00[0x34];
};
class TArrPathMap {
public:
    unsigned char FindPath_483F00(TArrPath* path, float sx, float sy, float gx, float gy,
                         float r1, float r2, int unused, int nblk, int* blk);
};
class TArrPathRes {
public:
    TArrPathMap* Map_487370(C_vt621200* info);
};
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
// The reference unit of 0x49A6F0.
class TArrUnitRef {
public:
    char pad_00[8];
    C_vt621200* info_8;                     // +0x08
    C_vt622368* player_c;                 // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                           // +0x38
    float y_3c;                           // +0x3C
    unsigned char Zone_52BDB0(int x, int y);
};

class C_vt621ECC {
public:
    void* vtbl_0;                         // +0x00
    TArrItem** items_4;                   // +0x04
    int count_8;                          // +0x08
    int cap_C;                            // +0x0C
    int grow_10;                          // +0x10
    unsigned char locked_14;              // +0x14

    C_vt621ECC* Ctor_49A160(int cap, int grow);
    TArrItem** Add_49A260(TArrItem* p);
    void Load_49A1A0(int fd, int arg);
    void Grow_49A290();
    void Remove_49A310(TArrItem* p, TArrItem** slot);
    void LoadItem_49A3A0(unsigned char kind, int fd, int arg); // 0x49A3A0 slot 0
    void Save_49A610(int fd);
    TArrItem* NearestReachable_49A6F0(int type1, int type2, float x, float y, char byOwner, unsigned char owner, TArrUnitRef* ref);
    TArrItem* Nearest_49A920(int type, float x, float y, char byOwner, unsigned char owner, TArrZoneRef* ref);
    TArrItem* Find_49AA90(int id);
    TArrItem* NearestOfClass_49AAD0(int cls, float x, float y, char byOwner, unsigned char owner, TArrZoneRef* ref);
    void M_49A670();
    void SweepDead_49A6A0();
};
