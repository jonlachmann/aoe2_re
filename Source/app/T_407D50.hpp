// T_407D50 - unit load constructor 0x407D50 (0x138 bytes): base 0x48C0B0(fd,
// a2, 0), then the unit's own saved fields (0x407ED0) when a3 is set.
// Defined in app/C_vt61CE24.cpp; constructed by the master object factories
// 0x499E70 / 0x49A3A0 (type 40).
#pragma once
#include "ptrint.h"

#ifndef MATCHED_NATIVE
class B407D50 {
public:
    B407D50(int fd, PTRINT a2, int a3);  // 0x48C0B0
    ~B407D50();
    virtual void V0();
};
class T_407D50 : public B407D50 {
public:
    T_407D50(int fd, PTRINT a2, int a3);
    int Load_407ED0(int fd, PTRINT a2);
    char pad_04[0x138 - 4];
};
#endif
