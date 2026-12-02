#include "C_cluster_520CE0.hpp"
#pragma intrinsic(memset)

extern int __cdecl sub_5FCE14(char* dst, char* fmt, ...);          // sprintf
extern int __cdecl sub_5FDCD4(char* a1, int a2, int a3);           // _open
extern int __cdecl sub_5FDA2B(int a1);                             // _close
extern char* __cdecl sub_5FCC80(char* a1, char* a2);               // strstr
extern void* __cdecl sub_5F8F60(int a1);                           // operator new
extern void* __cdecl sub_5F8F80(int size);                         // malloc
extern void __cdecl Free_5F90B0(void* p);                          // free

// The original's sprintf calls behave as fixed-arity prototypes: VC6 defers
// the operator-new pops across them (add esp,0x14/0x18), which it never does
// before a call through a variadic prototype. Call through these casts.
typedef int (__cdecl *Sprintf3)(char*, char*, char*);
typedef int (__cdecl *Sprintf4)(char*, char*, char*, char*);
typedef int (__cdecl *Sprintf5)(char*, char*, char*, char*, char*);

class S520F60 {
public:
    int M_520F60();               // matched in free_sim.cpp (post-increment +0x59C)
};

extern "C" int cv_ui_520f50;
extern "C" int cv_ui_521090;

// The instance dereferenced from the caller's +0x90 field: setter at +0x70 and
// five 0x104-stride name buffers at +0x84..+0x494.
class S52SetBulk {
public:
    void SetInt_520F50(int v);
    void SetByte_52BC90(unsigned char v);
    void CopyName_520DD0(char* a1);
    void CopyName_520E10(char* a1);
    void CopyName_520E50(char* a1);
    void CopyName_520E90(char* a1);
    void CopyName_520ED0(char* a1);

    char pad_00[0x70];           // 0x00..0x70
    int field_70;                // 0x70
    char pad_74[0x10];           // 0x74..0x84
    char name_84[0x104];         // 0x84..0x188
    char name_188[0x104];        // 0x188..0x28c
    char name_28c[0x104];        // 0x28c..0x390
    char name_390[0x104];        // 0x390..0x494
    char name_494[0x104];        // 0x494..0x598
};

// 0x521090 — store a4 at +0x78, run the 0x5210D0 dispatcher with a1/a2/a3 and
// bump the +0x5B0 counter only when it returns a valid slot and a2 has bit 1.
class T4EE210Obj {
public:
    char pad_00[0x78];
    int field_78;                 // +0x78 stored selector
    char pad_7c[0x5b0 - 0x7c];
    int field_5b0;                // +0x5B0 validity counter
    int M_5210D0(int a1, int a2, int a3);
    void M_521090(int a1, int a2, int a3, int a4);
};

MATCH_FUNC(0x520F50)
void S52SetBulk::SetInt_520F50(int v)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_520f50;
#endif
    field_70 = v;
}

MATCH_FUNC(0x520F60)
int S520F60::M_520F60()
{
    int* f = (int*)this;
    return f[0x59c / 4]++;
}

MATCH_FUNC(0x521090)
void T4EE210Obj::M_521090(int a1, int a2, int a3, int a4)
{
#ifdef MATCHED_NATIVE
    ++cv_ui_521090;
#endif
    field_78 = a4;
    int r = M_5210D0(a1, a2, a3);
    if (r != -1 && (a2 & 1))
        field_5b0++;
}

// 0x5210D0 — load a sound: unless a3, probe "<+0x84><name>" and remember
// whether it is missing; append a new {prev,next,rec} node to the +0x7C list
// with a zeroed 0x2E4 record, build its path (missing: "<+0x494>game\<+0x84>
// <name>", else "<+0x84><name>" or bare name for a3), store a2, open it as
// mp3 (0x522920) or wav (0x5223E0), then give it the next 0x520F60 id and bump
// the +0x5A4/+0x598 counts. On failure unlink and free the node, return -1.
// The append path (list not empty) writes "%s%s" into the path where the
// first-node path writes the name (original bug), and uses "%s%s%s" for the
// missing case. Each mp3/wav arm carries its own success and failure tails
// (VC6 cross-jumps them into the original's single copies).
MATCH_FUNC(0x5210D0)
int C_cluster_520CE0::M_5210D0(char* name, int a2, int a3)
{
    int missing;
    char buf[0x104];
    if (a3 == 0)
    {
        ((Sprintf4)sub_5FCE14)(buf, "%s%s", (char*)field_84, name);
        int fh = sub_5FDCD4(buf, 0, 0x100);
        if (fh == -1)
        {
            missing = 1;
            goto have;
        }
        sub_5FDA2B(fh);
    }
    missing = 0;
have:
    if (field_7c == 0)
    {
        field_7c = (T5210D0Node*)sub_5F8F60(0xc);
        field_7c->prev_0 = 0;
        field_7c->next_4 = 0;
        field_7c->rec_8 = (T5210D0Rec*)sub_5F8F60(0x2e4);
        memset(field_7c->rec_8, 0, 0x2e4);
        ((Sprintf3)sub_5FCE14)(field_7c->rec_8->name_8, "%s", name);
        if (missing)
            ((Sprintf5)sub_5FCE14)(field_7c->rec_8->path_10c, "%sgame\\%s%s",
                       (char*)field_494, (char*)field_84, name);
        else if (a3 == 0)
            ((Sprintf4)sub_5FCE14)(field_7c->rec_8->path_10c, "%s%s", (char*)field_84, name);
        else
            ((Sprintf3)sub_5FCE14)(field_7c->rec_8->path_10c, "%s", name);
        field_7c->rec_8->field_4 = a2;
        if (sub_5FCC80(name, ".mp3"))
        {
            field_7c->rec_8->mp3_298 = 1;
            if (M_522920(field_7c->rec_8) != 0)
            {
                field_7c->rec_8->id_0 = ((S520F60*)this)->M_520F60();
                field_5a4++;
                field_598++;
                return field_7c->rec_8->id_0;
            }
            else
            {
                Free_5F90B0(field_7c->rec_8);
                Free_5F90B0(field_7c);
                field_7c = 0;
                return -1;
            }
        }
        else
        {
            field_7c->rec_8->mp3_298 = 0;
            if (M_5223E0(field_7c->rec_8) != 0)
            {
                field_7c->rec_8->id_0 = ((S520F60*)this)->M_520F60();
                field_5a4++;
                field_598++;
                return field_7c->rec_8->id_0;
            }
            else
            {
                Free_5F90B0(field_7c->rec_8);
                Free_5F90B0(field_7c);
                field_7c = 0;
                return -1;
            }
        }
    }

    T5210D0Node* n = field_7c;
    while (n->next_4)
        n = n->next_4;
    n->next_4 = (T5210D0Node*)sub_5F8F60(0xc);
    n->next_4->prev_0 = n;
    n->next_4->next_4 = 0;
    n->next_4->rec_8 = (T5210D0Rec*)sub_5F8F60(0x2e4);
    memset(n->next_4->rec_8, 0, 0x2e4);
    ((Sprintf4)sub_5FCE14)(n->next_4->rec_8->path_10c, "%s%s", (char*)field_84, name);
    if (missing)
        ((Sprintf5)sub_5FCE14)(n->next_4->rec_8->path_10c, "%s%s%s",
                   (char*)field_494, (char*)field_84, name);
    else if (a3 == 0)
        ((Sprintf4)sub_5FCE14)(n->next_4->rec_8->path_10c, "%s%s", (char*)field_84, name);
    else
        ((Sprintf3)sub_5FCE14)(n->next_4->rec_8->path_10c, "%s", name);
    n->next_4->rec_8->field_4 = a2;
    if (sub_5FCC80(name, ".mp3"))
    {
        n->next_4->rec_8->mp3_298 = 1;
        if (M_522920(n->next_4->rec_8) != 0)
        {
            n->next_4->rec_8->id_0 = ((S520F60*)this)->M_520F60();
            field_5a4++;
            field_598++;
            return n->next_4->rec_8->id_0;
        }
        else
        {
            Free_5F90B0(n->next_4->rec_8);
            Free_5F90B0(n->next_4);
            n->next_4 = 0;
            return -1;
        }
    }
    else
    {
        n->next_4->rec_8->mp3_298 = 0;
        if (M_5223E0(n->next_4->rec_8) != 0)
        {
            n->next_4->rec_8->id_0 = ((S520F60*)this)->M_520F60();
            field_5a4++;
            field_598++;
            return n->next_4->rec_8->id_0;
        }
        else
        {
            Free_5F90B0(n->next_4->rec_8);
            Free_5F90B0(n->next_4);
            n->next_4 = 0;
            return -1;
        }
    }
}

MATCH_FUNC(0x5214E0)
void C_cluster_520CE0::M_5214E0()
{
    if (field_0 == 0) {
        this->Hook_521580();
        this->Hook_521500();
        this->M_522C30();
    }
}

// 0x521470 — release one key. Gate on +0x00; remember the Find_5219B0 hit in a
// register across Find_5219E0. A +0x7C hit releases through 0x521AC0 and
// decrements +0x5A4; on that miss the remembered +0x80 hit releases through
// 0x521A10 and decrements +0x5A0. Only those two tails reach the shared
// +0x5A8 increment; every miss returns 0.
// WIP: same 112-byte instruction set as the original but VC6 merges the two
// identical success tails at the later site; the original keeps the first.
WIP_FUNC(0x521470)
int C_cluster_520CE0::M_521470(int a1)
{
    if (field_0 == 0)
    {
        int t = Find_5219B0(a1);
        if (Find_5219E0(a1) != 0)
        {
            if (M_521AC0(a1) == 0)
                return 0;
            field_5a4--;
            field_5a8++;
            return 1;
        }
        if (t != 0 && M_521A10(a1) != 0)
        {
            field_5a0--;
            field_5a8++;
            return 1;
        }
    }
    return 0;
}

MATCH_FUNC(0x5219B0)
int C_cluster_520CE0::Find_5219B0(int a2)
{
    int* v2 = *(int**)((char*)this + 0x80);
    while (v2) {
        if (*(int*)(*(int*)((char*)v2 + 8)) == a2)
            return *(int*)((char*)v2 + 8);
        v2 = *(int**)((char*)v2 + 4);
    }
    return 0;
}

MATCH_FUNC(0x5219E0)
int C_cluster_520CE0::Find_5219E0(int a2)
{
    int* v2 = *(int**)((char*)this + 0x7c);
    while (v2) {
        if (*(int*)(*(int*)((char*)v2 + 8)) == a2)
            return *(int*)((char*)v2 + 8);
        v2 = *(int**)((char*)v2 + 4);
    }
    return 0;
}


extern int __stdcall sub_5EDA60(int* a1);                          // mp3 decoder open
extern void __stdcall sub_5F08B0(void* a1);
extern void __stdcall sub_5EDCC0(int a1, void* a2);
extern int __stdcall sub_5EE200(int a1, int a2, int a3);

// IDirectSound at +0x70: slot 3 (+0x0C) is CreateSoundBuffer.
struct T522920DSVtbl {
    void* pad_00[3];
    long (__stdcall *CreateSoundBuffer)(void* self, int* desc, void** out, void* outer);
};
struct T522920DS {
    T522920DSVtbl* vt;
};

// 0x522920 — open an mp3 record: _open(path, _O_BINARY) into +0x214, allocate
// and clear the 0x1000/0x1200 work buffers, prime it through 0x522640, open
// the decoder on +0x29C (0x5EDA60), read its info block (0x5F08B0/0x5EDCC0)
// and seek (0x5EE200); either failure frees both buffers. Then set the
// DSBUFFERDESC flags 0x10188 and CreateSoundBuffer(+0x244, +0x258); 1 on
// success, 0 for every HRESULT failure.
// PROBABLY NOT IN PLAIN C++: every error case (and default) of the switch is a
// lone `nop` before its own epilogue, and the function has an ebp frame with
// `this` spilled to [ebp-4]; both come from an `__asm nop` per case (a trace
// macro). With `__asm nop` in each case and in default this exact body is
// byte-exact (verified, break or return 0 alike); the plain C++ stand-in
// below drops the nops/frame and folds the cases.
WIP_FUNC(0x522920)
int C_cluster_520CE0::M_522920(T5210D0Rec* rec)
{
    rec->fh_214 = sub_5FDCD4(rec->path_10c, 0x8000, 0);
    if (rec->fh_214 == -1)
        return 0;
    rec->buf_2cc = sub_5F8F80(0x1000);
    if (rec->buf_2cc == 0)
        return 0;
    rec->buf_2d0 = sub_5F8F80(0x1200);
    if (rec->buf_2d0 == 0)
        return 0;
    memset(rec->buf_2cc, 0, 0x1000);
    memset(rec->buf_2d0, 0, 0x1200);
    M_522640(rec);
    if (sub_5EDA60(&rec->dec_29c) != 0)
    {
        if (rec->buf_2cc)
            Free_5F90B0(rec->buf_2cc);
        if (rec->buf_2d0)
            Free_5F90B0(rec->buf_2d0);
        return 0;
    }
    sub_5F08B0(rec->info_2a0);
    sub_5EDCC0(rec->dec_29c, rec->info_2a0);
    if (sub_5EE200(rec->dec_29c, 0, -1) != 0)
    {
        if (rec->buf_2cc)
            Free_5F90B0(rec->buf_2cc);
        if (rec->buf_2d0)
            Free_5F90B0(rec->buf_2d0);
        return 0;
    }
    rec->flags_248 = 0x10188;
    T522920DS* ds = (T522920DS*)field_70;
    long hr = ds->vt->CreateSoundBuffer(ds, &rec->desc_244, &rec->dsbuf_258, 0);
    if (hr >= 0)
        return 1;
    switch (hr)
    {
        case 0x80004002:          // case order = original body order
            break;           // original: __asm nop
        case 0x80004001:
            break;           // original: __asm nop
        case 0x80004005:
            break;           // original: __asm nop
        case 0x80040110:
            break;           // original: __asm nop
        case 0x8007000E:
            break;           // original: __asm nop
        case 0x8878001E:
            break;           // original: __asm nop
        case 0x8878000A:
            break;           // original: __asm nop
        case 0x80070057:
            break;           // original: __asm nop
        case 0x88780032:
            break;           // original: __asm nop
        case 0x88780082:
            break;           // original: __asm nop
        case 0x88780064:
            break;           // original: __asm nop
        case 0x88780096:
            break;           // original: __asm nop
        case 0x88780078:
            break;           // original: __asm nop
        case 0x887800A0:
            break;           // original: __asm nop
        case 0x88780046:
            break;           // original: __asm nop
        case 0x887800AA:
            break;           // original: __asm nop
    default:
        break;               // original: __asm nop
    }
    return 0;
}

extern void (__stdcall *g_pfn_61c2f4)(void* a, int b, int c, int d);
extern void (__stdcall *g_pfn_61c2ec)(void* p);

MATCH_FUNC(0x522C30)
void C_cluster_520CE0::M_522C30()
{
    void* p = *(void**)((char*)this + 0x5bc);
    if (p)
        g_pfn_61c2f4(p, 0x184, 0, 0);
}

MATCH_FUNC(0x522C50)
void C_cluster_520CE0::M_522C50()
{
    g_pfn_61c2ec(*(void**)((char*)this + 0x5bc));
    *(void**)((char*)this + 0x5bc) = 0;
}

// 0x5204C0 — walk the +0x79C count, +0x29C pointer table and +0x69C byte
// table on the object pointed to by g_6645c4+0x80, dispatching each entry.
MATCH_FUNC(0x5204C0)
void C_cluster_520CE0::M_5204C0()
{
    for (int i = 0; i < *(int*)((char*)this + 0x79c); i++)
        ((C_cluster_5207B0*)*(int**)((char*)this + 0x29c + i * 4))->Hook_520A80(
            *(char*)((char*)this + i + 0x69c));
}

// 0x521500 — sweep the +0x598 entries through Find_5219E0; for each hit,
// either hand it to 0x521BE0 when 0x5217F0 accepts the +0x00 key, or, when the
// +0x04 bit 1 and +0x210 byte are set, decrement +0x5B0 and pass the key to
// 0x521470.
MATCH_FUNC(0x521500)
void C_cluster_520CE0::Hook_521500()
{
    if (field_7c == 0)
        return;
    for (int i = 0; i < field_598; i++)
    {
        int e = Find_5219E0(i);
        if (e != 0)
        {
            if (M_5217F0(*(int*)e) != 0)
            {
                M_521BE0(e);
            }
            else if ((*(unsigned char*)(e + 4) & 1) != 0 &&
                     *(unsigned char*)(e + 0x210) != 0)
            {
                field_5b0--;
                M_521470(*(int*)e);
            }
        }
    }
}

// 0x521580 — sweep the +0x598 entries through Find_5219B0; for each entry with
// a non-zero +0x2C byte and +0x08 bit 1, when 0x5217F0 rejects the +0x00 key,
// decrement +0x5B0 and pass the key to 0x521470.
MATCH_FUNC(0x521580)
void C_cluster_520CE0::Hook_521580()
{
    if (field_80 == 0)
        return;
    for (int i = 0; i < field_598; i++)
    {
        int e = Find_5219B0(i);
        if (e != 0 && *(unsigned char*)(e + 0x2c) != 0 &&
            (*(unsigned char*)(e + 8) & 1) != 0)
        {
            if (M_5217F0(*(int*)e) == 0)
            {
                field_5b0--;
                M_521470(*(int*)e);
            }
        }
    }
}

// 0x5217F0 — key lookup over the +0x00 gate: try Find_5219E0 then +0x258's
// dispatch table, otherwise Find_5219B0 then +0x4C's table; the successful
// dispatch fills a flags local (VC6 reuses the dead a1 slot for it), which
// then yields 1 for bit 0 or bit 2.
class T5217F0Dispatch {
public:
    char pad_00[0x24];
    int (__stdcall *fn_24)(void* a1, int* a2);
    char pad_28[0x30 - 0x28];
    void (__stdcall *fn_30)(void* a1, int a2, int a3, int a4);
    void (__stdcall *fn_34)(void* a1, int a2);
    char pad_38[0x3c - 0x38];
    int (__stdcall *fn_3c)(void* a1, int a2);
};
class T5217F0Sub {
public:
    T5217F0Dispatch* field_00;
};

MATCH_FUNC(0x5217F0)
int C_cluster_520CE0::M_5217F0(int a1)
{
    unsigned int flags;
    if (field_0 == 0)
    {
        int t = Find_5219B0(a1);
        int obj = Find_5219E0(a1);
        T5217F0Sub* sub;
        if ((obj != 0 && (sub = *(T5217F0Sub**)(obj + 0x258)) != 0 &&
             sub->field_00->fn_24(sub, (int*)&flags) == 0) ||
            (t != 0 && (sub = *(T5217F0Sub**)(t + 0x4c)) != 0 &&
             sub->field_00->fn_24(sub, (int*)&flags) == 0))
        {
            if (flags & 1)
                return 1;
            flags &= 0xff;      // kept as a separate statement: the folded
            return (flags >> 2) & 1;  // form drops the original's and eax,0xff
        }
    }
    return 0;
}

// 0x521780 — two-argument lookup: gate on +0x00, find through
// Find_5219B0/Find_5219E0, then report success of the +0x258 object's +0x3C
// dispatch (after reading its +0x298 flag) or of the +0x4C subobject's +0x3C
// dispatch; false on every miss.
MATCH_FUNC(0x521780)
int C_cluster_520CE0::M_521780(int a1, int a2)
{
    if (field_0 == 0)
    {
        int t = Find_5219B0(a1);
        int obj = Find_5219E0(a1);
        if (obj != 0)
        {
            // Both arms are identical; VC6 cross-jumps them and leaves the
            // dead test of the +0x298 byte.
            int r;
            T5217F0Sub* sub;
            if (*(unsigned char*)(obj + 0x298) != 0)
            {
                sub = *(T5217F0Sub**)(obj + 0x258);
                r = !sub->field_00->fn_3c(sub, a2);
            }
            else
            {
                sub = *(T5217F0Sub**)(obj + 0x258);
                r = !sub->field_00->fn_3c(sub, a2);
            }
            return r;
        }
        if (t != 0)
        {
            T5217F0Sub* sub = *(T5217F0Sub**)(t + 0x4c);
            return sub->field_00->fn_3c(sub, a2) == 0;
        }
    }
    return 0;
}

// 0x520D20 — full reset: zero the five +0x84/+0x188/+0x28C/+0x390/+0x494
// 0x104-byte blocks, the +0x10 0x60-byte block and the +0x70..+0x80 scalars
// (setting +0x78 to 6), then clear the +0x598..+0x5BC counters and the key.
MATCH_FUNC(0x520D20)
void C_cluster_520CE0::M_520D20()
{
    field_7c = 0;
    field_80 = 0;
    field_70 = 0;
    field_74 = 0;
    field_8 = 0;
    field_78 = 6;
    memset((char*)this + 0x84, 0, 0x104);
    memset((char*)this + 0x188, 0, 0x104);
    memset((char*)this + 0x28c, 0, 0x104);
    memset((char*)this + 0x390, 0, 0x104);
    memset((char*)this + 0x494, 0, 0x104);
    memset((char*)this + 0x10, 0, 0x60);
    field_59c = 0;
    field_598 = 0;
    field_5a0 = 0;
    field_5a4 = 0;
    field_5a8 = 0;
    field_5b0 = 0;
    field_5ac = 0;
    field_5b4 = 0;
    field_5bc = 0;
    field_5b8 = 0;
    field_0 = 0;
}
#pragma function(memset)

extern void __stdcall sub_5EE380(int a1);

// 0x5215F0 — one-argument activation of a found entry. Gate on +0x00; resolve
// Find_5219B0 then Find_5219E0; the first hit (t) drives its +0x4C subobject's
// +0x24 flags probe, and on bit 0 clear it runs the +0x3C/+0x34/+0x30
// dispatches and sets t's +0x2C byte. The second hit (obj) drives +0x258's
// subobject the same way; on bit 0 clear it optionally runs sub_5EE380(+0x29C),
// runs +0x3C with this->+0x5AC, +0x34 with obj's +0x280, M_521DC0(obj), copies
// +0x28C into +0x23C, then +0x30 and sets obj's +0x210 byte. Either success
// path returns 1 (bit 0 set short-circuits straight to 1); every miss returns 0.
MATCH_FUNC(0x5215F0)
int C_cluster_520CE0::M_5215F0(int a1)
{
    if (field_0 != 0)
        return 0;
    int t = Find_5219B0(a1);
    int obj = Find_5219E0(a1);
    unsigned int flags;
    if (t != 0)
    {
        if (*(T5217F0Sub**)(t + 0x4c) == 0)
            return 0;
        (*(T5217F0Sub**)(t + 0x4c))->field_00->fn_24(
            *(T5217F0Sub**)(t + 0x4c), (int*)&flags);
        if (flags & 1)
            goto success;
        (*(T5217F0Sub**)(t + 0x4c))->field_00->fn_3c(
            *(T5217F0Sub**)(t + 0x4c), field_5ac);
        (*(T5217F0Sub**)(t + 0x4c))->field_00->fn_34(
            *(T5217F0Sub**)(t + 0x4c), 0);
        (*(T5217F0Sub**)(t + 0x4c))->field_00->fn_30(
            *(T5217F0Sub**)(t + 0x4c), 0, 0, 0);
        *(unsigned char*)(t + 0x2c) = 1;
        return 1;
    }
    if (obj != 0)
    {
        if (*(T5217F0Sub**)(obj + 0x258) == 0)
            return 0;
        (*(T5217F0Sub**)(obj + 0x258))->field_00->fn_24(
            *(T5217F0Sub**)(obj + 0x258), (int*)&flags);
        if (flags & 1)
            goto success;
        if (*(unsigned char*)(obj + 0x298) != 0)
            sub_5EE380(*(int*)(obj + 0x29c));
        (*(T5217F0Sub**)(obj + 0x258))->field_00->fn_3c(
            *(T5217F0Sub**)(obj + 0x258), field_5ac);
        (*(T5217F0Sub**)(obj + 0x258))->field_00->fn_34(
            *(T5217F0Sub**)(obj + 0x258), *(int*)(obj + 0x280));
        M_521DC0(obj);
        *(int*)(obj + 0x23c) = *(int*)(obj + 0x28c);
        (*(T5217F0Sub**)(obj + 0x258))->field_00->fn_30(
            *(T5217F0Sub**)(obj + 0x258), 0, 0, 1);
        *(unsigned char*)(obj + 0x210) = 1;
    }
    else
        return 0;
success:
    return 1;
}
