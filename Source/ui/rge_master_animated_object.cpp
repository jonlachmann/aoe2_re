// rge_master_animated_object.cpp: TU095 of the original link order (0x474790-0x474D10), medium confidence; name: inferred: core vt:0x620D6C RGE_Master_Animated_Object.
// Classes: vt:0x620D6C nv:0x473C10; RGE_Master_Animated_Object
// Assembled by Scripts/tu_move.py from Source/app/C_vt61CE24.cpp, Source/app/C_vt61DA40.cpp, Source/ui/C_cluster_473C10.cpp, Source/ui/C_vt620C7C.cpp; functions in address order (docs/source_layout.md).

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

// ---- from Source/app/C_vt61CE24.cpp
#include "sim/C_vt62983C.hpp"
#include "app/C_vt61D4E8.hpp"
#include "sim/C_vt629C5C.hpp"
#include "sim/C_vt629B74.hpp"
#include "app/C_vt61D4A0.hpp"
#include "app/C_vt61D460.hpp"
#include "app/C_vt61D384.hpp"
#include "sim/C_vt627D4C.hpp"
#include "app/C_vt61D704.hpp"
#include "app/C_vt61D6C8.hpp"
#include "app/C_vt61CE24.hpp"
#include "globals.hpp"

extern float g_61c598;
extern float g_61c5a8;
extern float g_61c584;
extern float g_61C584;

#include "app/S40GetBulk.hpp"
#include "app/S40SetBulk.hpp"

#include "app/S410840.hpp"

// 0x4107F0 / 0x411980 / 0x4119E0 — AI module ctors: base 0x411450 with the
// module's name string and id (0x3ED / 0x3F0 / 0x3F1), then the derived vtable.
#include "app/C_vt61D604.hpp"
#include "matched_mem.h"
// (ctors declared in app/C_vt61D4E8.hpp, C_vt61D6C8.hpp, C_vt61D704.hpp)

// 0x4119D0 — install the vtable at 0x61D6C8 and forward to 0x4114F0.

// 0x411A30 — install the vtable at 0x61D704 and forward to 0x4114F0.

// 0x4089C0 — boolean test on the helper result through the pointer at +0x130.
#include "app/T4060A0.hpp"

#include "app/C_vt61D604.hpp"

#include "app/C_vt61D6C8.hpp"

#include "app/C_vt61D704.hpp"

// 0x408C20 — one-argument call on the field at +0x130, zero when null.
class Tc4060B0 {
public:
    int HasActionType_4060B0(int a1);
};

// 0x408830 — conditional call on the object referenced at +0x130.
class T405F00 {
public:
    void Prepend_405F00(int a1);     // unresolved callee at 0x405F00
};

// 0x408880 — conditional call on the object referenced at +0x130.
class T405F50 {
public:
    void Append_405F50(int a1);     // unresolved callee at 0x405F50
};

#ifndef MATCHED_NATIVE
// 0x407D50 — unit load ctor: base 0x48C0B0(fd, a2, 0), then the unit's own
// saved fields (0x407ED0) when a3 is set.
#include "app/T_407D50.hpp"
#endif

#ifndef MATCHED_NATIVE
// 0x407DC0 — unit destructor body: delete the +0x130 action list, then the
// base 0x48C1F0. Real C++ dtor (EH state 0), named by class suffix.
class L407DC0 {
public:
    virtual ~L407DC0();
};
class B407DC0 {
public:
    ~B407DC0();                   // 0x48C1F0
    virtual void V0();
};
class T_407DC0 : public B407DC0 {
public:
    ~T_407DC0();
    char pad_04[0x130 - 4];
    L407DC0* list_130;            // +0x130
};
#endif

// 0x408770 — vtable +0x30C: look up object type id in the unit's owner list
// (field_08 +0x474400); if the +0x130 list doesn't hold its class yet, add it
// and hand the new entry to slot +0x318.
class T408770Type {
public:
    char pad_00[6];
    short field_06;               // +0x06
};
class T408770Types {
public:
    T408770Type* Find_474400(short id);
};
class T408770List {
public:
    virtual void s00(); virtual void s04();
    virtual void* Add_08(T408770Type* t, int a, float b, float c, float d); // +0x08
    int Find_4060B0(int a1);
};

// 0x4087D0 — vtable +0x310: as 0x408770 but by type id (0x474430) and the
// id itself as the class key.
#include "ui/C_vt621200.hpp"   // folded: T48D580Type, T48CB20Proto, T48F990Master, T4087D0Types

// 0x408A00 — vtable +0x164: is the unit idle? With a resolved target (+0x78)
// its +0x33C must be -1; else the current action's state (+0x0C) is one of
// 0/1/2/3/13/14, or it is a targetless type 107 action at time -1.
struct T408A00Unit {
    char pad_00[0x33c];
    int field_33c;
};
#include "engine-late/C_vt62D238.hpp"   // folded: T408A00World, T48CC70World, T48D580Tab, T48DA30World, T48DC00World, T48E120World, T48E6A0World, T48E9F0World, T4926B0World
struct T408A00Owner {
    char pad_00[0x8c];
    RGE_Game_World* world_8c;
};
// 0x408A90 — vtable +0xD8: forward to slot +0x4C of the +0x130 list's current
// entry, zero when there is none.
class T408A90Entry {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void s10(); virtual void s11(); virtual void s12();
    virtual RGE_Static_Object* V4C();    // +0x4C (the action's target: RGE_Action::Target_409E20)
};
class T408A90List {
public:
    T408A90Entry* CurrentAction_406170();
};

// 0x408B90 — vtable +0x150: the current entry's +0x0C byte when the +0x130
// list has one, else 0.
struct T408B90Entry {
    char pad_00[0xc];
    unsigned char byte_0c;        // +0x0C
};

#ifndef MATCHED_NATIVE
// Actions queued by 0x408200 (both 0x44 bytes): 0x407460 move to an object,
// 0x4073F0 move to a point.
class N61CE24MoveObj {
public:
    N61CE24MoveObj(RGE_Action_Object* unit, RGE_Action_Object* target, int a3, int a4);
    char pad_00[0x44];
};
class N61CE24MovePt {
public:
    N61CE24MovePt(RGE_Action_Object* unit, float x, float y, float z, int a5, int a6);
    char pad_00[0x44];
};
#endif

// 0x408370 — vtable +0x308: order this unit at a target unit / point. Ask the
// unit type's task maker (+0xF8 slot +0x04) for a task; when it has none (or
// only type 7), try the owner's other unit types of the same class (+0x16,
// +0x04, +0x10C) and switch to the first giving a different task. Then
// retarget the current action, queue a new one for the task, or fall back to
// a plain move (0x408200) when the type has a range (+0xC4).
struct T408370Task { char pad_00[6]; short type_06; };
class T408370Master;
class T408370Maker {
public:
    virtual void s00();
    virtual T408370Task* Make_04(RGE_Action_Object* u, T408370Master* m, void* target,
                                 float x, float y, float z, int a6, int zero);
};
class T408370Master {
public:
    char pad_00[4];
    char b_04;                    // +0x04
    char pad_05[0x16 - 5];
    short id_16;                  // +0x16 class
    char pad_18[0xc4 - 0x18];
    float range_c4;               // +0xC4
    char pad_c8[0xf8 - 0xc8];
    T408370Maker* maker_f8;       // +0xF8
    char pad_fc[0x10c - 0xfc];
    char b_10c;                   // +0x10C
};
#include "ui/C_vt622368.hpp"   // folded: P6203EC, S537C90Owner, T4080A0Owner, T435170Owner, T53E9B0Player, T5415A0Player, T542B80Player, T5A9C40Plr, T5CE6E0Player, T5E9D50Player, TAchDrawPl, Own532F10, P54CDE0, T585C50Owner, T5B5CB0Player, T5BEC70Player, T5CA230Player, T408370Owner, P416100

struct T4080A0Diplo {
    char pad_00[0x70];
    float f70;                    // +0x70
};
struct T4080A0Task {
    char pad_00[6];
    short type_06;                // +0x06
    char pad_08[0x24 - 8];
    float f24;                    // +0x24
};

#ifndef MATCHED_NATIVE
// 0x407AA0 — unit constructor: base 0x48BF30(a1..a5, 0), vtable 0x61CE24,
// and with a6 != 0 the 0x407E80 setup (a1..a5). Real C++ ctor (EH state 0).
class B407AA0 {
public:
    B407AA0(int a1, int a2, int a3, int a4, int a5, int a6);   // 0x48BF30
    ~B407AA0();
    virtual void V0();
};
class T_407AA0 : public B407AA0 {
public:
    T_407AA0(int a1, int a2, int a3, int a4, int a5, int a6);
    int M_407E80(int a1, int a2, int a3, int a4, int a5);
};
#endif

// 0x48C330 — vtable +0x300: init (0x492210 reset, base init 0x41A210), then
// a random facing angle field_B8 for multi-facing graphics, wrapped to [0, 2pi].
// Matched with Scripts/permute (inlined temporary n; re-read
#include "sim/C_cluster_525610.hpp"   // folded: E5DFAttr10, T48C330Gfx, T48CE80Gfx, T52F850Target, T53ECA0Task
extern double g_621d30;
extern float g_62117c;

// 0x48C430 — vtable load slot (base load of the 0x48C860 save): reset via
// 0x492340, base load 0x41A280, +0x4E = 0x1E, the movement fields, the +0x108
// path chain (each node new'd and loaded through 0x4A6C90, linked in front),
// the +0x10C path and +0x110 mover (presence flags, version >= 10.1), the
// three vectors, +0x114, the +0xD8 record array (grown by 0x48E4F0) and the
// version-gated +0x118/+0x11C/+0x128 fields. Returns 0 when an allocation fails.
struct T48C860Vec {
    float x, y, z;
    T48C860Vec() : x(0), y(0), z(0) {}
};
class T48C860Path {
public:
    char pad_00[4];
    T48C860Path* next_04;         // +0x04
    char pad_08[0x34 - 8];
    T48C860Path();                // 0x4A6930
    void Load_4A6C90(int fd);
    void Save_4A6BF0(void* fd);
};
class T48C860Mover {
public:
    T48C860Vec vel;               // +0x00
    T48C860Vec acc;               // +0x0C
    T48C860Mover();               // 0x4A68A0
};

// 0x48CBC0 — facing delta in facing units: angle of (t - this) [or the given
// point] normalized into (-pi,pi] after subtracting the current facing +0xB8,
// scaled by the type's facing count (min 8) and 1/(2*pi).
extern float g_621404;
extern float g_621d4c;
extern float g_621d48;

// 0x48CC70 — vtable +0x2F0: turn toward a unit / point. True when already
// facing it (delta within [c5a4, c588]). With no turn rate (type +0xD0) snap
// to it; else turn one facing step per rate interval of world time.
// Remaining diff (x87 scheduling only): snap path, the original stores +0xB8
// after the < 0 compare (fcom; fst) with no fxch; step path, it computes the
// step once before the d < 0 branch (fsubr/fadd [+0xB8]) and hoists the
// fld +0xB8 shared by the wrap arms. Tried: a double step local, a float
// temp for the snap value, field = field + c / c + field forms.
// W6-3: `double d` fixes the snap-path fxch and the step block shape but turns
// every d compare into `fcom qword` (original: dword), so d is a float the
// original keeps on the x87 stack; (c / n) * d order, float-global compares
// and a double step local before the branch did not close it either.
// W8 (float d): (c/n)*d, a separate d2 for the second Diff, a ternary
// `angle = d < 0 ? angle - c/n : angle + c/n` keep the fxch and the per-arm
// step; float/double step locals spill d to memory. Park.
struct T48CC70Gfx { char pad_00[0x60]; short field_60; };
struct T48CC70Type { char pad_00[0xd0]; float rate_d0; };
struct T48CC70Owner { char pad_00[0x8c]; RGE_Game_World* world_8c; };
extern float g_61c5a4;
extern float g_61e158;

// 0x48CE80 — vtable +0x2F4: derive the facing index from the facing angle
// field_B8 for the graphic's facing count (min 8); 0 without a graphic.
extern float g_620b10;

#define UNIT ((T48CF00Unit*)master_08)
#define OWNER ((T48CF00Owner*)owner_0c)

#undef UNIT
#undef OWNER

// 0x48D550 — after the update: mark this unit in the obstruction map
// (g_object_manager_66db74, matched as stdcall sub_49BCA0 in ui/C_cluster_49B030.cpp) with 0x10 while
// it is moving (+0x28C), else 0. Two call sites, as in the original.
#ifndef MATCHED_NATIVE
class T48D550Map {
public:
    int Mark_49BCA0(RGE_Action_Object* u, char v);
    int Color_49C070(void* p);                          // 0x48D580
    void Set_49C270(unsigned char a, int* b, int c);    // 0x48D580
    void Set_49C2F0(unsigned char on, float v);         // 0x48D580
    void Scan_49CF60(float x0, float y0, float x1, float y1, int flags, int* n,
                     void** hits, int max, int p9, int p10, int p11);
    char pad_00[8];
    int w_08;                     // +0x08 map width
    int h_0c;                     // +0x0C map height
    char pad_10[0x1c - 0x10];
    unsigned int** rows_1c;       // +0x1C per-tile visibility bits
    char pad_20[0x1b8 - 0x20];
    class T48D8D0Obst* obst_1b8;  // +0x1B8 (0x48D8D0)
};
extern T48D550Map* g_object_manager_66db74;

// 0x48D580 — vtable +0x134: can this unit stand at (x, y)? The tile must be
// on the map and visible to the owner; then scan the obstruction map with
// the unit's radius (type +0x34), ignoring the unit itself.
// Remaining diff: the original loads the colour index (type +0x6E) before the
// owner chain +0x0C->+0x8C->+0x60; ours loads the chain first. Tried: a local
// int/short index, *(i + tab), an inline Get(i) on the table holder, an inline
// index getter on the type.
// Sweep 2: caching the player (`pl`) gives the original's registers (index in
// edx, chain in eax; 28 -> 24 diff lines) but VC6 then interleaves the two
// load chains; idx-first locals, inline Get on the owner, idx[tab], byte-
// offset forms and a cached type local do not separate them.
// W8 sched.sh: table chain prio 72 > index chain 70 (one load longer), so any
// source shape with the same IL loads the chain first; inline TabAt(idx, owner)
// is worse. Recommend park.
struct T48D580Owner { char pad_00[0x8c]; RGE_Game_World* f8c; };
extern int g_66dfd4;
extern int g_66e3f4;
extern void* g_66e380[];

// 0x48D680 — vtable +0x130: 0x48D580 with a caller-supplied ignore list
// (ids, n), else just the unit's owner.
// Remaining diff: same as 0x48D580 (the original loads the colour index
// before the owner chain); the rest matches.
// W8: not retried (scheduler priority, see 0x48D580). Park with 0x48D580.
extern int g_66dfcc;
#endif

#ifndef MATCHED_NATIVE
#include "app/C_vt61CE24.hpp"   // folded: C_cluster_483790_Pt, P3_9710, Pt3_496480, S413Pt, S48BPt, S4A68C0Vec, TPt48DCD0, Vec532CD0, P43E7F0, T577F10Vec, T582250Pt, Three46, V3_531BF0
#include "ui/C_vt6213C0.hpp"   // folded: T48D4MapDims, T48E120Map, T4926B0Map
struct T48DC00Owner { char pad_00[0x8c]; RGE_Game_World* world_8c; };

// Point list (TPtList_4A6E60, 0x34 bytes) used as path output.
class T48D8D0Pts {
public:
    T48D8D0Pts(int id);           // 0x4A6E60
    ~T48D8D0Pts();                // 0x4A6ED0
    void Len_4A70C0();            // 0x4A70C0 computes +0x18
    Vector3 GetAt_4A6EE0(int i);
    char pad_00[0xc];
    int count_0c;                 // +0x0C
    char pad_10[0x18 - 0x10];
    float len_18;                 // +0x18
    char pad_1c[0x34 - 0x1c];
};
class T48D8D0Obst {
public:
    void Set_494A80(int a1, int* ids, int n, int c);
    int Find_496480(float x0, float y0, float r, float x1, float y1, int id, float a2, int c,
                    T48D8D0Pts* pts, int z0, int a10, int z1, int z2, int one);
};
#include "ui/C_vt622368.hpp"   // folded: T48D8D0Owner
extern int g_66dfc0;

class T48DA30Zone {
public:
    unsigned char Get_5EC090(int x, int y);
    int Check_5EC0B0(int x0, int y0, int x1, int y1, int a5, int a6);
};
class T48DA30Zones {
public:
    void Make_5EC5D0(void* p, int a2, int* out);
    T48DA30Zone* Get_5EC6E0(int id);
};
struct T48DA30Owner { char pad_00[0x8c]; RGE_Game_World* world_8c; };
struct T48DA30Out { int f0; int f4; };
class T4A83B0Finder {
public:
    unsigned char Find_4A83B0(int x0, int y0, int x1, int y1, RGE_Action_Object* u, int a6, int a7,
                              int a8, int a9, int a10, void* pts, int a12);
    void CopyIds_4A9A00(void* out);
};
extern T4A83B0Finder g_66FA50;

extern int g_73e28c;
extern int g_73e290;
extern int g_73e294;

#endif

// 0x48E120 — vtable +0x1DC: first tile on the line whose terrain is a4 or a5
// and (a6 == 1) is standable -> out, 1; else 0.
#include "ui/C_vt6213C0.hpp"   // folded: T48D4MapDims, T48E120Map, T4926B0Map
struct T48E120Owner { char pad_00[0x8c]; RGE_Game_World* world_8c; };

// 0x48E6A0 / 0x48E710 — vtable +0x204/+0x200: distance from vec_E4 (or the
// given point) along the current path's point list (by id when not cached).
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"   // game world (g_game_6645c4 +0x41C)
#endif
#include "ui/C_cluster_4A6990.hpp"
class T48E6A0Pts {
public:
    float Dist_4A71D0(Vector3 p);
};
// 0x48E5C0 — vtable +0x1FC: copy the current path's point list into a new
// list; *out gets the last path node's +0x18 value.
#ifndef MATCHED_NATIVE
class T48E5C0Pts {
public:
    void Copy_4A72F0(T48D8D0Pts* dst);
};
#endif

// 0x48E9F0 — vtable +0x210: world time at the end of the path (sum over all
// path nodes' point coordinates, plus +0x114).
struct T48E9F0Node {
    char pad_00[4];
    T48E9F0Node* next_04;         // +0x04
    char pad_08[0x10 - 8];
    class T48E9F0Pts* pts_10;     // +0x10
    int id_14;                    // +0x14
};
class T48E9F0Pts {
public:
    char pad_00[0xc];
    int count_0c;                 // +0x0C
    Vector3 GetAt_4A6EE0(int i);
};
struct T48E9F0Owner { char pad_00[0x8c]; RGE_Game_World* world_8c; };

// 0x48EAE0 — vtable +0x304: build the movement path. Create (or reset) the
// path object at +0x108 and take a point list from the world pool. A pending
// computed path at +0x10C (state 2) is copied over (prefixed with the unit's
// position when it is far enough from the first point); otherwise the
// waypoints at +0xD8 are used, ending at (x, y, z) when a8 == -1.
// a6 / a7 == 1 set the list flags 0x6219A8 / 0x6219AC, else clear them.
// Remaining diff: x87 CSE of d.z in both 2D-distance tests (original loads z
// once and reuses it: fld z; ... fld st(1); fmul st(2) / fld st(0); fmulp),
// plus edx/ecx swaps in the second GetAt call and the flag updates. Tried: a
// float dz local, field = g | field forms, volatile flags.
#ifndef MATCHED_NATIVE
#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4
#include "engine-late/C_vt62D238.hpp"   // game world (g_game_6645c4 +0x41C)
struct T48EAE0Flags {
    unsigned int v;
    void Clr(unsigned int m) { v &= ~m; }
    void Set(unsigned int m) { v |= m; }
};
class T48EAE0Pts {                // point list (TPtList_4A6E60)
public:
    T48EAE0Pts(int id);           // 0x4A6E60
    ~T48EAE0Pts();                // 0x4A6ED0
    char pad_00[0xc];
    int count_0c;                 // +0x0C
    int cap_10;                   // +0x10
    Vector3* data_14;             // +0x14
    float length_18;              // +0x18
    unsigned int time_1c;         // +0x1C
    T48EAE0Flags flags_20;        // +0x20
    char pad_24[0x2c - 0x24];
    int f2c;                      // +0x2C
    int f30;                      // +0x30
    Vector3 GetAt_4A6EE0(int i);
    int PushFront_4A6F50(const Vector3& p);
    int Append_4A6FF0(const Vector3& p);
    void SetIndex_4A7270(int a, int b);
    void ComputeLength_4A70C0();
    int M_4A7140(int a1, int a2);
    int FindIndex_4A7240(int id);
};
class T48EAE0Path {               // 0x34 bytes
public:
    T48EAE0Path();                // 0x4A6930
    char pad_00[4];
    int f04;                      // +0x04
    int f08;                      // +0x08
    int mode_0c;                  // +0x0C
    T48EAE0Pts* pts_10;           // +0x10
    char pad_14[4];
    int f18;                      // +0x18
    int state_1c;                 // +0x1C
    int f20;                      // +0x20
    int f24;                      // +0x24
    char pad_28[0x34 - 0x28];
    void Reset_4A6990();
    void Set_4A6AC0(T48EAE0Pts* p, int a5, int a1);
    void Set_4A6B10(T48EAE0Pts* p);
    void M_4A6B50(int a, int b);
};
extern unsigned int g_6219a8;
extern unsigned int g_6219ac;
#endif
// x87 shape: `double dz` keeps d.z on the stack for the first length, an
// inline Z() accessor called twice gives the second square from the stack,
// and the GetAt index in a named local fixes the scratch-register rotation.
static inline float Z_48EAE0(const Vector3& v) { return v.z; }

// 0x48F230..0x48F3C0 — vtable +0x260..+0x26C: get/set the position and
// velocity of the +0x110 movement record (allocated on the first non-zero).
class T48F490Path {
public:
    float f[6];
    T48F490Path();                // 0x4A68A0
};

#ifndef MATCHED_NATIVE
// 0x48F990 — follow the movement path (+0x108, a chain of C_cluster_4A6990
// segments over world point lists); reached through the slot +0x2A4 jmp at
// 0x48F980. Count down the wait time (+0x28), measure the target (+0x24, a
// class-0x27 target also through its two 0x2E4 sub-objects) or the path end,
// advance the step index past reached or off-map points, pop finished
// segments (+0x08 link kind 1..3), re-plan a blocked leg (state 2: quadtree
// 0x483F00, fine obstruction path 0x4A7720, tile search 0x4A83B0) into a new
// segment chained in front, then steer toward the current point: scan for
// blockers (lower-id units get a 0.5 wait, blockers go to the 0x66DBC0 list),
// turn and pick the speed. 0 = moving, 1 = stopped/failed, 2 = arrived.
// Original quirks kept: the re-plan step after the 2nd quadtree search clears
// the new list and smooths it (the 0x483F00 result list is unused), the
// second bounds test reads collision z (+0x3C), and the failure path computes
// two distances it never uses.
// WIP (7184 vs 7189 bytes, ~1150 diff lines): logic, callees and block layout
// match; the rest is register allocation and the frame layout that follows
// from it. The original keeps `planned` in ebx through the whole state-2
// block (target, np, both quadtree pointers and the second FindPath result
// live in their stack homes); ours spills planned (its main web, prio 76 in
// ralog, loses ebx to the np split piece, quad, res and target pieces), and in
// the first target loop the original gives i ebx and splits target, ours the
// reverse. Frame 0x334 vs 0x344: our legDist vector d shares fwd's slot and
// one dword slot fewer. Small open items: the original rematerialises n-1
// (`lea ecx,[ebx-1]` ... `dec ebx`) at the two last-point distances where we
// CSE it; the l2 > l0 compare loads `fld st0; fld [cse]; fxch` (ours
// `fld [cse]; fld st1`); the original reloads +0x108 before the link-kind test
// and the state for the state-2 test. Tried: function/loop-scope locals,
// declaration orders, switch vs if-chain, a shared loop counter, permute.py
// (12 rounds, no gain), per-function pragmas.
#include "engine-late/T5E5CF0Map.hpp"
struct T48F990Obj {               // object found by the obstruction scan
    char pad_00[4];
    int id_04;                    // +0x04
    RGE_Master_Static_Object* master_08;     // +0x08
};
struct T48F990Hit { char pad_00[8]; T48F990Obj* obj_08; };
class T48F990Quad {
public:
    unsigned char FindPath_483F00(T48EAE0Pts* path, float sx, float sy, float gx, float gy,
                                  float r1, float r2, int unused, int nblk, int* blk);
};
class T48F990Quads {
public:
    T48F990Quad* GetQuadtree_487370(RGE_Master_Static_Object* m);
};
#include "ui/C_vt622368.hpp"   // folded: O4090D0, Ow403250, P403490, S417A40Player, S418930Player, SPlayer98, T4355E0Owner, T435E30Owner, T4866B0Player, T531BF0Owner, T542E00Player, T54B2B0Player, T570150Owner, T586570Player, TCmdObjOwner, TPathOwner_4A83B0, U544EA0Player, Owner529B90, T435AD0Player, T48F990Player, TUGPlayer_488930, TActPlayer, P61C524
#include "types/gfx/C_cluster_46BE70.h"
class T48F990Finder {
public:
    unsigned char Find_4A83B0(int sx, int sy, int gx, int gy, RGE_Action_Object* u, float r, int target,
                              float* len, int a9, int a10, T48EAE0Pts* path, char a12);
};
extern T48F990Finder g_66fa50;
extern unsigned int g_6219b0;
extern int g_64d4dc;
extern int g_64d4e0;
extern int g_64d4e4;
extern float g_653268;
extern int g_66e3fc;
extern int g_66dfe4[128];
extern int g_66dbc0[256];
extern Vector3 g_66f630;
#define P48 ((C_cluster_4A6990*)path_108)
#define OW48 ((RGE_Game_World*)owner_0c->world_8c)
#define CLS48(o) (((RGE_Master_Static_Object*)(o)->master_08)->cls_16)
static inline RGE_Game_World* W48() { return g_game_6645c4->world_41C; }
struct V48F990 : Vector3 {
    V48F990() { x = 0.0f; y = 0.0f; z = 0.0f; }
};
#undef P48
#undef OW48
#undef CLS48
#endif

#ifndef MATCHED_NATIVE
// 0x4915B0 — push the candidate position *pos out of every unit found by the
// last obstruction scan (g_66e380[0..g_66e3f4)) along the line from the
// unit's position (+0xE4); returns the number of pushes (*pos updated when > 0).
struct T4915B0Node { char pad_00[4]; int id_04; };
struct T4915B0Hit { char pad_00[8]; T4915B0Node* node_08; };
#endif

// Unit type at [this+0x08]: slot +0x58 gives the turn rate.
class T491AA0Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
    virtual void s14(); virtual void s15();
    virtual float TurnRate();              // +0x58
};

// 0x491CA0 — vtable +0x2B8: movement record speed (+0x08) scaled by the unit
// type's slot +0x48 over slot +0x4C; 0 without a record.
class T491CA0Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual void s10(); virtual void s11();
    virtual float V48();          // +0x48
    virtual float V4C();          // +0x4C
};

// Unit type at [this+0x08]: slots +0x40/+0x44 give the min/max speed on a
// terrain id.
class T491CF0Unit {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s0a(); virtual void s0b();
    virtual void s0c(); virtual void s0d(); virtual void s0e(); virtual void s0f();
    virtual float MinSpeed(int terrain);   // +0x40
    virtual float MaxSpeed(int terrain);   // +0x44
};

// Distance from the unit to a point (0x52B510) and the map size behind the
// owner (+0x0C -> +0x8C world -> +0x34 map).
struct T4926B0Owner { char pad_00[0x8c]; RGE_Game_World* world_8c; };
class T4926B0Proto {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20();
    virtual char Blocked_24(int owner, float x, float y, float z, int a5, int a6, int a7,
                            int a8, int a9, int a10, RGE_Action_Object* u, int a12);
};

class S57SetBulk {
public:
    void SetInt_573F50(int v);
};

// 0x53CC50 — thiscall forwarder to 0x52AC50.
class T52AC50 {
public:
    void Other_52AC50(int a1);
};

class Td532eb0 {
public:
    void Other_532eb0();
};
#include "sim/C_vt627844.hpp"

// sub_5336C0 (VA 0x5336C0) - TRIBE_Combat_Object slot +0x24 update: class-specific
// resource gain/decay on field_44, the +0x19d sprite overlay toggle, then the
// base update 0x435AD0 and hp regeneration for ids 0x2b4/0x2b6.
// master (prototype) object
class T5336C0Master {
public:
    char pad_00[0x10];
    short field_10;               // +0x10 id
    char pad_12[0x16 - 0x12];
    short field_16;               // +0x16 class
    char pad_18[0x2a - 0x18];
    short field_2a;               // +0x2a max hp
    char pad_2c[0x1ac - 0x2c];
    int field_1ac;                // +0x1ac
    unsigned char field_1b0;      // +0x1b0
};
class T5336C0World {
public:
    char pad_00[0x18];
    short field_18;               // +0x18
    char pad_1a[0x44 - 0x1a];
    int* field_44;                // +0x44
    char pad_48[0xa8 - 0x48];
    float field_a8;               // +0xa8
};
class T5336C0Attr {
public:
    char pad_00[0x8c];
    float field_8c;               // +0x8c
    char pad_90[0xa8 - 0x90];
    float field_a8;               // +0xa8
    char pad_ac[0x104 - 0xac];
    float field_104;              // +0x104
    char pad_108[0x14c - 0x108];
    float field_14c;              // +0x14c
    char pad_150[0x180 - 0x150];
    float field_180;              // +0x180
};
class T5336C0Player {
public:
    char pad_00[0x8c];
    T5336C0World* field_8c;       // +0x8c
    char pad_90[0xa8 - 0x90];
    T5336C0Attr* field_a8;        // +0xa8
};
#include "app/C_vt61DDB0.hpp"   // folded: E5DFAttr18, Spr533A80, T5336C0Sprites
class T5336C0Check4175B0 { public: int Check_4175B0(); };
class T5336C0Check4060A0 { public: bool Check_4060A0(); };

class TRIBE_Combat_Object;
class T5336C0Vt {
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
    virtual void V330(float x, float y, float z, TRIBE_Combat_Object* o, int a, int b);  // +0x330
};

class Td55cd10 {
public:
    void Other_55cd10();
};

#include "sim/C_vt627094.hpp"

// sub_52AE00 (VA 0x52AE00) - member: when both +0x10 and +0x18 are set, calls
// virtual slot 4 of the +0x18 object with field_10 and returns its short; else 0.

// 0x53CBC0 — constructor of the 0x627D4C object: base 0x526890(a1..a5, 0),
// vtable 0x627D4C; a6 != 0 also runs the base init 0x526E10(a1..a5).
#ifndef MATCHED_NATIVE
class B53CBC0 {
public:
    B53CBC0(int a1, int a2, int a3, int a4, int a5, int a6);   // 0x526890
    ~B53CBC0();
    virtual void V0();
    void Init_526E10(int a1, int a2, int a3, int a4, int a5);
};
class T_53CBC0 : public B53CBC0 {
public:
    T_53CBC0(int a1, int a2, int a3, int a4, int a5, int a6);
};
#endif

// 0x5274A0 — vtable +0x234: allocate a growable pointer list (8, step 8).
class T5274A0List {               // 0x14 bytes
public:
    T5274A0List(int n, int grow); // 0x49AD80
    void** items_00;
    int count_04;
    int cap_08;
    int grow_0c;
    char flag_10;
};

#undef UNIT
#undef OWNER
#undef P48
#undef OW48
#undef CLS48

// ---- from Source/app/C_vt61DA40.cpp
#include "app/C_vt61CE24.hpp"
#include "app/C_vt61DA40.hpp"

extern float g_61dd2c;

#ifndef MATCHED_NATIVE
// 0x419FA0 — constructor: base 0x526890(a1..a5, 0), then this class's vtable
// (0x61DA40); a6 != 0 also runs the 0x41A210 setup with a1..a5. A real C++
// ctor (EH state 0 after the base); the base dtor is non-virtual so no
// deleting-dtor COMDAT shares the _419FA0 suffix.
class B419FA0 {
public:
    B419FA0(int a1, int a2, int a3, int a4, int a5, int a6);   // 0x526890
    ~B419FA0();
    virtual void V0();
};
class T_419FA0 : public B419FA0 {
public:
    T_419FA0(int a1, int a2, int a3, int a4, int a5, int a6);
    void Init_41A210(int a1, int a2, int a3, int a4, int a5);
};
#endif

#ifndef MATCHED_NATIVE
// 0x41A160 — load constructor: base 0x526920(fd, a2, 0), then this class's
// vtable (0x61DA40); a3 != 0 also runs the 0x41A280 load.
#include "app/T_41A160.hpp"
#endif

// 0x41A210 — slot +0x2E8 init: base init 0x526E10, object kind 0x14, then
// create the sprite (slot +0x238) and reset the graphic (slot +0x40) when
// there is none yet. View with the two dispatched slots.
#define V41A210_S8(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); \
    virtual void p##3(); virtual void p##4(); virtual void p##5(); virtual void p##6(); \
    virtual void p##7();
#include "app/C_vt61DA40.hpp"   // folded: C_vt61DA40_InitUnit
#include "sim/C_vt627094.hpp"   // folded: C_vt61DA40_Init
#undef V41A210_S8

// 0x41A2C0 — slot +0x24 update override: base update 0x529640, then the
// state 3/4 transitions and the random retarget between owner ids +0x18/+0x1C.
// Helper view of the object with its vtable (the RGE_Animated_Object shape has none).
class C_vt61DA40_UpdTgt {
public:
    virtual void V_00(); virtual void V_04();
    virtual void Set_08(float a, float b);
    virtual void V_0C(); virtual void V_10(); virtual void V_14();
    virtual unsigned char Test_18(int id);
    virtual void V_1C(); virtual void V_20(); virtual void V_24();
    virtual unsigned char Test_28(int id);
};
struct C_vt61DA40_UpdOwner {
    char pad_00[0x18];
    int id_18;
    int id_1c;
    int field_20;
};
struct C_vt61DA40_UpdInner { char pad_00[0xa8]; float field_a8; };   // +0xA8 passed as dt to slot +0x08 (0x41A890 Update(float dt, float speed))
struct C_vt61DA40_UpdOuter { char pad_00[0x8c]; C_vt61DA40_UpdInner* field_8c; };

class C_vt61DA40_Upd {
public:
    virtual void V_00(); virtual void V_04(); virtual void V_08(); virtual void V_0C();
    virtual void V_10(); virtual void V_14(); virtual void V_18(); virtual void V_1C();
    virtual void V_20(); virtual void V_24(); virtual void V_28(); virtual void V_2C();
    virtual void V_30(); virtual void V_34(); virtual void V_38(); virtual void V_3C();
    virtual void Target_40(int id);
    virtual void V_44(); virtual void V_48(); virtual void V_4C(); virtual void V_50();
    virtual void V_54(); virtual void V_58(); virtual void V_5C(); virtual void V_60();
    virtual void SetState_64(int s);
};

#ifndef MATCHED_NATIVE   // calls out; keeps the TU probe-linkable
#include "app/C_cluster_41A150.hpp"
#endif

#undef V41A210_S8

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

// 0x49ADC0 — pass the dword at +0 to the CRT-backed helper.
extern void __cdecl sub_5F90B0(void* p);

// 0x4778B0 — install the vtable at 0x621110 and forward to 0x474AB0.

// 0x476F60 — install the vtable at 0x621028 then forward.
extern char g_vt_621028;

#include "ui/C_vt620C7C_views.hpp"   // forwarder views shared with host/matched_pe_aliases.cpp

#include "ui/C_vt621028.hpp"

extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);

// 0x4771A0 — type-50 write 0x476350, then the byte at +0x16d.

// 0x477C60 — helper call then three-argument call on the subobject at +0xd0.

// 0x4745D0 — helper then two subobject appends at +0x100 and +0x104.
class Sc4745D0 {
public:
    void M_4745D0(int a1);
};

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

// 0x474AB0 — install the vtable at 0x620D6C and forward to 0x4791D0.
extern void sub_4791D0();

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
// 0x474790 — type-20 copy ctor (vtable 0x620D6C).
MATCH_FUNC(0x474790)
TMasterCopy20_474790::TMasterCopy20_474790(void* src, int copy) : TMasterCopyBase10(src)
{
    *(int*)this = 0x620d6c;
    if (copy)
        ((RGE_Master_Animated_Object*)this)->Copy_4749B0((RGE_Master_Animated_Object*)src);
}
#endif
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

MATCH_FUNC(0x4747F0)
float RGE_Action_Object::Get_4747F0(int unused)
{
    (void)unused;
    return g_61c584;
}

MATCH_FUNC(0x474800)
float RGE_Action_Object::Get_474800()
{
    return g_61c584;
}

MATCH_FUNC(0x474810)
float RGE_Animated_Object::Get_474810()
{
    return g_61dd2c;
}

MATCH_FUNC(0x474820)
RGE_Master_Animated_Object* RGE_Master_Animated_Object::D_474820(int flags)
{
    (this)->Dtor_474AB0();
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
// 0x474840 — type-20 load ctor (vtable 0x620D6C).
MATCH_FUNC(0x474840)
TMasterLoad20_474840::TMasterLoad20_474840(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load)
    : TMasterLoadBase10(fd, tbl2, tbl3)
{
    *(int*)this = 0x620d6c;
    if (load)
        ((RGE_Master_Animated_Object*)this)->Load_4749E0(fd, tbl2, tbl3);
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
// 0x4748B0 — type-20 text-read ctor (vtable 0x620D6C).
MATCH_FUNC(0x4748B0)
TMasterRead20_4748B0::TMasterRead20_4748B0(void* f, int a2, int a3, int a4, int rd)
    : TMasterReadBase10(f, a2, a3, a4)
{
    *(int*)this = 0x620d6c;
    if (rd)
        ((RGE_Master_Animated_Object*)this)->Read_474A20(f, a2, a3, a4);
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
// 0x474930 — type-20 table-load ctor (vtable 0x620D6C).
MATCH_FUNC(0x474930)
TMasterTbl20_474930::TMasterTbl20_474930(int fd, void** tbl, int a3, int a4, int ld)
    : TMasterTblBase10(fd, tbl, a3, a4)
{
    *(int*)this = 0x620d6c;
    if (ld)
        ((RGE_Master_Animated_Object*)this)->Load_474A70(fd, tbl, a3, a4);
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
// 0x4749B0 — copy the type-20 record: base copy, then the float at +0xc4.
MATCH_FUNC(0x4749B0)
int RGE_Master_Animated_Object::Copy_4749B0(RGE_Master_Animated_Object* src)
{
    Copy_477EA0(src);
    type = 20;
    speed = src->speed;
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
// 0x4749E0 — load the type-20 record: base load, then the float at +0xc4.
MATCH_FUNC(0x4749E0)
int RGE_Master_Animated_Object::Load_4749E0(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3)
{
    Load_4781E0(fd, tbl2, tbl3);
    type = 20;
    sub_4BE980(fd, &speed, 4);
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
// 0x474A20 — text-read the type-20 record: base read, then the float at +0xc4.
MATCH_FUNC(0x474A20)
int RGE_Master_Animated_Object::Read_474A20(void* f, int a2, int a3, int a4)
{
    Read_4788C0(f, a2, a3, a4);
    type = 20;
    ((TMasterScanF1)sub_5FE1FC)(f, g_str_f_652DA8, &speed);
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
// 0x474A70 — table-load the type-20 record: base load, then the float at +0xc4.
MATCH_FUNC(0x474A70)
int RGE_Master_Animated_Object::Load_474A70(int fd, void** tbl, int a3, int a4)
{
    Load_478DD0(fd, tbl, a3, a4);
    type = 20;
    sub_4BE980(fd, &speed, 4);
    return 1;
}
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

MATCH_FUNC(0x474AB0)
void RGE_Master_Animated_Object::Dtor_474AB0()
{
    *(void**)this = (void*)0x620D6C;
    sub_4791D0();
}

MATCH_FUNC(0x474AC0)
void* RGE_Master_Animated_Object::Make_474AC0(S4778C0Arg* arg, int a2, int a3, int a4)
{
    if (recyclable_b0) {
        T4778C0Ret* r = (T4778C0Ret*)arg->pool_8c->GetFree_5EA880(type);
        if (r) {
            r->V_4(this, arg, a2, a3, a4);
            return r;
        }
    }
    return new SNew474AC0(this, arg, a2, a3, a4, 1);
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
// 0x474B90 — clone: new 0xC8-byte type-20 record copied from this.
MATCH_FUNC(0x474B90)
RGE_Master_Animated_Object* RGE_Master_Animated_Object::Clone_474B90()
{
#ifndef MATCHED_NATIVE
    return (RGE_Master_Animated_Object*)new TMasterCopy20_474790(this, 1);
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
// 0x474C00 — type-20 update-from: base update 0x479350, then the float at +0xc4.
MATCH_FUNC(0x474C00)
void RGE_Master_Animated_Object::Update_474C00(RGE_Master_Animated_Object* src)
{
    Update_479350(src);
    speed = src->speed;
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
// 0x474C20 — attribute set: 5 sets the float at +0xc4, else the base.
MATCH_FUNC(0x474C20)
void RGE_Master_Animated_Object::Set_474C20(float v, unsigned char attr)
{
    if (attr != 5) {
        Set_479760(v, attr);
        return;
    }
    speed = v;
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
// 0x474C50 — attribute add: 5 adds to the float at +0xc4, else the base.
MATCH_FUNC(0x474C50)
void RGE_Master_Animated_Object::Add_474C50(float v, unsigned char attr)
{
    if (attr != 5) {
        Add_479830(v, attr);
        return;
    }
    speed = v + speed;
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
// 0x474C80 — attribute multiply: 5 scales the float at +0xc4, else the base.
MATCH_FUNC(0x474C80)
void RGE_Master_Animated_Object::Mul_474C80(float v, unsigned char attr)
{
    if (attr != 5) {
        Mul_479910(v, attr);
        return;
    }
    speed = v * speed;
}
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

MATCH_FUNC(0x474CB0)
void Sb474CB0::M_474CB0(int a1)
{
    ((RGE_Master_Static_Object*)this)->Save_479A30(a1);
    sub_4BEBD0(a1, (char*)this + 0xc4, 4);
}

MATCH_FUNC(0x474CE0)
void Sb474CE0::M_474CE0(int a1)
{
    ((RGE_Master_Static_Object*)this)->SaveAll_479B10(a1);
    sub_4BEBD0(a1, (char*)this + 0xc4, 4);
}
