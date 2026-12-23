// RGE_Object_Manager — class; layout promoted from the TU-local view RGE_Object_Manager
// (ui/C_cluster_49B030.cpp) by the S6 structure pass.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class TObHelper;   // ui/C_cluster_49B030.cpp
class TObPool;
struct TObCell;   // ui/C_cluster_49B030.cpp
struct TObHit;   // ui/C_cluster_49B030.cpp
struct TObPoint;   // ui/C_cluster_49B030.cpp
struct TObPoolNode;
class TRect;   // ui/C_cluster_49B030.cpp
class RGE_Static_Object;   // sim/C_vt627094.hpp
class RGE_Game_World;   // ui/C_cluster_49B030.cpp
// A pooled obstruction node (also a unit's outline shape: RGE_Static_Object +0x50 / +0x54).
struct TObNode {
    int shape_0;                          // +0x00 2 = box, 3 = ...
    unsigned char cls_4;                  // +0x04 obstruction class
    unsigned char f5;                     // +0x05
    unsigned char f6;                     // +0x06
    unsigned char kind_07;                // +0x07
    RGE_Static_Object* unit_8;            // +0x08
    TObNode* next_C;                      // +0x0C marked-tile list
    int cell_10;                          // +0x10 cell index
    int idx_14;                           // +0x14 slot in the cell
    int id_18;                            // +0x18
    unsigned char min_y_idx_1C;                    // +0x1C index into v_20: min y
    unsigned char max_y_idx_1D;                    // +0x1D max y
    unsigned char max_x_idx_1E;                    // +0x1E max x
    unsigned char min_x_idx_1F;                    // +0x1F min x
    union {
        struct {
            float x0_20;                  // +0x20
            float y0_24;                  // +0x24
            float x1_28;                  // +0x28
            float y1_2C;                  // +0x2C
        };
        float v_20[4];
    };
    float fx0_30;                         // +0x30 footprint
    float fy0_34;                         // +0x34
    float fx1_38;                         // +0x38
    float fy1_3C;                         // +0x3C
};

static inline int ObMin(int a, int b) { return a < b ? a : b; }
#include "gfx/TRect.hpp"   // folded: DARect460180, DARect460880, E5E0_Rect, R446EA0Rect, R6251Rect, Rect445E70, S4B6AARect, S4B75E0Rect, S59A0Rect, S5AC4Rect, SGOvRect_4DA4B0, T45DFRect, T4B3950Rect, T4B4030Rect, T5AC2E0Rect, T5B4590Rect, TMousePtrRect, TObRect, TPanelRect, TRect41D6A0, V5D_Rect, ViewRect, tagRECT_
typedef void (__cdecl* TObCallback)(PTRINT ctx, int x0, int y0, int x1, int y1);
struct TObLevel {                         // 20 bytes, array at +0x118
    int idx_0;
    int shift_4;
    int size_8;
    int base_C;
    TObCell* cells_10;
};
// was C_cluster_49B030
class RGE_Object_Manager {
public:
    unsigned char inited_0;               // +0x00
    char pad_01[3];
    RGE_Game_World* world_4;                    // +0x04
    int width_8;                          // +0x08
    int height_C;                         // +0x0C
    float fwidth_10;                      // +0x10
    float fheight_14;                     // +0x14
    int* tiles_18;                        // +0x18
    int** rows_1C;                        // +0x1C
    int field_20;                         // +0x20
    int field_24;                         // +0x24 count of kind-0xED nodes
    TRect* rects_28[8];                   // +0x28 per draw layer: overlay rects (0x4000-byte blocks)
    int* colors_48[8];                    // +0x48 their colours (0x1000-byte blocks)
    int count_68[8];                      // +0x68
    int field_88;                         // +0x88
    int levelCount_8C;                    // +0x8C
    TObCell* cells_90;                    // +0x90
    int cellCount_94;                     // +0x94
    int levelOf_98[32];                   // +0x98
    TObLevel levels_118[8];               // +0x118
    TObHelper* helper_1B8;                // +0x1B8
    int field_1BC;                        // +0x1BC
    void* log_1C0;                        // +0x1C0
    TObPool* pool_1C4;                    // +0x1C4
    void* field_1C8;                      // +0x1C8
    int field_1CC;                        // +0x1CC
    unsigned char useSkip_1D0;            // +0x1D0
    char pad_1D1[3];
    int skipCount_1D4;                    // +0x1D4
    int* skip_1D8;                        // +0x1D8
    TObHit* hits_1DC;                     // +0x1DC hit list
    int* hitCount_1E0;                    // +0x1E0
    int hitMax_1E4;                       // +0x1E4
    unsigned char flag_1E8;               // +0x1E8
    unsigned char useIds_1E9;             // +0x1E9
    unsigned char useMargin_1EA;          // +0x1EA
    char pad_1EB;
    float margin_1EC;                     // +0x1EC
    TObCallback cb_1F0;                   // +0x1F0
    PTRINT cbCtx_1F4;                        // +0x1F4
    TObNode* marked_1F8;                  // +0x1F8 list of marked tiles
    int filter_1FC;                       // +0x1FC
    TObPoolNode* spare_200[4];            // +0x200

    RGE_Object_Manager* Ctor_49AFB0();
    void Dtor_49B030();
    void Reset_49B060();
    char Init_49B1D0(RGE_Game_World* w);
    char Free_49B4D0();
    char Terrain_49B5E0();
    char Add_49B660(RGE_Static_Object* u);
    char Remove_49BBB0(RGE_Static_Object* u);
    TObNode* Mark_49BCA0(RGE_Static_Object* u, char flags);   // 0x49BCA0 flag bits into the unit's node +0x06
    void ClearMarks_49BCC0();
    void Mark_49BD80(int x, int y);
    char MarkRect_49BF00(float x0, float y0, float x1, float y1, int mask);
    int Mask_49C070(float* w);
    void SetCallback_49C1B0(TObCallback cb, PTRINT ctx);      // 0x49C1B0 cb/ctx setters
    void SetHits_49C2C0(TObHit* hits, int* count, int max); // 0x49C2C0 hit slots
    void SetMargin_49C2F0(unsigned char a, float b); // 0x49C2F0 margin setters
    int CellOf4(int x0, int y0, int x1, int y1)
    {
        int lv = levelOf_98[(x0 ^ x1) >> 3];
        int lvy = levelOf_98[(y0 ^ y1) >> 3];
        if (lvy < lv)
            lv = lvy;
        return ((y0 >> levels_118[lv].shift_4) << levels_118[lv].idx_0)
             + (x0 >> levels_118[lv].shift_4) + levels_118[lv].base_C;
    }
    // quadtree cell of a tile rect: the deepest level whose cell holds it
    int CellOf(const TRect& r)
    {
        int lv = levelOf_98[(r.left ^ r.right) >> 3];
        int lvy = levelOf_98[(r.top ^ r.bottom) >> 3];
        if (lvy < lv)
            lv = lvy;
        return ((r.top >> levels_118[lv].shift_4) << levels_118[lv].idx_0)
             + (r.left >> levels_118[lv].shift_4) + levels_118[lv].base_C;
    }
    char Fill_49C0B0(int x0, int y0, int x1, int y1, int kind, int owner, RGE_Static_Object* u);
    char Clear_49C140(int x0, int y0, int x1, int y1, RGE_Static_Object* u);
    char UnlinkAll_49C1D0(RGE_Static_Object* u);
    void Unlink_49C210(TObNode* p);
    void SetSkip_49C270(unsigned char on, int* skip, int count);
    char Blocked_49C310(float x0, float y0, float x1, float y1, unsigned int flags, int filter, int* ids, int nids);
    char Any_49C760(int cell, unsigned int flags, int* ids, int nids);
    char AnyPoint_49C960(int cell, unsigned int flags, int* ids, int nids);
    void Edge_49CB40(float x0, float y0, float x1, float y1, int* n, TObNode** out, int max);
    char Scan_49CF60(float x0, float y0, float x1, float y1, unsigned int flags, int* n, TObNode** out,
                     int max, int filter, int* ids, int nids);
    char Collect_49D460(int cell, int a2, int* n, TObNode** out, int max, int* ids, int nids);
    char AddHit_49D770(TObNode* it, TObPoint* p);
    char Hit_49D7E0(float x1, float y1, float x2, float y2, TObNode* it);
    char HitSegment_49DB10(TObNode* it);
    char HitSegmentAny_49DEC0(TObNode* it);
    char HitBox_49E290(TObNode* it);
    char HitBoxAny_49E5A0(TObNode* it);
    char CollectPoint_49E8D0(int cell, int a2, int* n, TObNode** out, int max, int* ids, int nids);
    char DrawShape_49EAE0(TObNode* s, int key, int color, int id);   // debug outline
    void AddLine_49F150(int x0, int y0, int x1, int y1, int color, int list);
    void DrawLine_49F1C0(float x0, float y0, float x1, float y1, int color, int list);
    void Zero_49F240(int index);
};
extern TObNode* g_scan_nodes_66e380[];
extern RGE_Object_Manager* g_object_manager_66db74;   // 0x66DB74 the obstruction / object manager
