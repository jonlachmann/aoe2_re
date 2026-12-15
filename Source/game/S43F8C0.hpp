// S43F8C0 — vector of 0x28-byte records (count +0, capacity +4, records +8):
// ctor 0x43F8B0, clear 0x43F8C0, append 0x43F8F0 (grows 5, then doubling),
// empty 0x43F9B0, id lookup 0x43F9C0, reserve 0x43F9F0. Bodies in
// game/free_game.cpp. Header created by the S7 structure pass from its
// TU-local views (S43F8B0, S43SetImmBulk, S43F8C0). The empty 0x43F9B0 is
// called on the vector argument of 0x4400F0, which then appends (0x43F8F0).
#pragma once

#include "Function.hpp"

struct V43F8C0 { int x, y, z; V43F8C0() { x = 0; y = 0; z = 0; } };
struct R43F8C0 {                  // 0x28 bytes
    int a_00, b_04, c_08;         // +0x00..+0x08 (-1 = unset)
    V43F8C0 v_0c;                 // +0x0C
    V43F8C0 v_18;                 // +0x18
    int d_24;                     // +0x24
    R43F8C0() : a_00(-1), b_04(-1), c_08(-1), d_24(0) {}
    void Set(int a, int b, int c, V43F8C0 v1, V43F8C0 v2, int d)
    { a_00 = a; b_04 = b; c_08 = c; v_0c = v1; v_18 = v2; d_24 = d; }
};
class S43F8C0 {
public:
    int count_00;                 // +0x00
    int cap_04;                   // +0x04
    R43F8C0* data_08;             // +0x08
    S43F8C0* Init_43F8B0();
    void Clear_43F8C0();
    int Add_43F8F0(int a, int b, int c, int d, V43F8C0* v1, V43F8C0* v2);
    void Empty_43F9B0();
    int Has_43F9C0(int id);
    int Reserve_43F9F0(int n);
};
