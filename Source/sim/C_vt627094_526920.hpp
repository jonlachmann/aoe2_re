// C_vt627094_526920 - load constructor 0x526920 of the 0x627094 object
// (0xA4 bytes): field defaults, vtable 0x627094, then Load_526FD0(fd, owner)
// when `load`. The body is matched in sim/C_vt627094.cpp as the vptr-view
// method Init_526920; the master object factories 0x499E70 / 0x49A3A0
// (type 10) construct it through the same address as a real C++ ctor.
#pragma once

class T627094Owner;

class C_vt627094_526920 {
public:
    C_vt627094_526920(int fd, int a2, int a3);   // = Init_526920, for `new`
    void* vptr;
    char pad_04[0xa4 - 4];
    C_vt627094_526920* Init_526920(int fd, T627094Owner* o, int load);
};
