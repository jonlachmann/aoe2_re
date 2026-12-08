// Matrix3 — the engine 3x4 float matrix (declared in C_vt61CE24.hpp, used by
// C_vt61CE24::Rotate_48F6A0). Its 0x4875xx-0x4876xx helpers live here;
// 0x487580 (identity reset) is on the S487580 view below.
#include "app/C_vt61CE24.hpp"

extern float g_61c598;  // 1.0f

// 0x487580 — reset a 3x3 identity matrix (float fields).
class S487580 {
public:
    int field_00;
    int field_04;
    int field_08;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;

    int Reset_487580();
};

MATCH_FUNC(0x487580)
int S487580::Reset_487580()
{
    int result = 0;
    this->field_00 = 1065353216;
    this->field_04 = 0;
    this->field_08 = 0;
    this->field_0c = 0;
    this->field_10 = 0;
    this->field_14 = 1065353216;
    this->field_18 = 0;
    this->field_1c = 0;
    this->field_20 = 0;
    this->field_24 = 0;
    this->field_28 = 1065353216;
    this->field_2c = 0;
    return result;
}

// 0x4875B0 — axis-angle rotation (c = cos, s = sin, t = 1 - c) into the 3x3
// part, translation column zeroed. The x*z and y*z products are named locals:
// that keeps the original's dead `fst` of z*x and the in-place y*z multiply.
MATCH_FUNC(0x4875B0)
void Matrix3::Rotation_4875B0(float angle, Vector3* axis)
{
    float c = (float)cos(angle);
    float t = g_61c598 - c;
    float s = (float)sin(angle);
    float x = axis->x;
    float y = axis->y;
    float z = axis->z;
    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[0] = x * x * t + c;
    m[1] = y * x * t - z * s;
    float zx = z * x;
    m[2] = zx * t + y * s;
    m[4] = y * x * t + z * s;
    m[5] = y * y * t + c;
    float yz = y * z;
    m[6] = yz * t - x * s;
    m[8] = zx * t - y * s;
    m[9] = yz * t + x * s;
    m[10] = z * z * t + c;
}

// 0x487670 — transform a vector by the 3x3 part (translation ignored).
MATCH_FUNC(0x487670)
Vector3 Matrix3::Mul_487670(const Vector3& v) const
{
    Vector3 r;
    r.x = m[1] * v.y + m[2] * v.z + v.x * m[0];
    r.y = m[5] * v.y + m[4] * v.x + m[6] * v.z;
    r.z = m[9] * v.y + m[8] * v.x + m[10] * v.z;
    return r;
}
