// TWorldEntry — base-world civ/tribe entry (sizeof 0x30, vtable at +0x00).
// Ctors 0x497DA0 (copy from src) / 0x497E90 (load from fd), created by the
// base world's load slots (C_vt62D238). TTribeEntry (ctors 0x59B830/0x59B870,
// created by C_TribeWorld C_vt62C9CC) derives from it and adds no fields:
// it must stay sizeof 0x30 (operator new 0x30 in 0x5C8A00 / 0x5C8D40).
#pragma once

class C_cluster_525610;
class C_cluster_51FB60;

class TWorldEntry {
public:
    TWorldEntry(void* src);                   // 0x497DA0
    TWorldEntry(int fd);                      // 0x497E90
    virtual void slot_000();
    virtual void Load_004(int fd, C_cluster_525610** sprites, C_cluster_51FB60** sounds);
    virtual void slot_008();
    virtual void SetCount_00c(short n);       // +0x0C (0x5E39C0)
    virtual void LoadText_010(void* f, short a, C_cluster_525610** sprites, C_cluster_51FB60** sounds,
                              short b);       // +0x10 (0x5E39C0)
    virtual void Save_014(int fd);
    char pad_04[0x2c];                        // sizeof == 0x30
};
class TTribeEntry : public TWorldEntry {
public:
    TTribeEntry(int fd);                      // 0x59B870
    TTribeEntry(void* src);                   // 0x59B830
};
