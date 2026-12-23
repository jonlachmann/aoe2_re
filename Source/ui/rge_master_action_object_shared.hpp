// rge_master_action_object_shared.hpp: TU-local records the files ui/rge_master_action_object.cpp, ui/rge_master_animated_object.cpp, ui/rge_master_combat_object.cpp, ui/rge_master_doppelganger_object.cpp, ui/rge_master_missile_object.cpp, ui/rge_master_moving_object.cpp, ui/rge_master_static_object.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once
#include "ptrint.h"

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
#endif

#ifndef MATCHED_NATIVE
// Text-read ctors (f, a2, a3, a4, read): 10 0x477E20, 20 0x4748B0,
// 25 0x4767E0, 30 0x477380, 40 0x473D40, 50 0x474E00, 60 0x476C20.
// Table-load ctors (fd, tbl, a3, a4, load): 10 0x477E60, 20 0x474930,
// 25 0x476860, 30 0x477420, 40 0x473DC0, 50 0x474E80, 60 0x476CA0.
class TMasterCtorCalls4 {
public:
    void ReadCtor10(void* f, PTRINT a2, PTRINT a3, int a4, int rd);
    void ReadCtor20(void* f, PTRINT a2, PTRINT a3, int a4, int rd);
    void ReadCtor30(void* f, PTRINT a2, PTRINT a3, int a4, int rd);
    void ReadCtor40(void* f, PTRINT a2, PTRINT a3, int a4, int rd);
    void ReadCtor50(void* f, PTRINT a2, PTRINT a3, int a4, int rd);
    void TblCtor10(int fd, void** tbl, PTRINT a3, PTRINT a4, int ld);
    void TblCtor20(int fd, void** tbl, PTRINT a3, PTRINT a4, int ld);
    void TblCtor30(int fd, void** tbl, PTRINT a3, PTRINT a4, int ld);
    void TblCtor40(int fd, void** tbl, PTRINT a3, PTRINT a4, int ld);
    void TblCtor50(int fd, void** tbl, PTRINT a3, PTRINT a4, int ld);
};
#endif
