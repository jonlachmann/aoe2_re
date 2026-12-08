#include "C_vt6289FC.hpp"


// 0x545050 — construct via helper then install vtable 0x6289FC.
extern char g_vt_6289FC;
class Tc405790 {
public:
    void Other_405790(int a1);
};
class Sc545050 {
public:
    Sc545050* Init_545050(int a1);
};
MATCH_FUNC(0x545050)
Sc545050* Sc545050::Init_545050(int a1)
{
    ((Tc405790*)this)->Other_405790(a1);
    *(void**)this = &g_vt_6289FC;
    return this;
}

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td545090 {
public:
    void Other_545090();
};
class Sd545070 {
public:
    Sd545070* D_545070(int flags);
};
MATCH_FUNC(0x545070)
Sd545070* Sd545070::D_545070(int flags)
{
    ((Td545090*)this)->Other_545090();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x545090)
void C_vt6289FC::M_545090()
{
    ((T4057D0*)this)->Init_4057D0();
}

MATCH_FUNC(0x545850)
TObj545850 *C_vt6289FC::Make_545850(TKey545850 *a1, int a2, int a3, int a4, int a5)
{
#ifndef MATCHED_NATIVE
    switch (a1->type_6) {
    case 101:
        if (a2)
            return new T53D900(this->field_4, a1, a2);
        return new T53D9A0(this->field_4, a1, a3, a4, a5);
    case 104:
        if (a2)
            return new T53F470(this->field_4, a1, a2);
        return new T53F520(this->field_4, a1, a3, a4, a5);
    case 105:
        if (a2)
            return new T542A80(this->field_4, a1, a2);
        return new T542B00(this->field_4, a1, a3, a4, a5);
    case 123:
        return new T544D80(this->field_4, -1);
    case 107:
        if (a2)
            return new T53CC90(this->field_4, a1, a2);
        return new T53CD00(this->field_4, a1, a3, a4, a5);
    case 120:
        return new T54CD30(this->field_4);
    case 108:
        if (a2)
            return new T540CA0(this->field_4, a1, a2);
        return new T540D30(this->field_4, a1, a3, a4, a5);
    case 121:
        return new T541050(this->field_4, a1);
    case 122:
        return new T5412E0(this->field_4, a1, a2);
    case 149:
        return new T549350(this->field_4, a1, a2);
    case 110:
        if (a2)
            return new T543310(this->field_4, a1, a2);
        return new T5433C0(this->field_4, a1, a3, a4, a5);
    case 106:
        if (a2)
            return new T548640(this->field_4, a1, a2);
        return new T5486D0(this->field_4, a1, a3, a4, a5);
    case 111:
        if (a2)
            return new T54B0F0(this->field_4, a1, a2);
        return new T54B1A0(this->field_4, a1, a3, a4, a5);
    case 3:
        return new T402E10(this->field_4, a1, a2);
    case 12:
        return new T408F00(this->field_4, a1, a3, a4, a5);
    case 131:
        return new T5478B0(this->field_4, a1, a3, a4, a5);
    case 132:
        return new T547240(this->field_4, a1, a2);
    case 125:
        return new T54C060(this->field_4, a2, a3, a4, -1);
    case 135:
        return new T53E870(this->field_4, a2);
    case 136:
        return new T5462A0(this->field_4, a1, a2);
    default:
        return ((T405B70 *)this)->Make_405B70(a1, a2, a3, a4, a5);
    }
#else
    return 0;
#endif
}

// 0x546180 — drop every listed object whose state is 1 or 3 (delete it and
// free its node); returns the number of objects kept.
MATCH_FUNC(0x546180)
int C_vt6289FC::Purge_546180()
{
    int n = 0;
    if (list_8 == 0)
        return 0;
    TNode546180* prev = 0;
    TNode546180* p = list_8;
    while (p) {
        char st = p->obj_0->State();
        if (st == 1 || st == 3) {
            TNode546180* next = p->next_4;
            if (prev == 0)
                list_8 = next;
            else
                prev->next_4 = next;
            if (p->obj_0)
                p->obj_0->Delete(1);
            sub_5F90B0(p);
            p = next;
        } else {
            prev = p;
            p = p->next_4;
            n++;
        }
    }
    return n;
}
