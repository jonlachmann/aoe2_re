// C_vt621ECC — growable pointer array (vtable 0x621ECC): items +0x04, count
// +0x08, capacity +0x0C, grow step +0x10, locked flag +0x14. Each item keeps
// a back-pointer to its slot at +0x58 (refreshed on swap-remove). The
// per-item virtual call 0x49A670 is matched in ui/C_vt621ECC.cpp (S49A670 view).
// Authoritative header; the bodies live in ui/C_vt621ECC.cpp.
#pragma once

#include "Function.hpp"

struct TArrInfo {
    char pad_00[0x10];
    short type_10;                        // +0x10 object type id
    char pad_12[4];
    short class_16;                       // +0x16 object class
    char pad_18[0x34 - 0x18];
    float radius_34;                      // +0x34
};
struct TArrItem {
    char pad_00[4];
    int id_4;                             // +0x04

    TArrInfo* info_8;                     // +0x08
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
    TArrPathMap* Map_487370(TArrInfo* info);
};
struct TArrWorld {
    char pad_00[0x74];
    TArrPathRes* res_74;                  // +0x74
};
struct TArrPlayer {
    char pad_00[0x8c];
    TArrWorld* world_8c;                  // +0x8C
};
// The reference unit of 0x49A6F0.
class TArrUnitRef {
public:
    char pad_00[8];
    TArrInfo* info_8;                     // +0x08
    TArrPlayer* player_c;                 // +0x0C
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
