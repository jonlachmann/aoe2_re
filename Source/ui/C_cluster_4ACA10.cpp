#include "C_cluster_4ACA10.hpp"

MATCH_FUNC(0x4ACA10)
void C_cluster_4ACA10::Set_4ACA10(unsigned short a, unsigned short b)
{
    *(unsigned short*)((char*)this + 0x170) = a;
    *(unsigned short*)((char*)this + 0x172) = b;
}

// 0x4AEE80 — advance the eased move: past the end (or with no time left)
// snap to the end point and clear the duration; otherwise advance elapsed by
// rate*duration*(3*remaining/duration + 0.5) and place at start + t*delta.
// `k` must be split into two statements or VC6 evaluates rate*duration first.
MATCH_FUNC(0x4AEE80)
void C_cluster_4ACA10::Step_4AEE80()
{
    if (field_18c > 0.0f) {
        float r;
        if (field_18c * 0.5f < field_190)
            r = field_18c - field_190;
        else
            r = field_190;
        if (r < 0.0f) {
            field_168 = field_17c;
            field_16c = field_180;
            Set_4ACA10((unsigned short)field_168, (unsigned short)field_16c);
            field_18c = 0.0f;
            return;
        }
        float k = r / field_18c;
        k = k * 3.0f + 0.5f;
        field_190 += k * (field_8c->rate * field_18c);
        float f = field_190 / field_18c;
        float x = f * field_174 + field_184;
        field_168 = x;
        field_16c = f * field_178 + field_188;
        Set_4ACA10((unsigned short)x, (unsigned short)field_16c);
    }
}
