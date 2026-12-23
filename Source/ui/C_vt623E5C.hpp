// RGE_Scenario — vtable class 0x623E5C. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the field layout and base class are not modelled yet.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_cluster_4A9AE0.hpp"

class T623E5CSub {                 // +0x04 helper (0x595DF0 ctor), slot 0 = deleting dtor
public:
    virtual void Delete(int flags);
    void Save_595E70(int fd);     // 0x595E70
};
class T623E5C19F0 {                // +0x19F0 owned object (dtor 0x4A9CA0)
public:
    T623E5C19F0(char* name, int a2, int a3, PTRINT a4, int a5);  // 0x4A9AE0
    ~T623E5C19F0();               // 0x4A9CA0 (same body as Dtor_4A9CA0)
    void Dtor_4A9CA0();
    void Save_4A9D00(int fd);     // 0x4A9D00
    PTRINT loaded_0;              // +0x00 loaded
    char pad_04[sizeof(C_cluster_4A9AE0) - sizeof(PTRINT)];
};

// vtable 0x623E5C (was C_vt623E5C)
class RGE_Scenario {
public:
    void* vtbl_00;
#include "ui/rge_scenario_fields.inc"

    RGE_Scenario* D_4CD5A0(int flags);   // 0x4CD5A0 scalar deleting dtor (slot 0)
    void Dtor_4CE010();                // 0x4CE010 dtor body
    void Reset_4CE130();               // 0x4CE130 reset the sixteen player slots
    float Version_4CEAD0();            // 0x4CEAD0 current version (1.21f)
    void Save_4CEDF0(int fd);          // 0x4CEDF0 slot 3
};
