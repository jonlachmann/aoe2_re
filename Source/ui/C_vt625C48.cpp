// C_vt625C48 — panel_ez screen with vtable 0x625C48 (87 slots). Deleting dtor
// 0x5001F0 (slot 0) runs the dtor body 0x500210.
#include "Function.hpp"

extern void __cdecl sub_5F90B0(void* p);

class Td500210 {
public:
    void Other_500210();
};
class Sd5001F0 {
public:
    Sd5001F0* D_5001F0(int flags);
};
MATCH_FUNC(0x5001F0)
Sd5001F0* Sd5001F0::D_5001F0(int flags)
{
    ((Td500210*)this)->Other_500210();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}


// 0x500210 — dtor: drop the "Cancel Dialog", release the child panels
// (+0x7E4..+0x7FC, 0x4A2120), then the screen base dtor 0x4B9B50.
// Address-suffixed dtor view over a local vptr-carrying base (like 0x503E00).
#include "ui/C_cluster_49F630.hpp"
class B500210 {
public:
    virtual void vslot_00(int a1);
    ~B500210();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x7e4 - 4];
};
class C_vt625C48_500210 : public B500210 {
public:
    virtual void vslot_00(int a1);
    ~C_vt625C48_500210();
    void* field_7e4[7];           // +0x7E4..+0x7FC child panels
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x500210)
C_vt625C48_500210::~C_vt625C48_500210()
{
    g_66EA48.M_49F960("Cancel Dialog");
    Destroy_4A2120(&field_7e4[0]);
    Destroy_4A2120(&field_7e4[1]);
    Destroy_4A2120(&field_7e4[2]);
    Destroy_4A2120(&field_7e4[3]);
    Destroy_4A2120(&field_7e4[4]);
    Destroy_4A2120(&field_7e4[5]);
    Destroy_4A2120(&field_7e4[6]);
}
#endif

// 0x5002D0 — fill the +0x7EC list with the saved games ("<dir>*.mgs" whose
// header loads and is valid), names without the extension.
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_pnl_lst.hpp"
#include "game/C_cluster_438F10.hpp"
#include "ui/C_vt622060.hpp"
#ifndef MATCHED_NATIVE
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);   // sprintf
typedef int (__cdecl *Sprintf3_5002D0)(char* dst, const char* fmt, char* a, char* b);
struct T5002D0Find {
    unsigned attrib;
    long time_create, time_access, time_write;
    unsigned long size;
    char name[260];
};
extern "C" long __cdecl sub_5FEB15(const char* spec, T5002D0Find* fd);   // _findfirst
extern "C" int __cdecl sub_5FEBDF(long h, T5002D0Find* fd);              // _findnext
extern "C" char* __cdecl sub_5FCB40(char* d, const char* s, unsigned n); // strncpy
extern C_cluster_438F10* g_66450c;
class S5002D0 : public C_vt622060 {
public:
    char pad_484[0x7ec - 0x484];
    C_pnl_lst* field_7ec;         // +0x7EC saved game list
    void Fill_5002D0();
};
MATCH_FUNC(0x5002D0)
void S5002D0::Fill_5002D0()
{
    long h;
    char buf[260];
    T5002D0Find fd;
    R439840Hdr hdr;
    field_7ec->M_4BD5E0();
    field_7ec->field_174 = 1;
    if (g_6645c4->GetB44_421730())
        ((Sprintf3_5002D0)sub_5FCE14)(buf, "%s%s", "c:\\", "*.mgs");
    else
        ((Sprintf3_5002D0)sub_5FCE14)(buf, "%s%s", (char*)g_6645c4->field_24 + 0xc3f, "*.mgs");
    h = sub_5FEB15(buf, &fd);
    if (h != -1)
    {
        do
        {
            g_66450c->Default_439410(&hdr);
            int ok = g_66450c->Load_439C90(&hdr, fd.name);
            if (hdr.field_18 && ok)
            {
                int len = strlen(fd.name) - 4;
                sub_5FCB40(buf, fd.name, len);
                buf[len] = 0;
                field_7ec->Other_4BCF90((int)buf, 0, 0);
            }
        } while (sub_5FEBDF(h, &fd) != -1);
    }
}
#endif
