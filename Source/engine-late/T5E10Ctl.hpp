// T5E10Ctl.hpp: TU-local records the files engine-late/C_vt62D080.cpp, engine-late/tribe_main_view.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

class T5E10Ctl {
public:
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
    virtual void c4(); virtual void c5(); virtual void c6(); virtual void c7();
    virtual void c8(); 
    virtual unsigned char Cmd_24(void* player, float x, float y, int* id, char sel, char b6c,
                                 int a7, int a8, int a9, int a10, PTRINT a11, int a12);  // +0x24
    virtual void Prep_28(float* x, float* y, void* table, int flag);                  // +0x28
    char pad_04[PAD(0x18 - 4, 32)];
    RGE_Master_Static_Object* type_18;           // +0x18
    char pad_1c[PAD(0x6c - 0x1c, 108)];
    char b6c;                     // +0x6C
};
