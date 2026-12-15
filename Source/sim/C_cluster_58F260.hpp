// C_cluster_58F260 — the 0x44-byte record table read by 0x58F260 and shared
// with the tech tree (the TB5Tech +0x08 source pointer points at this object).
// Layout: recs at +0x00, short count at +0x04, owner at +0x08.
// This module was built without optimisation (ebp frames, `this` spilled to
// the stack), so its TU compiles with optimisation off.
#pragma once

#include "Function.hpp"

extern float g_6611fc;                     // data file version
void __cdecl sub_4BE980(int fd, char* buf, int n);
extern "C" void* __cdecl sub_5F8FF0(unsigned int n, unsigned int size);
extern void __cdecl sub_5F90B0(void* p);

struct C_cluster_58F260_Rec {
    char* name_0;                 // +0x00
    short attr_4[6];              // +0x04 (4 before version 9.72)
    short w10;                    // +0x10
    short w12;                    // +0x12 (version >= 10.22, else -1)
    short w14;                    // +0x14 (version >= 10.77, else 0)
    short a16[3];                 // +0x16
    short a1c[3];                 // +0x1C
    unsigned char a22[3];         // +0x22
    char pad25;
    short w26;                    // +0x26
    short id_28;                  // +0x28
    short w2a;                    // +0x2A
    short w2c;                    // +0x2C
    unsigned char b2e;            // +0x2E
    char pad2f;
    short w30;                    // +0x30
    short w32;                    // +0x32
    short w34;                    // +0x34
    short pad36;
    int i38;                      // +0x38
    int i3c;                      // +0x3C
    int i40;                      // +0x40
};
class C_cluster_58F260_Sink {
public:
    virtual void v00();
    virtual void v04();
    virtual void Put_08(short id, int a);   // +0x08
};
struct C_cluster_58F260_Owner {
    char pad_00[0x58];
    C_cluster_58F260_Sink* sink_58;          // +0x58
};
class C_cluster_58F260 {
public:
    C_cluster_58F260_Rec* recs_0;            // +0x00
    short count_4;                           // +0x04
    char pad_6[2];
    C_cluster_58F260_Owner* owner_8;         // +0x08
    C_cluster_58F260* Load_58F260(int fd, C_cluster_58F260_Owner* owner);
    C_cluster_58F260* LoadText_58F65D(char* path);
    void Free_58FA2F();
    bool Forward_58FAA3(short i, int a);
    void Save_58FB0F(int fd);
    // Record accessors read by the tech-tree wrappers 0x591AD5/0x591B0E/
    // 0x591B47/0x591B80 (valid indexes include i == count_4).
    int M_58FE5A(short i);          // +0x38 dword
    int M_58FE93(short i);          // +0x3C dword
    int M_58FECC(short i);          // +0x40 dword
    int M_58FF05(short i);          // +0x2C short as int
    char* GetName_58FF3F(short i);        // +0x00 name, default 0x75FBE4
    short M_58FF79(short i);        // +0x32 short
    void GetCosts_58FFB4(short i, short* p0, short* p1, short* p2,
                  short* p3, short* p4, short* p5);
};
