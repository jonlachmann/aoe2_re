// C_vt623E50 — vtable class 0x623E50 (skeleton: Source/skeleton/ui/
// C_vt623E50_623E50.h). This TU carries the 31-byte length helper 0x4CD410.
// The original inlines a repne-scasb scan of the byte string at +0x10, so the
// body is written as explicit asm.
#pragma once

#include "Function.hpp"

class C_vt623E50 {
public:
    char pad_00[0x4];             // +0x00 vptr (raw guest layout)
    int field_4;                  // +0x04
    int field_8;                  // +0x08
    int field_c;                  // +0x0C
    char* field_10;               // +0x10 owned string

    C_vt623E50* Init_4CD260(class S4CGetBulk* src);
    C_vt623E50* Load_4CD320(int fd);
    int M_4CD410();
    void M_4CD3E0();              // vptr reset + +0x10 release
    void Copy_4CD430(void* writer);
    C_vt623E50* D_4CD300(int flags);   // 0x4CD300 scalar deleting dtor
};
