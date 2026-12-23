// TInputPanel's own fields, +0x1A8..+0x1D7, after the text panel's (ttext_panel_fields.inc).
    unsigned char setup_flag_1a8;      // +0x1A8 input setup flag (0x4B46C0 a15)
    char pad_1a9[0x1ac - 0x1a9];
    unsigned int blinkInterval_1ac;       // +0x1AC caret blink interval (ms)
    int editTime_1b0;                // +0x1B0 time of the last edit (timeGetTime)
    int edited_1b4;                // +0x1B4 edited since the last check
    C_cluster_520720* fullSound_1b8;  // +0x1B8 "full" sound (else MessageBeep)
    PTRINT inputMode_1bc;                // +0x1BC input mode (7 = no length limit)
    char* text_1c0;              // +0x1C0 current text buffer (+0x1C4 or +0x1C8)
    char* textA_1c4;              // +0x1C4 text buffer A
    char* textB_1c8;              // +0x1C8 text buffer B
    short textLen_1cc;              // +0x1CC text length
    short maxLen_1ce;              // +0x1CE maximum length
    int insertMode_1d0;                // +0x1D0 insert mode (toggled by Insert)
    short caret_1d4;              // +0x1D4 caret position
    char pad_1d6[0x1d8 - 0x1d6];  // +0x1D6..+0x1D8
