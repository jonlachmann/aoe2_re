// rge_object_manager_tu_4927C0_shared.hpp: TU-local records the files ui/rge_object_manager.cpp, ui/tu_4927C0.cpp defined identically (structure pass 5:
// one definition, included where each file had its first copy).
#pragma once

// 0xD8-byte helper owned at +0x1B8 (ctor 0x494320(owner), dtor 0x494390).
// 0x494570 clears the obstacle-pointer array and scratch allocations; the
// +0xC0/+0xC4 arrays are TPtList_4A6E60 objects deleted via 0x5FCEE8 (0x34).
// 0x34-byte TPtList array element wrapper: the real destructor lets the
// compiler emit the 0x5FCEE8 delete[] iterator call seen in 0x494570.
class TPtListC0 : public TPtList_4A6E60 { public: ~TPtListC0(); };

#ifndef MATCHED_NATIVE
// 0x494320 / 0x494390 / 0x494400 — the 0xD8-byte path-finder helper
// (TObHelper, = Path_496480_Sys) constructor, destructor and reset. The
// members with ctors/dtors are spelled out so VC6 emits the same EH states:
// the two 0xC-byte S497D80 records at +0x64 (vector iterators 0x5FCE66 /
// 0x5FCEE8) and the inline 0xC-byte node vector at +0x7C. One view class per
// ctor/dtor (suffix naming), sharing TOBHELPER_FIELDS. The reset clears the
// counters, ignore list, hit list and bounds (-1 at +0xB0..+0xBC), the two
// open-list sentinel links, sets the iteration cap through the folded
// +0x10 setter 0x43A0A0 and allocates the two TPtList[4] arrays at
// +0xC0/+0xC4 (default-ctor closure 0x494560, dtor 0x4A6ED0).
class TObRec64 {                  // S497D80: ctor 0x497D80, dtor 0x497D90
public:
    TObRec64();
    ~TObRec64();
    void* p_00;
    int f_04;
    int f_08;
};
#endif

#ifndef MATCHED_NATIVE
class TObVecP7C {                 // inline-constructed 0xC-byte vector at +0x7C
public:
    void* p_00;
    int f_04;
    int f_08;
    TObVecP7C() : p_00(0), f_04(0), f_08(0) {}
    ~TObVecP7C() { if (p_00) free_5F90B0(p_00); }
};
#endif

#ifndef MATCHED_NATIVE
class TPtListArrC0 : public TPtList_4A6E60 {
public:
    TPtListArrC0(int a1 = -1) : TPtList_4A6E60(a1) {}
    ~TPtListArrC0();
};
#endif

// 0x49EAE0 — debug-draw a node's shape: kind 2/3 = box (4 projected corners,
// one kind-1 quad), kind 5 = circle (an 8-point kind-6 octagon below 0.125
// radius, else two 7-point kind-7 half outlines). 0 for other kinds or when
// the draw list is full. Single-exit source (ret = 0; break) keeps ret in bl;
// one shared d (0.7071r, then 0.5r) gives the original's frame slots.
struct TObDrawNode {
    char pad_00[0x2D];
    unsigned char n_2D;                   // +0x2D last point index
    char pad_2E[2];
    short px_30[8];                       // +0x30
    short py_40[8];                       // +0x40
};
