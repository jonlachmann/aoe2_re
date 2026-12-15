// C_cluster_436E30 — the player's +0x94 tracked-object list. Owner proof:
// Init_436E30 (0x436E30) and Grow_436E70 (0x436E70) are the list's ctor/grow
// already matched in this TU, and Add_436F10/Remove_436FC0/Refresh_437030 are
// the same object's methods (called by 0x5E5CF0 per player and by
// C_vt627428 on owner_0C->obs_94). The class was previously duplicated as a
// local S437030 view in the game/C_vt61E328 probe TU; this header is the
// authoritative declaration.
#pragma once

#include "Function.hpp"
#include "game/C_vt61E328.hpp"

struct S437030Ent {
    C_vt61E328* obj;              // +0x00
    int x;                        // +0x04
    int y;                        // +0x08
    unsigned int bits;            // +0x0C last visibility bits
};

// The object's type record as read here: visibility byte +0x16 and the size
// float +0x34 that decides 1x1 vs 2x2 visibility blocks.
struct S436E30Type {
    char pad_00[0x16];
    short w_16;                   // +0x16
    char pad_18[0x34 - 0x18];
    float size_34;                // +0x34
};

// Owner node offset used by the refresh call (real owner type pending).
struct T436E30Owner {
    char pad_00[0x9c];
    int id_9c;                    // +0x9C
};

extern unsigned int* g_77227c[];
extern float g_61c598;
class T436E30Vis {
public:
    void Update_5DCEF0(int a, int b, int x, int y, int c, int d,
                  unsigned int o, unsigned int n, void* p);
};
extern T436E30Vis* g_772278;

class C_cluster_436E30 {
public:
    void* field_0;                // +0x00
    int cap_4;                    // +0x04
    int count_8;                  // +0x08
    S437030Ent* ents_c;           // +0x0C, entries (0x10 bytes each)
    unsigned char* block_10;      // +0x10 per entry: use the 2x2 block
    C_cluster_436E30* Init_436E30(int a1);
    void Grow_436E70(int n);
    void Add_436F10(C_vt61E328* o);
    void Remove_436FC0(C_vt61E328* o);
    void Refresh_437030();
};
