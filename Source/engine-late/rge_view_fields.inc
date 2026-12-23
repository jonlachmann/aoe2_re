// The fields of RGE_View after TPanel's (+0xF8 to +0x8AF), written once: the class and the constructor
// and destructor classes of 0x5D1F50 and 0x5D2230 include them.
    int scroll_x;                 // +0xF8
    int scroll_y;                 // +0xFC
    TDrawArea* area_100;       // +0x100 area of the running view function (0x5D5050)
    int f104;                     // +0x104
    ViewObjTable* table_108;           // +0x108
    ViewWorld* world;             // +0x10C
    ViewMap* map;                 // +0x110
    short tile_w;                 // +0x114
    short tile_h;                 // +0x116
    short half_w;                 // +0x118
    short half_h;                 // +0x11A
    short elev_h;                 // +0x11C
    char pad_11e[0x122 - 0x11e];
    short cols;                   // +0x122
    short rows;                   // +0x124
    short org_x;                  // +0x126 screen origin of the centre tile
    short org_y;                  // +0x128
    short centre_sx;              // +0x12A
    short centre_sy;              // +0x12C
    short centre_tx;              // +0x12E
    short centre_ty;              // +0x130
    short start_x;                // +0x132
    short start_y;                // +0x134
    short start_tx;               // +0x136
    short start_ty;               // +0x138
    char pad_13a[2];
    float last_x;                 // +0x13C view centre at the last re-centre
    float last_y;                 // +0x140
    unsigned char mode;          // +0x144
    unsigned char mode2;          // +0x145
    unsigned char scroll_cache_ok_146;           // +0x146 scroll-blit cache valid
    char pad_147;
    int map_left_148;                     // +0x148 map rect (0x5D40F0)
    int map_top_14c;                     // +0x14C
    int map_right_150;                     // +0x150
    int map_bottom_154;                     // +0x154
    short f_158;                  // +0x158
    char pad_15a[2];
    void* white_pen_15c;                   // +0x15C GetStockObject(6)
    void* red_pen_160;                   // +0x160 CreatePen(0, 1, 0xFF)
    void* null_brush_164;                   // +0x164 GetStockObject(5)
    class TShape* water_168;     // +0x168 "g_wtr.slp" shape
    unsigned char drag_16c;       // +0x16C pending mouse action (1..9, 0x5DAE90)
    char pad_16d[3];
    int drag_x_170;               // +0x170 drag start
    int drag_y_174;               // +0x174
    ViewObject* preview_178;             // +0x178 (0x5D5210)
    ViewObject* f17c[4];          // +0x17C the preview's parts
    class TClipSpan* clip_18c;         // +0x18C TClipSpan* (0x5D3B30)
    class TClipSpan* clip_span_190;         // +0x190
    class TClipSpan* clip_span_194;         // +0x194
    ViewSpanSet** spans;          // +0x198 [shape][+0x1B4] tile row spans
    unsigned char*** blk_19c;                // +0x19C 17 x 47 block edge offsets (0x5D25C0, BLKEDGE.DAT)
    char pad_1a0[0x1b4 - 0x1a0];
    unsigned char span_set;       // +0x1B4
    char pad_1b5[0x2b4 - 0x1b5];
    int dirty1;                   // +0x2B4
    int dirty2;                   // +0x2B8
    TRect dirty1_rect;         // +0x2BC
    TRect dirty2_rect;         // +0x2CC
    void* f_2dc;                  // +0x2DC
    int f_2e0;                    // +0x2E0
    int buf_x;                    // +0x2E4 ring-buffer origin in `back`
    int buf_y;                    // +0x2E8
    int scroll_blits_2ec;                     // +0x2EC scroll blits pending (0x5D42B0)
    struct ViewScroll* scrolls_2f0; // +0x2F0 queued scroll blits
    int num_scrolls_2f4;          // +0x2F4
    int max_scrolls_2f8;          // +0x2F8
    int cur_scroll_2fc;           // +0x2FC
    int scroll_ox_300;            // +0x300 clip origin when queued
    int scroll_oy_304;            // +0x304
    int drag_tx_308;              // +0x308 last editor drag tile (0x5DAFC0)
    int drag_ty_30c;              // +0x30C
    ViewHit* hit_pool[5];         // +0x310 per-level hit pools (64 each, 1..4)
    int hit_used[5];              // +0x324
    TDrawArea* back;           // +0x338 cached back buffer
    PTRINT row_bits_33c;                     // +0x33C bits the row table was built for (never stored)
    unsigned char** rows_340;     // +0x340 clip-rect row pointers (0x5D8280)
    int num_rows_344;             // +0x344
    ViewOverlay* overlay_348;            // +0x348
    ViewOverlay* overlay_34c;            // +0x34C
    int highlight_on_350;                     // +0x350 highlight on
    int highlight_id_354;                     // +0x354 highlighted object id
    int f_358;                    // +0x358
    int f_35c;                    // +0x35C
    int f360;                     // +0x360
    class TMessagePanel* message_364;   // +0x364 the game screen's message line (set by 0x4D70C0)
    struct ViewAnimNode* anims_368; // +0x368 animation overlay list
    struct ViewFlash* flash_36c;  // +0x36C flash records (0x5D3AA0)
    int num_flash_370;            // +0x370
    int max_flash_374;            // +0x374
    unsigned char* icm_378[9];    // +0x378 VIEW_ICM.DAT 9 x 0x8000 remap tables (0x5D28D0)
    struct ViewTemplate* templ_39c[17]; // +0x39C STEMPLET.DAT (+0x14/+0x18 offsets fixed up)
    void* filter_3e0[17];         // +0x3E0 FilterMaps.dat
    void* loq_424[17];            // +0x424 LoqMaps.dat
    void* light_468[18];          // +0x468 LightMaps.dat
    unsigned char* pattern_4b0[40]; // +0x4B0 PatternMasks.dat
    struct ViewBlend {            // +0x550 blendomatic.dat, 4 modes of 0xA4 bytes
        int size;                 // +0x00 bytes per tile
        int* bits;                // +0x04 size dwords
        void* tiles[31];          // +0x08
        unsigned char used[31];   // +0x84
        char pad_a3;
    } blends_550[4];
    int row_w_7e0[49];            // +0x7E0 diamond row widths 1,5,..,97,..,5,1
    int* edge_mask_8a4;           // +0x8A4 256 bit masks of the edge shapes (0x5D2DA0)
    unsigned char* edge_list_8a8; // +0x8A8 256 x 4 edge shape ids, 0xFF = none (0x5D2DA0)
    TShape* tile_8ac;       // +0x8AC scratch tile image (0x5D28D0, 0x51E9E0 over templ_39c[0])
