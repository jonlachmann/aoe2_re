// TDrawArea — the RGE draw area (a 0x208-byte surface object: a GDI DIB or a
// DirectDraw surface plus its row-pointer table and clip rect). Methods are
// defined in Source/gfx/draw_area.cpp (0x45F8E0..0x462250). This is the
// authoritative layout: union of the draw_area.cpp, C_mouseptr, C_tpnl_btn and
// view::draw (ViewDrawArea) views.
#pragma once

struct DDObj;      // display/surface driver object (draw_area.cpp)
class C_cluster_522EB0;                  // 0x68-byte clip-span builder
typedef C_cluster_522EB0 TClipSpan;      // (sim/C_cluster_522EB0.hpp)
struct TSpan;      // span list node (draw_area.cpp)

struct DANode;
class TDrawArea {
public:
    DDObj* DrawSystem_0;           // 0x00  draw system / display object (type tag at [obj+0x3c])
    void* Wnd_4;            // 0x04  copy of the draw system's +0x04
    unsigned char* Bits;      // 0x08
    int* BitmapInfo_C;             // 0x0C  descriptor block ([blk+4] gets the pitch)
    int Bitmap_10;             // 0x10
    int OldBitmap_14;             // 0x14
    int Width;                // 0x18
    int Height;               // 0x1C
    int Pitch;                // 0x20
    int Orientation;          // 0x24  1 = top-down rows, else bottom-up
    int ClipLeft;             // 0x28
    int ClipTop;              // 0x2C
    int ClipRight;            // 0x30
    int ClipBottom;           // 0x34
    void* DC_38;             // 0x38  cached DC, for a GDI draw area (type 1)
    DDObj* Surface_3C;          // 0x3C  DirectDraw surface (back buffer)
    char SurfDesc_40[0x50 - 0x40];  // 0x40  DDSURFACEDESC (0x6C bytes) filled by Lock
    int DescPitch_50;             // 0x50  desc lpPitch
    char pad_54[0x64 - 0x54];
    unsigned char* DescSurface_64;  // 0x64  desc lpSurface (the locked pixel pointer)
    char pad_68[0xA8 - 0x68];
    unsigned long DescCaps_A8;   // 0xA8  status flags (bit 0x800 tested)
    DANode* ListNode_AC;           // 0xAC  draw-system list node (built by 0x45FB60)
    char* Name;               // 0xB0  strdup'd name
    unsigned char* RowBase_B4;  // 0xB4  row-pointer base mirrored from Bits
    char pad_B8[0xBC - 0xB8];
    unsigned char** RowPtrs_BC;            // 0xBC  cached row-pointer array (Height entries)
    int* CurRowPtrs_C0;            // 0xC0  copy of the active row-pointer array
    int* RotRowPtrs_C4;            // 0xC4  rotated row-pointer array
    int field_C8;             // 0xC8  value from Set_461B40
    TClipSpan* ClipSpans_CC;      // 0xCC  clip-span builder (see SetClipBounds_460740)
    TClipSpan* CurClipSpans_D0;      // 0xD0  copy of ClipSpans_CC
    int LastDx_D4;             // 0xD4  last dx
    int LastDy_D8;             // 0xD8  last dy
    int RowPtrsSize_DC;             // 0xDC  byte size of RowPtrs_BC
    int RotRowPtrsSize_E0;             // 0xE0  byte size of RotRowPtrs_C4
    int SysMem_E4;             // 0xE4  ctor flag (forces system-memory surface)
    int InVideoMem_E8;             // 0xE8  0/1 flag set from DescCaps_A8 bit 0x800
    int ColorKeyOn_EC;             // 0xEC  display mode / palette id
    int UsePrimary_F0;             // 0xF0  1 = use the draw system's primary surface (0x45FB60 a5)
    int Restored_F4;             // 0xF4  set after a surface restore
    int RotateRows_F8;             // 0xF8  row-rotation enable
    unsigned char ColorKey_FC;   // 0xFC  palette-bpp or flag byte
    unsigned char*** TransTables_100;  // 0x100  20 translucency tables [level][a][b] (0x461F00)
    char TransFile_104[0x208 - 0x104];  // 0x104  translucency table file name; sizeof == 0x208 (operator new in 0x48AB80 / 0x45EAE0)

    TDrawArea(char* name, int a2);  // 0x45F8E0 (body: Init_45F8E0)
    ~TDrawArea();                   // 0x45FA20
    TDrawArea* Init_45F8E0(char* name, int a2);
    void Destroy_45FA20();          // body of ~TDrawArea
    void FreeTables_4621F0();
    char Restore_45FC30();
    int Attach_45FB60(int a1, int a2, int a3, int a4, int a5);
    void SetSize_45FED0(int w, int h, int extra);
    void Fill_460180(int* rect, int color);
    void Fill_460360(int* rect, int color);

    void BuildRowPtrs_460490();
    void SetMode_460EC0(int mode, unsigned char flag);
    void SetClipRect_460660(const int* rect);
    void SetClipBounds_460740(int left, int top, int right, int bottom);
    void Scroll_460D40(int* src, int* dst, int dx, int dy, int xoff, int yoff);
    // `who` is the caller's debug tag (a string literal); the int overloads take its guest address
    int Lock_45FD90(const char* who, int flags);
    int Lock_45FD90(int who, int flags);
    void CopySpans_460BF0(TDrawArea* dst, int dx, int dy, int* rect, TSpan** spans);
    int GetDC_45FE50(const char* who);
    int GetDC_45FE50(int who);
    void Unlock_45FE10(const char* who);
    void Unlock_45FE10(int who);
    void ReleaseDC_45FEA0(const char* who);
    void ReleaseDC_45FEA0(int who);
    void Set_461B40(int v);
    void CopyPalette_461C70(int* dest);
    void SetPalette_461CA0(char* pal);

    void RotateRowPtrs_460570(int dx, int dy);
    void UpdatePitch_460620();
    int GetPitch_460650();
    void SetPixel_460F20(int x, int y, unsigned char color);
    unsigned char* GetPixelPtr_460F80(int x, int y);
    void FrameRect_461130(int x0, int y0, int x1, int y1, unsigned char color);
    void SpanLine_4611D0(int x0, int y0, int x1, int y1, unsigned char color);
    void HLine_461370(int x, int y, int len, unsigned char color);
    void VLine_461400(int x, int y, int len, unsigned char color);
    void FillRect_461490(int x0, int y0, int x1, int y1, unsigned char color);
    void RemapRect_461B50(int left, int top, int right, int bottom);
    void Blt_460880(TDrawArea* dst, int x, int y, int* rect, int trans);
    void Bevel4_461640(int x0, int y0, int x1, int y1, unsigned char c0, unsigned char c1, unsigned char c2, unsigned char c3);
    void Bevel6_461760(int x0, int y0, int x1, int y1, unsigned char c0, unsigned char c1,
                       unsigned char c2, unsigned char c3, unsigned char c4, unsigned char c5);
    void Line_460FC0(int x0, int y0, int x1, int y1, unsigned char color);
    void Bevel2_461590(int x0, int y0, int x1, int y1, unsigned char c0, unsigned char c1);
    void Bevel3_461900(int x0, int y0, int x1, int y1, unsigned char c0, unsigned char c1, unsigned char c2, unsigned char c3);
    void Bevel5_4619E0(int x0, int y0, int x1, int y1, unsigned char c0, unsigned char c1,
                       unsigned char c2, unsigned char c3, unsigned char c4, unsigned char c5);
    void Snapshot_461CE0(char* fmt, int* counter);
    void BuildTables_461F00();
    void SaveTables_462090(char* name);
    char LoadTables_462110(char* name);
    void BlendBlt_462250(int x, int y, int* rect, TDrawArea* src, TDrawArea* src2,
                         TDrawArea* tmp, int level);
};
