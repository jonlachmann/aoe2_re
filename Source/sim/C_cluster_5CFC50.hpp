// C_cluster_5CFC50 — class; layout promoted from the TU-local view C_cluster_5CFC50
// (sim/C_cluster_5CFC50.cpp) by the S6 structure pass.
#pragma once

#include "Function.hpp"


class C_cluster_5CFC50 {
public:
    float x;                      // +0x00
    float y;                      // +0x04
    float z;                      // +0x08

    C_cluster_5CFC50 Mul_5CFB10(float s) const;
    C_cluster_5CFC50 Div_5CFBB0(float s) const;
    C_cluster_5CFC50 Add_5CFC00(const C_cluster_5CFC50& b) const;
    C_cluster_5CFC50 Sub_5CFC50(const C_cluster_5CFC50& b) const;
    C_cluster_5CFC50 Neg_5CFCA0() const;
    C_cluster_5CFC50 Cross_5CFCF0(const C_cluster_5CFC50& b) const;
    float LineDist_5CFD50(const C_cluster_5CFC50& p, const C_cluster_5CFC50& d) const;
    float SegDist_5CFDF0(const C_cluster_5CFC50& a, const C_cluster_5CFC50& b, int* inside) const;
    float Angle_5CFF30(const C_cluster_5CFC50& b) const;
};
