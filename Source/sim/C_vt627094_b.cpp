// C_vt627094 (unit action / game object, vtable 0x627094) — second TU for
// methods whose primary TU (C_vt627094.cpp) is being edited elsewhere.
// Views here use the authoritative C_vt627094.hpp read-only.
#include "C_vt627094.hpp"
#include "sim/C_cluster_525610.hpp"   // +0x10 sprite record

// The +0x18 sprite player (0x41A420 family) as these methods use it.
class T627094bSprite {
public:
    virtual void s00();
    virtual short Frame(C_cluster_525610* rec);                     // +0x04
    virtual void s02(); virtual void s03(); virtual void s04(); virtual void s05();
    virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09();
    virtual void s0a();
    virtual void SetFacing(C_cluster_525610* rec, short facing);    // +0x2c
    unsigned char Box_41AB80(int* x0, int* y0, int* x1, int* y1, C_cluster_525610* rec, int facing);
};

class C_vt627094_b : public C_vt627094 {
public:
    C_cluster_525610* rec() { return (C_cluster_525610*)field_10; }
    T627094bSprite* spr() { return (T627094bSprite*)field_18; }
    int Load_526FD0(int fd, T627094Owner* o);
    void Reid_527430();
    int Box_52AD70(int* x0, int* y0, int* x1, int* y1);
    char Hit_52B590(int ox, int oy, short x, short y, short r);
    char HitRect_52B670(int ox, int oy, short l, short t, short r, short b);
};

// 0x526920 — load constructor (3 args): field defaults, vtable 0x627094, then
// Load_526FD0(fd, owner) when `load`. Same vptr-view shape as 0x526890.
extern char g_vt_627094;
class C_vt627094_526920 {
public:
    void* vptr;
    C_vt627094_526920* Init_526920(int fd, T627094Owner* o, int load);
};
MATCH_FUNC(0x526920)
C_vt627094_526920* C_vt627094_526920::Init_526920(int fd, T627094Owner* o, int load)
{
#ifndef MATCHED_NATIVE
    C_vt627094_b* t = (C_vt627094_b*)this;
    t->field_70 = -1;
    t->field_10 = 0;
    t->field_78 = -1;
    t->field_14 = 0;
    t->field_50 = 0;
    t->field_54 = 0;
    t->field_5c = 0;
    t->field_60 = 0;
    t->field_64 = 0;
    t->field_6c = 0;
    t->field_74 = 0;
    t->field_75 = 0;
    t->field_76 = 0;
    t->field_7c = 0;
    vptr = &g_vt_627094;
    t->field_58 = 0;
    if (load)
        t->Load_526FD0(fd, o);
#endif
    return this;
}

// 0x527430 — re-register with the owner under a fresh object id: detach
// (+0x114), draw a new id (0x5EA4D0 when the unit's +0xB0 flag is set, else
// 0x5EA470) and re-attach (+0x110, the result kept in +0x58).
MATCH_FUNC(0x527430)
void C_vt627094_b::Reid_527430()
{
    field_0c->V114(this, field_49, field_4a, field_58);
    if (field_08->field_b0)
        field_04 = field_0c->field_8c->NewId_5EA4D0();
    else
        field_04 = field_0c->field_8c->NewId_5EA470();
    field_58 = field_0c->V110(this, field_49, field_4a);
}

// 0x52AD70 — the current frame's box: through the sprite player when there
// is one, else straight from the sprite record (0x526160).
class T52AD70Rec { public: int Box_526160(int* x0, int* y0, int* x1, int* y1, int facing, int a6); };
MATCH_FUNC(0x52AD70)
int C_vt627094_b::Box_52AD70(int* x0, int* y0, int* x1, int* y1)
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    if (!field_10)
        return 0;
    if (field_18)
        return spr()->Box_41AB80(x0, y0, x1, y1, rec(), field_35);
    return ((T52AD70Rec*)field_10)->Box_526160(x0, y0, x1, y1, field_35, 0);
#endif
}

// 0x52B590 — hit test the sprite at (x, y) relative to the object's screen
// position minus (ox, oy); with a radius r, also every offset in [-r, r).
MATCH_FUNC(0x52B590)
char C_vt627094_b::Hit_52B590(int ox, int oy, short x, short y, short r)
{
    if (field_10) {
        short frame;
        if (field_18)
            frame = ((T627094bSprite*)field_18)->Frame((C_cluster_525610*)field_10);
        else
            frame = 0;
        short dx = x - field_28 - ox;
        short dy = y - field_2a - oy;
        if (((C_cluster_525610*)field_10)->Hit_526470(dx, dy, field_35, frame))
            return 1;
        if (r) {
            for (short i = -r; i < r; i++) {
                for (short j = -r; j < r; j++) {
                    if (((C_cluster_525610*)field_10)->Hit_526470(dx + i, dy + j, field_35, frame))
                        return 1;
                }
            }
        }
    }
    return 0;
}

// 0x52B670 — does the sprite's frame box (at the screen position plus
// (ox, oy)) intersect the rectangle (l, t)-(r, b)?
// WIP (~52 lines): structure, stack slots and branch layout match; only the
// corner registers differ (original: left edi, top ebx, right ecx, bottom
// eax, field_28+ox kept twice). Tried all 24 corner orders x 4 expression
// forms (incl. X/Y temps, in-place x0 +=); the || pairing fixed the layout.
WIP_FUNC(0x52B670)
char C_vt627094_b::HitRect_52B670(int ox, int oy, short l, short t, short r, short b)
{
    if (field_10) {
        if (field_18) {
            ((T627094bSprite*)field_18)->SetFacing((C_cluster_525610*)field_10, field_35);
        } else {
            int frame = 0;
            ((C_cluster_525610*)field_10)->Frame_525A40(field_35, 0, &frame);
        }
        int x0, y0, x1, y1;
        if (Box_52AD70(&x0, &y0, &x1, &y1)) {
            short left = x0 + field_28 + ox;
            short top = y0 + field_2a + oy;
            short right = x1 + field_28 + ox;
            short bottom = y1 + field_2a + oy;
            if (left >= l && left <= r && top >= t && top <= b)
                return 1;
            if (right >= l && right <= r && bottom >= t && bottom <= b)
                return 1;
            if (l >= left && l <= right && t >= top && t <= bottom)
                return 1;
            if (r >= left && r <= right && b >= top && b <= bottom)
                return 1;
            if (l < left && r > right && ((t > top && t < bottom) || (b > top && b < bottom)))
                return 1;
            if (t < top && b > bottom && ((l > left && l < right) || (r > left && r < right)))
                return 1;
        }
    }
    return 0;
}

extern int __cdecl rand_5FCA45();
class T627094List {               // as in C_vt627094.cpp
public:
    C_vt627094** items;           // +0x00
    int count;                    // +0x04
};
class T52B9C0Type {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08();
    virtual char CanPlace(T627094Owner* o, float x, float y, int a3, int a4, int a5, int a6,
                          int a7, int a8, int a9, int a10, int a11);       // +0x24
    char pad_04[0x34 - 4];
    float f34;                    // +0x34 half width
    float f38;                    // +0x38 half height
};
class T52B9C0Obj {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b(); virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s1a(); virtual void s1b(); virtual void s1c(); virtual void s1d(); virtual void s1e(); virtual void s1f(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s2a(); virtual void s2b(); virtual void s2c(); virtual void s2d(); virtual void s2e(); virtual void s2f(); virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s3a(); virtual void s3b(); virtual void s3c(); virtual void s3d(); virtual void s3e(); virtual void s3f(); virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49(); virtual void s4a(); virtual void s4b(); virtual void s4c();
    virtual int Fit(float x, float y);                              // +0x134
};
struct T52BDA0Pos {
    char pad_00[0x16c];
    float x_16c;                  // +0x16C
    float y_170;                  // +0x170
    void Set(float x, float y) { x_16c = x; y_170 = y; }
};
class T52B9C0Self : public C_vt627094 {
public:
    char Scatter_52B840(int zone);
    void M_52B820(float x, float y, float z);
    T52BDA0Pos* M_52BDA0();
    char Place_52B9C0(int zone, float* px, float* py, T52B9C0Type* tt, T52B9C0Obj* t, float ox, float oy, float w, float h);
    char M_52BE30(char z, int zone);
};

// 0x52B840 — scatter the attached objects (+0x24, last first) around this
// one: each is placed next to the most recently placed object on a stack of
// up to 29 anchors (0x52B9C0), popping anchors that have no room left.
MATCH_FUNC(0x52B840)
char T52B9C0Self::Scatter_52B840(int zone)
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    float h[30], w[30], x[30], y[30];
    float px, py;
    int k = 1;
    char n = 0;
    x[1] = field_38;
    y[1] = field_3c;
    w[1] = field_08->field_34;
    h[1] = field_08->field_38;
    if (!field_24)
        return 0;
    for (int i = field_24->count - 1; i >= 0; i--) {
        T52B9C0Self* t = (T52B9C0Self*)field_24->items[i];
        while (k > 0) {
            if (Place_52B9C0(zone, &px, &py, (T52B9C0Type*)t->field_08, (T52B9C0Obj*)t, x[k], y[k], w[k], h[k])) {
                t->M_52B820(field_38, field_3c, field_40);
                t->VE4();
                t->SetLocation(px, py, field_40);
                if (t->M_52BDA0())
                    t->M_52BDA0()->Set(px, py);
                n++;
                if (k < 29) {
                    k++;
                    x[k] = px;
                    y[k] = py;
                    w[k] = t->field_08->field_34;
                    h[k] = t->field_08->field_38;
                }
                break;
            }
            k--;
        }
    }
    return n;
#endif
}

// 0x52B9C0 — try up to 50 random spots on the four sides of the (w, h) box
// around (ox, oy), padded by the type's half size: on the map, in `zone` (or
// a zone 0x52BE30 accepts) when zone != -1, placeable by the type (+0x24)
// and accepted by the object (+0x134). Cases 0/1 differ in source shape only
// (the original does not tail-merge them).
MATCH_FUNC(0x52B9C0)
char T52B9C0Self::Place_52B9C0(int zone, float* px, float* py, T52B9C0Type* tt, T52B9C0Obj* t, float ox, float oy, float w, float h)
{
#ifdef MATCHED_NATIVE
    return 0;
#else
    float w2 = w + w;
    float w0 = w;
    float h2 = h + h;
    float h0 = h;
    w = w + tt->f34 + 0.01f;
    h = h + tt->f38 + 0.01f;
    for (short i = 0; i < 50; i++) {
        switch (rand_5FCA45() * 4 / 32767) {
        case 0:
            *px = ox + w;
            *py = rand_5FCA45() * h2 * 3.0518509e-05f - h0 + oy;
            break;
        case 1:
            *px = ox - w;
            *py = oy + (rand_5FCA45() * h2 * 3.0518509e-05f - h0);
            break;
        case 2:
            *py = oy + h;
            *px = rand_5FCA45() * w2 * 3.0518509e-05f - w0 + ox;
            break;
        case 3:
            *py = oy - h;
            *px = rand_5FCA45() * w2 * 3.0518509e-05f - w0 + ox;
            break;
        }
        if (*px < 0.0f || *py < 0.0f)
            continue;
        T627094Map* map = field_0c->field_8c->field_34;
        if (!(map->field_08 > *px) || !(map->field_0c > *py))
            continue;
        if (zone != -1) {
            char z = Sound_52BDB0((int)*px, (int)*py);
            if ((unsigned char)z != zone && !M_52BE30(z, zone))
                continue;
        }
        if (tt->CanPlace(field_0c, *px, *py, 0, 1, 1, 1, 0, 1, 1, 0, 0))
            continue;
        if (t->Fit(*px, *py) == 1)
            return 1;
    }
    return 0;
#endif
}
