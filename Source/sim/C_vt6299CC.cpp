#include "C_vt6299CC.hpp"

MATCH_FUNC(0x56ABB0)
void C_vt6299CC::Wrap_56ABB0(int arg)
{
    ((T579640*)((char*)this + 0x40e4))->Get_579640(arg);
}

MATCH_FUNC(0x56ABD0)
void C_vt6299CC::Wrap_56ABD0(int arg)
{
    ((T567BC0*)((char*)this + 0x1658))->Get_567BC0(arg);
}

MATCH_FUNC(0x56ABF0)
void C_vt6299CC::Wrap_56ABF0(int arg)
{
    ((T567BD0*)((char*)this + 0x1658))->Get_567BD0(arg);
}

// 0x56B130 — vtable slot +0x30: periodic diplomacy/tribute update (initial
// diplomacy log + resource presets once, tribute/alliance setup after 10000 ms,
// timed alliance reset via +0x40E4 settings 0xD9/0x68).
extern void* __cdecl sub_5F8F60(int a1);
extern void __cdecl sub_5F90B0(void* p);
extern int __cdecl sub_5FCA45();
typedef void (__cdecl *Log0Fn)(void* self, const char* fmt);
typedef void (__cdecl *Log4Fn)(void* self, const char* fmt, int a, int b, int c, int d);
extern "C" void __cdecl sub_411630(void* self, const char* fmt, ...);

class TPlayer6299;

class TWorld6299 {
public:
    char pad0[0x10];
    unsigned int time_10;          // +0x10
    char pad14[0x29 - 0x14];
    char f29;                      // +0x29
    char pad2a[0x48 - 0x2a];
    short numPlayers_48;           // +0x48
    short pad4a;
    TPlayer6299** players_4c;      // +0x4c
    char pad50[0x11c - 0x50];
    int f11c;                      // +0x11c
    char pad120[0x216 - 0x120];
    unsigned char f216;            // +0x216
};

class TPlayer6299 {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual int V18(int p);
    virtual int V1C(int p);
    virtual void v20();
    virtual int V24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void V4C(int from, int type, int who, int a, int b);
    virtual void w50();
    virtual void w54();
    virtual void w58();
    virtual void w5c();
    virtual void w60();
    virtual void w64();
    virtual void w68();
    virtual void w6c();
    virtual void w70();
    virtual void w74();
    virtual void w78();
    virtual void w7c();
    virtual void w80();
    virtual void w84();
    virtual void w88();
    virtual void w8c();
    virtual void w90();
    virtual void w94();
    virtual void w98();
    virtual void w9c();
    virtual void wa0();
    virtual void wa4();
    virtual void wa8();
    virtual void wac();
    virtual void wb0();
    virtual void wb4();
    virtual void wb8();
    virtual void wbc();
    virtual void wc0();
    virtual void wc4();
    virtual void wc8();
    virtual void VCC(int slot, float v);
    int F_48F970();
    char pad4[0x8c - 4];
    TWorld6299* world_8c;          // +0x8c
    char pad90[0x9c - 0x90];
    int id_9c;                     // +0x9c
};

class TPlayerVcc6299 {
public:
    virtual void SetCC(int slot, float v);
};

class TDip6299 {
public:
    int Get_40CCC0(int player, int kind);
};

class TVt30_6299 {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void V30(int a);
};

class TObj1658_6299 : public TVt30_6299 {
public:
    void F_55D4E0();
};

class TObj40E4_6299 : public TVt30_6299 {
public:
    int Get_579640(int index);
    void Set_579660(int index, int v);
    void F_573CC0();
};

class TApp6299 {
public:
    int Get_4219E0();
    unsigned char Get_5BB140();
};
extern TApp6299* g_app6299_6645C4;

class TIntList6299 {
public:
    int* data;
    int count;
    int f8;
    int cap;
    TIntList6299() { data = 0; count = 0; f8 = 0; cap = 0; }
    ~TIntList6299() { if (data) sub_5F90B0(data); }
    int Contains(int v)
    {
        for (int i = 0; i < count; i++) {
            if (i >= cap) return 0;
            if (data[i] == v) return 1;
        }
        return 0;
    }
    void Add(int v)
    {
        if (count > cap - 1) {
            int n = count + 1;
            int nc;
            if (n < cap) nc = n;
            else if (cap + 32 > n) nc = cap + 32;
            else nc = n;
            int* p = (int*)sub_5F8F60(nc * 4);
            if (p) {
                for (int i = 0; i < cap; i++) {
                    if (i >= nc) break;
                    p[i] = data[i];
                }
                sub_5F90B0(data);
                data = p;
                cap = nc;
            }
        }
        data[count++] = v;
    }
};

#define FIELD(T, off) (*(T*)((char*)this + (off)))
#define player_f0 (*(TPlayer6299**)((char*)this + 0xf0))

// WIP: all but the tribute/alliance loop match; there the original keeps i in
// ebp from `i = 1` (ours stages 1 via eax and reloads [esp+14] at the loop top,
// +8 bytes) and swaps eax/ecx/edx in the 7-call and loop tails. Loop forms,
// separate counters, inline helpers and amount/switch variants don't move it.
WIP_FUNC(0x56B130)
int C_vt6299CC::Update_56B130(int arg)
{
#ifdef MATCHED_NATIVE
    (void)arg;
    return 1;
#else
    int flags[9];
    if (!player_f0->world_8c->f29 && FIELD(int, 0x527c) == 1) {
        FIELD(int, 0x527c) = 0;
        ((Log0Fn)sub_411630)(this, "Initial Diplomacy Settings:");
        for (int i = 1; i < player_f0->world_8c->numPlayers_48; i++) {
            TDip6299* dip = (TDip6299*)((char*)this + 0x1348);
            ((Log4Fn)sub_411630)(this, "  Player #%d: Dislike=%d, Like=%d, Ambivalence=%d.",
                i, dip->Get_40CCC0(i, 0), dip->Get_40CCC0(i, 2), dip->Get_40CCC0(i, 1));
        }
        ((TVt30_6299*)((char*)this + 0x3818))->V30(0);
        ((TObj1658_6299*)((char*)this + 0x1658))->F_55D4E0();
        TObj40E4_6299* o = (TObj40E4_6299*)((char*)this + 0x40e4);
        int v1 = o->Get_579640(0x8a);
        if (v1) player_f0->VCC(0, (float)v1);
        int v2 = o->Get_579640(0x8b);
        if (v2) player_f0->VCC(3, (float)v2);
        int v3 = o->Get_579640(0x8c);
        if (v3) player_f0->VCC(2, (float)v3);
        int v4 = o->Get_579640(0x8d);
        if (v4) player_f0->VCC(1, (float)v4);
    }
    if (++FIELD(int, 0x5284) >= 20) {
        ((TVt30_6299*)((char*)this + 0x3818))->V30(0);
        FIELD(int, 0x5284) = 0;
    }
    ((TVt30_6299*)((char*)this + 0x1658))->V30(0);
    if (FIELD(int, 0x52a8) == 0 && player_f0->world_8c->time_10 > 10000) {
        FIELD(int, 0x52a8) = 1;
        TWorld6299* w = player_f0->world_8c;
        int total = 0;
        int dead = 0;
        int humans = 0;
        int i;
        for (i = 1; i < w->numPlayers_48; i++) {
            TPlayer6299* p = w->players_4c[i];
            if (p->F_48F970() == 0) {
                dead++;
            } else {
                total++;
                if (p->V24() == 1) {
                    humans++;
                    flags[i] = 1;
                } else {
                    flags[i] = 0;
                }
            }
        }
        if (w->f216 == 0xff) {
            if (total == 1) {
                w->f216 = player_f0->id_9c;
            } else {
                int r = sub_5FCA45() % total + 1;
                for (int j = 1; j < w->numPlayers_48; j++) {
                    TPlayer6299* p = w->players_4c[j];
                    if (p->F_48F970() == 1 && --r == 0)
                        w->f216 = p->id_9c;
                }
            }
        }
        if (w->f216 == (unsigned char)player_f0->id_9c) {
            int n = (total - dead) / 2;
            if (n < 0) n = 0;
            if (n > humans) n = humans;
            if (g_app6299_6645C4->Get_5BB140() == 1) n = 0;
            if (humans >= n && humans > 0) {
                TIntList6299 list;
                for (i = 1; i < w->numPlayers_48; i++) {
                    TPlayer6299* p = w->players_4c[i];
                    if (p->F_48F970() && flags[i] && w->f216 != p->id_9c && list.count < n) {
                        if (!list.Contains(i)) list.Add(i);
                    }
                }
                int amount = 2000;
                switch (g_app6299_6645C4->Get_4219E0()) {
                case 0: amount = sub_5FCA45() % 500 + 1400; break;
                case 1: amount = sub_5FCA45() % 400 + 1000; break;
                case 2: amount = sub_5FCA45() % 300 + 700; break;
                case 3: amount = sub_5FCA45() % 200 + 450; break;
                case 4: amount = sub_5FCA45() % 100 + 300; break;
                }
                for (i = 1; i < w->numPlayers_48; i++) {
                    TPlayer6299* p = w->players_4c[i];
                    if (p->F_48F970() && flags[i]) {
                        if (list.Contains(i)) {
                            p->V4C(player_f0->id_9c, 7, amount, 0, 0);
                            amount *= 2;
                        }
                        for (int j = 1; j < w->numPlayers_48; j++) {
                            if (i != j) {
                                TPlayer6299* q = w->players_4c[j];
                                if (q->F_48F970() == 0 && !list.Contains(i))
                                    p->V4C(player_f0->id_9c, 6, j, 0, 0);
                                else if (q->F_48F970() == 1)
                                    p->V4C(player_f0->id_9c, 6, j, 2, 0);
                            }
                        }
                    }
                }
            }
        }
    }
    TObj40E4_6299* o = (TObj40E4_6299*)((char*)this + 0x40e4);
    if (o->Get_579640(0xd9) == 1) {
        int t = (o->Get_579640(0x68) - 3) * 1000;
        if (t < 0) t = 0;
        if (player_f0->world_8c->time_10 > (unsigned int)t) {
            o->Set_579660(0xd9, 0);
            int found = -1;
            int j;
            for (j = 1; j < player_f0->world_8c->numPlayers_48; j++) {
                if (player_f0->world_8c->players_4c[j]->F_48F970() != 1) {
                    found = j;
                    break;
                }
            }
            if (found != -1) {
                if (player_f0->V18(found) == 0)
                    player_f0->V4C(player_f0->id_9c, 6, found, 0, 0);
                for (int k = 1; k < player_f0->world_8c->numPlayers_48; k++) {
                    if (k != player_f0->id_9c && k != found) {
                        TPlayer6299* q = player_f0->world_8c->players_4c[k];
                        if (q->V18(found) == 1) {
                            player_f0->V4C(player_f0->id_9c, 6, k, 2, 0);
                            if (q->F_48F970() == 1)
                                q->V4C(player_f0->id_9c, 6, player_f0->id_9c, 2, 0);
                        } else if (q->V1C(found) == 1) {
                            player_f0->V4C(player_f0->id_9c, 6, k, 0, 0);
                        }
                    }
                }
            }
        }
    }
    o->F_573CC0();
    if (!player_f0->world_8c->f29 && player_f0->world_8c->f11c == player_f0->id_9c) {
        o->V30(0);
        FIELD(int, 0x528c) = player_f0->world_8c->time_10;
    }
    return 1;
#endif
}
#undef player_f0
#undef FIELD

// The 0x56BB10..0x56BCD0 bodies use the C_vt61D5A8 base (id list at +0xF4,
// world at +0xF0, 0x410CC0/0x410DA0/0x410F20).
#include "app/C_vt61D5A8.hpp"

class T575660 {
public:
    void M_575660(int obj);
    void M_575C20(int obj);
};
class T562AD0 {
public:
    void M_562AD0(int obj);
    void M_562D50(int obj);
};
class T550560 {
public:
    void M_550560(int obj);
    void M_5502B0(C_vt61D5A8_Obj* obj, int a);
};
class T40C530 {
public:
    void M_40C530(int w, int h, int x, int y, int z);
};
struct TMap6299 {
    char pad_00[8];
    int width_8;                  // +0x08
    int height_C;                 // +0x0C
};
struct TWorld8C6299 {
    char pad_00[0x34];
    TMap6299* map_34;             // +0x34
};

// 0x56BB10 — register an object with the +0x40E4 and +0x1658 subsystems and
// the base list (0x410CC0).
MATCH_FUNC(0x56BB10)
int C_vt6299CC::Add_56BB10(int obj)
{
    if (obj == 0)
        return 0;
    ((T575660*)((char*)this + 0x40e4))->M_575660(obj);
    ((T562AD0*)((char*)this + 0x1658))->M_562AD0(obj);
    return ((C_vt61D5A8*)this)->M_410CC0(obj);
}

// 0x56BB50 — unregister an object from +0x40E4, +0x104, +0x1658 and the base
// list (0x410DA0).
MATCH_FUNC(0x56BB50)
int C_vt6299CC::Remove_56BB50(int obj)
{
    ((T575660*)((char*)this + 0x40e4))->M_575C20(obj);
    ((T550560*)((char*)this + 0x104))->M_550560(obj);
    ((T562AD0*)((char*)this + 0x1658))->M_562D50(obj);
    return ((C_vt61D5A8*)this)->M_410DA0(obj);
}

// 0x56BCD0 — re-add every listed object to the +0x104 table; type 0x6D
// objects also mark the +0x1030 map grid at their position.
MATCH_FUNC(0x56BCD0)
void C_vt6299CC::Refresh_56BCD0()
{
    C_vt61D5A8* self = (C_vt61D5A8*)this;
    for (int i = 0; i < self->ids.count; i++) {
        C_vt61D5A8_Obj* o = self->Get_410F20(self->ids.At(i));
        if (o) {
            ((T550560*)((char*)this + 0x104))->M_5502B0(o, 0);
            if (o->type_8->f10 == 0x6d) {
                TMap6299* map = ((TWorld8C6299*)self->world_f0->objects_8c)->map_34;
                ((T40C530*)((char*)this + 0x1030))->M_40C530(map->width_8, map->height_C,
                    *(int*)((char*)o + 0x38), *(int*)((char*)o + 0x3c), *(int*)((char*)o + 0x40));
            }
        }
    }
}
