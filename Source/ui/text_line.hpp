// The rows of a text panel (TTextPanel::lines_f8) and the markup runs of a row.
#pragma once

// One stretch of a row in one font; 0x4BAFB0 makes them from <b>/<i>.
struct TTextRun {
    int end_0;                    // +0x00 last character index of the run
    int font_4;                   // +0x04 font table index (TTextPanel::font_108)
    TTextRun* next_8;             // +0x08
};

class TTextLine {
public:
    char* text_0;                 // +0x00 owned text
    char* text2_4;                // +0x04 owned second-column text
    int value_8;                  // +0x08 the caller's id for the row
    TTextRun* runs_c;             // +0x0C owned markup runs
    unsigned char colored_10;     // +0x10 the row has its own colours
    char pad_11[0x14 - 0x11];
    int color_14;                 // +0x14 text, shadow
    int color_18;
    int color_1c;                 // +0x1C the same when selected
    int color_20;
    TTextLine* next_24;           // +0x24
};
