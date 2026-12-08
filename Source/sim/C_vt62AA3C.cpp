#include "C_vt62AA3C.hpp"

// 0x58A130 — ctor: vptr 0x62AA3C, clear +4 / +8.
class S58A130 {
public:
    void* vtbl_0;
    int field_4;
    unsigned short field_8;
    S58A130* Init_58A130();
};
MATCH_FUNC(0x58A130)
S58A130* S58A130::Init_58A130()
{
    vtbl_0 = (void*)0x62aa3c;
    field_8 = 0;
    field_4 = 0;
    return this;
}

// 0x58A150 — install the vtable at 0x62AA3C and forward to 0x58A2F0.
extern void sub_58A2F0();
class S58A150 {
public:
    void M_58A150();
};
MATCH_FUNC(0x58A150)
void S58A150::M_58A150()
{
    *(void**)this = (void*)0x62AA3C;
    sub_58A2F0();
}

// 0x58A160 — load the record table from fd: free the old one (0x58A2F0),
// read the short count, then per entry a short kind, build the record
// through slot 0 (0x58A350) and let it load itself (0x589B70).
// VC6-only view of the object (vtable 0x62AA3C, table +0x04, count +0x08).
#ifndef MATCHED_NATIVE
class T58A160Rec {
public:
    ~T58A160Rec();                                    // 0x4378C0 (empty)
    void Load_589B70(int fd, int a, int b);
    void LoadText_589D90(void* f, int a, int b);
    void Save_589F20(int fd);
};
void __cdecl sub_4BE980(int fd, char* buf, int n);
void __cdecl sub_4BEBD0(int fd, void* buf, int n);
extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, ...);
extern int __cdecl sub_5F8FF0(int n, int size);
extern void __cdecl sub_5F90B0(void* p);
class T58A160 {
public:
    virtual T58A160Rec* Make_00(int kind, short i);   // 0x58A350
    void Free_58A2F0();
    void Load_58A160(int fd, int a, int b);
    void LoadText_58A200(void* f, int a, int b);
    void Save_58A2B0(int fd);
    T58A160Rec** recs_04;     // +0x04
    short count_08;           // +0x08
};
MATCH_FUNC(0x58A160)
void T58A160::Load_58A160(int fd, int a, int b)
{
    if (recs_04)
        Free_58A2F0();
    sub_4BE980(fd, (char*)&count_08, 2);
    if (count_08 > 0) {
        recs_04 = (T58A160Rec**)sub_5F8FF0(count_08, 4);
        for (short i = 0; i < count_08; i++) {
            int kind;
            sub_4BE980(fd, (char*)&kind, 2);
            recs_04[i] = Make_00(kind, i);
            recs_04[i]->Load_589B70(fd, a, b);
        }
    }
}

// 0x58A200 — text form of 0x58A160: "%hd" count, then per entry a "%hd"
// kind, slot 0 builds the record and 0x589D90 reads it.
MATCH_FUNC(0x58A200)
void T58A160::LoadText_58A200(void* f, int a, int b)
{
    if (recs_04)
        Free_58A2F0();
    fscanf_5FE1FC(f, "%hd", &count_08);
    if (count_08 > 0) {
        recs_04 = (T58A160Rec**)sub_5F8FF0(count_08, 4);
        for (short i = 0; i < count_08; i++) {
            int kind;
            fscanf_5FE1FC(f, "%hd", &kind);
            recs_04[i] = Make_00(kind, i);
            recs_04[i]->LoadText_589D90(f, a, b);
        }
    }
}

// 0x58A2B0 — write the short count, then each record (0x589F20).
MATCH_FUNC(0x58A2B0)
void T58A160::Save_58A2B0(int fd)
{
    sub_4BEBD0(fd, &count_08, 2);
    for (short i = 0; i < count_08; i++)
        recs_04[i]->Save_589F20(fd);
}

// 0x58A2F0 — delete every record, free the table, clear the count.
MATCH_FUNC(0x58A2F0)
void T58A160::Free_58A2F0()
{
    if (recs_04) {
        for (short i = 0; i < count_08; i++) {
            if (recs_04[i]) {
                delete recs_04[i];
                recs_04[i] = 0;
            }
        }
        sub_5F90B0(recs_04);
        recs_04 = 0;
    }
    count_08 = 0;
}
#endif

// 0x58A350 — mode 1 allocates a 0x4C object and calls 589AF0(arg); other modes
// return 0. The ctor 589AF0 reads a word arg and inits the object fields.
class S58A350 {
public:
    S58A350(short arg);
    char pad_00[0x4c];
};

MATCH_FUNC(0x58A350)
void* C_vt62AA3C::Vt_58A350(short mode, int arg)
{
    if (mode != 1)
        return 0;
    return new S58A350(arg);
}

MATCH_FUNC(0x58A5C0)
bool __stdcall C_vt62AA3C::M_58A5C0(char* p)
{
    return *(short*)(p + 6) == 7;
}
