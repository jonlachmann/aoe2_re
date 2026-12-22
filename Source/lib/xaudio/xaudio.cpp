// Function order: not address order on purpose (structure pass 5, decision 4): library code with
// macro-written bodies; this is the order in which every function here matches.
// xaudio — the XAudio MP3 decoder library ("XAUDIO", 0x5EDA00..), used by the
// music player (sim/C_cluster_520CE0.cpp: 0x5EDA60 open, 0x5EDCC0 add module).
// Layouts are local views of the decoder object and its private block.
// Prebuilt third-party lib (0x5EDA00-0x5F8ED0; the CRT starts at 0x5F8EE0) built with VC5, not the game's VC6
// SP3: its objects carry no Rich @comp.id, and VC5 reproduces its epilogues (return
// value loaded before the pops, pops never merged). match.py compiles this directory
// with refs/vc5 (TOOLCHAINS); keep it plain C-style code.
#include "Function.hpp"
#ifndef MATCHED_NATIVE
#include <setjmp.h>
#endif

struct XaRing {
    unsigned base_0;                // +0x00
    unsigned end_4;                 // +0x04
    unsigned wr_8;                  // +0x08
    unsigned rd_c;                  // +0x0C
};

// 0x5F4100 out of address order on purpose: VC5 register roles for this tiny
// body depend on the TU state before it; place it first (like 0x5F3A80).
// Matched with Scripts/permute (removed wr local; ordered r->wr_8 + (r->end_4 - r->base_0) - rd).
// Dead pad local pad0 keeps the TU symbol counter unchanged for later XAudio MATCH_FUNCs.
MATCH_FUNC(0x5F4100)
int __cdecl XaRingUsed_5F4100(XaRing* r)
{
    int pad0 = 0;
    unsigned rd = r->rd_c;
    unsigned n;
    if (rd <= r->wr_8)
        n = r->wr_8 - rd;
    else
        n = r->wr_8 + (r->end_4 - r->base_0) - rd;
    return n;
}

// 0x5F3A80 out of address order on purpose: VC5's load scheduling for this
// body depends on the TU state before it (it flipped as unrelated functions
// were added above it); as the first function it is stable.
MATCH_FUNC(0x5F3A80)
unsigned __cdecl XaBe32_5F3A80(const unsigned char* p)
{
    return ((((p[0] << 8) | p[1]) << 8 | p[2]) << 8) | p[3];
}

#ifndef MATCHED_NATIVE
// 0x5F38D0 also sits out of address order, for the same reason as 0x5F3A80
// (its four header-byte loads are a scheduling tie that VC5 breaks by TU state).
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
    int f24;                      // +0x24 copyright
    int f28;                      // +0x28 original
    int f2c;                      // +0x2C emphasis
};
struct XaFrameInfo {
    int f0;                       // +0x00
    int f4;                       // +0x04
    int f8;                       // +0x08
    int bitrate_c;                // +0x0C
    int rate_10;                  // +0x10
    int mode_14;                  // +0x14
};
extern int g_xa_samplerate_table_630fa0[][4];
extern void* __cdecl sub_5F8F80(int size);
extern void __cdecl sub_5F3D90(unsigned h, XaHeader* o);
extern int __cdecl sub_5F3CE0(XaHeader* h);
extern void __cdecl sub_5F3E20(XaHeader* h, XaFrameInfo* o);
extern unsigned __cdecl sub_5F3A80(const unsigned char* p);

// 0x5F38D0 — parse the first frame: duration from size/bitrate, or from the
// Xing VBR header (frame count, TOC) when present.
MATCH_FUNC(0x5F38D0)
int __cdecl XaParseXing_5F38D0(unsigned size, unsigned char* buf, XaFrameInfo* fi,
                               unsigned* dur, void** toc, int* vbr)
{
    XaHeader hd;
    unsigned h = ((((buf[0] << 8) | buf[1]) << 8 | buf[2]) << 8) | buf[3];
    if ((h & 0xffe00000) != 0xffe00000)
        return 0;
    sub_5F3D90(h, &hd);
    if (!sub_5F3CE0(&hd))
        return 0;
    sub_5F3E20(&hd, fi);
    buf += 4;
    *dur = size / (fi->bitrate_c * 1000 / 8);
    *vbr = 0;
    if (hd.id_0 == 1) {
        if (hd.mode_1c == 3)
            buf += 17;
        else
            buf += 32;
    } else {
        if (hd.mode_1c == 3)
            buf += 9;
        else
            buf += 17;
    }
    if (buf[0] == 'X' && buf[1] == 'i' && buf[2] == 'n' && buf[3] == 'g') {
        buf += 4;
        unsigned flags = sub_5F3A80(buf);
        buf += 4;
        if (flags & 1) {
            *dur = sub_5F3A80(buf) * 1152 / g_xa_samplerate_table_630fa0[hd.id_0][hd.rate_10];
            buf += 4;
            if (*dur)
                fi->bitrate_c = size / *dur * 8 / 1000;
            else
                fi->bitrate_c = 0;
            *vbr = 1;
        }
        if (flags & 2)
            buf += 4;
        if (flags & 4) {
            *toc = sub_5F8F80(100);
            if (*toc)
                memcpy(*toc, buf, 100);
        }
        return 1;
    }
    return 1;
}

#endif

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
    short* f4;                       // +0x04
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
struct XaCb;
struct XaPriv {                   // 0x4EE0 bytes
    void* f0;                     // +0x00
    void* f4;                     // +0x04
    char blk_8[0x4e00 - 8];       // +0x08 (0x5F3160)
    int f_4e00;                   // +0x4E00
    void* buf_4e04;               // +0x4E04
    XaInput* input_4e08;          // +0x4E08
    XaInput input_4e0c;           // +0x4E0C
    XaOutput* output_4e44;        // +0x4E44
    XaOutput output_4e48;         // +0x4E48
    char pad_4e88[8];
    XaModule* modules_4e90;       // +0x4E90
    void* f_4e94;                 // +0x4E94
    void* list_4e98;              // +0x4E98
    XaCb* cb_4e9c;                // +0x4E9C
    char blk_4ea0[0x40];          // +0x4EA0 (0x6003C0)
};
struct XaDecoder {                // 0x3C bytes
    const char* name_0;           // +0x00 "XAUDIO"
    struct XaInState* f4;         // +0x04 input state (every use cast it there)
    XaIn8* f8;                    // +0x08
    int* modules_c;               // +0x0C module count
    struct XaPos* f10;            // +0x10 position state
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

struct XaModuleDesc {
    int type_0;                   // +0x000
    int f4;                       // +0x004
    char name_8[0xff];            // +0x008
    char desc_107[0x100];         // +0x107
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
    (*out)->f4 = (XaInState*)calloc_5F8FF0(0x20, 1);
    if ((*out)->f4 == 0)
        return -100;
    (*out)->f8 = (XaIn8*)calloc_5F8FF0(0x14, 1);
    if ((*out)->f8 == 0)
        return -100;
    (*out)->modules_c = (int*)calloc_5F8FF0(8, 1);
    if ((*out)->modules_c == 0)
        return -100;
    (*out)->f10 = (XaPos*)calloc_5F8FF0(0x30, 1);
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
typedef int (__cdecl* XaProbeFn)(const char* name);

// 0x5EDEC0 — find an input module: by id, or (id == -1) the first whose probe
// accepts the name.
MATCH_FUNC(0x5EDEC0)
XaModule* __cdecl XaFindInput_5EDEC0(XaDecoder* d, int id, const char* name)
{
    XaModule* m = d->priv_38->modules_4e90;
    if (m == 0)
        return 0;
    for (; m; m = m->next_34) {
        if (id == -1) {
            if (((XaProbeFn)m->info.f0)(name) == 0)
                return m;
        } else if (m->id_0 == id)
            return m;
    }
    return 0;
}
#endif

#ifndef MATCHED_NATIVE
// Decoder API (stdcall): the input/output stage methods are called through
// the private block's current XaInput (+0x4E08) / XaOutput (+0x4E44).
struct XaInState {                // decoder->f4 (0x20 bytes)
    int f0;                       // +0x00 1 = open
    int f4;                       // +0x04 flags
    unsigned pos_8;               // +0x08
    unsigned fc;                  // +0x0C size
    unsigned f10;                 // +0x10 duration
    int h_14;                     // +0x14 module handle
    XaModuleInfo* m_18;           // +0x18 module methods
    char* name_1c;                // +0x1C
};
struct XaPos {                    // decoder->f10 (0x30 bytes)
    int f0;                       // +0x00
    float f4;                     // +0x04
    int f8;                       // +0x08
    int fc;                       // +0x0C
    int f10;                      // +0x10
    int f14;                      // +0x14
    int f18;                      // +0x18
    int f1c;                      // +0x1C
    int time_20[4];               // +0x20
};
struct XaOutState {               // decoder->f8 (0x14 bytes)
    int state_0;                  // +0x00 1 = open
    int f4;                       // +0x04
    int h_8;                      // +0x08 module handle
    struct XaOutModuleInfo* m_c;  // +0x0C module methods
    char* name_10;                // +0x10
};
typedef int (__cdecl* XaInFn1)(XaInput* in);
typedef int (__cdecl* XaInFn3)(XaInput* in, int a, int b);
typedef int (__cdecl* XaInFn2)(XaInput* in, unsigned a);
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
extern int __stdcall sub_5EF2A0(XaDecoder* d);
extern XaModule* __cdecl sub_5EDEC0(XaDecoder* d, int id, const char* name);
extern int __stdcall sub_5EE2F0(XaDecoder* d);
extern int __stdcall sub_5EE620(XaDecoder* d);
extern void __cdecl sub_5EE520(XaDecoder* d);
extern void __cdecl sub_5EE460(void* p);
extern void __cdecl sub_5EE480(XaDecoder* d);
extern int __stdcall sub_5EE6A0(XaDecoder* d, void* buf, int n);
extern int __stdcall sub_5EE700(XaDecoder* d, unsigned pos);
extern void __cdecl sub_5EE7E0(float sec, int* out);
extern int __cdecl sub_5F38D0(unsigned size, void* buf, void* a, unsigned* dur,
                              void** toc, int* f);
extern "C" char* __cdecl sub_6087A9(const char* s);
typedef int (__cdecl* XaInNewFn)(int* h, const char* name, XaModule* m, XaDecoder* d);
typedef int (__cdecl* XaInDelFn)(int h);

// 0x5EE200 — open the input stream `name` with module `id` (-1: probe).
MATCH_FUNC(0x5EE200)
int __stdcall XaInputOpen_5EE200(XaDecoder* d, const char* name, int id)
{
    if (name == 0)
        name = "";
    XaModule* m = sub_5EDEC0(d, id, name);
    if (m == 0)
        return id != -1 ? -507 : -508;
    if (d->f4->h_14 != 0 && d->f4->m_18 == &m->info
        && d->f4->name_1c != 0
        && strcmp(d->f4->name_1c, name) == 0)
        return 0;
    sub_5EE2F0(d);
    d->f4->f0 = 0;
    d->f4->name_1c = sub_6087A9(name);
    if (d->f4->name_1c == 0)
        return -100;
    d->f4->m_18 = &m->info;
    int r = ((XaInNewFn)d->f4->m_18->new_8)(&d->f4->h_14, name, m, d);
    if (r != 0) {
        d->f4->h_14 = 0;
        return r;
    }
    d->f4->f4 = 0;
    return 0;
}

// 0x5EE2F0 — close and free the input stream.
MATCH_FUNC(0x5EE2F0)
int __stdcall XaInputFree_5EE2F0(XaDecoder* d)
{
    if (d->f4->name_1c != 0) {
        sub_5F90B0(d->f4->name_1c);
        d->f4->name_1c = 0;
    }
    XaInState* in = d->f4;
    if (in->h_14 != 0) {
        if (in->m_18 != 0) {
            if (in->f0 == 1)
                sub_5EE620(d);
            ((XaInDelFn)d->f4->m_18->new_c)(d->f4->h_14);
            d->f4->h_14 = 0;
            return 0;
        }
        if (d->error_20)
            d->error_20(d->user_18, 0, 0, "internal error", "null input module");
        return -102;
    }
    return 0;
}

// 0x5EE380 — start the opened input: open the device, reset the decoder.
MATCH_FUNC(0x5EE380)
int __stdcall XaInputStart_5EE380(XaDecoder* d)
{
    if (sub_5EE570(d, 0))
        return -102;
    int r = ((XaInFn1)d->priv_38->input_4e08->fn_14[0])(d->priv_38->input_4e08);
    if (r != 0)
        return r;
    d->f4->pos_8 = 0;
    if (d->f4->fc == 0)
        d->f4->fc = ((XaInFn1)d->priv_38->input_4e08->fn_14[5])(d->priv_38->input_4e08);
    d->f10->f8 = 0;
    d->f10->fc = 0;
    d->f10->f10 = 0;
    d->f10->f14 = 0;
    d->f10->f18 = 0;
    d->f10->f1c = 0;
    sub_5F31D0(d->priv_38->blk_8);
    d->f4->f0 = 1;
    sub_5EE520(d);
    sub_5EE460(d->f10);
    d->priv_38->f_4e00 = 0;
    d->f4->f4 = ((XaInFn1)d->priv_38->input_4e08->fn_14[4])(d->priv_38->input_4e08);
    sub_5EE480(d);
    return 0;
}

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

// 0x5EE480 — read the stream header (0xC4 bytes) for the size/duration/TOC.
MATCH_FUNC(0x5EE480)
void __cdecl XaInputProbe_5EE480(XaDecoder* d)
{
    char buf[0xc4];
    if (d->priv_38->buf_4e04 != 0) {
        sub_5F90B0(d->priv_38->buf_4e04);
        d->priv_38->buf_4e04 = 0;
    }
    if (d->f4->f4 & 1) {
        if (sub_5EE6A0(d, buf, 0xc4) == 0) {
            if (sub_5F38D0(d->f4->fc, buf, &d->f10->f8,
                           &d->f4->f10, &d->priv_38->buf_4e04,
                           &d->priv_38->f_4e00))
                d->f10->f8 = 1;
        }
        sub_5EE700(d, 0);
    }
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

// 0x5EE570 — check the input stage is in state `want` (0 closed, 1 open).
static char s_ic_err0[] = "internal error";
static char s_ic_msg0[] = "null input module";
static char s_ic_err1[] = "internal error";
static char s_ic_msg1[] = "null input device";
static char s_ic_err2[] = "internal error";
static char s_ic_msg2[] = "input not open";
static char s_ic_err3[] = "internal error";
static char s_ic_msg3[] = "input not closed";
MATCH_FUNC(0x5EE570)
int __cdecl XaInputCheck_5EE570(XaDecoder* d, int want)
{
    XaInState* in = d->f4;
    if (in->m_18 == 0) {
        if (d->error_20)
            d->error_20(d->user_18, 0, 0, s_ic_err0, s_ic_msg0);
        return -102;
    }
    if (in->h_14 == 0) {
        if (d->error_20)
            d->error_20(d->user_18, 0, 0, s_ic_err1, s_ic_msg1);
        return -102;
    }
    if (in->f0 != want) {
        if (want == 1) {
            if (d->error_20)
                d->error_20(d->user_18, 0, 0, s_ic_err2, s_ic_msg2);
        } else {
            if (d->error_20)
                d->error_20(d->user_18, 0, 0, s_ic_err3, s_ic_msg3);
        }
        return -102;
    }
    return 0;
}

MATCH_FUNC(0x5EE620)
int __stdcall XaInputClose_5EE620(XaDecoder* d)
{
    if (sub_5EE570(d, 1))
        return -102;
    sub_5F31D0(d->priv_38->blk_8);
    d->f4->f4 = 0;
    d->f4->fc = 0;
    d->f4->f10 = 0;
    d->f4->f0 = 0;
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
        d->f4->pos_8 += n;
        return 0;
    }
    if (n == 0)
        n = -514;
    return n;
}

// 0x5EE700 — seek the input to byte `pos` (clamped to the size).
MATCH_FUNC(0x5EE700)
int __stdcall XaInputSeek_5EE700(XaDecoder* d, unsigned pos)
{
    if (sub_5EE570(d, 1))
        return -102;
    XaInState* in = d->f4;
    if ((in->f4 & 1) && in->fc != 0) {
        if (pos > in->fc)
            pos = in->fc;
        in->pos_8 = pos;
        d->f10->f4 = (float)pos / d->f4->fc;
        sub_5EE7E0(d->f4->f10 * d->f10->f4, d->f10->time_20);
        sub_5F31D0(d->priv_38->blk_8);
        sub_5EE520(d);
        return ((XaInFn2)d->priv_38->input_4e08->fn_14[3])(d->priv_38->input_4e08, pos);
    }
    return -1;
}

// 0x5EE7E0 — seconds to h/m/s/hundredths.
MATCH_FUNC(0x5EE7E0)
void __cdecl XaSecToTime_5EE7E0(float sec, int* out)
{
    int h = (int)sec / 3600;
    out[0] = h;
    float r = sec - h * 3600;
    int m = (int)r / 60;
    out[1] = m;
    r -= m * 60;
    out[2] = (int)r;
    out[3] = (int)(r * 100.0 - out[2] * 100);
}

// 0x5EE880 — seek to a fraction 0..1 of the stream (through the Xing TOC
// when the header had one).
MATCH_FUNC(0x5EE880)
int __stdcall XaInputSeekFrac_5EE880(XaDecoder* d, float f)
{
    if (f < 0.0f)
        f = 0.0f;
    if (f > 1.0f)
        f = 1.0f;
    unsigned char* toc = (unsigned char*)d->priv_38->buf_4e04;
    if (toc != 0) {
        float x = f * 100.0f;
        int i = (int)x;
        float b;
        if (i == 100) {
            b = 256.0f;
            i = 99;
        } else
            b = toc[i + 1];
        float a = toc[i];
        f = (a + (b - a) * (x - i)) * (1.0f / 256.0f);
    }
    return sub_5EE700(d, (unsigned)(d->f4->fc * f));
}

extern int __stdcall sub_5EE880(XaDecoder* d, float vol);

MATCH_FUNC(0x5EE950)
int __stdcall XaSetVolume_5EE950(XaDecoder* d, float vol)
{
    if (vol < 0.0f)
        vol = 0;
    unsigned n = d->f4->f10;
    if (n > 0)
        vol = vol / n;
    else
        vol = 0;
    return sub_5EE880(d, vol);
}

// 0x5EE9F0 — h/m/s/hundredths (0x5EE7E0's output) back to seconds.
MATCH_FUNC(0x5EE9F0)
float __cdecl XaTimeToSec_5EE9F0(int* t)
{
    float s = t[2] + t[3] * 0.01f;
    s += t[1] * 60.0f;
    return s + t[0] * 3600.0f;
}

// 0x5EEA30 — input method 6 (0x2C) with three arguments.
typedef int (__cdecl* XaInFn4)(XaInput* in, int a, int b, int c);
MATCH_FUNC(0x5EEA30)
int __stdcall XaInputCtl_5EEA30(XaDecoder* d, int a, int b, int c)
{
    if (sub_5EE570(d, 1))
        return -102;
    return ((XaInFn4)d->priv_38->input_4e08->fn_14[6])(d->priv_38->input_4e08, a, b, c);
}

struct XaOutModuleInfo {          // 0x34 bytes
    XaFn probe_0;                 // +0x00
    XaFn info_4;                  // +0x04
    XaFn new_8;                   // +0x08
    XaFn del_c;                   // +0x0C
    XaFn open_10;                 // +0x10
    XaFn close_14;                // +0x14
    XaFn write_18;                // +0x18
    int f1c[6];                   // +0x1C
};
struct XaOutModule {              // 0x40 bytes
    int id_0;                     // +0x00
    int f4;                       // +0x04
    XaOutModuleInfo info;         // +0x08
    XaOutModule* next_3c;         // +0x3C
};
static char s_om_msg0[] = "null 'new' method in module";
static char s_om_err0[] = "internal error";
static char s_om_msg1[] = "null 'new' method in module";
static char s_om_err1[] = "internal error";
static char s_om_msg2[] = "null 'open' method in module";
static char s_om_err2[] = "internal error";
static char s_om_msg3[] = "null 'close' method in module";
static char s_om_err3[] = "internal error";
static char s_om_msg4[] = "null 'write' method in module";
static char s_om_err4[] = "internal error";

// 0x5EEA70 — register an output module (list +0x4E94, count modules_c[1]).
MATCH_FUNC(0x5EEA70)
int __stdcall XaAddOutModule_5EEA70(XaDecoder* dec, XaOutModuleInfo* info)
{
    if (info->new_8 == 0) {
        if (dec->error_20)
            dec->error_20(dec->user_18, 0, 0, s_om_err0, s_om_msg0);
        return -102;
    }
    if (info->del_c == 0) {
        if (dec->error_20)
            dec->error_20(dec->user_18, 0, 0, s_om_err1, s_om_msg1);
        return -102;
    }
    if (info->open_10 == 0) {
        if (dec->error_20)
            dec->error_20(dec->user_18, 0, 0, s_om_err2, s_om_msg2);
        return -102;
    }
    if (info->close_14 == 0) {
        if (dec->error_20)
            dec->error_20(dec->user_18, 0, 0, s_om_err3, s_om_msg3);
        return -102;
    }
    if (info->write_18 == 0) {
        if (dec->error_20)
            dec->error_20(dec->user_18, 0, 0, s_om_err4, s_om_msg4);
        return -102;
    }
    XaOutModule* m = (XaOutModule*)sub_5F8F80(0x40);
    m->info = *info;
    m->f4 = 0;
    m->next_3c = (XaOutModule*)dec->priv_38->f_4e94;
    dec->priv_38->f_4e94 = m;
    if (m->next_3c)
        m->id_0 = m->next_3c->id_0 + 1;
    else
        m->id_0 = 0;
    dec->modules_c[1]++;
    return m->id_0;
}

extern XaOutModule* __cdecl sub_5EEC70(XaDecoder* d, int id, const char* name);
typedef int (__cdecl* XaInfoFn)(XaModuleDesc* desc, unsigned flags);
static char s_um_name[] = "unknown module name";
static char s_um_empty0[] = "";
static char s_um_dev[] = "unknown device name";
static char s_um_empty1[] = "";

// 0x5EEBB0 — describe output module `id` (its info method, else defaults).
MATCH_FUNC(0x5EEBB0)
int __stdcall XaOutModuleInfo_5EEBB0(XaDecoder* d, int id, XaModuleDesc* desc, unsigned flags)
{
    XaOutModule* m = sub_5EEC70(d, id, 0);
    if (m == 0)
        return -507;
    if (m->info.info_4 != 0)
        return ((XaInfoFn)m->info.info_4)(desc, flags);
    if (flags & 1) {
        memcpy(desc->name_8, s_um_name, sizeof(s_um_name));
        memcpy(desc->desc_107, s_um_empty0, 1);
    }
    if (flags & 2)
        desc->type_0 = 1;
    if ((flags & 1) == 0 && (flags & 4)) {
        if (desc->type_0 > 0)
            return -101;
        memcpy(desc->name_8, s_um_dev, sizeof(s_um_dev));
        memcpy(desc->desc_107, s_um_empty1, 1);
        desc->f4 = 1;
    }
    return 0;
}

// 0x5EEC70 — find an output module by id, or (id == -1) by probing the name.
MATCH_FUNC(0x5EEC70)
XaOutModule* __cdecl XaFindOutput_5EEC70(XaDecoder* d, int id, const char* name)
{
    XaOutModule* m = (XaOutModule*)d->priv_38->f_4e94;
    if (m == 0)
        return 0;
    for (; m; m = m->next_3c) {
        if (id == -1) {
            if (((XaProbeFn)m->info.probe_0)(name) == 0)
                return m;
        } else if (m->id_0 == id)
            return m;
    }
    return 0;
}

typedef int (__cdecl* XaOutDelFn)(int h);

// 0x5EF0D0 — close and free the output stream.
MATCH_FUNC(0x5EF0D0)
int __stdcall XaOutputFree_5EF0D0(XaDecoder* d)
{
    if (((XaOutState*)d->f8)->name_10 != 0) {
        sub_5F90B0(((XaOutState*)d->f8)->name_10);
        ((XaOutState*)d->f8)->name_10 = 0;
    }
    XaOutState* o = (XaOutState*)d->f8;
    if (o->h_8 != 0) {
        if (o->m_c != 0) {
            if (o->state_0 == 1)
                sub_5EF2A0(d);
            ((XaOutDelFn)((XaOutState*)d->f8)->m_c->del_c)(((XaOutState*)d->f8)->h_8);
            ((XaOutState*)d->f8)->h_8 = 0;
            return 0;
        }
        if (d->error_20)
            d->error_20(d->user_18, 0, 0, "internal error", "null output module");
        return -102;
    }
    return 0;
}

static char s_oc_err0[] = "internal error";
static char s_oc_msg0[] = "null output module";
static char s_oc_err1[] = "internal error";
static char s_oc_msg1[] = "null output device";
static char s_oc_err2[] = "internal error";
static char s_oc_msg2[] = "output not open";
static char s_oc_err3[] = "internal error";
static char s_oc_msg3[] = "output not closed";
// 0x5EF1F0 — check the output stage is in state `want` (0 closed, 1 open).
MATCH_FUNC(0x5EF1F0)
int __cdecl XaOutputCheck_5EF1F0(XaDecoder* d, int want)
{
    XaOutState* o = (XaOutState*)d->f8;
    if (o->m_c == 0) {
        if (d->error_20)
            d->error_20(d->user_18, 0, 0, s_oc_err0, s_oc_msg0);
        return -102;
    }
    if (o->h_8 == 0) {
        if (d->error_20)
            d->error_20(d->user_18, 0, 0, s_oc_err1, s_oc_msg1);
        return -102;
    }
    if (o->state_0 != want) {
        if (want == 1) {
            if (d->error_20)
                d->error_20(d->user_18, 0, 0, s_oc_err2, s_oc_msg2);
        } else {
            if (d->error_20)
                d->error_20(d->user_18, 0, 0, s_oc_err3, s_oc_msg3);
        }
        return -102;
    }
    return 0;
}

MATCH_FUNC(0x5EF2A0)
int __stdcall XaOutputClose_5EF2A0(XaDecoder* d)
{
    if (sub_5EF1F0(d, 1))
        return -102;
    ((XaOutState*)d->f8)->f4 = 0;
    d->f8->f0 = 0;
    return ((XaOutFn1)d->priv_38->output_4e44->fn_14[1])(d->priv_38->output_4e44);
}

MATCH_FUNC(0x5EF2F0)
int __stdcall XaOutputWrite_5EF2F0(XaDecoder* d, int a, int b, int c, int e, int f)
{
    if (d->f8->f0 != 1)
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

extern int __cdecl sub_5F3AB0(void* bits, void* r0, void* r1, void* a, void* hdr,
                              XaOut14* o, XaDecoder* d);
extern void __cdecl sub_5EFAA0(XaOut14* s, unsigned flags);
extern void __cdecl sub_5EF8E0(XaDecoder* d);
extern void __cdecl sub_5F3E20(void* h, XaFrameInfo* o);
typedef int (__cdecl* XaOutFnP)(XaOutput* o, int* v);

// 0x5EF7A0 — decode one frame (setjmp guard: the bitstream longjmps on error).
MATCH_FUNC(0x5EF7A0)
int __stdcall XaDecodeFrame_5EF7A0(XaDecoder* d, int keep)
{
    if (d == 0)
        return -101;
    if (d->f4->f0 != 1) {
        if (d->error_20)
            d->error_20(d->user_18, 0, 0, "internal error", "input not open");
        return -102;
    }
    XaOut14* o = d->f14;
    int fc = o->fc;
    int f10 = o->f10;
    int f14 = o->f14;
    if (keep == 0)
        keep = (int)((char*)d->priv_38 + 0x3c00);
    o->f4 = (short*)keep;
    d->f14->fc = 2;
    if (setjmp((int*)d->priv_38->blk_4ea0))
        return -600;
    int r = sub_5F3AB0(d->priv_38->blk_8, d->priv_38->f0, d->priv_38->f4,
                       d->priv_38->pad_4e88, (char*)d->priv_38 + 0x64, d->f14, d);
    if (r == 0) {
        sub_5EFAA0(d->f14, ((XaOutState*)d->f8)->f4);
        d->f14->f0 = r;
        if (d->f14->fc != fc)
            d->f14->f0 |= 1;
        if (d->f14->f10 != f10) {
            d->f14->f0 |= 2;
            d->f14->f0 |= 4;
        }
        if (d->f14->f14 != f14)
            d->f14->f0 |= 4;
        sub_5EF8E0(d);
    }
    return r;
}

// 0x5EF8E0 — after a frame: update the stream info, bitrate average,
// duration and the play-time display.
MATCH_FUNC(0x5EF8E0)
void __cdecl XaFrameDone_5EF8E0(XaDecoder* d)
{
    XaPos* pos;
    d->f10->f0++;
    if (d->priv_38->f_4e00 == 0) {
        XaFrameInfo fi;
        sub_5F3E20((char*)d->priv_38 + 0x64, &fi);
        d->f10->f8 = 0;
        pos = d->f10;
        if (fi.f4 != pos->fc || fi.f8 != pos->f10 || fi.rate_10 != pos->f18
            || fi.mode_14 != pos->f1c) {
            *(XaFrameInfo*)&pos->f8 = fi;
            d->f10->f8 = 1;
        }
        pos = d->f10;
        int old = pos->f14;
        if (old != fi.bitrate_c) {
            if (old == 0)
                pos->f14 = fi.bitrate_c;
            else
                pos->f14 = (old * 31 + fi.bitrate_c) / 32;
            if (d->f10->f14 != old)
                d->f10->f8 = 1;
        }
        if (d->f10->f14 != 0)
            d->f4->f10 = d->f4->fc / (d->f10->f14 * 1000 / 8);
    } else
        d->f10->f8 = 0;
    unsigned size = d->f4->fc;
    if (size == 0 && d->f10->f14 != 0)
        sub_5EE7E0((float)(d->f4->pos_8 * 8 / (d->f10->f14 * 1000)),
                   d->f10->time_20);
    else {
        d->f10->f4 = (float)d->f4->pos_8 / size;
        sub_5EE7E0(d->f4->f10 * d->f10->f4,
                   d->f10->time_20);
    }
    if (((XaOutState*)d->f8)->h_8 != 0 && (((XaOutState*)d->f8)->f4 & 0x400000)) {
        int v;
        if (((XaOutFnP)d->priv_38->output_4e44->fn_14[6])(d->priv_38->output_4e44, &v) == 0)
            d->f14->f18 = v;
        else
            d->f14->f18 = 0;
    }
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

struct XaVar {                    // named decoder variable (list +0x4E98)
    char* name_0;                 // +0x00
    int type_4;                   // +0x04 0 = string, 1 = int
    int value_8;                  // +0x08
    XaVar* prev_c;                // +0x0C
    XaVar* next_10;               // +0x10
};
typedef void (__cdecl* XaCbFn)(int user, const char* name, int value);
struct XaCb {                     // variable watcher (list +0x4E9C)
    char* name_0;                 // +0x00
    int user_4;                   // +0x04
    XaCbFn fn_8;                  // +0x08
    XaCb* next_c;                 // +0x0C
    XaCb* prev_10;                // +0x10
};

// 0x5EFC10 — notify the watchers of variable v (`removed`: value 0).
MATCH_FUNC(0x5EFC10)
void __cdecl XaVarNotify_5EFC10(XaDecoder* d, XaVar* v, int removed)
{
    XaCb* c = d->priv_38->cb_4e9c;
    while (c) {
        if (strcmp(c->name_0, v->name_0) == 0) {
            if (removed)
                c->fn_8(c->user_4, v->name_0, 0);
            else {
                int val;
                switch (v->type_4) {
                case 0:
                    val = v->value_8;
                    break;
                case 1:
                    val = (int)&v->value_8;
                    break;
                default:
                    continue;       // original bug: skips the advance
                }
                c->fn_8(c->user_4, v->name_0, val);
            }
        }
        c = c->next_c;
    }
}

// 0x5EFCA0 — find a variable by name.
MATCH_FUNC(0x5EFCA0)
XaVar* __cdecl XaVarFind_5EFCA0(XaDecoder* d, const char* name)
{
    XaVar* v;
    for (v = (XaVar*)d->priv_38->list_4e98; v; v = v->next_10)
        if (strcmp(name, v->name_0) == 0)
            break;
    return v;
}

// 0x5EFD00 — unlink and free a variable.
MATCH_FUNC(0x5EFD00)
void __cdecl XaVarFree_5EFD00(XaDecoder* d, XaVar* v)
{
    if (v->prev_c)
        v->prev_c->next_10 = v->next_10;
    else
        d->priv_38->list_4e98 = v->next_10;
    if (v->next_10)
        v->next_10->prev_c = v->prev_c;
    if (v->type_4 == 0 && v->value_8 != 0)
        sub_5F90B0((void*)v->value_8);
    sub_5F90B0(v->name_0);
    sub_5F90B0(v);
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

extern XaVar* __cdecl sub_5EFCA0_v(XaDecoder* d, const char* name);
extern "C" char* __cdecl strcpy(char*, const char*);
#pragma intrinsic(strcpy)

// 0x5EFFD0 — read a string variable.
MATCH_FUNC(0x5EFFD0)
int __stdcall XaGetCodecString_5EFFD0(XaDecoder* d, const char* name, char* out)
{
    if (d == 0)
        return -101;
    if (name == 0)
        return -101;
    if (out == 0)
        return -101;
    XaVar* v = sub_5EFCA0_v(d, name);
    if (v == 0)
        return -800;
    if (v->type_4 != 0)
        return -801;
    strcpy(out, (char*)v->value_8);
    return 0;
}

// 0x5F0060 — add a variable watcher.
MATCH_FUNC(0x5F0060)
int __stdcall XaAddWatch_5F0060(XaDecoder* d, const char* name, int user, XaCbFn fn, XaCb** out)
{
    if (d == 0)
        return -101;
    if (name == 0)
        return -101;
    if (fn == 0)
        return -101;
    XaCb* c = (XaCb*)sub_5F8F80(0x14);
    if (c == 0)
        return -100;
    c->name_0 = sub_6087A9(name);
    c->user_4 = user;
    c->fn_8 = fn;
    c->next_c = d->priv_38->cb_4e9c;
    c->prev_10 = 0;
    if (c->next_c)
        c->next_c->prev_10 = c;
    d->priv_38->cb_4e9c = c;
    *out = c;
    return 0;
}

// 0x5F0110 — remove a watcher. The search loop never advances (original bug).
MATCH_FUNC(0x5F0110)
int __stdcall XaRemoveWatch_5F0110(XaDecoder* d, XaCb* h)
{
    XaPriv* priv = d->priv_38;
    XaCb* c = priv->cb_4e9c;
    if (d == 0)
        return -101;
    if (h == 0)
        return -101;
    while (c) {
        if (c == h) {
            if (c->prev_10)
                c->prev_10->next_c = c->next_c;
            else
                priv->cb_4e9c = c->next_c;
            if (c->next_c)
                c->next_c->prev_10 = c->prev_10;
            sub_5F90B0(c->name_0);
            sub_5F90B0(c);
            return 0;
        }
    }
    return -1;
}

extern void __cdecl sub_5F3220(void* b);
extern void __cdecl sub_5F0DF0(void* r);
extern void __cdecl sub_5EFD00(XaDecoder* d, XaVar* v);
extern int __stdcall sub_5EF0D0(XaDecoder* d);
typedef void (__cdecl* XaStageDtor)(XaDecoder* owner);

// 0x5F0190 — destroy the decoder and everything it owns.
MATCH_FUNC(0x5F0190)
int __stdcall XaClose_5F0190(XaDecoder* d)
{
    if (d->f4->h_14)
        sub_5EE2F0(d);
    XaInput* in = d->priv_38->input_4e08;
    while (in && in->f0) {
        XaInput* next = (XaInput*)in->f30;
        if (in->f10)
            ((XaStageDtor)in->f10)(in->owner_4);
        sub_5F90B0(in);
        in = next;
    }
    XaModule* m = d->priv_38->modules_4e90;
    while (m) {
        XaModule* next = m->next_34;
        sub_5F90B0(m);
        m = next;
    }
    sub_5F90B0(d->f4);
    if (((XaOutState*)d->f8)->h_8)
        sub_5EF0D0(d);
    XaOutput* o = d->priv_38->output_4e44;
    while (o && o->f0) {
        XaOutput* next = (XaOutput*)o->f38;
        if (o->f10)
            ((XaStageDtor)o->f10)(o->owner_4);
        sub_5F90B0(o);
        o = next;
    }
    XaOutModule* om = (XaOutModule*)d->priv_38->f_4e94;
    while (om) {
        XaOutModule* next = om->next_3c;
        sub_5F90B0(om);
        om = next;
    }
    sub_5F90B0(d->f8);
    if (d->f10)
        sub_5F90B0(d->f10);
    if (d->f14)
        sub_5F90B0(d->f14);
    sub_5F3220(d->priv_38->blk_8);
    sub_5F0DF0(d->priv_38->f0);
    sub_5F0DF0(d->priv_38->f4);
    if (d->priv_38->buf_4e04) {
        sub_5F90B0(d->priv_38->buf_4e04);
        d->priv_38->buf_4e04 = 0;
    }
    sub_5F90B0(d->modules_c);
    XaVar* v = (XaVar*)d->priv_38->list_4e98;
    while (v) {
        XaVar* next = v->next_10;
        sub_5EFD00(d, v);
        v = next;
    }
    XaCb* c = d->priv_38->cb_4e9c;
    while (c) {
        XaCb* next = c->next_c;
        sub_5F90B0(c->name_0);
        sub_5F90B0(c);
        c = next;
    }
    sub_5F90B0(d->priv_38);
    sub_5F90B0(d);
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

// The trailing `return 0` shared by both arms (if/else, no return in the
// sscanf arm) keeps VC5 from folding the last malloc test into neg/sbb.
MATCH_FUNC(0x5F0AA0)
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
    } else {
        o->type_8 = 1;
        o->p_c = sub_5F8F80(0x10010);
        if (o->p_c == 0)
            return -100;
    }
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
    int f24;                      // +0x24 read state
    int f28;                      // +0x28 next header pending
    XaHeader hdr_2c;              // +0x2C next frame's header
};
struct XaChan {                   // 0x1B04 bytes
    XaHybrid h;                   // +0x0000
    int count_1b00;               // +0x1B00
};
struct XaGr {                     // granule/channel side info (0x148 bytes)
    int len_0;                    // +0x00 part2_3_length
    int f4;                       // +0x04
    int bigv_8;                   // +0x08 big_values
    int gain_c;                   // +0x0C global_gain
    int sfc_10;                   // +0x10 scalefac_compress
    int win_14;                   // +0x14 window_switching_flag
    int type_18;                  // +0x18 block type
    int f1c;                      // +0x1C mixed block
    int tsel_20[3];               // +0x20 table_select
    int subgain_2c[3];            // +0x2C subblock_gain
    int r0_38;                    // +0x38 region0_count
    int r1_3c;                    // +0x3C region1_count
    int reg1_40;                  // +0x40 region1 start
    int reg2_44;                  // +0x44 region2 start
    int pre_48;                   // +0x48 preflag
    int sfs_4c;                   // +0x4C scalefac_scale
    int c1t_50;                   // +0x50 count1table_select
    char rest_54[0x148 - 0x54];
};
struct XaL3 {
    XaHeader hdr;                 // +0x000
    int f30;                      // +0x030
    int f34;                      // +0x034 main_data_begin
    int f38;                      // +0x038 sum of part2_3_length
    int f3c;                      // +0x03C private bits
    int scfsi_40[2][4];           // +0x040
    XaGr gr[2][2];                // +0x060
    int f580;                     // +0x580 granules
    int ms_584;                   // +0x584
    int is_588;                   // +0x588
    XaChan ch[2];                 // +0x58C
    int f3b94;                    // +0x3B94 down-sampling shift
};
struct XaL2Sb {                   // per-subband (0x16C bytes)
    unsigned char* alloc_0;       // +0x000 allocation table (byte 0: bits)
    int bits_4[2];                // +0x004 allocation per channel
    int f0c[8];                   // +0x00C
    int scfsi_2c[2];              // +0x02C
    char rest_34[0x16c - 0x34];
};
struct XaL2 {                     // Layer I/II state
    XaHeader hdr;                 // +0x000
    int jsbound_30;               // +0x030
    int sblimit_34;               // +0x034
    XaL2Sb sb[32];                // +0x038
    char pad_2db8[0x2eb8 - 0x2db8];
    void* dec_2eb8;               // +0x2EB8
};
struct XaWin {
    int f0[3];
    float* a_c;                   // +0x0C
    float* b_10;                  // +0x10
};
struct XaSynth {                  // polyphase synthesis state (XaWin view)
    int f0;                       // +0x00
    int f4;                       // +0x04
    int f8;                       // +0x08
    float* a_c;                   // +0x0C
    float* b_10;                  // +0x10
    int f14;                      // +0x14
    int f18;                      // +0x18
    short* out_1c;                // +0x1C
    int stride_20;                // +0x20
};
extern int g_xa_bitrate_table_630e20[][16];
extern int g_xa_samplerate_table_630fa0[][4];
extern int __cdecl sub_5F4850(int a, XaL3* s);
extern int __cdecl sub_5F4B20(int a, XaL3* s);
extern int __cdecl sub_5F50C0(int a, XaL3* s, int c, int e);
extern int __cdecl sub_5F5A20(int a, XaL3* s, int e);

// 0x5F1D20 — hybrid filter for an all-zero subband: output the overlap
// from the previous granule and clear it.
MATCH_FUNC(0x5F1D20)
void __cdecl XaHybridZero_5F1D20(XaHybrid* h, int sb)
{
    h->b[0][sb] = h->c[sb][0];
    h->c[sb][0] = 0;
    h->b[1][sb] = h->c[sb][1];
    h->c[sb][1] = 0;
    h->b[2][sb] = h->c[sb][2];
    h->c[sb][2] = 0;
    h->b[3][sb] = h->c[sb][3];
    h->c[sb][3] = 0;
    h->b[4][sb] = h->c[sb][4];
    h->c[sb][4] = 0;
    h->b[5][sb] = h->c[sb][5];
    h->c[sb][5] = 0;
    h->b[6][sb] = h->c[sb][6];
    h->c[sb][6] = 0;
    h->b[7][sb] = h->c[sb][7];
    h->c[sb][7] = 0;
    h->b[8][sb] = h->c[sb][8];
    h->c[sb][8] = 0;
    h->b[9][sb] = h->c[sb][9];
    h->c[sb][9] = 0;
    h->b[10][sb] = h->c[sb][10];
    h->c[sb][10] = 0;
    h->b[11][sb] = h->c[sb][11];
    h->c[sb][11] = 0;
    h->b[12][sb] = h->c[sb][12];
    h->c[sb][12] = 0;
    h->b[13][sb] = h->c[sb][13];
    h->c[sb][13] = 0;
    h->b[14][sb] = h->c[sb][14];
    h->c[sb][14] = 0;
    h->b[15][sb] = h->c[sb][15];
    h->c[sb][15] = 0;
    h->b[16][sb] = h->c[sb][16];
    h->c[sb][16] = 0;
    h->b[17][sb] = h->c[sb][17];
    h->c[sb][17] = 0;
}

// 0x5F1E90 — write silence for the sub-sampled-away output slots.
MATCH_FUNC(0x5F1E90)
void __cdecl XaSynthSkip_5F1E90(XaSynth* s)
{
    if (s == 0)
        return;
    int mask = 0;
    if (s->f14)
        mask = (1 << s->f14) - 1;
    for (int i = 0; i < 32; i++) {
        if ((mask & i) == 0) {
            *s->out_1c = 0;
            s->out_1c += s->stride_20;
        }
    }
}

extern void __cdecl sub_5F3130(XaSynth* s);
extern void __cdecl sub_5F1F20(XaSynth* s);
extern void __cdecl sub_5F2C80(XaSynth* s);
extern void __cdecl sub_5F4280(XaSynth* s);

// 0x5F1ED0 — one synthesis step: window, DCT, output, advance the ring.
MATCH_FUNC(0x5F1ED0)
void __cdecl XaSynthStep_5F1ED0(XaSynth* s)
{
    if (s->b_10)
        sub_5F3130(s);
    sub_5F1F20(s);
    if (s->f14)
        sub_5F2C80(s);
    else
        sub_5F4280(s);
    s->f18 = (s->f18 - 1) & 15;
    s->f8 = (s->f8 == s->f0) ? s->f4 : s->f0;
}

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
extern unsigned g_xa_getbits_masks_62ecf8[];

// 0x5F32C0 — read n bits (MSB first) from the 32-bit word stream.
MATCH_FUNC(0x5F32C0)
unsigned __cdecl XaGetBits_5F32C0(XaBits* b, int n)
{
    b->bits_1c -= n;
    if (b->bits_1c > 0)
        return (*(unsigned*)b->rd_8 >> b->bits_1c) & g_xa_getbits_masks_62ecf8[n];
    if (b->bits_1c == 0) {
        b->bits_1c = 32;
        return *(unsigned*)b->rd_8++ & g_xa_getbits_masks_62ecf8[n];
    }
    b->bits_1c += 32;
    b->rd_8++;
    return ((((unsigned*)b->rd_8)[-1] << (32 - b->bits_1c))
            | (*(unsigned*)b->rd_8 >> b->bits_1c)) & g_xa_getbits_masks_62ecf8[n];
}

extern int __cdecl sub_5F3380(void* a, void* b);

// 0x5F3340 — sync: retry 0x5F3380 while it reports -600 (lost sync).
MATCH_FUNC(0x5F3340)
int __cdecl XaSync_5F3340(void* a, void* b)
{
    int r;
    do {
        r = sub_5F3380(a, b);
        if (r == 0)
            return 0;
    } while (r == -600);
    return r;
}

// 0x5F3650 — byte-swap n bytes (rounded up to words) in place.
MATCH_FUNC(0x5F3650)
void __cdecl XaSwap32_5F3650(unsigned char* p, unsigned n)
{
    int k = (n + 3) >> 2;
    while (k > 0) {
        unsigned char* q = p;
        p += 4;
        k--;
        unsigned char a = q[0];
        unsigned char b = q[1];
        q[0] = q[3];
        q[1] = q[2];
        q[2] = b;
        q[3] = a;
    }
}

extern void __cdecl sub_5F3D90(unsigned h, XaHeader* o);

// 0x5F3690 — read bytes until a frame sync (11 set bits) and parse the header.
MATCH_FUNC(0x5F3690)
int __cdecl XaFindHeader_5F3690(XaDecoder** d, XaHeader* o)
{
    unsigned char buf[4];
    int r = sub_5EE6A0(*d, buf, 4);
    if (r != 0)
        return r;
    unsigned h = (((((buf[0] << 8) | buf[1]) << 8) | buf[2]) << 8) | buf[3];
    while ((h & 0xffe00000) != 0xffe00000) {
        unsigned char c;
        r = sub_5EE6A0(*d, &c, 1);
        if (r != 0)
            return r;
        h = (h << 8) | c;
    }
    sub_5F3D90(h, o);
    return 0;
}

extern int __cdecl sub_5F3690(XaBits* b, XaHeader* h);
extern int __cdecl sub_5F3CE0(XaHeader* h);
extern int __cdecl sub_5F34E0(XaBits* b, XaHeader* h);
extern void __cdecl sub_5F3C80(XaHeader* h, int* size, int* side);
extern void __cdecl sub_5F3650(void* p, int n);
extern unsigned __cdecl sub_5F32C0(XaBits* b, int n);

// 0x5F3380 — read the next frame (header, side info, main data).
// 2026-12-20 MATCH: the resync loop is `r = find; while (r == 0) { if (check) goto found; r = find; }
// return r;` (2 finds + 1 check, rotated like the original), and the f28 test is an if/else whose
// else arm is the `goto find`. The loop alone (blk 16) broke MATCH 0x5F6D60 later in this VC5 TU;
// with the if/else form everything stays green.
MATCH_FUNC(0x5F3380)
int __cdecl XaNextFrame_5F3380(XaBits* b, XaHeader* h)
{
    int r;
    if (b->f24 == 0) {
        if (b->f28 != 0) {
            *h = b->hdr_2c;
            b->f28 = 0;
        } else
            goto find;
found:
        b->f24 = 1;
    }
    if (b->f24 == 1 || b->f24 == 2 || b->f24 == 3) {
        r = sub_5F34E0(b, h);
        if (r != 0)
            return r;
        b->f24 = 4;
    }
    if (b->f24 == 4) {
        unsigned char buf[4];
        r = sub_5EE6A0(b->dec_0, buf, 4);
        if (r < 0) {
            b->f28 = 0;
            if (r == -514) {
                b->f24 = 0;
                return 0;
            }
            return r;
        }
        unsigned v = (((((buf[0] << 8) | buf[1]) << 8) | buf[2]) << 8) | buf[3];
        b->f24 = 0;
        if ((v & 0xffe00000) != 0xffe00000)
            return -600;
        sub_5F3D90(v, &b->hdr_2c);
        if (!sub_5F3CE0(&b->hdr_2c))
            return -600;
        b->f28 = 1;
    }
    return 0;
find:
    r = sub_5F3690(b, h);
    while (r == 0) {
        if (sub_5F3CE0(h))
            goto found;
        r = sub_5F3690(b, h);
    }
    return r;
}

// 0x5F34E0 — read the frame body: side info + main data into the reservoir
// ring for Layer III, the whole frame otherwise.
MATCH_FUNC(0x5F34E0)
int __cdecl XaReadFrame_5F34E0(XaBits* b, XaHeader* h)
{
    int size;
    int side;
    int r;
    sub_5F3C80(h, &size, &side);
    b->bits_1c = 32;
    b->rd_8 = b->buf_4;
    size -= 4;
    if (h->layer_4 == 1) {
        if (h->f8 == 0)
            side += 2;
        if (b->f24 == 1) {
            r = sub_5EE6A0(b->dec_0, b->buf_4, side);
            if (r != 0)
                return r;
            if (b->f20)
                sub_5F3650(b->buf_4, side);
            b->f24 = 2;
        }
        if (b->f24 == 2 || b->f24 == 3) {
            char* w = (char*)b->f14;
            int n = size - side;
            if (b->f24 == 2)
                b->f10 = (int*)w;
            if (w + n <= (char*)b->buf_c + 0x1000) {
                r = sub_5EE6A0(b->dec_0, w, n);
                if (r != 0)
                    return r;
                b->f14 = (int*)((char*)b->f14 + n);
            } else {
                int k = (char*)b->buf_c + 0x1000 - w;
                n -= k;
                if (b->f24 == 2 && k != 0) {
                    r = sub_5EE6A0(b->dec_0, w, k);
                    if (r != 0)
                        return r;
                }
                b->f24 = 3;
                r = sub_5EE6A0(b->dec_0, b->buf_c, n);
                if (r != 0)
                    return r;
                b->f14 = (int*)((char*)b->buf_c + n);
            }
        }
    } else {
        r = sub_5EE6A0(b->dec_0, b->buf_4, size);
        if (r != 0)
            return r;
        if (b->f20)
            sub_5F3650(b->buf_4, size);
    }
    if (h->f8 == 0)
        sub_5F32C0(b, 16);
    return 0;
}

// 0x5F3740 — gather a frame's main data (main_data_begin bytes back in the
// reservoir ring + this frame's part) into the linear bit buffer.
// WIP: buf_c cached in edi in the original (ours ecx; tried a cached base local,
// split index temp, k/compare spellings). close-0: the swap loop stores dst[3..0]
// then advances dst (19 -> 17; the inc/add order now matches).
// blk-near 2026-12-18: 2 tries + cached guided_search (no improvement), best blk 17 (baseline), no drop.
// Tried using base local in swap loop and second memcpy (62), moving base declaration before nbits==0 check (18).
// 2026-12-21 (wave 4, 17): k as base - src + 0x1000 / 0x1000 - (src - base) and three more orders: all
// CSE base + 0x1000 the same way (17).
// 2026-12-21 wave 6 (17): unsigned-int sums, base re-read from b->buf_c in the compare or k, a named end,
// (src + n - base) <= 0x1000: 17..38; several of them break the MATCH 0x5F6D60 later in this TU.
// 2026-12-22 wave 9 (17): the remaining diff is register choice only (orig: base in edi, f20 in ecx, the
// base + 0x1000 lea after the cdq and src + n in ecx); every base read as `(char*)b->buf_c` (no local), an
// `end` local, an `int sw = b->f20` local: 17 and each breaks a later MATCH; k as base - src + 0x1000: 17.
WIP_FUNC(0x5F3740)
int __cdecl XaMainData_5F3740(XaBits* b, int begin, int nbits)
{
    char* dst = (char*)b->buf_4;
    b->rd_8 = b->buf_4;
    b->bits_1c = 32;
    int avail = (char*)b->f14 - (char*)b->f10;
    if ((unsigned)b->f14 < (unsigned)b->f10)
        avail += 0x1000;
    b->f18 += avail;
    if (avail + begin > b->f18)
        return 0;
    if (b->f18 > 0x1000)
        b->f18 = 0x1000;
    if (nbits == 0)
        return 1;
    char* base = (char*)b->buf_c;
    char* src = (char*)b->f10 - begin;
    if ((unsigned)src < (unsigned)base)
        src += 0x1000;
    if (b->f20) {
        int off = src - base;
        if (nbits & 31)
            nbits += 32 - (nbits & 31);
        int n = nbits / 32;
        while (n--) {
            dst[3] = ((char*)b->buf_c)[off++ & 0xfff];
            dst[2] = ((char*)b->buf_c)[off++ & 0xfff];
            dst[1] = ((char*)b->buf_c)[off++ & 0xfff];
            dst[0] = ((char*)b->buf_c)[off++ & 0xfff];
            dst += 4;
        }
        return 1;
    }
    int n = (nbits + 7) / 8;
    if ((unsigned)(src + n) <= (unsigned)(base + 0x1000)) {
        memcpy(dst, src, n);
        return 1;
    }
    int k = base + 0x1000 - src;
    n -= k;
    if (k)
        memcpy(dst, src, k);
    memcpy(dst + k, b->buf_c, n);
    return 1;
}

MATCH_FUNC(0x5F38C0)
int __cdecl sub_5F38C0(int a1)
{
    return sub_5F46A0(a1);
}

// 0x5F3A80 (XaBe32) is defined at the top of the file (see there).
// 0x5F38D0 (XaParseXing) too.

extern int __cdecl sub_5F3340(XaBits* b, XaHeader* h);
extern void __cdecl sub_5F8760(XaBits* b, XaHeader* h, XaSynth* l, XaSynth* r);
extern void __cdecl sub_5F7170(XaBits* b, XaHeader* h, XaSynth* l, XaSynth* r);
extern void __cdecl sub_5F4760(XaBits* b, XaHeader* h, XaSynth* l, XaSynth* r);
struct XaChanCfg {                // private +0x4E88
    int mode_0;                   // +0x00 0 mono, 1 right, 2 mix, 3 stereo
    int down_4;                   // +0x04 down-sampling request
};
#define XA_AT(p, off, T) (*(T*)((char*)(p) + (off)))

// 0x5F3AB0 — decode one frame into the output block.
// WIP: 81 instructions differ (was 89; permute: moved XaSynth* R = r before switch; rejected candidate that moved out->f14 = rate past shift branch). Left: l/r live in eax/ecx in the original (ours swapped), bits param kept in ebp instead of re-read, constant 1 not in ebp.
// WIP: 46 instructions differ (was 81; permute: swapped R=r before sub_5F3340 and shift=0 declaration after rate; verified early return and declaration init harmless). Left: register/scheduling differences.
// blk-near 2026-12-18: 5 tries + guided_search baseline no gain (blk 50); moving R/shift, r parameter, one local all worse (56-86), dropped.
WIP_FUNC(0x5F3AB0)
int __cdecl XaDecode_5F3AB0(XaBits* b, XaSynth* l, XaSynth* r, XaChanCfg* cfg,
                            XaHeader* h, XaOut14* out, XaDecoder* d)
{
    XaSynth* R = r;
    int e = sub_5F3340(b, h);
    if (e != 0)
        return e;
    int rate = g_xa_samplerate_table_630fa0[h->id_0][h->rate_10];
    int shift = 0;
    out->f14 = rate;
    switch (cfg->down_4) {
    case 0:
        break;
    case 1:
        if (rate >= 32000)
            shift = 1;
        break;
    case 2:
        if (rate >= 32000)
            shift = 2;
        else if (rate >= 16000)
            shift = 1;
        break;
    }
    if (shift)
        out->f14 = rate >> shift;
    XaSynth* L = l;
    L->f14 = shift;
    R->f14 = shift;
    if (h->mode_1c == 3) {
        R = 0;
        goto mono;
    }
    switch (cfg->mode_0) {
    case 0:
        R = 0;
        goto mono;
    case 1:
        R->out_1c = out->f4;
        L = 0;
        R->stride_20 = 1;
        out->f10 = 0;
        break;
    case 2:
        R = L;
    mono:
        L->stride_20 = 1;
        L->out_1c = out->f4;
        out->f10 = 0;
        break;
    case 3:
        L->stride_20 = 2;
        L->out_1c = out->f4;
        R->stride_20 = 2;
        R->out_1c = out->f4 + 1;
        out->f10 = 1;
        break;
    }
    switch (h->layer_4) {
    case 3:
        XA_AT(h, 0xeb4, XaDecoder*) = d;
        sub_5F8760(b, h, L, R);
        out->f8 = (out->f10 ? 2 : 1) * 384;
        break;
    case 2:
        XA_AT(h, 0x2eb8, XaDecoder*) = d;
        sub_5F7170(b, h, L, R);
        out->f8 = (out->f10 ? 2 : 1) * 1152;
        break;
    case 1:
        XA_AT(h, 0x3b98, XaDecoder*) = d;
        XA_AT(h, 0x3b94, int) = shift;
        sub_5F4760(b, h, L, R);
        if (h->id_0 == 1)
            out->f8 = (out->f10 ? 2 : 1) * 1152;
        else
            out->f8 = (out->f10 ? 2 : 1) * 576;
        break;
    }
    if (shift)
        out->f8 >>= shift;
    return 0;
}

extern int __cdecl sub_5F46D0(XaHeader* h);
extern int __cdecl sub_5F4730(XaHeader* h);
extern int __cdecl sub_5F7120(XaHeader* h);
extern int __cdecl sub_5F8710(XaHeader* h);

// 0x5F3C80 — frame and side-info sizes for the header's layer.
MATCH_FUNC(0x5F3C80)
void __cdecl XaFrameSizes_5F3C80(XaHeader* h, int* size, int* side)
{
    switch (h->layer_4) {
    case 3:
        *size = sub_5F8710(h);
        break;
    case 2:
        *size = sub_5F7120(h);
        break;
    case 1:
        *size = sub_5F46D0(h);
        *side = sub_5F4730(h);
        break;
    }
}

// 0x5F3CE0 — header sanity check (1 = valid).
MATCH_FUNC(0x5F3CE0)
int __cdecl XaHeaderValid_5F3CE0(XaHeader* h)
{
    if (h->bitrate_c == 15)
        return 0;
    if (h->bitrate_c == 0)
        return 0;
    if (h->layer_4 == 0)
        return 0;
    if (h->f14 != 0 && h->rate_10 != 0)
        return 0;
    if (h->rate_10 == 3)
        return 0;
    if (h->layer_4 == 2 && h->id_0 == 1) {
        switch (h->bitrate_c) {
        case 1:
        case 2:
        case 3:
        case 5:
            if (h->mode_1c != 3)
                return 0;
            break;
        case 11:
        case 12:
        case 13:
        case 14:
            if (h->mode_1c == 3)
                return 0;
            break;
        }
    }
    if (h->id_0 > 2)
        return 0;
    if (h->id_0 == 2 && h->layer_4 != 1)
        return 0;
    return 1;
}

// 0x5F3D90 — split a 32-bit frame header into its fields.
MATCH_FUNC(0x5F3D90)
void __cdecl XaParseHeader_5F3D90(unsigned v, XaHeader* h)
{
    h->f2c = v & 3;
    v >>= 2;
    h->f28 = v & 1;
    v >>= 1;
    h->f24 = v & 1;
    v >>= 1;
    h->ext_20 = v & 3;
    v >>= 2;
    h->mode_1c = v & 3;
    v >>= 2;
    h->f18 = v & 1;
    v >>= 1;
    h->f14 = v & 1;
    v >>= 1;
    h->rate_10 = v & 3;
    v >>= 2;
    h->bitrate_c = v & 15;
    v >>= 4;
    h->f8 = v & 1;
    v >>= 1;
    h->layer_4 = v & 3;
    v >>= 2;
    h->id_0 = v & 1;
    if ((v & 2) == 0)
        h->id_0 += 2;
}

MATCH_FUNC(0x5F3E20)
void __cdecl XaHeaderInfo_5F3E20(XaHeader* h, XaFrameInfo* o)
{
    o->f4 = 2 - h->id_0;
    o->f8 = 4 - h->layer_4;
    o->mode_14 = h->mode_1c;
    o->bitrate_c = g_xa_bitrate_table_630e20[h->id_0 * 3 - h->layer_4][h->bitrate_c];
    o->rate_10 = g_xa_samplerate_table_630fa0[h->id_0][h->rate_10];
}

// 0x5F3E80 — 16-bit samples to unsigned 8-bit, in place.
MATCH_FUNC(0x5F3E80)
void __cdecl XaTo8Bit_5F3E80(short* buf, int n, int stereo)
{
    int i;
    if (stereo) {
        short* in = buf;
        unsigned char* l = (unsigned char*)buf;
        unsigned char* r = (unsigned char*)buf + 1;
        for (i = 0; i < n / 2; i++) {
            *l = *in++ / 256 + 128;
            l += 2;
            *r = *in++ / 256 + 128;
            r += 2;
        }
    } else {
        short* in = buf;
        unsigned char* o = (unsigned char*)buf;
        for (i = 0; i < n; i++)
            o[i] = *in++ / 256 + 128;
    }
}

extern unsigned char g_xa_ulaw_table_62fd60[];

// 0x5F3F10 — 16-bit samples to 8-bit u-law (table), in place.
MATCH_FUNC(0x5F3F10)
void __cdecl XaToULaw_5F3F10(short* buf, int n, int stereo)
{
    int i;
    if (stereo) {
        short* in = buf;
        unsigned char* l = (unsigned char*)buf;
        unsigned char* r = (unsigned char*)buf + 1;
        for (i = 0; i < n / 2; i++) {
            *l = g_xa_ulaw_table_62fd60[*in++ / 32];
            l += 2;
            *r = g_xa_ulaw_table_62fd60[*in++ / 32];
            r += 2;
        }
    } else {
        short* in = buf;
        unsigned char* o = (unsigned char*)buf;
        for (i = 0; i < n; i++)
            o[i] = g_xa_ulaw_table_62fd60[*in++ / 32];
    }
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

// 0x5F4020 — write n bytes into the ring (src 0: just advance).
MATCH_FUNC(0x5F4020)
void __cdecl XaRingWrite_5F4020(XaRing* r, const void* src, unsigned n)
{
    if (n == 0)
        return;
    if (r->wr_8 < r->rd_c) {
        if (src)
            memcpy((void*)r->wr_8, src, n);
        r->wr_8 += n;
        if (r->wr_8 == r->end_4)
            r->wr_8 = r->base_0;
        return;
    }
    unsigned k = r->end_4 - r->wr_8;
    if (k >= n)
        k = n;
    if (src)
        memcpy((void*)r->wr_8, src, k);
    r->wr_8 += k;
    if (r->wr_8 == r->end_4)
        r->wr_8 = r->base_0;
    if (k == n)
        return;
    if (src)
        memcpy((void*)r->wr_8, (const char*)src + k, n - k);
    n -= k;
    r->wr_8 += n;
    if (r->wr_8 == r->end_4)
        r->wr_8 = r->base_0;
}

// Under VC6 (matches under VC5): the original pops after each call (add esp,4 twice); VC6 merges them (see 0x5EE520).
// 0x5F4130 — read n bytes from the ring (dst 0: just skip).
MATCH_FUNC(0x5F4130)
void __cdecl XaRingRead_5F4130(XaRing* r, void* dst, unsigned n)
{
    if (n == 0)
        return;
    if (r->wr_8 > r->rd_c) {
        if (dst)
            memcpy(dst, (const void*)r->rd_c, n);
        r->rd_c += n;
        if (r->rd_c == r->end_4)
            r->rd_c = r->base_0;
        return;
    }
    unsigned k = r->end_4 - r->rd_c;
    if (k >= n)
        k = n;
    if (dst)
        memcpy(dst, (const void*)r->rd_c, k);
    r->rd_c += k;
    if (r->rd_c == r->end_4)
        r->rd_c = r->base_0;
    if (k == n)
        return;
    if (dst)
        memcpy((char*)dst + k, (const void*)r->rd_c, n - k);
    n -= k;
    r->rd_c += n;
    if (r->rd_c == r->end_4)
        r->rd_c = r->base_0;
}

extern float g_xa_synth_window_630fd0[];

// 0x5F4280 — polyphase window + output of 32 PCM samples. The inner loops
// are inline assembly (hand-written in the original: fistp through the
// stack, explicit 16-bit clamping). Frame-slot order follows the local names:
// strideA (-0x18), step (-0x14), ov (-0x10), flag (-0xC), buf (-8), win (-4).
MATCH_FUNC(0x5F4280)
void __cdecl XaSynthOut_5F4280(XaSynth* s)
{
    float* buf;
    float* win;
    int flag;
    short* ov;
    int step;
    int strideA;
    buf = (float*)s->f8;
    win = &g_xa_synth_window_630fd0[16 - s->f18];
    strideA = s->stride_20 * 2;
    step = s->f18 * 2 * 4 - 0xc0;
    flag = s->f8 == s->f0;
    ov = s->out_1c;
    __asm {
        mov edx, 0x10
        mov esi, strideA
        mov ebx, win
        mov ecx, buf
        mov edi, ov
    L5f42f1:
        fld dword ptr [ebx]
        fmul dword ptr [ecx]
        fld dword ptr [ebx + 4]
        fmul dword ptr [ecx + 4]
        fxch st(1)
        fld dword ptr [ebx + 8]
        fmul dword ptr [ecx + 8]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0xc]
        fmul dword ptr [ecx + 0xc]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x10]
        fmul dword ptr [ecx + 0x10]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x14]
        fmul dword ptr [ecx + 0x14]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x18]
        fmul dword ptr [ecx + 0x18]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x1c]
        fmul dword ptr [ecx + 0x1c]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x20]
        fmul dword ptr [ecx + 0x20]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x24]
        fmul dword ptr [ecx + 0x24]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x28]
        fmul dword ptr [ecx + 0x28]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x2c]
        fmul dword ptr [ecx + 0x2c]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x30]
        fmul dword ptr [ecx + 0x30]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x34]
        fmul dword ptr [ecx + 0x34]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x38]
        fmul dword ptr [ecx + 0x38]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x3c]
        fmul dword ptr [ecx + 0x3c]
        fxch st(2)
        faddp st(1), st
        sub esp, 4
        faddp st(1), st
        add ecx, 0x40
        add ebx, 0x80
        fistp dword ptr [esp]
        pop eax
        cmp eax, 0x7fff
        jg L5f43ae
        cmp eax, 0xffff8000
        jl L5f43b5
        mov word ptr [edi], ax
        jmp L5f43ba
    L5f43ae:
        mov word ptr [edi], 0x7fff
        jmp L5f43ba
    L5f43b5:
        mov word ptr [edi], 0x8000
    L5f43ba:
        add edi, esi
        dec edx
        jne L5f42f1
        cmp flag, 1
        jne L5f4523
        fld dword ptr [ebx + 4]
        fmul dword ptr [ecx + 4]
        fld dword ptr [ebx + 0xc]
        fmul dword ptr [ecx + 0xc]
        fxch st(1)
        fld dword ptr [ebx + 0x14]
        fmul dword ptr [ecx + 0x14]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x1c]
        fmul dword ptr [ecx + 0x1c]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x24]
        fmul dword ptr [ecx + 0x24]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x2c]
        fmul dword ptr [ecx + 0x2c]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x34]
        fmul dword ptr [ecx + 0x34]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x3c]
        fmul dword ptr [ecx + 0x3c]
        fxch st(2)
        faddp st(1), st
        sub ecx, 0x40
        add ebx, step
        faddp st(1), st
        sub esp, 4
        fistp dword ptr [esp]
        pop eax
        cmp eax, 0x7fff
        jg L5f4439
        cmp eax, 0xffff8000
        jl L5f4440
        mov word ptr [edi], ax
        jmp L5f4445
    L5f4439:
        mov word ptr [edi], 0x7fff
        jmp L5f4445
    L5f4440:
        mov word ptr [edi], 0x8000
    L5f4445:
        add edi, esi
        mov edx, 0xf
    L5f444c:
        fld dword ptr [ebx]
        fmul dword ptr [ecx + 0x3c]
        fld dword ptr [ebx + 4]
        fmul dword ptr [ecx + 0x38]
        fxch st(1)
        fld dword ptr [ebx + 8]
        fmul dword ptr [ecx + 0x34]
        fxch st(2)
        fsubrp st(1), st
        fld dword ptr [ebx + 0xc]
        fmul dword ptr [ecx + 0x30]
        fxch st(2)
        fsubp st(1), st
        fld dword ptr [ebx + 0x10]
        fmul dword ptr [ecx + 0x2c]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x14]
        fmul dword ptr [ecx + 0x28]
        fxch st(2)
        fsubp st(1), st
        fld dword ptr [ebx + 0x18]
        fmul dword ptr [ecx + 0x24]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x1c]
        fmul dword ptr [ecx + 0x20]
        fxch st(2)
        fsubp st(1), st
        fld dword ptr [ebx + 0x20]
        fmul dword ptr [ecx + 0x1c]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x24]
        fmul dword ptr [ecx + 0x18]
        fxch st(2)
        fsubp st(1), st
        fld dword ptr [ebx + 0x28]
        fmul dword ptr [ecx + 0x14]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x2c]
        fmul dword ptr [ecx + 0x10]
        fxch st(2)
        fsubp st(1), st
        fld dword ptr [ebx + 0x30]
        fmul dword ptr [ecx + 0xc]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x34]
        fmul dword ptr [ecx + 8]
        fxch st(2)
        fsubp st(1), st
        fld dword ptr [ebx + 0x38]
        fmul dword ptr [ecx + 4]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x3c]
        fmul dword ptr [ecx]
        fxch st(2)
        fsubp st(1), st
        sub esp, 4
        faddp st(1), st
        sub ecx, 0x40
        sub ebx, 0x80
        fistp dword ptr [esp]
        pop eax
        cmp eax, 0x7fff
        jg L5f4509
        cmp eax, 0xffff8000
        jl L5f4510
        mov word ptr [edi], ax
        jmp L5f4515
    L5f4509:
        mov word ptr [edi], 0x7fff
        jmp L5f4515
    L5f4510:
        mov word ptr [edi], 0x8000
    L5f4515:
        add edi, esi
        dec edx
        jne L5f444c
        jmp xa_done
    L5f4523:
        fld dword ptr [ebx]
        fmul dword ptr [ecx]
        fld dword ptr [ebx + 8]
        fmul dword ptr [ecx + 8]
        fxch st(1)
        fld dword ptr [ebx + 0x10]
        fmul dword ptr [ecx + 0x10]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x18]
        fmul dword ptr [ecx + 0x18]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x20]
        fmul dword ptr [ecx + 0x20]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x28]
        fmul dword ptr [ecx + 0x28]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x30]
        fmul dword ptr [ecx + 0x30]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x38]
        fmul dword ptr [ecx + 0x38]
        fxch st(2)
        faddp st(1), st
        sub ecx, 0x40
        add ebx, step
        faddp st(1), st
        sub esp, 4
        fistp dword ptr [esp]
        pop eax
        cmp eax, 0x7fff
        jg L5f458d
        cmp eax, 0xffff8000
        jl L5f4594
        mov word ptr [edi], ax
        jmp L5f4599
    L5f458d:
        mov word ptr [edi], 0x7fff
        jmp L5f4599
    L5f4594:
        mov word ptr [edi], 0x8000
    L5f4599:
        add edi, esi
        mov edx, 0xf
    L5f45a0:
        fld dword ptr [ebx]
        fmul dword ptr [ecx + 0x3c]
        fld dword ptr [ebx + 4]
        fmul dword ptr [ecx + 0x38]
        fxch st(1)
        fld dword ptr [ebx + 8]
        fmul dword ptr [ecx + 0x34]
        fxch st(2)
        fsubp st(1), st
        fld dword ptr [ebx + 0xc]
        fmul dword ptr [ecx + 0x30]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x10]
        fmul dword ptr [ecx + 0x2c]
        fxch st(2)
        fsubp st(1), st
        fld dword ptr [ebx + 0x14]
        fmul dword ptr [ecx + 0x28]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x18]
        fmul dword ptr [ecx + 0x24]
        fxch st(2)
        fsubp st(1), st
        fld dword ptr [ebx + 0x1c]
        fmul dword ptr [ecx + 0x20]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x20]
        fmul dword ptr [ecx + 0x1c]
        fxch st(2)
        fsubp st(1), st
        fld dword ptr [ebx + 0x24]
        fmul dword ptr [ecx + 0x18]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x28]
        fmul dword ptr [ecx + 0x14]
        fxch st(2)
        fsubp st(1), st
        fld dword ptr [ebx + 0x2c]
        fmul dword ptr [ecx + 0x10]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x30]
        fmul dword ptr [ecx + 0xc]
        fxch st(2)
        fsubp st(1), st
        fld dword ptr [ebx + 0x34]
        fmul dword ptr [ecx + 8]
        fxch st(2)
        faddp st(1), st
        fld dword ptr [ebx + 0x38]
        fmul dword ptr [ecx + 4]
        fxch st(2)
        fsubp st(1), st
        fld dword ptr [ebx + 0x3c]
        fmul dword ptr [ecx]
        fxch st(2)
        faddp st(1), st
        sub esp, 4
        fsubrp st(1), st
        sub ecx, 0x40
        sub ebx, 0x80
        fistp dword ptr [esp]
        pop eax
        cmp eax, 0x7fff
        jg L5f465d
        cmp eax, 0xffff8000
        jl L5f4664
        mov word ptr [edi], ax
        jmp L5f4669
    L5f465d:
        mov word ptr [edi], 0x7fff
        jmp L5f4669
    L5f4664:
        mov word ptr [edi], 0x8000
    L5f4669:
        add edi, esi
        dec edx
        jne L5f45a0
    }
xa_done:
    s->out_1c += s->stride_20 * 32;
}

MATCH_FUNC(0x5F46A0)
void __cdecl XaL3Clear_5F46A0(XaL3* s)
{
    XaHybridClear_5F0D30(&s->ch[0].h);
    XaHybridClear_5F0D30(&s->ch[1].h);
}

// 0x5F46D0 — Layer III frame size in bytes.
MATCH_FUNC(0x5F46D0)
int __cdecl XaL3FrameSize_5F46D0(XaHeader* h)
{
    int n = g_xa_bitrate_table_630e20[h->id_0 * 3 - h->layer_4][h->bitrate_c] * 144000
            / g_xa_samplerate_table_630fa0[h->id_0][h->rate_10];
    if (h->id_0 == 0 || h->id_0 == 2)
        n /= 2;
    if (h->rate_10 == 0 && h->f14 != 0)
        n++;
    return n;
}

MATCH_FUNC(0x5F4730)
int __cdecl XaSideInfoSize_5F4730(XaHeader* h)
{
    if (h->id_0 == 1)
        return h->mode_1c == 3 ? 17 : 32;
    return h->mode_1c == 3 ? 9 : 17;
}

// Under VC6 (matches under VC5): the original pushes esi at entry; VC6 pushes it late inside the mode==1 branch.
extern void __cdecl sub_5F47D0(XaL3* s);
extern int __cdecl sub_5F4820(int a, XaL3* s);
extern int __cdecl sub_5F3740(int a, int b, int c);
extern void __cdecl sub_5F70C0(XaL3* s, void* c, void* e);
extern void __cdecl sub_5F46A0(XaL3* s);
extern void __cdecl sub_5F4D70(int a, XaL3* s, void* c, void* e);

// 0x5F4760 — decode a Layer III frame.
MATCH_FUNC(0x5F4760)
void __cdecl XaL3Decode_5F4760(int a, XaL3* s, void* c, void* e)
{
    sub_5F47D0(s);
    sub_5F4820(a, s);
    if (sub_5F3740(a, s->f34, s->f38) == 0) {
        sub_5F70C0(s, c, e);
        sub_5F46A0(s);
    } else
        sub_5F4D70(a, s, c, e);
}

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

struct XaSfb {
    int start_0;
    int f4;
    int f8;
};
extern XaSfb g_xa_l3_sfb_long_6360c8[][23];
extern void __cdecl sub_5EDA00(void* d);

// 0x5F4850 — Layer III side info, MPEG-1.
MATCH_FUNC(0x5F4850)
void __cdecl XaL3SideInfo1_5F4850(XaBits* b, XaL3* s)
{
    int nch;
    int ch, gr;
    s->f38 = 0;
    s->f34 = sub_5F32C0(b, 9);
    switch (s->hdr.mode_1c) {
    case 0:
    case 1:
    case 2:
        s->f3c = sub_5F32C0(b, 3);
        nch = 2;
        break;
    case 3:
        s->f3c = sub_5F32C0(b, 5);
        nch = 1;
        break;
    default:
        nch = 0;
        break;
    }
    for (ch = 0; ch < nch; ch++) {
        s->scfsi_40[ch][0] = sub_5F32C0(b, 1);
        s->scfsi_40[ch][1] = sub_5F32C0(b, 1);
        s->scfsi_40[ch][2] = sub_5F32C0(b, 1);
        s->scfsi_40[ch][3] = sub_5F32C0(b, 1);
    }
    for (gr = 0; gr < s->f580; gr++) {
        for (ch = 0; ch < nch; ch++) {
            XaGr* g = &s->gr[gr][ch];
            g->len_0 = sub_5F32C0(b, 12);
            s->f38 += g->len_0;
            g->bigv_8 = sub_5F32C0(b, 9);
            if ((unsigned)g->bigv_8 > 288)
                sub_5EDA00(XA_AT(s, 0x3b98, void*));
            g->gain_c = sub_5F32C0(b, 8);
            g->sfc_10 = sub_5F32C0(b, 4);
            g->win_14 = sub_5F32C0(b, 1);
            if (g->win_14) {
                g->type_18 = sub_5F32C0(b, 2);
                if (g->type_18 == 0)
                    sub_5EDA00(XA_AT(s, 0x3b98, void*));
                g->f1c = sub_5F32C0(b, 1);
                g->tsel_20[0] = sub_5F32C0(b, 5);
                g->tsel_20[1] = sub_5F32C0(b, 5);
                g->tsel_20[2] = 0;
                g->subgain_2c[0] = sub_5F32C0(b, 3);
                g->subgain_2c[1] = sub_5F32C0(b, 3);
                g->subgain_2c[2] = sub_5F32C0(b, 3);
                g->reg1_40 = 36;
                g->reg2_44 = 576;
            } else {
                g->type_18 = 0;
                g->tsel_20[0] = sub_5F32C0(b, 5);
                g->tsel_20[1] = sub_5F32C0(b, 5);
                g->tsel_20[2] = sub_5F32C0(b, 5);
                g->r0_38 = sub_5F32C0(b, 4);
                g->reg1_40 = g_xa_l3_sfb_long_6360c8[s->hdr.rate_10][g->r0_38].start_0;
                g->r1_3c = sub_5F32C0(b, 3);
                g->reg2_44 = g_xa_l3_sfb_long_6360c8[s->hdr.rate_10][g->r0_38 + g->r1_3c + 1].start_0;
            }
            g->pre_48 = sub_5F32C0(b, 1);
            g->sfs_4c = sub_5F32C0(b, 1);
            g->c1t_50 = sub_5F32C0(b, 1);
        }
    }
}

extern XaSfb g_xa_l3_sfb_long_lsf_635d8c[][23];

// 0x5F4B20 — Layer III side info, MPEG-2/2.5 (one granule).
MATCH_FUNC(0x5F4B20)
void __cdecl XaL3SideInfo2_5F4B20(XaBits* b, XaL3* s)
{
    int nch;
    int ch;
    s->f38 = 0;
    s->f34 = sub_5F32C0(b, 8);
    switch (s->hdr.mode_1c) {
    case 0:
    case 1:
    case 2:
        s->f3c = sub_5F32C0(b, 2);
        nch = 2;
        break;
    case 3:
        s->f3c = sub_5F32C0(b, 1);
        nch = 1;
        break;
    default:
        nch = 0;
        break;
    }
    for (ch = 0; ch < nch; ch++) {
        XaGr* g = &s->gr[0][ch];
        g->len_0 = sub_5F32C0(b, 12);
        s->f38 += g->len_0;
        g->bigv_8 = sub_5F32C0(b, 9);
        if ((unsigned)g->bigv_8 > 288)
            sub_5EDA00(XA_AT(s, 0x3b98, void*));
        g->gain_c = sub_5F32C0(b, 8);
        g->sfc_10 = sub_5F32C0(b, 9);
        g->win_14 = sub_5F32C0(b, 1);
        if (g->win_14) {
            g->type_18 = sub_5F32C0(b, 2);
            if (g->type_18 == 0)
                sub_5EDA00(XA_AT(s, 0x3b98, void*));
            g->f1c = sub_5F32C0(b, 1);
            g->tsel_20[0] = sub_5F32C0(b, 5);
            g->tsel_20[1] = sub_5F32C0(b, 5);
            g->tsel_20[2] = 0;
            g->subgain_2c[0] = sub_5F32C0(b, 3);
            g->subgain_2c[1] = sub_5F32C0(b, 3);
            g->subgain_2c[2] = sub_5F32C0(b, 3);
            if (g->type_18 == 2) {
                g->reg1_40 = 36;
                g->reg2_44 = 576;
            } else {
                g->reg1_40 = 54;
                g->reg2_44 = 576;
            }
        } else {
            g->type_18 = 0;
            g->tsel_20[0] = sub_5F32C0(b, 5);
            g->tsel_20[1] = sub_5F32C0(b, 5);
            g->tsel_20[2] = sub_5F32C0(b, 5);
            g->r0_38 = sub_5F32C0(b, 4);
            g->reg1_40 = g_xa_l3_sfb_long_lsf_635d8c[s->hdr.id_0 * 3 + s->hdr.rate_10][g->r0_38].start_0;
            g->r1_3c = sub_5F32C0(b, 3);
            g->reg2_44 = g_xa_l3_sfb_long_lsf_635d8c[s->hdr.id_0 * 3 + s->hdr.rate_10][g->r0_38 + g->r1_3c + 1].start_0;
        }
        g->sfs_4c = sub_5F32C0(b, 1);
        g->c1t_50 = sub_5F32C0(b, 1);
    }
}

extern int __cdecl sub_5F5080(XaBits* b, XaL3* s, int gr, int ch);
extern void __cdecl sub_5F5C60(XaBits* b, XaL3* s, int gr, int ch);
extern void __cdecl sub_5F6DB0(XaL3* s, int gr, int ch);
extern void __cdecl sub_5F7010(XaL3* s, int gr, int ch);
extern void __cdecl sub_5F6D60(XaL3* s, int gr);
extern void __cdecl sub_5F1ED0(XaSynth* s);

// 0x5F4D70 — Layer III: decode the granules and run the synthesis.
// MATCH: blk-near local mono synth + guided swap (73 -> 10), then two sequential
// `if (l && r)` / `if (l)` arms reproduce the original's repeated l test (10 -> 0).
MATCH_FUNC(0x5F4D70)
void __cdecl XaL3Body_5F4D70(XaBits* b, XaL3* s, XaSynth* l, XaSynth* r)
{
    int gr, k, i;
    float* p;
    s->f3b94 = l ? l->f14 : r->f14;
    if (s->hdr.mode_1c == 3) {
        XaSynth* mono = l ? l : r;
        for (gr = 0; gr < s->f580; gr++) {
            sub_5F5080(b, s, gr, 0);
            sub_5F5C60(b, s, gr, 0);
            sub_5F6DB0(s, gr, 0);
            sub_5F7010(s, gr, 0);
            p = (float*)s->ch[0].h.b;
            for (k = 0; k < 18; k++) {
                mono->a_c = p;
                sub_5F1ED0(mono);
                p += 32;
            }
        }
        return;
    }
    if (l == r) {
        for (gr = 0; gr < s->f580; gr++) {
            sub_5F5080(b, s, gr, 0);
            sub_5F5C60(b, s, gr, 0);
            sub_5F5080(b, s, gr, 1);
            sub_5F5C60(b, s, gr, 1);
            if (s->ms_584)
                sub_5F6D60(s, gr);
            sub_5F6DB0(s, gr, 0);
            sub_5F6DB0(s, gr, 1);
            sub_5F7010(s, gr, 0);
            sub_5F7010(s, gr, 1);
            float* row = (float*)s->ch[0].h.b;
            for (k = 0; k < 18; k++) {
                p = row;
                for (i = 0; i < 32; i++, p++)
                    *p = (p[0x1b04 / 4] + *p) * 0.5f;
                l->a_c = row;
                sub_5F1ED0(l);
                row = p;
            }
        }
        return;
    }
    for (gr = 0; gr < s->f580; gr++) {
        sub_5F5080(b, s, gr, 0);
        sub_5F5C60(b, s, gr, 0);
        sub_5F5080(b, s, gr, 1);
        sub_5F5C60(b, s, gr, 1);
        if (s->ms_584)
            sub_5F6D60(s, gr);
        sub_5F6DB0(s, gr, 0);
        sub_5F6DB0(s, gr, 1);
        if (l && r) {
            sub_5F7010(s, gr, 0);
            sub_5F7010(s, gr, 1);
            p = (float*)s->ch[1].h.b;
            for (k = 0; k < 18; k++) {
                l->a_c = p - 0x1b04 / 4;
                sub_5F1ED0(l);
                r->a_c = p;
                sub_5F1ED0(r);
                p += 32;
            }
            continue;
        }
        if (l) {
            sub_5F7010(s, gr, 0);
            p = (float*)s->ch[0].h.b;
            for (k = 0; k < 18; k++) {
                l->a_c = p;
                sub_5F1ED0(l);
                p += 32;
            }
            continue;
        }
        sub_5F7010(s, gr, 1);
        p = (float*)s->ch[1].h.b;
        for (k = 0; k < 18; k++) {
            r->a_c = p;
            sub_5F1ED0(r);
            p += 32;
        }
    }
}

MATCH_FUNC(0x5F5080)
int __cdecl XaL3Scale_5F5080(int a, XaL3* s, int c, int e)
{
    if (s->hdr.id_0 == 1)
        return sub_5F50C0(a, s, c, e);
    return sub_5F5A20(a, s, e);
}

// Two walked pointers: `a++` between the two stores keeps VC5 from turning b
// into a difference index (a++/b++ both at the end does).
MATCH_FUNC(0x5F6D60)
void __cdecl XaL3MidSide_5F6D60(XaL3* s)
{
    float* a = (float*)s->ch[0].h.a;
    float* b = (float*)s->ch[1].h.a;
    for (int i = 576; i != 0; i--) {
        float t = *a;
        *a = *b + *a;
        a++;
        *b = t - *b;
        b++;
    }
    if (s->ch[0].count_1b00 < s->ch[1].count_1b00)
        s->ch[1].count_1b00 = s->ch[0].count_1b00;
    else
        s->ch[0].count_1b00 = s->ch[1].count_1b00;
}

extern void __cdecl sub_5F16A0(XaChan* c, int sb);
extern void __cdecl sub_5F0E20(XaChan* c, int sb, int type);
extern void __cdecl sub_5F1D20(XaChan* c, int sb);

// 0x5F7010 — hybrid synthesis for one granule/channel; zero the subbands
// above the last non-zero one.
MATCH_FUNC(0x5F7010)
void __cdecl XaL3Hybrid_5F7010(XaL3* s, int gr, int ch)
{
    XaGr* g = &s->gr[gr][ch];
    XaChan* c = &s->ch[ch];
    int n = 32 - c->count_1b00;
    if (n != 32)
        n++;
    if (s->f3b94 != 0) {
        int lim = 32 >> s->f3b94;
        if (n > lim)
            n = lim;
    }
    int i;
    if (g->type_18 == 2) {
        for (i = 0; i < 32; i++)
            sub_5F16A0(c, i);
    } else {
        for (i = 0; i < n; i++)
            sub_5F0E20(c, i, g->type_18);
    }
    for (; n < 32; n++)
        sub_5F1D20(c, n);
}

extern void __cdecl sub_5F1E90(void* s);
extern float g_xa_l3_antialias_cs_6378c8[8];
extern float g_xa_l3_antialias_ca_6378e8[8];

#define XA_BFLY(i) \
    bd = x[i]; \
    bu = x[-1 - (i)]; \
    x[-1 - (i)] = bu * g_xa_l3_antialias_cs_6378c8[i] - bd * g_xa_l3_antialias_ca_6378e8[i]; \
    x[i] = bd * g_xa_l3_antialias_cs_6378c8[i] + bu * g_xa_l3_antialias_ca_6378e8[i];

// 0x5F6DB0 — Layer III alias reduction (8 butterflies per subband border).
// WIP: the 8 butterflies are unrolled in the original; neither block-scope nor function-scope float temps nor a t-form reproduce its memory reloads and stray `fst [esp+0x10]`.
// logic-check 2026-12-16: field -0x30 = codegen: the original schedules the next x += 18 (add eax,0x48) inside the 8th butterfly, so x[6] is stored as [eax-0x30]; loads/stores per butterfly are the same
WIP_FUNC(0x5F6DB0)
void __cdecl XaL3Antialias_5F6DB0(XaL3* s, int gr, int ch)
{
    XaGr* g = &s->gr[gr][ch];
    float* x = (float*)s->ch[ch].h.a;
    float bu, bd;
    int n;
    if (g->type_18 == 2) {
        if (g->f1c == 0)
            return;
        n = 2;
    } else
        n = 32;
    for (n--; n != 0; n--) {
        x += 18;
        XA_BFLY(0) XA_BFLY(1) XA_BFLY(2) XA_BFLY(3)
        XA_BFLY(4) XA_BFLY(5) XA_BFLY(6) XA_BFLY(7)
    }
}

// 0x5F70C0 — emit silence (18 slots per granule) to both synth channels.
MATCH_FUNC(0x5F70C0)
void __cdecl XaL3Silence_5F70C0(XaL3* s, void* a, void* b)
{
    for (int g = 0; g < s->f580; g++) {
        int k;
        if (a)
            for (k = 18; k != 0; k--)
                sub_5F1E90(a);
        if (b)
            for (k = 18; k != 0; k--)
                sub_5F1E90(b);
    }
}

// 0x5F7120 — Layer II frame size in bytes.
MATCH_FUNC(0x5F7120)
int __cdecl XaL2FrameSize_5F7120(XaHeader* h)
{
    int n = g_xa_bitrate_table_630e20[h->id_0 * 3 - h->layer_4][h->bitrate_c] * 144000
            / g_xa_samplerate_table_630fa0[h->id_0][h->rate_10];
    if (h->rate_10 == 0 && h->f14 != 0)
        n++;
    return n;
}

extern void __cdecl sub_5F71D0(XaL2* s);
extern void __cdecl sub_5F7290(int a, XaL2* s);
extern void __cdecl sub_5F7380(int a, XaL2* s);
extern void __cdecl sub_5F74C0(int a, XaL2* s);
extern void __cdecl sub_5F7CE0(int a, XaL2* s);
extern void __cdecl sub_5F8460(XaL2* s, void* c, void* e);

// 0x5F7170 — decode a Layer II frame.
MATCH_FUNC(0x5F7170)
void __cdecl XaL2Decode_5F7170(int a, XaL2* s, void* c, void* e)
{
    sub_5F71D0(s);
    sub_5F7290(a, s);
    sub_5F7380(a, s);
    sub_5F74C0(a, s);
    sub_5F7CE0(a, s);
    sub_5F8460(s, c, e);
}

extern unsigned char* g_xa_l2_alloc_635c00[];
extern unsigned char g_xa_l2_sblimit_635150[];
extern unsigned char** g_xa_l2_alloc_tables_635c78[];
extern void __cdecl sub_5EDA00(void* d);

// 0x5F71D0 — Layer II: pick the allocation table, sblimit and jsbound.
MATCH_FUNC(0x5F71D0)
void __cdecl XaL2Alloc_5F71D0(XaL2* s)
{
    int br = s->hdr.bitrate_c;
    if (s->hdr.mode_1c != 3) {
        if (br == 4)
            br = 1;
        else
            br -= 4;
    }
    XaL2Sb* sb = s->sb;
    int i;
    if (s->hdr.id_0 == 0) {
        s->sblimit_34 = 30;
        for (i = 0; i < s->sblimit_34; i++) {
            sb->alloc_0 = g_xa_l2_alloc_635c00[i];
            sb++;
        }
    } else {
        int k = br + s->hdr.rate_10 * 11;
        s->sblimit_34 = g_xa_l2_sblimit_635150[k];
        unsigned char** t = g_xa_l2_alloc_tables_635c78[k];
        for (i = 0; i < s->sblimit_34; i++) {
            sb->alloc_0 = *t++;
            sb++;
        }
    }
    if (s->hdr.mode_1c == 1) {
        s->jsbound_30 = s->hdr.ext_20 * 4 + 4;
        if (s->jsbound_30 > s->sblimit_34)
            sub_5EDA00(s->dec_2eb8);
    } else
        s->jsbound_30 = 0;
}

extern unsigned __cdecl sub_5F32C0(void* b, int n);

// 0x5F7290 — Layer II: read the bit allocation.
MATCH_FUNC(0x5F7290)
void __cdecl XaL2ReadAlloc_5F7290(void* b, XaL2* s)
{
    XaL2Sb* sb = s->sb;
    int i;
    switch (s->hdr.mode_1c) {
    case 0:
    case 2:
        for (i = 0; i < s->sblimit_34; i++, sb++) {
            int n = *sb->alloc_0;
            sb->bits_4[0] = sub_5F32C0(b, n);
            sb->bits_4[1] = sub_5F32C0(b, n);
        }
        break;
    case 1:
        for (i = 0; i < s->jsbound_30; i++, sb++) {
            int n = *sb->alloc_0;
            sb->bits_4[0] = sub_5F32C0(b, n);
            sb->bits_4[1] = sub_5F32C0(b, n);
        }
    case 3:
        for (i = s->jsbound_30; i < s->sblimit_34; i++, sb++) {
            sb->bits_4[0] = sub_5F32C0(b, *sb->alloc_0);
        }
        break;
    }
}

// 0x5F7380 — Layer II: read the scale-factor selection info.
MATCH_FUNC(0x5F7380)
void __cdecl XaL2ReadScfsi_5F7380(void* b, XaL2* s)
{
    XaL2Sb* sb = s->sb;
    int i;
    switch (s->hdr.mode_1c) {
    case 0:
    case 2:
        for (i = 0; i < s->sblimit_34; i++, sb++) {
            if (sb->bits_4[0])
                sb->scfsi_2c[0] = sub_5F32C0(b, 2);
            if (sb->bits_4[1])
                sb->scfsi_2c[1] = sub_5F32C0(b, 2);
        }
        break;
    case 1:
        for (i = 0; i < s->jsbound_30; i++, sb++) {
            if (sb->bits_4[0])
                sb->scfsi_2c[0] = sub_5F32C0(b, 2);
            if (sb->bits_4[1])
                sb->scfsi_2c[1] = sub_5F32C0(b, 2);
        }
        for (i = s->jsbound_30; i < s->sblimit_34; i++, sb++) {
            if (sb->bits_4[0]) {
                sb->scfsi_2c[0] = sub_5F32C0(b, 2);
                sb->scfsi_2c[1] = sub_5F32C0(b, 2);
            }
        }
        break;
    case 3:
        for (i = 0; i < s->sblimit_34; i++, sb++) {
            if (sb->bits_4[0])
                sb->scfsi_2c[0] = sub_5F32C0(b, 2);
        }
        break;
    }
}

struct XaL1Sb {                   // Layer I subband (0x70 bytes)
    int bits_0[2];                // +0x00 allocation per channel
    float scf_8[2];               // +0x08 scale factor per channel
    float smp_10[2][12];          // +0x10 dequantised samples
};
struct XaL1 {                     // Layer I state
    XaHeader hdr;                 // +0x000
    int jsbound_30;               // +0x030
    XaL1Sb sb[32];                // +0x034
    float out_e34[32];            // +0xE34 synthesis input
    XaDecoder* dec_eb4;           // +0xEB4
};
extern float g_xa_scalefactors_631850[];
extern float g_xa_dequant_c_631950[];
extern float g_xa_dequant_d_631990[];

// 0x5F87D0 — Layer I: read the bit allocation (15 is invalid).
// Code byte-exact; the 3-byte filler before the jump table differs (original 8d 49 00, VC5 emits 90 8b ff): the one tolerated difference (match.py analyze()).
MATCH_FUNC(0x5F87D0)
void __cdecl XaL1ReadAlloc_5F87D0(void* b, XaL1* s)
{
    XaL1Sb* sb = s->sb;
    int i;
    switch (s->hdr.mode_1c) {
    case 0:
    case 2:
        for (i = 0; i < 32; i++, sb++) {
            sb->bits_0[0] = sub_5F32C0(b, 4);
            sb->bits_0[1] = sub_5F32C0(b, 4);
            if (sb->bits_0[0] == 15)
                sub_5EDA00(s->dec_eb4);
            if (sb->bits_0[1] == 15)
                sub_5EDA00(s->dec_eb4);
        }
        break;
    case 1:
        for (i = 0; i < s->jsbound_30; i++, sb++) {
            sb->bits_0[0] = sub_5F32C0(b, 4);
            sb->bits_0[1] = sub_5F32C0(b, 4);
            if (sb->bits_0[0] == 15)
                sub_5EDA00(s->dec_eb4);
            if (sb->bits_0[1] == 15)
                sub_5EDA00(s->dec_eb4);
        }
    case 3:
        for (i = s->jsbound_30; i < 32; i++, sb++) {
            sb->bits_0[0] = sub_5F32C0(b, 4);
            if (sb->bits_0[0] == 15)
                sub_5EDA00(s->dec_eb4);
        }
        break;
    }
}

// 0x5F8900 — Layer I: read the scale factors (63 is invalid).
// Code byte-exact; only the tolerated jump-table filler differs, see 0x5F87D0.
MATCH_FUNC(0x5F8900)
void __cdecl XaL1ReadScf_5F8900(void* b, XaL1* s)
{
    XaL1Sb* sb = s->sb;
    int i;
    unsigned v;
    switch (s->hdr.mode_1c) {
    case 0:
    case 2:
        for (i = 0; i < 32; i++, sb++) {
            if (sb->bits_0[0]) {
                v = sub_5F32C0(b, 6);
                if (v == 63)
                    sub_5EDA00(s->dec_eb4);
                sb->scf_8[0] = g_xa_scalefactors_631850[v];
            }
            if (sb->bits_0[1]) {
                v = sub_5F32C0(b, 6);
                if (v == 63)
                    sub_5EDA00(s->dec_eb4);
                sb->scf_8[1] = g_xa_scalefactors_631850[v];
            }
        }
        break;
    case 1:
        for (i = 0; i < s->jsbound_30; i++, sb++) {
            if (sb->bits_0[0]) {
                v = sub_5F32C0(b, 6);
                if (v == 63)
                    sub_5EDA00(s->dec_eb4);
                sb->scf_8[0] = g_xa_scalefactors_631850[v];
            }
            if (sb->bits_0[1]) {
                v = sub_5F32C0(b, 6);
                if (v == 63)
                    sub_5EDA00(s->dec_eb4);
                sb->scf_8[1] = g_xa_scalefactors_631850[v];
            }
        }
        for (i = s->jsbound_30; i < 32; i++, sb++) {
            if (sb->bits_0[0]) {
                v = sub_5F32C0(b, 6);
                if (v == 63)
                    sub_5EDA00(s->dec_eb4);
                sb->scf_8[0] = g_xa_scalefactors_631850[v];
                v = sub_5F32C0(b, 6);
                if (v == 63)
                    sub_5EDA00(s->dec_eb4);
                sb->scf_8[1] = g_xa_scalefactors_631850[v];
            }
        }
        break;
    case 3:
        for (i = 0; i < 32; i++, sb++) {
            if (sb->bits_0[0]) {
                v = sub_5F32C0(b, 6);
                if (v == 63)
                    sub_5EDA00(s->dec_eb4);
                sb->scf_8[0] = g_xa_scalefactors_631850[v];
            }
        }
        break;
    }
}

// 0x5F8B00 — Layer I: read and dequantise the 12 samples per subband.
// WIP: SIB operand order [edi+esi] vs ours [esi+edi] on the sample stores, and the alloc index loaded into ecx before the qword spill (ours eax after).
// blk-near 2026-12-18: 1 try + guided_search (no improvement), best blk 44 (baseline), no drop.
// Tried scoped int bits0 local for first sample in case 0/2 (78); guided_search 44 -> 44.
// 2026-12-20 (44 -> 29): the sample read as `unsigned u` converted in the expression puts the
// table-index load (ecx) right after the call, before the qword conversion store, like the
// original. Left: the original keeps the converted value on the x87 stack (fld table; fadd
// st(1); ... fstp st(0)), ours adds it directly; `float f = u` / function-scope f / f + table:
// 34-35; plus the [edi+esi] SIB order.
// 2026-12-21: `unsigned u = read(); float f = (float)u;` then `(table + f)` gives the original's
// x87 shape exactly (fild; fld table; fadd st(1); ...; fstp st(0)) but the table index then loads
// into eax after the conversion store (orig ecx before it), 34; a k = bits local (50), a table
// pointer (37), function scope f, f + table, cast forms (16 combos): 34-44. pickdiff: no rr break.
WIP_FUNC(0x5F8B00)
void __cdecl XaL1ReadSamples_5F8B00(void* b, XaL1* s)
{
    XaL1Sb* sb;
    int i, j;
    switch (s->hdr.mode_1c) {
    case 0:
    case 2:
        for (j = 0; j < 12; j++) {
            sb = s->sb;
            for (i = 0; i < 32; i++, sb++) {
                if (sb->bits_0[0]) {
                    unsigned u = sub_5F32C0(b, sb->bits_0[0] + 1);
                    sb->smp_10[0][j] = (g_xa_dequant_d_631990[sb->bits_0[0]] + (float)u) * g_xa_dequant_c_631950[sb->bits_0[0]] * sb->scf_8[0];
                } else
                    sb->smp_10[0][j] = 0;
                if (sb->bits_0[1]) {
                    unsigned u = sub_5F32C0(b, sb->bits_0[1] + 1);
                    sb->smp_10[1][j] = (g_xa_dequant_d_631990[sb->bits_0[1]] + (float)u) * g_xa_dequant_c_631950[sb->bits_0[1]] * sb->scf_8[1];
                } else
                    sb->smp_10[1][j] = 0;
            }
        }
        break;
    case 1:
        for (j = 0; j < 12; j++) {
            sb = s->sb;
            for (i = 0; i < s->jsbound_30; i++, sb++) {
                if (sb->bits_0[0]) {
                    unsigned u = sub_5F32C0(b, sb->bits_0[0] + 1);
                    sb->smp_10[0][j] = (g_xa_dequant_d_631990[sb->bits_0[0]] + (float)u) * g_xa_dequant_c_631950[sb->bits_0[0]] * sb->scf_8[0];
                } else
                    sb->smp_10[0][j] = 0;
                if (sb->bits_0[1]) {
                    unsigned u = sub_5F32C0(b, sb->bits_0[1] + 1);
                    sb->smp_10[1][j] = (g_xa_dequant_d_631990[sb->bits_0[1]] + (float)u) * g_xa_dequant_c_631950[sb->bits_0[1]] * sb->scf_8[1];
                } else
                    sb->smp_10[1][j] = 0;
            }
            for (i = s->jsbound_30; i < 32; i++, sb++) {
                if (sb->bits_0[0]) {
                    unsigned u = sub_5F32C0(b, sb->bits_0[0] + 1);
                    sb->smp_10[0][j] = (g_xa_dequant_d_631990[sb->bits_0[0]] + (float)u) * g_xa_dequant_c_631950[sb->bits_0[0]] * sb->scf_8[0];
                    sb->smp_10[1][j] = (g_xa_dequant_d_631990[sb->bits_0[0]] + (float)u) * g_xa_dequant_c_631950[sb->bits_0[0]] * sb->scf_8[1];
                } else {
                    sb->smp_10[1][j] = 0;
                    sb->smp_10[0][j] = 0;
                }
            }
        }
        break;
    case 3:
        for (j = 0; j < 12; j++) {
            sb = s->sb;
            for (i = 0; i < 32; i++, sb++) {
                if (sb->bits_0[0]) {
                    unsigned u = sub_5F32C0(b, sb->bits_0[0] + 1);
                    sb->smp_10[0][j] = (g_xa_dequant_d_631990[sb->bits_0[0]] + (float)u) * g_xa_dequant_c_631950[sb->bits_0[0]] * sb->scf_8[0];
                } else
                    sb->smp_10[0][j] = 0;
            }
        }
        break;
    }
}

// 0x5F8710 — Layer I frame size in bytes (4-byte slots).
MATCH_FUNC(0x5F8710)
int __cdecl XaL1FrameSize_5F8710(XaHeader* h)
{
    int n = g_xa_bitrate_table_630e20[h->id_0 * 3 - h->layer_4][h->bitrate_c] * 12000
            / g_xa_samplerate_table_630fa0[h->id_0][h->rate_10];
    if (h->rate_10 == 0 && h->f14 != 0)
        n++;
    return n * 4;
}

extern void __cdecl sub_5F87B0(XaL2* s);
extern void __cdecl sub_5F87D0(int a, XaL2* s);
extern void __cdecl sub_5F8900(int a, XaL2* s);
extern void __cdecl sub_5F8B00(int a, XaL2* s);
extern void __cdecl sub_5F8DC0(XaL2* s, void* c, void* e);

// 0x5F8760 — decode a Layer I frame.
MATCH_FUNC(0x5F8760)
void __cdecl XaL1Decode_5F8760(int a, XaL2* s, void* c, void* e)
{
    sub_5F87B0(s);
    sub_5F87D0(a, s);
    sub_5F8900(a, s);
    sub_5F8B00(a, s);
    sub_5F8DC0(s, c, e);
}

extern void __cdecl sub_5F1ED0(XaSynth* s);

// 0x5F8DC0 — Layer I: run the 12 sample slots through the synthesis filters
// (mixed to one channel when both outputs are the same filter).
// Left: logic checked against the asm (offsets, 0.5 mix, shift). Original keeps
// a byte-offset IV (esi = 0x40/0x10 + 4j, `lea eax,[ebp+esi+0x34]`, cmp 0x70);
// VC5 gives us a down counter + pointer. Float-index loops j = 4..16 / 16..28
// compile to the same down-counter code (W10).
// WIP: 39 instructions differ (was 54; blk-near: n declared before j, XaL1Sb*
// sb local after the shift branch, and inner k scoped in each for header fix
// the pointer bases/register roles; still pointer + down counter vs orig byte IV
// and n=32 scheduling/reload in the shift branch differ).
// logic-check 2026-12-16: imms 0x10/0x40 vs 0x44/0x74, field +0x74 = codegen: the original indexes [s + k + 0x34] with k = 0x40..0x6c / 0x10..0x3c (cmp k, end), ours walks a pointer from s+0x74 / s+0x44 with a 12-count; same 12 slots per loop
enum { kSymPad5F8DC0_0, kSymPad5F8DC0_1, kSymPad5F8DC0_2, kSymPad5F8DC0_3, kSymPad5F8DC0_4, kSymPad5F8DC0_5, kSymPad5F8DC0_6, kSymPad5F8DC0_7 };   // C1 symbol-number pad for 0x5F8DC0 (type-cleanup batch 9: 6..11 enumerators give 39 instructions; docs/type_consolidation.md)
// 2026-12-21 MATCH (39 -> 0): `XaL1Sb* sb = s->sb;` inside each j loop (re-set per row, so VC5 keeps s
// out of the IV and gives the original's byte-offset IV `cmp esi,0x70` instead of pointer + down
// counter), `sb++` in the mix loop (IV on channel 1, `fld [eax-0x30]`), `*o++` stores (n in edi) and
// n = 32 declared before shift.
MATCH_FUNC(0x5F8DC0)
void __cdecl XaL1Synth_5F8DC0(XaL1* s, XaSynth* l, XaSynth* r)
{
    int n = 32;
    int shift = l ? l->f14 : r->f14;
    if (shift)
        n = 32 >> shift;
    int j;
    if (l == r) {
        l->a_c = s->out_e34;
        for (j = 0; j < 12; j++) {
            XaL1Sb* sb = s->sb;
            float* o = l->a_c;
            for (int k = 0; k < n; k++, sb++)
                *o++ = (sb->smp_10[0][j] + sb->smp_10[1][j]) * 0.5f;
            sub_5F1ED0(l);
        }
        return;
    }
    if (l) {
        l->a_c = s->out_e34;
        for (j = 0; j < 12; j++) {
            XaL1Sb* sb = s->sb;
            float* o = l->a_c;
            for (int k = 0; k < n; k++)
                *o++ = sb[k].smp_10[0][j];
            sub_5F1ED0(l);
        }
    }
    if (r) {
        r->a_c = s->out_e34;
        for (j = 0; j < 12; j++) {
            XaL1Sb* sb = s->sb;
            float* o = r->a_c;
            for (int k = 0; k < n; k++)
                *o++ = sb[k].smp_10[1][j];
            sub_5F1ED0(r);
        }
    }
}

// 0x5F87B0 — Layer I jsbound.
MATCH_FUNC(0x5F87B0)
void __cdecl XaL1Bound_5F87B0(XaL2* s)
{
    if (s->hdr.mode_1c == 1)
        s->jsbound_30 = s->hdr.ext_20 * 4 + 4;
    else
        s->jsbound_30 = 0;
}
#endif
