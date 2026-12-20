#include "C_vt6299CC.hpp"

// 0x56A880 — ctor (new computer player): the 0x61D5A8 base and the nine
// member subsystems, parent/name wiring, then the +0x1658 unit-class lists
// (0x566470) and the +0x1498 reset (0x40D690).
#ifndef MATCHED_NATIVE
extern int g_664554;
class A56A880 {
public:
    void SetName_411540(int id, char* name);   // 0x411540
    void SetLog_4115A0(int on);                // 0x4115A0
};
class B56A880 {
public:
    B56A880(int a1, int id, void* player);     // 0x4108D0
    ~B56A880();                                // 0x410B20
    void* vtbl_00;
    char pad_04[0x104 - 4];
};
struct M104_56A880 { M104_56A880(int a1, int id); ~M104_56A880(); void SetParent_54FE60(void* p); char pad[0x1030 - 0x104]; };
struct M1030_56A880 { M1030_56A880(int a1, int id); ~M1030_56A880(); void SetParent_550990(void* p); char pad[0x1348 - 0x1030]; };
struct M1348_56A880 { M1348_56A880(int a1, int id); ~M1348_56A880(); void SetParent_40CBC0(void* p); char pad[0x1498 - 0x1348]; };
struct M1498_56A880 { M1498_56A880(int a1, int id); ~M1498_56A880(); void SetParent_40CBC0(void* p); void Reset_40D690(int a); char pad[0x1658 - 0x1498]; };
struct M1658_56A880 { M1658_56A880(int a1, int id); ~M1658_56A880(); void SetParent_55D910(void* p); void Append_566470(int k, int v); char pad[0x3720 - 0x1658]; };
struct M3720_56A880 { M3720_56A880(int a1, int id, int a3, int a4, int a5, int a6); ~M3720_56A880(); void SetParent_40CBC0(void* p); char pad[0x3818 - 0x3720]; };
struct M3818_56A880 { M3818_56A880(int a1, int id); ~M3818_56A880(); void SetParent_56EEF0(void* p, int a); char pad[0x40e4 - 0x3818]; };
struct M40E4_56A880 { M40E4_56A880(int a1, int id); ~M40E4_56A880(); void SetParent_573F50(void* p); char pad[0x5184 - 0x40e4]; };
struct M5184_56A880 { M5184_56A880(int a1, int id); ~M5184_56A880(); void SetParent_40CBC0(void* p); char pad[0x5278 - 0x5184]; };
class C_vt6299CC_56A880 : public B56A880 {
public:
    M104_56A880 m104;
    M1030_56A880 m1030;
    M1348_56A880 m1348;
    M1498_56A880 m1498;
    M1658_56A880 m1658;
    M3720_56A880 m3720;
    M3818_56A880 m3818;
    M40E4_56A880 m40e4;
    M5184_56A880 m5184;
    void* player_5278;
    int f527c;
    int f5280;
    int id_5284;
    int f5288, f528c, f5290, f5294, f5298, f529c, f52a0, f52a4, f52a8, f52ac;
    int f52b0[9];
    int f52d4[10];
    C_vt6299CC_56A880(int a1, int id, char* name, void* player, int a5, int a6, int a7);
};
#include <string.h>
#pragma intrinsic(memset)
MATCH_FUNC(0x56A880)
C_vt6299CC_56A880::C_vt6299CC_56A880(int a1, int id, char* name, void* player, int a5, int a6, int a7)
    : B56A880(a1, id, player), m104(a1, id), m1030(a1, id), m1348(a1, id), m1498(a1, id),
      m1658(a1, id), m3720(a1, id, 4, 0x1f4, 0, 0x3e8), m3818(a1, id), m40e4(a1, id), m5184(a1, id),
      player_5278(player), f527c(1), f5280(1), id_5284(id), f5288(0), f528c(0), f5290(0), f5294(0),
      f5298(0), f529c(0), f52a0(0), f52a4(0), f52a8(0), f52ac(0)
{
    vtbl_00 = (void*)0x6299cc;
    ((A56A880*)this)->SetName_411540(id, name);
    int i;
    for (i = 0; i < 10; i++)
        f52d4[i] = -1;
    if (g_664554)
        ((A56A880*)this)->SetLog_4115A0(1);
    else
        ((A56A880*)this)->SetLog_4115A0(0);
    m104.SetParent_54FE60(this);
    m1030.SetParent_550990(this);
    m1348.SetParent_40CBC0(this);
    m1498.SetParent_40CBC0(this);
    m1658.SetParent_55D910(this);
    m3720.SetParent_40CBC0(this);
    m3818.SetParent_56EEF0(this, 0);
    m40e4.SetParent_573F50(this);
    m5184.SetParent_40CBC0(this);
    ((A56A880*)&m104)->SetName_411540(id, name);
    ((A56A880*)&m1030)->SetName_411540(id, name);
    ((A56A880*)&m1348)->SetName_411540(id, name);
    ((A56A880*)&m1498)->SetName_411540(id, name);
    ((A56A880*)&m1658)->SetName_411540(id, name);
    ((A56A880*)&m3720)->SetName_411540(id, name);
    ((A56A880*)&m3818)->SetName_411540(id, name);
    ((A56A880*)&m40e4)->SetName_411540(id, name);
    ((A56A880*)&m5184)->SetName_411540(id, name);
    m1658.Append_566470(0, 0x3b);
    m1658.Append_566470(0, 0x30);
    m1658.Append_566470(0, 0x41);
    m1658.Append_566470(0, 0x35);
    m1658.Append_566470(0, 0x32);
    m1658.Append_566470(1, 0x11c);
    for (i = 0x15c; i <= 0x15f; i++)
        m1658.Append_566470(1, i);
    for (i = 0x18f; i <= 0x19e; i++)
        m1658.Append_566470(1, i);
    m1658.Append_566470(2, 0x66);
    m1658.Append_566470(3, 0x42);
    m1498.Reset_40D690(0);
    memset(f52b0, 0, sizeof(f52b0));
}
#pragma function(memset)
#endif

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

// Scalar deleting destructor (vtable slot 0): the class dtor, then free when flags & 1.
extern void __cdecl sub_5F90B0(void* p);
class Td56afa0 {
public:
    void Other_56afa0();
};
MATCH_FUNC(0x56AC10)
C_vt6299CC* C_vt6299CC::D_56AC10(int flags)
{
    ((Td56afa0*)this)->Other_56afa0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x56AC30 — load ctor (computer players, from 0x59BC60): the 0x61D5A8 base and
// the nine member subsystems from the save file, then parent/name wiring and
// the version-dependent tail fields.
#ifndef MATCHED_NATIVE
#include <string.h>
extern float g_6611fc;
extern int g_664554;
extern void __cdecl sub_4BE980(int fd, void* p, int n);
class A56AC30 {
public:
    void SetName_411540(int id, char* name);   // 0x411540
    void SetLog_4115A0(int on);                // 0x4115A0
};
class B56AC30 {
public:
    B56AC30(int id, int player, int fd);       // 0x410970
    ~B56AC30();                                // 0x410B20
    void* vtbl_00;
    char pad_04[0x104 - 4];
};
struct M104_56AC30 { M104_56AC30(int id, int fd); ~M104_56AC30(); void SetParent_54FE60(void* p); char pad[0x1030 - 0x104]; };
struct M1030_56AC30 { M1030_56AC30(int id, int fd); ~M1030_56AC30(); void SetParent_550990(void* p); char pad[0x1348 - 0x1030]; };
struct M1348_56AC30 { M1348_56AC30(int id, int fd); ~M1348_56AC30(); void SetParent_40CBC0(void* p); char pad[0x1498 - 0x1348]; };
struct M1498_56AC30 { M1498_56AC30(int id, int fd); ~M1498_56AC30(); void SetParent_40CBC0(void* p); char pad[0x1658 - 0x1498]; };
struct M1658_56AC30 { M1658_56AC30(int id, int fd); ~M1658_56AC30(); void SetParent_55D910(void* p); char pad[0x3720 - 0x1658]; };
struct M3720_56AC30 { M3720_56AC30(int id, int fd); ~M3720_56AC30(); void SetParent_40CBC0(void* p); char pad[0x3818 - 0x3720]; };
struct M3818_56AC30 { M3818_56AC30(int id, int fd); ~M3818_56AC30(); void SetParent_56EEF0(void* p, int a); char pad[0x40e4 - 0x3818]; };
struct M40E4_56AC30 { M40E4_56AC30(int id, int fd); ~M40E4_56AC30(); void SetParent_573F50(void* p); char pad[0x5184 - 0x40e4]; };
struct M5184_56AC30 { M5184_56AC30(int id, int fd); ~M5184_56AC30(); void SetParent_40CBC0(void* p); char pad[0x5278 - 0x5184]; };
class C_vt6299CC_56AC30 : public B56AC30 {
public:
    M104_56AC30 m104;
    M1030_56AC30 m1030;
    M1348_56AC30 m1348;
    M1498_56AC30 m1498;
    M1658_56AC30 m1658;
    M3720_56AC30 m3720;
    M3818_56AC30 m3818;
    M40E4_56AC30 m40e4;
    M5184_56AC30 m5184;
    void* player_5278;
    int f527c;
    int f5280;
    int id_5284;
    int f5288;
    int f528c;
    int f5290[6];
    int f52a8;
    int f52ac;
    int f52b0[9];
    int f52d4[10];
    C_vt6299CC_56AC30(int id, char* name, void* player, int fd);
};
#pragma intrinsic(memset)
MATCH_FUNC(0x56AC30)
C_vt6299CC_56AC30::C_vt6299CC_56AC30(int id, char* name, void* player, int fd)
    : B56AC30(id, (int)player, fd), m104(id, fd), m1030(id, fd), m1348(id, fd), m1498(id, fd),
      m1658(id, fd), m3720(id, fd), m3818(id, fd), m40e4(id, fd), m5184(id, fd),
      player_5278(player), f527c(0), f5280(0), id_5284(id), f5288(0), f528c(0), f52a8(0), f52ac(0)
{
    vtbl_00 = (void*)0x6299cc;
    ((A56AC30*)this)->SetName_411540(id, name);
    if (g_664554)
        ((A56AC30*)this)->SetLog_4115A0(1);
    else
        ((A56AC30*)this)->SetLog_4115A0(0);
    m104.SetParent_54FE60(this);
    m1030.SetParent_550990(this);
    m1348.SetParent_40CBC0(this);
    m1498.SetParent_40CBC0(this);
    m1658.SetParent_55D910(this);
    m3720.SetParent_40CBC0(this);
    m3818.SetParent_56EEF0(this, 1);
    m40e4.SetParent_573F50(this);
    m5184.SetParent_40CBC0(this);
    ((A56AC30*)&m104)->SetName_411540(id, name);
    ((A56AC30*)&m1030)->SetName_411540(id, name);
    ((A56AC30*)&m1348)->SetName_411540(id, name);
    ((A56AC30*)&m1498)->SetName_411540(id, name);
    ((A56AC30*)&m1658)->SetName_411540(id, name);
    ((A56AC30*)&m3720)->SetName_411540(id, name);
    ((A56AC30*)&m3818)->SetName_411540(id, name);
    ((A56AC30*)&m40e4)->SetName_411540(id, name);
    ((A56AC30*)&m5184)->SetName_411540(id, name);
    sub_4BE980(fd, &id_5284, 4);
    sub_4BE980(fd, &f5288, 4);
    sub_4BE980(fd, &f528c, 4);
    if (g_6611fc >= 1.2f) {
        sub_4BE980(fd, &f5290[0], 4);
        sub_4BE980(fd, &f5290[1], 4);
        sub_4BE980(fd, &f5290[2], 4);
        sub_4BE980(fd, &f5290[3], 4);
        sub_4BE980(fd, &f5290[4], 4);
        sub_4BE980(fd, &f5290[5], 4);
    }
    if (g_6611fc >= 7.08f) {
        sub_4BE980(fd, &f52a8, 4);
        sub_4BE980(fd, &f52ac, 4);
        sub_4BE980(fd, f52b0, 0x24);
    } else
        memset(f52b0, 0, sizeof(f52b0));
    int i;
    if (g_6611fc >= 10.89f) {
        for (i = 0; i < 10; i++)
            sub_4BE980(fd, &f52d4[i], 4);
    } else {
        for (i = 0; i < 10; i++)
            f52d4[i] = -1;
    }
}
#pragma function(memset)
#endif

// 0x56AFA0 — destructor: the nine member subsystems in reverse order, then
// the 0x61D5A8 base (0x410B20). Written as an address-suffixed view so the
// vptr and EH-state stores are compiler-emitted.
#ifndef MATCHED_NATIVE
class B56AFA0 {
public:
    virtual void v00();
    ~B56AFA0();                    // 0x410B20
    char pad_04[0x104 - 4];
};
struct M104_56AFA0 { ~M104_56AFA0(); char pad[0x1030 - 0x104]; };     // 0x54FE50
struct M1030_56AFA0 { ~M1030_56AFA0(); char pad[0x1348 - 0x1030]; };  // 0x550980
struct M1348_56AFA0 { ~M1348_56AFA0(); char pad[0x1498 - 0x1348]; };  // 0x40CBA0
struct M1498_56AFA0 { ~M1498_56AFA0(); char pad[0x1658 - 0x1498]; };  // 0x40D640
struct M1658_56AFA0 { ~M1658_56AFA0(); char pad[0x3720 - 0x1658]; };  // 0x55CD10
struct M3720_56AFA0 { ~M3720_56AFA0(); char pad[0x3818 - 0x3720]; };  // 0x56C4F0
struct M3818_56AFA0 { ~M3818_56AFA0(); char pad[0x40e4 - 0x3818]; };  // 0x56E4F0
struct M40E4_56AFA0 { ~M40E4_56AFA0(); char pad[0x5184 - 0x40e4]; };  // 0x573360
struct M5184_56AFA0 { ~M5184_56AFA0(); char pad[4]; };                // 0x411C00
class C_vt6299CC_56AFA0 : public B56AFA0 {
public:
    virtual void v00();
    ~C_vt6299CC_56AFA0();
    M104_56AFA0 m104;
    M1030_56AFA0 m1030;
    M1348_56AFA0 m1348;
    M1498_56AFA0 m1498;
    M1658_56AFA0 m1658;
    M3720_56AFA0 m3720;
    M3818_56AFA0 m3818;
    M40E4_56AFA0 m40e4;
    M5184_56AFA0 m5184;
};
MATCH_FUNC(0x56AFA0)
C_vt6299CC_56AFA0::~C_vt6299CC_56AFA0()
{
}
#endif

// 0x56B080 — vtable slot +0x08: forward to each member subsystem's slot +0x08,
// then the base (0x408650, empty).
class Sub56B080 { public: virtual void v00(); virtual void v04(); virtual void V08(int a); };
class T408650 { public: void Nop_408650(int a); };
MATCH_FUNC(0x56B080)
void C_vt6299CC::Slot08_56B080(int a)
{
#ifndef MATCHED_NATIVE
    ((Sub56B080*)((char*)this + 0x104))->V08(a);
    ((Sub56B080*)((char*)this + 0x1030))->V08(a);
    ((Sub56B080*)((char*)this + 0x1348))->V08(a);
    ((Sub56B080*)((char*)this + 0x1498))->V08(a);
    ((Sub56B080*)((char*)this + 0x1658))->V08(a);
    ((Sub56B080*)((char*)this + 0x3720))->V08(a);
    ((Sub56B080*)((char*)this + 0x3818))->V08(a);
    ((Sub56B080*)((char*)this + 0x40e4))->V08(a);
    ((Sub56B080*)((char*)this + 0x5184))->V08(a);
    ((T408650*)this)->Nop_408650(a);
#endif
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

#include "app/C_vt61D460.hpp"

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
// Bucket RA-SPILL (docs/wip_analysis.md). Scripts/permute.py: no exact form.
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
            C_vt61D460* dip = (C_vt61D460*)((char*)this + 0x1348);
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

// 0x56B990 — vtable slot +0x3C: save the base, every member subsystem (slot
// +0x3C; the +0x1658 one directly, 0x55D920), the +0x5284 settings and the
// ten +0x52D4 target slots.
class Sub56B990 {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38();
    virtual void V3C(int fd);     // +0x3C
};
class T410BA0 { public: void Save_410BA0(int fd); };
class T55D920 { public: void Save_55D920(int fd); };
extern void __cdecl sub_4BEBD0(int fd, void* p, int n);
MATCH_FUNC(0x56B990)
int C_vt6299CC::Save_56B990(int fd)
{
#ifndef MATCHED_NATIVE
    ((T410BA0*)this)->Save_410BA0(fd);
    ((Sub56B990*)((char*)this + 0x104))->V3C(fd);
    ((Sub56B990*)((char*)this + 0x1030))->V3C(fd);
    ((Sub56B990*)((char*)this + 0x1348))->V3C(fd);
    ((Sub56B990*)((char*)this + 0x1498))->V3C(fd);
    ((T55D920*)((char*)this + 0x1658))->Save_55D920(fd);
    ((Sub56B990*)((char*)this + 0x3720))->V3C(fd);
    ((Sub56B990*)((char*)this + 0x3818))->V3C(fd);
    ((Sub56B990*)((char*)this + 0x40e4))->V3C(fd);
    ((Sub56B990*)((char*)this + 0x5184))->V3C(fd);
    sub_4BEBD0(fd, (char*)this + 0x5284, 4);
    sub_4BEBD0(fd, (char*)this + 0x5288, 4);
    sub_4BEBD0(fd, (char*)this + 0x528c, 4);
    sub_4BEBD0(fd, (char*)this + 0x5290, 4);
    sub_4BEBD0(fd, (char*)this + 0x5294, 4);
    sub_4BEBD0(fd, (char*)this + 0x5298, 4);
    sub_4BEBD0(fd, (char*)this + 0x529c, 4);
    sub_4BEBD0(fd, (char*)this + 0x52a0, 4);
    sub_4BEBD0(fd, (char*)this + 0x52a4, 4);
    sub_4BEBD0(fd, (char*)this + 0x52a8, 4);
    sub_4BEBD0(fd, (char*)this + 0x52ac, 4);
    sub_4BEBD0(fd, (char*)this + 0x52b0, 0x24);
    int* slots = (int*)((char*)this + 0x52d4);
    for (int i = 0; i < 10; i++)
        sub_4BEBD0(fd, &slots[i], 4);
#endif
    return 1;
}

// The 0x56BB10..0x56BCD0 bodies use the C_vt61D5A8 base (id list at +0xF4,
// world at +0xF0, 0x410CC0/0x410DA0/0x410F20).
#include "app/C_vt61D5A8.hpp"

#include "types/sim/C_cluster_575C20.h"
#include "types/sim/C_cluster_55F970.h"
class T550560 {
public:
    void RemoveNode_550560(int obj);
    void UnitCreated_5502B0(C_vt61CE24* obj, int a);
};
class T40C530 {
public:
    void Shift_40C530(int w, int h, int x, int y, int z);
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
    ((C_cluster_575C20*)((char*)this + 0x40e4))->Add_575660(obj);
    ((C_cluster_55F970*)((char*)this + 0x1658))->Add_562AD0(obj);
    return ((C_vt61D5A8*)this)->M_410CC0(obj);
}

// 0x56BB50 — unregister an object from +0x40E4, +0x104, +0x1658 and the base
// list (0x410DA0).
MATCH_FUNC(0x56BB50)
int C_vt6299CC::Remove_56BB50(int obj)
{
    ((C_cluster_575C20*)((char*)this + 0x40e4))->Drop_575C20(obj);
    ((T550560*)((char*)this + 0x104))->RemoveNode_550560(obj);
    ((C_cluster_55F970*)((char*)this + 0x1658))->Remove_562D50(obj);
    return ((C_vt61D5A8*)this)->M_410DA0(obj);
}

// 0x56BB90 — vtable slot +0x4C: AI group of a unit type (0x25A.. ids),
// else the base 0x4111C0.
class T4111C0 { public: int M_4111C0(int type); };
MATCH_FUNC(0x56BB90)
int C_vt6299CC::Group_56BB90(int type)
{
    switch (type) {
    case 0x25a: case 0x25d: case 0x261: case 0x265: case 0x278:
        return 4;
    case 0x26b: case 0x26c:
        return 3;
    }
    return ((T4111C0*)this)->M_4111C0(type);
}

// 0x56BC00 — vtable slot +0x50: is object id of the group slot +0x4C gives a?
class V56BC00 {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48();
    virtual int V4C(int a);       // +0x4C
};
MATCH_FUNC(0x56BC00)
int C_vt6299CC::IsGroup_56BC00(int id, int a)
{
#ifndef MATCHED_NATIVE
    C_vt61CE24* o = ((C_vt61D5A8*)this)->Get_410F20(id);
    if (o && ((C_vt61D5A8_Type*)o->master_08)->f16 == ((V56BC00*)this)->V4C(a))
        return 1;
#endif
    return 0;
}

class T579600 {
public:
    int Detask_579600(int index);
};
// 0x56BC40 — forward to the +0x40E4 settings object (0x579600).
MATCH_FUNC(0x56BC40)
void C_vt6299CC::Wrap_56BC40(int arg)
{
    ((T579600*)((char*)this + 0x40e4))->Detask_579600(arg);
}

// 0x56BC60 — whether object id exists and is not of a non-military class
// (3, 5, 7, 8, 0xE-0x10, 0x1B, 0x1E-0x21).
MATCH_FUNC(0x56BC60)
int C_vt6299CC::IsMilitary_56BC60(int id)
{
    C_vt61CE24* o = ((C_vt61D5A8*)this)->Get_410F20(id);
    if (!o)
        return 0;
    short c = ((C_vt61D5A8_Type*)o->master_08)->f16;
    if (c == 3 || c == 0x1b || c == 0x1e || c == 0x1f || c == 5 || c == 0x21 || c == 7
        || c == 8 || c == 0x20 || c == 0x10 || c == 0xe || c == 0xf)
        return 0;
    return 1;
}

// 0x56BCD0 — re-add every listed object to the +0x104 table; type 0x6D
// objects also mark the +0x1030 map grid at their position.
MATCH_FUNC(0x56BCD0)
void C_vt6299CC::Refresh_56BCD0()
{
    C_vt61D5A8* self = (C_vt61D5A8*)this;
    for (int i = 0; i < self->ids.count; i++) {
        C_vt61CE24* o = self->Get_410F20(self->ids.At(i));
        if (o) {
            ((T550560*)((char*)this + 0x104))->UnitCreated_5502B0(o, 0);
            if (((C_vt61D5A8_Type*)o->master_08)->f10 == 0x6d) {
                TMap6299* map = ((TWorld8C6299*)self->world_f0->objects_8c)->map_34;
                ((T40C530*)((char*)this + 0x1030))->Shift_40C530(map->width_8, map->height_C,
                    *(int*)((char*)o + 0x38), *(int*)((char*)o + 0x3c), *(int*)((char*)o + 0x40));
            }
        }
    }
}

// 0x56BDF0 — add v to cell [a][b] of the two 8x4 counter tables at +0x17F4 / +0x1874.
struct Tbl56BDF0 { char pad_00[0x17f4]; int a[8][4]; int b[8][4]; };
MATCH_FUNC(0x56BDF0)
void C_vt6299CC::Add_56BDF0(int a, int b, int v)
{
    ((Tbl56BDF0*)this)->a[a][b] += v;
    ((Tbl56BDF0*)this)->b[a][b] += v;
}

// 0x56BE30 — AI notification dispatch (vtable slot): kind 0 resets the
// +0x1658 module, 1 retaliates through the +0x5278 unit, 2/3 forward to the
// +0x40E4 build module, 6 runs the diplomacy-stance change on +0x1348, 7
// stores +0x52AC and requests sn 0xD9, 8 resets +0x40E4, 9 adds to +0x104.
// local view kept: the callee subobjects (+0x1348/+0x40E4/+0x5278) have no owner header yet.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"
#define VO56BE30(n) virtual void vo_##n();
class Dip56BE30 {
public:
    int Set_40CFB0(int p, unsigned char v);
    void Set_40CE70(int p, int kind, int v);
    void M_408050(int p, int v);
};
class Map56BE30 { public: int Find_49A920(int type, float x, float y, int a4, int a5, int a6); };
class Pl56BE30 { public: int Get_48F970(); };
class Dip2_56BE30 { public: void Send103Sub5_58DE30(short id, unsigned char b); };
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
struct Player56BE30 { char pad_00[0x8c]; C_vt62D238* world_8c; char pad_90[0x9c - 0x90]; int id_9c; };
struct Type56BE30 { char pad_00[0xb8]; float range_b8; float Range() { return range_b8; } };
class Unit56BE30 {
public:
    VO56BE30(00) VO56BE30(01) VO56BE30(02) VO56BE30(03) VO56BE30(04) VO56BE30(05) VO56BE30(06) VO56BE30(07)
    VO56BE30(08) VO56BE30(09) VO56BE30(0a) VO56BE30(0b) VO56BE30(0c) VO56BE30(0d) VO56BE30(0e) VO56BE30(0f)
    VO56BE30(10) VO56BE30(11) VO56BE30(12) VO56BE30(13) VO56BE30(14) VO56BE30(15) VO56BE30(16) VO56BE30(17)
    VO56BE30(18) VO56BE30(19) VO56BE30(1a) VO56BE30(1b) VO56BE30(1c) VO56BE30(1d) VO56BE30(1e) VO56BE30(1f)
    VO56BE30(20) VO56BE30(21) VO56BE30(22) VO56BE30(23) VO56BE30(24) VO56BE30(25) VO56BE30(26) VO56BE30(27)
    VO56BE30(28) VO56BE30(29) VO56BE30(2a) VO56BE30(2b) VO56BE30(2c) VO56BE30(2d) VO56BE30(2e) VO56BE30(2f)
    VO56BE30(30) VO56BE30(31) VO56BE30(32) VO56BE30(33) VO56BE30(34) VO56BE30(35) VO56BE30(36) VO56BE30(37)
    VO56BE30(38) VO56BE30(39) VO56BE30(3a) VO56BE30(3b) VO56BE30(3c) VO56BE30(3d) VO56BE30(3e) VO56BE30(3f)
    VO56BE30(40) VO56BE30(41) VO56BE30(42) VO56BE30(43) VO56BE30(44) VO56BE30(45) VO56BE30(46) VO56BE30(47)
    VO56BE30(48) VO56BE30(49) VO56BE30(4a) VO56BE30(4b) VO56BE30(4c) VO56BE30(4d) VO56BE30(4e) VO56BE30(4f)
    VO56BE30(50) VO56BE30(51) VO56BE30(52)
    virtual void Attack_14C(int who, int a, float b, float range);   // +0x14C
    char pad_04[0x78 - 0x04];
    Map56BE30* map_78;            // +0x78
    char pad_7c[0xa8 - 0x7c];
    Type56BE30* type_a8;          // +0xA8
};
class Ai56BE30 { public: void Reset_567440(); };
class Bld56BE30 {
public:
    int M_580DD0(int a, int b, int c, int d);
    void SetSn_579660(int i, int v);
    void Reset_581340();
};
class Lst56BE30 { public: int Add_550870(int type, int arg); };
struct View56BE30 {
    char pad_00[0xf0];
    Player56BE30* player_f0;      // +0xF0
    char pad_f4[0x104 - 0xf4];
    Lst56BE30 list_104;           // +0x104
    char pad_105[0x1348 - 0x105];
    Dip56BE30 dip_1348;           // +0x1348
    char pad_1349[0x1658 - 0x1349];
    Ai56BE30 ai_1658;             // +0x1658
    char pad_1659[0x40e4 - 0x1659];
    Bld56BE30 bld_40e4;           // +0x40E4
    char pad_40e5[0x5278 - 0x40e5];
    Unit56BE30* unit_5278;        // +0x5278
    char pad_527c[0x52ac - 0x527c];
    int f52ac;                    // +0x52AC
};
MATCH_FUNC(0x56BE30)
int C_vt6299CC::Notify_56BE30(int a1, int kind, int a3, int a4, int a5)
{
    View56BE30* self = (View56BE30*)this;
    switch (kind) {
    case 0:
        self->ai_1658.Reset_567440();
        return 1;
    case 8:
        self->bld_40e4.Reset_581340();
        return 1;
    case 1:
        if (a1 != self->player_f0->id_9c) {
            if (self->unit_5278->map_78->Find_49A920(0x54, -1.0f, -1.0f, 1, 2, 0)) {
                Unit56BE30* u = self->unit_5278;
                u->Attack_14C(a1, a3, (float)a4, u->type_a8->Range());
            }
        }
        return 1;
    case 2:
    case 3:
        if (a1 != self->player_f0->id_9c)
            self->bld_40e4.M_580DD0(a1, a3, a4, a5);
        return 1;
    case 7:
        self->f52ac = a3;
        self->bld_40e4.SetSn_579660(0xd9, 1);
        return 1;
    case 6: {
        Dip56BE30* d = &self->dip_1348;
        d->Set_40CFB0(a3, 1);
        switch (a4) {
        case 0:
            d->Set_40CE70(a3, 0, 0x64);
            d->M_408050(a3, 3);
            break;
        case 1:
            d->Set_40CE70(a3, 0, 0x31);
            d->Set_40CE70(a3, 2, 0x31);
            d->M_408050(a3, 1);
            break;
        case 2:
            d->Set_40CE70(a3, 2, 0x64);
            d->M_408050(a3, 0);
            if (g_6645c4->Get9BE_4219E0() == 4) {
                if (((Pl56BE30**)self->player_f0->world_8c->players_4c)[a3]->Get_48F970() == 0) {
                    Player56BE30* p = self->player_f0;
                    ((Dip2_56BE30*)p->world_8c->sim_68)->Send103Sub5_58DE30((short)p->id_9c, 1);
                } else {
                    Player56BE30* p = self->player_f0;
                    ((Dip2_56BE30*)p->world_8c->sim_68)->Send103Sub5_58DE30((short)p->id_9c, 0);
                }
            } else {
                Player56BE30* p = self->player_f0;
                ((Dip2_56BE30*)p->world_8c->sim_68)->Send103Sub5_58DE30((short)p->id_9c, 1);
            }
            break;
        }
        d->Set_40CFB0(a3, 0);
        return 1;
    }
    case 9:
        self->list_104.Add_550870(a3, a4);
        break;
    }
    return 0;
}
#endif

// 0x56C0A0..0x56C3E0 — the per-class "current target" slots at +0x52D4 (one
// per key unit class, 0x56C2B0) and a round-robin pick among this player's
// idle, unclaimed objects of a unit class.
class Unit56C0A0 {
public:
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c(); virtual void v010(); virtual void v014();
    virtual void v018(); virtual void v01c(); virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c(); virtual void v040(); virtual void v044();
    virtual void v048(); virtual void v04c(); virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c(); virtual void v070(); virtual void v074();
    virtual void v078(); virtual void v07c(); virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08c();
    virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09c(); virtual void v0a0(); virtual void v0a4();
    virtual void v0a8(); virtual void v0ac(); virtual void v0b0(); virtual void v0b4(); virtual void v0b8(); virtual void v0bc();
    virtual void v0c0(); virtual void v0c4(); virtual void v0c8(); virtual void v0cc(); virtual void v0d0(); virtual void v0d4();
    virtual void v0d8(); virtual void v0dc(); virtual void v0e0(); virtual void v0e4(); virtual void v0e8(); virtual void v0ec();
    virtual void v0f0(); virtual void v0f4(); virtual void v0f8(); virtual void v0fc(); virtual void v100(); virtual void v104();
    virtual void v108(); virtual void v10c(); virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11c();
    virtual void v120(); virtual void v124(); virtual void v128(); virtual void v12c(); virtual void v130(); virtual void v134();
    virtual void v138(); virtual void v13c(); virtual void v140(); virtual void v144(); virtual void v148(); virtual void v14c();
    virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15c(); virtual void v160(); virtual void v164();
    virtual void v168(); virtual void v16c(); virtual void v170(); virtual void v174(); virtual void v178(); virtual void v17c();
    virtual void v180(); virtual void v184(); virtual void v188(); virtual void v18c(); virtual void v190(); virtual void v194();
    virtual void v198(); virtual void v19c(); virtual void v1a0(); virtual void v1a4(); virtual void v1a8(); virtual void v1ac();
    virtual void v1b0(); virtual void v1b4(); virtual void v1b8(); virtual void v1bc(); virtual void v1c0(); virtual void v1c4();
    virtual void v1c8(); virtual void v1cc(); virtual void v1d0(); virtual void v1d4(); virtual void v1d8(); virtual void v1dc();
    virtual void v1e0(); virtual void v1e4(); virtual void v1e8(); virtual void v1ec(); virtual void v1f0(); virtual void v1f4();
    virtual void v1f8(); virtual void v1fc(); virtual void v200(); virtual void v204(); virtual void v208(); virtual void v20c();
    virtual void v210(); virtual void v214(); virtual void v218(); virtual void v21c(); virtual void v220(); virtual void v224();
    virtual void v228(); virtual void v22c(); virtual void v230(); virtual void v234(); virtual void v238(); virtual void v23c();
    virtual void v240(); virtual void v244(); virtual void v248(); virtual void v24c(); virtual void v250(); virtual void v254();
    virtual void v258(); virtual void v25c(); virtual void v260(); virtual void v264(); virtual void v268(); virtual void v26c();
    virtual void v270(); virtual void v274(); virtual void v278(); virtual void v27c(); virtual void v280(); virtual void v284();
    virtual void v288(); virtual void v28c(); virtual void v290(); virtual void v294(); virtual void v298(); virtual void v29c();
    virtual void v2a0(); virtual void v2a4(); virtual void v2a8(); virtual void v2ac(); virtual void v2b0(); virtual void v2b4();
    virtual void v2b8(); virtual void v2bc(); virtual void v2c0(); virtual void v2c4(); virtual void v2c8(); virtual void v2cc();
    virtual void v2d0(); virtual void v2d4(); virtual void v2d8(); virtual void v2dc(); virtual void v2e0(); virtual void v2e4();
    virtual void v2e8(); virtual void v2ec(); virtual void v2f0(); virtual void v2f4(); virtual void v2f8(); virtual void v2fc();
    virtual void v300(); virtual void v304(); virtual void v308(); virtual void v30c(); virtual void v310(); virtual void v314();
    virtual void v318(); virtual void v31c(); virtual void v320(); virtual void v324(); virtual void v328(); virtual void v32c();
    virtual void v330(); virtual void v334(); virtual void v338(); virtual void v33c(); virtual void v340(); virtual void v344();
    virtual void v348(); virtual void v34c(); virtual void v350(); virtual void v354(); virtual void v358(); virtual void v35c();
    virtual void v360(); virtual void v364(); virtual void v368();
    virtual int V36C(short* a, short* b, short* c, int d, int e);   // +0x36c

    int id_4;                     // +0x04
    class C_vt621200* type_8;    // +0x08
    char pad_0c[0x48 - 0xc];
    unsigned char f48;            // +0x48
    char pad_49[0x220 - 0x49];
    int f220;                     // +0x220

    int Owner_52BDA0();
    int Busy_531380(short* a, short* b);
};
#include "ui/C_vt621200.hpp"   // folded: M403490, T4075D0Master, M4093F0, M408F90, S417A40Master, S418930Master, S413Master, TrkType45DB, TUGType_46FE80, T472970Master, T53Type, Type55D580, Type568DA0, Type569F40, T582730Type, T583930Type, Type5685F0, T52CF70Kind, T6280B4Proto, T6280B4TargetProto, T53E790Master, T540E70Master, U6286E8Master, T5464C0Master, T628D40Master, T5485A0Master, T54C850Master, Type56C0A0, T570150Type, T577D20Type, S57BAC0Type, T629C5CType, Type584AC0, T585060Type, Type62A1AC, T58AD40Type, T5B5D00Master, T5BD640Type, PProto_4A7900, TArrInfo, TPathMaster_4A83B0
#include "engine-late/C_vt62D238.hpp"   // folded: C_cluster_483790_World, C_cluster_5EA420, C_vt61D5A8_Table, CC40World, DiamMapGameWorld, E5E2Table, EJ_World55A010, G4D70World, G68A0Map, GWorld55D580, O5AADGm, O5AADWld2, ObjTab_496480, RmsWorld6239A8, S412C30World, S417A40World, S418930List, S4655B0World, S47A080World, S4873F0World, S48BWorld, S4ACC60World, S537710World, S57BAC0World, S595FC0World, S622368World, S62AWorld, ScoreWorld5C30C0, SGGame_4E43A0, SObjList98, SWorld98, T402AF0World, T407650World, T408A00World, T435AD0World, T440760World, T47AC40World, T47C270World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T48F860World, T4926B0World, T4AB9A0World, T4ABBD0World, T505C60World, T507160World, T50A060World, T513EE0World, T514980World, T51E060World, T51E690World, T52F030World, T5306A0Mid, T530770World, T5308World, T531F60World, T533170Tables, T538150World, T53DAC0World, T53E1C0World, T53E790Objs, T53ECA0World, T53FE60World, T53World, T540C10World, T540E70World, T542410World, T542E00World, T543ED0World, T544AE0World, T5464C0World, T546CC0World, T547470World, T548BC0World, T54B2B0World, T54B9D0World, T54C3D0World, T54CAB0Tab, T54D820World, T577D20Objects, T583930World, T584300World, T585060World, T58BA90World, T58EA60World, T58EF30World, T5940C0World, T596FC0World, T5995D0World, T59DF30World, T5A02F0World, T5A2800World, T5AB8B0World, T5B4B10World, T5B7D90World, T5B9240World, T5B9740World, T5BEA60World, T5C2100World, T5E10World, T6205D0World, T621518World, T627094GroupWorld, T627094World, T6280B4World, T628368World, T6288B8World, T628B7CWorld, T628E24World, T628FE4World, T6290C4World, T629EF4World, T62A544World, T662World, T7409F4World, Table56C0A0, TArrWorld, Tbl584F20, Tbl62A1AC, TCmdWorld, TObWorld, TPathWorld_4A83B0, TrkWorld45DB, TWorld492040, U5410E0World, U544EA0World, U628D40World, W403FC0, W416D50, W54D120, W61C524, World_4954F0, World2_55F200, World524C10, World52C240, World52E420, World530460, World531470, World531550, World533B00, World533FF0, World55D4E0, World55D580, World55F200, World55F850, World5671F0, World56BE30
struct World56C0A0 {
    char pad_00[0x8c];
    C_vt62D238* objects_8c;      // +0x8c
    char pad_90[0x2d0 - 0x90];
    short counts_2d0[1];          // +0x2d0
};
class Ai56C0A0 {
public:
    char pad_00[0xf0];
    World56C0A0* world_f0;        // +0xf0
    C_vt61D5A8_List ids;          // +0xf4
    char pad_104[0x52d4 - 0x104];
    int slots_52d4[10];           // +0x52d4
};

// 0x56C0A0 — pick the next of up to 16 idle (state 2, kind 0x50, no task,
// owned) objects of unit class type after the one in its slot.
MATCH_FUNC(0x56C0A0)
Unit56C0A0* C_vt6299CC::Pick_56C0A0(int type)
{
    Ai56C0A0* self = (Ai56C0A0*)this;
    if (self->world_f0->counts_2d0[type] == 0)
        return 0;
    int n = 0;
    Unit56C0A0* list[16];
    for (int i = 0; i < self->ids.count; i++) {
        Unit56C0A0* o = ((Unit56C0A0*)self->world_f0->objects_8c->GetObject_5EA420(self->ids.At(i)));
        if (o && o->type_8->id_10 == type && o->f48 == 2 && o->type_8->type_04 == 0x50 &&
            o->f220 == 0 && o->Owner_52BDA0()) {
            short a, b, c;
            if (o->V36C(&a, &b, &c, 0, 0) && a == 0x67)
                continue;
            if (o->Busy_531380(&b, &c) == 0) {
                list[n++] = o;
                if (n >= 16)
                    break;
            }
        }
    }
    if (n == 0)
        return 0;
    Unit56C0A0* cur = Slot_56C3E0(Index_56C2B0(type));
    Unit56C0A0* r;
    if (!cur) {
        r = list[n - 1];
    } else {
        r = list[0];
        int found = 0;
        for (int j = 0; j < n; j++) {
            Unit56C0A0* e = list[j];
            if (found) {
                r = e;
                break;
            }
            if (e == cur)
                found = 1;
        }
    }
    return r;
}

// 0x56C2B0 — slot index of a key unit class (1..9), 0 if none.
MATCH_FUNC(0x56C2B0)
int C_vt6299CC::Index_56C2B0(int type)
{
    switch (type) {
    case 0x57: return 1;
    case 0xc: return 2;
    case 0x52: return 3;
    case 0x68: return 4;
    case 0x2d: return 5;
    case 0x54: return 6;
    case 0x31: return 7;
    case 0x65: return 8;
    case 0x6d: return 9;
    }
    return 0;
}

// 0x56C3B0 — remember obj as the current object of its unit class.
MATCH_FUNC(0x56C3B0)
void C_vt6299CC::SetSlot_56C3B0(Unit56C0A0* o)
{
    ((Ai56C0A0*)this)->slots_52d4[Index_56C2B0(o->type_8->id_10)] = o->id_4;
}

// 0x56C3E0 — the object in slot k, 0 if empty.
MATCH_FUNC(0x56C3E0)
Unit56C0A0* C_vt6299CC::Slot_56C3E0(int k)
{
    Ai56C0A0* self = (Ai56C0A0*)this;
    int id = self->slots_52d4[k];
    if (id == -1)
        return 0;
    return ((Unit56C0A0*)self->world_f0->objects_8c->GetObject_5EA420(id));
}
