// xaudio_layer1 — the XAudio MPEG Layer I decoder (0x5F8710-0x5F8ED0): frame size, bit allocation,
// scale factors, samples and the feed into the synthesis filter.
// One object file of the prebuilt library: these seven functions are contiguous, call only each other and
// the shared bit reader / synthesis / error helpers, and end the library's address range (the CRT starts at
// 0x5F8EE0); Layer II (0x5F7120-0x5F8710) has its own copies of the same steps on another state layout.
// VC5 breaks operand-order ties by what else the file declares: with only these declarations 0x5F8B00 gets
// the original's [edi + esi] stores, inside xaudio.cpp it does not.
// Prebuilt third-party lib built with VC5 SP3 (see xaudio.cpp); match.py compiles this directory with refs/vc5sp3.
#include "Function.hpp"

struct XaHeader {                 // frame header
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
struct XaSynth {                  // polyphase synthesis state
    float* f0;                    // +0x00
    float* f4;                    // +0x04
    float* f8;                    // +0x08
    float* a_c;                   // +0x0C
    float* b_10;                  // +0x10
    int f14;                      // +0x14
    int f18;                      // +0x18
    short* out_1c;                // +0x1C
    int stride_20;                // +0x20
};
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
    void* dec_eb4;                // +0xEB4
};
extern int g_xa_bitrate_table_630d60[9][16];   // kbit/s; three rows (layer I, II, III) for each version
extern int g_xa_samplerate_table_630fa0[][4];
extern float g_xa_scalefactors_631850[];
extern float g_xa_dequant_c_631950[];
extern float g_xa_dequant_d_631990[];
extern void __cdecl sub_5EDA00(void* d);
extern void __cdecl sub_5F1ED0(XaSynth* s);
extern unsigned __cdecl sub_5F32C0(void* b, int n);

// 0x5F8710 — Layer I frame size in bytes (4-byte slots).
MATCH_FUNC(0x5F8710)
int __cdecl XaL1FrameSize_5F8710(XaHeader* h)
{
    int n = g_xa_bitrate_table_630d60[h->id_0 * 3 - h->layer_4 + 3][h->bitrate_c] * 12000
            / g_xa_samplerate_table_630fa0[h->id_0][h->rate_10];
    if (h->rate_10 == 0 && h->f14 != 0)
        n++;
    return n * 4;
}

void __cdecl XaL1Bound_5F87B0(XaL1* s);
void __cdecl XaL1ReadAlloc_5F87D0(void* b, XaL1* s);
void __cdecl XaL1ReadScf_5F8900(void* b, XaL1* s);
void __cdecl XaL1ReadSamples_5F8B00(void* b, XaL1* s);
void __cdecl XaL1Synth_5F8DC0(XaL1* s, XaSynth* l, XaSynth* r);

// 0x5F8760 — decode a Layer I frame.
MATCH_FUNC(0x5F8760)
void __cdecl XaL1Decode_5F8760(void* b, XaL1* s, XaSynth* l, XaSynth* r)
{
    XaL1Bound_5F87B0(s);
    XaL1ReadAlloc_5F87D0(b, s);
    XaL1ReadScf_5F8900(b, s);
    XaL1ReadSamples_5F8B00(b, s);
    XaL1Synth_5F8DC0(s, l, r);
}

// 0x5F87B0 — Layer I jsbound.
MATCH_FUNC(0x5F87B0)
void __cdecl XaL1Bound_5F87B0(XaL1* s)
{
    if (s->hdr.mode_1c == 1)
        s->jsbound_30 = s->hdr.ext_20 * 4 + 4;
    else
        s->jsbound_30 = 0;
}

// 0x5F87D0 — Layer I: read the bit allocation (15 is invalid).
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

// One sample: requantise the n-bit code (n = allocation + 1) with the per-allocation offset and factor.
#define XA_L1_DEQUANT(f, bits) ((float)((f) + g_xa_dequant_d_631990[bits]) * (float)(g_xa_dequant_c_631950[bits]))

// 0x5F8B00 — Layer I: read and dequantise the 12 samples per subband.
// 2026-12-23 wave 12 MATCH (29 -> 0): the code goes straight into a float local, the sum and the factor are cast to
// float (that puts the index load before the conversion), and the Layer I functions have their own file (SIB order).
MATCH_FUNC(0x5F8B00)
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
                    float f = sub_5F32C0(b, sb->bits_0[0] + 1);
                    sb->smp_10[0][j] = XA_L1_DEQUANT(f, sb->bits_0[0]) * sb->scf_8[0];
                } else
                    sb->smp_10[0][j] = 0;
                if (sb->bits_0[1]) {
                    float f = sub_5F32C0(b, sb->bits_0[1] + 1);
                    sb->smp_10[1][j] = XA_L1_DEQUANT(f, sb->bits_0[1]) * sb->scf_8[1];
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
                    float f = sub_5F32C0(b, sb->bits_0[0] + 1);
                    sb->smp_10[0][j] = XA_L1_DEQUANT(f, sb->bits_0[0]) * sb->scf_8[0];
                } else
                    sb->smp_10[0][j] = 0;
                if (sb->bits_0[1]) {
                    float f = sub_5F32C0(b, sb->bits_0[1] + 1);
                    sb->smp_10[1][j] = XA_L1_DEQUANT(f, sb->bits_0[1]) * sb->scf_8[1];
                } else
                    sb->smp_10[1][j] = 0;
            }
            for (i = s->jsbound_30; i < 32; i++, sb++) {
                if (sb->bits_0[0]) {
                    float f = sub_5F32C0(b, sb->bits_0[0] + 1);
                    sb->smp_10[0][j] = XA_L1_DEQUANT(f, sb->bits_0[0]) * sb->scf_8[0];
                    sb->smp_10[1][j] = XA_L1_DEQUANT(f, sb->bits_0[0]) * sb->scf_8[1];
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
                    float f = sub_5F32C0(b, sb->bits_0[0] + 1);
                    sb->smp_10[0][j] = XA_L1_DEQUANT(f, sb->bits_0[0]) * sb->scf_8[0];
                } else
                    sb->smp_10[0][j] = 0;
            }
        }
        break;
    }
}

// 0x5F8DC0 — Layer I: run the 12 sample slots through the synthesis filters
// (mixed to one channel when both outputs are the same filter).
// `XaL1Sb* sb = s->sb;` inside each j loop keeps s out of the induction variable (byte offset, cmp 0x70); `sb++` in
// the mix loop, `*o++` stores and n = 32 before shift set the registers.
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
