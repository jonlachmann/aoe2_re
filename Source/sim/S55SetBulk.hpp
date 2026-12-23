// S55SetBulk — shared declaration (identical copies were in sim/C_vt6296A0.cpp,
// sim/C_cluster_55FA40.cpp): 0x550990 sets the +0x314 AI back pointer of the
// T6296A0List (TribeConstructionAIModule), 0x55D910 a C_cluster_55FA40 field.
#pragma once
#include "ptrint.h"

class S55SetBulk {
public:
    void SetInt_550990(PTRINT v);
    void SetInt_55D910(PTRINT v);
};
