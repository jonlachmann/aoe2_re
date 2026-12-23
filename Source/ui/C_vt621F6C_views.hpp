// C_vt621F6C_views — local views ui/C_vt621F6C.cpp binds to and
// host/matched_pe_aliases.cpp forwards natively: S4A2060 (0x4A2060 +0x1C
// getter, body in C_vt621F6C.cpp) and the int-returning panel-system view
// T4A5C10Panels (0x49FE60/0x49FE90 as 0x4A5C10 calls them).
#pragma once
#include "ptrint.h"

class S4A2060 {
public:
    char pad_00[0x1c];
};
class T4A5C10Panels {
public:
    PTRINT M_49FE60();
    PTRINT ReleaseHandle_49FE90();
};
