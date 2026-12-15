// TUGOrder — the +0xA8 order list of the formation base (C_vt6218FC).
// One authoritative view shared by the owner TU (ui/C_vt6218FC.cpp) and the
// formation class TU (gfx/C_vt620A64.cpp) that walks the same list.
#pragma once

class TWorldPath;               // engine-late/C_vt62D238.hpp (pointer-only here)

// Path entry of the +0xA8 order list (C_cluster_4A6990, ui/C_cluster_4A6990.hpp).
struct TUGPathEnt { char pad_00[0xc]; int count_0c; };
struct TUGOrderEnt {
    char pad_00[0x10];
    TWorldPath* path_10;          // +0x10
    int path_id_14;               // +0x14
    int step_18;                  // +0x18
};
class TUGOrder {
public:
    char pad_00[4];
    TUGOrder* next_04;            // +0x04
    char pad_08[0x0c - 0x08];
    int kind_0c;                  // +0x0C
    char pad_10[0x18 - 0x10];
    int field_18;                 // +0x18
    int field_1c;                 // +0x1C
    char pad_20[0x2c - 0x20];
    int field_2c;                 // +0x2C
    ~TUGOrder();                  // 0x4A6980
    void Reset_4A6990();
    TUGOrderEnt* Cur_4A6A30();
};
