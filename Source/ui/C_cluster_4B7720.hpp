// C_cluster_4B7720 — cluster anchored at 0x4B7720 (ui region).
// This TU carries the single byte-verified pointer-deref getter at +0x38C.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

// Queued message (0x244 bytes) at +0x38C, shown by 0x4B77B0 when its turn comes.
struct T4B77B0Msg {
    unsigned int time_00;          // +0x00 due time (0x4B7720 reads it)
    int state_04;                  // +0x04
    char text_08[0x200];           // +0x08
    char text_208[0x20];           // +0x208
    int field_228;                 // +0x228
    int field_22c;                 // +0x22C
    int font_230;                  // +0x230
    int field_234;                 // +0x234
    int field_238;                 // +0x238
    unsigned char color_23c;       // +0x23C
    unsigned char shadow_23d;      // +0x23D
    char pad_23e[2];
    T4B77B0Msg* next_240;          // +0x240
};

#include "ui/C_vt621F6C.hpp"   // folded: C_cluster_4B7720_Base
class TDrawArea;
class C_cluster_4B7720 : public TPanel {
public:
    int state_f8;                  // +0xF8 message state (1..5)
    char text_fc[0x200];           // +0xFC message text
    int hasText_2fc;                 // +0x2FC shown
    int timerStart_300;                 // +0x300 timer start (timeGetTime)
    int timerPeriod_304;                 // +0x304 timer period
    int font_308;                 // +0x308 font
    int field_30c;                 // +0x30C
    int field_310;                 // +0x310
    unsigned char color_314;       // +0x314 text colour (0x4B6C60)
    unsigned char shadow_315;      // +0x315 shadow colour
    char pad_316[0x318 - 0x316];
    int playerColors_318;                 // +0x318 colours from the player palette
    int textColor_31c;                 // +0x31C text colour
    int shadowColor_320;                 // +0x320 shadow colour
    int hAlign_324;                 // +0x324 horizontal align (3 = centre, 4 = right)
    int vAlign_328;                 // +0x328 vertical align (1 = bottom, 4 = centre)
    int wordBreak_32c;                 // +0x32C word-break when the text is too wide
    int field_330;                 // +0x330
    TDrawArea* drawArea_334;                 // +0x334 draw area (redraw through 0x4B7850)
    int imageRect_338[4];              // +0x338 image-buffer rect (0x4B7850 clip)
    int savedRect_348[4];              // +0x348 source rect for the cached blit
    int blitX_358;                 // +0x358 blit x
    int blitY_35c;                 // +0x35C blit y
    int blitRight_360;                 // +0x360 blit right
    int blitBottom_364;                 // +0x364 blit bottom
    char pad_368[0x370 - 0x368];
    int field_370;                 // +0x370 (cleared by 0x4B70F0)
    PTRINT field_374;                 // +0x374
    PTRINT field_378;                 // +0x378
    int field_37c;                 // +0x37C
    int field_380;                 // +0x380
    int soundId_384;                 // +0x384 pending id, -1 = none
    unsigned int lastPoll_388;        // +0x388 last 1 s poll time
    T4B77B0Msg* queue_38c;         // +0x38C queued messages
    C_cluster_4B7720* sibling1_390;   // +0x390 sibling message panel
    C_cluster_4B7720* sibling2_394;   // +0x394 sibling message panel
    void ShowMessage_4B6F80(int state, char* text, int color, int shadow, int font,
                    int a6, int a7, PTRINT a8, int a9, PTRINT a10, int a11);
    int RenderToImageBuffer_4B7850();
    void Draw_4B7170();
    int Tick_4B7650();
    int GetQueueTime_4B7720();
    void Hide_4B70F0();
    void ShowNextQueued_4B7730();
    void ShowQueued_4B77B0();
    void M_4B6C60(int state, char* text, unsigned char color, unsigned char shadow,
                  int font, int a6, int a7, int a8, char* a9, int a10);
};
