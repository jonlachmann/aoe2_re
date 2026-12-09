// xaudio — the XAudio MP3 decoder library ("XAUDIO", 0x5EDA00..), used by the
// music player (sim/C_cluster_520CE0.cpp: 0x5EDA60 open, 0x5EDCC0 add module).
// Layouts are local views of the decoder object and its private block.
// Prebuilt third-party lib (0x5EDA00-0x5F8ED0; the CRT starts at 0x5F8EE0) built with VC5, not the game's VC6
// SP3: its objects carry no Rich @comp.id, and VC5 reproduces its epilogues (return
// value loaded before the pops, pops never merged). match.py compiles this directory
// with refs/vc5 (TOOLCHAINS); keep it plain C-style code.
#include "Function.hpp"

#ifndef MATCHED_NATIVE
typedef void (__cdecl* XaFn)();
typedef void (__cdecl* XaErrFn)(void* user, int a2, int a3, const char* where,
                                const char* what);

struct XaModuleInfo {             // 0x2C bytes, copied into the module node
    int f0;                       // +0x00
    int f4;                       // +0x04
    XaFn new_8;                   // +0x08
    XaFn new_c;                   // +0x0C
    XaFn open_10;                 // +0x10
    XaFn close_14;                // +0x14
    XaFn read_18;                 // +0x18
    int f1c[4];                   // +0x1C
};
struct XaModule {                 // 0x38 bytes
    int id_0;                     // +0x00
    int f4;                       // +0x04
    XaModuleInfo info;            // +0x08
    XaModule* next_34;            // +0x34
};
struct XaOut14 {                  // 0x1C bytes
    int f0;                       // +0x00
    int f4;                       // +0x04
    int f8;                       // +0x08
    int fc;                       // +0x0C
    int f10;                      // +0x10
    int f14;                      // +0x14
    int f18;                      // +0x18
};
struct XaIn8 {                    // 0x14 bytes
    int f0;                       // +0x00
    unsigned f4;                  // +0x04
    int f8[3];
};
struct XaDecoder;
struct XaInput {                  // +0x4E0C in the private block (0x38 bytes)
    int f0;                       // +0x00
    XaDecoder* owner_4;           // +0x04
    int f8;                       // +0x08
    int fc;                       // +0x0C
    int f10;                      // +0x10
    XaFn fn_14[7];                // +0x14..+0x2C
    int f30;                      // +0x30
    int f34;                      // +0x34
};
struct XaOutput {                 // +0x4E48 in the private block (0x40 bytes)
    int f0;                       // +0x00
    XaDecoder* owner_4;           // +0x04
    int f8;                       // +0x08
    int fc;                       // +0x0C
    int f10;                      // +0x10
    XaFn fn_14[9];                // +0x14..+0x34
    int f38;                      // +0x38
    int f3c;                      // +0x3C
};
struct XaPriv {                   // 0x4EE0 bytes
    void* f0;                     // +0x00
    void* f4;                     // +0x04
    char blk_8[0x4e04 - 8];       // +0x08 (0x5F3160)
    void* buf_4e04;               // +0x4E04
    XaInput* input_4e08;          // +0x4E08
    XaInput input_4e0c;           // +0x4E0C
    XaOutput* output_4e44;        // +0x4E44
    XaOutput output_4e48;         // +0x4E48
    char pad_4e88[8];
    XaModule* modules_4e90;       // +0x4E90
    void* f_4e94;                 // +0x4E94
    void* list_4e98;              // +0x4E98
    int f_4e9c;                   // +0x4E9C
    char blk_4ea0[0x40];          // +0x4EA0 (0x6003C0)
};
struct XaDecoder {                // 0x3C bytes
    const char* name_0;           // +0x00 "XAUDIO"
    void* f4;                     // +0x04
    XaIn8* f8;                    // +0x08
    int* modules_c;               // +0x0C module count
    void* f10;                    // +0x10
    XaOut14* f14;                 // +0x14
    void* user_18;                // +0x18
    int f1c;                      // +0x1C
    XaErrFn error_20;             // +0x20
    int f24;                      // +0x24
    XaFn fn_28;                   // +0x28
    XaFn fn_2c;                   // +0x2C
    XaFn fn_30;                   // +0x30
    XaFn fn_34;                   // +0x34
    XaPriv* priv_38;              // +0x38
};

extern "C" void __cdecl sub_6003C0(void* p, int a2);
extern void* __cdecl sub_5F8F80(int size);
extern void* __cdecl calloc_5F8FF0(int n, int size);
extern void __cdecl sub_5F3160(void* p, XaDecoder* d);
extern void* __cdecl sub_5F0D70();
extern int __cdecl Check_5EDCB0(XaDecoder* d);
extern void __cdecl xa_5F0400(); extern void __cdecl xa_5F0420();
extern void __cdecl xa_5F0440(); extern void __cdecl xa_5F0470();
extern void __cdecl xa_5F04A0(); extern void __cdecl xa_5F04D0();
extern void __cdecl xa_5F0500();
extern void __cdecl xa_5F0640(); extern void __cdecl xa_5F0660();
extern void __cdecl xa_5F0680(); extern void __cdecl xa_5F06C0();
extern void __cdecl xa_5F06F0(); extern void __cdecl xa_5F0720();
extern void __cdecl xa_5F0770(); extern void __cdecl xa_5F07A0();
extern void __cdecl xa_5F07D0();
extern void __cdecl xa_5EFE50(); extern void __cdecl xa_5EFFD0();
extern void __cdecl xa_5F0060(); extern void __cdecl xa_5F0110();
#endif

// 0x5EDA00 — reset the private +0x4EA0 block (0x6003C0 with 1).
MATCH_FUNC(0x5EDA00)
void __cdecl XaReset_5EDA00(void* dec)
{
#ifndef MATCHED_NATIVE
    sub_6003C0(((XaDecoder*)dec)->priv_38->blk_4ea0, 1);
#endif
}

// 0x5EDA60 — create a decoder: the 0x3C object, its five sub-blocks and the
// 0x4EE0 private block with the default input/output method tables. -100 when
// an allocation fails, -104 when the 0x5EDCB0 check fails.
// Under VC6 (matches under VC5): only the epilogue differs: the original runs neg/sbb/and/add and then
// pops edi/esi, ours interleaves the pops into the select (tried ?:, if/return,
// a result local, an inline helper, goto-fail error paths).
MATCH_FUNC(0x5EDA60)
int __stdcall XaOpen_5EDA60(void** out_)
{
#ifndef MATCHED_NATIVE
    XaDecoder** out = (XaDecoder**)out_;
    *out = (XaDecoder*)sub_5F8F80(0x3c);
    if (*out == 0)
        return -100;
    (*out)->f4 = calloc_5F8FF0(0x20, 1);
    if ((*out)->f4 == 0)
        return -100;
    (*out)->f8 = (XaIn8*)calloc_5F8FF0(0x14, 1);
    if ((*out)->f8 == 0)
        return -100;
    (*out)->modules_c = (int*)calloc_5F8FF0(8, 1);
    if ((*out)->modules_c == 0)
        return -100;
    (*out)->f10 = calloc_5F8FF0(0x30, 1);
    if ((*out)->f10 == 0)
        return -100;
    (*out)->f14 = (XaOut14*)calloc_5F8FF0(0x1c, 1);
    if ((*out)->f14 == 0)
        return -100;
    (*out)->f8->f4 = 0x8fbfffff;
    (*out)->f14->f4 = 0;
    (*out)->f14->f10 = -1;
    (*out)->f14->fc = 0;
    (*out)->f14->f14 = 0;
    (*out)->priv_38 = (XaPriv*)calloc_5F8FF0(0x4ee0, 1);
    if ((*out)->priv_38 == 0)
        return -100;
    sub_5F3160((*out)->priv_38->blk_8, *out);
    (*out)->priv_38->f0 = sub_5F0D70();
    (*out)->priv_38->f4 = sub_5F0D70();
    if ((*out)->priv_38->f0 == 0 || (*out)->priv_38->f4 == 0)
        return -100;
    (*out)->f1c = 0;
    (*out)->error_20 = 0;
    (*out)->f24 = 0;
    (*out)->user_18 = 0;
    XaInput* in = &(*out)->priv_38->input_4e0c;
    (*out)->priv_38->input_4e08 = in;
    in->owner_4 = *out;
    in->f30 = 0;
    in->f34 = 0;
    in->f8 = 0;
    in->fc = 0;
    in->f10 = 0;
    in->fn_14[0] = xa_5F0400;
    in->fn_14[1] = xa_5F0420;
    in->fn_14[2] = xa_5F0440;
    in->fn_14[3] = xa_5F0470;
    in->fn_14[4] = xa_5F04A0;
    in->fn_14[5] = xa_5F04D0;
    in->fn_14[6] = xa_5F0500;
    XaOutput* o = &(*out)->priv_38->output_4e48;
    (*out)->priv_38->output_4e44 = o;
    o->owner_4 = *out;
    o->f38 = 0;
    o->f3c = 0;
    o->f8 = 0;
    o->fc = 0;
    o->f10 = 0;
    o->fn_14[0] = xa_5F0640;
    o->fn_14[1] = xa_5F0660;
    o->fn_14[2] = xa_5F0680;
    o->fn_14[3] = xa_5F06C0;
    o->fn_14[5] = xa_5F0720;
    o->fn_14[4] = xa_5F06F0;
    o->fn_14[6] = xa_5F0770;
    o->fn_14[7] = xa_5F07A0;
    o->fn_14[8] = xa_5F07D0;
    (*out)->fn_2c = xa_5EFFD0;
    (*out)->fn_28 = xa_5EFE50;
    (*out)->fn_30 = xa_5F0060;
    (*out)->fn_34 = xa_5F0110;
    (*out)->name_0 = "XAUDIO";
    return Check_5EDCB0(*out) ? 0 : -104;
#else
    return -100;
#endif
}

// 0x5EDCB0 — library version check (0x62EBF8 == 12); the argument is unused.
struct XaDecoder;
extern unsigned char g_62ebf8;
MATCH_FUNC(0x5EDCB0)
int __cdecl Check_5EDCB0(XaDecoder* d)
{
    return g_62ebf8 == 0xc;
}

#ifndef MATCHED_NATIVE
// distinct literals: the original has one copy per use (no string pooling)
static char s_msg0[] = "null 'new' method in module";
static char s_err0[] = "internal error";
static char s_msg1[] = "null 'new' method in module";
static char s_err1[] = "internal error";
static char s_msg2[] = "null 'open' method in module";
static char s_err2[] = "internal error";
static char s_msg3[] = "null 'close' method in module";
static char s_err3[] = "internal error";
static char s_msg4[] = "null 'read' method in module";
static char s_err4[] = "internal error";
#endif
// 0x5EDCC0 — register a codec module: every method must be set (else report
// through the +0x20 error callback and return -102); the copy goes on the
// private +0x4E90 list with the next id, counted in *+0x0C. Returns its id.
// Under VC6 (matches under VC5): the original saves edi in the prologue (all exits pop edi/esi); ours
// pushes edi only around the 0x2C-byte struct copy (rep movsd), which shifts
// every block (tried struct assignment and intrinsic memcpy).
MATCH_FUNC(0x5EDCC0)
int __stdcall XaAddModule_5EDCC0(void* dec_, void* info_)
{
#ifndef MATCHED_NATIVE
    XaDecoder* dec = (XaDecoder*)dec_;
    XaModuleInfo* info = (XaModuleInfo*)info_;
    if (info->new_8 == 0) {
        if (dec->error_20)
            dec->error_20(dec->user_18, 0, 0, s_err0, s_msg0);
        return -102;
    }
    if (info->new_c == 0) {
        if (dec->error_20)
            dec->error_20(dec->user_18, 0, 0, s_err1, s_msg1);
        return -102;
    }
    if (info->open_10 == 0) {
        if (dec->error_20)
            dec->error_20(dec->user_18, 0, 0, s_err2, s_msg2);
        return -102;
    }
    if (info->close_14 == 0) {
        if (dec->error_20)
            dec->error_20(dec->user_18, 0, 0, s_err3, s_msg3);
        return -102;
    }
    if (info->read_18 == 0) {
        if (dec->error_20)
            dec->error_20(dec->user_18, 0, 0, s_err4, s_msg4);
        return -102;
    }
    XaModule* m = (XaModule*)sub_5F8F80(0x38);
    m->info = *info;
    m->f4 = 0;
    m->next_34 = dec->priv_38->modules_4e90;
    dec->priv_38->modules_4e90 = m;
    if (m->next_34)
        m->id_0 = m->next_34->id_0 + 1;
    else
        m->id_0 = 0;
    (*dec->modules_c)++;
    return m->id_0;
#else
    return -102;
#endif
}

#ifndef MATCHED_NATIVE
// Decoder API (stdcall): the input/output stage methods are called through
// the private block's current XaInput (+0x4E08) / XaOutput (+0x4E44).
struct XaInState {                // decoder->f4 (0x20 bytes)
    int f0;                       // +0x00
    int f4;                       // +0x04
    int pos_8;                    // +0x08
    int fc;                       // +0x0C
    int f10;                      // +0x10
};
struct XaOutState {               // decoder->f8 (0x14 bytes)
    int state_0;                  // +0x00
    int f4;                       // +0x04
};
typedef int (__cdecl* XaInFn1)(XaInput* in);
typedef int (__cdecl* XaInFn3)(XaInput* in, int a, int b);
typedef int (__cdecl* XaOutFn1)(XaOutput* o);
typedef int (__cdecl* XaOutFn3)(XaOutput* o, int a, int b);
typedef int (__cdecl* XaOutFn6)(XaOutput* o, int a, int b, int c, int d, int e);
extern void __cdecl XaBitResClear_5F0CE0(struct XaBitRes* r);
extern int __cdecl sub_5F38C0(int a1);
extern void __cdecl sub_5F90B0(void* p);
extern void Set_5F3200(void* obj);
extern void __cdecl sub_5F31D0(void* p);
extern int __cdecl sub_5EE570(XaDecoder* d, int a);
extern int __cdecl sub_5EF1F0(XaDecoder* d, int a);

// 0x5EE460 — clear the decoder's position block.
MATCH_FUNC(0x5EE460)
void Clear_5EE460(int* p)
{
    int zero = 0;
    p[0] = zero;
    p[1] = zero;
    *(int*)((char*)p + 0x2c) = zero;
    *(int*)((char*)p + 0x28) = zero;
    *(int*)((char*)p + 0x24) = zero;
    *(int*)((char*)p + 0x20) = zero;
    p[2] = zero;
}

// Under VC6 (matches under VC5): the xaudio lib never defers stack pops: the original has add esp,4
// after every call, VC6 merges them into one add esp,0x10 (see 0x5F0D70).
MATCH_FUNC(0x5EE520)
void __cdecl XaDecReset_5EE520(XaDecoder* d)
{
    XaBitResClear_5F0CE0((struct XaBitRes*)d->priv_38->f0);
    XaBitResClear_5F0CE0((struct XaBitRes*)d->priv_38->f4);
    sub_5F38C0((int)((char*)d->priv_38 + 0x64));
    *(int*)((char*)d->priv_38 + 0x30) = 0;
    Set_5F3200(d->priv_38->blk_8);
}

MATCH_FUNC(0x5EE620)
int __stdcall XaInputClose_5EE620(XaDecoder* d)
{
    if (sub_5EE570(d, 1))
        return -102;
    sub_5F31D0(d->priv_38->blk_8);
    ((XaInState*)d->f4)->f4 = 0;
    ((XaInState*)d->f4)->fc = 0;
    ((XaInState*)d->f4)->f10 = 0;
    ((XaInState*)d->f4)->f0 = 0;
    if (d->priv_38->buf_4e04 != 0) {
        sub_5F90B0(d->priv_38->buf_4e04);
        d->priv_38->buf_4e04 = 0;
    }
    return ((XaInFn1)d->priv_38->input_4e08->fn_14[1])(d->priv_38->input_4e08);
}

// Under VC6 (matches under VC5): only the pop esi of the n > 0 return is scheduled differently (original
// pops last, ours first: xaudio-lib codegen, see 0x5F0810).
MATCH_FUNC(0x5EE6A0)
int __stdcall XaInputRead_5EE6A0(XaDecoder* d, int a, int b)
{
    if (sub_5EE570(d, 1))
        return -102;
    int n = ((XaInFn3)d->priv_38->input_4e08->fn_14[2])(d->priv_38->input_4e08, a, b);
    if (n > 0) {
        ((XaInState*)d->f4)->pos_8 += n;
        return 0;
    }
    if (n == 0)
        n = -514;
    return n;
}

extern int __stdcall sub_5EE880(XaDecoder* d, float vol);

MATCH_FUNC(0x5EE950)
int __stdcall XaSetVolume_5EE950(XaDecoder* d, float vol)
{
    if (vol < 0.0f)
        vol = 0;
    unsigned n = ((XaInState*)d->f4)->f10;
    if (n > 0)
        vol = vol / n;
    else
        vol = 0;
    return sub_5EE880(d, vol);
}

MATCH_FUNC(0x5EF2A0)
int __stdcall XaOutputClose_5EF2A0(XaDecoder* d)
{
    if (sub_5EF1F0(d, 1))
        return -102;
    ((XaOutState*)d->f8)->f4 = 0;
    ((XaOutState*)d->f8)->state_0 = 0;
    return ((XaOutFn1)d->priv_38->output_4e44->fn_14[1])(d->priv_38->output_4e44);
}

MATCH_FUNC(0x5EF2F0)
int __stdcall XaOutputWrite_5EF2F0(XaDecoder* d, int a, int b, int c, int e, int f)
{
    if (((XaOutState*)d->f8)->state_0 != 1)
        return -102;
    return ((XaOutFn6)d->priv_38->output_4e44->fn_14[2])(d->priv_38->output_4e44, a, b, c, e, f);
}

MATCH_FUNC(0x5EF330)
int __stdcall XaOutputCtl_5EF330(XaDecoder* d, int a, int b)
{
    if (sub_5EF1F0(d, 1))
        return -102;
    return ((XaOutFn3)d->priv_38->output_4e44->fn_14[4])(d->priv_38->output_4e44, a, b);
}
#endif

#ifndef MATCHED_NATIVE
struct XaScale {
    int f0;                       // +0x00
    int f4;                       // +0x04
    int f8;                       // +0x08
    int fc;                       // +0x0C
    int f10;                      // +0x10
};
struct XaListNode {
    int f0[3];
    XaListNode* prev_c;           // +0x0C
    XaListNode* next_10;          // +0x10
};
struct XaCodecInfo {
    int f0;                       // +0x00
    int type_4;                   // +0x04
    int value_8;                  // +0x08
};
extern void __cdecl sub_5F3F10(int a, int b, int c);
extern void __cdecl sub_5F3E80(int a, int b, int c);
extern XaCodecInfo* __cdecl sub_5EFCA0(XaDecoder* d, int a);

MATCH_FUNC(0x5EFAA0)
void __cdecl XaScaleStep_5EFAA0(XaScale* s, unsigned flags)
{
    if ((flags & 0x20000) == 0) {
        s->fc = 1;
        if (flags & 0x10000)
            sub_5F3F10(s->f4, s->f8, s->f10);
        else
            sub_5F3E80(s->f4, s->f8, s->f10);
        return;
    }
    s->f8 *= 2;
}

// Under VC6 (matches under VC5): the original keeps the node in ecx and shares the final store; ours keeps it in eax and tail-duplicates the store (tried a head local, assignment-in-condition, double reads).
MATCH_FUNC(0x5EFE20)
void __cdecl XaListPush_5EFE20(XaDecoder* d, XaListNode* n)
{
    n->prev_c = 0;
    n->next_10 = (XaListNode*)d->priv_38->list_4e98;
    if (n->next_10)
        n->next_10->prev_c = n;
    d->priv_38->list_4e98 = n;
}

MATCH_FUNC(0x5EFE50)
int __stdcall XaGetCodecValue_5EFE50(XaDecoder* d, int a, int* out)
{
    if (d == 0)
        return -101;
    if (a == 0)
        return -101;
    if (out == 0)
        return -101;
    XaCodecInfo* c = sub_5EFCA0(d, a);
    if (c == 0)
        return -800;
    if (c->type_4 != 1)
        return -801;
    *out = c->value_8;
    return 0;
}
#endif

#ifndef MATCHED_NATIVE
// The input and output stages call through the module method table of the
// opened stream: decoder->f4 (input: handle +0x14, table +0x18) and
// decoder->f8 (output: handle +0x08, table +0x0C).
struct XaMethods {                // module method table
    int f0;                       // +0x00
    int f4;                       // +0x04
    int f8;                       // +0x08
    int fc;                       // +0x0C
    int (__cdecl* m_10)(int h);                         // +0x10
    int (__cdecl* m_14)(int h);                         // +0x14
    int (__cdecl* m_18)(int h, int a, int b, int c, int d, int e); // +0x18
    int (__cdecl* m_1c)(int h, int a);                  // +0x1C
    int (__cdecl* m_20)(int h, int a, int b);           // +0x20
    int (__cdecl* m_24)(int h, int a, int b);           // +0x24
    int (__cdecl* m_28)(int h, int a);                  // +0x28
    int (__cdecl* m_2c)(int h);                         // +0x2C
    int (__cdecl* m_30)(int h, int a, int b, int c);    // +0x30
};
struct XaInMethods {              // input module method table
    int f0[4];                    // +0x00
    int (__cdecl* m_10)(int h);                         // +0x10
    int (__cdecl* m_14)(int h);                         // +0x14
    int (__cdecl* m_18)(int h, int a, int b);           // +0x18
    int (__cdecl* m_1c)(int h, int a);                  // +0x1C
    int (__cdecl* m_20)(int h);                         // +0x20
    int (__cdecl* m_24)(int h);                         // +0x24
    int (__cdecl* m_28)(int h, int a, int b, int c);    // +0x28
};
struct XaInStage {                // decoder->f4 (0x20 bytes)
    int f0[5];                    // +0x00
    int h_14;                     // +0x14
    XaInMethods* m_18;            // +0x18
};
struct XaOutStage {               // decoder->f8 (0x14 bytes)
    int f0;                       // +0x00
    int f4;                       // +0x04
    int h_8;                      // +0x08
    XaMethods* m_c;               // +0x0C
};
struct XaOutParams {              // 0x5F0720 defaults
    int f0;                       // +0x00
    int f4;                       // +0x04
    int f8;                       // +0x08
    int fc;                       // +0x0C
    int f10;                      // +0x10
    int f14;                      // +0x14
    int f18;                      // +0x18
};
struct XaStageRef {               // XaInput/XaOutput head
    int f0;                       // +0x00
    struct XaDecView {
        int f0;                   // +0x00
        XaInStage* in_4;          // +0x04
        XaOutStage* out_8;        // +0x08
    }* dec_4;                     // +0x04
};

MATCH_FUNC(0x5F0400)
int __cdecl XaInM10_5F0400(XaStageRef* s)
{
    XaStageRef::XaDecView* d = s->dec_4;
    return d->in_4->m_18->m_10(d->in_4->h_14);
}

MATCH_FUNC(0x5F0420)
int __cdecl XaInM14_5F0420(XaStageRef* s)
{
    XaStageRef::XaDecView* d = s->dec_4;
    return d->in_4->m_18->m_14(d->in_4->h_14);
}

MATCH_FUNC(0x5F0440)
int __cdecl XaInM18_5F0440(XaStageRef* s, int a, int b)
{
    XaStageRef::XaDecView* d = s->dec_4;
    return d->in_4->m_18->m_18(d->in_4->h_14, a, b);
}

MATCH_FUNC(0x5F0470)
int __cdecl XaInM1C_5F0470(XaStageRef* s, int a)
{
    XaStageRef::XaDecView* d = s->dec_4;
    if (d->in_4->m_18->m_1c == 0)
        return -1;
    return d->in_4->m_18->m_1c(d->in_4->h_14, a);
}

MATCH_FUNC(0x5F04A0)
int __cdecl XaInM20_5F04A0(XaStageRef* s)
{
    XaStageRef::XaDecView* d = s->dec_4;
    if (d->in_4->m_18->m_20 == 0)
        return 0;
    return d->in_4->m_18->m_20(d->in_4->h_14);
}

MATCH_FUNC(0x5F04D0)
int __cdecl XaInM24_5F04D0(XaStageRef* s)
{
    XaStageRef::XaDecView* d = s->dec_4;
    if (d->in_4->m_18->m_24 == 0)
        return 0;
    return d->in_4->m_18->m_24(d->in_4->h_14);
}

MATCH_FUNC(0x5F0500)
int __cdecl XaInM28_5F0500(XaStageRef* s, int a, int b, int c)
{
    XaStageRef::XaDecView* d = s->dec_4;
    if (d->in_4->m_18->m_28 == 0)
        return -1;
    return d->in_4->m_18->m_28(d->in_4->h_14, a, b, c);
}

MATCH_FUNC(0x5F0640)
int __cdecl XaOutM10_5F0640(XaStageRef* s)
{
    XaStageRef::XaDecView* d = s->dec_4;
    return d->out_8->m_c->m_10(d->out_8->h_8);
}

MATCH_FUNC(0x5F0660)
int __cdecl XaOutM14_5F0660(XaStageRef* s)
{
    XaStageRef::XaDecView* d = s->dec_4;
    return d->out_8->m_c->m_14(d->out_8->h_8);
}

MATCH_FUNC(0x5F0680)
int __cdecl XaOutM18_5F0680(XaStageRef* s, int a, int b, int c, int e, int f)
{
    XaStageRef::XaDecView* d = s->dec_4;
    return d->out_8->m_c->m_18(d->out_8->h_8, a, b, c, e, f);
}

MATCH_FUNC(0x5F06C0)
int __cdecl XaOutM1C_5F06C0(XaStageRef* s, int a)
{
    XaStageRef::XaDecView* d = s->dec_4;
    if (d->out_8->m_c->m_1c == 0)
        return 0;
    return d->out_8->m_c->m_1c(d->out_8->h_8, a);
}

MATCH_FUNC(0x5F06F0)
int __cdecl XaOutM20_5F06F0(XaStageRef* s, int a, int b)
{
    XaStageRef::XaDecView* d = s->dec_4;
    if (d->out_8->m_c->m_20 == 0)
        return 0;
    return d->out_8->m_c->m_20(d->out_8->h_8, a, b);
}

MATCH_FUNC(0x5F0720)
int __cdecl XaOutM24_5F0720(XaStageRef* s, XaOutParams* p, int b)
{
    XaStageRef::XaDecView* d = s->dec_4;
    if (d->out_8->m_c->m_24 == 0) {
        p->f8 = 1;
        p->fc = 100;
        p->f10 = 100;
        p->f14 = 50;
        p->f18 = 1;
        return 0;
    }
    return d->out_8->m_c->m_24(d->out_8->h_8, (int)p, b);
}

MATCH_FUNC(0x5F0770)
int __cdecl XaOutM28_5F0770(XaStageRef* s, int a)
{
    XaStageRef::XaDecView* d = s->dec_4;
    if (d->out_8->m_c->m_28 == 0)
        return -1;
    return d->out_8->m_c->m_28(d->out_8->h_8, a);
}

MATCH_FUNC(0x5F07A0)
int __cdecl XaOutM2C_5F07A0(XaStageRef* s)
{
    XaStageRef::XaDecView* d = s->dec_4;
    if (d->out_8->m_c->m_2c == 0)
        return 0x8fbfffff;
    return d->out_8->m_c->m_2c(d->out_8->h_8);
}

MATCH_FUNC(0x5F07D0)
int __cdecl XaOutM30_5F07D0(XaStageRef* s, int a, int b, int c)
{
    XaStageRef::XaDecView* d = s->dec_4;
    if (d->out_8->m_c->m_30 == 0)
        return -1;
    return d->out_8->m_c->m_30(d->out_8->h_8, a, b, c);
}
#endif

#ifndef MATCHED_NATIVE
// "Input From Memory" module (0x5F08B0 method table): type 0 reads a static
// "size@address" buffer, type 1 a 0x10000-byte streaming ring buffer.
struct XaMemBuf {                 // type 0 state (0x0C bytes)
    unsigned pos_0;               // +0x00
    unsigned size_4;              // +0x04
    char* data_8;                 // +0x08
};
struct XaMemIn {                  // 0x10 bytes
    int f0;                       // +0x00
    int f4;                       // +0x04
    int type_8;                   // +0x08 0 = static, 1 = streaming
    void* p_c;                    // +0x0C XaMemBuf* / ring buffer
};
struct XaModuleDesc {
    int type_0;                   // +0x000
    int f4;                       // +0x004
    char name_8[0xff];            // +0x008
    char desc_107[0x100];         // +0x107
};
extern "C" int __cdecl sscanf(const char*, const char*, ...);
extern "C" char* __cdecl strcpy(char*, const char*);
#pragma intrinsic(strcpy)
extern void Build_5F3FB0(int* out, int a, int b);
extern int __cdecl sub_5F3FF0(void* r);
extern void __cdecl sub_5F4020(void* r, void* buf, int n);
extern unsigned __cdecl sub_5F4100(void* r);
extern void __cdecl sub_5F4130(void* r, void* buf, int n);
extern int __cdecl sub_5F0910(const char* name);
extern int __cdecl sub_5F0950(XaModuleDesc* d, unsigned flags);
extern int __cdecl sub_5F0AA0(XaMemIn** out, const char* name, int a, int b);
extern int __cdecl sub_5F0B70(XaMemIn* o);
extern int __cdecl sub_5F0BB0(XaMemIn* o);
extern int M_5F0BE0();
extern int __cdecl sub_5F0BF0(XaMemIn* o, void* buf, int n);
extern int __cdecl sub_5F0C80(XaMemIn* o, unsigned pos);
extern bool Check_5F0CB0(int* p);
extern int Get_5F0CC0(void* obj);

// Under VC6 (matches under VC5): xaudio-lib codegen: the original sets eax=-101 before the three pops; VC6 SP5/SP3 sinks it between them (tried if/else, result local, /TC, /G3-/G6, /Ox, /O1, pragmas).
MATCH_FUNC(0x5F0810)
int __stdcall XaMemWrite_5F0810(XaMemIn* o, void* buf, int n)
{
    if (o->type_8 != 1)
        return -101;
    int avail = sub_5F3FF0(o->p_c);
    if (n <= avail) {
        sub_5F4020(o->p_c, buf, n);
        return n;
    }
    sub_5F4020(o->p_c, buf, avail);
    return avail;
}

MATCH_FUNC(0x5F0880)
int __stdcall XaMemReset_5F0880(XaMemIn* o)
{
    if (o->type_8 != 1)
        return -101;
    Build_5F3FB0((int*)o->p_c, (int)((char*)o->p_c + 0x10), 0x10000);
    return 0;
}

MATCH_FUNC(0x5F08B0)
int __stdcall XaMemMethods_5F08B0(void** t)
{
    t[0] = (void*)sub_5F0910;
    t[1] = (void*)sub_5F0950;
    t[2] = (void*)sub_5F0AA0;
    t[3] = (void*)sub_5F0B70;
    t[4] = (void*)sub_5F0BB0;
    t[5] = (void*)M_5F0BE0;
    t[6] = (void*)sub_5F0BF0;
    t[7] = (void*)sub_5F0C80;
    t[8] = (void*)Check_5F0CB0;
    t[9] = (void*)Get_5F0CC0;
    t[10] = 0;
    return 0;
}

MATCH_FUNC(0x5F0910)
int __cdecl XaMemProbe_5F0910(const char* name)
{
    unsigned size;
    unsigned addr;
    if (name == 0 || *name == 0)
        return 0;
    return sscanf(name, "%lx@%lx", &size, &addr) == 2 ? 0 : -1;
}

// Under VC6 (matches under VC5): only the default -101 return differs: the original sets eax before the pops (xaudio-lib codegen, see 0x5F0810); memcpy of the literals matches.
MATCH_FUNC(0x5F0950)
int __cdecl XaMemDesc_5F0950(XaModuleDesc* d, unsigned flags)
{
    if (flags & 1) {
        memcpy(d->name_8, "Input From Memory", sizeof("Input From Memory"));
        memcpy(d->desc_107, "Version 1.0", sizeof("Version 1.0"));
    }
    if (flags & 2)
        d->type_0 = 2;
    if ((flags & 1) == 0 && (flags & 4)) {
        switch (d->type_0) {
        case 0:
            memcpy(d->name_8, "[null or empty string]", sizeof("[null or empty string]"));
            memcpy(d->desc_107, "streaming buffer", sizeof("streaming buffer"));
            d->f4 = 3;
            break;
        case 1:
            memcpy(d->name_8, "size@address", sizeof("size@address"));
            memcpy(d->desc_107, "static buffer", sizeof("static buffer"));
            d->f4 = 1;
            break;
        default:
            return -101;
        }
    }
    return 0;
}

// WIP: the -100/-102 returns set eax before the pops in the original (xaudio-lib codegen, see 0x5F0810); also our final malloc test becomes neg/sbb select and sscanf targets are not the dead param slots.
WIP_FUNC(0x5F0AA0)
int __cdecl XaMemOpen_5F0AA0(XaMemIn** out, const char* name, int a, int b)
{
    XaMemIn* o = (XaMemIn*)sub_5F8F80(0x10);
    if (o == 0)
        return -100;
    *out = o;
    o->f0 = a;
    o->f4 = b;
    if (name != 0 && *name != 0) {
        o->type_8 = 0;
        o->p_c = sub_5F8F80(0xc);
        if (o->p_c == 0)
            return -100;
        unsigned size;
        char* addr;
        if (sscanf(name, "%lx@%lx", &size, &addr) != 2)
            return -102;
        ((XaMemBuf*)o->p_c)->pos_0 = 0;
        ((XaMemBuf*)o->p_c)->data_8 = addr;
        ((XaMemBuf*)o->p_c)->size_4 = size;
        return 0;
    }
    o->type_8 = 1;
    o->p_c = sub_5F8F80(0x10010);
    if (o->p_c == 0)
        return -100;
    return 0;
}

MATCH_FUNC(0x5F0B70)
int __cdecl XaMemClose_5F0B70(XaMemIn* o)
{
    if (o != 0) {
        switch (o->type_8) {
        case 0:
            sub_5F90B0(o->p_c);
            break;
        case 1:
            sub_5F90B0(o->p_c);
            return 0;
        }
    }
    return 0;
}

MATCH_FUNC(0x5F0BB0)
int __cdecl XaMemRewind_5F0BB0(XaMemIn* o)
{
    switch (o->type_8) {
    case 1:
        Build_5F3FB0((int*)o->p_c, (int)((char*)o->p_c + 0x10), 0x10000);
    }
    return 0;
}

MATCH_FUNC(0x5F0BE0)
int M_5F0BE0()
{
    return 0;
}

// Under VC6 (matches under VC5): the xor/-103/-514 returns set eax before the pops in the original (xaudio-lib codegen, see 0x5F0810); `lea [eax+edi]` operand order also differs.
MATCH_FUNC(0x5F0BF0)
int __cdecl XaMemRead_5F0BF0(XaMemIn* o, void* buf, int n)
{
    switch (o->type_8) {
    case 0: {
        XaMemBuf* m = (XaMemBuf*)o->p_c;
        if (m->pos_0 + n <= m->size_4) {
            memcpy(buf, m->data_8 + m->pos_0, n);
            ((XaMemBuf*)o->p_c)->pos_0 += n;
            return n;
        }
        return -514;
    }
    case 1:
        if (sub_5F4100(o->p_c) >= (unsigned)n) {
            sub_5F4130(o->p_c, buf, n);
            return n;
        }
        return -103;
    }
    return 0;
}

MATCH_FUNC(0x5F0C80)
int __cdecl XaMemSeek_5F0C80(XaMemIn* o, unsigned pos)
{
    if (o->type_8 != 0)
        return -102;
    XaMemBuf* m = (XaMemBuf*)o->p_c;
    if (pos >= m->size_4)
        return -101;
    m->pos_0 = pos;
    return 0;
}

// Bit-reservoir pair (0x24 bytes): two 0x440-byte buffers.
struct XaBitRes {
    int* a_0;                     // +0x00
    int* b_4;                     // +0x04
    int* cur_8;                   // +0x08
    int fc;                       // +0x0C
    int f10;                      // +0x10
    int f14;                      // +0x14
    int f18;                      // +0x18
    int f1c[2];
};

MATCH_FUNC(0x5F0CB0)
bool Check_5F0CB0(int* p)
{
    return *(int*)((char*)p + 8) == 0;
}

class S5F0CC0Node {
public:
    char pad_00[4];
    int field_4;
};
class S5F0CC0 {
public:
    char pad_00[8];
    void* field_8;
    S5F0CC0Node* field_c;
};

MATCH_FUNC(0x5F0CC0)
int Get_5F0CC0(S5F0CC0* obj)
{
    if (obj->field_8 != 0)
        return 0;
    return obj->field_c->field_4;
}

// Under VC6 (matches under VC5): only the store's SIB order differs ([edx+eax-4] original vs ours [eax+edx-4]); tried a[i], *(i+a), byte-offset loops, do-while, cached pointer.
MATCH_FUNC(0x5F0CE0)
void __cdecl XaBitResClear_5F0CE0(XaBitRes* r)
{
    int i;
    if (r->a_0 != 0)
        for (i = 0; i < 0x110; i++)
            i[r->a_0] = 0;
    if (r->b_4 != 0)
        for (i = 0; i < 0x110; i++)
            i[r->b_4] = 0;
    r->f18 = 0;
    r->cur_8 = r->a_0;
}

struct XaHybrid {
    int a[32][18];                // +0x0000
    int b[18][32];                // +0x0900
    int c[32][18];                // +0x1200
};

MATCH_FUNC(0x5F0D30)
void __cdecl XaHybridClear_5F0D30(XaHybrid* h)
{
    for (int i = 0; i < 32; i++)
        for (int j = 0; j < 18; j++) {
            h->a[i][j] = 0;
            h->b[j][i] = 0;
            h->c[i][j] = 0;
        }
}

// Under VC6 (matches under VC5): the original pops after each of the two failure-path frees (add esp,4 twice); VC6 merges them into add esp,8.
MATCH_FUNC(0x5F0D70)
XaBitRes* __cdecl XaBitResNew_5F0D70()
{
    XaBitRes* r = (XaBitRes*)sub_5F8F80(0x24);
    if (r == 0)
        return 0;
    r->fc = 0;
    r->a_0 = (int*)sub_5F8F80(0x440);
    if (r->a_0 == 0) {
        sub_5F90B0(r);
        return 0;
    }
    r->b_4 = (int*)sub_5F8F80(0x440);
    if (r->b_4 == 0) {
        sub_5F90B0(r->a_0);
        sub_5F90B0(r);
        return 0;
    }
    r->f10 = 0;
    XaBitResClear_5F0CE0(r);
    return r;
}

MATCH_FUNC(0x5F0DF0)
void __cdecl XaBitResFree_5F0DF0(XaBitRes* r)
{
    if (r->a_0 != 0)
        sub_5F90B0(r->a_0);
    if (r->b_4 != 0)
        sub_5F90B0(r->b_4);
    sub_5F90B0(r);
}
#endif

#ifndef MATCHED_NATIVE
// Layer III decoder pieces: bitstream core (private +0x08), ring buffers,
// frame header, stereo processing.
struct XaBits {                   // private +0x08
    XaDecoder* dec_0;             // +0x00
    int* buf_4;                   // +0x04
    int* rd_8;                    // +0x08
    int* buf_c;                   // +0x0C
    int* f10;                     // +0x10
    int* f14;                     // +0x14
    int f18;                      // +0x18
    int bits_1c;                  // +0x1C
    int f20;                      // +0x20
    int f24;                      // +0x24
    int f28;                      // +0x28
};
struct XaRing {
    unsigned base_0;                // +0x00
    unsigned end_4;                 // +0x04
    unsigned wr_8;                  // +0x08
    unsigned rd_c;                  // +0x0C
};
struct XaHeader {
    int id_0;                     // +0x00
    int layer_4;                  // +0x04
    int f8;                       // +0x08
    int bitrate_c;                // +0x0C
    int rate_10;                  // +0x10
    int f14;                      // +0x14
    int f18;                      // +0x18
    int mode_1c;                  // +0x1C
    int ext_20;                   // +0x20
};
struct XaFrameInfo {
    int f0;                       // +0x00
    int f4;                       // +0x04
    int f8;                       // +0x08
    int bitrate_c;                // +0x0C
    int rate_10;                  // +0x10
    int mode_14;                  // +0x14
};
struct XaChan {                   // 0x1B04 bytes
    XaHybrid h;                   // +0x0000
    int count_1b00;               // +0x1B00
};
struct XaL3 {
    XaHeader hdr;                 // +0x000
    char pad_24[0x580 - 0x24];
    int f580;                     // +0x580
    int ms_584;                   // +0x584
    int is_588;                   // +0x588
    XaChan ch[2];                 // +0x58C
};
struct XaWin {
    int f0[3];
    float* a_c;                   // +0x0C
    float* b_10;                  // +0x10
};
extern int g_630e20[][16];
extern int g_630fa0[][4];
extern int __cdecl sub_5F4850(int a, XaL3* s);
extern int __cdecl sub_5F4B20(int a, XaL3* s);
extern int __cdecl sub_5F50C0(int a, XaL3* s, int c, int e);
extern int __cdecl sub_5F5A20(int a, XaL3* s, int e);

MATCH_FUNC(0x5F3130)
void __cdecl XaWinMul_5F3130(XaWin* w)
{
    for (int i = 0; i < 32; i++)
        w->a_c[i] = w->b_10[i] * w->a_c[i];
}

// Under VC6 (matches under VC5): the original pops after each malloc (add esp,4 twice); VC6 merges them (xaudio lib never defers pops, see 0x5EE520).
MATCH_FUNC(0x5F3160)
int __cdecl XaBitsInit_5F3160(XaBits* b, XaDecoder* d)
{
    b->dec_0 = d;
    b->bits_1c = 0x20;
    b->buf_4 = (int*)sub_5F8F80(0x800);
    b->rd_8 = b->buf_4;
    b->f24 = 0;
    int* t = (int*)sub_5F8F80(0x1000);
    b->buf_c = t;
    b->f14 = t;
    b->f10 = t;
    b->f18 = 0;
    if (b->buf_4 != 0 && t != 0) {
        b->f28 = 0;
        b->f20 = 1;
        return 0;
    }
    return -100;
}

MATCH_FUNC(0x5F31D0)
void __cdecl XaBitsReset_5F31D0(XaBits* b)
{
    b->bits_1c = 0x20;
    b->rd_8 = b->buf_4;
    b->f10 = b->buf_c;
    b->f14 = b->buf_c;
    b->f18 = 0;
    b->f28 = 0;
    b->f24 = 0;
}

class S5F3200 {
public:
    char pad_00[0xc];
    int field_c;
    int field_10;
    int field_14;
    int field_18;
};

MATCH_FUNC(0x5F3200)
void Set_5F3200(S5F3200* obj)
{
    int v = obj->field_c;
    obj->field_18 = 0;
    obj->field_10 = v;
    obj->field_14 = v;
}

MATCH_FUNC(0x5F3220)
void __cdecl XaBitsFree_5F3220(XaBits* b)
{
    if (b->buf_4 != 0) {
        sub_5F90B0(b->buf_4);
        b->buf_4 = 0;
    }
    if (b->buf_c != 0) {
        sub_5F90B0(b->buf_c);
        b->buf_c = 0;
    }
}

MATCH_FUNC(0x5F3290)
void __cdecl XaBitsSkip_5F3290(XaBits* b, int n)
{
    b->bits_1c += n;
    if (b->bits_1c > 32) {
        b->bits_1c -= 32;
        b->rd_8--;
    }
}

// 0x5F38C0 — cdecl forwarder to 0x5F46A0 with one argument.
extern int __cdecl sub_5F46A0(int a1);
MATCH_FUNC(0x5F38C0)
int __cdecl sub_5F38C0(int a1)
{
    return sub_5F46A0(a1);
}

// Matches under VC5 once the helpers above it are in the TU (per-TU state).
MATCH_FUNC(0x5F3A80)
unsigned __cdecl XaBe32_5F3A80(const unsigned char* p)
{
    return ((((p[0] << 8) | p[1]) << 8 | p[2]) << 8) | p[3];
}

MATCH_FUNC(0x5F3E20)
void __cdecl XaHeaderInfo_5F3E20(XaHeader* h, XaFrameInfo* o)
{
    o->f4 = 2 - h->id_0;
    o->f8 = 4 - h->layer_4;
    o->mode_14 = h->mode_1c;
    o->bitrate_c = g_630e20[h->id_0 * 3 - h->layer_4][h->bitrate_c];
    o->rate_10 = g_630fa0[h->id_0][h->rate_10];
}

MATCH_FUNC(0x5F3FB0)
void Build_5F3FB0(int* out, int a, int b)
{
    out[0] = a;
    out[1] = a + b;
    out[3] = a;
    out[2] = a;
}

// Under VC6 (matches under VC5): the original pushes edi/esi only in the wrap-around path (late push) and keeps base in edi; ours computes end - wr - base in esi/edx.
MATCH_FUNC(0x5F3FF0)
int __cdecl XaRingFree_5F3FF0(XaRing* r)
{
    if (r->wr_8 < r->rd_c)
        return r->rd_c - r->wr_8 - 1;
    return (r->end_4 - r->base_0) - r->wr_8 + r->rd_c - 1;
}

// WIP: register roles: original rd in esi, wr in ecx, late `push edi` in the wrap path; ours rd edx, wr esi and the short path first.
WIP_FUNC(0x5F4100)
int __cdecl XaRingUsed_5F4100(XaRing* r)
{
    if (r->rd_c > r->wr_8)
        return (r->end_4 - r->base_0) - r->rd_c + r->wr_8;
    return r->wr_8 - r->rd_c;
}

// Under VC6 (matches under VC5): the original pops after each call (add esp,4 twice); VC6 merges them (see 0x5EE520).
MATCH_FUNC(0x5F46A0)
void __cdecl XaL3Clear_5F46A0(XaL3* s)
{
    XaHybridClear_5F0D30(&s->ch[0].h);
    XaHybridClear_5F0D30(&s->ch[1].h);
}

MATCH_FUNC(0x5F4730)
int __cdecl XaSideInfoSize_5F4730(XaHeader* h)
{
    if (h->id_0 == 1)
        return h->mode_1c == 3 ? 17 : 32;
    return h->mode_1c == 3 ? 9 : 17;
}

// Under VC6 (matches under VC5): the original pushes esi at entry; VC6 pushes it late inside the mode==1 branch.
MATCH_FUNC(0x5F47D0)
void __cdecl XaL3Mode_5F47D0(XaL3* s)
{
    if (s->hdr.id_0 == 1)
        s->f580 = 2;
    else
        s->f580 = 1;
    if (s->hdr.mode_1c == 1) {
        s->is_588 = s->hdr.ext_20 & 1;
        s->ms_584 = s->hdr.ext_20 & 2;
    } else {
        s->ms_584 = 0;
        s->is_588 = 0;
    }
}

MATCH_FUNC(0x5F4820)
int __cdecl XaL3SideInfo_5F4820(int a, XaL3* s)
{
    if (s->hdr.id_0 == 1)
        return sub_5F4850(a, s);
    return sub_5F4B20(a, s);
}

MATCH_FUNC(0x5F5080)
int __cdecl XaL3Scale_5F5080(int a, XaL3* s, int c, int e)
{
    if (s->hdr.id_0 == 1)
        return sub_5F50C0(a, s, c, e);
    return sub_5F5A20(a, s, e);
}

// WIP: the original walks two pointers (eax/ecx, counter edx, this in esi); VC6 turns the second into a difference index [ecx+eax] (tried indices, pointers, down counter).
WIP_FUNC(0x5F6D60)
void __cdecl XaL3MidSide_5F6D60(XaL3* s)
{
    float* a = (float*)s->ch[0].h.a;
    float* b = (float*)s->ch[1].h.a;
    for (int i = 576; i != 0; i--) {
        float t = *a;
        *a = *b + *a;
        *b = t - *b;
        a++;
        b++;
    }
    if (s->ch[0].count_1b00 < s->ch[1].count_1b00)
        s->ch[1].count_1b00 = s->ch[0].count_1b00;
    else
        s->ch[0].count_1b00 = s->ch[1].count_1b00;
}
#endif
