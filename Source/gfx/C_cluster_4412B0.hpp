// C_cluster_4412B0 — cluster anchored at 0x4412B0 (gfx region).
// This TU carries the 2 byte-verified entry points. Both are plain global
// helpers in the original (no this-edge), so they stay static members.
#pragma once

#include "Function.hpp"

class C_cluster_4412B0 {
public:
    static int Init_441300();
    static int Check_441DE0();
};

// The 0x440F90-0x443800 band is one compressor module (deflate-style LZ77 +
// Huffman, 32K window, 258-byte max match). Every function is a plain cdecl
// global working on the state block published in g_comp_state_66A478 (sub_4437F0 sets
// it). CompState is the guest layout (pointer fields are 32-bit guest
// pointers): bodies using it stay under #ifndef MATCHED_NATIVE.
#pragma pack(push, 1)
struct CompState {
    unsigned char window[0x9102];       // +0x0
    unsigned short head[0x2000];        // +0x9102
    unsigned short prev[0x8000];        // +0xD102
    unsigned short link[0x8000];        // +0x1D102
    unsigned char out[0x9002];          // +0x2D102
    unsigned char* outp;                // +0x36104
    int nsym;                           // +0x36108
    unsigned int bits[0x180];           // +0x3610C
    unsigned int* bitp;                 // +0x3670C
    int bitcnt;                         // +0x36710
    int f_36714;                        // +0x36714
    int f_36718;                        // +0x36718
    int f_3671C;                        // +0x3671C
    int lfreq[288];                     // +0x36720
    int dfreq[32];                      // +0x36BA0
    int bfreq[19];                      // +0x36C20
    int llen[288];                      // +0x36C6C
    int dlen[32];                       // +0x370EC
    int blen[19];                       // +0x3716C
    int lcode[288];                     // +0x371B8
    int dcode[32];                      // +0x37638
    int bcode[19];                      // +0x376B8
    int cl_37704[0x140];                // +0x37704 code lengths for the RLE pass
    int rle_37C04[0x140];               // +0x37C04 RLE output (symbol, extra) list
    int f_38104;                        // +0x38104
    int f_38108;                        // +0x38108
    int f_3810C;                        // +0x3810C
    int f_38110;                        // +0x38110
    int f_38114;                        // +0x38114
    int f_38118;                        // +0x38118
    int f_3811C;                        // +0x3811C
    unsigned int f_38120;               // +0x38120
    int f_38124;                        // +0x38124
    unsigned int f_38128;               // +0x38128
    int f_3812C;                        // +0x3812C
    int f_38130;                        // +0x38130
    int f_38134;                        // +0x38134
    int f_38138;                        // +0x38138
    int f_3813C;                        // +0x3813C
    int f_38140;                        // +0x38140
    int f_38144;                        // +0x38144
    int f_38148;                        // +0x38148
    int f_3814C;                        // +0x3814C
    int f_38150;                        // +0x38150
    int f_38154;                        // +0x38154
    int f_38158;                        // +0x38158
    int f_3815C;                        // +0x3815C
    int f_38160;                        // +0x38160
    int f_38164;                        // +0x38164
    int f_38168;                        // +0x38168
    int f_3816C;                        // +0x3816C
    int f_38170;                        // +0x38170
    int f_38174;                        // +0x38174
    int magic;                          // +0x38178
};
#pragma pack(pop)

extern CompState* g_comp_state_66A478;
extern unsigned char* g_comp_window_66A48C;
extern unsigned short* g_comp_head_66A99C;
extern unsigned short* g_comp_prev_6696EC;
extern unsigned short* g_comp_link_6696E8;
extern int g_comp_max_chain_669660;
extern int g_comp_match_len_66A514;
extern int g_comp_match_dist_66A9A0;
extern int g_comp_bitbuf_66A484;
extern int g_comp_bitcount_6696f0;
extern int g_comp_flush_failed_66A47C;
extern int g_comp_outptr_66A488;
extern int g_comp_out_room_66A480;

extern unsigned short g_length_code_651520[];
extern unsigned char g_length_extra_bits_651720[];
extern unsigned char g_length_extra_mask_651820[];
extern unsigned char g_dist_code_651920[];
extern unsigned char g_dist_extra_bits_651B20[];
extern unsigned char g_dist_extra_mask_651D20[];
extern unsigned char g_dist_code_hi_651F20[];
extern unsigned char g_dist_hi_extra_bits_651FA0[];
extern unsigned short g_dist_hi_extra_mask_652020[];
extern int g_comp_used_count_669FF4;
extern unsigned char g_bl_order_65150C[];   // bit-length code order
extern int g_comp_bl_count_66A490[];
extern int g_comp_sorted_lens_6696F4[];
extern int g_comp_sorted_syms_669B74[];
extern int g_comp_next_code_669664[];
extern int g_comp_tree_link_669FF8[];
extern int g_comp_heap_66A518[];
