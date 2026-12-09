// C_vt62A1AC — vtable class 0x62A1AC (skeleton: Source/skeleton/sim/
// C_vt62A1AC_62A1AC.h). This TU carries the 31-byte tag predicate 0x586070.
#pragma once

#include "Function.hpp"

class Unit62A1AC;   // sim/C_vt62A1AC.cpp
struct Obj62A1AC;   // sim/C_vt62A1AC.cpp

class C_vt62A1AC {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64();
    virtual int V_68(int id, int a2);         // +0x68
    virtual void v6c(); virtual void v70(); virtual void v74(); virtual void v78();
    virtual void v7c(); virtual void v80(); virtual void v84(); virtual void v88();
    virtual void v8c();
    virtual int V_90(int id, float r);        // +0x90
    virtual void v94(); virtual void v98(); virtual void v9c(); virtual void va0();
    virtual void va4(); virtual void va8(); virtual void vac(); virtual void vb0();
    virtual void vb4(); virtual void vb8(); virtual void vbc();
    virtual int V_C0(int id, int a);          // +0xC0

    Unit62A1AC* unit_04;          // +0x04
    char pad_08[0x28 - 8];
    int task_28;                  // +0x28

    int Order_586000(int id, int a2);
    int Handles_586300(Obj62A1AC* o);
    int Update_5869D0();
    int Base_418930();
    int M_586070(int v);
    int Keeps_588C00(int cls);      // slot 20
};
