// E5E2Player.hpp: TU-local records the files engine-late/C_vt62D080.cpp, engine-late/tribe_main_view.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

class E5E2Player {
public:
#define E5E2V(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); \
    virtual void v##n##d(); virtual void v##n##e(); virtual void v##n##f();
    E5E2V(0) E5E2V(1) E5E2V(2) E5E2V(3) E5E2V(4) E5E2V(5) E5E2V(6)
#undef E5E2V
    virtual char Mouse_a8(short* a, short* b, int c, int d, int e, int f, int g, int h); // +0xA8
    virtual void v43();
    virtual void v44();
    virtual unsigned char Cmd_b4(E5E2Obj* o, float x, float y);  // +0xB4
    virtual unsigned char Cmd_b8(E5E2Obj* o, float x, float y);  // +0xB8
    virtual unsigned char Cmd_bc(E5E2Obj* o, float x, float y);  // +0xBC
    virtual void v48(); virtual void v49();
    virtual char Place_c8(int pl, float x, float y, float a4);     // +0xC8
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void Goto_dc(float x, float y, float z);             // +0xDC
    char pad_04[0x70 - 4];
    int nkinds_70;                // +0x70 (0x5E1F30)
    E5E2Kind** kinds_74;          // +0x74
    char pad_78[PAD(0x88 - 0x78, 32)];
    class VisGrid* map_88;     // +0x88
    char pad_8c[PAD(0x9c - 0x8c, 32)];
    int id_9c;                    // +0x9C (0x5E1470)
    char pad_a0[PAD(0x168 - 0xa0, 228)];
    float x_168;                  // +0x168 view centre
    float y_16c;                  // +0x16C
    char pad_170[PAD(0x1a4 - 0x170, 56)];
    E5E2Obj* sel_1a4;                  // +0x1A4 selection
    E5E2Obj* sels_1a8[40];                // +0x1A8 (0x5E1470)
    int field_248;                // +0x248
    int nsel_24c;                 // +0x24C
    void Scroll_4ACA30(float x, float y, int a3);
    void Unsel_4AD800();
    void Sel_4AD5A0(E5E2Obj* o, int a);
    void Add_4AD680(E5E2Obj* o, int a);
    void Toggle_4AD860(E5E2Obj* o);
    unsigned char Level_4ADD10();
    void List_59E910(void** buf, short* n, short key);   // 0x59E910
    unsigned char Cmd_59F400(E5E2Obj* o);              // 0x59F400
};
