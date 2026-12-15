// T5E5CF0Map — the world map object at C_vt62D238 +0x34 (base ctor 0x47B730 /
// 0x47B840, tribe map 0x599220). Views were in engine-late/C_vt62D238.cpp and
// ui/C_scr_sed.cpp (+0x8EF8 record list).
#pragma once

struct TWorldTile;
struct TWorldTileObj;
struct T516RecList;

struct T5E5CF0Map {
    virtual void slot_000();
    virtual void slot_004();
    virtual void slot_008();
    virtual void slot_00c();
    virtual void slot_010();
    virtual void slot_014();
    virtual void slot_018();
    virtual void slot_01c();
    virtual void slot_020();
    virtual void slot_024();
    virtual void slot_028();
    virtual void Generate_02c(int w, int h, char* info, int seed); // +0x2C (0x5E5B30)
    virtual void slot_030();
    virtual void Save_034(int fd);                                 // +0x34 (0x5E7060)

    // TMap helpers (bodies: ui/C_vt6213C0.cpp 0x47E0D0, ui/C_cluster_480C20.cpp 0x4817A0)
    void Settle_47E0D0(int x0, int y0, int x1, int y1, unsigned char h);
    void Elevate_4817A0(short x0, short y0, short x1, short y1, unsigned char h, short delta,
                        char apply);

    int field_4;                 // +0x0004
    int width_8;                 // +0x0008
    int height_c;                // +0x000C
    char pad_0010[0x8e8c - 0x10];
    struct TWorldTile** rows_8e8c; // +0x8E8C tile rows (0x1C-byte tiles)
    char pad_8e90[0x8eb4 - 0x8e90];
    short tile_size_8eb4;        // +0x8EB4
    char pad_8eb6[0x8ef8 - 0x8eb6];
    struct T516RecList* list_8ef8; // +0x8EF8 (scenario editor 0x516220)

    TWorldTileObj* FindTileObj_599E60(int a1, int a2);
    void FreePools_482410();
    void Resize_47C270(int w, int h);
    void Save_480180(int fd);
    void Init_47C6B0(char type, int a2);
};
