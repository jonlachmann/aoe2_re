#include "C_cluster_4B8B20.hpp"

MATCH_FUNC(0x4B8C10)
void C_cluster_4B8B20::SetRange_4B8C10(int a1, int a2)
{
    range_fc = a1;
    this->SetPos_4B8B20(a2);
}

// 0x4B8B20 — one-argument position setter. Store the input at +0x108, then:
// when +0x1B8 is 1, scale the primary position +0x138 by a1 when +0xFC > 0
// (element extent +0x124 / 2 plus the +0x140/+0x13C span, multiplied by a1,
// divided by +0xFC, added to +0x13C) and clamp it into [+0x13C, +0x140];
// otherwise, when +0xFC > 0, use +0x130 directly if a1 is +0xFC-1, else scale
// +0x128 the same way with the +0x130/+0x12C span, and clamp it into
// [+0x12C, +0x130]. Finally run 0x4B8A80 and dispatch slot 8 (+0x20) with 1.
MATCH_FUNC(0x4B8B20)
void C_cluster_4B8B20::SetPos_4B8B20(int a1)
{
    position_108 = a1;
    if (orientation_1b8 == 1)
    {
        if (range_fc > 0)
        {
            thumbX_138 = (thumbSize_124 / 2 + thumbMaxX_140 - thumbMinX_13c) * a1 /
                        range_fc + thumbMinX_13c;
        }
        if (thumbX_138 < thumbMinX_13c)
            thumbX_138 = thumbMinX_13c;
        else if (thumbX_138 > thumbMaxX_140)
            thumbX_138 = thumbMaxX_140;
    }
    else
    {
        if (range_fc > 0)
        {
            if (a1 == range_fc - 1)
                thumbY_128 = thumbMaxY_130;
            else
                thumbY_128 = (thumbSize_124 / 2 + thumbMaxY_130 - thumbMinY_12c) * a1 /
                            range_fc + thumbMinY_12c;
        }
        if (thumbY_128 < thumbMinY_12c)
            thumbY_128 = thumbMinY_12c;
        else if (thumbY_128 > thumbMaxY_130)
            thumbY_128 = thumbMaxY_130;
    }
    UpdateGeometry_4B8A80();
    SetRedraw_20(1);
}

// S4B8C30: ui/C_cluster_4B8B20.hpp
MATCH_FUNC(0x4B8C30)
void S4B8C30::SetFrames_4B8C30(int a, int b, int c, int d, int e)
{
    *(int*)((char*)this + 0x10c) = a;
    *(int*)((char*)this + 0x110) = b;
    *(int*)((char*)this + 0x114) = c;
    *(int*)((char*)this + 0x118) = d;
    *(int*)((char*)this + 0x11c) = e;
}

MATCH_FUNC(0x4B8C70)
void C_cluster_4B8B20::SetBevel_4B8C70(int a, unsigned char b, unsigned char c,
                          unsigned char d, unsigned char e, unsigned char f,
                          unsigned char g)
{
    *(int*)((char*)this + 0x1bc) = a;
    *(unsigned char*)((char*)this + 0x1c0) = b;
    *(unsigned char*)((char*)this + 0x1c1) = c;
    *(unsigned char*)((char*)this + 0x1c2) = d;
    *(unsigned char*)((char*)this + 0x1c3) = e;
    *(unsigned char*)((char*)this + 0x1c4) = f;
    *(unsigned char*)((char*)this + 0x1c5) = g;
}


