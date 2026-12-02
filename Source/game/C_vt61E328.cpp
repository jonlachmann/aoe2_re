#include "C_vt61E328.hpp"

extern float g_61c598;
extern float g_61C584;

// Helper views used by 0x435AD0 (visibility/conversion tick).
struct T435AD0Tbl { int count; int pad; int xy[1]; };
struct T435AD0Map { char pad[0x8edc]; T435AD0Tbl** tbl_8edc; };
class T435AD0Player { public: int Get_48F970(); };
class T435AD0World {
public:
    char pad_00[0x34]; T435AD0Map* map_34;
    char pad_38[0x48 - 0x38]; short count_48; short pad_4a;
    T435AD0Player** players_4c;
    char pad_50[0xa8 - 0x50]; float dt_a8;
    int Has_5E68A0(int id);
    int Get_5E68C0(int id);
};
struct T435AD0Owner { char pad[0x8c]; T435AD0World* world_8c; char pad90[0x9c - 0x90]; int id_9c; };
struct T435AD0Type { char pad[4]; unsigned char kind_4; char pad5[0x16 - 5]; short w_16; };
class T435AD0Obj6c { public: void M_412C30(int v); };
class T435AD0Vis { public: void M_5DCEF0(int a, int b, int x, int y, int c, int d, unsigned int o, unsigned int n, void* p); };
class T435AD0Snd { public: void M_5D3AA0(int a, int b, int c, int d); };
class T435AD0App {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10();
    virtual T435AD0Snd* Snd_2c();
    T435AD0Player* Cur_41F840();
    void M_4222C0(int a, int b, int c);
};
extern T435AD0App* g_6645c4;
extern T435AD0Vis* g_772278;
extern unsigned int* g_77227c[];

MATCH_FUNC(0x434BE0)
float C_vt61E328::Get_434BE0(int unused)
{
    (void)unused;
    return g_61c598;
}

MATCH_FUNC(0x435810)
unsigned char C_vt61E328::M_435810()
{
    if (field_168 > g_61C584)
        return 0;
    else
        return 1;
}

MATCH_FUNC(0x4359B0)
void C_vt61E328::M_4359B0(int* a, int* b)
{
    *a = *(int*)((char*)field_08 + 0x134);
    *b = *(int*)((char*)field_08 + 0x160);
}

MATCH_FUNC(0x4359E0)
void C_vt61E328::M_4359E0(int* a, int* b)
{
    *a = *(int*)((char*)field_08 + 0x140);
    *b = *(int*)((char*)field_08 + 0x164);
}

MATCH_FUNC(0x435AD0)
unsigned char C_vt61E328::M_435AD0()
{
#ifndef MATCHED_NATIVE
    if (field_168 > g_61C584) {
        field_168 -= owner_0c->world_8c->dt_a8;
        if (field_168 < g_61C584)
            field_168 = 0;
    }
    unsigned char r = M_4088C0();
    if (field_04 >= 0 && field_1c != 0) {
        int x, y;
        unsigned int old;
        C_vt61E328* p;
        if (((T435AD0Type*)field_08)->kind_4 == 0x50 && (p = field_1c4) != 0) {
            x = (int)p->x_38;
            y = (int)p->y_3c;
            old = vis_15c;
            vis_15c = g_77227c[y][x];
            if (p->radius_160 > 0) {
                T435AD0Tbl* t = owner_0c->world_8c->map_34->tbl_8edc[p->radius_160 - 1];
                int n = t->count;
                if (n >= 1) {
                    int* q = t->xy;
                    do {
                        vis_15c |= g_77227c[q[1] + y][q[0] + x];
                        q += 2;
                    } while (--n);
                }
            }
        } else {
            x = (int)x_38;
            y = (int)y_3c;
            old = vis_15c;
            vis_15c = g_77227c[y][x];
            if (radius_160 > 0) {
                T435AD0Tbl* t = owner_0c->world_8c->map_34->tbl_8edc[radius_160 - 1];
                int n = t->count;
                if (n >= 1) {
                    int* q = t->xy;
                    do {
                        vis_15c |= g_77227c[q[1] + y][q[0] + x];
                        q += 2;
                    } while (--n);
                }
            }
        }
        unsigned int nv = vis_15c;
        if (nv != old) {
            g_772278->M_5DCEF0(field_04, owner_0c->id_9c, x, y, field_161,
                               ((T435AD0Type*)field_08)->w_16, old, nv, field_138);
            if (field_16c) {
                T435AD0World* w = owner_0c->world_8c;
                int found = -1;
                int i;
                for (i = 1; i < w->count_48; i++) {
                    if (i != owner_0c->id_9c && (nv & (1 << i)) > 0) {
                        found = i;
                        break;
                    }
                }
                if (found >= 0 && !w->players_4c[found]->Get_48F970()) {
                    T435AD0Player* pl = owner_0c->world_8c->players_4c[found];
                    SetOwner_4c(pl);
                    if (pl == g_6645c4->Cur_41F840()) {
                        if (((T435AD0Type*)field_08)->kind_4 != 0x50 || field_1c4 == 0) {
                            g_6645c4->M_4222C0(0x26, 0, 0);
                            T435AD0Snd* s = g_6645c4->Snd_2c();
                            if (s)
                                s->M_5D3AA0(field_04, 0x5dc, 2, 4);
                        }
                    }
                    if (field_16c == 1)
                        field_16c = 0;
                }
            }
        }
    }
    if (field_6c && owner_0c->world_8c->Has_5E68A0(owner_0c->id_9c))
        field_6c->M_412C30(owner_0c->world_8c->Get_5E68C0(owner_0c->id_9c));
    return r;
#else
    return 0;
#endif
}

MATCH_FUNC(0x436B20)
int C_vt61E328::M_436B20()
{
    Vat_40(((S436B20Sub*)field_08)->field_18);
    return 1;
}

MATCH_FUNC(0x436B40)
float C_vt61E328::Get_436B40()
{
    return *(float*)((char*)field_08 + 0x140);
}

MATCH_FUNC(0x436C50)
float C_vt61E328::Get_436C50()
{
    return *(float*)((char*)field_08 + 0x134);
}

MATCH_FUNC(0x436C60)
float C_vt61E328::Get_436C60()
{
    return *(float*)((char*)field_08 + 0x158);
}

MATCH_FUNC(0x436220)
void C_vt61E328::M_436220(int a, int b)
{
    Vat_180(a, 1.0f, b);
}
