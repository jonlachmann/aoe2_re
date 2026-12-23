// TRIBE_Scenario after its base RGE_Scenario, for the class and its constructors.
    int limits_19f4[16][6];       // +0x19F4 per player: gold, wood, food, stone, ore, goods
    int f1b74;                    // +0x1B74 victory conditions
    int f1b78[5];                 // +0x1B78
    union {
        int f1b8c[0xb40];         // +0x1B8C
        VictoryCond5C1C30 conds_1b8c[16][12];   // 12 custom conditions per player
    };
    int diplomacy_488c[16][16];   // +0x488C
    int f4c8c[16];                // +0x4C8C allied victory
    int f4ccc;                    // +0x4CCC 0/1 flag (0x5C1360 / 0x5C1390)
    int f_4cd0;                   // +0x4CD0
    int f_4cd4;                   // +0x4CD4 count
    int f4cd8[16][20];            // +0x4CD8 disabled buildings
    int f51d8[3];                 // +0x51D8 (0x5C1810)
    int f51e4[16];                // +0x51E4 starting age
    int f5224;                    // +0x5224 (0x5C13A0 / 0x5C13C0)
    int f5228;                    // +0x5228 (0x5C13D0 / 0x5C13E0)
    int f522c;                    // +0x522C (0x5C13F0 / 0x5C1400)
    int f5230[16];                // +0x5230 disabled technologies: count, ids
    int f5270[16][30];            // +0x5270
    int f59f0[16];                // +0x59F0 disabled units: count, ids
    int f5a30[16][30];            // +0x5A30
    int f61b0[16];                // +0x61B0
    int f61f0;                    // +0x61F0 view position
    int f61f4;                    // +0x61F4 (sizeof 0x61F8)
