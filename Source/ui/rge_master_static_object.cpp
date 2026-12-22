// rge_master_static_object.cpp: TU100 of the original link order (0x477DA0-0x47B730), medium confidence; name: inferred: core vt:0x621200 RGE_Master_Static_Object.
// Classes: vt:0x621200 nv:0x473C10 nv:0x47AE20; RGE_Master_Static_Object (type 10)
// Assembled by Scripts/tu_move.py from Source/ui/C_cluster_473C10.cpp, Source/ui/C_vt620C7C.cpp, Source/ui/free_boot.cpp; functions in address order (docs/source_layout.md).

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

// 0x477EA0 — copy the base object-type record (type byte 10) from src.
void __cdecl sub_499C40(void** a1, char* a2);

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

// ---- from Source/ui/free_boot.cpp
// free_boot — boot-path free functions recovered from the WinMain init chain.
// 0x47B620 is called from WinMain 0x47AE20 with the language-DLL path at
// 0x64D58C: it loads a module, resolves a function, loads the language DLL,
// reads two string resources into two stack arrays, probes a string with
// sub_5FDCD4 and calls the resolved export with the language resouce pair, then
// releases both modules and returns the export result.
#include "Function.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "matched_mem.h"

typedef int (__cdecl *TExport)(int, char*, char*, int);
typedef int (__stdcall *TLoadLibrary)(char* name);
typedef TExport (__stdcall *TGetProcAddress)(int module, char* name);
typedef void (__stdcall *TFreeLibrary)(int module);

extern TLoadLibrary g_61c110;
extern TGetProcAddress g_61c0d8;
// FreeLibrary is a real dllimport in the original: VC6 caches the IAT slot in
// ebx for the two closing calls (a plain pointer variable is reloaded). The
// native matched build keeps calling through the patched IAT slot g_61c1a0.
#if defined(MATCHED_NATIVE)
extern TFreeLibrary g_61c1a0;
#define FreeLibrary_61C1A0 g_61c1a0
#else
extern "C" __declspec(dllimport) void __stdcall FreeLibrary(int module);
#define FreeLibrary_61C1A0 FreeLibrary
#endif

extern int __stdcall Hook_473AE0(int a1, int a2, char* a3, int a4);
extern int __cdecl sub_5FDCD4(char* a1, int a2, int a3);
extern int __cdecl sub_5FDA2B(int a1);

typedef void (__stdcall *TTimeEndPeriod)(int p);
extern TTimeEndPeriod g_61c3c4;
extern int g_621310;
extern int g_621314;
extern int g_621318;
extern int g_62131c;
extern int g_621320;
extern int g_621324;
extern int g_621328;
extern int g_62132c;
extern int g_621330;
extern int g_621334;
extern int g_621338;
extern int g_62133c;
// 0x47AE20 — WinMain.
// Frame 0x1B88 = result (+0), the rand()-sized buffer (+4), the 0x1980-byte
// game-info block (+8) passed to the 0x5B0EC0 constructor, and two 0x100
// message buffers (caption +0x1988, text +0x1A88). The return value is the
// Vt_04 result, left uninitialised on the other paths in the original too
// (its slot doubles as the strcpy-destination spill). Matching notes: the
// three floats must be float stores (int 0x3f800000 gets CSE'd into a
// register); the 12 g_621310.. copies go last; the 0x320/0x258 dwords are
// written in (w,h) pair order 8e4/8e8, 8f4/8fc, 8ec/8f0; hInstance before
// hPrevInstance; 0/1/3 first. VC6's scheduler then reproduces the original
// interleaving.
typedef void* (__cdecl *TMalloc)(int n);
typedef int (__stdcall *TTimePeriod)(int p);
typedef unsigned int (__stdcall *TTimeGet)(void);
typedef int (__stdcall *TMessageBoxA)(int hwnd, char* text, char* cap, int type);
extern TTimePeriod g_61c3d8;
extern TTimeGet g_61c3c8;
extern TMessageBoxA g_61c37c;

extern int __cdecl sub_5FCA3B(unsigned int a1);
extern int __cdecl sub_5FCA45();
extern void* __cdecl sub_5F8F60(int a1);
extern void __cdecl Free_5F90B0(void* p);
#include "sim/C_vt62C1E0.hpp"

extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);

// The object returned by 0x5B0EC0 is dispatched through vtable slots
// +0x00/+0x04/+0x18/+0x24/+0x28.
class TWinMainObj {
public:
    virtual int Vt_00(int a1);
    virtual int Vt_04();
    virtual int Vt_08();
    virtual int Vt_0C();
    virtual int Vt_10();
    virtual int Vt_14();
    virtual int Vt_18();
    virtual int Vt_1C();
    virtual int Vt_20();
    virtual int Vt_24(int a1, char* a2, int a3);
    virtual int Vt_28(int a1, int a2, int a3, char* a4, int a5);

    TWinMainObj* Init_5B0EC0(char* info, int a2);   // thiscall ctor at 0x5B0EC0
};
extern void __cdecl sub_473BF0();

// The WinMain-matched body declares the 0x5B0EC0 thiscall as
// TWinMainObj::Init_5B0EC0; forward it to the constructor modelled on its real
// owner class TRIBE_Game (vtable 0x62C1E0), keeping the call site's direct symbol.
TWinMainObj* TWinMainObj::Init_5B0EC0(char* info, int a2)
{
    return (TWinMainObj*)((TRIBE_Game*)this)->M_5B0EC0(info, a2);
}

#undef FreeLibrary_61C1A0

// ---- functions defined below that earlier ones call
int __cdecl sub_47B620(char* a1);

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
// 0x477DA0 — type-10 copy ctor (vtable 0x621200; no base, no EH frame).
MATCH_FUNC(0x477DA0)
RGE_Master_Static_Object* RGE_Master_Static_Object::Ctor_477DA0(RGE_Master_Static_Object* src, int copy)
{
#ifndef MATCHED_NATIVE
    *(int*)this = 0x621200;
    if (copy)
        Copy_477EA0(src);
#endif
    return this;
}
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

MATCH_FUNC(0x477DD0)
RGE_Master_Static_Object* RGE_Master_Static_Object::D_477DD0(int flags)
{
    this->Dtor_4791D0();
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
// 0x477DF0 — type-10 load ctor (vtable 0x621200): Load_4781E0 (above)
// when `load` is set.
MATCH_FUNC(0x477DF0)
RGE_Master_Static_Object* RGE_Master_Static_Object::Ctor_477DF0(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load)
{
#ifndef MATCHED_NATIVE
    *(int*)this = 0x621200;
    if (load)
        Load_4781E0(fd, tbl2, tbl3);
#endif
    return this;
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
// 0x477E20 — type-10 text-read ctor (vtable 0x621200; no EH frame).
MATCH_FUNC(0x477E20)
RGE_Master_Static_Object* RGE_Master_Static_Object::Ctor_477E20(void* f, int a2, int a3, int a4, int rd)
{
#ifndef MATCHED_NATIVE
    *(int*)this = 0x621200;
    if (rd)
        Read_4788C0(f, a2, a3, a4);
#endif
    return this;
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
// 0x477E60 — type-10 table-load ctor (vtable 0x621200; no EH frame).
MATCH_FUNC(0x477E60)
RGE_Master_Static_Object* RGE_Master_Static_Object::Ctor_477E60(int fd, void** tbl, int a3, int a4, int ld)
{
#ifndef MATCHED_NATIVE
    *(int*)this = 0x621200;
    if (ld)
        Load_478DD0(fd, tbl, a3, a4);
#endif
    return this;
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
MATCH_FUNC(0x477EA0)
int RGE_Master_Static_Object::Copy_477EA0(RGE_Master_Static_Object* src)
{
#ifndef MATCHED_NATIVE
    short i;
    type = 10;
    recyclable_b0 = src->recyclable_b0;
    lang_name_0c = src->lang_name_0c;
    lang_creation_0e = src->lang_creation_0e;
    copy_id_12 = id_10 = src->id_10;
    base_id_14 = id_10;
    cls_16 = src->cls_16;
    standing_graphic_18 = src->standing_graphic_18;
    standing_graphic2_1c = src->standing_graphic2_1c;
    dying_graphic_20 = src->dying_graphic_20;
    undead_graphic_24 = src->undead_graphic_24;
    death_mode_28 = src->death_mode_28;
    hit_points_2a = src->hit_points_2a;
    line_of_sight_2c = src->line_of_sight_2c;
    garrison_capacity_30 = src->garrison_capacity_30;
    radius_x_34 = src->radius_x_34;
    radius_y_38 = src->radius_y_38;
    height_3c = src->height_3c;
    train_sound_44 = src->train_sound_44;
    damage_sound_4c = src->damage_sound_4c;
    dead_unit_id_50 = src->dead_unit_id_50;
    sort_number_52 = src->sort_number_52;
    can_be_built_on_53 = src->can_be_built_on_53;
    icon_id_54 = src->icon_id_54;
    hide_in_editor_56 = src->hide_in_editor_56;
    portrait_58 = src->portrait_58;
    enabled_5a = src->enabled_5a;
    disabled_5b = src->disabled_5b;
    border_terrain_a_5C = src->border_terrain_a_5C;
    border_terrain_b_5E = src->border_terrain_b_5E;
    foundation_a_60 = src->foundation_a_60;
    foundation_b_62 = src->foundation_b_62;
    alt_radius_x_64 = src->alt_radius_x_64;
    alt_radius_y_68 = src->alt_radius_y_68;
    terrain_mode_6C = src->terrain_mode_6C;
    fog_visibility_6d = src->fog_visibility_6d;
    terrain_table_6E = src->terrain_table_6E;
    fly_mode_70 = src->fly_mode_70;
    resource_capacity_84 = src->resource_capacity_84;
    resource_decay_88 = src->resource_decay_88;
    blast_level_93 = src->blast_level_93;
    combat_level_94 = src->combat_level_94;
    interaction_mode_95 = src->interaction_mode_95;
    minimap_mode_96 = src->minimap_mode_96;
    interface_kind_97 = src->interface_kind_97;
    multiple_attribute_mode_8c = src->multiple_attribute_mode_8c;
    selection_sound_40 = src->selection_sound_40;
    dying_sound_48 = src->dying_sound_48;
    attack_reaction_99 = src->attack_reaction_99;
    convert_terrain_9a = src->convert_terrain_9a;
    minimap_color_98 = src->minimap_color_98;
    lang_help_a4 = src->lang_help_a4;
    lang_hotkey_text_a8 = src->lang_hotkey_text_a8;
    hotkey_ac = src->hotkey_ac;
    auto_gather_b1 = src->auto_gather_b1;
    doppelganger_b2 = src->doppelganger_b2;
    gather_group_b3 = src->gather_group_b3;
    selection_effect_b4 = src->selection_effect_b4;
    editor_color_b5 = src->editor_color_b5;
    outline_x_b8 = src->outline_x_b8;
    outline_y_bc = src->outline_y_bc;
    outline_z_c0 = src->outline_z_c0;
    occlusion_mode_a0 = src->occlusion_mode_a0;
    obstruction_type_a1 = src->obstruction_type_a1;
    obstruction_class_a2 = src->obstruction_class_a2;
    for (i = 0; i < 3; i++)
    {
        resource_type_72[i] = src->resource_type_72[i];
        resource_amount_78[i] = src->resource_amount_78[i];
        resource_mode_90[i] = src->resource_mode_90[i];
    }
    damage_graphic_count_9b = src->damage_graphic_count_9b;
    if (damage_graphic_count_9b > 0)
    {
        damage_graphics_9c = (S4781E0Entry*)sub_5F8FF0(damage_graphic_count_9b, 8);
        for (i = 0; i < damage_graphic_count_9b; i++)
        {
            damage_graphics_9c[i].graphic_00 = src->damage_graphics_9c[i].graphic_00;
            damage_graphics_9c[i].damage_percent_04 = src->damage_graphics_9c[i].damage_percent_04;
            damage_graphics_9c[i].apply_mode_05 = src->damage_graphics_9c[i].apply_mode_05;
        }
    }
    else
        damage_graphics_9c = 0;
    name_08 = 0;
    sub_499C40(&name_08, (char*)src->name_08);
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
MATCH_FUNC(0x4781E0)
int RGE_Master_Static_Object::Load_4781E0(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3)
{
#ifndef MATCHED_NATIVE
    short len8;
    short s3_0, s3_1, s3_2, s3_3;
    short s2_0, s2_1, s2_2, s2_3;
    short e;
    short i;

    type = 10;
    sub_4BE980(fd, &len8, 2);
    sub_4BE980(fd, &id_10, 2);
    sub_4BE980(fd, &lang_name_0c, 2);
    if (g_6611fc >= 10.34f)
        sub_4BE980(fd, &lang_creation_0e, 2);
    else
        lang_creation_0e = -1;
    sub_4BE980(fd, &cls_16, 2);
    sub_4BE980(fd, &s2_0, 2);
    sub_4BE980(fd, &s2_1, 2);
    sub_4BE980(fd, &s2_2, 2);
    sub_4BE980(fd, &s2_3, 2);
    sub_4BE980(fd, &death_mode_28, 1);
    sub_4BE980(fd, &hit_points_2a, 2);
    sub_4BE980(fd, &line_of_sight_2c, 4);
    sub_4BE980(fd, &garrison_capacity_30, 1);
    sub_4BE980(fd, &radius_x_34, 4);
    sub_4BE980(fd, &radius_y_38, 4);
    sub_4BE980(fd, &height_3c, 4);
    sub_4BE980(fd, &s3_2, 2);
    sub_4BE980(fd, &s3_3, 2);
    sub_4BE980(fd, &dead_unit_id_50, 2);
    sub_4BE980(fd, &sort_number_52, 1);
    sub_4BE980(fd, &can_be_built_on_53, 1);
    sub_4BE980(fd, &icon_id_54, 2);
    sub_4BE980(fd, &hide_in_editor_56, 1);
    sub_4BE980(fd, &portrait_58, 2);
    sub_4BE980(fd, &enabled_5a, 1);
    if (g_6611fc >= 11.48f)
        sub_4BE980(fd, &disabled_5b, 1);
    else
        disabled_5b = 0;
    sub_4BE980(fd, &border_terrain_a_5C, 2);
    sub_4BE980(fd, &border_terrain_b_5E, 2);
    sub_4BE980(fd, &foundation_a_60, 2);
    sub_4BE980(fd, &foundation_b_62, 2);
    sub_4BE980(fd, &alt_radius_x_64, 4);
    sub_4BE980(fd, &alt_radius_y_68, 4);
    sub_4BE980(fd, &terrain_mode_6C, 1);
    sub_4BE980(fd, &fog_visibility_6d, 1);
    sub_4BE980(fd, &terrain_table_6E, 2);
    sub_4BE980(fd, &fly_mode_70, 1);
    sub_4BE980(fd, &resource_capacity_84, 2);
    sub_4BE980(fd, &resource_decay_88, 4);
    sub_4BE980(fd, &blast_level_93, 1);
    sub_4BE980(fd, &combat_level_94, 1);
    sub_4BE980(fd, &interaction_mode_95, 1);
    sub_4BE980(fd, &minimap_mode_96, 1);
    sub_4BE980(fd, &interface_kind_97, 1);
    sub_4BE980(fd, &multiple_attribute_mode_8c, 4);
    sub_4BE980(fd, &minimap_color_98, 1);
    sub_4BE980(fd, &lang_help_a4, 4);
    sub_4BE980(fd, &lang_hotkey_text_a8, 4);
    sub_4BE980(fd, &hotkey_ac, 4);
    sub_4BE980(fd, &recyclable_b0, 1);
    sub_4BE980(fd, &auto_gather_b1, 1);
    sub_4BE980(fd, &doppelganger_b2, 1);
    sub_4BE980(fd, &gather_group_b3, 1);
    if (g_6611fc >= 9.15f)
        sub_4BE980(fd, &occlusion_mode_a0, 1);
    else
        occlusion_mode_a0 = 0;
    if (g_6611fc >= 9.53f)
        sub_4BE980(fd, &obstruction_type_a1, 1);
    else
        obstruction_type_a1 = 0;
    if (g_6611fc >= 9.56f)
        sub_4BE980(fd, &obstruction_class_a2, 1);
    else
        obstruction_class_a2 = 0;
    if (g_6611fc >= 7.04f) {
        sub_4BE980(fd, &selection_effect_b4, 1);
        sub_4BE980(fd, &editor_color_b5, 1);
        sub_4BE980(fd, &outline_x_b8, 4);
        sub_4BE980(fd, &outline_y_bc, 4);
        sub_4BE980(fd, &outline_z_c0, 4);
    } else {
        selection_effect_b4 = 0;
        editor_color_b5 = 0;
        outline_x_b8 = radius_x_34;
        outline_y_bc = radius_y_38;
        outline_z_c0 = height_3c;
    }
    for (i = 0; i < 3; i++) {
        sub_4BE980(fd, &resource_type_72[i], 2);
        sub_4BE980(fd, &resource_amount_78[i], 4);
        sub_4BE980(fd, &resource_mode_90[i], 1);
    }
    sub_4BE980(fd, &damage_graphic_count_9b, 1);
    if (damage_graphic_count_9b > 0) {
        damage_graphics_9c = (S4781E0Entry*)sub_5F8FF0(damage_graphic_count_9b, 8);
        for (i = 0; i < damage_graphic_count_9b; i++) {
            sub_4BE980(fd, &e, 2);
            sub_4BE980(fd, &damage_graphics_9c[i].damage_percent_04, 2);
            sub_4BE980(fd, &damage_graphics_9c[i].apply_mode_05, 1);
            damage_graphics_9c[i].graphic_00 = e >= 0 ? tbl2[e] : 0;
        }
    } else {
        damage_graphics_9c = 0;
    }
    sub_4BE980(fd, &s3_0, 2);
    sub_4BE980(fd, &s3_1, 2);
    sub_4BE980(fd, &attack_reaction_99, 1);
    sub_4BE980(fd, &convert_terrain_9a, 1);
    if (len8 > 0) {
        name_08 = sub_5F8FF0(len8, 1);
        sub_4BE980(fd, name_08, len8);
    } else {
        name_08 = 0;
    }
    if (g_6611fc >= 7.12f)
        sub_4BE980(fd, &copy_id_12, 2);
    else
        copy_id_12 = id_10;
    if (g_6611fc >= 9.49f)
        sub_4BE980(fd, &base_id_14, 2);
    else
        base_id_14 = id_10;
    selection_sound_40 = s3_0 >= 0 ? tbl3[s3_0] : 0;
    dying_sound_48 = s3_1 >= 0 ? tbl3[s3_1] : 0;
    train_sound_44 = s3_2 >= 0 ? tbl3[s3_2] : 0;
    damage_sound_4c = s3_3 >= 0 ? tbl3[s3_3] : 0;
    standing_graphic_18 = (s2_0 >= 0 ? tbl2[s2_0] : 0);
    standing_graphic2_1c = s2_1 >= 0 ? tbl2[s2_1] : 0;
    dying_graphic_20 = s2_2 >= 0 ? tbl2[s2_2] : 0;
    undead_graphic_24 = s2_3 >= 0 ? tbl2[s2_3] : 0;
    return 1;
#else
    return 0;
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
MATCH_FUNC(0x4788C0)
int RGE_Master_Static_Object::Read_4788C0(void* f, int a2, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    char name[120];
    short s2_0, s2_1, s2_2, s2_3;
    short s3_0, s3_1, s3_2, s3_3;
    short b28, b30, b52, b53, b56, b5a, b6c, b6d, b6e, b70;
    short b93, b94, b95, b96, b97, b98, b99, b9a;
    short ba0, ba1, ba2, bb1, bb2, bb3, bb4, bb5;
    short t90, cnt, e, e4, e5;
    short i;
    RGE_Sprite** tbl2 = (RGE_Sprite**)a2;
    RGE_Sound** tbl3 = (RGE_Sound**)a3;

    type = 10;
    id_10 = (short)a4;
    ((TMasterScan53)sub_5FE1FC)(f, g_str_s_d_d_d_d_d_d_d_d_d_f_d_f_f_652E68, name, &lang_name_0c, &lang_creation_0e, &cls_16,
        &s2_0, &s2_1, &s2_2, &s2_3, &b28, &hit_points_2a, &line_of_sight_2c, &b30, &radius_x_34, &radius_y_38, &height_3c,
        &dead_unit_id_50, &b52, &b53, &icon_id_54, &b56, &portrait_58, &b5a, &border_terrain_a_5C, &border_terrain_b_5E, &foundation_a_60, &foundation_b_62,
        &alt_radius_x_64, &alt_radius_y_68, &b6c, &b6d, &b6e, &s3_2, &b70, &resource_capacity_84,
        &multiple_attribute_mode_8c, &resource_decay_88, &b93, &b94, &b95, &b96, &b97, &b98,
        &lang_help_a4, &lang_hotkey_text_a8, &hotkey_ac, &bb1, &bb2, &bb3, &bb4, &bb5, &outline_x_b8, &outline_y_bc, &outline_z_c0);
    for (i = 0; i < 3; i++) {
        ((TMasterScan3m)sub_5FE1FC)(f, g_str_d_f_d_652E5C, &resource_type_72[i], &resource_amount_78[i], &t90);
        resource_mode_90[i] = (char)t90;
    }
    ((TMasterScan1)sub_5FE1FC)(f, g_str_d_652E58, &cnt);
    damage_graphic_count_9b = (unsigned char)cnt;
    if (damage_graphic_count_9b > 0) {
        damage_graphics_9c = (S4781E0Entry*)sub_5F8FF0(damage_graphic_count_9b, 8);
        for (i = 0; i < damage_graphic_count_9b; i++) {
            ((TMasterScan3)sub_5FE1FC)(f, g_str_d_d_d_652E4C, &e, &e4, &e5);
            damage_graphics_9c[i].graphic_00 = e >= 0 ? tbl2[e] : 0;
            damage_graphics_9c[i].damage_percent_04 = (char)e4;
            damage_graphics_9c[i].apply_mode_05 = (char)e5;
        }
    } else {
        damage_graphics_9c = 0;
    }
    ((TMasterScan8s)sub_5FE1FC)(f, g_str_d_d_d_d_d_d_d_d_652E2C, &s3_0, &s3_1, &b99, &b9a, &s3_3,
        &ba0, &ba1, &ba2);
    selection_sound_40 = s3_0 >= 0 ? tbl3[s3_0] : 0;
    dying_sound_48 = s3_1 >= 0 ? tbl3[s3_1] : 0;
    train_sound_44 = s3_2 >= 0 ? tbl3[s3_2] : 0;
    damage_sound_4c = s3_3 >= 0 ? tbl3[s3_3] : 0;
    occlusion_mode_a0 = (char)ba0;
    obstruction_type_a1 = (char)ba1;
    obstruction_class_a2 = (char)ba2;
    standing_graphic_18 = (s2_0 >= 0 ? tbl2[s2_0] : 0);
    standing_graphic2_1c = s2_1 >= 0 ? tbl2[s2_1] : 0;
    dying_graphic_20 = s2_2 >= 0 ? tbl2[s2_2] : 0;
    undead_graphic_24 = s2_3 >= 0 ? tbl2[s2_3] : 0;
    terrain_mode_6C = (char)b6c;
    fog_visibility_6d = (char)b6d;
    garrison_capacity_30 = (char)b30;
    sort_number_52 = (char)b52;
    can_be_built_on_53 = (char)b53;
    enabled_5a = (char)b5a;
    fly_mode_70 = (char)b70;
    blast_level_93 = (char)b93;
    combat_level_94 = (char)b94;
    interaction_mode_95 = (char)b95;
    minimap_mode_96 = (char)b96;
    interface_kind_97 = (char)b97;
    terrain_table_6E = (unsigned char)b6e;
    death_mode_28 = (char)b28;
    hide_in_editor_56 = (char)b56;
    attack_reaction_99 = (char)b99;
    convert_terrain_9a = (char)b9a;
    minimap_color_98 = (char)b98;
    auto_gather_b1 = (char)bb1;
    doppelganger_b2 = (char)bb2;
    gather_group_b3 = (char)bb3;
    selection_effect_b4 = (char)bb4;
    editor_color_b5 = (char)bb5;
    if (outline_x_b8 == 0.0f)
        outline_x_b8 = radius_x_34;
    if (outline_y_bc == 0.0f)
        outline_y_bc = radius_y_38;
    if (outline_z_c0 == 0.0f)
        outline_z_c0 = height_3c;
    copy_id_12 = id_10;
    base_id_14 = id_10;
    recyclable_b0 = 0;
    disabled_5b = 0;
    if ((short)strlen(name) > 0) {
        name_08 = 0;
        sub_499C40(&name_08, name);
    }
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
// 0x478DD0 — table-load: read the ids, copy the base record tbl[f12] (if any),
// then read the per-type overrides (hp, speeds, ...) on top.
MATCH_FUNC(0x478DD0)
int RGE_Master_Static_Object::Load_478DD0(int fd, void** tbl, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    short i;
    RGE_Master_Static_Object* src;
    sub_4BE980(fd, &id_10, 2);
    sub_4BE980(fd, &copy_id_12, 2);
    sub_4BE980(fd, &base_id_14, 2);
    sub_4BE980(fd, &cls_16, 2);
    src = (RGE_Master_Static_Object*)tbl[copy_id_12];
    type = 10;
    if (src) {
        recyclable_b0 = src->recyclable_b0;
        lang_name_0c = src->lang_name_0c;
        lang_creation_0e = src->lang_creation_0e;
        standing_graphic_18 = src->standing_graphic_18;
        standing_graphic2_1c = src->standing_graphic2_1c;
        dying_graphic_20 = src->dying_graphic_20;
        undead_graphic_24 = src->undead_graphic_24;
        death_mode_28 = src->death_mode_28;
        height_3c = src->height_3c;
        train_sound_44 = src->train_sound_44;
        damage_sound_4c = src->damage_sound_4c;
        dead_unit_id_50 = src->dead_unit_id_50;
        sort_number_52 = src->sort_number_52;
        can_be_built_on_53 = src->can_be_built_on_53;
        icon_id_54 = src->icon_id_54;
        portrait_58 = src->portrait_58;
        enabled_5a = src->enabled_5a;
        disabled_5b = src->disabled_5b;
        border_terrain_a_5C = src->border_terrain_a_5C;
        border_terrain_b_5E = src->border_terrain_b_5E;
        foundation_a_60 = src->foundation_a_60;
        foundation_b_62 = src->foundation_b_62;
        alt_radius_x_64 = src->alt_radius_x_64;
        alt_radius_y_68 = src->alt_radius_y_68;
        terrain_mode_6C = src->terrain_mode_6C;
        fog_visibility_6d = src->fog_visibility_6d;
        terrain_table_6E = src->terrain_table_6E;
        fly_mode_70 = src->fly_mode_70;
        resource_capacity_84 = src->resource_capacity_84;
        resource_decay_88 = src->resource_decay_88;
        blast_level_93 = src->blast_level_93;
        combat_level_94 = src->combat_level_94;
        interaction_mode_95 = src->interaction_mode_95;
        minimap_mode_96 = src->minimap_mode_96;
        interface_kind_97 = src->interface_kind_97;
        multiple_attribute_mode_8c = src->multiple_attribute_mode_8c;
        selection_sound_40 = src->selection_sound_40;
        dying_sound_48 = src->dying_sound_48;
        attack_reaction_99 = src->attack_reaction_99;
        convert_terrain_9a = src->convert_terrain_9a;
        minimap_color_98 = src->minimap_color_98;
        lang_help_a4 = src->lang_help_a4;
        lang_hotkey_text_a8 = src->lang_hotkey_text_a8;
        auto_gather_b1 = src->auto_gather_b1;
        doppelganger_b2 = src->doppelganger_b2;
        gather_group_b3 = src->gather_group_b3;
        selection_effect_b4 = src->selection_effect_b4;
        editor_color_b5 = src->editor_color_b5;
        outline_x_b8 = src->outline_x_b8;
        outline_y_bc = src->outline_y_bc;
        outline_z_c0 = src->outline_z_c0;
        occlusion_mode_a0 = src->occlusion_mode_a0;
        obstruction_type_a1 = src->obstruction_type_a1;
        obstruction_class_a2 = src->obstruction_class_a2;
        for (i = 0; i < 3; i++)
        {
            resource_type_72[i] = src->resource_type_72[i];
            resource_amount_78[i] = src->resource_amount_78[i];
            resource_mode_90[i] = src->resource_mode_90[i];
        }
        damage_graphic_count_9b = src->damage_graphic_count_9b;
        if (damage_graphic_count_9b > 0)
        {
            damage_graphics_9c = (S4781E0Entry*)sub_5F8FF0(damage_graphic_count_9b, 8);
            for (i = 0; i < damage_graphic_count_9b; i++)
            {
                damage_graphics_9c[i].graphic_00 = src->damage_graphics_9c[i].graphic_00;
                damage_graphics_9c[i].damage_percent_04 = src->damage_graphics_9c[i].damage_percent_04;
                damage_graphics_9c[i].apply_mode_05 = src->damage_graphics_9c[i].apply_mode_05;
            }
        }
        else
            damage_graphics_9c = 0;
        name_08 = 0;
        sub_499C40(&name_08, (char*)src->name_08);
    }
    sub_4BE980(fd, &hotkey_ac, 4);
    sub_4BE980(fd, &enabled_5a, 1);
    sub_4BE980(fd, &hide_in_editor_56, 1);
    sub_4BE980(fd, &hit_points_2a, 2);
    sub_4BE980(fd, &line_of_sight_2c, 4);
    sub_4BE980(fd, &garrison_capacity_30, 1);
    sub_4BE980(fd, &radius_x_34, 4);
    sub_4BE980(fd, &radius_y_38, 4);
    sub_4BE980(fd, &resource_capacity_84, 2);
    sub_4BE980(fd, &resource_amount_78[0], 4);
    if (g_6611fc >= 11.48f)
        sub_4BE980(fd, &disabled_5b, 1);
    else
        disabled_5b = 0;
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
// 0x4791D0 — destructor body: free the +0x08 buffer and the +0x9C entry array.
MATCH_FUNC(0x4791D0)
void RGE_Master_Static_Object::Dtor_4791D0()
{
#ifndef MATCHED_NATIVE
    *(int*)this = 0x621200;
#endif
    if (name_08) {
        sub_5F90B0(name_08);
        name_08 = 0;
    }
    if (damage_graphics_9c) {
        sub_5F90B0(damage_graphics_9c);
        damage_graphics_9c = 0;
    }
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
MATCH_FUNC(0x479210)
void* RGE_Master_Static_Object::Make_479210(void* world, int a2, int a3, int a4)
{
    if (recyclable_b0) {
        T479210Obj* o = ((T479210World*)world)->pool_8c->Find_5EA880(type);
        if (o) {
            o->Reuse_04(this, world, a2, a3, a4);
            return o;
        }
    }
    return new T526890(this, world, a2, a3, a4, 1);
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
MATCH_FUNC(0x4792E0)
void* RGE_Master_Static_Object::Clone_4792E0()
{
    return new T477DA0(this, 1);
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
// 0x479350 — re-base this type on src: memberwise copy of every field (vptr
// kept), keeping this type's ids, hp and flags; src gets f56 = 1.
MATCH_FUNC(0x479350)
void RGE_Master_Static_Object::Update_479350(RGE_Master_Static_Object* src)
{
#ifndef MATCHED_NATIVE
    short id10 = id_10;
    short id14 = base_id_14;
    short id16 = cls_16;
    int ac = hotkey_ac;
    char c5a = enabled_5a;
    char c5b = disabled_5b;
    short s56 = (unsigned char)hide_in_editor_56;
    int i, j;
    unsigned int k;
    if (name_08)
        sub_5F90B0(name_08);
    if (damage_graphics_9c) {
        sub_5F90B0(damage_graphics_9c);
        damage_graphics_9c = 0;
    }
    type = src->type;
    name_08 = src->name_08;
    lang_name_0c = src->lang_name_0c;
    lang_creation_0e = src->lang_creation_0e;
    id_10 = src->id_10;
    copy_id_12 = src->copy_id_12;
    base_id_14 = src->base_id_14;
    cls_16 = src->cls_16;
    standing_graphic_18 = src->standing_graphic_18;
    standing_graphic2_1c = src->standing_graphic2_1c;
    dying_graphic_20 = src->dying_graphic_20;
    undead_graphic_24 = src->undead_graphic_24;
    death_mode_28 = src->death_mode_28;
    hit_points_2a = src->hit_points_2a;
    line_of_sight_2c = src->line_of_sight_2c;
    garrison_capacity_30 = src->garrison_capacity_30;
    radius_x_34 = src->radius_x_34;
    radius_y_38 = src->radius_y_38;
    height_3c = src->height_3c;
    selection_sound_40 = src->selection_sound_40;
    train_sound_44 = src->train_sound_44;
    dying_sound_48 = src->dying_sound_48;
    damage_sound_4c = src->damage_sound_4c;
    dead_unit_id_50 = src->dead_unit_id_50;
    sort_number_52 = src->sort_number_52;
    can_be_built_on_53 = src->can_be_built_on_53;
    icon_id_54 = src->icon_id_54;
    hide_in_editor_56 = src->hide_in_editor_56;
    portrait_58 = src->portrait_58;
    enabled_5a = src->enabled_5a;
    disabled_5b = src->disabled_5b;
    border_terrain_a_5C = src->border_terrain_a_5C;
    border_terrain_b_5E = src->border_terrain_b_5E;
    foundation_a_60 = src->foundation_a_60;
    foundation_b_62 = src->foundation_b_62;
    alt_radius_x_64 = src->alt_radius_x_64;
    alt_radius_y_68 = src->alt_radius_y_68;
    terrain_mode_6C = src->terrain_mode_6C;
    fog_visibility_6d = src->fog_visibility_6d;
    terrain_table_6E = src->terrain_table_6E;
    fly_mode_70 = src->fly_mode_70;
    for (j = 0; j < 3; j++)
        resource_type_72[j] = src->resource_type_72[j];
    for (j = 0; j < 3; j++)
        resource_amount_78[j] = src->resource_amount_78[j];
    resource_capacity_84 = src->resource_capacity_84;
    resource_decay_88 = src->resource_decay_88;
    multiple_attribute_mode_8c = src->multiple_attribute_mode_8c;
    for (k = 0; k < 3; k++)
        resource_mode_90[k] = src->resource_mode_90[k];
    blast_level_93 = src->blast_level_93;
    combat_level_94 = src->combat_level_94;
    interaction_mode_95 = src->interaction_mode_95;
    minimap_mode_96 = src->minimap_mode_96;
    interface_kind_97 = src->interface_kind_97;
    minimap_color_98 = src->minimap_color_98;
    attack_reaction_99 = src->attack_reaction_99;
    convert_terrain_9a = src->convert_terrain_9a;
    damage_graphic_count_9b = src->damage_graphic_count_9b;
    damage_graphics_9c = src->damage_graphics_9c;
    occlusion_mode_a0 = src->occlusion_mode_a0;
    obstruction_type_a1 = src->obstruction_type_a1;
    obstruction_class_a2 = src->obstruction_class_a2;
    lang_help_a4 = src->lang_help_a4;
    lang_hotkey_text_a8 = src->lang_hotkey_text_a8;
    hotkey_ac = src->hotkey_ac;
    recyclable_b0 = src->recyclable_b0;
    auto_gather_b1 = src->auto_gather_b1;
    doppelganger_b2 = src->doppelganger_b2;
    gather_group_b3 = src->gather_group_b3;
    selection_effect_b4 = src->selection_effect_b4;
    editor_color_b5 = src->editor_color_b5;
    outline_x_b8 = src->outline_x_b8;
    outline_y_bc = src->outline_y_bc;
    outline_z_c0 = src->outline_z_c0;
    hide_in_editor_56 = (char)s56;
    src->hide_in_editor_56 = 1;
    if (damage_graphic_count_9b > 0) {
        damage_graphics_9c = (S4781E0Entry*)sub_5F8FF0(damage_graphic_count_9b, 8);
        for (i = 0; i < damage_graphic_count_9b; i++) {
            damage_graphics_9c[i].graphic_00 = src->damage_graphics_9c[i].graphic_00;
            damage_graphics_9c[i].damage_percent_04 = src->damage_graphics_9c[i].damage_percent_04;
            damage_graphics_9c[i].apply_mode_05 = src->damage_graphics_9c[i].apply_mode_05;
        }
    } else
        damage_graphics_9c = 0;
    name_08 = 0;
    sub_499C40(&name_08, (char*)src->name_08);
    id_10 = id10;
    base_id_14 = id14;
    cls_16 = id16;
    enabled_5a = c5a;
    disabled_5b = c5b;
    hotkey_ac = ac;
    src->base_id_14 = id_10;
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
// 0x479760 — tech effect on a type attribute: set (same attrs as 0x479830).
MATCH_FUNC(0x479760)
void RGE_Master_Static_Object::Set_479760(float v, unsigned char attr)
{
    switch (attr) {
    case 0: hit_points_2a = (short)v; break;
    case 1: line_of_sight_2c = v; break;
    case 2: garrison_capacity_30 = (char)v; break;
    case 3: radius_x_34 = v; break;
    case 4: radius_y_38 = v; break;
    case 14: resource_capacity_84 = (short)v; break;
    case 21: resource_amount_78[0] = (short)v; break;
    }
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
MATCH_FUNC(0x479830)
void RGE_Master_Static_Object::Add_479830(float v, unsigned char attr)
{
    switch (attr) {
    case 0: hit_points_2a += (short)v; break;
    case 1: line_of_sight_2c += v; break;
    case 2: garrison_capacity_30 += (char)v; break;
    case 3: radius_x_34 += v; break;
    case 4: radius_y_38 += v; break;
    case 14: resource_capacity_84 += (short)v; break;
    case 21: resource_amount_78[0] += (short)v; break;
    }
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
MATCH_FUNC(0x479910)
void RGE_Master_Static_Object::Mul_479910(float v, unsigned char attr)
{
    switch (attr) {
    case 0: hit_points_2a = (short)(hit_points_2a * v + g_61c588); break;
    case 1: line_of_sight_2c *= v; break;
    case 2: garrison_capacity_30 = (unsigned char)((unsigned char)garrison_capacity_30 * v + g_61c588); break;
    case 3: radius_x_34 *= v; break;
    case 4: radius_y_38 *= v; break;
    case 14: resource_capacity_84 = (short)(resource_capacity_84 * v + g_61c588); break;
    case 21: { float t = resource_amount_78[0]; t *= v; resource_amount_78[0] = (short)(t + g_61c588); } break;
    }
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
// 0x479A30 — save the base (type-10) record fields.
MATCH_FUNC(0x479A30)
void RGE_Master_Static_Object::Save_479A30(int fd)
{
    sub_4BEBD0(fd, &type, 1);
    sub_4BEBD0(fd, &id_10, 2);
    sub_4BEBD0(fd, &copy_id_12, 2);
    sub_4BEBD0(fd, &base_id_14, 2);
    sub_4BEBD0(fd, &cls_16, 2);
    sub_4BEBD0(fd, &hotkey_ac, 4);
    sub_4BEBD0(fd, &enabled_5a, 1);
    sub_4BEBD0(fd, &hide_in_editor_56, 1);
    sub_4BEBD0(fd, &hit_points_2a, 2);
    sub_4BEBD0(fd, &line_of_sight_2c, 4);
    sub_4BEBD0(fd, &garrison_capacity_30, 1);
    sub_4BEBD0(fd, &radius_x_34, 4);
    sub_4BEBD0(fd, &radius_y_38, 4);
    sub_4BEBD0(fd, &resource_capacity_84, 2);
    sub_4BEBD0(fd, &resource_amount_78[0], 4);
    sub_4BEBD0(fd, &disabled_5b, 1);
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
#pragma intrinsic(strlen)
MATCH_FUNC(0x479B10)
void RGE_Master_Static_Object::SaveAll_479B10(int fd)
{
    short len8 = 0;
    short s2_0 = -1, s2_1 = -1, s2_2 = -1, s2_3 = -1;
    short s3_2 = -1, s3_1 = -1, s3_0 = -1, s3_3 = -1;
    short i;
    if (train_sound_44) s3_2 = ((S479B10Snd*)(void*)train_sound_44)->id;
    if (selection_sound_40) s3_0 = ((S479B10Snd*)(void*)selection_sound_40)->id;
    if (dying_sound_48) s3_1 = ((S479B10Snd*)(void*)dying_sound_48)->id;
    if (damage_sound_4c) s3_3 = ((S479B10Snd*)(void*)damage_sound_4c)->id;
    if (standing_graphic_18) s2_0 = ((S479B10Gfx*)(void*)standing_graphic_18)->id;
    if (standing_graphic2_1c) s2_1 = ((S479B10Gfx*)(void*)standing_graphic2_1c)->id;
    if (dying_graphic_20) s2_2 = ((S479B10Gfx*)(void*)dying_graphic_20)->id;
    if (undead_graphic_24) s2_3 = ((S479B10Gfx*)(void*)undead_graphic_24)->id;
    len8 = (short)strlen((char*)(void*)name_08);
    if (len8 > 0)
        len8++;
    sub_4BEBD0(fd, &type, 1);
    sub_4BEBD0(fd, &len8, 2);
    sub_4BEBD0(fd, &id_10, 2);
    sub_4BEBD0(fd, &lang_name_0c, 2);
    sub_4BEBD0(fd, &lang_creation_0e, 2);
    sub_4BEBD0(fd, &cls_16, 2);
    sub_4BEBD0(fd, &s2_0, 2);
    sub_4BEBD0(fd, &s2_1, 2);
    sub_4BEBD0(fd, &s2_2, 2);
    sub_4BEBD0(fd, &s2_3, 2);
    sub_4BEBD0(fd, &death_mode_28, 1);
    sub_4BEBD0(fd, &hit_points_2a, 2);
    sub_4BEBD0(fd, &line_of_sight_2c, 4);
    sub_4BEBD0(fd, &garrison_capacity_30, 1);
    sub_4BEBD0(fd, &radius_x_34, 4);
    sub_4BEBD0(fd, &radius_y_38, 4);
    sub_4BEBD0(fd, &height_3c, 4);
    sub_4BEBD0(fd, &s3_2, 2);
    sub_4BEBD0(fd, &s3_3, 2);
    sub_4BEBD0(fd, &dead_unit_id_50, 2);
    sub_4BEBD0(fd, &sort_number_52, 1);
    sub_4BEBD0(fd, &can_be_built_on_53, 1);
    sub_4BEBD0(fd, &icon_id_54, 2);
    sub_4BEBD0(fd, &hide_in_editor_56, 1);
    sub_4BEBD0(fd, &portrait_58, 2);
    sub_4BEBD0(fd, &enabled_5a, 1);
    sub_4BEBD0(fd, &disabled_5b, 1);
    sub_4BEBD0(fd, &border_terrain_a_5C, 2);
    sub_4BEBD0(fd, &border_terrain_b_5E, 2);
    sub_4BEBD0(fd, &foundation_a_60, 2);
    sub_4BEBD0(fd, &foundation_b_62, 2);
    sub_4BEBD0(fd, &alt_radius_x_64, 4);
    sub_4BEBD0(fd, &alt_radius_y_68, 4);
    sub_4BEBD0(fd, &terrain_mode_6C, 1);
    sub_4BEBD0(fd, &fog_visibility_6d, 1);
    sub_4BEBD0(fd, &terrain_table_6E, 2);
    sub_4BEBD0(fd, &fly_mode_70, 1);
    sub_4BEBD0(fd, &resource_capacity_84, 2);
    sub_4BEBD0(fd, &resource_decay_88, 4);
    sub_4BEBD0(fd, &blast_level_93, 1);
    sub_4BEBD0(fd, &combat_level_94, 1);
    sub_4BEBD0(fd, &interaction_mode_95, 1);
    sub_4BEBD0(fd, &minimap_mode_96, 1);
    sub_4BEBD0(fd, &interface_kind_97, 1);
    sub_4BEBD0(fd, &multiple_attribute_mode_8c, 4);
    sub_4BEBD0(fd, &minimap_color_98, 1);
    sub_4BEBD0(fd, &lang_help_a4, 4);
    sub_4BEBD0(fd, &lang_hotkey_text_a8, 4);
    sub_4BEBD0(fd, &hotkey_ac, 4);
    sub_4BEBD0(fd, &recyclable_b0, 1);
    sub_4BEBD0(fd, &auto_gather_b1, 1);
    sub_4BEBD0(fd, &doppelganger_b2, 1);
    sub_4BEBD0(fd, &gather_group_b3, 1);
    sub_4BEBD0(fd, &occlusion_mode_a0, 1);
    sub_4BEBD0(fd, &obstruction_type_a1, 1);
    sub_4BEBD0(fd, &obstruction_class_a2, 1);
    sub_4BEBD0(fd, &selection_effect_b4, 1);
    sub_4BEBD0(fd, &editor_color_b5, 1);
    sub_4BEBD0(fd, &outline_x_b8, 4);
    sub_4BEBD0(fd, &outline_y_bc, 4);
    sub_4BEBD0(fd, &outline_z_c0, 4);
    for (i = 0; i < 3; i++) {
        sub_4BEBD0(fd, &resource_type_72[i], 2);
        sub_4BEBD0(fd, &resource_amount_78[i], 4);
        sub_4BEBD0(fd, &resource_mode_90[i], 1);
    }
    sub_4BEBD0(fd, &damage_graphic_count_9b, 1);
    if (damage_graphic_count_9b > 0) {
        for (i = 0; i < damage_graphic_count_9b; i++) {
            if (damage_graphics_9c[i].graphic_00)
                sub_4BEBD0(fd, &((S479B10Gfx*)(void*)damage_graphics_9c[i].graphic_00)->id, 2);
            else {
                short e = -1;
                sub_4BEBD0(fd, &e, 2);
            }
            sub_4BEBD0(fd, &damage_graphics_9c[i].damage_percent_04, 2);
            sub_4BEBD0(fd, &damage_graphics_9c[i].apply_mode_05, 1);
        }
    }
    sub_4BEBD0(fd, &s3_0, 2);
    sub_4BEBD0(fd, &s3_1, 2);
    sub_4BEBD0(fd, &attack_reaction_99, 1);
    sub_4BEBD0(fd, &convert_terrain_9a, 1);
    if (len8)
        sub_4BEBD0(fd, (char*)(void*)name_08, len8);
    sub_4BEBD0(fd, &copy_id_12, 2);
    sub_4BEBD0(fd, &base_id_14, 2);
}
#pragma function(strlen)
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR
#pragma intrinsic(strlen)

// WIP: structure matches; register allocation differs (orig keeps this in ebx /
// tx0 in edi / xa,xb in ebp,ebx at entry, we pick ebp/ebx/stack), and the master
// height in section 4 is x87-resident in orig but spilled in ours.
// WIP: 214 instructions differ (was 342; permute: decl reorders w/h/ty0/top/y1, inline temp ta, swapped xa/xb/ya/yb stores, comm swaps, paren removes/restores, split reassigned t into t_s1, swapped mry/mh decls; cleaned blank line, dead t_s1 restore, tx0 paren; kept t_s1 init and mh paren for gain). Left: register/scheduling differences.
WIP_FUNC(0x47A080)
char RGE_Master_Moving_Object::CheckPlacement_47A080(S47A080Player* player, float x, float y, int* out_id,
                                       char check_visible, char check_terrain, int unused6,
                                       char use_alt_radius, char ignore_height, char check_objects,
                                       S47A080Obj* skip, int unused11)
{
    float* tbl = ((float**)player->world_8C->tbl_60)[terrain_table_6E];
    S47A080Map* map = ((S47A080Map*)player->world_8C->map_34);
    float sx, sy;
    if (use_alt_radius) {
        sx = alt_radius_x_64;
        sy = alt_radius_y_68;
    } else {
        sx = radius_x_34;
        sy = radius_y_38;
    }
    float x0 = x - sx;
    float y0 = y - sy;
    float x1 = sx + x - 0.001f;
    int w, h;
    float y1 = sy + y - 0.001f;
    if (x0 < 0.0f || (w = map->width_08) <= x1 || y0 < 0.0f || (h = map->height_0C) <= y1)
        return 7;

    short tx0 = (short)x0;
    short ty0 = (short)y0;
    short tx1 = (short)x1;
    short ty1 = (short)y1;

    short xa, xb, ya, yb;
    if (foundation_a_60 < 0 && foundation_b_62 < 0) {
        xa = tx0;
        yb = ty1;
        ya = ty0;
        xb = tx1;
    } else {
        ya = (short)y;
        xa = (short)x;
        short t = map->rows_8E8C[ya][xa].terrain_05;
        if (t != foundation_a_60 && t != foundation_b_62)
            return 1;
        yb = ya;
        xb = xa;
    }

    char found_a = 0;
    char found_b = 0;
    short ba = border_terrain_a_5C;
    if (ba >= 0 || border_terrain_b_5E >= 0) {
        short top = ya - 1;
        short left = xa - 1;
        short i;
        if (top >= 0 && xa <= xb) {
            for (i = xa; i <= xb; i++) {
                short t = map->rows_8E8C[top][i].terrain_05;
                if (t == ba)
                    found_a = 1;
                if (border_terrain_b_5E == t)
                    found_b = 1;
            }
        }
        short right = xb + 1;
        if (right < w && ya <= yb) {
            for (i = ya; i <= yb; i++) {
                short t = map->rows_8E8C[i][right].terrain_05;
                if (t == ba)
                    found_a = 1;
                if (t == border_terrain_b_5E)
                    found_b = 1;
            }
        }
        short bottom = yb + 1;
        if (bottom < h && xb >= xa) {
            for (i = xb; i >= xa; i--) {
                short t = map->rows_8E8C[bottom][i].terrain_05;
                if (t == ba)
                    found_a = 1;
                if (t == border_terrain_b_5E)
                    found_b = 1;
            }
        }
        if (left >= 0 && yb >= ya) {
            for (i = yb; i >= ya; i--) {
                short t = map->rows_8E8C[i][left].terrain_05;
                if (t == ba)
                    found_a = 1;
                if (t == border_terrain_b_5E)
                    found_b = 1;
            }
        }
        if (!found_a && !found_b)
            return 1;
    }

    char visible = 0;
    short elev = map->rows_8E8C[ty1][tx0].elevation_06;
    short elev_lo = elev - 1;
    short elev_hi = elev + 1;
    short cx, cy;
    for (cx = tx0; cx <= tx1; cx++) {
        for (cy = ty0; cy <= ty1; cy++) {
            if (id_10 == 0x299 || id_10 == 0x29a) {
                if (cx - tx0 != cy - ty0)
                    continue;
            } else if (id_10 == 0x2a1 || id_10 == 0x2a2) {
                if (cy - ty0 != tx1 - cx)
                    continue;
            }
            if (tbl[map->rows_8E8C[cy][cx].terrain_05] <= 0.05f)
                return 2;
            if (check_visible) {
                if (g_game_6645c4->gameMode_1D8 == 7 ||
                    player->visible_88->Get_5DDB50(cx, cy))
                    visible = 1;
            }
            if (check_terrain) {
                short kind = map->rows_8E8C[cy][cx].kind_04;
                short el = map->rows_8E8C[cy][cx].elevation_06;
                switch (terrain_mode_6C) {
                case 3:
                    if (cx == tx0 || cy == ty1) {
                        if (el < elev_lo || el > elev_hi)
                            return 3;
                    }
                    break;
                case 2:
                    if (kind != 0)
                        return 3;
                    break;
                case 1:
                    if (kind != 0 && kind != 5 && kind != 7 && 6 != kind && kind != 8)
                        return 3;
                    break;
                }
            }
        }
    }
    if (check_visible == 1 && !visible)
        return 5;

    if (sx <= 0.0f && sy <= 0.0f)
        return 0;

    tx0 = (short)(x - 8.0f);
    ty0 = (short)(y - 8.0f);
    tx1 = (short)(x + 8.0f);
    ty1 = (short)(y + 8.0f);
    if (tx0 < 0)
        tx0 = 0;
    if (tx1 >= map->width_08)
        tx1 = map->width_08 - 1;
    if (ty0 < 0)
        ty0 = 0;
    if (ty1 >= map->height_0C)
        ty1 = map->height_0C - 1;
    if (id_10 == 0x3b)
        height_3c = 1.0f;
    if (check_objects && (ignore_height || height_3c > 0.0f)) {
        for (cy = ty0; cy <= ty1; cy++) {
            S47A080Tile* t = &map->rows_8E8C[cy][tx0];
            S47A080Tile* t_s1 = t;
            for (cx = tx0; cx <= tx1; cx++, t_s1++) {
                if (t_s1->obj_count_0D) {
                    for (int i = 0; i < t_s1->obj_count_0D; i++) {
                        S47A080Obj* o = t_s1->objs_14[i];
                        if (o == skip)
                            continue;
                        if (o->state_48 >= 7)
                            continue;
                        RGE_Master_Moving_Object* m = o->master_08;
                        if (1 == m->can_be_built_on_53)
                            continue;
                        float mrx = m->radius_x_34;
                        float mh = (m->height_3c);
                        float mry = m->radius_y_38;
                        if (0x3b == m->id_10 || cls_16 == 0xf && m->cls_16 == 0x31 ||
                            (mh == 0.0f && m->type_04 == 0x50 && m->id_10 != 0x32))
                            mh = 1.0f;
                        if (mrx <= 0.0f || mry <= 0.0f)
                            continue;
                        if (mh <= 0.0f)
                            continue;
                        if (height_3c <= 0.0f)
                            continue;
                        float dx = o->x_38 - x;
                        float dy = o->y_3C - y;
                        if (dy < 0.0f)
                            dy = -dy;
                        if (dx < 0.0f)
                            dx = -dx;
                        if (dx < mrx + sx && dy < mry + sy) {
                            if (out_id)
                                *out_id = o->id_04;
                            return 6;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

MATCH_FUNC(0x47A910)
void S47A910::M_47A910(unsigned char v)
{
    if (*(unsigned char*)((char*)this + 0x5b) == 0)
        *(unsigned char*)((char*)this + 0x5a) = v;
}

// 0x47A930 — clamp the passed x/y floats into the tile bounds derived from the
// arg's grid ints, then quantise them to tile centres when the radius is
// integral (the +0x34/+0x38 radii). Returns 1.
// q is loaded after the deltas: loaded before dy, arg's home is free for dy and the
// dy/bound_y slots swap. The integral-radius test is one expression; a separate
// `short r` local lets VC6 keep the radius on x87 across the ftol.
MATCH_FUNC(0x47A930)
char RGE_Master_Moving_Object::Snap_47A930(float* px, float* py, S47A930Arg* arg, char flag)
{
    float dx = *px - radius_x_34;
    float dy = *py - radius_y_38;
    float top_x = *px + radius_x_34;
    float top_y = radius_y_38 + *py;
    S47A930Grid* q = arg->grid_34;
    float bound_x = (float)q->f8 - g_62128c;
    float bound_y = (float)q->fc - g_62128c;
    if (dx < g_61c584) {
        float nd = -dx;
        top_x += nd;
        *px += nd;
    }
    if (dy < g_61c584) {
        float nd = -dy;
        top_y += nd;
        *py += nd;
    }
    if (top_x >= bound_x)
        *px += bound_x - top_x;
    if (top_y >= bound_y)
        *py += bound_y - top_y;
    if (flag) {
        if (radius_x_34 - (short)radius_x_34 == g_61c584) {
            short r2 = (short)*px;
            float v = (float)r2;
            if (*px - v > g_61c588)
                v += g_61c598;
            *px = v;
        } else {
            *px = (float)((short)*px) + g_61c588;
        }
        if (radius_y_38 - (short)radius_y_38 == g_61c584) {
            short r2 = (short)*py;
            float v = (float)r2;
            if (*py - v > g_61c588)
                v += g_61c598;
            *py = v;
        } else {
            *py = (float)((short)*py) + g_61c588;
        }
    }
    return 1;
}

MATCH_FUNC(0x47AAE0)
char RGE_Master_Moving_Object::Footprint_47AAE0(void* tbl, float x, float y, short* a, short* b, short* c,
                                  short* d, short* e, short* f, short* g, short* h)
{
    float fx = x - (short)x + radius_x_34;
    float fy = y - (short)y + radius_y_38;
    short w = ((S47AAE0Tbl*)tbl)->map_34->w_8eb4;
    short hh = ((S47AAE0Tbl*)tbl)->map_34->h_8eb2;
    *a = (short)((fy + fx) * w);
    *b = (short)((fy + 1.0 - fx) * hh);
    fx = fx - (radius_x_34 + radius_x_34);
    *c = (short)((fy + fx) * w);
    *d = (short)((fy + 1.0 - fx) * hh);
    float y2 = fy - (radius_y_38 + radius_y_38);
    *e = (short)((y2 + fx) * w);
    *f = (short)((y2 + 1.0 - fx) * hh);
    fx += radius_x_34 + radius_x_34;
    *g = (short)((y2 + fx) * w);
    *h = (short)((y2 + 1.0 - fx) * hh);
    return 1;
}

// WIP: frame-slot assignment only (348 bytes either way). The original keeps w
// (+0xB8) at [ebp-0xC] and reuses it for -w, h at [-8], -h in the saved-this
// slot, and puts y0 in the dead `outline` home; with w/h/-h computed lazily
// ours gets a 0xC frame and parks w in a param home, and with eager nh/nw
// (below) the frame is right but w lands in `pal`'s home and -w gets its own
// slot (29 lines). Tried declaration orders (8), field reads vs locals,
// -h/-w locals at 5 positions, int sy local, map load order; permute.py: none.
// W8-6: inline -h/-w args (CSE temps): instruction shape exact, frame 0xC (42).
// WIP: 20 instructions differ (was 22; permute: moved nw = -w after the first ToScreen call). Left: frame-slot assignment (w/h/-h homes) and lazy nh/nw register/slot choices.
WIP_FUNC(0x47AC40)
void RGE_Master_Moving_Object::Outline_47AC40(void* area, short sx, short sy, void* pal, int frame, int a6,
                                int outline, unsigned char color)
{
    if (!standing_graphic_18)
        return;
    ((T47AC40Shape*)(void*)standing_graphic_18)->Draw_525D20(frame, a6, sx, sy, sx, sy, pal, area, 10);
    if (!outline)
        return;
    short x0, y0, x1, y1, x2, y2, x3, y3;
    T47AC40Map* map = ((T47AC40Map*)g_game_6645c4->world_41C->map_34);
    float w = outline_x_b8;
    float h = outline_y_bc;
    float nh = -h;
    map->ToScreen_482270(&x0, &y0, w, nh, 0.0f, sx, sy);
    float nw = -w;
    map->ToScreen_482270(&x1, &y1, w, h, 0.0f, sx, sy);
    map->ToScreen_482270(&x2, &y2, nw, h, 0.0f, sx, sy);
    map->ToScreen_482270(&x3, &y3, nw, nh, 0.0f, sx, sy);
    g_7407b0->Add_5DC8F0(1, sy, x0, y0, x1, y1, x2, y2, x3, y3, 0xb, color, g_7407a8);
}

MATCH_FUNC(0x47ADA0)
int S47GetBulk::Get_47ADA0()
{
    return *(int*)((char*)this + 0xa8);
}

MATCH_FUNC(0x47ADB0)
int RGE_Master_Moving_Object::Damage_47ADB0(S47ADB0Arg* arg)
{
    float total = g_61c584;
    int count = arg->field_128;
    int* values = arg->field_12C;
    if (values && count > 0) {
        int* q = (int*)((char*)values + 2);
        do {
            int v = *(short*)q;
            float f = (float)v;
            if (f > g_61c690)
                total += f;
            q = (int*)((char*)q + 4);
        } while (--count);
    }
    if (total < g_61c948)
        total = g_61c598;
    return (int)total;
}

#if (defined(MATCHED_NATIVE))
#define FreeLibrary_61C1A0 g_61c1a0
#endif
#if !(defined(MATCHED_NATIVE))
#define FreeLibrary_61C1A0 FreeLibrary
#endif
MATCH_FUNC(0x47AE20)
#pragma intrinsic(strcpy)
extern "C" void* cv_boot_info = 0;
int __stdcall sub_47AE20(int hInstance, int hPrevInstance, char* lpCmdLine, int nCmdShow)
{
    int result;
    char* buf;
    char info[0x1980];
    char caption[0x100];
    char text[0x100];
#ifdef MATCHED_NATIVE
    cv_boot_info = info;
#endif

    g_61c3d8(1);
    sub_5FCA3B(g_61c3c8());
    buf = (char*)sub_5F8F60(sub_5FCA45() % 0x1000);

    if (!sub_47B620(g_str_language_dll_64D58C))
    {
        if (buf != 0)
            Free_5F90B0(buf);
        return 0;
    }

    strcpy(info, g_str_age_of_empires_ii_65305C);  // Age of Empires II
    strcpy(info + 0x65, g_str_00_14_14_0914_65304C);  // version
    sub_5FCE14(info + 0x7a, g_str_s_64D2B8, info);  // %s

    strcpy(info + 0xf3, g_str_tr_wrld_txt_653040);   // tr_wrld.txt
    strcpy(info + 0x1f8, g_str_data_empires2_dat_65302C);  // dataempires2.dat
    strcpy(info + 0x418, g_str_software_microsoft_microsoft_652FF4);  // registry root
    strcpy(info + 0x518, lpCmdLine);              // command line
    strcpy(info + 0x61c, g_str_appicon_652FEC);  // AppIcon
    strcpy(info + 0x645, g_str_empty_662BE0);  // ""
    strcpy(info + 0x66e, g_str_palette_652FE4);  // palette
    strcpy(info + 0x773, g_str_mcursors_652FD8);  // mcursors
    strcpy(info + 0x2fd, g_str_aoe2_652FD0);  // AOE2

    *(int*)(info + 0x404) = 0;
    *(int*)(info + 0x408) = 1;
    *(int*)(info + 0x40c) = 3;
    *(int*)(info + 0x410) = hInstance;
    *(int*)(info + 0x414) = hPrevInstance;
    *(int*)(info + 0x618) = nCmdShow;
    *(int*)(info + 0x8cc) = 0x54;
    *(int*)(info + 0x8d4) = 0x54;
    *(int*)(info + 0x8e4) = 0x320;
    *(int*)(info + 0x8e8) = 0x258;
    *(int*)(info + 0x8f4) = 0x320;
    *(int*)(info + 0x8fc) = 0x258;
    *(int*)(info + 0x8ec) = 0x320;
    *(int*)(info + 0x8f0) = 0x258;
    *(int*)(info + 0x878) = 8;
    *(int*)(info + 0x87c) = 0;
    *(short*)(info + 0x880) = 9;
    *(short*)(info + 0x882) = 0xf;
    *(short*)(info + 0x884) = 0x63;
    *(int*)(info + 0x888) = 1;
    *(int*)(info + 0x88c) = 1;
    *(int*)(info + 0x890) = 0;
    *(int*)(info + 0x894) = 1;
    *(int*)(info + 0x898) = 1;
    *(int*)(info + 0x89c) = 1;
    *(int*)(info + 0x8a0) = 0;
    *(int*)(info + 0x8a4) = 1;
    *(int*)(info + 0x8a8) = 1;
    *(int*)(info + 0x8bc) = 1;
    *(int*)(info + 0x8c0) = 1;
    *(int*)(info + 0x8c8) = 3;
    *(float*)(info + 0x8d0) = 1.0f;
    *(float*)(info + 0x8d8) = 1.0f;
    *(float*)(info + 0x8dc) = 0.05f;
    *(short*)(info + 0x8e0) = 2;
    *(int*)(info + 0x8ac) = 0;
    *(int*)(info + 0x8b0) = 0;
    *(int*)(info + 0x8b4) = 0;
    *(int*)(info + 0x8b8) = 0;
    *(short*)(info + 0x8f8) = 3;
    *(int*)(info + 0x900) = g_621310;
    *(int*)(info + 0x904) = g_621314;
    *(int*)(info + 0x908) = g_621318;
    *(int*)(info + 0x90c) = g_62131c;
    *(int*)(info + 0x910) = g_621320;
    *(int*)(info + 0x914) = g_621324;
    *(int*)(info + 0x918) = g_621328;
    *(int*)(info + 0x91c) = g_62132c;
    *(int*)(info + 0x920) = g_621330;
    *(int*)(info + 0x924) = g_621334;
    *(int*)(info + 0x928) = g_621338;
    *(int*)(info + 0x92c) = g_62133c;

    strcpy(info + 0x930, g_str_data_652FC8);  // data
    strcpy(info + 0xf4e, g_str_sound_652FC0);  // sound
    strcpy(info + 0x1053, g_str_sound_terrain_652FB0); // soundterrain
    strcpy(info + 0x1158, g_str_sound_campaign_652FA0); // soundcampaign
    strcpy(info + 0x1362, g_str_sound_stream_652F90); // soundstream
    strcpy(info + 0x125d, g_str_sound_scenario_652F80); // soundscenario
    strcpy(info + 0xa35, g_str_empty_662BE0);  // ""
    strcpy(info + 0xb3a, g_str_savegame_652F74);  // savegame
    strcpy(info + 0xc3f, g_str_savegame_multi_652F64);  // savegamemulti
    strcpy(info + 0xd44, g_str_scenario_652F58);  // scenario
    strcpy(info + 0xe49, g_str_campaign_652F4C);  // campaign
    strcpy(info + 0x1467, g_str_data_652FC8); // data
    strcpy(info + 0x156c, g_str_ai_652F48); // ai
    strcpy(info + 0x1671, g_str_avi_652F40); // avi
    strcpy(info + 0x1776, g_str_taunt_652F38); // taunt
    strcpy(info + 0x187b, g_str_random_652F30); // random

    result = 0;

    TWinMainObj* obj;
    void* mem = sub_5F8F60(0x1c94);
    if (mem != 0)
        obj = ((TWinMainObj*)mem)->Init_5B0EC0(info, 1);
    else
        obj = 0;
    if (obj != 0)
    {
        int r18 = obj->Vt_18();
        if (r18 == 0)
        {
            result = obj->Vt_04();
            obj->Vt_18();
            obj->Vt_00(1);
        }
        else if (r18 != 4)
        {
            obj->Vt_24(0x7d1, caption, 0x100);
            obj->Vt_28(1, r18, 0, text, 0x100);
            obj->Vt_00(1);
            g_61c37c(0, text, caption, 0x10);
        }
    }

    sub_473BF0();
    if (buf != 0)
        Free_5F90B0(buf);
    g_61c3c4(1);
    return result;
}
#pragma function(strcpy)
#undef FreeLibrary_61C1A0
#pragma intrinsic(strcpy)

#if (defined(MATCHED_NATIVE))
#define FreeLibrary_61C1A0 g_61c1a0
#endif
#if !(defined(MATCHED_NATIVE))
#define FreeLibrary_61C1A0 FreeLibrary
#endif
MATCH_FUNC(0x47B620)
int __cdecl sub_47B620(char* a1)
{
    char block[0x104];
    char lang[0x104];

    TLoadLibrary loadlib = g_61c110;

    int module = loadlib(g_str_ebueula_dll_6530B4);
    if (module == 0)
        return 0;

    TExport fn = g_61c0d8(module, g_str_ebueula_6530AC);
    if (fn == 0)
    {
        FreeLibrary_61C1A0(module);
        return 0;
    }

    int lang_module = loadlib(a1);
    if (lang_module == 0)
    {
        FreeLibrary_61C1A0(module);
        return 0;
    }

    Hook_473AE0(lang_module, 0x3ef, lang, 0x104);
    Hook_473AE0(lang_module, 0x3f0, block, 0x104);

    int result;
    int r = sub_5FDCD4(block, 0, 0x100);
    if (r == -1)
    {
        result = fn((int)g_str_software_microsoft_microsoft_653070, lang, 0, 1);
    }
    else
    {
        sub_5FDA2B(r);
        result = fn((int)g_str_software_microsoft_microsoft_653070, lang, block, 1);
    }

    FreeLibrary_61C1A0(module);
    FreeLibrary_61C1A0(lang_module);
    return result;
}
#undef FreeLibrary_61C1A0
