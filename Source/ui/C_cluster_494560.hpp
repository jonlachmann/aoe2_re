// C_cluster_494560 — authoritative header for the 0x4A6E60 point list
// (TPtList_4A6E60): a growable array of 12-byte (x, y, z) float points that is
// also the head of a ring (+0/+4 point at itself when empty). The static
// instance is built by 0x494560; bodies are in ui/C_cluster_494560.cpp.
#pragma once

#include "Function.hpp"

struct TPt12 {
    float x, y, z;
    TPt12() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct TFlags20 {
    unsigned int v;
    TFlags20() : v(0) {}
    void Clr(unsigned int m) { v &= ~m; }
    void Set(unsigned int m) { v |= m; }
};

class Vector3;   // app/C_vt61CE24.hpp
class TPtList_4A6E60 {
public:
    TPtList_4A6E60* next_00;      // +0x00
    TPtList_4A6E60* prev_04;      // +0x04
    int field_08;                 // +0x08
    int count_0c;                 // +0x0C
    int cap_10;                   // +0x10
    TPt12* data_14;               // +0x14
    float length_18;               // +0x18 length
    int field_1c;                 // +0x1C
    TFlags20 flags_20;            // +0x20
    int grow_24;                  // +0x24 initial capacity
    int field_28;                 // +0x28
    int indexCount_2c;                 // +0x2C secondary index count
    int* index_30;                // +0x30 secondary index buffer

    TPtList_4A6E60(int a1);
    TPt12 GetAt_4A6EE0(int i);
    int PushFront_4A6F50(const TPt12& p);
    int Append_4A6FF0(const TPt12& p);
    int FindIndex_4A7240(int a1);
    int M_4A7140(int a1, int a2);
    int RemoveAt_4A7060(int a1);
    int SetIndex_4A7270(int* src, int count);
    void ComputeLength_4A70C0();
    void AppendTo_4A72F0(TPtList_4A6E60* other);
    int Reserve_4A7580(int n);
    void Clear_4A7690();
    void ClearThunk_4A6ED0();
    float Dist_4A71D0(Vector3 p);   // 0x4A71D0
    void Save_4A7370(int fd);       // 0x4A7370
    void Load_4A7440(int fd);       // 0x4A7440
};
