// C_vt625C48 — panel_ez screen with vtable 0x625C48 (87 slots). Deleting dtor
// 0x5001F0 (slot 0) runs the dtor body 0x500210.
#include "Function.hpp"
#include "C_vt625C48.hpp"

extern void __cdecl sub_5F90B0(void* p);
// 0x4FFE70 — the "Multiplayer Save Game Screen" constructor (vtable 0x625C48,
// "scr2"): title, name edit (initial text `name`, or a generated default the
// screen owns), saved-game list (0x5002D0) with its scroll bar, save / delete /
// cancel buttons; delete is disabled for an empty list. Address-suffixed view
// over a local screen base (ctor 0x4B9B30 / dtor 0x4B9B50 = EH state 0).
#include "ui/C_vt621F6C.hpp"
#include "ui/C_pnl_btn.hpp"
#include "ui/C_pnl_lst.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "game/C_global_66451C.hpp"
#include <string.h>
extern char g_vt_625c48;
extern void* __cdecl sub_5F8F80(int size);   // malloc
class TScr4FFE70 {                // local view kept: real base ctor/dtor for the EH frame
public:
    TScr4FFE70(char* name);       // 0x4B9B30
    ~TScr4FFE70();                // 0x4B9B50
    int M_4B9B60(int a1, char* a2, int a3, int a4);
    void Set_4A39C0(int a, int b);
    void SetInt_4A39E0(int v);
    void SetupShadowArea_4A2D50(int force);
    void SetF8_4A3410(int a, int b);
    int M_4A4570(void* parent, C_vt621F6C** out, int id, int x, int y, int w, int h,
                 int font, int a9, int a10, int a11);
    int M_4A4CE0(void* parent, C_vt621F6C** out, char* text, int len, int a5, int x, int y,
                 int w, int h, int font, int a11, int a12, int a13);
    int M_4A5230(void* parent, C_pnl_lst** out, int x, int y, int w, int h, int font);
    int M_4A55F0(C_vt621F6C** out, C_pnl_lst* list, int w);
    int M_4A3D40(void* parent, C_pnl_btn** out, int id, int a4, int x, int y, int w,
                 int h, int a9, int a10, int a11);
    void M_4A1DD0(C_vt621F6C* p);
    void M_4A1FF0(C_vt621F6C** list, short n);
    char pad_00[0xdc];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x7e4 - 0xe0];
};
class C_vt625C48_4FFE70 : public TScr4FFE70 {
public:
    C_vt625C48_4FFE70(char* name, int a2);
    void Fill_5002D0();
    C_vt621F6C* field_7e4;        // +0x7E4 title
    C_vt621F6C* field_7e8;        // +0x7E8 name edit
    C_pnl_lst* field_7ec;         // +0x7EC saved game list
    C_vt621F6C* field_7f0;        // +0x7F0 scroll bar
    C_pnl_btn* field_7f4;         // +0x7F4 save
    C_pnl_btn* field_7f8;         // +0x7F8 cancel
    C_pnl_btn* field_7fc;         // +0x7FC delete
    char pad_800[0xa0c - 0x800];
    int field_a0c;                // +0xA0C
};
// WIP (~148 diff lines, +25 bytes): logic and call args exact; address CSEs
// differ. The original keeps &field_7e8 in ebp and &field_7f8 in ebx for the
// whole body (&7e4/&7ec/&7f0/&7fc pass through edi as each is used); ours
// caches &7f8/&7fc and reloads the rest. permute.py --climb 5: no gain.
#ifndef MATCHED_NATIVE
WIP_FUNC(0x4FFE70)
C_vt625C48_4FFE70::C_vt625C48_4FFE70(char* name, int a2) : TScr4FFE70("Multiplayer Save Game Screen")
{
    C_vt621F6C* list[5];
    int owned;
    field_a0c = a2;
    *(void**)this = &g_vt_625c48;
    field_7e4 = 0;
    field_7e8 = 0;
    field_7ec = 0;
    field_7f0 = 0;
    field_7f4 = 0;
    field_7f8 = 0;
    field_7fc = 0;
    owned = 0;
    if (!name) {
        owned = 1;
        name = (char*)sub_5F8F80(0x104);
        g_664520->M_426F50(name, 0, 0);
    }
    int dd = g_6645c4->field_6c;
    if (!M_4B9B60(dd, "scr2", 0xc384, 1)) {
        field_dc = 1;
        return;
    }
    Set_4A39C0(0, 0);
    SetInt_4A39E0(0);
    SetupShadowArea_4A2D50(0);
    SetF8_4A3410(0x280, 0x1e0);
    if (!M_4A4570(this, &field_7e4, 0x24c3, 0x14, 0x14, 0x258, 0x1e, 1, 1, 0, 0))
        return;
    int len = 0xf6 - strlen(g_6645c4->text_210) > 0x50 ? 0x50 : 0xf6 - strlen(g_6645c4->text_210);
    if (!M_4A4CE0(this, &field_7e8, name, len, 5, 0x14, 0x46, 0x258, 0x17, 0xb, 1, 1, 1))
        return;
    field_7e8->SetHelp_4A21B0(0x7670, -1);
    if (!M_4A5230(this, &field_7ec, 0x14, 0x6e, 0x258, 0x12c, 0xb))
        return;
    if (!M_4A55F0(&field_7f0, field_7ec, 0x14))
        return;
    field_7f0->SetHelp_4A21B0(0x7671, -1);
    if (!M_4A3D40(this, &field_7f4, 0xfa1, 0, 0x1e, 0x1b8, 0xb4, 0x1e, 0, 0, 0))
        return;
    if (!M_4A3D40(this, &field_7fc, 0x24c9, 0, 0xe6, 0x1b8, 0xb4, 0x1e, 0, 0, 0))
        return;
    if (!M_4A3D40(this, &field_7f8, 0xfa2, 0, 0x1ae, 0x1b8, 0xb4, 0x1e, 0, 0, 0))
        return;
    field_7f4->SetHelp_4A21B0(0x7531, -1);
    field_7f8->SetHelp_4A21B0(0x7532, -1);
    field_7f8->field_2a8 = 0x1b;
    field_7f8->field_2ac = 0;
    field_7f8->field_2b0 = 0;
    field_7f8->field_2b4 = 0;
    field_7fc->field_2ac = 0;
    field_7fc->field_2b0 = 0;
    field_7fc->field_2b4 = 0;
    field_7fc->field_2a8 = 0x2e;
    Fill_5002D0();
    if (!*(char*)field_7ec->M_4BCE80())
        field_7fc->M_4AF980(1);
    M_4A1DD0(field_7e8);
    list[0] = field_7e8;
    list[1] = field_7ec;
    list[2] = field_7f4;
    list[3] = field_7fc;
    list[4] = field_7f8;
    M_4A1FF0(list, 5);
    if (owned)
        sub_5F90B0(name);
}
#endif


class Td500210 {
public:
    void Other_500210();
};
MATCH_FUNC(0x5001F0)
C_vt625C48* C_vt625C48::D_5001F0(int flags)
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
