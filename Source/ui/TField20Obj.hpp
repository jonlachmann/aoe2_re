// TField20Obj - included by ui/C_vt621F6C.hpp (panel base) and ui/C_pnl_msg.cpp.
#pragma once

// Panel-side view of the TDrawArea at [panel+0x20] (gfx/TDrawArea.hpp is the
// real class). The panel TUs call it with byte-typed colours and a "who"
// tag pushed either as a string literal or as its guest address, so both
// Lock/Unlock spellings are declared.
class TField20Obj {
public:
    int field_00;                 // +0x00
    void* hwnd_4;                 // +0x04 owner HWND (pnl_edit)
    char pad_08[0x18 - 0x08];
    int width_18;                 // +0x18 width
    int height_1c;                 // +0x1C height
    char pad_20[0x28 - 0x20];
    int clip_28;                  // +0x28..+0x34 clip rect
    int clip_2c;
    int clip_30;
    int clip_34;
    void* dc_38;               // +0x38 cached DC
    void SetClipRect_460660(int a1);     // SetClipRect_460660
    int Lock_45FD90(const char* who, int flags);
    int Lock_45FD90(int who, int flags);
    void Unlock_45FE10(const char* who);
    void Unlock_45FE10(int who);
    int GetDC_45FE50(int who);
    int GetDC_45FE50(const char* who);
    void ReleaseDC_45FEA0(int who);
    void ReleaseDC_45FEA0(const char* who);
    void Fill_460180(int* rect, int color);
    void Blt_460880(TField20Obj* dst, int x, int y, int* rect, int trans);
    void SetPixel_460F20(int x, int y, unsigned char color);
    void SetClipBounds_460740(int left, int top, int right, int bottom);
    void FrameRect_461130(int x0, int y0, int x1, int y1, unsigned char color);
    void HLine_461370(int x, int y, int len, int color);
    void HLine_461370(int x, int y, int len, unsigned char color);
    void VLine_461400(int x, int y, int len, int color);
    void VLine_461400(int x, int y, int len, unsigned char color);
    void FillRect_461490(int x0, int y0, int x1, int y1, unsigned char color);
    void Bevel2_461590(int x0, int y0, int x1, int y1, unsigned char c0, unsigned char c1);
    void Bevel3_461640(int x0, int y0, int x1, int y1, unsigned char c0, unsigned char c1,
                       unsigned char c2, unsigned char c3);
    void Bevel6_461760(int x0, int y0, int x1, int y1, unsigned char c0,
                       unsigned char c1, unsigned char c2, unsigned char c3,
                       unsigned char c4, unsigned char c5);
    void Bevel3_461900(int x0, int y0, int x1, int y1, unsigned char c0, unsigned char c1,
                       unsigned char c2, unsigned char c3);
    void Bevel6_4619E0(int x0, int y0, int x1, int y1, unsigned char c0, unsigned char c1,
                       unsigned char c2, unsigned char c3, unsigned char c4, unsigned char c5);
    void Set_461B40(int v);
    void RemapRect_461B50(int left, int top, int right, int bottom);
};
