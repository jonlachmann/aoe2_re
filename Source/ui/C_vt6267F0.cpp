// C_vt6267F0 — panel_ez screen with vtable 0x6267F0 (87 slots). Deleting dtor
// 0x51C770 (slot 0) runs the dtor body 0x51C810; 0x51CE40 is called by its
// 0x51C990/0x51CA70 methods.
#include "Function.hpp"
#include "ui/C_vt6267F0.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "ui/C_cluster_49F630.hpp"
#include <string.h>

extern void __cdecl sub_5F90B0(void* p);

#ifndef MATCHED_NATIVE
typedef int (__cdecl *Sprintf2_51CD10)(char* dst, const char* fmt, char* a);
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);   // sprintf
struct T51CD10Find {
    unsigned attrib;
    long time_create, time_access, time_write;
    unsigned long size;
    char name[260];
};
extern "C" long __cdecl sub_5FEB15(const char* spec, T51CD10Find* fd);   // _findfirst
extern "C" int __cdecl sub_5FEBDF(long h, T51CD10Find* fd);              // _findnext
extern "C" char* __cdecl sub_5FCB40(char* d, const char* s, unsigned n); // strncpy
extern "C" int __cdecl sub_5FF7F0(const char* a, const char* b, unsigned n); // strncmp
#endif

class Td51c810 {
public:
    void Other_51c810();
};
class Sd51C770 {
public:
    Sd51C770* D_51C770(int flags);
};
MATCH_FUNC(0x51C770)
Sd51C770* Sd51C770::D_51C770(int flags)
{
    ((Td51c810*)this)->Other_51c810();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x51C790 — clear the child pointers/state (+0x844 = -1).
MATCH_FUNC(0x51C790)
void C_vt6267F0::Reset_51C790()
{
    field_844 = -1;
    field_7e4 = 0;
    field_7e8 = 0;
    field_7ec = 0;
    field_800 = 0;
    field_804 = 0;
    field_808 = 0;
    field_80c = 0;
    field_810 = 0;
    field_814 = 0;
    field_818 = 0;
    field_82c = 0;
    field_830 = 0;
    field_838 = 0;
    field_83c = 0;
    field_840 = 0;
    field_848 = 0;
    field_84c = 0;
}

// 0x51C810 — dtor: release the child panels (0x4A2120), free the +0x80C
// string table and +0x810, then the screen base dtor 0x4B9B50. Written as an
// address-suffixed dtor view over a local vptr-carrying base (like 0x503E00).
class B51C810 {
public:
    virtual void vslot_00(int a1);
    ~B51C810();                   // 0x4B9B50
    void Destroy_4A2120(void* slot);
    char pad_04[0x7e4 - 4];
};
class C_vt6267F0_51C810 : public B51C810 {
public:
    virtual void vslot_00(int a1);
    ~C_vt6267F0_51C810();
    void* field_7e4;              // +0x7E4
    void* field_7e8;              // +0x7E8
    void* field_7ec;              // +0x7EC
    char pad_7f0[0x800 - 0x7f0];
    void* field_800;              // +0x800
    void* field_804;              // +0x804
    int field_808;                // +0x808
    void** field_80c;             // +0x80C
    void* field_810;              // +0x810
    int field_814;                // +0x814
    void* field_818;              // +0x818
    char pad_81c[0x82c - 0x81c];
    void* field_82c;              // +0x82C
    void* field_830;              // +0x830
    void* field_834;              // +0x834
    void* field_838;              // +0x838
    void* field_83c;              // +0x83C
    void* field_840;              // +0x840
    int field_844;                // +0x844
    void* field_848;              // +0x848
    void* field_84c;              // +0x84C
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x51C810)
C_vt6267F0_51C810::~C_vt6267F0_51C810()
{
    Destroy_4A2120(&field_7e4);
    Destroy_4A2120(&field_7e8);
    Destroy_4A2120(&field_7ec);
    Destroy_4A2120(&field_800);
    Destroy_4A2120(&field_804);
    Destroy_4A2120(&field_818);
    Destroy_4A2120(&field_82c);
    Destroy_4A2120(&field_830);
    Destroy_4A2120(&field_838);
    Destroy_4A2120(&field_83c);
    Destroy_4A2120(&field_840);
    if (field_80c)
    {
        for (int i = 0; i < field_808; i++)
        {
            if (field_80c[i])
            {
                sub_5F90B0(field_80c[i]);
                field_80c[i] = 0;
            }
        }
        sub_5F90B0(field_80c);
        field_80c = 0;
    }
    if (field_810)
    {
        sub_5F90B0(field_810);
        field_810 = 0;
    }
    Destroy_4A2120(&field_848);
    Destroy_4A2120(&field_84c);
}
#endif

// 0x51C990 — slot +0x4C (tick): fill the list on the first tick, re-activate
// the game object, re-find the MP setup screen when asked, tick it, then the
// base tick.
MATCH_FUNC(0x51C990)
int C_vt6267F0::Tick_51C990()
{
    if (!field_814)
    {
        Fill_51CD10();
        M_51CE40();
        field_814 = 1;
        Tabs_51CF50();
        SetCurrChild_4A1DD0(field_800);
    }
    if (g_6645c4->field_200 == 0)
        g_6645c4->Hook_421EC0();
    if (field_834 && field_850)
    {
        field_850 = 0;
        field_834 = (C_vt621F6C*)g_66EA48.M_49F630("MP Setup Screen");
    }
    if (field_834)
        field_834->slot_19();
    return M_4A1160();
}

// 0x51CA30 — slot +0x64: offer the message to the MP setup screen first.
MATCH_FUNC(0x51CA30)
int C_vt6267F0::Msg_51CA30(unsigned a4, int a5)
{
    int r;
    if (!field_834 || !(r = field_834->slot_25(a4, a5)))
        r = M_4364F0(a4, a5);
    return r;
}

// 0x51CA70 — slot +0xC4 (child notify): OK loads the selected scenario (or
// reports it to the MP setup screen), cancel returns to the MP setup screen
// or the main menu, help opens help; list double click = OK, selection
// change updates the selection.
class T51CA70Menu {
public:
    T51CA70Menu();                // 0x4EB4B0
    char pad_00[0xd2c];
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x51CA70)
int C_vt6267F0::Notify_51CA70(C_vt621F6C* who, int code, int a3, int a4)
{
    if (who && field_814)
    {
        if (who == field_838 && code == 1)
        {
            SetCurrChild_4A1DD0(field_800);
            Apply_51CEC0();
            if (g_6645c4->Get9AA_4217C0())
            {
                g_6645c4->Hook_421E60();
                C_vt621F6C* mp = (C_vt621F6C*)g_66EA48.M_49F630("MP Setup Screen");
                if (mp)
                    mp->slot_49(this, 1, 0, 0);
                g_66EA48.M_49F770("MP Setup Screen", 0);
                g_66EA48.M_49F960("Select Scenario Screen");
                return 1;
            }
            g_6645c4->ClearCA_421D40();
            if (g_6645c4->M_5B8260(g_6645c4->Ptr9A9_4217A0(), 0))
                g_66EA48.M_49F960("Select Scenario Screen");
            return 1;
        }
        if (who == field_83c && code == 1)
        {
            g_6645c4->Hook_421E60();
            if (g_6645c4->Get9AA_4217C0())
            {
                C_vt621F6C* mp = (C_vt621F6C*)g_66EA48.M_49F630("MP Setup Screen");
                if (mp)
                    mp->slot_49(this, 2, 0, 0);
                g_66EA48.M_49F770("MP Setup Screen", 0);
                g_66EA48.M_49F960("Select Scenario Screen");
                return 1;
            }
            SetCurrChild_4A1DD0(field_800);
            new T51CA70Menu;
            g_66EA48.M_49F770("Main Menu", 0);
            g_66EA48.M_49F960("Select Scenario Screen");
            return 1;
        }
        if (who == field_840 && code == 1)
        {
            g_6645c4->M_41F5F0();
            return 1;
        }
        if (who == field_800)
        {
            if (code == 3)
            {
                slot_49(field_838, 1, 0, 0);
                return 1;
            }
            if (code == 1)
            {
                M_51CE40();
                Tabs_51CF50();
                return 1;
            }
        }
    }
    return M_4A6360((T4A6360Panel*)who, code, a3, a4);
}

// 0x51CD10 — fill the list with the scenario names ("<dir>*.scn" without the
// extension), skipping "aoecomb" and names starting with "default".
MATCH_FUNC(0x51CD10)
void C_vt6267F0::Fill_51CD10()
{
    long h;
    char buf[260];
    T51CD10Find fd;
    field_800->M_4BD5E0();
    field_800->field_174 = 1;
    ((Sprintf2_51CD10)sub_5FCE14)(buf, "%s*.scn", (char*)g_6645c4->field_24 + 0xd44);
    h = sub_5FEB15(buf, &fd);
    if (h != -1)
    {
        do
        {
            int len = strlen(fd.name) - 4;
            sub_5FCB40(buf, fd.name, len);
            buf[len] = 0;
            if (strcmp(buf, "aoecomb") && sub_5FF7F0(buf, "default", 7))
                field_800->Other_4BCF90((int)buf, 0, 0);
        } while (sub_5FEBDF(h, &fd) != -1);
    }
}
#endif

// sub_51CE40 (VA 0x51CE40) - member: field_844 <- M_4BD3E0() of the object at
// +0x800.
MATCH_FUNC(0x51CE40)
void C_vt6267F0::M_51CE40()
{
    field_844 = field_800->M_4BD3E0();
}

// 0x51CE60 — select the current scenario name (game +0x9A9) in the list.
MATCH_FUNC(0x51CE60)
void C_vt6267F0::Select_51CE60()
{
    field_844 = -1;
    int i = field_800->M_4BD430(g_6645c4->Ptr9A9_4217A0());
    if (i != -1)
    {
        field_800->Hook_4B60B0(1, i, 1);
        field_844 = i - 1;
        return;
    }
    field_800->Hook_4B60B0(1, 0, 1);
}

// 0x51CEC0 — store the selected scenario name in the game object; for a
// multiplayer game also take the drop-down's choice and reset the options.
MATCH_FUNC(0x51CEC0)
void C_vt6267F0::Apply_51CEC0()
{
    g_6645c4->M_421A80((char*)field_800->M_4BD490());
    if (g_6645c4->Get9A9_4217B0())
    {
        g_6645c4->Set9BE_421C20(field_84c->M_4B2A90());
        g_6645c4->Set_422330(field_84c->M_4B2A90());
        g_6645c4->Set928_421A60(1);
        g_6645c4->SetByte_5BB1E0(0);
        g_6645c4->SetByte_5BB1F0(0);
        g_6645c4->Set9D4_421AB0(0);
    }
}

// 0x51CF50 — link the tab ring: list, [drop-down], OK, cancel; then focus
// the OK button unless a child already has the focus.
MATCH_FUNC(0x51CF50)
void C_vt6267F0::Tabs_51CF50()
{
    C_vt621F6C* ring[5];
    ring[0] = field_800;
    int n = 1;
    if (field_84c)
    {
        ring[1] = field_84c;
        n = 2;
    }
    ring[n++] = field_838;
    ring[n++] = field_83c;
    slot54_4A1FF0(ring, n);
    if (!field_3c || !((C_vt621F6C*)field_3c)->field_6c)
        SetCurrChild_4A1DD0(field_838);
}

// 0x51CFC0 — slot +0xD0 (focus): on activation re-find the MP setup screen on
// the next tick; then the base handler.
MATCH_FUNC(0x51CFC0)
void C_vt6267F0::Focus_51CFC0(int on)
{
    if (on)
        field_850 = 1;
    M_4B9BB0(on);
}
