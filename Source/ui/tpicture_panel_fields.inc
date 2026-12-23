// TPicturePanel's own fields, +0xF8..+0x243, for the class and the panel_ez view that creates it
// (T4A5920Ctl). The includer declares TShape and C_cluster_4A9AE0 first.
    char fileName_f8[0x104];      // +0xF8 picture name without extension, or a .slp
    int resId_1fc;                 // +0x1FC
    int field_200;                 // +0x200
    int field_204;                 // +0x204
    int ownsPicture_208;                 // +0x208 teardown gate
    int shape_valid_20c;           // +0x20C
    class C_cluster_4A9AE0* picture_210;   // +0x210 owned bitmap (ui/C_cluster_4A9AE0.hpp)
    TShape* shape_214;       // +0x214 owned shape
    int frame_218;                // +0x218
    int animate_21c;                // +0x21C
    int first_frame_220;          // +0x220
    int frameCount_224;                // +0x224
    int frameDelay_228;                // +0x228
    int lastTick_22c;                // +0x22C
    int field_230;                // +0x230
    int field_234;                // +0x234
    TShape* shape_238;               // +0x238
    unsigned char field_23c;      // +0x23C
    unsigned char field_23d;      // +0x23D
    char pad_23e[0x240 - 0x23e];  // +0x23E..+0x240
    PTRINT field_240;                // +0x240
