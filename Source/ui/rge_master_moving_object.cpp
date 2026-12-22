// rge_master_moving_object.cpp: TU099 of the original link order (0x477240-0x477DA0), medium confidence; name: inferred: core vt:0x621110 RGE_Master_Moving_Object.
// Classes: vt:0x621110 nv:0x473C10; RGE_Master_Moving_Object
// Assembled by Scripts/tu_move.py from Source/ui/C_cluster_473C10.cpp, Source/ui/C_vt620C7C.cpp, Source/ui/C_vt621110.cpp; functions in address order (docs/source_layout.md).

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
class TMasterCopy30_477240 : public TMasterCopyBase20 {
public:
    TMasterCopy30_477240(void* src, int copy);
};
class TMasterLoad30_4772F0 : public TMasterLoadBase20 {
public:
    TMasterLoad30_4772F0(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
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

// 0x479830 / 0x479910 — tech effect on a type attribute: add / multiply.
// attr 0 hp, 1 +0x2C, 2 +0x30, 3 +0x34, 4 +0x38, 14 +0x84, 21 +0x78.
extern float g_61c588;   // 0.5f

#include <string.h>

#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_TBL_CTOR

// ---- from Source/ui/C_vt621110.cpp
#include "C_vt621110.hpp"

extern float g_61dd2c;
extern float g_621178;
extern float g_62117c;
extern float g_61c584;

// 0x4778C0 — vtable +0x1C: ask the arg's +0x8C service for a placement object
// when +0xB0 is set; if found, run its +4 slot with (this, arg, a2..a4) and
// return it. Otherwise allocate a 0x12C-byte object and construct it.
// (S4778C0Arg / T5EA880 / T4778C0Ret: ui/C_vt621110.hpp)
class SNew4778C0 {
public:
    SNew4778C0(RGE_Master_Moving_Object* owner, S4778C0Arg* arg, int a2, int a3, int a4, int one);
    void* vptr_00;                // +0x00
    char pad_04[0x12c - 4];
};

extern void __cdecl sub_5F90B0(void* p);

// Local virtual view of the +0x60 slot for 4779C0.
#define V_V620(n) virtual void v620_##n();
class Vt620C7C {
public:
    V_V620(00) V_V620(01) V_V620(02) V_V620(03) V_V620(04) V_V620(05) V_V620(06) V_V620(07)
    V_V620(08) V_V620(09) V_V620(0a) V_V620(0b) V_V620(0c) V_V620(0d) V_V620(0e) V_V620(0f)
    V_V620(10) V_V620(11) V_V620(12) V_V620(13) V_V620(14) V_V620(15) V_V620(16) V_V620(17)
    virtual void Vt_60(float a);                               // +0x60
};

// 0x477AE0 — vtable +0x20: allocate a 0xF8-byte object with this owner and
// flag 1, then construct it. EH frame comes from the new-expression.
class SNew477AE0 {
public:
    SNew477AE0(RGE_Master_Moving_Object* owner, int one);
    void* vptr_00;                // +0x00
    char pad_04[0xf8 - 4];
};

#undef V_V620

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

extern void sub_474AB0();

// 0x4778B0 — install the vtable at 0x621110 and forward to 0x474AB0.

// 0x476F60 — install the vtable at 0x621028 then forward.
extern char g_vt_621028;

#include "ui/C_vt620C7C_views.hpp"   // forwarder views shared with host/matched_pe_aliases.cpp

#include "ui/C_vt621028.hpp"

extern void __cdecl sub_4BEBD0(int a1, void* a2, int a3);

// 0x4771A0 — type-50 write 0x476350, then the byte at +0x16d.

// 0x477C60 — helper call then three-argument call on the subobject at +0xd0.

#include "ui/C_vt620D6C.hpp"

// 0x474CB0 — helper call then three-argument call on the subobject at +0xc4.
#include "ui/C_vt621200.hpp"

// 0x474CE0 — helper call then three-argument call on the subobject at +0xc4.
#include "ui/C_vt621200.hpp"

#include "ui/C_vt620F40.hpp"

#include "ui/C_vt621200.hpp"

extern float g_62128c;
extern float g_61c598;

#include "engine-late/C_vt62D238.hpp"   // folded: S47A080World, T47AC40World
#include "engine-late/C_visgrid.hpp"   // folded: E5DFMap88, Map5671F0, S47A080Visible, T436DD0Vis, T544AE0Vis, T5A02F0Vis, ZMap55F200, Zone55D580, Zone55E710

#include "sim/C_vt62C1E0.hpp"   // game object g_game_6645c4

class T47AC40List {
public:
    void* Add_5DC8F0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9,
                     int a10, int a11, int a12, int a13);
};
extern T47AC40List* g_7407b0;
extern int g_7407a8;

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
// 0x477240 — type-30 copy ctor (vtable 0x621110): range defaults, then copy.
MATCH_FUNC(0x477240)
TMasterCopy30_477240::TMasterCopy30_477240(void* src, int copy) : TMasterCopyBase20(src)
{
    RGE_Master_Moving_Object* self = (RGE_Master_Moving_Object*)this;
    self->turn_radius_speed_E8 = 3.402823466e+38F;
    self->max_yaw_moving_EC = 3.402823466e+38F;
    self->max_yaw_stationary_F4 = 3.402823466e+38F;
    self->turn_radius_E4 = 0;
    self->stationary_yaw_time_F0 = 0;
    *(int*)this = 0x621110;
    if (copy)
        self->Copy_4774C0((RGE_Master_Moving_Object*)src);
}
#endif
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

MATCH_FUNC(0x4772D0)
RGE_Master_Moving_Object* RGE_Master_Moving_Object::D_4772D0(int flags)
{
    Dtor_4778B0();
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
// 0x4772F0 — type-30 load ctor (vtable 0x621110): range defaults, then load.
MATCH_FUNC(0x4772F0)
TMasterLoad30_4772F0::TMasterLoad30_4772F0(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load)
    : TMasterLoadBase20(fd, tbl2, tbl3)
{
    RGE_Master_Moving_Object* self = (RGE_Master_Moving_Object*)this;
    self->turn_radius_speed_E8 = 3.402823466e+38F;
    self->max_yaw_moving_EC = 3.402823466e+38F;
    self->max_yaw_stationary_F4 = 3.402823466e+38F;
    self->turn_radius_E4 = 0;
    self->stationary_yaw_time_F0 = 0;
    *(int*)this = 0x621110;
    if (load)
        self->Load_477570(fd, tbl2, tbl3);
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
// 0x477380 — type-30 text-read ctor (vtable 0x621110): range defaults, then read.
MATCH_FUNC(0x477380)
TMasterRead30_477380::TMasterRead30_477380(void* f, int a2, int a3, int a4, int rd)
    : TMasterReadBase20(f, a2, a3, a4)
{
    RGE_Master_Moving_Object* self = (RGE_Master_Moving_Object*)this;
    self->turn_radius_speed_E8 = 3.402823466e+38F;
    self->max_yaw_moving_EC = 3.402823466e+38F;
    self->max_yaw_stationary_F4 = 3.402823466e+38F;
    self->turn_radius_E4 = 0;
    self->stationary_yaw_time_F0 = 0;
    *(int*)this = 0x621110;
    if (rd)
        self->Read_4776E0(f, a2, a3, a4);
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
// 0x477420 — type-30 table-load ctor (vtable 0x621110): range defaults, then load.
MATCH_FUNC(0x477420)
TMasterTbl30_477420::TMasterTbl30_477420(int fd, void** tbl, int a3, int a4, int ld)
    : TMasterTblBase20(fd, tbl, a3, a4)
{
    RGE_Master_Moving_Object* self = (RGE_Master_Moving_Object*)this;
    self->turn_radius_speed_E8 = 3.402823466e+38F;
    self->max_yaw_moving_EC = 3.402823466e+38F;
    self->max_yaw_stationary_F4 = 3.402823466e+38F;
    self->turn_radius_E4 = 0;
    self->stationary_yaw_time_F0 = 0;
    *(int*)this = 0x621110;
    if (ld)
        self->Load_4777D0(fd, tbl, a3, a4);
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
// 0x4774C0 — copy the type-30 (moving) record from src after the base copy;
// the range floats reset to their defaults and v50 recomputes them.
MATCH_FUNC(0x4774C0)
int RGE_Master_Moving_Object::Copy_4774C0(RGE_Master_Moving_Object* src)
{
    Copy_4749B0(src);
    type = 30;
    walk_graphic_C8 = src->walk_graphic_C8;
    run_graphic_CC = src->run_graphic_CC;
    turn_speed_D0 = src->turn_speed_D0;
    old_size_class_D4 = src->old_size_class_D4;
    trail_unit_D6 = src->trail_unit_D6;
    trail_options_D8 = src->trail_options_D8;
    trail_spacing_DC = src->trail_spacing_DC;
    old_move_algorithm_E0 = src->old_move_algorithm_E0;
    turn_radius_E4 = 0;
    turn_radius_speed_E8 = 3.402823466e+38F;
    max_yaw_moving_EC = 3.402823466e+38F;
    stationary_yaw_time_F0 = 0;
    max_yaw_stationary_F4 = 3.402823466e+38F;
    ((C_vt620D6C_VT*)this)->InitTurning_50();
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
MATCH_FUNC(0x477570)
int RGE_Master_Moving_Object::Load_477570(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3)
{
#ifndef MATCHED_NATIVE
    short a;
    short b;

    Load_4749E0(fd, tbl2, tbl3);
    type = 30;
    sub_4BE980(fd, &a, 2);
    sub_4BE980(fd, &b, 2);
    sub_4BE980(fd, &turn_speed_D0, 4);
    sub_4BE980(fd, &old_size_class_D4, 1);
    sub_4BE980(fd, &trail_unit_D6, 2);
    sub_4BE980(fd, &trail_options_D8, 1);
    sub_4BE980(fd, &trail_spacing_DC, 4);
    sub_4BE980(fd, &old_move_algorithm_E0, 1);
    walk_graphic_C8 = a >= 0 ? tbl2[a] : 0;
    run_graphic_CC = b >= 0 ? tbl2[b] : 0;
    if (g_6611fc >= 10.28f) {
        sub_4BE980(fd, &turn_radius_E4, 4);
        sub_4BE980(fd, &turn_radius_speed_E8, 4);
        sub_4BE980(fd, &max_yaw_moving_EC, 4);
        sub_4BE980(fd, &stationary_yaw_time_F0, 4);
        sub_4BE980(fd, &max_yaw_stationary_F4, 4);
        return 1;
    }
    turn_radius_E4 = 0;
    turn_radius_speed_E8 = 3.402823466e+38F;
    max_yaw_moving_EC = 3.402823466e+38F;
    stationary_yaw_time_F0 = 0;
    max_yaw_stationary_F4 = 3.402823466e+38F;
    ((C_vt620D6C_VT*)this)->InitTurning_50();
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
// 0x4776E0 — text-read the type-30 (moving) record after the type-20 read;
// the range floats reset to their defaults and v50 recomputes them.
MATCH_FUNC(0x4776E0)
int RGE_Master_Moving_Object::Read_4776E0(void* f, int a2, int a3, int a4)
{
#ifndef MATCHED_NATIVE
    short a, b, c, d, e;
    void** tbl = (void**)a2;

    Read_474A20(f, a2, a3, a4);
    type = 30;
    ((TMasterScan8)sub_5FE1FC)(f, g_str_d_d_f_d_d_d_f_d_652E0C, &a, &b, &turn_speed_D0, &c, &trail_unit_D6, &d, &trail_spacing_DC, &e);
    old_size_class_D4 = (char)c;
    old_move_algorithm_E0 = (char)e;
    trail_options_D8 = (char)d;
    walk_graphic_C8 = a >= 0 ? (RGE_Sprite*)tbl[a] : 0;
    run_graphic_CC = b >= 0 ? (RGE_Sprite*)tbl[b] : 0;
    turn_radius_E4 = 0;
    turn_radius_speed_E8 = 3.402823466e+38F;
    max_yaw_moving_EC = 3.402823466e+38F;
    stationary_yaw_time_F0 = 0;
    max_yaw_stationary_F4 = 3.402823466e+38F;
    ((C_vt620D6C_VT*)this)->InitTurning_50();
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
// 0x4777D0 — table-load the type-30 record: base load, copy the type-30
// fields from the same-id record in tbl (if any), reset the ranges, v50, then
// read +0xd0.
MATCH_FUNC(0x4777D0)
int RGE_Master_Moving_Object::Load_4777D0(int fd, void** tbl, int a3, int a4)
{
    Load_474A70(fd, tbl, a3, a4);
    RGE_Master_Moving_Object* src = (RGE_Master_Moving_Object*)tbl[copy_id_12];
    type = 30;
    if (src) {
        walk_graphic_C8 = src->walk_graphic_C8;
        run_graphic_CC = src->run_graphic_CC;
        turn_speed_D0 = src->turn_speed_D0;
        old_size_class_D4 = src->old_size_class_D4;
        trail_unit_D6 = src->trail_unit_D6;
        trail_options_D8 = src->trail_options_D8;
        trail_spacing_DC = src->trail_spacing_DC;
        old_move_algorithm_E0 = src->old_move_algorithm_E0;
    }
    turn_radius_E4 = 0;
    turn_radius_speed_E8 = 3.402823466e+38F;
    max_yaw_moving_EC = 3.402823466e+38F;
    stationary_yaw_time_F0 = 0;
    max_yaw_stationary_F4 = 3.402823466e+38F;
    ((C_vt620D6C_VT*)this)->InitTurning_50();
    sub_4BE980(fd, &turn_speed_D0, 4);
    return 1;
}
#undef TMASTER_COPY_BASE
#undef TMASTER_LOAD_BASE
#undef TMASTER_READ_BASE
#undef TMASTER_TBL_BASE
#undef TMASTER_READ_CTOR
#undef TMASTER_TBL_CTOR

MATCH_FUNC(0x4778B0)
void RGE_Master_Moving_Object::Dtor_4778B0()
{
    *(void**)this = (void*)0x621110;
    sub_474AB0();
}

MATCH_FUNC(0x4778C0)
void* RGE_Master_Moving_Object::Make_4778C0(S4778C0Arg* arg, int a2, int a3, int a4)
{
    if (recyclable_b0) {
        T4778C0Ret* r = (T4778C0Ret*)arg->pool_8c->GetFree_5EA880(type_04);
        if (r) {
            r->V_4(this, arg, a2, a3, a4);
            return r;
        }
    }
    return new SNew4778C0(this, arg, a2, a3, a4, 1);
}

MATCH_FUNC(0x477990)
float RGE_Master_Moving_Object::GetSpeed_477990(int unused)
{
    (void)unused;
    return speed_C4;
}

MATCH_FUNC(0x4779A0)
float RGE_Master_Moving_Object::Get_4779A0(int unused)
{
    (void)unused;
    return g_61dd2c;
}

MATCH_FUNC(0x4779B0)
float RGE_Master_Moving_Object::Get_4779B0(int unused)
{
    (void)unused;
    return g_621178;
}

#define V_V620(n) virtual void v620_##n();
// 0x4779C0 — vtable +0x50: reset the four radius floats when +0xD0 is zero;
// otherwise scale the node's +0x60 by it through slot 0x60 and copy +0xF4 to
// +0xEC. 0 when there is no node.
MATCH_FUNC(0x4779C0)
int RGE_Master_Moving_Object::InitTurning_4779C0()
{
    if (turn_speed_D0 == g_61c584) {
        turn_radius_E4 = 0.0f;
        turn_radius_speed_E8 = 3.40282347e38f;
        max_yaw_moving_EC = 3.40282347e38f;
        stationary_yaw_time_F0 = 0.0f;
        max_yaw_stationary_F4 = 3.40282347e38f;
        return 0;
    }
    if (!walk_graphic_C8)
        return 0;
    int n = walk_graphic_C8->count_60;
    ((Vt620C7C*)this)->Vt_60((float)n * turn_speed_D0);
    max_yaw_moving_EC = max_yaw_stationary_F4;
    return 1;
}
#undef V_V620

#define V_V620(n) virtual void v620_##n();
// 0x477A40 — vtable +0x54: rejects a==0/b==0 (x87 C3 test), stores both raw
// values at +0xE4/+0xE8 and derives +0xEC = g_62117c / (a*g_62117c/b).
MATCH_FUNC(0x477A40)
int RGE_Master_Moving_Object::SetTurnRadius_477A40(float a, float b)
{
    if (a == g_61c584 || b == g_61c584)
        return 0;
    float t = a;
    t *= g_62117c;
    turn_radius_E4 = a;
    turn_radius_speed_E8 = b;
    max_yaw_moving_EC = g_62117c / (t / b);
    return 1;
}
#undef V_V620

// 0x477AA0 — vtable +0x60: store the radius and its reciprocal (or the max
// float when zero). The constants are literals: the rdata globals
// (0x61C584 = 0.0f, 0x62117C = 2*pi) alias the +0xF0 store and keep the
// compare below it.
MATCH_FUNC(0x477AA0)
void RGE_Master_Moving_Object::SetStationaryYawTime_477AA0(float v)
{
    stationary_yaw_time_F0 = v;
    if (v == 0.0f)
        max_yaw_stationary_F4 = 3.40282347e38f;
    else
        max_yaw_stationary_F4 = 6.2831855f / v;
}

#define V_V620(n) virtual void v620_##n();
MATCH_FUNC(0x477AE0)
void* RGE_Master_Moving_Object::Clone_477AE0()
{
    return new SNew477AE0(this, 1);
}
#undef V_V620

#define V_V620(n) virtual void v620_##n();
// 0x477B50 — vtable +0x04: copy the +0xC8..+0xE0 state block from another
// object after its 474C00 update.
MATCH_FUNC(0x477B50)
void RGE_Master_Moving_Object::Update_477B50(RGE_Master_Moving_Object* src)
{
    Update_474C00(src);
    walk_graphic_C8 = src->walk_graphic_C8;
    run_graphic_CC = src->run_graphic_CC;
    turn_speed_D0 = src->turn_speed_D0;
    old_size_class_D4 = src->old_size_class_D4;
    trail_unit_D6 = src->trail_unit_D6;
    trail_options_D8 = src->trail_options_D8;
    trail_spacing_DC = src->trail_spacing_DC;
    old_move_algorithm_E0 = src->old_move_algorithm_E0;
}
#undef V_V620

#define V_V620(n) virtual void v620_##n();
// 0x477BD0 — vtable +0x08: id 6 replaces +0xD0 with the value; other ids go
// through 474C20.
MATCH_FUNC(0x477BD0)
void RGE_Master_Moving_Object::Set_477BD0(float v, char id)
{
    if (id != 6) {
        Set_474C20(v, id);
        return;
    }
    turn_speed_D0 = v;
}
#undef V_V620

#define V_V620(n) virtual void v620_##n();
// 0x477C00 — vtable +0x0C: id 6 adds the value to +0xD0; other ids go through
// the 474C50 dispatcher (still thiscall, ecx = this).
MATCH_FUNC(0x477C00)
void RGE_Master_Moving_Object::Add_477C00(float v, char id)
{
    if (id != 6) {
        Add_474C50(v, id);
        return;
    }
    turn_speed_D0 += v;
}
#undef V_V620

#define V_V620(n) virtual void v620_##n();
// 0x477C30 — vtable +0x10: id 6 multiplies +0xD0 by the value; other ids go
// through 474C80.
MATCH_FUNC(0x477C30)
void RGE_Master_Moving_Object::Mul_477C30(float v, char id)
{
    if (id != 6) {
        Mul_474C80(v, id);
        return;
    }
    turn_speed_D0 *= v;
}
#undef V_V620

MATCH_FUNC(0x477C60)
void Sb477C60::M_477C60(int a1)
{
    ((Ta474CB0*)this)->Other_474CB0(a1);
    sub_4BEBD0(a1, (char*)this + 0xd0, 4);
}

// 0x477C90 — vtable +0x14: serialize node ids (+0xC8/+0xCC at +0x72, or -1)
// then the raw +0xD0..+0xF4 state block through cdecl 0x4BEBD0.
// `short` locals give the raw `mov ax`/`mov cx` field loads; the ternaries share
// the -1 register between the two ids.
MATCH_FUNC(0x477C90)
void RGE_Master_Moving_Object::Save_477C90(int stream)
{
    short c8 = walk_graphic_C8 ? walk_graphic_C8->field_72 : -1;
    short cc = run_graphic_CC ? run_graphic_CC->field_72 : -1;
    ((T474CE0*)this)->M_474CE0(stream);
    sub_4BEBD0(stream, &c8, 2);
    sub_4BEBD0(stream, &cc, 2);
    sub_4BEBD0(stream, &turn_speed_D0, 4);
    sub_4BEBD0(stream, &old_size_class_D4, 1);
    sub_4BEBD0(stream, &trail_unit_D6, 2);
    sub_4BEBD0(stream, &trail_options_D8, 1);
    sub_4BEBD0(stream, &trail_spacing_DC, 4);
    sub_4BEBD0(stream, &old_move_algorithm_E0, 1);
    sub_4BEBD0(stream, &turn_radius_E4, 4);
    sub_4BEBD0(stream, &turn_radius_speed_E8, 4);
    sub_4BEBD0(stream, &max_yaw_moving_EC, 4);
    sub_4BEBD0(stream, &stationary_yaw_time_F0, 4);
    sub_4BEBD0(stream, &max_yaw_stationary_F4, 4);
}
