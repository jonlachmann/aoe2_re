// C_vt620D6C — vtable class 0x620D6C. type-20 master object record (DAT unit-type chain;
// formerly the TU-local view TMasterAnimObj in ui/C_cluster_473C10.cpp). The type-10
// base (S4781E0, vtable 0x621200) is not modelled as a base class; derived: 0x620F40
// (type 25), 0x621110 (type 30).
#pragma once

#include "Function.hpp"

class TMasterActList;   // ui/C_cluster_473C10.cpp

class C_vt620D6C {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual TMasterActList* v64();

    char type;              // +0x04
    char pad5[3];
    char pad8[8];
    short f10;              // +0x10
    char pad12[0x6d - 0x12];
    char f6d;               // +0x6d
    char pad6e[0xb0 - 0x6e];
    char fb0;               // +0xb0
    char padb1[0xc4 - 0xb1];
    float fc4;              // +0xc4

    int Copy_4749B0(C_vt620D6C* src);
    int Load_4749E0(int fd, void** tbl2, void** tbl3);
    int Read_474A20(void* f, int a2, int a3, int a4);
    int Load_474A70(int fd, void** tbl, int a3, int a4);
    C_vt620D6C* Clone_474B90();
    void Add_474C50(float v, unsigned char attr);
    void Mul_474C80(float v, unsigned char attr);
    void Update_474C00(C_vt620D6C* src);
    void Set_474C20(float v, unsigned char attr);
    void M_474AB0();
    C_vt620D6C* D_474820(int flags);
    void* Vt_474AC0(struct S4778C0Arg* arg, int a2, int a3, int a4);   // +0x1C make
};
