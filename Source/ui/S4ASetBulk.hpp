// S4ASetBulk — shared setter view: 0x4A6500/0x4A6510 write +0x490/+0x48C of a
// panel_ez subclass (ui/C_vt621F6C.cpp), 0x4AD420 the player +0x154 flag
// byte (ui/S4ACC60.cpp).
#pragma once

class S4ASetBulk {
public:
    void SetInt_4A6500(int v);
    void SetInt_4A6510(int v);
    void SetByte_4AD420(unsigned char v);
};
