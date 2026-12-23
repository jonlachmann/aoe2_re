// C_vt62C7CC — vtable class 0x62C7CC. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the fields (and vtable slots) present are the ones those views used, placed at
// their offsets; the rest of the layout and the base class are not modelled yet.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

struct G7AB0Obj;   // TU-local view in sim/C_vt62C7CC.cpp
class RGE_Game_World;   // TU-local view in sim/C_vt62C7CC.cpp
struct G62C7CCPick;   // TU-local view in sim/C_vt62C7CC.cpp
class G62C7CCMap;   // TU-local view in sim/C_vt62C7CC.cpp
class G62C7CCWorld;   // TU-local view in sim/C_vt62C7CC.cpp
class RGE_Action_Object;   // TU-local view in sim/C_vt62C7CC.cpp
class TDrawArea;
class C_vt62C7CC {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void SetRedraw(int a);                               // +0x20
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
    virtual int Notify_C4(C_vt62C7CC* who, PTRINT code, int id1, PTRINT id2);   // +0xC4 (parent panel)
    virtual void v50();
    virtual int Slot51(int x, int y);                            // +0xCC
    virtual void v52();
    virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56();
    virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void v61(); virtual void v62();
    virtual int Slot63(int code, int a, int b, int c, int d);    // +0xFC
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68();
    virtual int Hits_114(int x, int y, int a3, int a4, int a5, int a6, int a7);  // +0x114
    virtual void v70(); virtual void v71();
    virtual int Order_120(int x, int y, int a3, int a4, int a5);              // +0x120
    virtual void v73(); virtual void v74(); virtual void v75();
    virtual RGE_Action_Object* Find_130(int x, int y, int* out, int a4, int a5, void* type, void* sel,
                                 int a8);                                   // +0x130
    char pad_4[PAD(0x1c, 40)];
    TDrawArea* area_20;                // +0x20
    char pad_24[0x40 - 0x24];
    C_vt62C7CC* parent_40;        // +0x40 parent panel
    char pad_44[PAD(0x78 - 0x44, 88)];
    int active_78;                // +0x78 has focus
    char pad_7c[PAD(0x90 - 0x7c, 28)];
    int left_90;                  // +0x90
    int top_94;                   // +0x94
    int right_98;                 // +0x98
    int bottom_9c;                // +0x9C
    char pad_a0[0xf0 - 0xa0];
    unsigned char mode_f0;        // +0xF0 1/2 = commands allowed
    char pad_f1[PAD(0x108 - 0xf1, 31)];
    RGE_Game_World* map_108;            // +0x108
    G62C7CCWorld* world_10c;      // +0x10C
    G62C7CCMap* map_110;          // +0x110
    char pad_114[0x4];
    short tile_w_118;             // +0x118
    short tile_h_11a;             // +0x11A
    char pad_11c[PAD(0x1ec, 564)];
    int f308;                     // +0x308 last drag tile x
    int f30c;                     // +0x30C last drag tile y
    char pad_310[PAD(0x8b0 - 0x310, 2524)];
    C_vt62C7CC* child_8b0;        // +0x8B0 redrawn with the view
    char pad_8b4[PAD(0x8c4 - 0x8b4, 20)];
    unsigned int last_8c4;        // +0x8C4 last scroll time
    int scrolling_8c8;            // +0x8C8
    char pad_8cc[PAD(0x924 - 0x8cc, 140)];
    float x_924[10];              // +0x924
    float y_94c[10];              // +0x94C
    int count_974;                // +0x974
    C_vt62C7CC* D_5C5380(int flags);   // 0x5C5380 scalar deleting dtor (slot 0)
    void Draw_5E0FC0();
    void Sub_5D5AB0();
    void Draw_5C6BD0();
    int Hits_5D9B00(int x, int y, int lo, int hi, int slop, int max_level, int need_id);
    G7AB0Obj* FindNear_5C7AB0(int x, int y);   // 0x5C7AB0
    int Hits_5C7A00(int x, int y, int lo, int hi, int slop, int max_level, int need_id);
    bool Key_5C84A0(int group, int idx, unsigned char* keys);
    void Mark_5E2760(int code, float x, float y, int a, int b, int c);
    void Flare_5C53E0(float x, float y);
    void Waypoint_5C5440(float x, float y);
    void ClearMarks_5E2850();
    void Flash_5D3AA0(int id, int ms, int kind, int clear);   // RGE_View
    void ClearMarkers_5C5500();
    void Preview_5D5210();
    char Pick_5D5BD0(unsigned char mode, unsigned char level, int x, int y, G62C7CCPick* out, PTRINT any);
    int Screen_5D6000(int tx, int ty, int* sx, int* sy, int a5);
    void Draw_5C68A0();
    int Click_5C7840(int x, int y);
    char Pick_5E1A50(unsigned char mode, unsigned char level, int x, int y, G62C7CCPick* out,
                     void* sel, int any);
    void Snap_5E2690(G62C7CCPick* p);
    int Ghost_5C7220(int tx, int ty, class G68A0Type* t, int frame);
    void Wall_5C6BF0();
    int GetRect_5D4190(int* x0, int* y0, int* x1, int* y1, int a5);   // RGE_View
    int Slot37_5DF7F0(int a, int b, int c, int d);
    int Slot40_5DFF50(int a, int b, int c, int d);
    int Slot45_5E0C90(int a, int b, int c, int d);
    int M_5C56B0(int code, int a, int b, int c, int d);
    PTRINT Find_5E1F30(int a, int b, PTRINT c, int d, int e, PTRINT f, PTRINT g, int h);
    int Base_5EA410(RGE_Action_Object* o);
    int Order_5E1470(int a, int b, int c, int d, int e);
    int EditDrag_5DAFC0(int a, int b, int c, int d, int e);
    int Slot37_5C5520(int a, int b, int c, int d);
    int Slot40_5C55D0(int a, int b, int c, int d);
    int Slot45_5C5640(int a, int b, int c, int d);
    PTRINT Thunk_5C7A80(int a, int b, PTRINT c, int d, int e, PTRINT f, PTRINT g, int h);
    int Slot61_5C7C90(RGE_Action_Object* o);
    int Slot62_5C7CE0(RGE_Action_Object* o, int m);
    int Thunk_5C7E30(int a, int b, int c, int d, int e);
    int Slot66_5C84F0(int a, int b, int c, int d, int e);
    int Slot41_5C66F0(int x, int y, int ctrl, int shift);   // 0x5C66F0 double-click select
    char Visible_5DB240(int id, int a2);
    char Click_5E1070(int x, int y, int a3);
    char Place_5C73C0(int x, int y, int force);             // 0x5C73C0 place a building
    int Wall_5C7570(int x0, int y0, int x1, int y1, int reset);   // 0x5C7570 wall drag
    void Line_5C7740(G62C7CCWorld* p, void* type, int x0, int y0, int x1, int y1);   // 0x5C7740
    void Outline_5D40F0(int a, int b, int c, int d);
    int KeyScroll_5C7E60();                                  // 0x5C7E60 keyboard/edge scroll
    int Scroll_5C81F0(int dir);                              // 0x5C81F0
    void Dtor_5C53A0();
};
