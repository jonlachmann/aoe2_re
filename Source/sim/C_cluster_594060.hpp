// C_cluster_594060 — this-edge cluster attached to RGE_Animated_Object members.
// Partial layout: 0x594E70 takes the object as an explicit argument rather
// than through this, and only writes a dword flag at +8.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class C_cluster_594060 {
public:
    PTRINT SetFlag_594E70(PTRINT object);
};
