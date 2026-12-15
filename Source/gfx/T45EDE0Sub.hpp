// T45EDE0Sub — shared declaration (identical copies were in gfx/C_cluster_45DF20.cpp, gfx/free_gfx.cpp)
#pragma once

// 0x45EDE0 — read the +0x04 pair into +0x2C/+0x30 when the +0x3C/+0x3D mode is
// one, then send that pair to the +0x10 object (when present) and the +0x0C
// object.
class T45EDE0Sub {
public:
    char pad_00[0x04];
    void SetSize_45FED0(int a1, int a2, int a3);
};
