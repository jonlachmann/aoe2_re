#include "C_vt6242DC.hpp"
#include "sim/C_vt62C1E0.hpp"
#include <string.h>

extern "C" void __cdecl sub_5F90B0(void* p);                // free
extern void* __cdecl sub_5F8FF0(unsigned int n, int size);   // calloc
extern void __cdecl sub_499BC0(char** dst, char* a, char* b);  // *dst = a + b (new string)
extern void __cdecl sub_499C40(char** dst, char* s);           // *dst = strdup(s)

// The campaign file built by 0x4D4A30: a real ctor/dtor pair over the
// C_cluster_422460 object so `new` gets its EH state (the original allocates
// 0x20C bytes, 4 less than the C_cluster_422460 declaration).
class T4D4A30Cpn {
public:
    char pad_00[0x20c];
    T4D4A30Cpn(char* fname, char* title, int count, char** files, char** names); // 0x422560
    ~T4D4A30Cpn();                                                               // 0x462F00
};
#ifndef MATCHED_NATIVE
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);   // sprintf
struct T6242DCFind {
    unsigned attrib;
    long time_create, time_access, time_write;
    unsigned long size;
    char name[260];
};
extern "C" long __cdecl sub_5FEB15(const char* spec, T6242DCFind* fd);   // _findfirst
extern "C" int __cdecl sub_5FEBDF(long h, T6242DCFind* fd);              // _findnext
extern "C" char* __cdecl sub_5FCB40(char* d, const char* s, unsigned n); // strncpy
extern "C" int __cdecl sub_5FF7F0(const char* a, const char* b, unsigned n); // _strnicmp
#endif

class Td4d4480 {
public:
    void Other_4d4480();
};
class Sd4D4460 {
public:
    Sd4D4460* D_4D4460(int flags);
};
MATCH_FUNC(0x4D4460)
Sd4D4460* Sd4D4460::D_4D4460(int flags)
{
    ((Td4d4480*)this)->Other_4d4480();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4D4600 — refill the campaign drop-down with the "<dir>*.cpn" files (minus
// the 4-char extension; the bare "cam" file is skipped), then restore the
// focus chain (drop-down -> name box, screen -> drop-down, screen -> +0x810).
MATCH_FUNC(0x4D4600)
void C_vt6242DC::FillCampaigns_4D4600()
{
#ifndef MATCHED_NATIVE
    char buf[0x100];
    T6242DCFind fd;
    long h;
    int len;

    field_828->M_4B27F0(1);
    field_828->M_4B2AD0();
    sub_5FCE14(buf, "%s*.cpn", (char*)g_6645c4->field_24 + 0xe49);
    h = sub_5FEB15(buf, &fd);
    if (h != -1)
    {
        do
        {
            len = strlen(fd.name) - 4;
            sub_5FCB40(buf, fd.name, len);
            buf[len] = 0;
            if (sub_5FF7F0(buf, "cam", 3) != 0 || len != 4)
                field_828->M_4B2910(buf, 0);
        } while (sub_5FEBDF(h, &fd) != -1);
    }
    field_828->SetCurrChild_4A1DD0(field_808);
    SetCurrChild_4A1DD0(field_828);
    SetCurrChild_4A1DD0(field_810);
#endif
}

// 0x4D4710 — refill the available-scenarios list with the "<dir>*.scn" files
// (bulk-add mode on, extension stripped).
MATCH_FUNC(0x4D4710)
void C_vt6242DC::FillScenarios_4D4710()
{
#ifndef MATCHED_NATIVE
    char buf[0x100];
    T6242DCFind fd;
    long h;
    int len;

    field_7f8->field_174 = 1;
    field_7f8->M_4BD5E0();
    sub_5FCE14(buf, "%s*.scn", (char*)g_6645c4->field_24 + 0xd44);
    h = sub_5FEB15(buf, &fd);
    if (h != -1)
    {
        do
        {
            len = strlen(fd.name) - 4;
            sub_5FCB40(buf, fd.name, len);
            buf[len] = 0;
            field_7f8->Other_4BCF90((int)buf, 0, 0);
        } while (sub_5FEBDF(h, &fd) != -1);
    }
#endif
}

// 0x4D47E0 — load the open campaign's scenario names into the +0x7FC list.
MATCH_FUNC(0x4D47E0)
void C_vt6242DC::LoadCampaign_4D47E0()
{
    char** names;
    int n;
    int i;

    if (field_82c)
    {
        field_7fc->M_4BD5E0();
        n = field_82c->GetNames_4228F0(&names);
        if (names)
        {
            for (i = 0; i < n; i++)
            {
                field_7fc->Other_4BCF90((int)names[i], 0, 0);
                sub_5F90B0(names[i]);
            }
            sub_5F90B0(names);
        }
    }
}

// 0x4D4860 — every campaign scenario must exist in the available list; then
// remove them from it.
MATCH_FUNC(0x4D4860)
bool C_vt6242DC::CheckScenarios_4D4860()
{
    int n = field_7fc->M_4BCE40();
    int i;

    for (i = 0; i < n; i++)
        if (field_7f8->M_4BD430((char*)field_7fc->slot_71(i)) == -1)
            return false;
    for (i = 0; i < n; i++)
        field_7f8->M_4BD310(field_7f8->M_4BD430((char*)field_7fc->slot_71(i)));
    return true;
}

// 0x4D4A30 — save: build "<name>.cpn" from the edit box and the campaign list
// (display names + "<name>.scn" files), write it through the 0x422560 build
// ctor and delete it again, then refresh the campaign drop-down.
MATCH_FUNC(0x4D4A30)
void C_vt6242DC::Save_4D4A30()
{
    char* fname = 0;
    char* name;
    char** disp;
    char** files;
    int n;
    int i;
    T4D4A30Cpn* cpn;

    g_6645c4->Hook_421E60();
    if (!M_4D5340())
        return;
    name = field_808->GetText_4B32E0();
    if (name)
    {
        if (*name == 0 || *name == ' ')
        {
            M_4A5CE0(0x2bcc, 0, 0x1c2, 0x64, 1);
            return;
        }
        sub_499BC0(&fname, name, ".cpn");
        n = field_7fc->M_4BCE40();
        if (n > 0)
        {
            disp = (char**)sub_5F8FF0(n, 4);
            files = (char**)sub_5F8FF0(n, 4);
            for (i = 0; i < n; i++)
            {
                sub_499C40(&disp[i], (char*)field_7fc->slot_71(i));
                sub_499C40(&files[i], (char*)field_7fc->slot_71(i));
                sub_499BC0(&files[i], files[i], ".scn");
            }
            cpn = new T4D4A30Cpn(fname, name, n, files, disp);
            field_82c = (C_cluster_422460*)cpn;
            delete cpn;
            field_82c = 0;
            for (i = 0; i < n; i++)
            {
                sub_5F90B0(disp[i]);
                sub_5F90B0(files[i]);
            }
            sub_5F90B0(disp);
            sub_5F90B0(files);
        }
        else
            M_4A5CE0(0x2bcb, 0, 0x1c2, 0x64, 1);
        sub_5F90B0(fname);
        FillCampaigns_4D4600();
        g_6645c4->M_421A50();
    }
    field_7e4 = 0;
}

// 0x4D4C60 — move the selected available scenario into the campaign list.
MATCH_FUNC(0x4D4C60)
void C_vt6242DC::Add_4D4C60()
{
    char* t = (char*)field_7f8->M_4BD490();
    if (t && *t)
    {
        field_7fc->Other_4BCF90((int)t, 0, 0);
        field_7fc->M_4BCEB0(field_7fc->M_4BD430(t));
        field_7f8->M_4BD310(field_7f8->M_4BD3E0());
        field_7fc->Hook_4B60B0(1, field_7fc->M_4BD3E0(), 1);
    }
    field_7e4 = 1;
}

// 0x4D4CE0 — move the selected campaign scenario back to the available list.
MATCH_FUNC(0x4D4CE0)
void C_vt6242DC::Remove_4D4CE0()
{
    char* t = (char*)field_7fc->M_4BD490();
    if (t && *t)
    {
        field_7f8->Other_4BCF90((int)t, 0, 0);
        field_7f8->M_4BCEB0(field_7f8->M_4BD430(t));
        field_7fc->M_4BD310(field_7fc->M_4BD3E0());
        field_7f8->Hook_4B60B0(1, field_7f8->M_4BD3E0(), 1);
    }
    field_7e4 = 1;
}

// 0x4D4D60 — move the selected campaign scenario one row up.
MATCH_FUNC(0x4D4D60)
void C_vt6242DC::MoveUp_4D4D60()
{
    if (field_7fc->M_4BD3E0() > 0)
    {
        char* t = (char*)field_7fc->M_4BD490();
        if (t && *t)
        {
            field_7fc->M_4BD000(field_7fc->M_4BD3E0() - 1, (int)t, 0, 0);
            field_7fc->M_4BD310(field_7fc->M_4BD3E0() + 1);
            field_7fc->M_4BCEB0(field_7fc->M_4BD3E0() - 1);
            field_7fc->Hook_4B60B0(1, field_7fc->M_4BD3E0(), 1);
        }
        field_7e4 = 1;
    }
}

// 0x4D4E00 — move the selected campaign scenario one row down.
MATCH_FUNC(0x4D4E00)
void C_vt6242DC::MoveDown_4D4E00()
{
    int last = field_7fc->M_4BCE40() - 1;
    if (field_7fc->M_4BD3E0() < last)
    {
        char* t = (char*)field_7fc->M_4BD490();
        if (t && *t)
        {
            field_7fc->M_4BD000(field_7fc->M_4BD3E0() + 2, (int)t, 0, 0);
            field_7fc->M_4BD310(field_7fc->M_4BD3E0());
            field_7fc->M_4BCEB0(field_7fc->M_4BD3E0() + 1);
            field_7fc->Hook_4B60B0(1, field_7fc->M_4BD3E0(), 1);
        }
        field_7e4 = 1;
    }
}
