// C_vt621518 — vtable class 0x621518 (ui region), derived from the
// C_vt61E328 object (0x434740 ctor). Deleting dtor 0x487950 and the slot
// forwarders 0x487A30/0x487BD0/0x487C40 sit outside the native guard. Projectile
// methods 0x487C50-0x488120 use the C_vt621518 view below.
#include "Function.hpp"
#include "C_vt621518.hpp"
#include <string.h>

#ifndef MATCHED_NATIVE
class T4878C0Base {             // 0x434740 (C_vt61E328 ctor)
public:
    T4878C0Base(int a1, int a2, int a3, int a4, int a5, int a6);
    ~T4878C0Base();
    virtual void slot_000();
    int Init_434970(int a1, int a2, int a3, int a4, int a5);
};
class C_vt621518_4878C0 : public T4878C0Base {
public:
    C_vt621518_4878C0(int a1, int a2, int a3, int a4, int a5, int a6);
    char pad_04[0x4e - 4];
    unsigned char f4e;          // +0x4E
};

// 0x4878C0 — ctor: base (0x434740, no init) then the 0x621518 vptr; a6 != 0
// runs Init (0x487A50); +0x4E = 60.
MATCH_FUNC(0x4878C0)
C_vt621518_4878C0::C_vt621518_4878C0(int a1, int a2, int a3, int a4, int a5, int a6)
    : T4878C0Base(a1, a2, a3, a4, a5, 0)
{
    if (a6)
        ((C_vt621518*)this)->Init_487A50(a1, a2, a3, a4, a5);
    f4e = 0x3c;
}
#endif // MATCHED_NATIVE

// 0x487950 — deleting dtor: dtor 0x4879E0, free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td4879e0 {
public:
    void Other_4879e0();
};
MATCH_FUNC(0x487950)
C_vt621518* C_vt621518::D_487950(int flags)
{
    ((Td4879e0*)this)->Other_4879e0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
#include "ui/C_vt621518_487970.hpp"

// 0x487AA0 — load: +0x174 = 1, base load 0x4349F0, +0x4E = 60, then the
// version-gated +0x170 / target id / private-master flag; a private master
// is read as a new type-60 record (0x476BB0) against the owner's tables.
class T487AA0Master {           // type-60 master record, load ctor 0x476BB0
public:
    T487AA0Master(int fd, void* t2, void* t3, int load);
    char body_[0x178];
};
struct T487AA0Tables { char pad_00[0x3c]; void* t3c; char pad_40[4]; void* t44; };
struct T487AA0Owner { char pad_00[0x8c]; T487AA0Tables* tables_8c; };
struct T487AA0MasterView { char pad_00[0x134]; int f134; };

// 0x487970 — stream ctor: base (0x4347F0, no load) then the 0x621518 vptr;
// a3 != 0 loads the rest (0x487AA0); +0x4E = 60.
MATCH_FUNC(0x487970)
C_vt621518_487970::C_vt621518_487970(int a1, int a2, int a3)
    : T487970Base(a1, a2, 0)
{
    if (a3)
        Load_487AA0(a1, a2);
    f4e = 0x3c;
}

class C_vt621518_4879E0 : public T487970Base {
public:
    ~C_vt621518_4879E0();
    void Restore_488120();
};
// 0x4879E0 — dtor: drop a private master copy (0x488120), base dtor 0x434860.
MATCH_FUNC(0x4879E0)
C_vt621518_4879E0::~C_vt621518_4879E0()
{
    Restore_488120();
}
#endif // MATCHED_NATIVE

// 0x487A30 — two chained helper calls.
#include "app/C_vt61CE24.hpp"
extern void __cdecl sub_488120();
MATCH_FUNC(0x487A30)
void C_vt621518::M_487A30()
{
    sub_488120();
    ((C_vt61CE24*)this)->Destroy_407E30();
}

#ifndef MATCHED_NATIVE
// 0x487A50 — init: +0x174 = 1, no target, base init 0x434970, +0x4E = 60,
// shared master.
MATCH_FUNC(0x487A50)
int C_vt621518::Init_487A50(int a1, int a2, int a3, int a4, int a5)
{
    field_174 = 1;
    target_178 = -1;
    Init_434970(a1, a2, a3, a4, a5);
    f4e = 0x3c;
    own_master_17c = 0;
    return 1;
}
#endif

#ifndef MATCHED_NATIVE
extern float g_6611fc;
extern void __cdecl sub_4BE980(int fd, char* buf, int n);
MATCH_FUNC(0x487AA0)
int C_vt621518::Load_487AA0(int fd, int a2)
{
    field_174 = 1;
    Load_4349F0(fd, a2);
    f4e = 0x3c;
    if (g_6611fc > 7.09f)
        sub_4BE980(fd, (char*)&field_170, 4);
    else
        field_170 = (*(T487AA0MasterView **)&master_08)->f134;
    if (g_6611fc >= 10.37f)
        sub_4BE980(fd, (char*)&target_178, 4);
    else
        target_178 = -1;
    if (g_6611fc >= 10.37f)
        sub_4BE980(fd, (char*)&own_master_17c, 1);
    else
        own_master_17c = 0;
    if (own_master_17c) {
        char type;
        sub_4BE980(fd, &type, 1);
        (*(T487AA0MasterView **)&master_08) = (T487AA0MasterView*)new T487AA0Master(fd, (*(T487AA0Owner **)&owner_0c)->tables_8c->t44,
                                                          (*(T487AA0Owner **)&owner_0c)->tables_8c->t3c, 1);
    }
    return 1;
}
#endif

// 0x487BD0 — tail-call forwarder to 0x407FB0.
extern void sub_407FB0();
MATCH_FUNC(0x487BD0)
void __cdecl sub_487BD0()
{
    sub_407FB0();
}

// 0x487BE0 — save: base save 0x434B20, +0x170, the target id, the private-
// master flag and, when set, the master record itself (its slot +0x18).
#ifndef MATCHED_NATIVE
extern void __cdecl sub_4BEBD0(int fd, char* buf, int n);
class T487BE0Master {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5();
    virtual void Save_18(int fd);                                      // +0x18
};
MATCH_FUNC(0x487BE0)
void C_vt621518::Save_487BE0(int fd)
{
    Save_434B20(fd);
    sub_4BEBD0(fd, (char*)&field_170, 4);
    sub_4BEBD0(fd, (char*)&target_178, 4);
    sub_4BEBD0(fd, (char*)&own_master_17c, 1);
    if (own_master_17c)
        (*(T487BE0Master **)&master_08)->Save_18(fd);
}
#endif

// 0x487C40 — tail-call forwarder to 0x435AD0.
extern void sub_435AD0();
MATCH_FUNC(0x487C40)
void __cdecl sub_487C40()
{
    sub_435AD0();
}

#ifndef MATCHED_NATIVE
// Views for the projectile methods (0x487C50-0x488120).
class T621518Master {           // master object type (+0x08)
public:
    virtual void D_00(int flags);
    virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7();
    virtual T621518Master* Clone_20();                                 // +0x20
    char pad_04[0x10 - 0x04];
    short id_10;                  // +0x10
    char pad_12[0x34 - 0x12];
    float f34;                    // +0x34
    float f38;                    // +0x38
    float f3c;                    // +0x3C
    char pad_40[0x128 - 0x40];
    short count_128;              // +0x128
    short pad_12a;
    int* list_12c;                // +0x12C
    short w_130;                  // +0x130
    char pad_132[0x138 - 0x132];
    int f138;                     // +0x138
    unsigned char b13c;           // +0x13C
};
struct T621518Map { char pad[8]; int w; int h; };
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
#include "ui/C_vt622368.hpp"   // folded: P405710, T407650Player, O4093F0, P416D50, T435AD0Owner, TrkGame45DB, DiamMapOwner, Info55FA40, Info569DD0, T582730Owner, T583930Info, Owner5685F0, Own52F480, Own52C930, T6280B4Player, T53D900Owner, T53ECA0Player, P53F200, T540E70Owner, T544AE0Owner, B544FD0, T5464C0Player, P5482B0, T628E24Player, T5485A0Player, T54B9D0Player, T54C3D0Player, T54C060Player, T54C850Player, O54CAB0, T54CC60Player, Info584AC0, Info584F20, TObOwner, POwner_4A7900, M6213Player, T621518Owner, C_vt621A28_Outer, TArrPlayer
class T621518Queue { public: void Prepend_405F00(void* t); };
class C_vt621518;
class T621518Task {             // 0x406550 (C_vt61CC40 target task)
public:
    T621518Task(C_vt621518* unit, C_vt621518* a2, int a3, float x, float y, float z);
    char body[0x60];
};
class T621518List {             // 0x52BC00 object list
public:
    void* head;
    T621518List();
    ~T621518List();
    void Add_52BC40(C_vt621518* o, int a, int b, int c);
};
struct T621518Hit { char pad[8]; C_vt621518* obj; };
extern T621518Hit* g_66e380[];
extern int g_66e3f4;
extern float g_61C584;
extern void __cdecl sub_5F90B0(void* p);
extern void* __cdecl sub_5F8FF0(int n, int size);
void Scan_48BAF0(C_vt621518* obj, float* p0, float* p1, int* list, int count, char draw, float scale);


// 0x487C50 — queue a 0x406550 target task at a2's position; record a3/a4
// and the target id (a1, or -1).
MATCH_FUNC(0x487C50)
void C_vt621518::TargetObj_487C50(C_vt621518* a1, C_vt621518* a2, int a3, int a4)
{
    field_164 = a4;
    T621518Task* t = new T621518Task(this, a1, (int)a2, a2->x_38, a2->y_3c, a2->z_40);
    if (t)
        queue_130->Prepend_405F00(t);
    field_170 = a3;
    if (a1)
        target_178 = a1->id_04;
    else
        target_178 = -1;
}

// 0x487D10 — same as 0x487C50 with an explicit point (x, y, z).
MATCH_FUNC(0x487D10)
void C_vt621518::TargetPoint_487D10(C_vt621518* a1, float x, float y, float z, int a5, int a6, int a7)
{
    T621518Task* t = new T621518Task(this, a1, a7, x, y, z);
    if (t)
        queue_130->Prepend_405F00(t);
    field_164 = a6;
    field_170 = a5;
    if (a1)
        target_178 = a1->id_04;
    else
        target_178 = -1;
}

// 0x487DE0 — next position = pos + velocity; off-map -> Remove (+0x74);
// returns 1 when the terrain height (+0x38) there equals the current z.
MATCH_FUNC(0x487DE0)
int C_vt621518::Move_487DE0()
{
    float x = vx_ac + x_38;
    float y = vy_b0 + y_3c;
    float z = vz_b4 + z_40;
    if (x < 0.0f || ((T621518Map*)owner_0c->world_8c->map_34)->w <= x || y < 0.0f ||
        ((T621518Map*)owner_0c->world_8c->map_34)->h <= y)
        Remove_74();
    if (Height_38(x, y, z) == z_40)
        return 1;
    return 0;
}

// 0x487E90 — scan the line from (x, y, z) to this position (0x48BAF0) and
// collect hits whose z lies within both objects' heights; null when empty.
// Members are read via inline getters (fld/fstp copies).
MATCH_FUNC(0x487E90)
T621518List* C_vt621518::LineHits_487E90(float x, float y, float z)
{
    if (master_08->f34 <= 0.0f || master_08->f38 <= 0.0f)
        return 0;
    T621518List* list = new T621518List;
    float p0[3];
    float p1[3];
    p0[0] = X();
    p1[0] = x;
    p0[1] = Z();
    p1[1] = z;
    p0[2] = Y();
    p1[2] = y;
    Scan_48BAF0(this, p1, p0, 0, 0, 0, 1.0f);
    for (int i = 0; i < g_66e3f4; i++) {
        C_vt621518* o = g_66e380[i]->obj;
        if (o) {
            float dz = o->z_40 - z_40;
            if (dz >= -o->master_08->f3c && dz <= master_08->f3c)
                list->Add_52BC40(o, 0, 0, 0);
        }
    }
    if (list->head == 0) {
        delete list;
        list = 0;
    }
    return list;
}

// 0x488000 — with +0x174 set: clear +0xC0 and answer -99.9; else the base
// slot body 0x48D400.
MATCH_FUNC(0x488000)
float C_vt621518::M_488000(int a)
{
    if (field_174) {
        field_c0 = 0;
        return -99.9f;
    }
    return SetZ_48D400(a);
}

// 0x488030 — make the master private (clone via +0x20) and copy src's
// master list/params into it.
MATCH_FUNC(0x488030)
int C_vt621518::MakePrivateMaster_488030(C_vt621518* src)
{
    if (own_master_17c)
        return 1;
    T621518Master* m = master_08->Clone_20();
    if (!m)
        return 0;
    master_08 = m;
    own_master_17c = 1;
    if (src) {
        T621518Master* sm = src->master_08;
        m->count_128 = sm->count_128;
        master_08->f138 = sm->f138;
        master_08->b13c = sm->b13c;
        master_08->w_130 = sm->w_130;
        if (master_08->list_12c)
            sub_5F90B0(master_08->list_12c);
        if (master_08->count_128 > 0) {
            master_08->list_12c = (int*)sub_5F8FF0(master_08->count_128, 4);
            memcpy(master_08->list_12c, sm->list_12c, master_08->count_128 * 4);
        }
    }
    return 1;
}

// 0x488120 — restore the shared master from the owner's table, delete the copy.
MATCH_FUNC(0x488120)
void C_vt621518::RestoreMaster_488120()
{
    if (own_master_17c) {
        T621518Master* m = master_08;
        master_08 = ((T621518Master**)owner_0c->masters_74)[m->id_10];
        own_master_17c = 0;
        if (m)
            m->D_00(1);
    }
}
#endif
