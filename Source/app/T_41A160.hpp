// T_41A160 - load constructor 0x41A160 of the 0x61DA40 object (0xA8 bytes):
// base 0x526920(fd, a2, 0), then this class's vtable; a3 != 0 also runs the
// 0x41A280 load. Defined in app/C_vt61DA40.cpp; constructed by the master
// object factories 0x499E70 / 0x49A3A0 (type 20).
#pragma once
#include "ptrint.h"

#ifndef MATCHED_NATIVE
class B41A160 {
public:
    B41A160(int fd, PTRINT a2, int a3);   // 0x526920
    ~B41A160();
    virtual void V0();
};
class T_41A160 : public B41A160 {
public:
    T_41A160(int fd, PTRINT a2, int a3);
    int Load_41A280(int fd, PTRINT a2);
    char pad_04[0xa8 - 4];
};
#endif
