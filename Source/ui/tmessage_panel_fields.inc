// TMessagePanel's own fields, +0xF8..+0x397, for the class, its constructor and destructor.
    int field_f8;                 // +0xF8
    unsigned char field_fc;       // +0xFC
    char pad_fd[0x2fc - 0xfd];
    int hasText_2fc;                // +0x2FC has text
    int field_300;                // +0x300
    int field_304;                // +0x304 default 10000
    int msgId_308;                // +0x308 message id
    int msgParam1_30c;                // +0x30C message parameter 1
    int msgParam2_310;                // +0x310 message parameter 2
    unsigned char field_314;      // +0x314
    unsigned char field_315;      // +0x315
    char pad_316[0x324 - 0x316];
    int field_324;                // +0x324 default 2
    int field_328;                // +0x328
    int field_32c;                // +0x32C
    PTRINT gdiObject_330;                // +0x330 GDI object
    PTRINT drawArea_334;                // +0x334 0x208 draw area
    int rect_338;                // +0x338 rect (l, t, r, b)
    int field_33c;                // +0x33C
    int field_340;                // +0x340
    int field_344;                // +0x344
    int savedRect_348[4];             // +0x348 copied rect
    int textRect_358[4];              // +0x358 the drawn text
    int areaWidth_368;                // +0x368 draw-area width (-1 none)
    int areaHeight_36c;                // +0x36C draw-area height (-1 none)
    int field_370;                // +0x370
    PTRINT field_374;                // +0x374
    PTRINT field_378;                // +0x378
    int field_37c;                // +0x37C
    int field_380;                // +0x380
    int soundId_384;                // +0x384 sound id (-1 = none)
    char pad_388[4];
    TQueuedMessage* chainHead_38c;           // +0x38C chain head
    PTRINT field_390;                // +0x390
    PTRINT field_394;                // +0x394
