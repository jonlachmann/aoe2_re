// xaudio_dsp — XAudio's x87 DSP kernels (feasibility study): polyphase
// window/output for the down-sampled path, DCT-32 and the Layer III IMDCTs.
// Prebuilt third-party lib built with VC5 (see xaudio.cpp); match.py compiles
// this directory with refs/vc5.
#include "Function.hpp"

#ifndef MATCHED_NATIVE
struct XaDspSynth {               // polyphase synthesis state (XaSynth in xaudio.cpp)
    int f0;                       // +0x00
    int f4;                       // +0x04
    int f8;                       // +0x08 current V buffer (float*)
    float* a_c;                   // +0x0C
    float* b_10;                  // +0x10
    int f14;                      // +0x14 down-sampling shift
    int f18;                      // +0x18 window offset (bo)
    short* out_1c;                // +0x1C
    int stride_20;                // +0x20
};

extern float g_630fd0[];

// 0x5F2C80 — polyphase window + output for the down-sampled path (mpg123
// synth_1to1 shape; skips the output slots masked out by the shift).
// WIP: integer skeleton (prologue, loops, clamps, epilogue) and all five x87
// expression trees match the original (checked with a symbolic x87 tracer);
// only the x87 schedule differs. The original splits loads (fld w; fld b; ...
// fmulp) and hoists them; VC5 on float source always folds `fmul [b]`. Tried:
// /G3-/G6, /GB, /Op, /Oa, /Ow, /Ox, /O1, /TC, VC4.2, VC5 SP3, VC6; statement vs
// expression sums, float/double sums, term order and parenthesisation (1024
// random trees), (double) casts per product (3^8 mixes), pointer-increment,
// float/double locals, int punning, volatile. Double operands make VC5 split
// loads, but never in the original's pattern.
WIP_FUNC(0x5F2C80)
void __cdecl XaSynthOutSub_5F2C80(XaDspSynth* s)
{
    float* b0 = (float*)s->f8;
    float* w = &g_630fd0[16 - s->f18];
    short* out = s->out_1c;
    int mask = (1 << s->f14) - 1;
    int j;
    int x;
    for (j = 0; j < 16; j++, w += 32, b0 += 16) {
        if ((mask & j) == 0) {
            x = (int)(w[0] * b0[0] + w[1] * b0[1] + w[2] * b0[2] + w[3] * b0[3]
                + w[4] * b0[4] + w[5] * b0[5] + w[6] * b0[6] + w[7] * b0[7]
                + w[8] * b0[8] + w[9] * b0[9] + w[10] * b0[10] + w[11] * b0[11]
                + w[12] * b0[12] + w[13] * b0[13] + w[14] * b0[14] + w[15] * b0[15]);
            if (x < -32768)
                *out = -32768;
            else if (x > 32767)
                *out = 32767;
            else
                *out = x;
            out += s->stride_20;
        }
    }
    if (s->f8 == s->f0) {
        x = (int)(w[1] * b0[1] + w[3] * b0[3] + w[5] * b0[5] + w[7] * b0[7]
            + w[9] * b0[9] + w[11] * b0[11] + w[13] * b0[13] + w[15] * b0[15]);
        if (x < -32768)
            *out = -32768;
        else if (x > 32767)
            *out = 32767;
        else
            *out = x;
        out += s->stride_20;
        b0 -= 16;
        w += s->f18 * 2 - 48;
        for (j = 1; j < 16; j++, w -= 32, b0 -= 16) {
            if ((mask & j) == 0) {
                x = (int)(w[15] * b0[0] - w[14] * b0[1] + w[13] * b0[2] - w[12] * b0[3]
                    + w[11] * b0[4] - w[10] * b0[5] + w[9] * b0[6] - w[8] * b0[7]
                    + w[7] * b0[8] - w[6] * b0[9] + w[5] * b0[10] - w[4] * b0[11]
                    + w[3] * b0[12] - w[2] * b0[13] + w[1] * b0[14] - w[0] * b0[15]);
                if (x < -32768)
                    *out = -32768;
                else if (x > 32767)
                    *out = 32767;
                else
                    *out = x;
                out += s->stride_20;
            }
        }
    } else {
        x = (int)(w[0] * b0[0] + w[2] * b0[2] + w[4] * b0[4] + w[6] * b0[6]
            + w[8] * b0[8] + w[10] * b0[10] + w[12] * b0[12] + w[14] * b0[14]);
        if (x < -32768)
            *out = -32768;
        else if (x > 32767)
            *out = 32767;
        else
            *out = x;
        out += s->stride_20;
        b0 -= 16;
        w += s->f18 * 2 - 48;
        for (j = 1; j < 16; j++, w -= 32, b0 -= 16) {
            if ((mask & j) == 0) {
                x = (int)(w[0] * b0[15] - w[1] * b0[14] + w[2] * b0[13] - w[3] * b0[12]
                    + w[4] * b0[11] - w[5] * b0[10] + w[6] * b0[9] - w[7] * b0[8]
                    + w[8] * b0[7] - w[9] * b0[6] + w[10] * b0[5] - w[11] * b0[4]
                    + w[12] * b0[3] - w[13] * b0[2] + w[14] * b0[1] - w[15] * b0[0]);
                if (x < -32768)
                    *out = -32768;
                else if (x > 32767)
                    *out = 32767;
                else
                    *out = x;
                out += s->stride_20;
            }
        }
    }
    s->out_1c = out;
}
#endif
