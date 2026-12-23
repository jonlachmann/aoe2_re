// RGE_Scenario after its vtable pointer, for the class, its constructors and TRIBE_Scenario.
    class T623E5CSub* sub_04;     // +0x04 timeline (0x595DF0)
    class RGE_Game_World* world_08; // +0x08
    unsigned char flag_0c;              // +0x0C
    char rows_0d[16][0x100];      // +0x0D player names
    char pad_100d[3];
    int ids_1010[16];             // +0x1010 player name string ids
    char* str_1050;               // +0x1050 file name, always allocated
    char* str_1054;               // +0x1054 instructions, hints, victory, loss, history
    char* str_1058;               // +0x1058
    char* str_105c;               // +0x105C
    char* str_1060;               // +0x1060
    char* str_1064;               // +0x1064
    int slots_1068[5];            // +0x1068 string ids of +0x1054..+0x1064
    char path_107c[0xe0];         // +0x107C AI script path returned by 0x4CE6E0
    char path_115c[0xe0];         // +0x115C city plan path (0x4CE8D0)
    char path_123c[0xe0];         // +0x123C AI rules path (0x4CEAF0)
    char* str_131c[16];           // +0x131C per-player AI names
    char* str_135c[16];           // +0x135C city plan names
    char* str_139c[16];           // +0x139C AI rules names
    unsigned char b_13dc[16];     // +0x13DC
    char* str_13ec[16];           // +0x13EC per-player build list data
    char* str_142c[16];           // +0x142C city plan data
    char* str_146c[16];           // +0x146C AI rules data
    int len_14ac[16];             // +0x14AC their sizes
    int len_14ec[16];             // +0x14EC
    int len_152c[16];             // +0x152C
    char str_156c[0xe0];          // +0x156C movies: before the mission, won, lost
    char str_164c[0xe0];          // +0x164C
    char str_172c[0xe0];          // +0x172C
    char str_180c[0xe0];          // +0x180C map picture
    float ver_18ec;               // +0x18EC
    int a_18f0[16];               // +0x18F0 per-player type
    int a_1930[16];               // +0x1930 1 = human
    int a_1970[16];               // +0x1970 civilization
    int a_19b0[16];               // +0x19B0 1 = in the game
    class T623E5C19F0* obj_19f0;  // +0x19F0 map picture data
