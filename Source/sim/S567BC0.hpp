// S567BC0 / S567BD0 — indexed dword getters of the AI object (tables at
// +0x1FF4 / +0x2014; bodies 0x567BC0 / 0x567BD0 in sim/C_cluster_55FA40.cpp).
// TribeMainDecisionAIModule's T567BC0/T567BD0 forward to them natively (host/matched_pe_aliases.cpp).
#pragma once

class S567BC0 {
public:
    char pad_00[0x1ff4];
    int Get_567BC0(int index);
};
class S567BD0 {
public:
    char pad_00[0x2014];
    int Get_567BD0(int index);
};
