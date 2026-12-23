// TUGOrder — the +0xA8 order list of the formation base (C_vt6218FC).
// One authoritative view shared by the owner TU (ui/C_vt6218FC.cpp) and the
// formation class TU (gfx/C_vt620A64.cpp) that walks the same list.
#pragma once
#include "ptrint.h"

class TWorldPath;               // engine-late/C_vt62D238.hpp (pointer-only here)

// Path entry of the +0xA8 order list (C_cluster_4A6990, ui/C_cluster_4A6990.hpp).
struct TUGPathEnt { char pad_00[PAD(0xc, 20)]; int count_0c; };
struct TUGOrderEnt {
    char pad_00[PAD(0x10, 24)];
    TWorldPath* path_10;          // +0x10
    int path_id_14;               // +0x14
    int step_18;                  // +0x18
};
class TPtList_4A6E60;           // ui/C_cluster_494560.hpp (pointer-only here)
// The 0x34-byte order node (ui/C_cluster_4A6990.hpp is the same object).
class TUGOrder {
public:
    char pad_00[4];
    TUGOrder* next_04;            // +0x04
    int link_08;                  // +0x08 how the next node was linked (1/2/3, 0x4A6B50)
    int kind_0c;                  // +0x0C
    TPtList_4A6E60* path_10;      // +0x10 current path
    int path_id_14;               // +0x14 its world id (-1 none)
    int field_18;                 // +0x18 step index
    int field_1c;                 // +0x1C state
    float range_20;               // +0x20 stop range
    int target_24;                // +0x24 target object id (-1 none)
    float timer_28;               // +0x28 wait timer (seconds)
    int field_2c;                 // +0x2C retries (0x4A6A90)
    unsigned int flags_30;        // +0x30 category bits (0x4A6B90)
    TUGOrder();                   // 0x4A6930 (the `new` initialiser)
    ~TUGOrder();                  // 0x4A6980
    void Reset_4A6990();
    int PathId_4A69F0();          // last node's +0x14
    TPtList_4A6E60* LastPath_4A6A10();   // last node's +0x10
    TUGOrderEnt* Cur_4A6A30();
    int HasMoreSteps_4A6A50();
    int Retry_4A6A90(int dec);    // +0x2C, decremented when dec == 1
    void SetPath_4A6AC0(TPtList_4A6E60* p, float range, int target);
    void SetPathOnly_4A6B10(TPtList_4A6E60* p);
    void Link_4A6B50(TUGOrder* next, int link);
    int Fail_4A6B70();            // reset, state 6
    void SetCategory_4A6B90(int cat, int on);
};
