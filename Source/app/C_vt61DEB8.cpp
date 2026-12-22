#include "C_vt61DEB8.hpp"
#include "C_vt61DE70.hpp"

extern int g_74079c;


// 0x41B020 — constructor: base 0x41AC60 without the shadow, then pick the
// frame rate and (for random-start graphics) a random first frame.
extern int __cdecl rand_5FCA45();
#define G41B020 ((C_vt61DEB8_Gfx*)field_04)
MATCH_FUNC(0x41B020)
RGE_Active_Animated_Sprite* RGE_Active_Animated_Sprite::Ctor_41B020(int gfx, int a2, int a3)
{
    ((RGE_Active_Sprite*)this)->Ctor_41AC60(gfx, a2, a3, 0);
    speed_28 = 0;
    *(int*)this = 0x61deb8;
    field_08 = 2;
    field_20 = 0;
    rate_18 = G41B020->frame_time;
    if (rate_18 < 0.001)
        rate_18 = 0.001f;
    if (G41B020->flags & 4) {
        if (G41B020->frame_time <= 0.0f) {
            field_14 = rand_5FCA45() * G41B020->frames / 0x7fff;
        } else {
            float total = G41B020->frames * G41B020->frame_time + G41B020->f6c;
            float t = rand_5FCA45() * total * 3.0518509e-05f;
            field_14 = (short)(t / G41B020->frame_time);
            if (field_14 >= G41B020->frames) {
                field_14 = G41B020->frames - 1;
                rate_18 = t - field_14 * G41B020->frame_time;
            }
        }
        field_20 = field_14;
    } else
        field_14 = 0;
    accum_1c = 0;
    field_22 = 0;
    field_23 = 0;
    field_24 = 1;
    return this;
}
#undef G41B020

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

MATCH_FUNC(0x41B170)
RGE_Active_Animated_Sprite* RGE_Active_Animated_Sprite::D_41B170(int flags)
{
    Init_41B240();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
// 0x41B190 — load ctor: base sprite 0x41AD20(fd, a2), then the animation state.
extern void __cdecl sub_4BE980(int fd, void* buf, int n);
class B41B190 {
public:
    B41B190(int fd, int a2);      // 0x41AD20
    ~B41B190();                   // 0x41ADA0
    void* vtbl_00;                // +0x00
    int field_04;                 // +0x04
    unsigned char field_08;       // +0x08
    char pad_09[0x18 - 9];
};
class T_41B190 : public B41B190 {
public:
    float rate_18;                // +0x18
    float accum_1c;               // +0x1c
    short field_20;               // +0x20
    unsigned char field_22;       // +0x22
    char field_23;                // +0x23
    unsigned char field_24;       // +0x24
    char pad_25[3];
    float speed_28;               // +0x28
    T_41B190(int fd, int a2);
};
MATCH_FUNC(0x41B190)
T_41B190::T_41B190(int fd, int a2) : B41B190(fd, a2)
{
    vtbl_00 = (void*)0x61deb8;
    field_08 = 2;
    sub_4BE980(fd, &rate_18, 4);
    sub_4BE980(fd, &accum_1c, 4);
    sub_4BE980(fd, &field_20, 2);
    sub_4BE980(fd, &field_22, 1);
    sub_4BE980(fd, &field_23, 1);
    sub_4BE980(fd, &field_24, 1);
    sub_4BE980(fd, &speed_28, 4);
}
#endif

MATCH_FUNC(0x41B240)
void RGE_Active_Animated_Sprite::Init_41B240()
{
    *(int*)((char*)this) = 0x61deb8;
    ((RGE_Active_Sprite*)this)->Init_41ADA0();
}

// 0x41B250 — save: the base sprite (0x41ADD0), then the animation state.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);
MATCH_FUNC(0x41B250)
void RGE_Active_Animated_Sprite::Save_41B250(int fd)
{
    ((RGE_Active_Sprite*)this)->Save_41ADD0(fd);
    sub_4BEBD0(fd, &rate_18, 4);
    sub_4BEBD0(fd, &accum_1c, 4);
    sub_4BEBD0(fd, &field_20, 2);
    sub_4BEBD0(fd, &field_22, 1);
    sub_4BEBD0(fd, &field_23, 1);
    sub_4BEBD0(fd, &field_24, 1);
    sub_4BEBD0(fd, &speed_28, 4);
}

// Advance the animation by dt at the given speed; sets field_22 when the frame
// changed and field_23 when it ran past the last frame.
MATCH_FUNC(0x41B2C0)
void RGE_Active_Animated_Sprite::Update_41B2C0(float dt, float spd)
{
    C_vt61DEB8_Gfx* g = (C_vt61DEB8_Gfx*)field_04;
    field_22 = 0;
    field_23 = 0;
    if (g && field_24) {
        if (field_14 >= g->frames)
            field_14 = g->frames - 1;
        if (g->flags & 1) {
            float acc = accum_1c += dt;
            if (speed_28 != spd) {
                if (g->f64 != 0.0 && spd != 0.0)
                    rate_18 = g->frame_time * g->f64 / spd;
                else
                    rate_18 = g->frame_time;
                if (rate_18 < 0.001)
                    rate_18 = 0.001f;
                speed_28 = spd;
            }
            if (acc >= rate_18) {
                field_22 = 1;
                field_20 = field_14;
                short n = (short)(acc / rate_18);
                accum_1c = acc - n * rate_18;
                if (spd > 0.0 || g->f64 == 0.0) {
                    field_14 += (unsigned char)n;
                    if (field_14 >= g->frames)
                        field_23 = 1;
                }
                if (g->f64 != 0.0 && spd != 0.0)
                    rate_18 = g->f64 * g->frame_time / spd;
                else
                    rate_18 = g->frame_time;
                if (rate_18 < 0.001)
                    rate_18 = 0.001f;
                speed_28 = spd;
                if (!field_23)
                    return;
                if (g->f6c > 0.0 && field_24 != 2) {
                    rate_18 = g->f6c - (field_14 - g->frames) * g->frame_time;
                    field_14 = g->frames - 1;
                    field_24 = 2;
                    field_23 = 0;
                } else {
                    field_24 = 1;
                    while (field_14 >= g->frames)
                        field_14 -= g->frames;
                }
            }
        }
    }
    if (field_23 && (g->flags & 8)) {
        field_24 = 0;
        field_14 = g->frames - 1;
    }
}

// Draw the current frame at the given offset (owner-only when field_16), then
// redraw the shadow/trail once after a frame change (unless g_74079c).
MATCH_FUNC(0x41B4D0)
void RGE_Active_Animated_Sprite::Draw_41B4D0(short facing, int x, int y, int a4, int a5,
                             int a6, int a7, C_vt61DEB8_View* view)
{
    C_vt61DEB8_Drawer* d = (C_vt61DEB8_Drawer*)field_04;
    if (!d)
        return;
    if (!field_16 ||
        (view && view->own_0c->id_9c == view->own_0c->plr_8c->id_94))
        d->Draw_525D20(facing, field_14, x_0c + x, y_10 + y, a4, a5, a6,
                       a7, 0);
    if (field_22) {
        if (!g_74079c)
            ((C_vt61DEB8_Drawer*)field_04)->Shadow_525880(field_20, field_14,
                                                         facing, view, 0, 0);
        field_22 = 0;
    }
}

// 0x41B580 — slot +0x14: the 0x525E50 draw at the offset, then the shadow
// redraw once after a frame change.
MATCH_FUNC(0x41B580)
void RGE_Active_Animated_Sprite::M_41B580(short a1, int x, int y, int a4, int a5,
                          C_vt61DEB8_View* view)
{
    if (!field_04)
        return;
    ((C_vt61DEB8_Drawer*)field_04)->Draw_525E50(a1, field_14, x_0c + x, y_10 + y,
                                             a4, a5);
    if (field_22) {
        ((C_vt61DEB8_Drawer*)field_04)->Shadow_525880(field_20, field_14, a1,
                                                     view, 0, 0);
        field_22 = 0;
    }
}

MATCH_FUNC(0x41B600)
void RGE_Active_Animated_Sprite::M_41B600(short v)
{
    this->field_14 = v;
    this->field_20 = v;
}

MATCH_FUNC(0x41B610)
bool RGE_Active_Animated_Sprite::Check_41B610()
{
    int v1 = this->field_04;
    if (!v1)
        return false;
    return this->field_24 != 0 && (*(unsigned char*)(v1 + 0x70) & 1) != 0;
}

// 0x41B630 — 1 when the frame changed and either wrapped or the word `p` lies
// in the half-open frame interval (current, previous].
MATCH_FUNC(0x41B630)
int RGE_Active_Animated_Sprite::M_41B630(short p)
{
    if (field_22 != 0 &&
        (field_23 != 0 || (field_14 >= p && field_20 < p)))
        return 1;
    return 0;
}

MATCH_FUNC(0x41B660)
char RGE_Active_Animated_Sprite::Get_41B660()
{
    return this->field_23;
}

MATCH_FUNC(0x41B670)
short RGE_Active_Animated_Sprite::Get_41B670(short a1)
{
    short r = 0;
    if (field_04)
        ((C_vt61DEB8_Drawer*)field_04)->Frame_525A40(a1, field_14, &r);
    return r;
}

MATCH_FUNC(0x41B6A0)
char RGE_Active_Animated_Sprite::M_41B6A0(int a1, int a2, int a3, int a4, int a5)
{
    if (!field_04)
        return 0;
    return ((C_vt61DEB8_Drawer*)field_04)->Box_526160(a1, a2, a3, a4, a5, field_14);
}

MATCH_FUNC(0x41B6E0)
void RGE_Active_Animated_Sprite::Move_41B6E0()
{
    unsigned short v = field_14;
    field_22 = 1;
    field_20 = v;
    field_14 = 0;
}
