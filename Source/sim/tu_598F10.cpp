#include "ptrint.h"
#include "C_vt62B224.hpp"
#include "crt/crt_callees.hpp"
#include "ui/C_vt621200.hpp"
#include "vtable.h"

// 0x598F10 — copy/load ctor of vtable 0x62B224 over the 0x621200 type-10 base:
// base copy ctor 477DA0(src, copy) inside the EH frame, the literal derived
// vtable store, then when copy is set the base copy 477EA0(src) and +4=0xF.
class TBase62B224 {
public:
    TBase62B224(RGE_Master_Static_Object* src) { ((RGE_Master_Static_Object*)this)->Ctor_477DA0(src, 0); }
    ~TBase62B224();
};
TBase62B224::~TBase62B224() {}
class TLoad62B224_598F10 : public TBase62B224 {
public:
    TLoad62B224_598F10(RGE_Master_Static_Object* src, int copy);
};

// 0x598FB0 — load ctor of vtable 0x62B224 over the 0x621200 type-10 base:
// base load ctor 477DF0(fd,tbl2,tbl3,0) inside the EH frame, literal derived
// vtable store, then when load is set the base load 4781E0(fd,tbl2,tbl3) and
// +4=0xF.
class TBase62B224Load {
public:
    TBase62B224Load(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3)
        { ((RGE_Master_Static_Object*)this)->Ctor_477DF0(fd, tbl2, tbl3, 0); }
    ~TBase62B224Load();
};
TBase62B224Load::~TBase62B224Load() {}
class TLoad62B224_598FB0 : public TBase62B224Load {
public:
    TLoad62B224_598FB0(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load);
};

// Scalar deleting destructor wrappers.

#ifndef MATCHED_NATIVE
// 0x599030 — text-read ctor of vtable 0x62B224: type-10 read ctor 477E20
// (f, a2, a3, a4, 0) as the EH base, the literal vtable store, then when rd
// is set the type-10 read 4788C0 and +4=0xF.
class TBase62B224Read {
public:
    TBase62B224Read(void* f, PTRINT a2, PTRINT a3, int a4)
        { ((RGE_Master_Static_Object*)this)->Ctor_477E20(f, a2, a3, a4, 0); }
    ~TBase62B224Read();
};
TBase62B224Read::~TBase62B224Read() {}
class TRead62B224_599030 : public TBase62B224Read {
public:
    TRead62B224_599030(void* f, PTRINT a2, PTRINT a3, int a4, int rd);
};

// 0x5990B0 — table-load ctor of vtable 0x62B224: type-10 table ctor 477E60
// (fd, tbl, a3, a4, 0) as the EH base, the literal vtable store, then when ld
// is set the type-10 table load 478DD0 and +4=0xF.
class TBase62B224Tbl {
public:
    TBase62B224Tbl(int fd, void** tbl, PTRINT a3, PTRINT a4)
        { ((RGE_Master_Static_Object*)this)->Ctor_477E60(fd, tbl, a3, a4, 0); }
    ~TBase62B224Tbl();
};
TBase62B224Tbl::~TBase62B224Tbl() {}
class TTbl62B224_5990B0 : public TBase62B224Tbl {
public:
    TTbl62B224_5990B0(int fd, void** tbl, PTRINT a3, PTRINT a4, int ld);
};

// 0x599130 — slot factory: allocate a guest 0xA4-byte object and run its
// ctor 53CBC0(this, a1, a2, a3, a4, 1).
class TNew599130 {
public:
    char pad_00[0xa4];
    TNew599130(void* owner, PTRINT a1, float x, float y, float z, int flag);
};

// 0x5991B0 — clone: allocate a guest 0xC4-byte copy and run the copy ctor
// 598F10 with the copy flag set.
class TCopy62B224 {
public:
    char pad_00[0xc4];
    TCopy62B224(void* src, int copy);
};
#endif


MATCH_FUNC(0x598F10)
TLoad62B224_598F10::TLoad62B224_598F10(RGE_Master_Static_Object* src, int copy)
    : TBase62B224(src)
{
    SET_VTABLE(this, 62B224);
    if (copy) {
        ((RGE_Master_Static_Object*)this)->Copy_477EA0(src);
        *((char*)this + 4) = 0xf;
    }
}

MATCH_FUNC(0x598F80)
C_vt62B224* C_vt62B224::D_598F80(int flags)
{
    M_598FA0();
    if (flags & 1)
        free_5F90B0(this);
    return this;
}

MATCH_FUNC(0x598FA0)
void C_vt62B224::M_598FA0()
{
    ((RGE_Master_Static_Object*)this)->Dtor_4791D0();
}

MATCH_FUNC(0x598FB0)
TLoad62B224_598FB0::TLoad62B224_598FB0(int fd, RGE_Sprite** tbl2, RGE_Sound** tbl3, int load)
    : TBase62B224Load(fd, tbl2, tbl3)
{
    SET_VTABLE(this, 62B224);
    if (load) {
        ((RGE_Master_Static_Object*)this)->Load_4781E0(fd, tbl2, tbl3);
        *((char*)this + 4) = 0xf;
    }
}

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x599030)
TRead62B224_599030::TRead62B224_599030(void* f, PTRINT a2, PTRINT a3, int a4, int rd)
    : TBase62B224Read(f, a2, a3, a4)
{
    *(int*)this = 0x62b224;
    if (rd) {
        ((RGE_Master_Static_Object*)this)->Read_4788C0(f, a2, a3, a4);
        *((char*)this + 4) = 0xf;
    }
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5990B0)
TTbl62B224_5990B0::TTbl62B224_5990B0(int fd, void** tbl, PTRINT a3, PTRINT a4, int ld)
    : TBase62B224Tbl(fd, tbl, a3, a4)
{
    *(int*)this = 0x62b224;
    if (ld) {
        ((RGE_Master_Static_Object*)this)->Load_478DD0(fd, tbl, a3, a4);
        *((char*)this + 4) = 0xf;
    }
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x599130)
void* C_vt62B224::Vt_599130(PTRINT a1, float a2, float a3, float a4)
{
    return new TNew599130(this, a1, a2, a3, a4, 1);
}
#endif

#ifndef MATCHED_NATIVE
MATCH_FUNC(0x5991B0)
C_vt62B224* C_vt62B224::Clone_5991B0()
{
    return (C_vt62B224*)new TCopy62B224(this, 1);
}
#endif
