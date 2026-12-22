// pnl_scbr_tscreenpanel_shared.hpp: TU-local records the files ui/pnl_scbr.cpp, ui/tscreenpanel.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

#ifndef MATCHED_NATIVE
class T4B9BB0Surf {
public:
    char pad_00[0x3c];
    unsigned char field_3c;       // +0x3C
    unsigned char field_3d;       // +0x3D
    void Present_45EF10(int a1);
};
#endif

#ifndef MATCHED_NATIVE
class T4B9BB0Area {
public:
    T4B9BB0Surf* field_0;         // +0x00
    void CopyPalette_461C70(void* dest);
    void Fill_460180(int a1, int a2);
};
#endif
