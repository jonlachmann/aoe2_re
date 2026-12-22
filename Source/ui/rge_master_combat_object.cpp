// rge_master_combat_object.cpp: TU096 of the original link order (0x474D10-0x4766F0), medium confidence; name: inferred: core vt:0x620E50 RGE_Master_Combat_Object.
// Classes: vt:0x620E50 nv:0x473C10; RGE_Master_Combat_Object
// Assembled by Scripts/tu_move.py from Source/ui/C_cluster_473C10.cpp, Source/ui/C_vt620C7C.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/ui/C_cluster_473C10.cpp
#include "Function.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "C_vt620F40.hpp"
#include "C_vt620D6C.hpp"
#include "C_vt621028.hpp"   // type 60 (and type 50 RGE_Master_Combat_Object)

// Genie master object-type record loaders (DAT unit-type chain), cluster
// C_cluster_473C10. Each derived Load_ calls its base loader, then sets the
// type byte (+4) and reads its own fields from fd via sub_4BE980; fields are
// gated on the data version float g_6611fc. Type 20 = 0x4749E0, type 10 =
// 0x4781E0 (S4781E0, below). Callers: load ctors 0x474D10 / 0x476D20 /
// 0x597CE0.

void __cdecl sub_4BE980(int fd, void* buf, int n);
void __cdecl sub_4BEBD0(int fd, void* buf, int n);
extern int __cdecl sub_5FE1FC(void* f, char* fmt, ...);    // fscanf
typedef int (__cdecl* TMasterScanF1)(void* f, char* fmt, float* a);
typedef int (__cdecl* TMasterScan8)(void* f, char* fmt, short*, short*, float*, short*, short*, short*, float*, short*);
typedef int (__cdecl* TMasterScan8b)(void* f, char* fmt, float*, float*, short*, short*, short*, short*, short*, short*);
typedef int (__cdecl* TMasterScan2)(void* f, char* fmt, short*, short*);
typedef int (__cdecl* TMasterScan18)(void* f, char* fmt, short*, short*, short*, short*, short*,
                                     float*, float*, float*, short*, short*, short*, short*,
                                     float*, float*, float*, short*, float*, float*);
typedef int (__cdecl* TMasterScan6)(void* f, char* fmt, short*, short*, short*, short*, short*, float*);
#include "matched_mem.h"
extern void* __cdecl sub_5F8FF0(unsigned int a1, int a2);
extern "C" void __cdecl sub_5F90B0(void* p);
extern float g_6611fc;
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "ui/C_vt621200.hpp"       // type-10 base record (vtable 0x621200)

// Type 30 (moving) = RGE_Master_Moving_Object (ui/C_vt621110.hpp), type 40 (action) =
// RGE_Master_Action_Object (ui/C_vt620C7C.hpp, with its action list TMasterActList).

#ifndef MATCHED_NATIVE
// The chain's constructors, written as real C++ constructors so VC6 emits the
// EH frame (base subobject = state 0). Each takes (src, copy) or
// (fd, tbl2, tbl3, load): base ctor with 0, the literal vtable store, then the
// level's Copy_/Load_ when the flag is set. The base classes forward to the
// parent level's ctor; their dtors are empty stand-ins for the unwind path.
// Copy ctors: 10 0x477DA0, 20 0x474790, 25 0x4766F0, 30 0x477240,
// 40 0x473C10, 50 0x474D10, 60 0x476B30, 70 0x5979C0, 80 0x596130.
// Load ctors: 10 0x477DF0, 20 0x474840, 30 0x4772F0, 40 0x473CD0,
// 50 0x474D90, 60 0x476BB0.
class TMasterCtorCalls {
public:
    void CopyCtor10(void* src, int copy);
    void CopyCtor20(void* src, int copy);
    void CopyCtor30(void* src, int copy);
    void CopyCtor40(void* src, int copy);
    void CopyCtor50(void* src, int copy);
    void LoadCtor10(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
    void LoadCtor20(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
    void LoadCtor30(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
    void LoadCtor40(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
    void LoadCtor50(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
};
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
TMASTER_COPY_BASE(TMasterCopyBase10, CopyCtor10)
TMASTER_COPY_BASE(TMasterCopyBase20, CopyCtor20)
TMASTER_COPY_BASE(TMasterCopyBase30, CopyCtor30)
TMASTER_COPY_BASE(TMasterCopyBase40, CopyCtor40)
TMASTER_COPY_BASE(TMasterCopyBase50, CopyCtor50)
TMASTER_LOAD_BASE(TMasterLoadBase10, LoadCtor10)
TMASTER_LOAD_BASE(TMasterLoadBase20, LoadCtor20)
TMASTER_LOAD_BASE(TMasterLoadBase30, LoadCtor30)
TMASTER_LOAD_BASE(TMasterLoadBase40, LoadCtor40)
TMASTER_LOAD_BASE(TMasterLoadBase50, LoadCtor50)

class TMasterCopy20_474790 : public TMasterCopyBase10 {
public:
    TMasterCopy20_474790(void* src, int copy);
    char body_[0xc8];      // EBO: the empty base adds nothing
};
class TMasterLoad20_474840 : public TMasterLoadBase10 {
public:
    TMasterLoad20_474840(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
};
class TMasterCopy25_4766F0 : public TMasterCopyBase20 {
public:
    TMasterCopy25_4766F0(void* src, int copy);
    char body_[0xc8];      // the type-25 master record size
};
class TMasterLoad25_476770 : public TMasterLoadBase20 {
public:
    TMasterLoad25_476770(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
};
class TMasterCopy30_477240 : public TMasterCopyBase20 {
public:
    TMasterCopy30_477240(void* src, int copy);
};
class TMasterLoad30_4772F0 : public TMasterLoadBase20 {
public:
    TMasterLoad30_4772F0(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
};
class TMasterCopy40_473C10 : public TMasterCopyBase30 {
public:
    TMasterCopy40_473C10(void* src, int copy);
    char body_[0x11c];     // 0x474390 allocates 0x11C bytes
};
class TMasterLoad40_473CD0 : public TMasterLoadBase30 {
public:
    TMasterLoad40_473CD0(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
};
class TMasterCopy50_474D10 : public TMasterCopyBase40 {
public:
    TMasterCopy50_474D10(void* src, int copy);
    char body_[0x16c];     // 0x475AA0 allocates 0x16C bytes
};
class TMasterLoad50_474D90 : public TMasterLoadBase40 {
public:
    TMasterLoad50_474D90(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
};
class TMasterCopy60_476B30 : public TMasterCopyBase50 {
public:
    TMasterCopy60_476B30(void* src, int copy);
    char body_[0x178];     // 0x477040 allocates 0x178 bytes
};
class TMasterLoad60_476BB0 : public TMasterLoadBase50 {
public:
    TMasterLoad60_476BB0(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
};

// Text-read ctors (f, a2, a3, a4, read): 10 0x477E20, 20 0x4748B0,
// 25 0x4767E0, 30 0x477380, 40 0x473D40, 50 0x474E00, 60 0x476C20.
// Table-load ctors (fd, tbl, a3, a4, load): 10 0x477E60, 20 0x474930,
// 25 0x476860, 30 0x477420, 40 0x473DC0, 50 0x474E80, 60 0x476CA0.
class TMasterCtorCalls4 {
public:
    void ReadCtor10(void* f, int a2, int a3, int a4, int rd);
    void ReadCtor20(void* f, int a2, int a3, int a4, int rd);
    void ReadCtor30(void* f, int a2, int a3, int a4, int rd);
    void ReadCtor40(void* f, int a2, int a3, int a4, int rd);
    void ReadCtor50(void* f, int a2, int a3, int a4, int rd);
    void TblCtor10(int fd, void** tbl, int a3, int a4, int ld);
    void TblCtor20(int fd, void** tbl, int a3, int a4, int ld);
    void TblCtor30(int fd, void** tbl, int a3, int a4, int ld);
    void TblCtor40(int fd, void** tbl, int a3, int a4, int ld);
    void TblCtor50(int fd, void** tbl, int a3, int a4, int ld);
};
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
TMASTER_READ_BASE(TMasterReadBase10, ReadCtor10)
TMASTER_READ_BASE(TMasterReadBase20, ReadCtor20)
TMASTER_READ_BASE(TMasterReadBase30, ReadCtor30)
TMASTER_READ_BASE(TMasterReadBase40, ReadCtor40)
TMASTER_READ_BASE(TMasterReadBase50, ReadCtor50)
TMASTER_TBL_BASE(TMasterTblBase10, TblCtor10)
TMASTER_TBL_BASE(TMasterTblBase20, TblCtor20)
TMASTER_TBL_BASE(TMasterTblBase30, TblCtor30)
TMASTER_TBL_BASE(TMasterTblBase40, TblCtor40)
TMASTER_TBL_BASE(TMasterTblBase50, TblCtor50)
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
TMASTER_READ_CTOR(TMasterRead40_473D40, TMasterReadBase30)
TMASTER_TBL_CTOR(TMasterTbl40_473DC0, TMasterTblBase30)
TMASTER_READ_CTOR(TMasterRead20_4748B0, TMasterReadBase10)
TMASTER_TBL_CTOR(TMasterTbl20_474930, TMasterTblBase10)
TMASTER_READ_CTOR(TMasterRead50_474E00, TMasterReadBase40)
TMASTER_TBL_CTOR(TMasterTbl50_474E80, TMasterTblBase40)
TMASTER_READ_CTOR(TMasterRead25_4767E0, TMasterReadBase20)
TMASTER_TBL_CTOR(TMasterTbl25_476860, TMasterTblBase20)
TMASTER_READ_CTOR(TMasterRead60_476C20, TMasterReadBase50)
TMASTER_TBL_CTOR(TMasterTbl60_476CA0, TMasterTblBase50)
TMASTER_READ_CTOR(TMasterRead30_477380, TMasterReadBase20)
TMASTER_TBL_CTOR(TMasterTbl30_477420, TMasterTblBase20)
#endif

// 0x474050 — text-read the type-40 (action) record after the type-30 read;
// the action list comes from the world table, +0xfc = first entry with +4 set.
#include "sim/S589AF0.hpp"   // the action list's entries (RGE task)

#ifndef MATCHED_NATIVE
// 0x475980 — type-50 dtor body (vtable 0x620E50): free the two attack arrays,
// then run the type-40 dtor body 0x474250.
#include "types/ui/TMasterDtorCalls.h"

// 0x475E70 — type-50 slot +0x0C: add v to the attribute selected by the low
// byte of id (6 +0xD0, 10 +0x140, 11 +0x146, 12 +0x134, 15 +0x120, 16 +0x144,
// 18 sets +0x130, 20 +0x158, 22 +0x138); ids 8/9 add the low byte of (int)v to
// the attack/armour entry whose class is the next byte. Other ids go to the
// type-40 slot 0x474550 (RGE_Master_Action_Object::Add_474550).

#endif

// 0x476450 — save the type-50 record after the type-40 save 0x474610; the
// +0x11C object is saved as its +0x72 id (-1 when absent).
struct TMasterId72 {
    char pad_00[0x72];
    short id_72;                  // +0x72
};

#ifndef MATCHED_NATIVE
// 0x4769B0 / 0x476A90 — type-25 master record factory and clone.
// The returned pool object is a vtable-0x6205D0 unit; slot +0x2EC (index 187)
// takes the type record, world, x, y, a5 and the target as stack args.
#ifndef MATCHED_NATIVE
class T4769B0Obj {
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void d51();
    virtual void d52();
    virtual void d53();
    virtual void d54();
    virtual void d55();
    virtual void d56();
    virtual void d57();
    virtual void d58();
    virtual void d59();
    virtual void d60();
    virtual void d61();
    virtual void d62();
    virtual void d63();
    virtual void d64();
    virtual void d65();
    virtual void d66();
    virtual void d67();
    virtual void d68();
    virtual void d69();
    virtual void d70();
    virtual void d71();
    virtual void d72();
    virtual void d73();
    virtual void d74();
    virtual void d75();
    virtual void d76();
    virtual void d77();
    virtual void d78();
    virtual void d79();
    virtual void d80();
    virtual void d81();
    virtual void d82();
    virtual void d83();
    virtual void d84();
    virtual void d85();
    virtual void d86();
    virtual void d87();
    virtual void d88();
    virtual void d89();
    virtual void d90();
    virtual void d91();
    virtual void d92();
    virtual void d93();
    virtual void d94();
    virtual void d95();
    virtual void d96();
    virtual void d97();
    virtual void d98();
    virtual void d99();
    virtual void d100();
    virtual void d101();
    virtual void d102();
    virtual void d103();
    virtual void d104();
    virtual void d105();
    virtual void d106();
    virtual void d107();
    virtual void d108();
    virtual void d109();
    virtual void d110();
    virtual void d111();
    virtual void d112();
    virtual void d113();
    virtual void d114();
    virtual void d115();
    virtual void d116();
    virtual void d117();
    virtual void d118();
    virtual void d119();
    virtual void d120();
    virtual void d121();
    virtual void d122();
    virtual void d123();
    virtual void d124();
    virtual void d125();
    virtual void d126();
    virtual void d127();
    virtual void d128();
    virtual void d129();
    virtual void d130();
    virtual void d131();
    virtual void d132();
    virtual void d133();
    virtual void d134();
    virtual void d135();
    virtual void d136();
    virtual void d137();
    virtual void d138();
    virtual void d139();
    virtual void d140();
    virtual void d141();
    virtual void d142();
    virtual void d143();
    virtual void d144();
    virtual void d145();
    virtual void d146();
    virtual void d147();
    virtual void d148();
    virtual void d149();
    virtual void d150();
    virtual void d151();
    virtual void d152();
    virtual void d153();
    virtual void d154();
    virtual void d155();
    virtual void d156();
    virtual void d157();
    virtual void d158();
    virtual void d159();
    virtual void d160();
    virtual void d161();
    virtual void d162();
    virtual void d163();
    virtual void d164();
    virtual void d165();
    virtual void d166();
    virtual void d167();
    virtual void d168();
    virtual void d169();
    virtual void d170();
    virtual void d171();
    virtual void d172();
    virtual void d173();
    virtual void d174();
    virtual void d175();
    virtual void d176();
    virtual void d177();
    virtual void d178();
    virtual void d179();
    virtual void d180();
    virtual void d181();
    virtual void d182();
    virtual void d183();
    virtual void d184();
    virtual void d185();
    virtual void d186();
    virtual void M_2EC(RGE_Master_Doppelganger_Object* src, void* world, float x, float y, int a5, void* t); // +0x2EC
};
class T4769B0Pool {
public:
    T4769B0Obj* Find_5EA880(char type);
};
struct T4769B0World {
    char pad_00[0x8c];
    T4769B0Pool* pool_8c;         // +0x8C
};
class T45CEA0Object {
public:
    T45CEA0Object(int a1, int a2, float a3, float a4, int a5, int a6, void* t);
    char pad_00[0xcc];
};

#endif

#endif

#include "ui/S4781E0Entry.hpp"
#include "ui/C_vt621200.hpp"

#include "ui/S4781E0Entry.hpp"
#include "ui/C_vt621200.hpp"

// 0x4788C0 — text-read the type-10 base record from the DAT text dump f
// (fscanf). Short temporaries narrow into the byte fields; the index shorts
// resolve through tbl2/tbl3 (negative -> NULL); zero fb8/fbc/fc0 default to
// f34/f38/f3c; a non-empty name is copied into buf8 via 0x499C40.
typedef int (__cdecl* TMasterScan53)(void* f, char* fmt, char*,
    short*, short*, short*, short*, short*, short*, short*, short*, short*, float*, short*,
    float*, float*, float*, short*, short*, short*, short*, short*, short*, short*, short*,
    short*, short*, short*, float*, float*, short*, short*, short*, short*, short*, short*,
    float*, float*, short*, short*, short*, short*, short*, short*, int*, int*, int*,
    short*, short*, short*, short*, short*, float*, float*, float*);
typedef int (__cdecl* TMasterScan3m)(void* f, char* fmt, short*, float*, short*);
typedef int (__cdecl* TMasterScan1)(void* f, char* fmt, short*);
typedef int (__cdecl* TMasterScan3)(void* f, char* fmt, short*, short*, short*);
typedef int (__cdecl* TMasterScan8s)(void* f, char* fmt, short*, short*, short*, short*, short*, short*, short*, short*);

// 0x479210 — make an object of this type: reuse one from world->pool_8c
// (when +0xB0 is set) via its slot +4, else new a 0xA4-byte object (0x526890).
class T479210Obj {
public:
    virtual void V0();
    virtual void Reuse_04(RGE_Master_Static_Object* type, void* world, int a2, int a3, int a4);
};
class T479210Pool {
public:
    T479210Obj* Find_5EA880(char type);
};
struct T479210World {
    char pad[0x8c];
    T479210Pool* pool_8c;
};
class T526890 {
public:
    T526890(RGE_Master_Static_Object* type, void* world, int a2, int a3, int a4, int flag);
    char pad[0xa4];
};

// 0x4792E0 — clone: new 0xC4-byte copy via the copy ctor 0x477DA0.
class T477DA0 {
public:
    T477DA0(RGE_Master_Static_Object* src, int flag);
    char pad[0xc4];
};

// 0x479830 / 0x479910 — tech effect on a type attribute: add / multiply.
// attr 0 hp, 1 +0x2C, 2 +0x30, 3 +0x34, 4 +0x38, 14 +0x84, 21 +0x78.
extern float g_61c588;   // 0.5f

// 0x479B10 — save the full base (type-10) record: the field order of the
// loader 0x4781E0; graphic/sound pointers written as their ids (+0x72 / +0xC,
// -1 when null), the name with its terminator.
struct S479B10Gfx { char pad[0x72]; short id; };
struct S479B10Snd { char pad[0xc]; short id; };
#include <string.h>

#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_TBL_CTOR

// ---- from Source/ui/C_vt620C7C.cpp
#include "ui/C_vt621200.hpp"
#include "C_vt620E50.hpp"
#include "C_vt621028.hpp"
#include "C_vt620F40.hpp"
#include "C_vt620D6C.hpp"
#include "C_vt620C7C.hpp"
#include "C_cluster_51FB60.hpp"

#include "ui/S47GetBulk.hpp"

// sub_474400 (VA 0x474400) - member getter: dword id of the object at +0xf8,
// bounded by its signed word count at +8; 0 for id -1 or out of range.
// S474400: RGE_Master_Action_Object::GetAct_474400 (ui/C_vt620C7C.hpp)

// sub_47A910 (VA 0x47A910, 0x11 bytes) - member: stores the arg byte at +0x5a
// only when the +0x5b flag byte is 0.
// S47A910: ui/C_vt620C7C.hpp

// 0x4778B0 — install the vtable at 0x621110 and forward to 0x474AB0.

// 0x476F60 — install the vtable at 0x621028 then forward.
extern char g_vt_621028;

#include "ui/C_vt620C7C_views.hpp"   // forwarder views shared with host/matched_pe_aliases.cpp

#include "ui/C_vt621028.hpp"

// 0x4771A0 — type-50 write 0x476350, then the byte at +0x16d.

// 0x477C60 — helper call then three-argument call on the subobject at +0xd0.

// 0x4745D0 — helper then two subobject appends at +0x100 and +0x104.
class Sc4745D0 {
public:
    void M_4745D0(int a1);
};

extern float g_62117c;
extern float g_61c584;

// 0x474260 — vtable +0x64: allocate a 0xC-byte object and construct it (the
// constructor is 58A130, which writes vtable 0x62AA3C and clears +4/+8).
class SNew474260 {
public:
    SNew474260();
    void* vptr_00;                // +0x00
    char pad_04[0xc - 4];
};

// 0x4742C0 — vtable +0x1C (make): reuse a pooled object of this type when
// +0xB0 is set (its +4 slot re-initialises it), else new the 0x138-byte unit
// through its ctor 0x407AA0.
class SNew4742C0 {
public:
    SNew4742C0(RGE_Master_Action_Object* owner, S4778C0Arg* arg, int a2, int a3, int a4, int one);
    void* vptr_00;                // +0x00
    char pad_04[0x138 - 4];
};

#include "ui/C_vt620D6C.hpp"

// 0x474AC0 — vtable +0x1C (make): pooled object when +0xB0 is set, else new
// the 0xA8-byte object through its ctor 0x419FA0.
class SNew474AC0 {
public:
    SNew474AC0(RGE_Master_Animated_Object* owner, S4778C0Arg* arg, int a2, int a3, int a4, int one);
    void* vptr_00;                // +0x00
    char pad_04[0xa8 - 4];
};

// 0x474CB0 — helper call then three-argument call on the subobject at +0xc4.
#include "ui/C_vt621200.hpp"

// 0x474CE0 — helper call then three-argument call on the subobject at +0xc4.
#include "ui/C_vt621200.hpp"

// 0x4759D0 — vtable +0x1C (make): pooled object when +0xB0 is set, else new
// the 0x170-byte object through its ctor 0x434740.
class SNew4759D0 {
public:
    SNew4759D0(RGE_Master_Combat_Object* owner, S4778C0Arg* arg, int a2, int a3, int a4, int one);
    void* vptr_00;                // +0x00
    char pad_04[0x170 - 4];
};

#include "ui/C_vt620F40.hpp"

// 0x476B00 — thiscall forwarder to 0x474C00.
class T474C00 {
public:
    void Update_474C00(int a1);
};

// 0x476F70 — vtable +0x1C (make): pooled object when +0xB0 is set, else new
// the 0x180-byte object through its ctor 0x4878C0.
class SNew476F70 {
public:
    SNew476F70(RGE_Master_Missile_Object* owner, S4778C0Arg* arg, int a2, int a3, int a4, int one);
    void* vptr_00;                // +0x00
    char pad_04[0x180 - 4];
};

#include "ui/C_vt621200.hpp"

struct S47A930Grid {
    char pad_00[8];
    int f8;                       // +0x08
    int fc;                       // +0x0C
};
struct S47A930Arg {
    char pad_00[0x34];
    S47A930Grid* grid_34;         // +0x34
};
extern float g_62128c;
extern float g_61c598;

// sub_47A080 (vtable slot +0x24): placement check for this master at (x, y).
// Returns 0 = ok, 1 = foundation/border terrain missing, 2 = impassable terrain,
// 3 = terrain mode (shore/flat/elevation) rejects, 5 = not explored, 6 = blocked by
// an object (id written to *out_id), 7 = footprint outside the map.
struct S47A080Tile {              // 0x1C bytes
    unsigned char pad_00[4];
    unsigned char kind_04;        // +0x04
    unsigned char terrain_05;     // +0x05
    unsigned char elevation_06;   // +0x06
    unsigned char pad_07[0x0D - 0x07];
    unsigned char obj_count_0D;   // +0x0D
    unsigned char pad_0E[0x14 - 0x0E];
    S47A080Obj** objs_14;         // +0x14
    unsigned char pad_18[4];
};
struct S47A080Map {
    char pad_00[8];
    int width_08;                 // +0x08
    int height_0C;                // +0x0C
    char pad_10[0x8E8C - 0x10];
    S47A080Tile** rows_8E8C;      // +0x8E8C
};
#include "engine-late/C_vt62D238.hpp"   // folded: S47A080World, T47AC40World
#include "engine-late/C_visgrid.hpp"   // folded: E5DFMap88, Map5671F0, S47A080Visible, T436DD0Vis, T544AE0Vis, T5A02F0Vis, ZMap55F200, Zone55D580, Zone55E710
struct S47A080Player {
    char pad_00[0x88];
    VisGrid* visible_88;   // +0x88
    RGE_Game_World* world_8C;       // +0x8C
};
struct S47A080Obj {
    char pad_00[4];
    int id_04;                    // +0x04
    RGE_Master_Moving_Object* master_08;        // +0x08
    char pad_0C[0x38 - 0x0C];
    float x_38;                   // +0x38
    float y_3C;                   // +0x3C
    char pad_40[0x48 - 0x40];
    unsigned char state_48;       // +0x48
};

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

// 0x47AAE0 — footprint corners: snap (x, y) to the tile fraction plus the
// +0x34/+0x38 radii, then project the four corners (x,y), (x-2rx,y),
// (x-2rx,y-2ry), (x,y-2ry) to screen with the map's +0x8EB4/+0x8EB2 tile
// half-width/height. Returns 1.
struct S47AAE0Map {
    char pad_00[0x8eb2];
    short h_8eb2;                 // +0x8EB2 tile half-height
    short w_8eb4;                 // +0x8EB4 tile half-width
};
struct S47AAE0Tbl {
    char pad_00[0x34];
    S47AAE0Map* map_34;           // +0x34
};

// 0x47AC40 — vtable +0x38: draw the standing graphic (+0x18) at (sx, sy), then
// when outline is set queue the +0xB8/+0xBC footprint diamond on the 0x7407B0
// draw list (kind 1, colour byte).
class T47AC40Shape {
public:
    int Draw_525D20(int frame, int a2, int x1, int y1, int x0, int y0, void* pal, void* area,
                    unsigned char a9);
};
class T47AC40Map {
public:
    void ToScreen_482270(short* sx, short* sy, float x, float y, float z, short ox, short oy);
};
class T47AC40List {
public:
    void* Add_5DC8F0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9,
                     int a10, int a11, int a12, int a13);
};
extern T47AC40List* g_7407b0;
extern int g_7407a8;

// 0x47ADB0 — vtable +0x2C: sum the signed 16-bit values in the arg's +0x12C
// array (stride 4, starting +2) when the +0x128 count is positive, keeping only
// entries above g_61c690; clamp to 1.0 when below g_61c948, return (int)total.
struct S47ADB0Arg {
    char pad_00[0x128];
    short field_128;              // +0x128 count
    char pad_12A[0x12C - 0x12A];
    int* field_12C;               // +0x12C array
};
extern double g_61c690;
extern double g_61c948;


#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
#ifndef MATCHED_NATIVE
// 0x474D10 — type-50 copy ctor (vtable 0x620E50).
MATCH_FUNC(0x474D10)
TMasterCopy50_474D10::TMasterCopy50_474D10(void* src, int copy) : TMasterCopyBase40(src)
{
    *(int*)this = 0x620e50;
    if (copy)
        ((RGE_Master_Combat_Object*)this)->Copy_474F00((RGE_Master_Combat_Object*)src);
}
#endif
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

MATCH_FUNC(0x474D70)
RGE_Master_Combat_Object* RGE_Master_Combat_Object::D_474D70(int flags)
{
    Dtor_475980();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
#ifndef MATCHED_NATIVE
// 0x474D90 — type-50 load ctor (vtable 0x620E50).
MATCH_FUNC(0x474D90)
TMasterLoad50_474D90::TMasterLoad50_474D90(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load)
    : TMasterLoadBase40(fd, tbl2, tbl3)
{
    *(int*)this = 0x620e50;
    if (load)
        ((RGE_Master_Combat_Object*)this)->Load_4750D0(fd, tbl2, tbl3);
}
#endif
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
#ifndef MATCHED_NATIVE
// 0x474E00 — type-50 text-read ctor (vtable 0x620E50).
MATCH_FUNC(0x474E00)
TMasterRead50_474E00::TMasterRead50_474E00(void* f, int a2, int a3, int a4, int rd)
    : TMasterReadBase40(f, a2, a3, a4)
{
    *(int*)this = 0x620e50;
    if (rd)
        ((RGE_Master_Combat_Object*)this)->Read_475450(f, a2, a3, a4);
}
#endif
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
#ifndef MATCHED_NATIVE
// 0x474E80 — type-50 table-load ctor (vtable 0x620E50).
MATCH_FUNC(0x474E80)
TMasterTbl50_474E80::TMasterTbl50_474E80(int fd, void** tbl, int a3, int a4, int ld)
    : TMasterTblBase40(fd, tbl, a3, a4)
{
    *(int*)this = 0x620e50;
    if (ld)
        ((RGE_Master_Combat_Object*)this)->Load_475720(fd, tbl, a3, a4);
}
#endif
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
// 0x474F00 — copy the type-50 (combat) record from src after the base copy.
#pragma intrinsic(memcpy)
MATCH_FUNC(0x474F00)
int RGE_Master_Combat_Object::Copy_474F00(RGE_Master_Combat_Object* src)
{
#ifndef MATCHED_NATIVE
    Copy_473E40(src);
    type_04 = 50;
    attack_graphic_11c = src->attack_graphic_11c;
    base_armor_120 = src->base_armor_120;
    attack_count_128 = src->attack_count_128;
    if (attack_count_128 > 0) {
        attacks_12c = (TMasterAttack*)sub_5F8FF0(attack_count_128, 4);
        memcpy(attacks_12c, src->attacks_12c, attack_count_128 * 4);
    } else {
        attacks_12c = 0;
    }
    armor_count_122 = src->armor_count_122;
    if (armor_count_122 > 0) {
        armors_124 = (TMasterAttack*)sub_5F8FF0(armor_count_122, 4);
        memcpy(armors_124, src->armors_124, armor_count_122 * 4);
    } else {
        armors_124 = 0;
    }
    terrain_defense_130 = src->terrain_defense_130;
    max_range_134 = src->max_range_134;
    blast_width_138 = src->blast_width_138;
    reload_time_140 = src->reload_time_140;
    projectile_144 = src->projectile_144;
    accuracy_146 = src->accuracy_146;
    tower_mode_148 = src->tower_mode_148;
    frame_delay_14a = src->frame_delay_14a;
    weapon_offset_x_14c = src->weapon_offset_x_14c;
    weapon_offset_y_150 = src->weapon_offset_y_150;
    weapon_offset_z_154 = src->weapon_offset_z_154;
    blast_level_13c = src->blast_level_13c;
    min_range_158 = src->min_range_158;
    displayed_armor_15c = src->displayed_armor_15c;
    displayed_attack_15e = src->displayed_attack_15e;
    displayed_range_160 = src->displayed_range_160;
    displayed_reload_164 = src->displayed_reload_164;
    accuracy_dispersion_168 = src->accuracy_dispersion_168;
#endif
    return 1;
}
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR
#pragma intrinsic(memcpy)

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
MATCH_FUNC(0x4750D0)
int RGE_Master_Combat_Object::Load_4750D0(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3)
{
#ifndef MATCHED_NATIVE
    short s;
    int i;

    Load_473EE0(fd, tbl2, tbl3);
    type_04 = 50;
    sub_4BE980(fd, &base_armor_120, 1);
    sub_4BE980(fd, &attack_count_128, 2);
    if (attack_count_128 > 0) {
        attacks_12c = (TMasterAttack*)sub_5F8FF0(attack_count_128, 4);
        sub_4BE980(fd, attacks_12c, attack_count_128 * 4);
    } else {
        attacks_12c = 0;
    }
    sub_4BE980(fd, &armor_count_122, 2);
    if (armor_count_122 > 0) {
        armors_124 = (TMasterAttack*)sub_5F8FF0(armor_count_122, 4);
        sub_4BE980(fd, armors_124, armor_count_122 * 4);
    } else {
        armors_124 = 0;
    }
    sub_4BE980(fd, &terrain_defense_130, 2);
    sub_4BE980(fd, &max_range_134, 4);
    sub_4BE980(fd, &blast_width_138, 4);
    sub_4BE980(fd, &reload_time_140, 4);
    sub_4BE980(fd, &projectile_144, 2);
    sub_4BE980(fd, &accuracy_146, 2);
    sub_4BE980(fd, &tower_mode_148, 1);
    sub_4BE980(fd, &frame_delay_14a, 2);
    sub_4BE980(fd, &weapon_offset_x_14c, 4);
    sub_4BE980(fd, &weapon_offset_y_150, 4);
    sub_4BE980(fd, &weapon_offset_z_154, 4);
    sub_4BE980(fd, &blast_level_13c, 1);
    sub_4BE980(fd, &min_range_158, 4);
    if (g_6611fc >= 10.36f) {
        sub_4BE980(fd, &accuracy_dispersion_168, 4);
    } else {
        accuracy_dispersion_168 = accuracy_146;
        accuracy_146 = 0;
    }
    sub_4BE980(fd, &s, 2);
    attack_graphic_11c = s >= 0 ? tbl2[s] : 0;
    if (g_6611fc >= 7.01f) {
        sub_4BE980(fd, &displayed_armor_15c, 2);
        sub_4BE980(fd, &displayed_attack_15e, 2);
        sub_4BE980(fd, &displayed_range_160, 4);
        sub_4BE980(fd, &displayed_reload_164, 4);
        return 1;
    }
    displayed_armor_15c = -1;
    if (armors_124) {
        for (i = 0; i < armor_count_122; i++) {
            if (armors_124[i].cls == 4 && armors_124[i].amount > displayed_armor_15c)
                displayed_armor_15c = armors_124[i].amount;
        }
    }
    if (displayed_armor_15c == -1) {
        displayed_armor_15c = base_armor_120;
        if (armors_124) {
            for (i = 0; i < armor_count_122; i++) {
                if (armors_124[i].amount > displayed_armor_15c)
                    displayed_armor_15c = armors_124[i].amount;
            }
        }
    }
    displayed_attack_15e = 0;
    if (attacks_12c) {
        for (i = 0; i < attack_count_128; i++) {
            if ((attacks_12c[i].cls == 4 || attacks_12c[i].cls == 3) && attacks_12c[i].amount > displayed_attack_15e)
                displayed_attack_15e = attacks_12c[i].amount;
        }
    }
    if (displayed_attack_15e == 0 && attacks_12c) {
        for (i = 0; i < attack_count_128; i++) {
            if (attacks_12c[i].amount > displayed_attack_15e)
                displayed_attack_15e = attacks_12c[i].amount;
        }
    }
    displayed_range_160 = max_range_134;
    displayed_reload_164 = reload_time_140;
    return 1;
#else
    return 1;
#endif
}
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
// 0x475450 — text-read the type-50 (combat) record after the type-40 read:
// scalars, then the armour (+0x124) and attack (+0x12c) pair lists, then the
// derived +0x15c/+0x15e maxima as in 0x4750D0.
MATCH_FUNC(0x475450)
int RGE_Master_Combat_Object::Read_475450(void* f, int a2, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    short s, c120, c148, c14a, c13c;
    short i;
    int j;
    RGE_Sprite** tbl2 = (RGE_Sprite**)a2;

    Read_474050(f, a2, a3, a4);
    type_04 = 50;
    ((TMasterScan18)sub_5FE1FC)(f, g_str_d_d_d_d_d_f_f_f_d_d_d_d_f_f_652DB4, &s, &c120, &armor_count_122, &attack_count_128, &terrain_defense_130, &max_range_134,
                                &blast_width_138, &reload_time_140, &projectile_144, &accuracy_146, &c148, &c14a, &weapon_offset_x_14c, &weapon_offset_y_150, &weapon_offset_z_154,
                                &c13c, &min_range_158, &accuracy_dispersion_168);
    if (armor_count_122 > 0) {
        armors_124 = (TMasterAttack*)sub_5F8FF0(armor_count_122, 4);
        for (i = 0; i < armor_count_122; i++)
            ((TMasterScan2)sub_5FE1FC)(f, g_str_d_d_652DAC, &armors_124[i].cls, &armors_124[i].amount);
    } else {
        armors_124 = 0;
    }
    if (attack_count_128 > 0) {
        attacks_12c = (TMasterAttack*)sub_5F8FF0(attack_count_128, 4);
        for (i = 0; i < attack_count_128; i++)
            ((TMasterScan2)sub_5FE1FC)(f, g_str_d_d_652DAC, &attacks_12c[i].cls, &attacks_12c[i].amount);
    } else {
        attacks_12c = 0;
    }
    attack_graphic_11c = s >= 0 ? tbl2[s] : 0;
    blast_level_13c = (char)c13c;
    base_armor_120 = (unsigned char)c120;
    tower_mode_148 = (char)c148;
    frame_delay_14a = (unsigned char)c14a;
    displayed_armor_15c = -1;
    if (armors_124) {
        for (j = 0; j < armor_count_122; j++) {
            if (armors_124[j].cls == 4 && armors_124[j].amount > displayed_armor_15c)
                displayed_armor_15c = armors_124[j].amount;
        }
    }
    if (displayed_armor_15c == -1) {
        displayed_armor_15c = base_armor_120;
        if (armors_124) {
            for (j = 0; j < armor_count_122; j++) {
                if (armors_124[j].amount > displayed_armor_15c)
                    displayed_armor_15c = armors_124[j].amount;
            }
        }
    }
    displayed_attack_15e = 0;
    for (j = 0; j < attack_count_128; j++) {
        if (attacks_12c && (attacks_12c[j].cls == 4 || attacks_12c[j].cls == 3) && attacks_12c[j].amount > displayed_attack_15e)
            displayed_attack_15e = attacks_12c[j].amount;
    }
    if (displayed_attack_15e == 0 && attacks_12c) {
        for (j = 0; j < attack_count_128; j++) {
            if (attacks_12c[j].amount > displayed_attack_15e)
                displayed_attack_15e = attacks_12c[j].amount;
        }
    }
    displayed_range_160 = max_range_134;
    displayed_reload_164 = reload_time_140;
#endif
    return 1;
}
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
// 0x475720 — table-load the type-50 record: base load, copy the scalar type-50
// fields from the same-id record in tbl (if any), then read the attack/armour
// arrays and the overrides from fd.
MATCH_FUNC(0x475720)
int RGE_Master_Combat_Object::Load_475720(int fd, void** tbl, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    Load_474160(fd, tbl, a3, a4);
    RGE_Master_Combat_Object* src = (RGE_Master_Combat_Object*)tbl[copy_id_12];
    type_04 = 50;
    if (src) {
        attack_graphic_11c = src->attack_graphic_11c;
        base_armor_120 = src->base_armor_120;
        terrain_defense_130 = src->terrain_defense_130;
        max_range_134 = src->max_range_134;
        blast_width_138 = src->blast_width_138;
        reload_time_140 = src->reload_time_140;
        projectile_144 = src->projectile_144;
        accuracy_146 = src->accuracy_146;
        tower_mode_148 = src->tower_mode_148;
        frame_delay_14a = src->frame_delay_14a;
        weapon_offset_x_14c = src->weapon_offset_x_14c;
        weapon_offset_y_150 = src->weapon_offset_y_150;
        weapon_offset_z_154 = src->weapon_offset_z_154;
        blast_level_13c = src->blast_level_13c;
        min_range_158 = src->min_range_158;
        displayed_armor_15c = src->displayed_armor_15c;
        displayed_attack_15e = src->displayed_attack_15e;
        displayed_range_160 = src->displayed_range_160;
        displayed_reload_164 = src->displayed_reload_164;
        accuracy_dispersion_168 = src->accuracy_dispersion_168;
    }
    sub_4BE980(fd, &base_armor_120, 1);
    sub_4BE980(fd, &attack_count_128, 2);
    if (attack_count_128 > 0) {
        attacks_12c = (TMasterAttack*)sub_5F8FF0(attack_count_128, 4);
        sub_4BE980(fd, attacks_12c, attack_count_128 * 4);
    } else {
        attacks_12c = 0;
    }
    sub_4BE980(fd, &armor_count_122, 2);
    if (armor_count_122 > 0) {
        armors_124 = (TMasterAttack*)sub_5F8FF0(armor_count_122, 4);
        sub_4BE980(fd, armors_124, armor_count_122 * 4);
    } else {
        armors_124 = 0;
    }
    sub_4BE980(fd, &reload_time_140, 4);
    sub_4BE980(fd, &max_range_134, 4);
    sub_4BE980(fd, &accuracy_146, 2);
    sub_4BE980(fd, &projectile_144, 2);
    sub_4BE980(fd, &terrain_defense_130, 2);
    sub_4BE980(fd, &max_range_134, 4);
    sub_4BE980(fd, &blast_width_138, 4);
    sub_4BE980(fd, &min_range_158, 4);
#endif
    return 1;
}
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x475980)
void RGE_Master_Combat_Object::Dtor_475980()
{
    *(int*)this = 0x620e50;
    if (attacks_12c) {
        sub_5F90B0(attacks_12c);
        attacks_12c = 0;
    }
    if (armors_124) {
        sub_5F90B0(armors_124);
        armors_124 = 0;
    }
    ((TMasterDtorCalls*)this)->Dtor40_474250();
}
#endif
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

MATCH_FUNC(0x4759D0)
void* RGE_Master_Combat_Object::Make_4759D0(S4778C0Arg* arg, int a2, int a3, int a4)
{
    if (recyclable_b0) {
        T4778C0Ret* r = (T4778C0Ret*)arg->pool_8c->GetFree_5EA880(type_04);
        if (r) {
            r->V_4(this, arg, a2, a3, a4);
            return r;
        }
    }
    return new SNew4759D0(this, arg, a2, a3, a4, 1);
}

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
#ifndef MATCHED_NATIVE
// 0x475AA0 — clone: new 0x16C-byte type-50 record copied from this.
MATCH_FUNC(0x475AA0)
void* RGE_Master_Combat_Object::Clone_475AA0()
{
#ifndef MATCHED_NATIVE
    return new TMasterCopy50_474D10(this, 1);
#else
    return 0;
#endif
}
#endif
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
#ifndef MATCHED_NATIVE
// 0x475B10 — type-50 update-from: type-40 update 0x474480, then copy the
// type-50 fields, reallocating the attack (+0x12C) and armour (+0x124) tables.
MATCH_FUNC(0x475B10)
void RGE_Master_Combat_Object::Update_475B10(RGE_Master_Combat_Object* src)
{
#ifndef MATCHED_NATIVE
    Update_474480(src);
    attack_graphic_11c = src->attack_graphic_11c;
    base_armor_120 = src->base_armor_120;
    attack_count_128 = src->attack_count_128;
    if (attacks_12c)
        sub_5F90B0(attacks_12c);
    if (attack_count_128 > 0) {
        attacks_12c = (TMasterAttack*)sub_5F8FF0(attack_count_128, 4);
        memcpy(attacks_12c, src->attacks_12c, attack_count_128 * 4);
    } else {
        attacks_12c = 0;
    }
    armor_count_122 = src->armor_count_122;
    if (armors_124)
        sub_5F90B0(armors_124);
    if (armor_count_122 > 0) {
        armors_124 = (TMasterAttack*)sub_5F8FF0(armor_count_122, 4);
        memcpy(armors_124, src->armors_124, armor_count_122 * 4);
    } else {
        armors_124 = 0;
    }
    terrain_defense_130 = src->terrain_defense_130;
    max_range_134 = src->max_range_134;
    blast_width_138 = src->blast_width_138;
    reload_time_140 = src->reload_time_140;
    projectile_144 = src->projectile_144;
    accuracy_146 = src->accuracy_146;
    tower_mode_148 = src->tower_mode_148;
    frame_delay_14a = src->frame_delay_14a;
    weapon_offset_x_14c = src->weapon_offset_x_14c;
    weapon_offset_y_150 = src->weapon_offset_y_150;
    weapon_offset_z_154 = src->weapon_offset_z_154;
    blast_level_13c = src->blast_level_13c;
    min_range_158 = src->min_range_158;
    displayed_armor_15c = src->displayed_armor_15c;
    displayed_attack_15e = src->displayed_attack_15e;
    displayed_range_160 = src->displayed_range_160;
    displayed_reload_164 = src->displayed_reload_164;
    accuracy_dispersion_168 = src->accuracy_dispersion_168;
#endif
}
#endif
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
#ifndef MATCHED_NATIVE
// 0x475D00 — type-50 slot +0x08: set the attribute selected by the low byte of
// id (fields as 0x475E70); ids 8/9 set the armour/attack entry indexed by the
// next byte of (int)v to its low byte. Other ids go to the type-40 slot 0x474510.
MATCH_FUNC(0x475D00)
void RGE_Master_Combat_Object::Set_475D00(float v, int id)
{
    switch ((unsigned char)id) {
    case 8: {
        int iv = (int)v;
        unsigned short i = (unsigned short)((iv >> 8) & 0xff);
        if (armors_124 && i < armor_count_122)
            armors_124[i].amount = (short)(iv & 0xff);
        return;
    }
    case 9: {
        int iv = (int)v;
        unsigned short i = (unsigned short)((iv >> 8) & 0xff);
        if (attacks_12c && i < attack_count_128)
            attacks_12c[i].amount = (short)(iv & 0xff);
        return;
    }
    case 10:
        reload_time_140 = v;
        return;
    case 11:
        accuracy_146 = (short)(int)v;
        return;
    case 12:
        max_range_134 = v;
        return;
    case 15:
        base_armor_120 = (unsigned char)(int)v;
        return;
    case 16:
        projectile_144 = (unsigned char)(int)v;
        return;
    case 18:
        terrain_defense_130 = (short)(int)v;
        return;
    case 20:
        min_range_158 = v;
        return;
    case 22:
        blast_width_138 = v;
        return;
    default:
        Set_474510(v, id);
        return;
    }
}
#endif
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x475E70)
void RGE_Master_Combat_Object::Add_475E70(float v, int id)
{
    switch ((unsigned char)id) {
    case 8: {
        int iv = (int)v;
        unsigned short cls = (iv >> 8) & 0xff;
        if (armors_124) {
            for (unsigned short i = 0; i < armor_count_122; i++) {
                if (armors_124[i].cls == cls) {
                    armors_124[i].amount += iv & 0xff;
                    return;
                }
            }
        }
        return;
    }
    case 9: {
        int iv = (int)v;
        unsigned short cls = (iv >> 8) & 0xff;
        if (attacks_12c) {
            for (unsigned short i = 0; i < attack_count_128; i++) {
                if (attacks_12c[i].cls == cls) {
                    attacks_12c[i].amount += iv & 0xff;
                    return;
                }
            }
        }
        return;
    }
    case 6:
        turn_speed_D0 += v;
        return;
    case 10:
        reload_time_140 += v;
        return;
    case 11:
        accuracy_146 += (short)(int)v;
        return;
    case 12:
        max_range_134 += v;
        return;
    case 15:
        base_armor_120 += (unsigned char)(int)v;
        return;
    case 16:
        projectile_144 += (short)(int)v;
        return;
    case 18:
        terrain_defense_130 = (short)(int)v;
        return;
    case 20:
        min_range_158 += v;
        return;
    case 22:
        blast_width_138 += v;
        return;
    default:
        Add_474550(v, id);
        return;
    }
}
#endif
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
#ifndef MATCHED_NATIVE
// 0x476090 — type-50 slot +0x10: the multiply counterpart of 0x475E70
// (integer fields rounded with +0.5; ids 8/9 scale the entry by the low byte
// of (int)v in percent). Other ids go to the type-40 slot 0x474590.
// The float temps pct/fb give the original's fild + fmulp (no fimul) and its
// shared tail between cases 8 and 9.
MATCH_FUNC(0x476090)
void RGE_Master_Combat_Object::Mul_476090(float v, int id)
{
    int iv;
    unsigned short i;
    switch ((unsigned char)id) {
    case 8: {
        iv = (int)v;
        unsigned short cls = (iv >> 8) & 0xff;
        if (armors_124) {
            for (i = 0; i < armor_count_122; i++) {
                if (armors_124[i].cls == cls) {
                    short* p = &armors_124[i].amount;
                    float pct = (iv & 0xff) * 0.01f;
                    float fb = *p;
                    *p = (short)(pct * fb + 0.5f);
                    return;
                }
            }
        }
        return;
    }
    case 9: {
        iv = (int)v;
        unsigned short cls = (iv >> 8) & 0xff;
        if (attacks_12c) {
            for (i = 0; i < attack_count_128; i++) {
                if (attacks_12c[i].cls == cls) {
                    short* p = &attacks_12c[i].amount;
                    float pct = (iv & 0xff) * 0.01f;
                    float fb = *p;
                    *p = (short)(pct * fb + 0.5f);
                    return;
                }
            }
        }
        return;
    }
    case 6:
        turn_speed_D0 *= v;
        return;
    case 10:
        reload_time_140 *= v;
        return;
    case 11:
        accuracy_146 = (short)(accuracy_146 * v + 0.5f);
        return;
    case 12:
        max_range_134 *= v;
        return;
    case 15:
        base_armor_120 = (unsigned char)(base_armor_120 * v + 0.5f);
        return;
    case 16:
        projectile_144 = (short)(projectile_144 * v + 0.5f);
        return;
    case 18:
        terrain_defense_130 = (short)(terrain_defense_130 * v + 0.5f);
        return;
    case 20:
        min_range_158 *= v;
        return;
    case 22:
        blast_width_138 *= v;
        return;
    default:
        Mul_474590(v, id);
        return;
    }
}
#endif
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
// 0x476350 — write the type-50 record after the type-40 part (0x4745D0):
// armour byte, attack and armour tables (count + entries), then the combat
// scalars (+0x134 twice, as in the original).
MATCH_FUNC(0x476350)
void RGE_Master_Combat_Object::Write_476350(int fd)
{
    Save_4745D0(fd);
    sub_4BEBD0(fd, &base_armor_120, 1);
    sub_4BEBD0(fd, &attack_count_128, 2);
    if (attack_count_128 > 0)
        sub_4BEBD0(fd, (char*)(void*)attacks_12c, attack_count_128 * 4);
    sub_4BEBD0(fd, &armor_count_122, 2);
    if (armor_count_122 > 0)
        sub_4BEBD0(fd, (char*)(void*)armors_124, armor_count_122 * 4);
    sub_4BEBD0(fd, &reload_time_140, 4);
    sub_4BEBD0(fd, &max_range_134, 4);
    sub_4BEBD0(fd, &accuracy_146, 2);
    sub_4BEBD0(fd, &projectile_144, 2);
    sub_4BEBD0(fd, &terrain_defense_130, 2);
    sub_4BEBD0(fd, &max_range_134, 4);
    sub_4BEBD0(fd, &blast_width_138, 4);
    sub_4BEBD0(fd, &min_range_158, 4);
}
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
MATCH_FUNC(0x476450)
void RGE_Master_Combat_Object::Save_476450(int fd)
{
    short id;
    Save_474610(fd);
    if (attack_graphic_11c)
        id = ((TMasterId72*)(void*)attack_graphic_11c)->id_72;
    else
        id = -1;
    sub_4BEBD0(fd, &base_armor_120, 1);
    sub_4BEBD0(fd, &attack_count_128, 2);
    if (attacks_12c)
        sub_4BEBD0(fd, (char*)(void*)attacks_12c, attack_count_128 * 4);
    sub_4BEBD0(fd, &armor_count_122, 2);
    if (armors_124)
        sub_4BEBD0(fd, (char*)(void*)armors_124, armor_count_122 * 4);
    sub_4BEBD0(fd, &terrain_defense_130, 2);
    sub_4BEBD0(fd, &max_range_134, 4);
    sub_4BEBD0(fd, &blast_width_138, 4);
    sub_4BEBD0(fd, &reload_time_140, 4);
    sub_4BEBD0(fd, &projectile_144, 2);
    sub_4BEBD0(fd, &accuracy_146, 2);
    sub_4BEBD0(fd, &tower_mode_148, 1);
    sub_4BEBD0(fd, &frame_delay_14a, 2);
    sub_4BEBD0(fd, &weapon_offset_x_14c, 4);
    sub_4BEBD0(fd, &weapon_offset_y_150, 4);
    sub_4BEBD0(fd, &weapon_offset_z_154, 4);
    sub_4BEBD0(fd, &blast_level_13c, 1);
    sub_4BEBD0(fd, &min_range_158, 4);
    sub_4BEBD0(fd, &accuracy_dispersion_168, 4);
    sub_4BEBD0(fd, &id, 2);
    sub_4BEBD0(fd, &displayed_armor_15c, 2);
    sub_4BEBD0(fd, &displayed_attack_15e, 2);
    sub_4BEBD0(fd, &displayed_range_160, 4);
    sub_4BEBD0(fd, &displayed_reload_164, 4);
}
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

#ifndef MATCHED_NATIVE
#define TMASTER_COPY_BASE(B, FN) \
    class B { public: B(void* src) { ((TMasterCtorCalls*)this)->FN(src, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_LOAD_BASE(B, FN) \
    class B { public: B(int fd, RGE_Sprite** t2, RGE_Sound** t3) { ((TMasterCtorCalls*)this)->FN(fd, t2, t3, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_BASE(B, FN) \
    class B { public: B(void* f, int a2, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(f, a2, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_BASE(B, FN) \
    class B { public: B(int fd, void** tbl, int a3, int a4) { ((TMasterCtorCalls4*)this)->FN(fd, tbl, a3, a4, 0); } ~B(); }; \
    B::~B() {}
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_READ_CTOR(C, B) \
    class C : public B { public: C(void* f, int a2, int a3, int a4, int rd); };
#endif
#ifndef MATCHED_NATIVE
#define TMASTER_TBL_CTOR(C, B) \
    class C : public B { public: C(int fd, void** tbl, int a3, int a4, int ld); };
#endif
// 0x476620 — damage this type takes from an attacker type: for each attack
// entry, (attack - matching armour, default +0x120) when positive, summed;
// at least 1.
MATCH_FUNC(0x476620)
int RGE_Master_Combat_Object::Damage_476620(RGE_Master_Combat_Object* att)
{
    float total = 0.0f;
    int n = att->attack_count_128;
    TMasterAttack* atk = att->attacks_12c;
    if (atk && 0 < n) {
        for (int i = 0; i < n; i++) {
            int armour = base_armor_120;
            int m;
            if (armors_124 && (m = armor_count_122) > 0) {
                for (int j = 0; j < m; j++) {
                    if (armors_124[j].cls == atk[i].cls)
                        armour = armors_124[j].amount;
                }
            }
            float d = (float)atk[i].amount - armour;
            if (d > 0.0)
                total += d;
        }
    }
    if (total < 1.0)
        total = 1.0f;
    return (int)total;
}
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR
