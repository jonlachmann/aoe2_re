// T5BF470 — scenario trigger (methods 0x5BEF30..0x5BFC40), moved out of
// free_sim.cpp. Layout and notes: sim/T5BF470.hpp.
#include "Function.hpp"
#include "sim/T5BF470.hpp"

extern void __cdecl sub_499C40(void* a1, int a2);

// 0x5BEF30 — ctor: clear everything, state 1, +0x10 id -1, +0x3C owner.
MATCH_FUNC(0x5BEF30)
S5BEF30* S5BEF30::Init_5BEF30(int v)
{
    field_4 = 0;
    field_5 = 0;
    field_8 = 0;
    field_c = 0;
    field_14 = 0;
    field_18 = 0;
    field_1c = 0;
    field_20 = 0;
    field_24 = 0;
    field_28 = 0;
    field_2c = 0;
    field_30 = 0;
    field_34 = 0;
    field_38 = 0;
    field_0 = 1;
    field_10 = -1;
    field_3c = v;
    return this;
}

// 0x5BEF80 — load ctor: clear, then state, flags, text id, active flag,
// order/time, (1.6+) +0x38, the description and name texts, the effects
// (load ctor 0x5BDDF0, 0x74 each) and their order (1.3+, else identity),
// then the conditions (load ctor 0x5BD550, 0x4C each) and their order.
#include "sim/S5BFCC0.hpp"
extern void __cdecl rge_read_4BE980(int fd, void* p, int n);
extern "C" void* __cdecl sub_5F8FF0(unsigned int n, unsigned int size);   // calloc
// local view kept: the item load ctors as real C++ ctors (EH frame around `new`).
class T5BDDF0Eff { public: T5BDDF0Eff(int fd, unsigned char** table, int index); char pad_00[0x74]; };
class T5BD550Cond { public: T5BD550Cond(int fd, unsigned char** table, int index); char pad_00[0x4c]; };
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5BEF80)
Trig_5BEF80::Trig_5BEF80(int fd, S5BFCC0* owner)
{
    state_0 = 1;
    loop_4 = 0;
    active_5 = 0;
    order_8 = 0;
    text_c = 0;
    name_14 = 0;
    array_18 = 0;
    condOrder_1c = 0;
    count_20 = 0;
    array_28 = 0;
    effOrder_2c = 0;
    count_30 = 0;
    timer_38 = 0;
    textId_10 = -1;
    owner_3c = (int)owner;
    rge_read_4BE980(fd, &state_0, 4);
    rge_read_4BE980(fd, &loop_4, 1);
    rge_read_4BE980(fd, &textId_10, 4);
    rge_read_4BE980(fd, &active_5, 1);
    rge_read_4BE980(fd, &order_8, 4);
    if (g_65dcf8 >= 1.6)
        rge_read_4BE980(fd, &timer_38, 4);
    int len;
    rge_read_4BE980(fd, &len, 4);
    if (len > 0) {
        text_c = (int)sub_5F8FF0(1, len);
        rge_read_4BE980(fd, (void*)text_c, len);
    }
    rge_read_4BE980(fd, &len, 4);
    if (len > 0) {
        name_14 = (int)sub_5F8FF0(1, len);
        rge_read_4BE980(fd, (void*)name_14, len);
    }
    int i;
    rge_read_4BE980(fd, &count_30, 4);
    if (count_30 > 0) {
        array_28 = (int*)operator new(count_30 * 4);
        effOrder_2c = (int)operator new(count_30 * 4);
    }
    field_34 = count_30;
    for (i = 0; i < count_30; i++)
        array_28[i] = (int)new T5BDDF0Eff(fd, ((S5BFCC0*)owner_3c)->Names0C_47DA00(), i);
    if (g_65dcf8 >= 1.3) {
        for (i = 0; i < count_30; i++)
            rge_read_4BE980(fd, &((int*)effOrder_2c)[i], 4);
    } else {
        for (i = 0; i < count_30; i++)
            ((int*)effOrder_2c)[i] = i;
    }
    rge_read_4BE980(fd, &count_20, 4);
    if (count_20 > 0) {
        array_18 = (int*)operator new(count_20 * 4);
        condOrder_1c = (int)operator new(count_20 * 4);
    }
    field_24 = count_20;
    for (i = 0; i < count_20; i++)
        array_18[i] = (int)new T5BD550Cond(fd, ((S5BFCC0*)owner_3c)->Names08_47D9F0(), i);
    if (g_65dcf8 >= 1.3) {
        for (i = 0; i < count_20; i++)
            rge_read_4BE980(fd, &((int*)condOrder_1c)[i], 4);
    } else {
        for (i = 0; i < count_20; i++)
            ((int*)condOrder_1c)[i] = i;
    }
}
#endif

// Trigger condition / effect views (sim/S5BDBD0.hpp, sim/S5BE940.hpp) and
// the trigger system owner (+0x3C).
#include "sim/C_vt62C1E0.hpp"
extern void __cdecl sub_5F90B0(void* p);                 // free
class T5BF470Cond {                                        // S5BDBD0
public:
    void D_4378C0();                                       // folded empty dtor
    unsigned char Check_5BD640(int time, void* owner);         // evaluate (0 / 1 / 2)
    char Valid_5BDC20(void* owner, int a2, int a3, int a4);    // valid
    void Save_5BD600(int fd);
};
class T5BF470Eff {                                         // S5BE940
public:
    void D_5BDF70();                                       // free the strings
    void Execute_5BE0A0(void* owner);                            // execute
    char Valid_5BEC70(void* owner, int a2, int a3, int a4, int a5, int a6); // valid
    void Adjust_5BEC40(int removed);
    void Save_5BDFB0(int fd);
};
extern void __cdecl sub_4BEBD0(int fd, void* p, int n);    // write
#define OWNER_5BF470 ((S5BFCC0*)owner_3c)
#define COND_5BF470(i) ((T5BF470Cond*)(int*)array_18[i])
#define EFF_5BF470(i) ((T5BF470Eff*)(int*)array_28[i])

// 0x5BF270 — teardown: free the texts, remove every effect and condition and
// free the arrays.
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5BF270)
void T5BF470::Free_5BF270()
{
    if (text_c)
        sub_5F90B0((void*)text_c);
    if (name_14)
        sub_5F90B0((void*)name_14);
    while (count_30 > 0)
        Remove_5BF990(0);
    if (field_34 > 0) {
        sub_5F90B0((int*)array_28);
        sub_5F90B0((void*)effOrder_2c);
    }
    while (count_20 > 0)
        Remove_5BF6D0(0);
    if (field_24 > 0) {
        sub_5F90B0((int*)array_18);
        sub_5F90B0((void*)condOrder_1c);
    }
}

// 0x5BF300 — save: state, flags, text id, time, the two texts (length incl.
// NUL), the effects and their order, the conditions and their order.
MATCH_FUNC(0x5BF300)
void T5BF470::Save_5BF300(int fd)
{
    sub_4BEBD0(fd, &state_0, 4);
    sub_4BEBD0(fd, &loop_4, 1);
    sub_4BEBD0(fd, &textId_10, 4);
    sub_4BEBD0(fd, &active_5, 1);
    sub_4BEBD0(fd, &order_8, 4);
    sub_4BEBD0(fd, &timer_38, 4);
    int n;
    if (text_c)
        n = strlen((char*)text_c) + 1;
    else
        n = 0;
    sub_4BEBD0(fd, &n, 4);
    if (n > 0)
        sub_4BEBD0(fd, (void*)text_c, n);
    if (name_14)
        n = strlen((char*)name_14) + 1;
    else
        n = 0;
    sub_4BEBD0(fd, &n, 4);
    if (n > 0)
        sub_4BEBD0(fd, (void*)name_14, n);
    sub_4BEBD0(fd, &count_30, 4);
    int i;
    for (i = 0; i < count_30; i++)
        EFF_5BF470(i)->Save_5BDFB0(fd);
    for (i = 0; i < count_30; i++)
        sub_4BEBD0(fd, &((int*)effOrder_2c)[i], 4);
    sub_4BEBD0(fd, &count_20, 4);
    for (i = 0; i < count_20; i++)
        COND_5BF470(i)->Save_5BD600(fd);
    for (i = 0; i < count_20; i++)
        sub_4BEBD0(fd, &((int*)condOrder_1c)[i], 4);
}

// 0x5BF470 — tick an armed trigger (state 1) by n: every condition must hold
// (0x5BD640; 2 = failed for good -> state 3), then run every effect
// (0x5BE0A0); a non-looping trigger goes to state 2. Objective state changes
// post notification 0x8A once per tick (owner +0x04).
MATCH_FUNC(0x5BF470)
void T5BF470::Tick_5BF470(int n)
{
    if (state_0 != 1)
        return;
    timer_38 += n;
    int i;
    for (i = 0; i < count_20; i++) {
        int r = COND_5BF470(i)->Check_5BD640(timer_38, OWNER_5BF470->owner_00);
        if (r == 0)
            break;
        if (r == 2) {
            state_0 = 3;
            if (active_5 && !OWNER_5BF470->flag_04) {
                g_6645c4->Notify_40(0x8a, -1, -1, -1, 0);
                OWNER_5BF470->flag_04 = 1;
            }
            break;
        }
    }
    if (i == count_20) {
        for (i = 0; i < count_30; i++)
            EFF_5BF470(i)->Execute_5BE0A0(OWNER_5BF470->owner_00);
        timer_38 = 0;
        if (!loop_4) {
            state_0 = 2;
            if (active_5 && !OWNER_5BF470->flag_04) {
                g_6645c4->Notify_40(0x8a, -1, -1, -1, 0);
                OWNER_5BF470->flag_04 = 1;
            }
        }
    }
}
#endif

// 0x5BF570 / 0x5BF830 — append a new condition (S5BDBD0, ctor 0x5BD520) /
// effect (S5BE940, ctor 0x5BDDB0) built over the owner's field table, growing
// the item and order arrays by 10. The argument is unused.
// local view kept: the item ctors as real C++ ctors (EH frame around `new`).
class T5BF570Cond { public: T5BF570Cond(unsigned char** table, int index); char pad_00[0x4c]; };
class T5BF830Eff { public: T5BF830Eff(unsigned char** table, int index); char pad_00[0x74]; };
#ifndef MATCHED_NATIVE   // guest array_18 store; VC6-only like its neighbours
MATCH_FUNC(0x5BF570)
void* T5BF470::AddCond_5BF570(int a1)
{
    T5BF570Cond* c = new T5BF570Cond(OWNER_5BF470->Names08_47D9F0(), count_20);
    if (c) {
        while (count_20 >= field_24) {
            int* ni = (int*)operator new((field_24 + 10) * 4);
            int* no = (int*)operator new((field_24 + 10) * 4);
            if (field_24 > 0) {
                memcpy(ni, (int*)array_18, field_24 * sizeof(int*));
                memcpy(no, (int*)condOrder_1c, field_24 * 4);
                sub_5F90B0((int*)array_18);
                sub_5F90B0((void*)condOrder_1c);
            }
            condOrder_1c = (int)no;
            array_18 = ni;
            field_24 += 10;
        }
        array_18[count_20] = (int)c;
        ((int*)condOrder_1c)[count_20] = count_20;
        count_20++;
    }
    return c;
}
#endif

MATCH_FUNC(0x5BF6B0)
int T5BF470::Get_5BF6B0(int index)
{
    if (index >= count_20 || index < 0)
        return 0;
    return array_18[index];
}

// 0x5BF6D0 / 0x5BF990 — delete condition / effect index: free it, compact
// the array and the order list, renumber the order entries.
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5BF6D0)
bool T5BF470::Remove_5BF6D0(int index)
{
    if (index >= count_20 || index < 0)
        return false;
    T5BF470Cond* c = COND_5BF470(index);
    if (c) {
        c->D_4378C0();
        sub_5F90B0(c);
    }
    int i;
    for (i = index; i < count_20; i++)
        array_18[i] = array_18[i + 1];
    int pos = count_20;
    for (i = 0; i < count_20; i++) {
        if (((int*)condOrder_1c)[i] == index) {
            pos = i;
            break;
        }
    }
    for (i = pos; i < count_20; i++)
        ((int*)condOrder_1c)[i] = ((int*)condOrder_1c)[i + 1];
    count_20--;
    for (i = 0; i < count_20; i++) {
        if (((int*)condOrder_1c)[i] >= index)
            ((int*)condOrder_1c)[i]--;
    }
    return true;
}

// 0x5BF790 / 0x5BFA60 — move a condition / effect order entry.
MATCH_FUNC(0x5BF790)
int T5BF470::Move_5BF790(int from, int to)
{
    if (from < 0 || from >= count_20 || to < 0 || to >= count_20)
        return 0;
    int i;
    if (to < from) {
        int v = ((int*)condOrder_1c)[from];
        for (i = from; i > to; i--)
            ((int*)condOrder_1c)[i] = ((int*)condOrder_1c)[i - 1];
        ((int*)condOrder_1c)[to] = v;
        return 1;
    }
    if (to > from) {
        int v = ((int*)condOrder_1c)[from];
        for (i = from; i < to; i++)
            ((int*)condOrder_1c)[i] = ((int*)condOrder_1c)[i + 1];
        ((int*)condOrder_1c)[to] = v;
        return 1;
    }
    return 0;
}
#endif

MATCH_FUNC(0x5BF820)
int T5BF470::Get_5BF820()
{
    return *(int*)((char*)this + 0x30);
}

#ifndef MATCHED_NATIVE   // guest array_28 store; VC6-only like its neighbours
MATCH_FUNC(0x5BF830)
void* T5BF470::AddEff_5BF830(int a1)
{
    T5BF830Eff* e = new T5BF830Eff(OWNER_5BF470->Names0C_47DA00(), count_30);
    if (e) {
        while (count_30 >= field_34) {
            int* ni = (int*)operator new((field_34 + 10) * 4);
            int* no = (int*)operator new((field_34 + 10) * 4);
            if (field_34 > 0) {
                memcpy(ni, (int*)array_28, field_34 * sizeof(int*));
                memcpy(no, (int*)effOrder_2c, field_34 * 4);
                sub_5F90B0((int*)array_28);
                sub_5F90B0((void*)effOrder_2c);
            }
            effOrder_2c = (int)no;
            array_28 = ni;
            field_34 += 10;
        }
        array_28[count_30] = (int)e;
        ((int*)effOrder_2c)[count_30] = count_30;
        count_30++;
    }
    return e;
}
#endif

MATCH_FUNC(0x5BF970)
int T5BF470::Get_5BF970(int index)
{
    if (index >= count_30 || index < 0)
        return 0;
    return array_28[index];
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5BF990)
bool T5BF470::Remove_5BF990(int index)
{
    if (index >= count_30 || index < 0)
        return false;
    T5BF470Eff* e = EFF_5BF470(index);
    if (e) {
        e->D_5BDF70();
        sub_5F90B0(e);
    }
    int i;
    for (i = index; i < count_30; i++)
        array_28[i] = array_28[i + 1];
    int pos = count_30;
    for (i = 0; i < count_30; i++) {
        if (((int*)effOrder_2c)[i] == index) {
            pos = i;
            break;
        }
    }
    for (i = pos; i < count_30; i++)
        ((int*)effOrder_2c)[i] = ((int*)effOrder_2c)[i + 1];
    count_30--;
    for (i = 0; i < count_30; i++) {
        if (((int*)effOrder_2c)[i] >= index)
            ((int*)effOrder_2c)[i]--;
    }
    return true;
}
#endif

MATCH_FUNC(0x5BFA50)
int T5BF470::Get_5BFA50()
{
    return *(int*)((char*)this + 0x2c);
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5BFA60)
int T5BF470::Move_5BFA60(int from, int to)
{
    if (from < 0 || from >= count_30 || to < 0 || to >= count_30)
        return 0;
    int i;
    if (to < from) {
        int v = ((int*)effOrder_2c)[from];
        for (i = from; i > to; i--)
            ((int*)effOrder_2c)[i] = ((int*)effOrder_2c)[i - 1];
        ((int*)effOrder_2c)[to] = v;
        return 1;
    }
    if (to > from) {
        int v = ((int*)effOrder_2c)[from];
        for (i = from; i < to; i++)
            ((int*)effOrder_2c)[i] = ((int*)effOrder_2c)[i + 1];
        ((int*)effOrder_2c)[to] = v;
        return 1;
    }
    return 0;
}
#endif

// 0x5BFAF0 — assign the +0x14 name string (0x499C40).
MATCH_FUNC(0x5BFAF0)
void T5BF470::SetName_5BFAF0(int a1)
{
    sub_499C40((char*)this + 0x14, a1);
}

MATCH_FUNC(0x5BFB10)
void T5BF470::SetByte_5BFB10(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x5) = v;
}

MATCH_FUNC(0x5BFB20)
void T5BF470::SetInt_5BFB20(int v)
{
    *(int*)((char*)this + 0x8) = v;
}

// 0x5BFB30 — description text (0x499C40 assign) and string id.
MATCH_FUNC(0x5BFB30)
void T5BF470::SetText_5BFB30(int text, int id)
{
    sub_499C40((char*)this + 0xc, text);
    textId_10 = id;
}

// 0x5BFB50 — set the state; an active objective trigger posts 0x8A once.
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5BFB50)
void T5BF470::SetState_5BFB50(int state)
{
    if (state_0 != state) {
        state_0 = state;
        if (active_5 && !OWNER_5BF470->flag_04) {
            g_6645c4->Notify_40(0x8a, -1, -1, -1, 0);
            OWNER_5BF470->flag_04 = 1;
        }
    }
}
#endif

MATCH_FUNC(0x5BFBA0)
void T5BF470::SetByte_5BFBA0(unsigned char v)
{
    *(unsigned char*)((char*)this + 0x4) = v;
}

MATCH_FUNC(0x5BFBB0)
void S5BFBB0::Get_5BFBB0(int* out)
{
    *out = *(int*)((char*)this + 0x14);
}

MATCH_FUNC(0x5BFBC0)
char T5BF470::Get_5BFBC0()
{
    return *(char*)((char*)this + 0x5);
}

// 0x5BFBD0 — the +0x0C description text and +0x10 string id.
MATCH_FUNC(0x5BFBD0)
void S5BFBD0::M_5BFBD0(int* a, int* b)
{
    *a = field_c;
    *b = field_10;
}

MATCH_FUNC(0x5BFBF0)
int S5BFBF0::Get_5BFBF0()
{
    return *(int*)((char*)this + 0x0);
}

MATCH_FUNC(0x5BFC00)
char T5BF470::Get_5BFC00()
{
    return *(char*)((char*)this + 0x4);
}

// 0x5BFC10 — a trigger was removed: fix the effects' trigger indices.
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5BFC10)
void T5BF470::FixIndex_5BFC10(int removed)
{
    for (int i = 0; i < count_30; i++)
        EFF_5BF470(i)->Adjust_5BEC40(removed);
}

// 0x5BFC40 — the trigger is complete: at least one condition or effect and
// every one of them valid (0x5BEC70 / 0x5BDC20).
MATCH_FUNC(0x5BFC40)
char T5BF470::Check_5BFC40()
{
    if (count_30 == 0 && count_20 == 0)
        return 0;
    int i;
    for (i = 0; i < count_30; i++) {
        if (!EFF_5BF470(i)->Valid_5BEC70(OWNER_5BF470->owner_00, 0, 0, 0, 0, 0))
            return 0;
    }
    for (i = 0; i < count_20; i++) {
        if (!COND_5BF470(i)->Valid_5BDC20(OWNER_5BF470->owner_00, 0, 0, 0))
            return 0;
    }
    return 1;
}
#endif
