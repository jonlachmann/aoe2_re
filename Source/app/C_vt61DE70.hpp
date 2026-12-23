// RGE_Active_Sprite — vtable class 0x61DE70 (skeleton: Source/skeleton/app/
// C_vt61DE70_61DE70.h holds all slots and lifted methods).
// This TU carries the 5 byte-verified methods. 0x41ADA0 stores the vtable
// constant directly, so this reconstructed layout has no virtual declarations.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class RGE_Sprite;
class RGE_Color_Table;
class TDrawArea;
// vtable 0x61DE70 (was C_vt61DE70)
class RGE_Active_Sprite {
public:
    char pad_00[sizeof(void*)];
    RGE_Sprite* sprite_04;        // +0x04 graphic
    unsigned char kind_08;        // +0x08
    char pad_09[3];
    int x_0C;                 // +0x0C draw offset x
    int y_10;                 // +0x10 draw offset y
    unsigned short frame_14;      // +0x14 current frame
    unsigned char owner_only_16;       // +0x16 owner-only draw flag

    RGE_Active_Sprite* Ctor_41AC60(PTRINT gfx, int a2, PTRINT a3, unsigned char shadow);
    RGE_Active_Sprite* Load_41AD20(int fd, PTRINT* gfx_table);
    void Init_41ADA0();
    void M_41ADB0(int a, int b);
    void Save_41ADD0(int fd);
    void M_41AED0(short a1, int x, int y, RGE_Color_Table* pal, TDrawArea* area, int view);
    void M_41AF10(short a1, int x, int y, RGE_Color_Table* pal, TDrawArea* area, char skip);
    char M_41AFD0(short* minx, short* miny, short* maxx, short* maxy, int a5);
    void Draw_41AE50(short facing, int x, int y, int x0, int y0, RGE_Color_Table* pal,
                     TDrawArea* area, struct C_vt61DEB8_View* view);
    void SetFrame_41AF50(unsigned short v);
    void Shadow_41AF60(short facing, struct C_vt61DEB8_View* view);
    bool M_41AF90(int unused);
    unsigned short Get_41AFA0(short a1);
    unsigned short GetFrame_41B5F0();
    RGE_Active_Sprite* D_41AD00(int flags);   // 0x41AD00 scalar deleting dtor
};
