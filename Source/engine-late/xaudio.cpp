// xaudio — the XAudio MP3 decoder library ("XAUDIO", 0x5EDA00..), used by the
// music player (sim/C_cluster_520CE0.cpp: 0x5EDA60 open, 0x5EDCC0 add module).
// Layouts are local views of the decoder object and its private block.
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
    char blk_8[0x4e08 - 8];       // +0x08 (0x5F3160)
    XaInput* input_4e08;          // +0x4E08
    XaInput input_4e0c;           // +0x4E0C
    XaOutput* output_4e44;        // +0x4E44
    XaOutput output_4e48;         // +0x4E48
    char pad_4e88[8];
    XaModule* modules_4e90;       // +0x4E90
    char pad_4e94[0x4ea0 - 0x4e94];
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
// WIP: only the epilogue differs: the original runs neg/sbb/and/add and then
// pops edi/esi, ours interleaves the pops into the select (tried ?:, if/return,
// a result local, an inline helper, goto-fail error paths).
WIP_FUNC(0x5EDA60)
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
// WIP: the original saves edi in the prologue (all exits pop edi/esi); ours
// pushes edi only around the 0x2C-byte struct copy (rep movsd), which shifts
// every block (tried struct assignment and intrinsic memcpy).
WIP_FUNC(0x5EDCC0)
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
