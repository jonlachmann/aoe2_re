// xaudio_dsp — XAudio's x87 DSP kernels (feasibility study): polyphase
// window/output for the down-sampled path, DCT-32 and the Layer III IMDCTs.
// Prebuilt third-party lib built with VC5 SP3 (see xaudio.cpp); match.py
// compiles this directory with refs/vc5sp3.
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

extern float g_xa_synth_window_630fd0[];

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
// WIP: 343 instructions differ (was 404; permute: parens around w[7]*b0[7], b0[2], b0[14], 16, comm swap b0[10]*w[10], compound expands b0-=16/out+=stride, if->ternary x bounds, decl reorder x/j, split reassigned w into w_s1 and b0 into b0_s1; cleaned dead restores, 16 paren, comm swap; kept split inits and w7/b02/b014 parens for gain). Left: register/scheduling differences.
// logic-check 2026-12-16: imm -0x40 = codegen: one 'sub esi,0x40' comes out as 'add esi,-0x40' in ours (same step)
// WIP: 302 instructions differ (was 343; permute: paren additions w2/w12/w9/b05/w14, paren removals b014/w7, comm swaps of sum terms kept for gain; restored neutral ternaries to normal if/else/ternary). Left: register/scheduling differences.
// WIP: 296 instructions differ (was 302; permute: paren swap w[12]/w[13] kept for gain; repaired unsafe float sum reorder and restored neutral compound/tmp1). Left: register/scheduling differences.
// WIP: 285 instructions differ (was 296; permute: kept gain-driving parens around w[13] term, grouped first sum, and removed b0[5] parens; removed neutral fp1 temp, restored out compound expand, and cleaned w[0]/x parens). Left: register/scheduling differences.
WIP_FUNC(0x5F2C80)
void __cdecl XaSynthOutSub_5F2C80(XaDspSynth* s)
{
    float* b0 = (float*)s->f8;
    float* w = &g_xa_synth_window_630fd0[16 - s->f18];
    short* out = s->out_1c;
    int mask = (1 << s->f14) - 1;
    int x;
    int j;
    for (j = 0; j < 16; j++, w += 32, b0 += 16) {
        if ((mask & j) == 0) {
            x = (int)(w[2] * b0[2] + w[0] * b0[0] + w[1] * b0[1] + w[3] * b0[3]
                + w[4] * b0[4] + w[5] * b0[5] + w[6] * b0[6] + w[7] * b0[7]
                + w[8] * b0[8] + w[9] * b0[9] + w[10] * b0[10] + w[11] * b0[11]
                + w[12] * b0[12] + (w[13] * b0[13]) + w[14] * b0[14] + w[15] * b0[15]);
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
        x = (int)((w[3] * b0[3] + w[1] * b0[1] + w[5] * b0[5] + w[7] * b0[7]
            + (w[9] * b0[9]) + w[11] * b0[11]) + w[13] * b0[13] + w[15] * b0[15]);
        if (x < -32768)
            *out = -32768;
        else if (x > 32767)
            *out = 32767;
        else
            *out = x;
        out += s->stride_20;
        b0 = b0 - 16;
        w += s->f18 * 2 - 48;
        float* w_s1 = w;
        for (j = 1; j < 16; j++, w_s1 -= 32, b0 -= 16) {
            if ((mask & j) == 0) {
                x = (int)(w_s1[15] * b0[0] - w_s1[14] * b0[1] + w_s1[13] * b0[2] - w_s1[12] * b0[3]
                    + w_s1[11] * b0[4] - w_s1[10] * b0[5] + w_s1[9] * b0[6] - w_s1[8] * b0[7]
                    + w_s1[7] * b0[8] - w_s1[6] * b0[9] + w_s1[5] * b0[10] - w_s1[4] * b0[11]
                    + w_s1[3] * b0[12] - w_s1[2] * b0[13] + w_s1[1] * b0[14] - w_s1[0] * b0[15]);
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
        x = (int)(w[0] * b0[0] + (w[2]) * (b0[2]) + w[4] * b0[4] + w[6] * b0[6]
            + w[8] * b0[8] + w[10] * b0[10] + w[12] * b0[12] + (w[14]) * b0[14]);
        if (x < -32768)
            *out = -32768;
        else if (x > 32767)
            *out = 32767;
        else
            *out = x;
        out += s->stride_20;
        b0 -= 16;
        w += s->f18 * 2 - 48;
        float* b0_s1 = b0;
        for (j = 1; j < 16; j++, w -= 32, b0_s1 -= 16) {
            if ((mask & j) == 0) {
                x = (int)(w[0] * b0_s1[15] - w[1] * b0_s1[14] + w[2] * b0_s1[13] - w[3] * b0_s1[12]
                    + w[4] * b0_s1[11] - w[5] * b0_s1[10] + w[6] * b0_s1[9] - w[7] * b0_s1[8]
                    + w[8] * b0_s1[7] - w[9] * b0_s1[6] + w[10] * b0_s1[5] - w[11] * b0_s1[4]
                    + w[12] * b0_s1[3] - w[13] * b0_s1[2] + w[14] * b0_s1[1] - w[15] * b0_s1[0]);
                x < -32768 ? (*out = -32768) : (x > 32767 ? (*out = 32767) : (*out = x));
                out += s->stride_20;
            }
        }
    }
    s->out_1c = out;
}
#endif
