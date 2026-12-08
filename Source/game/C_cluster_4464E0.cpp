// C_cluster_4464E0 — DIB loading (the Win32 SDK "ShowDIB" sample's OpenDIB /
// ReadDibBitmapInfo): a .bmp file, else an RT_BITMAP resource of that name.
// Both return a locked BITMAPINFOHEADER* (GlobalHandle recovers the handle).
#include "Function.hpp"

#ifndef MATCHED_NATIVE
struct TBmpInfoHdr {              // BITMAPINFOHEADER
    unsigned long biSize;
    long biWidth;
    long biHeight;
    unsigned short biPlanes;
    unsigned short biBitCount;
    unsigned long biCompression;
    unsigned long biSizeImage;
    long biXPelsPerMeter;
    long biYPelsPerMeter;
    unsigned long biClrUsed;
    unsigned long biClrImportant;
};
struct TBmpCoreHdr {              // BITMAPCOREHEADER
    unsigned long bcSize;
    unsigned short bcWidth;
    unsigned short bcHeight;
    unsigned short bcPlanes;
    unsigned short bcBitCount;
};
#pragma pack(push, 2)
struct TBmpFileHdr {              // BITMAPFILEHEADER
    unsigned short bfType;
    unsigned long bfSize;
    unsigned short bfReserved1;
    unsigned short bfReserved2;
    unsigned long bfOffBits;
};
#pragma pack(pop)
struct TRgbQuad { unsigned char rgbBlue, rgbGreen, rgbRed, rgbReserved; };
struct TRgbTriple { unsigned char rgbtBlue, rgbtGreen, rgbtRed; };
struct TOfStruct { unsigned char cBytes, fFixedDisk; unsigned short nErrCode, r1, r2; char szPathName[128]; };

extern "C" __declspec(dllimport) int __stdcall OpenFile(const char* name, TOfStruct* of, unsigned int style);
extern "C" __declspec(dllimport) void* __stdcall GetModuleHandleA(const char* name);
extern "C" __declspec(dllimport) void* __stdcall FindResourceA(void* mod, const char* name, const char* type);
extern "C" __declspec(dllimport) void* __stdcall LoadResource(void* mod, void* res);
extern "C" __declspec(dllimport) void* __stdcall LockResource(void* h);
extern "C" __declspec(dllimport) void* __stdcall GlobalHandle(const void* p);
extern "C" __declspec(dllimport) int __stdcall GlobalUnlock(void* h);
extern "C" __declspec(dllimport) void* __stdcall GlobalReAlloc(void* h, unsigned long n, unsigned int flags);
extern "C" __declspec(dllimport) void* __stdcall GlobalLock(void* h);
extern "C" __declspec(dllimport) void* __stdcall GlobalFree(void* h);
extern "C" __declspec(dllimport) void* __stdcall GlobalAlloc(unsigned int flags, unsigned long n);
extern "C" __declspec(dllimport) long __stdcall _hread(int fh, void* buf, long n);
extern "C" __declspec(dllimport) long __stdcall _llseek(int fh, long off, int origin);
extern "C" __declspec(dllimport) int __stdcall _lclose(int fh);

static inline unsigned long DibNumColors(TBmpInfoHdr* p)
{
    if (p->biClrUsed == 0 && p->biBitCount <= 8)
        return 1 << p->biBitCount;
    return p->biClrUsed;
}

TBmpInfoHdr* __cdecl ReadDibBitmapInfo_446610(int fh);

// 0x4464E0 — open a DIB: read the file's header (0x446610), grow the block to
// hold the bits and read them; no such file: lock the RT_BITMAP resource.
MATCH_FUNC(0x4464E0)
void* __cdecl OpenDIB_4464E0(char* name)
{
    TOfStruct of;
    int fh = OpenFile(name, &of, 0);
    if (fh == -1) {
        void* r = FindResourceA(GetModuleHandleA(0), name, (const char*)2);
        if (r)
            return LockResource(LoadResource(GetModuleHandleA(0), r));
        return 0;
    }
    TBmpInfoHdr* lpbi = ReadDibBitmapInfo_446610(fh);
    if (!lpbi)
        return 0;
    unsigned long bits = lpbi->biSizeImage;
    unsigned long len = lpbi->biSize + DibNumColors(lpbi) * sizeof(TRgbQuad) + bits;
    GlobalUnlock(GlobalHandle(lpbi));
    TBmpInfoHdr* p = (TBmpInfoHdr*)GlobalLock(GlobalReAlloc(GlobalHandle(lpbi), len, 0));
    if (!p) {
        GlobalUnlock(GlobalHandle(lpbi));
        GlobalFree(GlobalHandle(lpbi));
        lpbi = 0;
    } else {
        lpbi = p;
        _hread(fh, (char*)lpbi + lpbi->biSize + DibNumColors(lpbi) * sizeof(TRgbQuad), bits);
    }
    _lclose(fh);
    return lpbi;
}

// 0x446610 — read a DIB's file + info headers (core headers converted), fill
// in the image size / colour counts, allocate and lock header + palette and
// read the palette; seek to the bits.
MATCH_FUNC(0x446610)
TBmpInfoHdr* __cdecl ReadDibBitmapInfo_446610(int fh)
{
    TBmpFileHdr bf;
    TBmpInfoHdr bi;
    TBmpCoreHdr bc;
    if (fh == -1)
        return 0;
    long off = _llseek(fh, 0, 1);
    if (_hread(fh, &bf, sizeof(bf)) != sizeof(bf))
        return 0;
    if (bf.bfType != 0x4d42) {
        bf.bfOffBits = 0;
        _llseek(fh, off, 0);
    }
    if (_hread(fh, &bi, sizeof(bi)) != sizeof(bi))
        return 0;
    int size = bi.biSize;
    if (size == sizeof(TBmpCoreHdr)) {
        bc = *(TBmpCoreHdr*)&bi;
        bi.biSize = sizeof(TBmpInfoHdr);
        bi.biWidth = bc.bcWidth;
        bi.biHeight = bc.bcHeight;
        bi.biPlanes = bc.bcPlanes;
        bi.biBitCount = bc.bcBitCount;
        bi.biCompression = 0;
        bi.biSizeImage = 0;
        bi.biXPelsPerMeter = 0;
        bi.biYPelsPerMeter = 0;
        bi.biClrUsed = 0;
        bi.biClrImportant = 0;
        _llseek(fh, (long)sizeof(TBmpCoreHdr) - (long)sizeof(TBmpInfoHdr), 1);
    }
    unsigned long ncolors = DibNumColors(&bi);
    if (bi.biSizeImage == 0)
        bi.biSizeImage = ((bi.biBitCount * (unsigned long)bi.biWidth + 31) >> 3 & ~3) * bi.biHeight;
    if (bi.biClrUsed == 0 && bi.biBitCount <= 8)
        bi.biClrUsed = 1 << bi.biBitCount;
    if (bi.biClrImportant == 0)
        bi.biClrImportant = bi.biClrUsed;
    unsigned long palsize = ncolors * sizeof(TRgbQuad);
    TBmpInfoHdr* lpbi = (TBmpInfoHdr*)GlobalLock(GlobalAlloc(2, bi.biSize + palsize));
    if (!lpbi)
        return 0;
    *lpbi = bi;
    TRgbQuad* rgb = (TRgbQuad*)((char*)lpbi + lpbi->biSize);
    if (ncolors) {
        if (size == sizeof(TBmpCoreHdr)) {
            _hread(fh, rgb, ncolors * sizeof(TRgbTriple));
            for (int i = ncolors - 1; i >= 0; i--) {
                TRgbQuad q;
                q.rgbRed = ((TRgbTriple*)rgb)[i].rgbtRed;
                q.rgbBlue = ((TRgbTriple*)rgb)[i].rgbtBlue;
                q.rgbGreen = ((TRgbTriple*)rgb)[i].rgbtGreen;
                q.rgbReserved = 0;
                rgb[i] = q;
            }
        } else {
            _hread(fh, rgb, palsize);
        }
    }
    if (bf.bfOffBits != 0)
        _llseek(fh, off + bf.bfOffBits, 0);
    return lpbi;
}
#endif
