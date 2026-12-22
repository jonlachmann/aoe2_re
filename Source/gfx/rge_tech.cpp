// rge_tech.cpp: TU082 of the original link order (0x462500-0x462C10), low confidence; name: inferred: core vt:0x62094C RGE_Tech.
// Classes: vt:0x62094C nv:0x462B50
// Assembled by Scripts/tu_move.py from Source/gfx/C_cluster_462B50.cpp, Source/gfx/C_vt62094C.cpp; functions in address order (docs/source_layout.md).

// ---- from Source/gfx/C_vt62094C.cpp
// RGE_Tech — bodies moved out of free_gfx.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "C_vt62094C.hpp"
#include "matched_mem.h"

extern void __cdecl sub_5F90B0(void* p);

// The tech tree (vtable 0x62094C): techs[count] at +4/+8, 0x2C bytes each,
// with an effect list at +0x24/+0x28.
struct T4629C0Effect {            // 12 bytes
    unsigned char type_00;        // +0x00
    char pad_01;
    short a_02;                   // +0x02 unit / resource / tech id
    short b_04;                   // +0x04
    unsigned char c_06;           // +0x06
    char pad_07;
    float v_08;                   // +0x08
    float Value() { return v_08; }
};
struct T4629C0Tech {              // 0x2C bytes
    short id_00;                  // +0x00
    char name_02[0x22];           // +0x02 (31 bytes read)
    short effect_count_24;        // +0x24
    char pad_26[2];
    T4629C0Effect* effects_28;    // +0x28
};
class T4629C0Player {             // the player (vtable 0x622368)
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28();
    virtual void SetAttr_74(short i, float v);                   // +0x74
    virtual void AddAttr_78(short i, float v, int a3);           // +0x78
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36();
    virtual void Effect_94(short a, short b, float v, unsigned char c); // +0x94
    virtual void Effect_98(short a, short b, float v, unsigned char c); // +0x98
    virtual void Effect_9C(short a, short b, float v, unsigned char c); // +0x9C
    virtual void Effect_A0(short a, short b);                    // +0xA0
    void M_4AC420(short id, unsigned char on);
};

extern void __cdecl rge_read_4BE980(int fd, void* buf, int size);
extern void* __cdecl calloc_5F8FF0(int n, int size);

#include "gfx/C_vt62094C.hpp"

// 0x462670 — constructor from a text file: "%d %d" (tech count, record
// count), then per record "%d" id, "%s %hd" name / effect count and the
// effects as "%hd %hd %hd %hd %f" (type, a, b, c, value). A read failure
// stops the record (or the whole file for a missing name line).
extern void* __cdecl fopen_5FCE01(const char* name, const char* mode);
extern int __cdecl fclose_5FCD00(void* f);
extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, int* a);
extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, int* a, int* b);
extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, char* a, short* b);
extern int __cdecl fscanf_5FE1FC(void* f, const char* fmt, short* a, short* b,
                                 short* c, unsigned char* d, float* e);
extern void __cdecl sub_499BA0(char* s);

// 0x4628C0 — write the tech count and each tech's name (sic: always tech
// 0's, as 0x462500 reads it), effect count and effects.
extern void __cdecl sub_4BEBD0(int fd, void* buf, int n);

// ---- from Source/gfx/C_cluster_462B50.cpp
// C_cluster_462B50 — bodies moved out of free_gfx.cpp by owner evidence
// (class map or same-class address neighbours); declarations are local views.
#include "Function.hpp"
#include "globals.hpp"   // structure pass 2: named guest data
#include "C_cluster_462B50.hpp"
#include "matched_mem.h"

// 0x462B50 — initialize the two +0x00/+0x104 name pointers from the shared
// allocator, then copy the embedded name at +0x108 into the +0x04 buffer.
// strcpy becomes VC6's scan/copy intrinsic under the scoped pragma.
extern char* __cdecl Hook_5FF0A3();
#include "gfx/C_cluster_462B50.hpp"

// 0x462BA0 — rebuild the +0x108 embedded name into a full path. It clears the
// 260-byte local path, splits the source through 0x5FF0E6 into drive/dir/
// filename/ext (dir is this+264), and sprintf's "%s%s%s" of dir/filename/ext
// back into this+264 through 0x5FCE14. Declared by the matched 0x462B50 caller
// as C_cluster_462B50::Other_462BA0. The original defers one `add esp, 0x30` for all
// three calls; a variadic sprintf prototype would flush pops in two steps.
extern void __cdecl sub_5FF22D(int a1, int a2);
extern void __cdecl sub_5FF0E6(char* full, char* drive, char* dir, char* file, char* ext);
extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);
// MATCHED: calling sprintf through a fixed-arity typedef keeps the pops deferred.
typedef int(__cdecl* Sprintf5_462BA0)(char*, char*, char*, char*, char*);


// 0x462500 — constructor: read the tech count, then each tech's name, effect
// count and effects (type, a, b, c, value) from file fd.
MATCH_FUNC(0x462500)
RGE_Tech* RGE_Tech::Init_462500(int fd)
{
#ifndef MATCHED_NATIVE
    *(int*)&vtbl = 0x62094c;
    rge_read_4BE980(fd, &count_08, 4);
    if (count_08 > 0) {
        techs_04 = (T4629C0Tech*)calloc_5F8FF0(count_08, 0x2c);
        for (int i = 0; i < count_08; i++) {
            T4629C0Tech* base = techs_04;
            rge_read_4BE980(fd, base->name_02, 0x1f);   // (sic) always tech 0
            T4629C0Tech* t = &base[i];
            rge_read_4BE980(fd, &t->effect_count_24, 2);
            if (t->effect_count_24 > 0) {
                t->effects_28 = (T4629C0Effect*)calloc_5F8FF0(t->effect_count_24, 0xc);
                for (int j = 0; j < t->effect_count_24; j++) {
                    T4629C0Effect* e = &t->effects_28[j];
                    rge_read_4BE980(fd, &e->type_00, 1);
                    rge_read_4BE980(fd, &e->a_02, 2);
                    rge_read_4BE980(fd, &e->b_04, 2);
                    rge_read_4BE980(fd, &e->c_06, 2);
                    rge_read_4BE980(fd, &e->v_08, 4);
                }
            } else
                t->effects_28 = 0;
        }
    } else {
        techs_04 = 0;
        count_08 = 0;
    }
#endif
    return this;
}

MATCH_FUNC(0x462650)
RGE_Tech* RGE_Tech::D_462650(int flags)
{
    (this)->Dtor_462850();
    if (flags & 1)
        sub_5F90B0(this);
    return this;
}

MATCH_FUNC(0x462670)
RGE_Tech* RGE_Tech::Init_462670(char* name)
{
#ifndef MATCHED_NATIVE
    *(int*)&vtbl = 0x62094c;
#endif
    void* f = fopen_5FCE01(name, "r");
    if (f != 0) {
        int n;
        if (fscanf_5FE1FC(f, "%d %d", &count_08, &n) != -1) {
            techs_04 = (T4629C0Tech*)calloc_5F8FF0(count_08, 0x2c);
            for (int i = 0; i < n; i++) {
                int id;
                fscanf_5FE1FC(f, "%d", &id);
                if (fscanf_5FE1FC(f, "%s %hd", techs_04[id].name_02,
                                  &techs_04[id].effect_count_24) == -1)
                    break;
                techs_04[id].id_00 = (short)id;
                if (techs_04[id].effect_count_24 > 0) {
                    techs_04[id].effects_28 = (T4629C0Effect*)calloc_5F8FF0(
                        techs_04[id].effect_count_24, 0xc);
                    for (short j = 0; j < techs_04[id].effect_count_24; j++) {
                        T4629C0Effect* e = &techs_04[id].effects_28[j];
                        short type;
                        if (fscanf_5FE1FC(f, "%hd %hd %hd %hd %f", &type, &e->a_02,
                                          &e->b_04, &e->c_06, &e->v_08) == -1)
                            break;
                        e->type_00 = (unsigned char)type;
                    }
                } else
                    techs_04[id].effects_28 = 0;
                sub_499BA0(techs_04[id].name_02);
            }
        } else {
            count_08 = 0;
            techs_04 = 0;
        }
        fclose_5FCD00(f);
    } else {
        count_08 = 0;
        techs_04 = 0;
    }
    return this;
}

// 0x462850 — destructor body: free every tech's effect list, then the tech
// array.
MATCH_FUNC(0x462850)
void RGE_Tech::Dtor_462850()
{
#ifndef MATCHED_NATIVE
    *(int*)&vtbl = 0x62094c;
#endif
    for (short i = 0; i < count_08; i++) {
        if (techs_04[i].effects_28)
            sub_5F90B0(techs_04[i].effects_28);
        techs_04[i].effects_28 = 0;
    }
    if (techs_04) {
        sub_5F90B0(techs_04);
        techs_04 = 0;
    }
    count_08 = 0;
}

MATCH_FUNC(0x4628C0)
void RGE_Tech::Save_4628C0(int fd)
{
    sub_4BEBD0(fd, &count_08, 4);
    for (int i = 0; i < count_08; i++) {
        T4629C0Tech* base = techs_04;
        sub_4BEBD0(fd, base->name_02, 0x1f);
        T4629C0Tech* t = &base[i];
        sub_4BEBD0(fd, &t->effect_count_24, 2);
        for (int j = 0; j < t->effect_count_24; j++) {
            T4629C0Effect* e = &t->effects_28[j];
            sub_4BEBD0(fd, &e->type_00, 1);
            sub_4BEBD0(fd, &e->a_02, 2);
            sub_4BEBD0(fd, &e->b_04, 2);
            sub_4BEBD0(fd, &e->c_06, 2);
            sub_4BEBD0(fd, &e->v_08, 4);
        }
    }
}

// 0x4629C0 — apply every effect of tech id to player p.
MATCH_FUNC(0x4629C0)
void RGE_Tech::Apply_4629C0(short id, T4629C0Player* p)
{
    if (id >= count_08 || id < 0)
        return;
    T4629C0Tech* t = &techs_04[id];
    if (t == 0)
        return;
    for (short i = 0; i < t->effect_count_24; i++) {
        T4629C0Effect* e = &t->effects_28[i];
        switch (e->type_00) {
        case 4:
            p->Effect_98(e->a_02, e->b_04, e->Value(), e->c_06);
            break;
        case 5:
            p->Effect_9C(e->a_02, e->b_04, e->Value(), e->c_06);
            break;
        case 0:
            p->Effect_94(e->a_02, e->b_04, e->Value(), e->c_06);
            break;
        case 1: {
            short a = e->a_02;
            float v = e->v_08;
            if (a > -1) {
                if (e->b_04 == 0)
                    p->SetAttr_74(a, v);
                else
                    p->AddAttr_78(a, v, 0);
            }
            break;
        }
        case 2:
            if (e->a_02 > -1)
                p->M_4AC420(e->a_02, (unsigned char)e->b_04);
            break;
        case 3:
            p->Effect_A0(e->a_02, e->b_04);
            break;
        }
    }
}

// 0x462B20 — tech record id, or 0 when out of range.
MATCH_FUNC(0x462B20)
T4629C0Tech* RGE_Tech::Get_462B20(short id)
{
    if (id < count_08 && id >= 0)
        return &techs_04[id];
    return 0;
}

#pragma intrinsic(strcpy)
MATCH_FUNC(0x462B50)
S462B50* S462B50::Init_462B50()
{
    char* p = Hook_5FF0A3();
    field_00 = p;
    field_104 = p;
    ((C_cluster_462B50*)this)->Other_462BA0();
    strcpy(name_04, src_108);
    return this;
}
#pragma function(strcpy)
#pragma intrinsic(strcpy)

#pragma function(strcpy)
MATCH_FUNC(0x462BA0)
int C_cluster_462B50::Other_462BA0()
{
    char Drive[4];
    char Ext[256];
    char Filename[256];
    char FullPath[260];
    sub_5FF22D((int)(size_t)FullPath, 260);
    char* dir = (char*)this + 264;
    sub_5FF0E6(FullPath, Drive, dir, Filename, Ext);
    return ((Sprintf5_462BA0)sub_5FCE14)(dir, g_str_s_s_s_652A28, dir, Filename, Ext);
}
#pragma intrinsic(strcpy)
