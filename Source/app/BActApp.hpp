// BActApp - action object ctors 0x4095A0 (load) / 0x409600 (unit) and dtor, as declared by its callers.
#pragma once
#include "ptrint.h"

class BActApp {
public:
    BActApp(int fd, PTRINT a2, int a3);  // 0x4095A0
    BActApp(void* unit, int a2);      // 0x409600
    ~BActApp();
    virtual void V0();
};
