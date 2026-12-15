// S5BDBD0 — scenario trigger condition (no vtable). +0x00 points at the
// trigger system's condition field table (S5BFCC0 +0x08: 20 condition types x
// 16 "field used" bytes), +0x04 the condition type, +0x0C the 16 int fields
// (-1 = unset). Methods 0x5BD520..0x5BE880; the type setter 0x5BE8D0 is
// code-folded with the effect's (S5BE940).
#pragma once

#include "Function.hpp"

class C_vt62D238;
class C_vt61CE24;
class T5E5CF0Player;

class S5BDBD0 {
public:
    int** table_00;             // +0x00 per-type field-used rows
    int field_4;                // +0x04 condition type
    int field_8;                // +0x08
    int field_0c[0x10];         // +0x0C condition fields

    S5BDBD0* Init_5BD520(int** table, int a2);          // ctor
    S5BDBD0* Load_5BD550(int fd, int** table, int a3);  // load ctor
    void Save_5BD600(int fd);
    unsigned char Check_5BD640(int time, C_vt62D238* world);  // 0x5BD640 evaluate: 0 / 1 / 2 (invalid)
    void Init_5BDBD0();
    char Set_5BDBF0(int a2, int a3);
    char Valid_5BDC20(C_vt62D238* world, C_vt61CE24** obj1, C_vt61CE24** obj2,
                      T5E5CF0Player** player);  // 0x5BDC20 fields set + resolvable
};
