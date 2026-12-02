// T464FD0 — indexed item list kept at app +0x1C (current index at +0x00, item
// pointer array at +0x08). 0x464FD0 returns the current item's name (0x43FAB0),
// 0x464FF0 its number (0x464290); both bail out when the index is negative.
#pragma once

#include "Function.hpp"

class T464FD0 {
public:
    int index_0;              // +0x00 current item (-1 = none)
    char pad_04[0x08 - 0x04];
    char** items_8;           // +0x08 item pointers

    char* Other_464FD0();
    int M_464FF0();
};
