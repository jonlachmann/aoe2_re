// The hotkey table (game object +0x10A4, 0x1C bytes), for every class that names it.
    void* vtable_00;
    int groupCount_4;            // +0x04 command groups
    int rowCount_8;              // +0x08 hotkey rows
    int** rows_c;                // +0x0C row blocks of 12-byte cells
    int* rowCap_10;              // +0x10 cells per row
    char* playerName_14;         // +0x14 the player whose .hki file this is
    int* groupNames_18;          // +0x18 string id of each group
