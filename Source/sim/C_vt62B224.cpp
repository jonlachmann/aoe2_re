#include "C_vt62B224.hpp"
#include "ui/S4781E0.hpp"

// 0x598F10 — copy/load ctor of vtable 0x62B224 over the 0x621200 type-10 base:
// base copy ctor 477DA0(src, copy) inside the EH frame, the literal derived
// vtable store, then when copy is set the base copy 477EA0(src) and +4=0xF.
class TBase62B224 {
public:
    TBase62B224(S4781E0* src) { ((S4781E0*)this)->Ctor_477DA0(src, 0); }
    ~TBase62B224();
};
TBase62B224::~TBase62B224() {}
class TLoad62B224_598F10 : public TBase62B224 {
public:
    TLoad62B224_598F10(S4781E0* src, int copy);
};
MATCH_FUNC(0x598F10)
TLoad62B224_598F10::TLoad62B224_598F10(S4781E0* src, int copy)
    : TBase62B224(src)
{
    *(int*)this = 0x62b224;
    if (copy) {
        ((S4781E0*)this)->Copy_477EA0(src);
        *(char*)((char*)this + 4) = 0xf;
    }
}

// 0x598FB0 — load ctor of vtable 0x62B224 over the 0x621200 type-10 base:
// base load ctor 477DF0(fd,tbl2,tbl3,0) inside the EH frame, literal derived
// vtable store, then when load is set the base load 4781E0(fd,tbl2,tbl3) and
// +4=0xF.
class TBase62B224Load {
public:
    TBase62B224Load(int fd, void** tbl2, void** tbl3)
        { ((S4781E0*)this)->Ctor_477DF0(fd, tbl2, tbl3, 0); }
    ~TBase62B224Load();
};
TBase62B224Load::~TBase62B224Load() {}
class TLoad62B224_598FB0 : public TBase62B224Load {
public:
    TLoad62B224_598FB0(int fd, void** tbl2, void** tbl3, int load);
};
MATCH_FUNC(0x598FB0)
TLoad62B224_598FB0::TLoad62B224_598FB0(int fd, void** tbl2, void** tbl3, int load)
    : TBase62B224Load(fd, tbl2, tbl3)
{
    *(int*)this = 0x62b224;
    if (load) {
        ((S4781E0*)this)->Load_4781E0(fd, tbl2, tbl3);
        *(char*)((char*)this + 4) = 0xf;
    }
}

// Scalar deleting destructor wrappers.
extern void __cdecl sub_5F90B0(void* p);

class Td598fa0 {
public:
    void Other_598fa0();
};
class Sd598F80 {
public:
    Sd598F80* D_598F80(int flags);
};
MATCH_FUNC(0x598F80)
Sd598F80* Sd598F80::D_598F80(int flags)
{
    ((Td598fa0*)this)->Other_598fa0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x598FA0)
void C_vt62B224::M_598FA0()
{
    ((T4791D0*)this)->Init_4791D0();
}
