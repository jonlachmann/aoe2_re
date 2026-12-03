#include "C_vt6296A0.hpp"


// 0x550900 — constructor: base 0x40B6B0(a1, a2), clear +0x314, vtable.
class T40B6B0 {
public:
    T40B6B0* Init_40B6B0(int a1, int a2);
};
MATCH_FUNC(0x550900)
C_vt6296A0* C_vt6296A0::Init_550900(int a1, int a2)
{
    ((T40B6B0*)this)->Init_40B6B0(a1, a2);
    *(int*)((char*)this + 0x314) = 0;
    *(int*)((char*)this) = 0x6296a0;
    return this;
}

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td550980 {
public:
    void Other_550980();
};
class Sd550930 {
public:
    Sd550930* D_550930(int flags);
};
MATCH_FUNC(0x550930)
Sd550930* Sd550930::D_550930(int flags)
{
    ((Td550980*)this)->Other_550980();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x550980)
void C_vt6296A0::Init_550980()
{
    *(int*)((char*)this) = 0x6296a0;
    ((T40BCE0*)this)->Init_40BCE0();
}

#include "sim/C_cluster_5502B0.hpp"

// 0x5509A0 — 1 unless the area (+0x2FC/+0x300 inside +0x308/+0x30C) is valid
// and some pending node matches the unit's type (or its tile, for type -1).
// The original builds an unused local node (0x40B4F0 / 0x40B5E0, EH state 0).
#ifndef MATCHED_NATIVE
extern int g_664558;
class T5509A0Tmp {
public:
    T5509A0Tmp();                 // 0x40B4F0
    ~T5509A0Tmp();                // 0x40B5E0
    char pad_00[0x6c];
    T5509A0Tmp* next_6c;          // +0x6C
    T5509A0Tmp* prev_70;          // +0x70
    char pad_74[0x80 - 0x74];
};
#endif
MATCH_FUNC(0x5509A0)
int T6296A0List::M_5509A0(T5502B0Node* u)
{
#ifndef MATCHED_NATIVE
    if (f2fc > 0.0 && f300 > 0.0 && f308 > f2fc && f30c > f300) {
        if (u->Type_48F970() == 0x2d)
            return 1;
        if (g_664558 == 1)
            return 1;
        if (!f_f0)
            return 1;
        T5509A0Tmp tmp;
        tmp.next_6c = &tmp;
        tmp.prev_70 = &tmp;
        for (T5502B0Node* n = sentinel_f4.next_6c; n != &sentinel_f4 && n; n = n->next_6c) {
            if (n->Type_48F970() == u->Type_48F970()
                || (n->X_40A110() == u->X_40A110() && n->Y_40A120() == u->Y_40A120() && n->Type_48F970() == -1)) {
                if (!n->M_40B630() && !n->M_40A310())
                    return 1;
            }
        }
        return 0;
    }
#endif
    return 1;
}

// 0x550B60 — walk the tiles from (x0, y0) to (x1, y1) one step per axis and
// count the object's slot +0x24 path results: out[0] = 5s, out[1] = 0s.
class T550B60Obj {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08();
    virtual unsigned char Path_24(T5502B0Diplo* d, float x, float y, int a, int b, char c, int e, int f, int g, int h, int i, int j);
    char pad_04[0x6c - 4];
    char f6c;                     // +0x6C
};
MATCH_FUNC(0x550B60)
void T6296A0List::Line_550B60(T550B60Obj* o, int x0, int y0, int x1, int y1, int* out)
{
#ifndef MATCHED_NATIVE
    int dx, dy;
    if (x0 == x1)
        dx = 0;
    else
        dx = (x1 > x0) ? 1 : -1;
    if (y0 == y1)
        dy = 0;
    else
        dy = (y1 > y0) ? 1 : -1;
    int x = x0;
    int y = y0;
    out[0] = 0;
    out[1] = 0;
    for (;;) {
        float fy = (float)y + 0.5f;
        float fx = (float)x + 0.5f;
        int r = o->Path_24(ai_314->diplo_f0, fx, fy, 0, 1, o->f6c, 0, 1, 1, 1, 0, 0);
        if (r == 5)
            out[0]++;
        else if (r == 0)
            out[1]++;
        if (x == x1 && y == y1)
            break;
        x += dx;
        y += dy;
    }
#endif
}

// 0x5513B0 — a unit was placed: notify the first node of its type at its
// tile (0x40B660) and record the placement in the AI info (0x565100).
MATCH_FUNC(0x5513B0)
void T6296A0List::M_5513B0(T5502B0Unit* u, int a)
{
#ifndef MATCHED_NATIVE
    for (T5502B0Node* n = sentinel_f4.next_6c; n != &sentinel_f4 && n; n = n->next_6c) {
        if (n->Type_48F970() == u->type_8->id_10 && n->X_40A0E0() == u->x_38 && n->Y_40A0F0() == u->y_3c) {
            n->M_40B660(a);
            break;
        }
    }
    ((T5502B0Info*)ai_314->info_1658)->M_565100(u->type_8->id_10, (int)u->x_38, (int)u->y_3c, 1);
#endif
}
