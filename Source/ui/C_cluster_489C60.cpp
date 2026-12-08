#include "C_cluster_489C60.hpp"

extern double g_61c590;           // |d| epsilon (1e-7f)

// Copy a by-value vector into *d (gives the original's load-then-store copy).
static inline void CopyV(Vector3* d, Vector3 s) { *d = s; }

// 0x489CD0 — flat unit direction from -> to (y dropped); same body as
// C_vt61CE24 0x4919E0 minus its a == b branch.
MATCH_FUNC(0x489CD0)
int C_cluster_489C60::Dir_489CD0(Vector3* from, Vector3* to, Vector3* out)
{
    CopyV(out, *to - *from);
    out->y = 0.0f;
    out->Normalize();
    return 1;
}

// 0x489D40 — signed turn angle from a2 to a1, optionally clamped to
// a3 * +0x9C; negative when the cross product points up.
MATCH_FUNC(0x489D40)
float C_cluster_489C60::Turn_489D40(Vector3* a1, Vector3* a2, float a3, int clamp)
{
    float ang = a2->Angle(*a1);
    float lim = a3 * field_9c;
    if (clamp == 1 && ang > lim)
        ang = lim;
    Vector3 c;
    c = a2->Cross(*a1);
    if (c.y > 0.0f)
        return -ang;
    return ang;
}

// 0x489DD0 — 0 when a3 is no farther from a2 than a1 (flat distance);
// 2 when a1 is nearer a2 than a3 or a3 is within 0.1 of a2; else 1.
// WIP: only B's z*z differs (original fld B.z; fld st(0); fmulp, ours
// fld/fmul mem as for A). Tried term orders, (float)/double sqrt, dB local,
// cached bz, inline FlatR/FlatV helpers, early-return shape, permute --climb 5.
WIP_FUNC(0x489DD0)
int C_cluster_489C60::Side_489DD0(Vector3* a1, Vector3* a2, Vector3* a3, int unused)
{
    Vector3 A, B, C;
    A = *a1 - *a2;
    B = *a1 - *a3;
    C = *a3 - *a2;
    float dA = (float)sqrt(A.x * A.x + A.z * A.z);
    float dC = C.Magnitude();
    if (dC > dA) {
        if (dA < (float)sqrt(B.x * B.x + B.z * B.z) || dC < 0.1f)
            return 2;
        return 1;
    }
    return 0;
}

// 0x489EE0 — factorA * factorB + addend; the fourth argument is unused.
MATCH_FUNC(0x489EE0)
double C_cluster_489C60::MultiplyAdd_489EE0(float addend, float factorA,
                                            float factorB, int unused)
{
    (void)unused;
    return factorA * factorB + addend;
}

// 0x489EF0 / 0x489F50 / 0x489FB0 — move along axis +0x40 / +0x4C / +0x58.
MATCH_FUNC(0x489EF0)
void C_cluster_489C60::Move_489EF0(float d)
{
    if (fabs(d) > g_61c590) {
        pos_34 += d * axis_40;
        Changed_98(0, 1);
    }
}

MATCH_FUNC(0x489F50)
void C_cluster_489C60::Move_489F50(float d)
{
    if (fabs(d) > g_61c590) {
        pos_34 += d * axis_4c;
        Changed_98(0, 1);
    }
}

MATCH_FUNC(0x489FB0)
void C_cluster_489C60::Move_489FB0(float d)
{
    if (fabs(d) > g_61c590) {
        pos_34 += d * axis_58;
        Changed_98(0, 1);
    }
}

// 0x48A010 — rotate axes +0x40/+0x58 about +0x4C and renormalise them.
MATCH_FUNC(0x48A010)
void C_cluster_489C60::Rotate_48A010(float angle)
{
    if (fabs(angle) > g_61c590) {
        Matrix3 m;
        m.Rotation_4875B0(angle, &axis_4c);
        axis_40 = m * axis_40;
        axis_58 = m * axis_58;
        axis_40.Normalize();
        axis_58.Normalize();
        Changed_98(0, 1);
    }
}
