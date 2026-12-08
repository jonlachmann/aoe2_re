// C_cluster_5CFC50 — 3-float vector {x, y, z}. The operators build their
// result in the shared temp at g_7715f0..f8 (zeroed by 0x5CFAF0) and return
// a copy of it by value.
#include "Function.hpp"
#include <math.h>

extern int g_7715f0;              // temp vector (x; y at +4, z at +8)
extern double g_61c590;           // |dot| epsilon
extern float g_61c598;            // dot upper clamp
extern float g_61c5a8;            // dot lower clamp
extern float g_61c584;            // angle for dot >= upper
extern float g_621400;            // angle for |dot| < epsilon
extern float g_621404;            // angle for dot <= lower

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

#define VEC_TMP (*(C_cluster_5CFC50*)&g_7715f0)

// 0x5CFAE0 — this TU's static initializer: zero the shared temp vector.
extern int g_7715f4;
extern int g_7715f8;
void Init_5CFAF0();
MATCH_FUNC(0x5CFAE0)
void sub_5CFAE0()
{
    Init_5CFAF0();
}

MATCH_FUNC(0x5CFAF0)
void Init_5CFAF0()
{
    *(volatile float*)&g_7715f0 = 0.0f;
    *(volatile float*)&g_7715f4 = 0.0f;
    *(volatile float*)&g_7715f8 = 0.0f;
}

// 0x5CFB10 — vector * scalar.
MATCH_FUNC(0x5CFB10)
C_cluster_5CFC50 C_cluster_5CFC50::Mul_5CFB10(float s) const
{
    VEC_TMP.x = s * x;
    VEC_TMP.y = s * y;
    VEC_TMP.z = s * z;
    return VEC_TMP;
}

// 0x5CFB60 — scalar * vector (cdecl free operator).
MATCH_FUNC(0x5CFB60)
C_cluster_5CFC50 Scale_5CFB60(float s, const C_cluster_5CFC50& v)
{
    VEC_TMP.x = s * v.x;
    VEC_TMP.y = s * v.y;
    VEC_TMP.z = s * v.z;
    return VEC_TMP;
}

// 0x5CFBB0 — vector / scalar.
MATCH_FUNC(0x5CFBB0)
C_cluster_5CFC50 C_cluster_5CFC50::Div_5CFBB0(float s) const
{
    VEC_TMP.x = x / s;
    VEC_TMP.y = y / s;
    VEC_TMP.z = z / s;
    return VEC_TMP;
}

// 0x5CFC00 — vector + vector.
MATCH_FUNC(0x5CFC00)
C_cluster_5CFC50 C_cluster_5CFC50::Add_5CFC00(const C_cluster_5CFC50& b) const
{
    VEC_TMP.x = b.x + x;
    VEC_TMP.y = b.y + y;
    VEC_TMP.z = b.z + z;
    return VEC_TMP;
}

// 0x5CFC50 — vector - vector.
MATCH_FUNC(0x5CFC50)
C_cluster_5CFC50 C_cluster_5CFC50::Sub_5CFC50(const C_cluster_5CFC50& b) const
{
    VEC_TMP.x = x - b.x;
    VEC_TMP.y = y - b.y;
    VEC_TMP.z = z - b.z;
    return VEC_TMP;
}

// 0x5CFCA0 — unary minus.
MATCH_FUNC(0x5CFCA0)
C_cluster_5CFC50 C_cluster_5CFC50::Neg_5CFCA0() const
{
    VEC_TMP.x = -x;
    VEC_TMP.y = -y;
    VEC_TMP.z = -z;
    return VEC_TMP;
}

// 0x5CFCF0 — cross product this x b.
MATCH_FUNC(0x5CFCF0)
C_cluster_5CFC50 C_cluster_5CFC50::Cross_5CFCF0(const C_cluster_5CFC50& b) const
{
    VEC_TMP.x = y * b.z - b.y * z;
    VEC_TMP.y = b.x * z - x * b.z;
    VEC_TMP.z = b.y * x - y * b.x;
    return VEC_TMP;
}

// 0x5CFD50 — distance from this point to the line through p along d:
// |(this - p) x d| / |d|.
MATCH_FUNC(0x5CFD50)
float C_cluster_5CFC50::LineDist_5CFD50(const C_cluster_5CFC50& p, const C_cluster_5CFC50& d) const
{
    C_cluster_5CFC50 a;
    a = Sub_5CFC50(p);
    float dx = d.x;
    float dy = d.y;
    float dz = d.z;
    float cx = a.y * dz - a.z * dy;
    float cy = a.z * dx - a.x * dz;
    float cz = a.x * dy - a.y * dx;
    float r = (float)sqrt((cz * cz + cy * cy + cx * cx) / (dz * dz + dy * dy + dx * dx));
    return r;
}

// 0x5CFDF0 — distance from this point to the line a..b; *inside = 1 when
// the foot of the perpendicular lies between a and b.
// WIP: 320 vs 317: the d / t frame slots and the dot-product term order
// differ (tried declaration order, init vs assign, 4 term orders).
WIP_FUNC(0x5CFDF0)
float C_cluster_5CFC50::SegDist_5CFDF0(const C_cluster_5CFC50& a, const C_cluster_5CFC50& b, int* inside) const
{
    C_cluster_5CFC50 d;
    d = b.Sub_5CFC50(a);
    float r = LineDist_5CFD50(a, d);
    C_cluster_5CFC50 t;
    t = Sub_5CFC50(a);
    if (d.z * t.z + d.y * t.y + t.x * d.x < 0.0f) {
        *inside = 0;
        return r;
    }
    t = Sub_5CFC50(b);
    d = d.Neg_5CFCA0();
    if (d.z * t.z + d.y * t.y + t.x * d.x < 0.0f) {
        *inside = 0;
        return r;
    }
    *inside = 1;
    return r;
}

// 0x5CFF30 — angle between unit vectors: acos(dot) with clamps.
MATCH_FUNC(0x5CFF30)
float C_cluster_5CFC50::Angle_5CFF30(const C_cluster_5CFC50& b) const
{
    float d = b.z * z + b.y * y + b.x * x;
    if (fabs(d) < g_61c590)
        return g_621400;
    if (!(d < g_61c598))
        return g_61c584;
    if (d <= g_61c5a8)
        return g_621404;
    return (float)acos(d);
}
