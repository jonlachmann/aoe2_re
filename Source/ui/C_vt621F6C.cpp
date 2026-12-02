#include "C_vt621F6C.hpp"
#include "matched_mem.h"
#include "C_vt621F64.hpp"
#include "C_cluster_4A3BB0.hpp"

// 0x4A0270 — default constructor of the 0x621F6C base object. Zero every
// scalar in the binary store order, set +0x38 = 2, +0x6C/+0x7C/+0x80/+0x88 = 1,
// +0xC0 = 0xFA, install the vtable word 0x621F6C at +0, then set
// +0xE8/+0xEC = -1 and return this. The +0x90..+0x9C block and the +0xF0..+0xF6
// bytes are stored out of numeric order (as observed).
MATCH_FUNC(0x4A0270)
C_vt621F6C_4A0270::C_vt621F6C_4A0270()
{
    field_04 = 0;
    field_08 = 0;
    field_0c = 0;
    field_10 = 0;
    field_14 = 0;
    field_18 = 0;
    field_1c = 0;
    field_20 = 0;
    field_34 = 0;
    field_38 = 2;
    field_3c = 0;
    field_40 = 0;
    field_44 = 0;
    field_48 = 0;
    field_4c = 0;
    field_50 = 0;
    field_54 = 0;
    field_58 = 0;
    field_5c = 0;
    field_60 = 0;
    field_64 = 0;
    field_68 = 0;
    field_6c = 1;
    field_70 = 0;
    field_74 = 0;
    field_78 = 0;
    field_7c = 1;
    field_80 = 1;
    field_88 = 1;
    field_8c = 0;
    field_a0 = 0;
    field_a4 = 0;
    field_a8 = 0;
    field_ac = 0;
    field_b0 = 0;
    field_b4 = 0;
    field_b8 = 0;
    field_bc = 0;
    field_c4 = 0;
    field_c8 = 0;
    field_cc = 0;
    field_d0 = 0;
    field_d4 = 0;
    field_d8 = 0;
    field_dc = 0;
    field_e0 = 0;
    field_e4 = 0;
    field_f0 = 0;
    field_f1 = 0;
    field_f2 = 0;
    field_f3 = 0;
    field_f4 = 0;
    field_f5 = 0;
    field_f6 = 0;
    field_90 = 0;
    field_94 = 0;
    field_98 = 0;
    field_9c = 0;
    field_c0 = 0xfa;
    field_00 = 0x621f6c;
    field_e8 = -1;
    field_ec = -1;
}

// 0x4B9F70 — C_pnl_txt constructor. Call the base ctor at 0x4A0270 (installing
// the 0x621F6C base vtable), zero the +0xF8..+0x1A4 extension in the observed
// order, then install the C_pnl_txt vtable 0x623318 at +0 and set +0xF2 = 1.
MATCH_FUNC(0x4B9F70)
C_pnl_txt_4B9F70::C_pnl_txt_4B9F70()
{
    field_f8 = 0;
    field_fc = 0;
    field_fe = 0;
    field_100 = 0;
    field_102 = 0;
    field_104 = 0;
    field_106 = 0;
    field_118 = 0;
    field_11c = 0;
    field_120 = 0;
    field_124 = 0;
    field_128 = 7;
    field_12c = 0;
    field_130 = 2;
    field_134 = 2;
    field_138 = 0xffffff;
    field_13c = 0;
    field_140 = 0xffff;
    field_144 = 0;
    field_148 = 0;
    field_14c = 0;
    field_150 = 0;
    field_154 = 0;
    field_158 = 0;
    field_15c = 0;
    field_160 = 0;
    field_162 = 0;
    field_164 = 0;
    field_16c = 0;
    field_170 = 0;
    field_174 = 0;
    field_178 = 0;
    field_17c = 0;
    field_180 = 0;
    field_184 = 0;
    field_188 = 0;
    field_18c = 0;
    field_18d = 0;
    field_18e = 0;
    field_18f = 0;
    field_190 = 0;
    field_191 = 0;
    field_194 = 0;
    field_198 = 0;
    field_19c = 0;
    field_1a4 = 0;
    field_80 = 0;
    field_108 = 0;
    field_10c = 0;
    field_110 = 0;
    field_114 = 0;
    field_168 = 0xff;
    field_00 = 0x623318;
    field_f2 = 1;
}

// Minimal owners of the callees reached at the end of the ctor. Both bodies are
// already matched elsewhere (0x4A2070, 0x49F650); only the mangled symbols are
// needed here so the relocatable calls resolve.
class C_TRIBE_Screen_Options {
public:
    void M_4A2070(char* a1);
    int M_4A0460(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
};
class C_cluster_49F630 {
public:
    int M_49F650(void* key, int a2, int a3);
};

// 0x4A00E0 — one-argument constructor of the 0x621F6C base object. Same
// zero-init sequence and defaults as the default ctor, but also clears +0x84,
// installs the vtable at +0, calls M_4A2070(a1) on this object, sets
// +0xE8/+0xEC = -1 and +0xF7 = 0, then, when the +0x1C name pointer is
// non-empty, inserts this object into the 0x66EA48 list through 0x49F650.
MATCH_FUNC(0x4A00E0)
C_vt621F6C_4A00E0::C_vt621F6C_4A00E0(char* a1)
{
    field_04 = 0;
    field_08 = 0;
    field_0c = 0;
    field_10 = 0;
    field_14 = 0;
    field_18 = 0;
    field_1c = 0;
    field_20 = 0;
    field_34 = 0;
    field_38 = 2;
    field_3c = 0;
    field_40 = 0;
    field_44 = 0;
    field_48 = 0;
    field_4c = 0;
    field_50 = 0;
    field_54 = 0;
    field_58 = 0;
    field_5c = 0;
    field_60 = 0;
    field_64 = 0;
    field_68 = 0;
    field_6c = 1;
    field_70 = 0;
    field_74 = 0;
    field_78 = 0;
    field_7c = 1;
    field_80 = 1;
    field_84 = 0;
    field_88 = 1;
    field_8c = 0;
    field_a0 = 0;
    field_a4 = 0;
    field_a8 = 0;
    field_ac = 0;
    field_b0 = 0;
    field_b4 = 0;
    field_b8 = 0;
    field_bc = 0;
    field_c0 = 0xfa;
    field_c4 = 0;
    field_c8 = 0;
    field_cc = 0;
    field_d0 = 0;
    field_d4 = 0;
    field_d8 = 0;
    field_dc = 0;
    field_e0 = 0;
    field_e4 = 0;
    field_f0 = 0;
    field_f1 = 0;
    field_f2 = 0;
    field_f3 = 0;
    field_f4 = 0;
    field_f5 = 0;
    field_f6 = 0;
    field_00 = 0x621f6c;
    field_90 = 0;
    field_94 = 0;
    field_98 = 0;
    field_9c = 0;
    ((C_TRIBE_Screen_Options*)this)->M_4A2070(a1);
    field_e8 = -1;
    field_ec = -1;
    field_f7 = 0;
    if (field_1c != 0 && *(char*)field_1c != 0)
        ((C_cluster_49F630*)0x66ea48)->M_49F650((void*)this, 0, 0);
}

// Minimal owner of the 0x4A2AC0 setup method (the full 0x622060 class is still
// lifted); only the mangled symbol is needed so the relocatable call matches.
class T4A6360Panel;
class C_vt622060 {
public:
    void M_4A2AC0();
    void M_4A2C70();
    int M_4A23E0(int a1, int a2, char* a3, int a4, int a5,
                 int a6, int a7, int a8, int a9, int a10);
    int M_4A3430(char* Str, int FileHandle);
    int M_4A35A0(char* Str, int FileHandle);
    int M_4A3760(char* String1, int Delimiter);
    int M_4A3370(int a1, int a2, int a3, int a4, int a5);
    int M_4A6290(char a1, int a2, int a3);
    int M_4A6360(T4A6360Panel* a1, int a2, int a3, int a4);
    int M_4A6570(int a1, int a2, int a3, int a4);
    int M_4A16C0(int a1, int a2, int a3, int a4, int a5);
    void M_4A6160(int a1, char* a2, int a3, int a4, int a5);
    int M_4A1BE0(T4A6360Panel* a1, int a2, int a3, int a4);
    int M_4A1830(int a1, int a2, int a3, int a4);
};

// The 0x51E7F0 0x1C-byte entry object reached by the allocation path. Only the
// layout and the ctor/dtor symbols are needed here; the original ctor and the
// matched destructor 0x51EAE0 live in their own TUs.
class T4B83D0Obj214 {
public:
    int field_00;
    int field_04;
    void* field_08;
    void* field_0c;
    char pad_10[0x18 - 0x10];
    int field_18;
    void M_51EAE0();
};

class T51E7F0Entry {
public:
    int field_0;
    int field_4;
    void* field_8;
    void* field_c;
    void* field_10;
    unsigned char field_14;
    char pad_15[0x18 - 0x15];
    int field_18;
    T51E7F0Entry(char* a1, int a2);
    ~T51E7F0Entry();
};

struct T45F5C0Entry {
    unsigned char r, g, b, flags;
};

class T49FB60 {
public:
    int Hook_49FB60(void* a1, int a2, int a3);
};

extern int (__stdcall *cv_61C05C)(void* a1, int a2, int a3, void* a4);
extern int __cdecl sub_5FF460(char* a1, char* a2);
extern char* __cdecl sub_5FEE50(char* a1, int a2);
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);
extern void __cdecl sub_5F90B0(int a1);

// 0x4A2370 — one-argument constructor of the 0x622060-vtable object. Forward
// a1 to the base constructor at 0x4A00E0 (which installs the 0x621F6C base
// vtable), install the derived vtable word 0x622060 at +0, then run the
// 0x4A2AC0 setup on this object and return this.
MATCH_FUNC(0x4A2370)
C_vt622060_4A2370::C_vt622060_4A2370(char* a1)
    : C_vt621F6C_4A00E0(a1)
{
    *(int*)((char*)this + 0) = 0x622060;
    ((C_vt622060*)this)->M_4A2AC0();
}

// 0x4A2C00 — release the 0x622060 object: reinstall the derived vtable word,
// run the 0x4A2C70 teardown (which frees the +0x480/+0x478/+0x208.. owned
// blocks) and let the base destructor at 0x4A03B0 finish. Carries the dtor
// address in the class name so the VC6 destructor symbol is byte-comparable.
class C_vt622060_4A2C00 : public C_vt621F6C_4A00E0 {
public:
    ~C_vt622060_4A2C00();
};
class T4A2C00Node {
public:
    virtual void vslot_00(int a1);
};
WIP_FUNC(0x4A2C00)
C_vt622060_4A2C00::~C_vt622060_4A2C00()
{
    *(int*)((char*)this + 0) = 0x622060;
    ((C_vt622060*)this)->M_4A2C70();
    int* head;
    while ((head = (int*)field_58) != 0)
    {
        T4A2C00Node* n = *(T4A2C00Node**)head;
        if (n)
            n->vslot_00(1);
    }
}

// Owners of the callees reached by 0x4A23E0. The bodies live in other TUs
// (free_ui.cpp, C_TRIBE_Screen_Options.cpp); only the symbols are needed.
class S4A33C0 {
public:
    void M_4A33C0(char* a1, int a2);
};
class S4ASetBulk {
public:
    void SetInt_4A38F0(int v);
    void SetInt_4A3900(int v);
    void SetInt_4A3910(int v);
    void SetInt_4A39E0(int v);
    int M_4A38A0(char* a1, int a2);
};
class S4A3710 {
public:
    void M_4A3710(int a1, int a2);
};
class S4A3920 {
public:
    void Set_4A3920(unsigned char a, unsigned char b, unsigned char c,
                    unsigned char d, unsigned char e, unsigned char f);
};
class S4A3960 {
public:
    void Set_4A3960(int a, int b);
    void Set_4A3980(int a, int b);
    void Set_4A39A0(int a, int b);
    void Set_4A39C0(int a, int b);
};
class S4A39F0 {
public:
    void M_4A39F0(char* a1, int a2);
};
class S4A3A50 {
public:
    int M_4A3A50(char* a1, int a2);
};
// The virtual slots 0x4A23E0 calls on itself: +0x18 (13 args) and +0x100.
class T4A23E0Vt {
public:
    virtual void slot_000();
    virtual void slot_004();
    virtual void slot_008();
    virtual void slot_00c();
    virtual void slot_010();
    virtual void slot_014();
    virtual void slot_018(int a1, int a2, int a3, int a4, int a5, int a6,
                          int a7, int a8, int a9, int a10, int a11, int a12,
                          int a13);
    virtual void slot_01c(); virtual void slot_020(); virtual void slot_024();
    virtual void slot_028(); virtual void slot_02c(); virtual void slot_030();
    virtual void slot_034(); virtual void slot_038(); virtual void slot_03c();
    virtual void slot_040(); virtual void slot_044(); virtual void slot_048();
    virtual void slot_04c(); virtual void slot_050(); virtual void slot_054();
    virtual void slot_058(); virtual void slot_05c(); virtual void slot_060();
    virtual void slot_064(); virtual void slot_068(); virtual void slot_06c();
    virtual void slot_070(); virtual void slot_074(); virtual void slot_078();
    virtual void slot_07c(); virtual void slot_080(); virtual void slot_084();
    virtual void slot_088(); virtual void slot_08c(); virtual void slot_090();
    virtual void slot_094(); virtual void slot_098(); virtual void slot_09c();
    virtual void slot_0a0(); virtual void slot_0a4(); virtual void slot_0a8();
    virtual void slot_0ac(); virtual void slot_0b0(); virtual void slot_0b4();
    virtual void slot_0b8(); virtual void slot_0bc(); virtual void slot_0c0();
    virtual void slot_0c4(); virtual void slot_0c8(); virtual void slot_0cc();
    virtual void slot_0d0(); virtual void slot_0d4(); virtual void slot_0d8();
    virtual void slot_0dc(); virtual void slot_0e0(); virtual void slot_0e4();
    virtual void slot_0e8(); virtual void slot_0ec(); virtual void slot_0f0();
    virtual void slot_0f4(); virtual void slot_0f8(); virtual void slot_0fc();
    virtual void slot_100(int w, int h);
};
// The parent panel: only its +0x18/+0x1C extent is read.
struct T4A23E0Parent {
    char pad_00[0x18];
    int width;   // +0x18
    int height;  // +0x1C
};

extern int __cdecl sub_4BE490(int a1, int a2, int* a3, int* a4);
extern int __cdecl sub_5FCD56(char* str, char* fmt, ...);
extern int __cdecl sub_5FDCD4(char* path, int flags);
extern int __cdecl sub_5FDFB5(int fh, int off, int whence);
extern int __cdecl sub_5FDFA4(int fh);
extern void* __cdecl sub_5F8FF0(int n, int size);
extern int __cdecl sub_5FDADE(int fh, void* buf, int n);
extern int __cdecl sub_5FDA2B(int fh);

#define RGB_4A23E0(r, g, b) \
    ((int)(((unsigned char)(r) | ((unsigned short)((unsigned char)(g)) << 8)) | \
           (((unsigned int)(unsigned char)(b)) << 16)))

// 0x4A23E0 — panel setup from an info script. Store a10 at +0x484, set the
// name/id (0x4A33C0), size the panel (full parent extent when a5, else
// a8 x a9 centred on the parent when a6/a7 are -1), run the 0x4A0460 base
// init and the +0x100 resize, then read the info text: "<name>.sin" from disk
// when +0x204 is -1, else the 'bina' resource +0x204. sscanf it into the three
// resolution background pairs, palette, cursor, the +0x460/+0x464 shade, the
// two string tables, the scalars and six colour pairs, and apply them.
MATCH_FUNC(0x4A23E0)
int C_vt622060::M_4A23E0(int a1, int a2, char* a3, int a4, int a5,
                         int a6, int a7, int a8, int a9, int a10)
{
    char label[256] = "";
    int mustFree;
    char path[260];
    char bg2Pic[260], bg3Pal[260], bg1Pal[260], palName[260], bg2Pal[260];
    char cursorName[260], bg3Pic[260], strName[260], bg1Pic[260], str2Name[260];
    int size;
    int bg1PicId, bg1PalId, bg2PicId, bg2PalId, bg3PicId, bg3PalId;
    int palId, cursorId, shadeId, strId, str2Id, scalar1, scalar2;
    int b1, b2, b3, b4, b5, b6;
    int c1r, c1g, c1b, c2r, c2g, c2b, c3r, c3g, c3b;
    int c4r, c4g, c4b, c5r, c5g, c5b, c6r, c6g, c6b;
    char* buf;
    T4A23E0Parent* parent = (T4A23E0Parent*)a1;

    *(int*)((char*)this + 0x484) = a10;
    mustFree = -1;
    ((S4A33C0*)this)->M_4A33C0(a3, a4);
    if (a5 != 0)
    {
        a6 = 0;
        a7 = 0;
        if (parent != 0)
        {
            a8 = parent->width;
            a9 = parent->height;
        }
        else
        {
            a8 = 0;
            a9 = 0;
        }
    }
    else if (a8 > 0 && a9 > 0 && parent != 0)
    {
        if (a6 == -1)
            a6 = parent->width / 2 - a8 / 2;
        if (a7 == -1)
            a7 = parent->height / 2 - a9 / 2;
    }
    if (((C_TRIBE_Screen_Options*)this)->M_4A0460(a1, a2, a6, a7, a8, a9,
                                                  0) == 0)
        return 0;
    ((T4A23E0Vt*)this)->slot_100(a8, a9);
    if (a5 != 0)
        ((T4A23E0Vt*)this)->slot_018(1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

    buf = 0;
    if (*(int*)((char*)this + 0x204) == -1)
    {
        char* name = (char*)this + 0x100;
        if (name != 0 && *name != 0)
        {
            if (sub_5FEE50(name, '.') == 0)
                sub_5FCE14(path, "%s.sin", name);
            else
                sub_5FCE14(path, "%s", name);
            int fh = sub_5FDCD4(path, 0x8000);
            if (fh != -1)
            {
                sub_5FDFB5(fh, 0, 2);
                int len = sub_5FDFA4(fh);
                buf = (char*)sub_5F8FF0(len + 1, 1);
                if (buf != 0)
                {
                    sub_5FDFB5(fh, 0, 0);
                    sub_5FDADE(fh, buf, len);
                    mustFree = 1;
                }
                sub_5FDA2B(fh);
            }
        }
    }
    if (buf == 0)
    {
        if (*(int*)((char*)this + 0x204) == -1)
            return 1;
        buf = (char*)sub_4BE490(0x62696e61, *(int*)((char*)this + 0x204),
                                &mustFree, &size);
        if (buf == 0)
            return 1;
    }

    if (sub_5FCD56(buf,
            "%s %s %s %d %d   %s %s %s %d %d   %s %s %s %d %d   %s %s %d   "
            "%s %s %d   %s %s %d   %s %s %d   %s %s %d   %s %d   %s %d    "
            "%s %d %d %d %d %d %d   %s %d %d %d   %s %d %d %d   %s %d %d %d   "
            "%s %d %d %d  %s %d %d %d  %s %d %d %d",
            label, bg1Pic, bg1Pal, &bg1PicId, &bg1PalId,
            label, bg2Pic, bg2Pal, &bg2PicId, &bg2PalId,
            label, bg3Pic, bg3Pal, &bg3PicId, &bg3PalId,
            label, palName, &palId,
            label, cursorName, &cursorId,
            label, label, &shadeId,
            label, strName, &strId,
            label, str2Name, &str2Id,
            label, &scalar1,
            label, &scalar2,
            label, &b1, &b2, &b3, &b4, &b5, &b6,
            label, &c1r, &c1g, &c1b,
            label, &c2r, &c2g, &c2b,
            label, &c3r, &c3g, &c3b,
            label, &c4r, &c4g, &c4b,
            label, &c5r, &c5g, &c5b,
            label, &c6r, &c6g, &c6b) != -1)
    {
        ((S4ASetBulk*)this)->SetInt_4A38F0(1);
        ((S4ASetBulk*)this)->SetInt_4A3900(0);
        if (*(int*)(*(int*)((char*)this + 0x20) + 0x18) >= 0x400 &&
            sub_5FF460(bg2Pic, "none") != 0)
        {
            if (*(int*)(*(int*)((char*)this + 0x20) + 0x18) < 0x500)
            {
                M_4A3430(bg2Pic, bg2PicId);
                M_4A35A0(bg2Pal, bg2PalId);
            }
            else
            {
                M_4A3430(bg3Pic, bg3PicId);
                M_4A35A0(bg3Pal, bg3PalId);
            }
        }
        else
        {
            M_4A3430(bg1Pic, bg1PicId);
            M_4A35A0(bg1Pal, bg1PalId);
        }
        ((C_cluster_4A3BB0*)this)->M_4A3BB0(shadeId);
        M_4A3760(palName, palId);
        ((S4ASetBulk*)this)->M_4A38A0(cursorName, cursorId);
        ((S4ASetBulk*)this)->SetInt_4A3910(scalar1);
        ((S4A3710*)this)->M_4A3710(scalar2, scalar2);
        ((S4A3920*)this)->Set_4A3920(b1, b2, b3, b4, b5, b6);
        ((S4A3960*)this)->Set_4A3960(RGB_4A23E0(c1r, c1g, c1b),
                                     RGB_4A23E0(c2r, c2g, c2b));
        ((S4A3960*)this)->Set_4A3980(RGB_4A23E0(c3r, c3g, c3b),
                                     RGB_4A23E0(c4r, c4g, c4b));
        ((S4A3960*)this)->Set_4A39A0(RGB_4A23E0(c5r, c5g, c5b),
                                     RGB_4A23E0(c6r, c6g, c6b));
        ((S4A3960*)this)->Set_4A39C0(RGB_4A23E0(c1r, c1g, c1b),
                                     RGB_4A23E0(c2r, c2g, c2b));
        ((S4ASetBulk*)this)->SetInt_4A39E0(2);
        ((S4A3A50*)this)->M_4A3A50(strName, strId);
        ((S4A39F0*)this)->M_4A39F0(str2Name, str2Id);
    }
    if (mustFree == 1)
        sub_5F90B0((int)buf);
    return 1;
}

// 0x4A2AC0 — initialize the 0x622060 object's extension fields. No calls and
// no arguments; the stores follow the binary order exactly, including the
// split -1/0 defaults at +0x204/+0x318/+0x458, the 0xFFFFFF triple block, the
// +0x328..+0x32D byte range, the +0x350 = 2 default and the late +0x464/+0x480/
// +0x488/+0x490/+0x494/+0x7E0/+0x48C zeroing.
MATCH_FUNC(0x4A2AC0)
void C_vt622060::M_4A2AC0()
{
    *(int*)((char*)this + 0xf8) = 0x280;
    *(int*)((char*)this + 0xfc) = 0x1e0;
    *(unsigned char*)((char*)this + 0x100) = 0;
    *(int*)((char*)this + 0x204) = -1;
    *(int*)((char*)this + 0x208) = 0;
    *(int*)((char*)this + 0x20c) = 0;
    *(int*)((char*)this + 0x210) = 0;
    *(unsigned char*)((char*)this + 0x214) = 0;
    *(int*)((char*)this + 0x318) = -1;
    *(int*)((char*)this + 0x31c) = 0;
    *(int*)((char*)this + 0x320) = 0;
    *(int*)((char*)this + 0x324) = 0;
    *(unsigned char*)((char*)this + 0x328) = 0;
    *(unsigned char*)((char*)this + 0x329) = 0;
    *(unsigned char*)((char*)this + 0x32a) = 0;
    *(unsigned char*)((char*)this + 0x32b) = 0;
    *(unsigned char*)((char*)this + 0x32c) = 0;
    *(unsigned char*)((char*)this + 0x32d) = 0;
    *(int*)((char*)this + 0x330) = 0xffffff;
    *(int*)((char*)this + 0x334) = 0;
    *(int*)((char*)this + 0x338) = 0xffff;
    *(int*)((char*)this + 0x33c) = 0;
    *(int*)((char*)this + 0x340) = 0xffffff;
    *(int*)((char*)this + 0x344) = 0;
    *(int*)((char*)this + 0x348) = 0xffffff;
    *(int*)((char*)this + 0x34c) = 0;
    *(int*)((char*)this + 0x350) = 2;
    *(unsigned char*)((char*)this + 0x354) = 0;
    *(int*)((char*)this + 0x458) = -1;
    *(int*)((char*)this + 0x45c) = 0;
    *(int*)((char*)this + 0x460) = 0;
    *(unsigned char*)((char*)this + 0x468) = 0;
    *(unsigned char*)((char*)this + 0x469) = 0;
    *(int*)((char*)this + 0x46c) = 0;
    *(unsigned char*)((char*)this + 0x470) = 0;
    *(int*)((char*)this + 0x474) = 0;
    *(int*)((char*)this + 0x478) = 0;
    *(int*)((char*)this + 0x47c) = 0;
    *(int*)((char*)this + 0x464) = 0;
    *(int*)((char*)this + 0x480) = 0;
    *(int*)((char*)this + 0x488) = 0;
    *(int*)((char*)this + 0x490) = 0;
    *(int*)((char*)this + 0x494) = 0;
    *(int*)((char*)this + 0x7e0) = 0;
    *(int*)((char*)this + 0x48c) = 0;
}

// 0x4A3370 — mouse dispatch (slot +0x70): give the +0x470 pending-cursor
// check 0x4A6290 (a1..a3) the first look; otherwise forward all five args to
// the 0x4A16C0 base handler.
MATCH_FUNC(0x4A3370)
int C_vt622060::M_4A3370(int a1, int a2, int a3, int a4, int a5)
{
    if (M_4A6290((char)a1, a2, a3))
        return 1;
    return M_4A16C0(a1, a2, a3, a4, a5);
}

// 0x4A3430 — load the object's +0x208 entry. Release any old entry (0x51EAE0
// then 0x5F90B0), seed the 0x104-byte name buffer, and, when a1 names a
// non-empty entry containing "none", build "%s" or "%s.shp" and allocate a
// 0x1C entry with (Buffer, FileHandle). Otherwise, when FileHandle != -1,
// allocate the entry from the empty default name and FileHandle. Store the new
// entry at +0x208; if it has not been marked valid at +0x14, delete it and
// clear the field. Return whether the field is still non-null.
MATCH_FUNC(0x4A3430)
int C_vt622060::M_4A3430(char* Str, int FileHandle)
{
    char Buffer[260];
    T51E7F0Entry* old = *(T51E7F0Entry**)((char*)this + 0x208);
    if (old != 0)
    {
        old->~T51E7F0Entry();
        sub_5F90B0((int)old);
        *(void**)((char*)this + 0x208) = 0;
    }
    if (Str != 0 && *Str != 0 && sub_5FF460(Str, (char*)ADDR(0x653520)) != 0)
    {
        if (sub_5FEE50(Str, '.') == 0)
            sub_5FCE14(Buffer, "%s.shp", Str);
        else
            sub_5FCE14(Buffer, "%s", Str);
        *(T51E7F0Entry**)((char*)this + 0x208) =
            new T51E7F0Entry(Buffer, FileHandle);
    }
    else if (FileHandle != -1)
    {
        *(T51E7F0Entry**)((char*)this + 0x208) =
            new T51E7F0Entry((char*)ADDR(0x662be0), FileHandle);
    }
    if (*(T51E7F0Entry**)((char*)this + 0x208) != 0 &&
        (*(T51E7F0Entry**)((char*)this + 0x208))->field_14 == 0)
    {
        delete *(T51E7F0Entry**)((char*)this + 0x208);
        *(void**)((char*)this + 0x208) = 0;
    }
    return *(int*)((char*)this + 0x208) != 0;
}

// 0x4A35A0 — sibling of 0x4A3430 for the +0x20C entry. Same release/load/build/
// allocate/validate sequence; the only difference is the entry field offset.
MATCH_FUNC(0x4A35A0)
int C_vt622060::M_4A35A0(char* Str, int FileHandle)
{
    char Buffer[260];
    T51E7F0Entry* old = *(T51E7F0Entry**)((char*)this + 0x20c);
    if (old != 0)
    {
        old->~T51E7F0Entry();
        sub_5F90B0((int)old);
        *(void**)((char*)this + 0x20c) = 0;
    }
    if (Str != 0 && *Str != 0 && sub_5FF460(Str, (char*)ADDR(0x653520)) != 0)
    {
        if (sub_5FEE50(Str, '.') == 0)
            sub_5FCE14(Buffer, "%s.shp", Str);
        else
            sub_5FCE14(Buffer, "%s", Str);
        *(T51E7F0Entry**)((char*)this + 0x20c) =
            new T51E7F0Entry(Buffer, FileHandle);
    }
    else if (FileHandle != -1)
    {
        *(T51E7F0Entry**)((char*)this + 0x20c) =
            new T51E7F0Entry((char*)ADDR(0x662be0), FileHandle);
    }
    if (*(T51E7F0Entry**)((char*)this + 0x20c) != 0 &&
        (*(T51E7F0Entry**)((char*)this + 0x20c))->field_14 == 0)
    {
        delete *(T51E7F0Entry**)((char*)this + 0x20c);
        *(void**)((char*)this + 0x20c) = 0;
    }
    return *(int*)((char*)this + 0x20c) != 0;
}

// 0x4A3760 — rebuild the +0x210/+0x460 pair. Clear +0x210 through the
// 0x66EA48 record remover, release a +0x460 object through its slot 0 with 1,
// then when Delimiter != -1 (or a valid "none" string names it) build the
// +0x210 record via 0x49FB60(String1, Delimiter, 1). Store the result; if it is
// present and +0x464 is positive, read 256 palette entries through 0x61C05C
// and, only on success, allocate a 0x38 object constructed with (+0x20,
// +0x464, 0, entries) into +0x460. That populated path always returns 1.
MATCH_FUNC(0x4A3760)
int C_vt622060::M_4A3760(char* String1, int Delimiter)
{
    T45F5C0Entry pPalEntries[0x100];
    if (*(int*)((char*)this + 0x210) != 0)
    {
        ((C_vt621F64*)0x66ea48)->M_49FE00(*(int*)((char*)this + 0x210));
        *(int*)((char*)this + 0x210) = 0;
    }
    T460Obj* old = (T460Obj*)*(void**)((char*)this + 0x460);
    if (old != 0)
    {
        old->slot_000(1);
        *(void**)((char*)this + 0x460) = 0;
    }
    if (Delimiter == -1 &&
        (String1 == 0 || *String1 == 0 ||
         sub_5FF460(String1, (char*)ADDR(0x653520)) == 0))
        return 1;
    int v = ((T49FB60*)0x66ea48)->Hook_49FB60(String1, Delimiter, 1);
    *(int*)((char*)this + 0x210) = v;
    if (v != 0 && *(int*)((char*)this + 0x464) > 0)
    {
        if (cv_61C05C((void*)v, 0, 0x100, pPalEntries) != 0)
        {
            T4233E0_4233E0* obj =
                new T4233E0_4233E0(*(int*)((char*)this + 0x20),
                                   *(int*)((char*)this + 0x464), 0,
                                   (char*)pPalEntries);
            *(void**)((char*)this + 0x460) = obj;
        }
        return 1;
    }
    return 0;
}

// Callees of 0x4A6290: the 0x6645C4 app (cursor set 0x41FA40, 0x41FAA0) and
// its +0x1E8 object (0x48A850 stores the +0x488 cursor id).
class T4A6290App {
public:
    void M_41FA40(void* cursor);
    int M_41FAA0(int a1);
};
class T4A62901E8 {
public:
    void SetInt_48A850(int v);
};
// The 0x622060 vtable as seen by 0x4A6290 (+0xDC builds the pending text).
class T4A6290Vt {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51();
    virtual void s52(); virtual void s53(); virtual void s54();
    virtual char Vdc(char** text, int* len, int a2, int a3);   // +0xDC
};
extern "C" __declspec(dllimport) void* __stdcall LoadCursorA(void* inst, const char* name);

// 0x4A6290 — consume the +0x470 pending-cursor flag: when set, clear it,
// restore the arrow cursor through the app (0x41FA40 with LoadCursorA
// IDC_ARROW, 0x41FAA0(0), +0x1E8 0x48A850 with +0x488) and, for a1 == 1, let
// slot +0xDC fill a 1000-byte text buffer and hand it to 0x4A6160 with +0x1C.
// Returns 1 when the flag was set, else 0.
MATCH_FUNC(0x4A6290)
int C_vt622060::M_4A6290(char a1, int a2, int a3)
{
    int n;
    char* p;
    char buf[1000];
    p = buf;
    if (*((unsigned char*)this + 0x470) == 1) {
        *((unsigned char*)this + 0x470) = 0;
        (*(T4A6290App**)ADDR(0x6645c4))->M_41FA40(LoadCursorA(0, (const char*)0x7f00));
        (*(T4A6290App**)ADDR(0x6645c4))->M_41FAA0(0);
        (*(T4A62901E8**)((char*)*(void**)ADDR(0x6645c4) + 0x1e8))
            ->SetInt_48A850(*(int*)((char*)this + 0x488));
        if (a1 == 1) {
            if (((T4A6290Vt*)this)->Vdc(&p, &n, a2, a3))
                M_4A6160(*(int*)((char*)this + 0x1c), buf, n, a2, a3);
        }
        return 1;
    }
    return 0;
}

// Owners of the 0x4A6360 callees: the panel name accessor 0x4A2060 and the
// 0x66EA48 screen registry's remove-by-name 0x49F960.
class T4A6360Panel {
public:
    char* Get_4A2060();
};
class T4A6360Screens {
public:
    int M_49F960(char* name);
};

// 0x4A6360 — child-action handler (slot +0xC4). A child named "OKDialog" or
// "YesNoDialog" closes that dialog for action 0/1, "YesNoCancelDialog" for
// 0/1/2, and the event is consumed. Anything else goes to the 0x4A1BE0 base.
MATCH_FUNC(0x4A6360)
int C_vt622060::M_4A6360(T4A6360Panel* a1, int a2, int a3, int a4)
{
    if (a1) {
        if (a1->Get_4A2060() && !strcmp(a1->Get_4A2060(), "OKDialog")) {
            if (a2 == 0 || a2 == 1)
                ((T4A6360Screens*)ADDR(0x66ea48))->M_49F960("OKDialog");
            return 1;
        }
        if (a1->Get_4A2060() && !strcmp(a1->Get_4A2060(), "YesNoDialog")) {
            if (a2 == 0 || a2 == 1)
                ((T4A6360Screens*)ADDR(0x66ea48))->M_49F960("YesNoDialog");
            return 1;
        }
        if (a1->Get_4A2060() && !strcmp(a1->Get_4A2060(), "YesNoCancelDialog")) {
            if (a2 == 0 || a2 == 1 || a2 == 2)
                ((T4A6360Screens*)ADDR(0x66ea48))->M_49F960("YesNoCancelDialog");
            return 1;
        }
    }
    return M_4A1BE0(a1, a2, a3, a4);
}

// Layout/vtables used by 0x4A6570: the +0x498 hot-spot panels (slot +0xCC hit
// test), their +0x5B0 help-string ids and +0x6C8 sound ids, the +0x490 help
// panel (+0x14 show, +0xFC set text, +0x104 set string id, +0x6C visible).
class T4A6570Spot {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50();
    virtual int HitTest_CC(int x, int y);   // +0xCC
};
class T4A6570Help {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04();
    virtual void Show_14(int v);            // +0x14
    virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
    virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21();
    virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25();
    virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29();
    virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33();
    virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37();
    virtual void s38(); virtual void s39(); virtual void s40(); virtual void s41();
    virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45();
    virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49();
    virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53();
    virtual void s54(); virtual void s55(); virtual void s56(); virtual void s57();
    virtual void s58(); virtual void s59(); virtual void s60(); virtual void s61();
    virtual void s62();
    virtual void SetText_FC(char* text, int a2);           // +0xFC
    virtual void s64();
    virtual void SetStringId_104(int id, int a2, int a3);  // +0x104
    char pad_04[0x6c - 4];
    int field_6c;                 // +0x6C
};
class T4A6570App {
public:
    void M_4222C0(int id, int a2, int a3);
};
struct T4A6570Self {
    char pad_00[0x48c];
    int field_48c;                // +0x48C keep help visible
    T4A6570Help* field_490;       // +0x490 help panel
    int field_494;                // +0x494 hot-spot count
    T4A6570Spot* field_498[(0x5b0 - 0x498) / 4];  // +0x498
    int field_5b0[(0x6c8 - 0x5b0) / 4];           // +0x5B0 help string ids
    int field_6c8[(0x7e0 - 0x6c8) / 4];           // +0x6C8 sound ids
    T4A6570Spot* field_7e0;       // +0x7E0 current hot spot
};

// 0x4A6570 — mouse-move (slot +0x74): find the first +0x498 hot spot whose
// +0xCC hit test accepts (a1, a2). A new hot spot becomes +0x7E0, plays its
// +0x6C8 sound through 0x4222C0 and shows its +0x5B0 help string on the
// +0x490 panel. No hit clears +0x7E0 and blanks/hides the help. Always ends in
// the 0x4A1830 base handler.
MATCH_FUNC(0x4A6570)
int C_vt622060::M_4A6570(int a1, int a2, int a3, int a4)
{
    T4A6570Self* s = (T4A6570Self*)this;
    if (s->field_494 > 0) {
        int i;
        for (i = 0; i < s->field_494; i++) {
            if (s->field_498[i]->HitTest_CC(a1, a2)) {
                if (s->field_7e0 && s->field_7e0 == s->field_498[i])
                    break;
                s->field_7e0 = s->field_498[i];
                if (s->field_6c8[i] != -1)
                    (*(T4A6570App**)ADDR(0x6645c4))->M_4222C0(s->field_6c8[i], 0, 0);
                if (s->field_490 && s->field_5b0[i] != -1) {
                    s->field_490->SetStringId_104(s->field_5b0[i], 0, 0);
                    if (s->field_490->field_6c == 0)
                        s->field_490->Show_14(1);
                }
                break;
            }
        }
        if (i == s->field_494 && s->field_7e0) {
            s->field_7e0 = 0;
            if (s->field_490) {
                s->field_490->SetText_FC((char*)ADDR(0x662be0), 0);
                if (s->field_48c == 0)
                    s->field_490->Show_14(0);
            }
        }
    }
    return M_4A1830(a1, a2, a3, a4);
}
