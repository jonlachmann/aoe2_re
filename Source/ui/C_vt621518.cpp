// C_vt621518 — vtable class 0x621518 (ui region), derived from the
// C_vt61E328 object (0x434740 ctor). Deleting dtor 0x487950 and the slot
// forwarders 0x487A30/0x487BD0/0x487C40 sit outside the native guard. Projectile
// methods 0x487C50-0x488120 use the C_vt621518 view below.
#include "Function.hpp"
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
    int Init_487A50(int a1, int a2, int a3, int a4, int a5);
    char pad_04[0x4e - 4];
    unsigned char f4e;          // +0x4E
    char pad_4f[0x174 - 0x4f];
    unsigned char f174;         // +0x174
    char pad_175[3];
    int f178;                   // +0x178
    unsigned char f17c;         // +0x17C
};

// 0x4878C0 — ctor: base (0x434740, no init) then the 0x621518 vptr; a6 != 0
// runs Init (0x487A50); +0x4E = 60.
MATCH_FUNC(0x4878C0)
C_vt621518_4878C0::C_vt621518_4878C0(int a1, int a2, int a3, int a4, int a5, int a6)
    : T4878C0Base(a1, a2, a3, a4, a5, 0)
{
    if (a6)
        Init_487A50(a1, a2, a3, a4, a5);
    f4e = 0x3c;
}
#endif // MATCHED_NATIVE

// 0x487950 — deleting dtor: dtor 0x4879E0, free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td4879e0 {
public:
    void Other_4879e0();
};
class Sd487950 {
public:
    Sd487950* D_487950(int flags);
};
MATCH_FUNC(0x487950)
Sd487950* Sd487950::D_487950(int flags)
{
    ((Td4879e0*)this)->Other_4879e0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
class T487970Base {             // 0x4347F0 / 0x434860 (C_vt61E328 stream ctor / dtor)
public:
    T487970Base(int a1, int a2, int a3);
    ~T487970Base();
    virtual void slot_000();
};
class C_vt621518_487970 : public T487970Base {
public:
    C_vt621518_487970(int a1, int a2, int a3);
    int Load_487AA0(int a1, int a2);
    char pad_04[0x4e - 4];
    unsigned char f4e;          // +0x4E
};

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
class C_vt621518_487AA0 {
public:
    void* vt;
    int id_04;                    // +0x04
    T487AA0MasterView* master_08; // +0x08
    T487AA0Owner* owner_0c;       // +0x0C
    char pad_10[0x4e - 0x10];
    unsigned char f4e;            // +0x4E
    char pad_4f[0x170 - 0x4f];
    int field_170;                // +0x170
    unsigned char field_174;      // +0x174
    char pad_175[3];
    int target_178;               // +0x178
    unsigned char own_master_17c; // +0x17C
    int Load_4349F0(int fd, int a2);
    int Load_487AA0(int fd, int a2);
};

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
class T407E30 {
public:
    void Other_407E30();
};
class S487A30 {
public:
    void M_487A30();
};
extern void __cdecl sub_488120();
MATCH_FUNC(0x487A30)
void S487A30::M_487A30()
{
    sub_488120();
    ((T407E30*)this)->Other_407E30();
}

#ifndef MATCHED_NATIVE
// 0x487A50 — init: +0x174 = 1, no target, base init 0x434970, +0x4E = 60,
// shared master.
MATCH_FUNC(0x487A50)
int C_vt621518_4878C0::Init_487A50(int a1, int a2, int a3, int a4, int a5)
{
    f174 = 1;
    f178 = -1;
    Init_434970(a1, a2, a3, a4, a5);
    f4e = 0x3c;
    f17c = 0;
    return 1;
}
#endif

#ifndef MATCHED_NATIVE
extern float g_6611fc;
extern void __cdecl sub_4BE980(int fd, char* buf, int n);
MATCH_FUNC(0x487AA0)
int C_vt621518_487AA0::Load_487AA0(int fd, int a2)
{
    field_174 = 1;
    Load_4349F0(fd, a2);
    f4e = 0x3c;
    if (g_6611fc > 7.09f)
        sub_4BE980(fd, (char*)&field_170, 4);
    else
        field_170 = master_08->f134;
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
        master_08 = (T487AA0MasterView*)new T487AA0Master(fd, owner_0c->tables_8c->t44,
                                                          owner_0c->tables_8c->t3c, 1);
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
class T487BE0 {
public:
    char pad_00[8];
    T487BE0Master* master_08;     // +0x08
    char pad_0c[0x170 - 0x0c];
    int field_170;                // +0x170
    char pad_174[4];
    int target_178;               // +0x178
    unsigned char own_master_17c; // +0x17C
    void Save_434B20(int fd);
    void Save_487BE0(int fd);
};
MATCH_FUNC(0x487BE0)
void T487BE0::Save_487BE0(int fd)
{
    Save_434B20(fd);
    sub_4BEBD0(fd, (char*)&field_170, 4);
    sub_4BEBD0(fd, (char*)&target_178, 4);
    sub_4BEBD0(fd, (char*)&own_master_17c, 1);
    if (own_master_17c)
        master_08->Save_18(fd);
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
struct T621518World { char pad[0x34]; T621518Map* map_34; };
struct T621518Owner {
    char pad_00[0x74]; T621518Master** masters_74;
    char pad_78[0x8c - 0x78]; T621518World* world_8c;
};
class T621518Queue { public: void M_405F00(void* t); };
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

class C_vt621518 {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13();
    virtual float Height_38(float x, float y, float z);               // +0x38
    virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18();
    virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22();
    virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26();
    virtual void s27(); virtual void s28();
    virtual void Remove_74();                                          // +0x74

    int id_04;                    // +0x04
    T621518Master* master_08;     // +0x08
    T621518Owner* owner_0c;       // +0x0C
    char pad_10[0x38 - 0x10];
    float x_38;                   // +0x38
    float y_3c;                   // +0x3C
    float z_40;                   // +0x40
    char pad_44[0xac - 0x44];
    float vx_ac;                  // +0xAC
    float vy_b0;                  // +0xB0
    float vz_b4;                  // +0xB4
    char pad_b8[0xc0 - 0xb8];
    unsigned char field_c0;       // +0xC0
    char pad_c1[0x130 - 0xc1];
    T621518Queue* queue_130;      // +0x130
    char pad_134[0x164 - 0x134];
    int field_164;                // +0x164
    char pad_168[0x170 - 0x168];
    int field_170;                // +0x170
    unsigned char field_174;      // +0x174
    char pad_175[0x178 - 0x175];
    int target_178;               // +0x178
    unsigned char own_master_17c; // +0x17C

    float X() { return x_38; }
    float Y() { return y_3c; }
    float Z() { return z_40; }
    void M_487C50(C_vt621518* a1, C_vt621518* a2, int a3, int a4);
    void M_487D10(C_vt621518* a1, float x, float y, float z, int a5, int a6, int a7);
    int M_487DE0();
    T621518List* M_487E90(float x, float y, float z);
    float M_488000(int a);
    float Base_48D400(int a);
    int M_488030(C_vt621518* src);
    void M_488120();
};

// 0x487C50 — queue a 0x406550 target task at a2's position; record a3/a4
// and the target id (a1, or -1).
MATCH_FUNC(0x487C50)
void C_vt621518::M_487C50(C_vt621518* a1, C_vt621518* a2, int a3, int a4)
{
    field_164 = a4;
    T621518Task* t = new T621518Task(this, a1, (int)a2, a2->x_38, a2->y_3c, a2->z_40);
    if (t)
        queue_130->M_405F00(t);
    field_170 = a3;
    if (a1)
        target_178 = a1->id_04;
    else
        target_178 = -1;
}

// 0x487D10 — same as 0x487C50 with an explicit point (x, y, z).
MATCH_FUNC(0x487D10)
void C_vt621518::M_487D10(C_vt621518* a1, float x, float y, float z, int a5, int a6, int a7)
{
    T621518Task* t = new T621518Task(this, a1, a7, x, y, z);
    if (t)
        queue_130->M_405F00(t);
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
int C_vt621518::M_487DE0()
{
    float x = vx_ac + x_38;
    float y = vy_b0 + y_3c;
    float z = vz_b4 + z_40;
    if (x < 0.0f || owner_0c->world_8c->map_34->w <= x || y < 0.0f ||
        owner_0c->world_8c->map_34->h <= y)
        Remove_74();
    if (Height_38(x, y, z) == z_40)
        return 1;
    return 0;
}

// 0x487E90 — scan the line from (x, y, z) to this position (0x48BAF0) and
// collect hits whose z lies within both objects' heights; null when empty.
// Members are read via inline getters (fld/fstp copies).
MATCH_FUNC(0x487E90)
T621518List* C_vt621518::M_487E90(float x, float y, float z)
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
    return Base_48D400(a);
}

// 0x488030 — make the master private (clone via +0x20) and copy src's
// master list/params into it.
MATCH_FUNC(0x488030)
int C_vt621518::M_488030(C_vt621518* src)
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
void C_vt621518::M_488120()
{
    if (own_master_17c) {
        T621518Master* m = master_08;
        master_08 = owner_0c->masters_74[m->id_10];
        own_master_17c = 0;
        if (m)
            m->D_00(1);
    }
}
#endif
