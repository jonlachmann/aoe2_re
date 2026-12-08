#include "C_vt624614.hpp"
#include "sim/C_vt62C1E0.hpp"
#include "sim/C_cluster_520CE0.hpp"

extern "C" void __cdecl sub_5F90B0(void* p);                  // free
extern void* __cdecl sub_5F8FF0(unsigned int n, int size);     // calloc
#ifndef MATCHED_NATIVE
extern int __cdecl sub_5FCE14(char* dst, const char* fmt, ...);    // sprintf
extern "C" int __cdecl sub_5FDCD4(const char* path, int flags, ...); // _open
extern "C" int __cdecl sub_5FDFB5(int fh, int off, int whence);     // _lseek
extern "C" int __cdecl sub_5FDFA4(int fh);                          // _tell
extern "C" int __cdecl sub_5FDADE(int fh, void* buf, int n);        // _read
extern "C" void __cdecl sub_5FDA2B(int fh);                         // _close
#endif

// 0x4D6120 — the credits screen constructor ("Credits Screen", vtable
// 0x624614). Written as the ctor of an address-suffixed view over a local
// screen base (ctor 0x4B9B30 / dtor 0x4B9B50 = EH state 0), like 0x4EB4B0.
// Reads data\list.cr, picks the scroll delay/step from the registry
// "Processor Speed" value, creates the centred credits list (0x4D6930),
// loads credits2/3.slp and starts the credits music.
extern char g_vt_624614;
extern void* g_66451c;
class T4D6120Reg { public: int M_4BE080(int a1, char* name); };
struct T4D6120Font { int f0, f4, f8; };
class T4D6120List {               // C_scr_cred, 0x1C4 bytes
public:
    T4D6120List(void* parent, int area, int x, int y, int w, int h, int delay,
                int step, int f0, int f4, int f8, char* text);      // 0x4D6930
    char pad_00[0x1c4];
};
class TScr4D6120 {
public:
    TScr4D6120(char* name);       // 0x4B9B30
    ~TScr4D6120();                // 0x4B9B50
    int M_4B9B60(int a1, char* a2, int a3, int a4);
    void SetF8_4A3410(int a, int b);
    char pad_00[0x14];
    int field_14;                 // +0x14 width
    int field_18;                 // +0x18 height
    char pad_1c[0x20 - 0x1c];
    int field_20;                 // +0x20 draw area
    char pad_24[0xdc - 0x24];
    int field_dc;                 // +0xDC error flag
    char pad_e0[0x208 - 0xe0];
    T51E7F0Entry* field_208;      // +0x208 background picture
    char pad_20c[0x7e4 - 0x20c];
};
class C_vt624614_4D6120 : public TScr4D6120 {
public:
    C_vt624614_4D6120();
    T4D6120List* field_7e4;       // +0x7E4
    int field_7e8;
    int field_7ec;
    int field_7f0;
    int field_7f4;
    int field_7f8;
    char pad_7fc[0xc00 - 0x7fc];
    T51E7F0Entry* field_c00[3];   // +0xC00
    int field_c0c[4];             // +0xC0C
    int field_c1c;                // +0xC1C
    int field_c20;                // +0xC20
    int field_c24;                // +0xC24
};
#ifndef MATCHED_NATIVE
MATCH_FUNC(0x4D6120)
C_vt624614_4D6120::C_vt624614_4D6120() : TScr4D6120("Credits Screen")
{
    char name[16];
    char* text;
    int fh;
    int size;
    T4D6120Font* font;
    int delay;
    int step;
    int r;
    int i;
    int dd;

    *(void**)this = &g_vt_624614;
    field_7e4 = 0;
    field_7e8 = 1;
    field_7ec = 1;
    field_7f0 = 0;
    field_7f4 = 0;
    field_7f8 = 1;
    field_c1c = 1;
    field_c20 = 0;
    field_c24 = -1;
    for (i = 0; i < 7; i++)
        (&field_c00[0])[i] = 0;
    dd = g_6645c4->field_6c;
    if (!M_4B9B60(dd, "scr_cred", 0xc38b, 1))
    {
        field_dc = 1;
        return;
    }
    SetF8_4A3410(0x320, 0x258);
    text = 0;
    fh = sub_5FDCD4("data\\list.cr", 0x8000);
    if (fh != -1)
    {
        sub_5FDFB5(fh, 0, 2);
        size = sub_5FDFA4(fh);
        text = (char*)sub_5F8FF0(size + 1, 0x400);
        if (text)
        {
            sub_5FDFB5(fh, 0, 0);
            sub_5FDADE(fh, text, size);
        }
        sub_5FDA2B(fh);
    }
    font = (T4D6120Font*)g_6645c4->Entry_41F6A0(0x1f);
    delay = 0x2f;
    step = 2;
    r = ((T4D6120Reg*)g_66451c)->M_4BE080(0, "Processor Speed");
    if (r != -1)
    {
        if (r < 0xd2)
        {
            delay = 0x8d;
            step = 6;
        }
        else if (r < 0x136)
        {
            delay = 0x5e;
            step = 4;
        }
    }
    field_7e4 = new T4D6120List(this, field_20, field_14 / 2 - 200, field_18 / 2 - 150,
                                400, 300, delay, step, font->f0, font->f4, font->f8, text);
    if (text)
        sub_5F90B0(text);
    field_c00[0] = field_208;
    for (i = 1; i < 3; i++)
    {
        sub_5FCE14(name, "credits%d.slp", i + 1);
        field_c00[i] = new T51E7F0Entry(name, i + 0xc3eb);
    }
    if (g_6645c4->field_90)
        field_c24 = g_6645c4->field_90->M_521090((int)"stream\\credits.mp3", 0, 0, 1);
}
#endif

class Td4d63f0 {
public:
    void Other_4d63f0();
};
class Sd4D63D0 {
public:
    Sd4D63D0* D_4D63D0(int flags);
};
MATCH_FUNC(0x4D63D0)
Sd4D63D0* Sd4D63D0::D_4D63D0(int flags)
{
    ((Td4d63f0*)this)->Other_4d63f0();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

// 0x4D64A0 — call cleanup helper and report success; five stacked arguments.
class T4D6810 {
public:
    void Other_4D6810();
};
class S4D64A0 {
public:
    int M_4D64A0(int a1, int a2, int a3, int a4, int a5);
};
MATCH_FUNC(0x4D64A0)
int S4D64A0::M_4D64A0(int a1, int a2, int a3, int a4, int a5)
{
    ((T4D6810*)this)->Other_4D6810();
    return 1;
}


