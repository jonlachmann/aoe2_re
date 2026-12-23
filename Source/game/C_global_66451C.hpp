// TCommunications_Handler — the 0x47C4-byte game-communications object (anchored at
// the global 0x66451C; skeleton Source/skeleton/game/C_global_66451C_66451C.h).
// Constructor 0x425750. The app object keeps it at +0x1B0 (0x4207A1 calls 0x428460 on it, 0x420450 calls 0x427120).
// Authoritative layout: merged from the old TCommunications_Handler, T669558, S_42DEC0 (0x42D5B0/0x42DEC0) (0x428460/
// 0x428470), C_cluster_42AEE0 (0x42AE50/0x42AF40/0x42AF60), S42D1D0
// (0x42AE00/0x42D1D0), S432Accessors (0x432060..0x432CB0), S431680 and the
// +0x15F8/+0x15FC forwarders (0x425650..0x4266B0) views.
// The block +0x1E30..+0x203C (D429280) and the save header +0x26B0..+0x34F8 (S26B0SaveHdr) are
// copied to and from messages and files as they lie: ints only, no pointers in them.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class TCommandLog;
class TCommandQueue;
class TCommSpeedControl;
class TSyncChecker;
struct TCommGuid { int a, b, c, d; };   // 16-byte GUID passed by value (0x42F0B0)
class TLobbyHandler;
class TRIBE_Dialog_Vote;
class TRIBE_Screen_Game;
class TDPlayErrorReporter;
class TChatLog;
struct D429280;
struct P429280;

// 0xA50 dialog kept at +0x1650 (closed through 0x45C880 by 0x4254F0).
class C_dlg_45C880 {
public:
    void Close_45C880();
};

// 0x38-byte row, 0x1F6 of them under +0x1DD8.
struct S42AF60Row {
    int field_0;                  // +0x00
    int field_4;                  // +0x04
    void* field_8;                  // +0x08 heap block
    int field_c;                  // +0x0C
    int slot_10[(0x38 - 0x10) / 4]; // +0x10..+0x38
    S42AF60Row* Init_426070();    // 0x426070 ctor: clear
    void Free_426090();           // 0x426090 dtor: free +0x08, clear
};

// 0x18-byte row, 0x1F5 of them under +0x1DDC.
struct R42AE50Row18 {
    void* field_0;                  // +0x00 heap block
    int field_4;                  // +0x04
    int field_8;                  // +0x08
    int field_c;                  // +0x0C
    int field_10;                 // +0x10
    char pad_14[0x18 - 0x14];
    R42AE50Row18* Clear_4260C0(); // 0x4260C0 ctor: clear
    void Free_4260E0();           // 0x4260E0 dtor: free +0x00, clear
};

// 0xA0-byte per-player record, 10 of them under +0x2C74 (= save header +0x5C4).
struct R2C74Rec {
    int in_use_0;                  // +0x00 in use
    int kind_4;                  // +0x04 kind (1..4; 3/4 = computer)
    int player_8;                  // +0x08 player
    int field_c;                  // +0x0C 0x422210 value
    char name_10[0x84];           // +0x10 player name
    int field_94;                 // +0x94
    int field_98;                 // +0x98
    int field_9c;                 // +0x9C
};

// 0xE48-byte multiplayer save header kept at +0x26B0 (filled by 0x432470;
// the comm object also reads its words through the flat +0x26B0.. fields).
struct S26B0SaveHdr {
    char pad_0[0x14];
    int field_14;                 // +0x14 (= +0x26C4)
    int valid_18;                 // +0x18 (= +0x26C8) valid save
    char text_1c[0x508 - 0x1c];   // +0x1C save name
    char name_508[0x84];          // +0x508 own player name
    int checksum_58c;             // +0x58C
    int me_590;                   // +0x590
    int field_594;                // +0x594
    int field_598;                // +0x598
    int array_59c[10];            // +0x59C per-player 0x664524 value (0x422D70)
    R2C74Rec recs_5c4[10];        // +0x5C4 per-player records (= +0x2C74)
    int field_c04;                // +0xC04
    char text_c08[0xdfc - 0xc08]; // +0xC08
    int field_dfc;                // +0xDFC
    int field_e00;                // +0xE00
    int field_e04;                // +0xE04
    int field_e08;                // +0xE08
    int field_e0c;                // +0xE0C
    int field_e10;                // +0xE10
    int field_e14;                // +0xE14
    int field_e18;                // +0xE18
    int field_e1c;                // +0xE1C
    int field_e20;                // +0xE20
    int field_e24;                // +0xE24
    int field_e28;                // +0xE28
    int field_e2c;                // +0xE2C
    int field_e30;                // +0xE30
    int field_e34;                // +0xE34
    int field_e38;                // +0xE38
    float field_e3c;              // +0xE3C
    int field_e40;                // +0xE40
    int field_e44;                // +0xE44
};

// 0x8C-byte per-player row, 10 of them under +0x2104 (+0x80 = -1 after an unlink, 0x42C2A0).
struct R2104Row {
    char pad_0[0x80];
    int field_80;                 // +0x80
    char pad_84[0x8c - 0x84];
};

// 0x20C-byte received file block, 8 of them under +0x3658 (receive window).
struct R3658Row {
    char data_0[0x200];           // +0x000
    unsigned int key_200;         // +0x200 file position
    unsigned int size_204;        // +0x204 data size
    unsigned char used_208;       // +0x208
    char pad_209[0x20c - 0x209];
};

// engine: the Com_hand.cpp communications handler ("C:\age2\Com_hand.cpp" is used by its
// ctor 0x425750; method names from its debug strings: KillAnyMissingPlayers, EvaluatePlayerMessage, ...)
// was C_global_66451C
class TCommunications_Handler {
public:
    char pad_00[0x4];
    char* hostOptions_4;           // +0x04 host options block (0x42FAE0)
    int field_8;                  // +0x08 (= 1 after an unlink to level 2/3, 0x42C2A0)
    int field_c;                  // +0x0C
    int field_10;                 // +0x10
    char pad_14[0x18 - 0x14];
    TChatLog* chatLog_18;       // +0x18 0x664524 player table (0x42A630 -> 0x422D70)
    int isHost_1c;                 // +0x1C (0x42D5B0)
    int field_20;                 // +0x20
    char buf_24[0xfc5 - 0x24];    // +0x24 receive buffer (0xFA0 bytes + NUL, 0x427200)
    char text_fc5[0x10c8 - 0xfc5]; // +0xFC5 player label buffer (0x425530)
    unsigned int turn_10c8;      // +0x10C8 turn (0x42F5F0)
    char pad_10cc[0x10dc - 0x10cc];
    int field_10dc;               // +0x10DC (0x427600: = settings +0x3C)
    int me_10e0;               // +0x10E0 notify id (0x4316A0)
    int multiplayer_10e4;               // +0x10E4 (0x42F5F0)
    int field_10e8;               // +0x10E8
    int field_10ec;               // +0x10EC
    float field_10f0;              // +0x10F0
    float field_10f4;              // +0x10F4
    char text_10f8[0x80];         // +0x10F8 own player name (0x432470)
    char pad_1178[1];
    unsigned char host_slot_digit_1179;     // +0x1179 host slot digit (0x429A50)
    char pad_117a[0x11fa - 0x117a];
    char text_11fa[0x127c - 0x11fa]; // +0x11FA (blanked by 0x42C2A0)
    int curPlayers_127c;               // +0x127C current player count (0x42F6E0)
    char pad_1280[0x1288 - 0x1280];
    int field_1288;               // +0x1288
    int field_128c;               // +0x128C
    char pad_1290[0x1294 - 0x1290];
    int field_1294;               // +0x1294
    int field_1298;               // +0x1298
    char pad_129c[0x12a0 - 0x129c];
    int field_12a0;               // +0x12A0
    int version_12a4;             // +0x12A4 build time as a number (0x425750)
    int shuttingDown_12a8;               // +0x12A8 (0x4271C0)
    char pad_12AC[0x4];
    int f_12b0;  // +0x12B0
    int f_12b4;  // +0x12B4
    unsigned int bytesRx_12b8;     // +0x12B8 bytes received (0x427200)
    unsigned int field_12bc;     // +0x12BC
    unsigned int bytesTx_12c0;     // +0x12C0 bytes sent (0x42B1C0)
    unsigned int field_12c4;     // +0x12C4
    char* names_12c8;        // +0x12C8 player-name table, 0x80-byte rows (0x42F130)
    char* field_12cc;        // +0x12CC second name table, 0x80-byte rows (0x42F130)
    unsigned int time_12d0;               // +0x12D0
    int sessionStatus_12d4;               // +0x12D4 session status (0x42D020)
    unsigned short count_12d8;    // +0x12D8 player/slot count
    char pad_12da[0x12dc - 0x12da];
    unsigned char guid_12dc[0x10]; // +0x12DC GUID (0x42D0D0)
    TCommGuid appGuid_12ec;       // +0x12EC the application GUID
    unsigned char guid_12fc[0x10]; // +0x12FC GUID (0x42D0D0)
    PTRINT hwnd_130c;               // +0x130C window handle (0x428470)
    int field_1310;               // +0x1310
    char pad_1314[0x1318 - 0x1314];
    unsigned char guid_1318[0x10]; // +0x1318 GUID compared with +0x12FC/+0x12DC (0x42D0D0)
    int field_1328;               // +0x1328
    int resend_count_132c;               // +0x132C
    int storedOutOfOrder_1330;               // +0x1330 out-of-order GTD messages stored (0x427600)
    int msgsRx_1334;               // +0x1334 messages received (0x427200)
    int tx_count_1338;               // +0x1338
    char pad_133c[0x1340 - 0x133c];
    int field_1340;               // +0x1340
    unsigned int time_1344[10];  // +0x1344 per-player receive time (0x433320, 0x42D1D0)
    int array_136c[10];           // +0x136C
    unsigned int pingTime_1394[10];  // +0x1394 per-player last ping time, [1..n] (0x427410/0x427490)
    int stopTurn_13bc[10];             // +0x13BC per-player flag (0x4262E0)
    int a_13e4[10];               // +0x13E4, cleared per slot by 0x42AE00
    int a_140c[10];               // +0x140C
    int a_1434[10];               // +0x1434
    char pad_145c[0x1484 - 0x145c];
    unsigned int time_1484[10];  // +0x1484 per-player shared-data send time (0x428C20)
    int field_14ac;               // +0x14AC
    int a_14b0[10];               // +0x14B0
    char pad_14d8[0x1528 - 0x14d8];
    int field_1528;               // +0x1528 (0x4254F0)
    unsigned int time_152c[10];   // +0x152C per-player last-heard time (0x431CE0)
    int array_1554[10];           // +0x1554
    int state_157c[10];           // +0x157C per-player route state, 0x42 waiting / 0x45 timed out (0x431CE0)
    int array_15a4[10];           // +0x15A4
    int field_15cc;               // +0x15CC (0x431CE0)
    unsigned int caps_15d0[6];   // +0x15D0 player caps (0x42EFD0)
    TCommandQueue* cmdQueue_15e8; // +0x15E8 0x7D0 object (0x437100)
    TCommandQueue* command_queue_15ec; // +0x15EC second record table (0x425490)
    TLobbyHandler* lobby_15f0; // +0x15F0 game-settings source (0x434530 fills a 0x158 block)
    char pad_15f4[0x15f8 - 0x15f4];
    TCommSpeedControl* turnTiming_15f8;     // +0x15F8 0x1168 object (0x438120)
    TSyncChecker* syncCheck_15fc;    // +0x15FC 0x7F4 object (0x439CB0)
    char pad_1600[0x1604 - 0x1600];
    TDPlayErrorReporter* errors_1604;     // +0x1604 0x8 error reporter (0x424BC0)
    int field_1608;               // +0x1608
    PTRINT log_160c;               // +0x160C log handle (0x4378C0)
    TCommandLog* cmdLog_1610; // +0x1610 command log / replay recorder (0x423AC0) [mD]
    unsigned int last_settings_check_1614;      // +0x1614 world time of the last settings check (0x426420)
    unsigned char field_1618;     // +0x1618
    char pad_1619[0x1650 - 0x1619];
    C_dlg_45C880* voteDlg_1650; // +0x1650 dialog (0x4254F0)
    char recvName_1654[0x17e4 - 0x1654]; // +0x1654 name of the file being received (0x430B20)
    int recvFile_17e4;               // +0x17E4 file handle (-1 = closed)
    unsigned int recvSize_17e8;      // +0x17E8 size of the file being received (0x431760)
    unsigned int time_17ec;      // +0x17EC last receive time (0x430060)
    int save_checksum_17f0;  // +0x17F0
    int f_17f4;  // +0x17F4
    int recvPos_17f8;               // +0x17F8 receive position
    char pad_17fc[0x1820 - 0x17fc];
    int recv_pos_1820;               // +0x1820 last acknowledged position (0x430170)
    char pad_1824[0x1870 - 0x1824];
    int array_1870[10];           // +0x1870 per player (0xC800 after an unlink, 0x42C2A0)
    char pad_1898[0x18c0 - 0x1898];
    char text_18c0[0x104];        // +0x18C0 name of the file being sent (0x4317A0)
    char pad_19c4[0x1a50 - 0x19c4];
    int sendFile_1a50;               // +0x1A50 send file handle
    unsigned int sendSize_1a54;      // +0x1A54 size of the file being sent (0x4317A0)
    unsigned int time_1a58;      // +0x1A58 announce time (0x4312B0)
    char pad_1a5c[0x1a60 - 0x1a5c];
    int kind_1a60;               // +0x1A60 send kind (1/2 clear the +0x267C slot, 0x430F40)
    int array_1a64[10];           // +0x1A64 per-player send position
    int array_1a8c[10];           // +0x1A8C per-player last acknowledged position (0x430F40)
    int array_1ab4[10];           // +0x1AB4 per-player send state (4 idle, 5 announced, 6 done; 0x4317A0)
    int array_1adc[10];           // +0x1ADC
    int array_1b04[10];           // +0x1B04
    char pad_1b2c[0x1b7c - 0x1b2c];
    int field_1b7c;               // +0x1B7C
    int array_1b80[10];           // +0x1B80
    int field_1ba8;               // +0x1BA8
    int field_1bac;               // +0x1BAC
    char pad_1bb0[0x1bb4 - 0x1bb0];
    int field_1bb4;               // +0x1BB4
    int field_1bb8;               // +0x1BB8
    int recv_errors_1bbc;               // +0x1BBC receive error count (0x430060)
    char pad_1bc0[0x1be8 - 0x1bc0];
    int acked_bytes_1be8;               // +0x1BE8 (0x431710)
    int field_1bec;               // +0x1BEC (0x431710)
    int array_1bf0[10];           // +0x1BF0 per-player value from '5'/'0' messages (0x432D70)
    unsigned int time_1c18[10];  // +0x1C18 per-player send-done time (0x4317A0)
    int array_1c40[10];           // +0x1C40 (0x430F40)
    int field_1c68;               // +0x1C68
    char text_1c6c[0x104];        // +0x1C6C file name announced by '5'/'2' messages (0x432D70)
    int array_1d70[11];           // +0x1D70 per player
    int mySerial_1d9c;               // +0x1D9C
    char pad_1da0[4];
    int txAcks_1da4[10];          // +0x1DA4 acks each player owes for the message being sent (0x42BAF0)
    unsigned char gtdEnabled_1dcc;     // +0x1DCC (0x427120)
    char pad_1dcd[0x1dd0 - 0x1dcd];
    int field_1dd0;               // +0x1DD0
    int pending_rows_1dd4;               // +0x1DD4 pending rows (0x42B300)
    S42AF60Row* rows_1DD8;   // +0x1DD8, 0x38-byte rows
    R42AE50Row18* rows_1DDC; // +0x1DDC, 0x18-byte rows
    int expectedSerial_1de0[10];               // +0x1DE0
    char pad_1e08[0x1e30 - 0x1e08];
    unsigned char sharedDirty_1e30;     // +0x1E30
    unsigned char field_1e31;     // +0x1E31
    char pad_1e32[0x1e34 - 0x1e32];
    unsigned int sharedSentTime_1e34;      // +0x1E34 last shared-data send (0x428C20)
    int programState_1e38;               // +0x1E38 (3 = state checked by 0x42D5B0)
    int turn_1e3c;               // +0x1E3C settings turn (0x427600)
    char pad_1e40[0x1e44 - 0x1e40];
    int dpId_1e44[10];           // +0x1E44
    int field_1e6c;               // +0x1E6C (0x427600)
    unsigned char cmdTurnOffset_1e70;     // +0x1E70 command turn offset (0x426620)
    char pad_1e71[0x1e74 - 0x1e71];
    int ready_1e74[10];           // +0x1E74 (0x42F130)
    int civ_1e9c[10];             // +0x1E9C player settings 2..8 (0x42F540, 0x42F3E0)
    unsigned int slot_1ec4[10];   // +0x1EC4
    int opt3_1eec[10];           // +0x1EEC
    int color_1f14[10];           // +0x1F14
    int team_1f3c[10];            // +0x1F3C
    int array_1f64[10];           // +0x1F64
    int array_1f8c[10];           // +0x1F8C
    int playerState_1fb4[10];           // +0x1FB4 player-data state 0..6 (0x42F130)
    unsigned char flags_1fdc[0x10]; // +0x1FDC per-slot byte, cleared by 0x429770 (settings block +0x1AC)
    int randomSeed_1fec;               // +0x1FEC (0x432470)
    int block_1ff0[5];            // +0x1FF0 passed to 0x438FA0 (0x432470)
    unsigned short word_2004;     // +0x2004 last player slot (0x430F40)
    unsigned short word_2006;     // +0x2006 first player slot (0x430F40)
    int hostPlayer_2008;               // +0x2008
    int field_200c;               // +0x200C (set by 0x42EE70)
    int hostOptionsSize_2010;               // +0x2010 host options size (0x42FAE0)
    int savedPos_2014[10];           // +0x2014 per-player id; [1] read by 0x4323F0
    unsigned int playerTurn_203c[10];  // +0x203C per-player state (0x425570)
    int field_2064;               // +0x2064
    int com_initialised_2068;               // +0x2068 COM initialised (0x426110)
    TRIBE_Dialog_Vote* closeDlg_206c;        // +0x206C 0xA50 close-game dialog (0x431DA0)
    unsigned int lastTurnTime_2070;               // +0x2070
    char pad_2074[0x20bc - 0x2074];
    int field_20bc;               // +0x20BC
    char pad_20C0[0x2C];
    int f_20ec;  // +0x20EC
    unsigned int next_autosave_20f0;               // +0x20F0
    unsigned int turn_20f4;      // +0x20F4 turn of the last save header (0x4322F0)
    int saveChecksum_20f8;               // +0x20F8 save checksum (0x4329C0)
    char pad_20fc[0x2100 - 0x20fc];
    int field_2100;               // +0x2100
    R2104Row rows_2104[10];       // +0x2104..+0x267C
    int array_267C[10];           // +0x267C (0x432B30)
    int field_26a4;               // +0x26A4
    char pad_26a8[0x26b0 - 0x26a8];
    int block_26b0[5];            // +0x26B0 S26B0SaveHdr start (passed to 0x432470 / the 0x66450C object)
    int field_26c4;               // +0x26C4 (hdr +0x14)
    int validSave_26c8;               // +0x26C8 valid save (hdr +0x18)
    char text_26cc[0x104];        // +0x26CC save name (hdr +0x1C)
    char sessionName_27d0[0x1f4]; // +0x27D0 session name (hdr +0x120, 0x42E1E0)
    char sessionTime_29c4[0x2c3c - 0x29c4]; // +0x29C4 time stamp (hdr +0x314)
    int hdrChecksum_2c3c;               // +0x2C3C checksum (hdr +0x58C)
    int mySlot_2c40;               // +0x2C40 our slot (hdr +0x590; 0x429A50)
    int field_2c44;               // +0x2C44
    char pad_2c48[4];
    int chatTo_2c4c[10];          // +0x2C4C saved "chat to" flags (hdr +0x59C)
    R2C74Rec recs_2c74[10];       // +0x2C74..+0x32B4 (hdr +0x5C4; 0x432070)
    char pad_32b4[0x34f8 - 0x32b4];
    unsigned int last_progress_34f8;     // +0x34F8 last progress broadcast (0x433350)
    unsigned int time_34fc[10];  // +0x34FC per-player game-message time (0x432D70)
    int field_3524;               // +0x3524
    int field_3528;               // +0x3528
    int name_marker_352c;               // +0x352C name marker
    char text_3530[0x100];        // +0x3530 copied name buffer
    int array_3630[10];           // +0x3630 per-player flag, [1..n] set by 0x429700
    R3658Row rows_3658[8];        // +0x3658..+0x46B8 receive window (0x4309C0; 0x4308C0 clears used_208)
    int voteCount_46b8;               // +0x46B8 (0x431D60)
    int array_46bc[9];            // +0x46BC per player, [1..8] = 5 (0x42DE50)
    char pad_46E0[0xC];
    unsigned int f_46ec;  // +0x46EC
    char pad_46F0[0xC];
    short word_46fc;              // +0x46FC
    char pad_46fe[0x4700 - 0x46fe];
    TRIBE_Screen_Game* gameScreen_4700;               // +0x4700 game screen (app +0x149C) after a settings check (0x426420)
    int field_4704;               // +0x4704
    int field_4708;               // +0x4708
    int dropRx_470c;               // +0x470C drop received game messages (0x427200)
    unsigned int tx_bytes_4710;  // +0x4710
    char pad_4714[0x4];
    unsigned int fastTxBytes_4718;     // +0x4718 FastTX bytes sent (0x427550)
    char pad_471C[0xC];
    int f_4728;  // +0x4728
    int f_472c;  // +0x472C
    int field_4730;               // +0x4730
    unsigned int turn_4734;      // +0x4734 turn the close-game dialog opened (0x429A50)
    int array_4738[9];            // +0x4738 per-player dialog state, [1..8] (0x431DA0)
    int receiving_file_475c;               // +0x475C (0x432BD0)
    int checksumBumped_4760;      // +0x4760 save checksum raised for turn 7 (0x426740)
    int close_dialog_guard_4764;               // +0x4764 close-game dialog re-entry guard (0x431DA0)
    unsigned int turn_times_4768[20];  // +0x4768 (0x426740/0x427600 max scan)
    int turn_time_index_47b8;               // +0x47B8
    unsigned int turn_start_47bc;               // +0x47BC
    unsigned int max_turn_time_47c0;      // +0x47C0
    // sizeof == 0x47C4 (operator new size of the 0x425750 object)

    TCommunications_Handler* Init_425750(PTRINT hwnd, unsigned char nplayers, TChatLog* chatLog, TCommGuid appGuid); // 0x425750 constructor
    void M_4320E0(unsigned char v);   // 0x4320E0 host: set +0x1E31
    void M_425490();              // 0x425490
    void M_4254F0();              // 0x4254F0
    char* PlayerLabel_425530(int player);   // 0x425530 player label
    char* PlayerStateText_425570(int player);   // 0x425570 player state string
    void M_425650(int a1);        // 0x425650
    void M_425680(int a1);        // 0x425680
    void M_4256A0(int a1);        // 0x4256A0
    int UpdatePlayerRange_4256C0();               // 0x4256C0 first/last player slot
    void KillAnyMissingPlayers_4262E0();              // 0x4262E0
    int QueueCommand_4263E0(int a1, PTRINT a2, int a3, int a4, unsigned char a5, int a6, int a7); // 0x4263E0 -> +0x15E8 0x437520
    PTRINT CheckSettings_426420();               // 0x426420 settings check
    int NewCommand_426600(PTRINT a1, int a2, int a3);          // 0x426600 -> 0x426620(a1, a2, 0, a3)
    int NewCommand_426620(PTRINT a1, int a2, int a3, int a4);  // 0x426620 queue/send a command
    int TxMessage_42BAF0(int a, int b, PTRINT p, int n, int c); // 0x42BAF0 send message
    void M_4266B0(int a1);        // 0x4266B0
    int StartTurn_426740(unsigned int t); // 0x426740
    void IncrementVoteCount_426F10();              // 0x426F10
    void ReceivePump_427120();              // 0x427120 receive pump
    void M_4271C0();              // 0x4271C0
    void ReceiveMessages_427200();              // 0x427200
    void PingIdlePlayers_427410(int a1);        // 0x427410
    int HandleMessage_427600(unsigned int size, char* buf, int from, int to, int a5); // 0x427600 dispatch a message
    int EvaluatePlayerMessage_4284B0(unsigned int size, int player, int a3, unsigned char type, unsigned char sub,
                  char* data, int len, int from, int to); // 0x4284B0 evaluate a player message
    void HandleSystemMessage_429A50(unsigned int size, char* buf, int a3, int to); // 0x429A50 system message
    int SendPing_427490(int player);     // 0x427490
    int DeliverStoredGtd_42AC10();               // 0x42AC10 deliver stored guaranteed blocks in order
    void ChatToAll_42A6A0(char* text);    // 0x42A6A0 chat/status message
    int ResendSerial_42B7B0(unsigned int ser, int player); // 0x42B7B0 resend a requested serial
    int FastSend_427550(int a1, char* a2, int a3, int a4, int a5, int a6); // 0x427550 FastTX
    int Send_427510(int from, int to, unsigned int flags, void* data, unsigned int size); // 0x427510 raw Send
    void SetStopTurn_428AA0(int player, int turn); // 0x428AA0 set +0x13BC stop turn
    void CheckPlayerStopTurn_428AF0(int turn);      // 0x428AF0 CheckPlayerStopTurn
    void PackSettings_428E80(P429280* p);    // 0x428E80 pack the +0x1E30 settings block
    void UnpackSettings_429280(D429280* d, P429280* s); // 0x429280 unpack settings message
    void SetSelfId_429650();              // 0x429650 find own DirectPlay id
    void SelfDropped_429700();              // 0x429700 "I Dropped."
    void SendChat_429930(char* text);    // 0x429930 send chat '{'
    void LogChat_429A10(int player, char* msg); // 0x429A10 show chat
    void ChatToSelected_42A630(PTRINT a1);        // 0x42A630
    int TXChat_42A6E0(unsigned int from, char* flags, char* text); // 0x42A6E0 chat
    void M_42A930(short a, short b, int turn); // 0x42A930 message 0x53
    void SendHostExit_42A990();              // 0x42A990 send '5''8' three times
    int AllReachedTurn_42AAF0();               // 0x42AAF0 all players reached the turn
    int SendChecksum_42AB80(int a1, int a2, int a3, int a4, int a5, int a6, int a7); // 0x42AB80 SendChecksum
    int StoreGtd_42AFB0(int id, void* data, unsigned int size, int key, int a5); // 0x42AFB0 store GTD block
    int QueueGtd_42B0B0(int id, void* data, unsigned int size, int* flags); // 0x42B0B0 queue GTD message
    int SendGtdAck_42B1C0(int v, int player); // 0x42B1C0 send GTD ack 'A'
    TLobbyHandler* GetLobby() { return lobby_15f0; }
    void UpdateAllPlayers_42F0E0();              // 0x42F0E0
    int M_433500(int player, int v); // 0x433500
    void Nop_408650(PTRINT v);       // 0x408650 COMDAT-folded empty `ret 4`
    void PostNotify_428460(int a1);        // 0x428460
    void DropPlayer_429770(PTRINT slot, int id); // 0x429770 drop a player
    void PostToWindow_428470(int a1, PTRINT a2);// 0x428470
    int M_42FBD0(PTRINT dp, int a2); // 0x42FBD0
    int GetCaps_42F7A0();              // 0x42F7A0 query DirectPlay caps
    void M_426110();              // 0x426110 teardown
    void M_42BF00();              // 0x42BF00
    int CloseSession_42F820();              // 0x42F820 close session
    int GetSessionDesc_42F6E0();              // 0x42F6E0 session desc
    int M_42B9C0(int id, int p);  // 0x42B9C0
    void M_42E120(char* s, char* name, int* num, char* rest); // 0x42E120
    int GetPlayerCaps_42EFD0();              // 0x42EFD0
    int SendZoneMessage_42FC30(void* data, unsigned int len); // 0x42FC30
    int Kick_42F940(unsigned int p); // 0x42F940 kick
    int M_42B300();               // 0x42B300
    int ResendOldest_42B3F0();    // 0x42B3F0
    void M_42DFB0(char* name, void* guid, int n); // 0x42DFB0
    int M_433350();               // 0x433350 comm tick
    int HostSession_42E730(PTRINT a1, int a2, int a3); // 0x42E730 host a session
    int FileTransferTick_431960();              // 0x431960 file transfer tick
    int ReleaseComm_42F8E0();               // 0x42F8E0 release the DirectPlay object
    int ReleasePlayer_42FA40();              // 0x42FA40 destroy our player
    int SendSharedData_428C20(int force, unsigned char flag); // 0x428C20 send the shared data (settings + options)
    void ClearSerials_42AE00();              // 0x42AE00
    void M_42AE50();              // 0x42AE50
    int Count_42AF40();           // 0x42AF40
    void ClearGtdAcks_42AF60(int arg);       // 0x42AF60
    void FreeGtdFrom_42AEE0(int player);    // 0x42AEE0
    void ClearPlayerGtd_42AF90(int player);    // 0x42AF90
    void ResetPingTimes_42D1D0();              // 0x42D1D0
    int GetMe_42D470();               // 0x42D470 (also C_cluster_42A9F0::Get_42D470) [mD]
    int IsHost_42D490();               // 0x42D490 [mD]
    int SessionStatus_42D0D0();               // 0x42D0D0 session status code 1..15
    int IsPaused_42D210();               // 0x42D210 programState_1e38 == 4
    int PlayerState_42D580(unsigned int player); // 0x42D580 player state (2 = human, 4 = ...)
    void GetPlayerOptions_42F540(int player, int* ready, int* civ, unsigned int* slot, int* opt3,
                  int* color, int* team, int* a8, int* a9); // 0x42F540
    int IsReady_42F5C0(int player);     // 0x42F5C0
    int M_42F5F0();               // 0x42F5F0
    int M_42F640();               // 0x42F640
    int SetHostOptions_42FAE0(char* buf, unsigned int len); // 0x42FAE0 host options block
    void FreeHostOptions_42FB90();              // 0x42FB90
    int GetLoadPercent_431CD0(int player);     // 0x431CD0 load percentage (-1 = none)
    char* PlayerName_42DB70(PTRINT player);   // 0x42DB70
    int IsLobbyLaunched_42DBB0();               // 0x42DBB0
    int CheckLobbyLaunch_42DBC0();               // 0x42DBC0 start from a lobby launch
    void SetMyName_42E2F0(char* name);    // 0x42E2F0 own name
    void SetName_42E360(int id, char* name); // 0x42E360
    void SetWindow_42E3D0(PTRINT v);         // 0x42E3D0
    void ResetSaveChecksum_4266D0();              // 0x4266D0
    int AllReady_42F680();               // 0x42F680 [mD]
    void M_433320();              // 0x433320
    void SetPlayerState_42D5B0(UPTRINT a1, int a2); // 0x42D5B0
    int IsHumanPlayer_42D610(UPTRINT i); // 0x42D610
    int RxGtdAck_42B280(int id, int player);   // 0x42B280 drop GTD rows of id
    unsigned char CommandsPerTurn_42BA80(int seq);    // 0x42BA80 commands per turn
    void KickAll_42D220();              // 0x42D220
    void SetResumed_42D260(int a1);        // 0x42D260 state 5, post 0x17A3
    void SetPaused_42D280(int a1);        // 0x42D280 state 4, post 0x17A2
    void SendPause_42D2A0(int a1);        // 0x42D2A0 send 0x50/0x55
    int TogglePause_42D2E0();               // 0x42D2E0
    void RequestPause_42D320(int a1);        // 0x42D320
    void RequestResume_42D380(int a1);        // 0x42D380
    void SetRandomSeed_42D3F0(int seed);      // 0x42D3F0
    int GetRandomSeed_42D440();               // 0x42D440 random seed
    int M_42D690(unsigned int i); // 0x42D690
    void InitPlayerList_42DE50();              // 0x42DE50 initialize the player list
    void M_42E2C0(char* name);    // 0x42E2C0
    int JoinSession_42ECB0(struct TCommGuid* inst); // 0x42ECB0 join a session
    void M_42EC50(int host, PTRINT a2); // 0x42EC50
    void StartGameSession_42EE70();              // 0x42EE70 start the game session (serials, acks)
    void M_42E920();              // 0x42E920
    int LobbyConnect_42E3E0(PTRINT addr);      // 0x42E3E0 connect DirectPlay through the lobby address addr (char*)
    int CreateDirectPlay_42E650();              // 0x42E650 create DirectPlay
    int AddSelfPlayer_42EB70();               // 0x42EB70 create own player
    int SetSessionName_42E1E0(char* name, char* given); // 0x42E1E0 session name
    int FindFreeRecvSlot_430890(int* out);       // 0x430890 first free +0x3860 record
    int QueueRecvBlock_4308E0(struct Msg4309C0* m); // 0x4308E0 queue a block into the window
    void SetReceivingFile_430AF0(char* name);    // 0x430AF0
    void M_432430();              // 0x432430
    void Trace_427080(int ser, int from, int exec_turn, unsigned char cmd,
                      unsigned char seq);  // 0x427080
    char* Stats_4270D0();         // 0x4270D0
    void M_4328E0(int flag);      // 0x4328E0
    void M_432970(PTRINT a1, int* out); // 0x432970
    int IsComputerPlayer_42D650(unsigned int i); // 0x42D650
    void ClearReceivingFile_430A70();              // 0x430A70
    void InitPlayer_42DEC0(UPTRINT a1, int a2, PTRINT a3, PTRINT a4); // 0x42DEC0
    void UpdatePlayer_42F130(PTRINT a1, int a2);// 0x42F130
    int SetMyReadiness_42F3E0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10); // 0x42F3E0 set my readiness
    int GetHostPlayer_42FBC0();
    void ResetRecv_42FD20();
    void ResetSend_42FD60();
    void ClearRecvWindow_4308C0();           // 0x4308C0
    void AbortTransfers_431680();              // 0x431680
    void AbortReceive_4316A0();           // 0x4316A0
    void AbortSend_431710();          // 0x431710
    int IsReceiving_431740();               // 0x431740 recvFile_17e4 != -1
    void M_4254D0();              // 0x4254D0 +0x1528 defaults to 1
    int Get_428AE0(int index);    // 0x428AE0 +0x13BC[index]
    PTRINT GetDirectPlay_42F0A0();           // 0x42F0A0 the IDirectPlay interface (0x665340)
    void SetGuid_42F0B0(struct TCommGuid r); // 0x42F0B0 +0x12DC
    void M_42FD00(PTRINT a1);        // 0x42FD00 +0x15F8 forward (0x438EB0)
    int Cmp_42F620();             // 0x42F620 +0x10C8 > 6
    void Clear1E30_428C10();      // 0x428C10
    void Clear_42C270();          // 0x42C270 nine dwords at +0x13C0
    int UpdateSessionStatus_42C290();               // 0x42C290 +0x12D4 = 0x42D0D0()
    int UnlinkLevel_42C2A0();               // 0x42C2A0 unlink one level
    void UnlinkToLevel_42D020(int level);     // 0x42D020
    char* ReadyString_42D4B0();             // 0x42D4B0
    char* DebugLine_42D6C0(unsigned char line); // 0x42D6C0 debug overlay line
    void Clear206C_431D90();      // 0x431D90
    PTRINT GetHostOptions_42FB70(int* out);     // 0x42FB70 host options block / size
    int M_432040();               // 0x432040
    int Get_4334F0(int index);    // 0x4334F0 +0x46BC[index]
    int IsSending_431750();               // 0x431750 sendFile_1a50 != -1
    int Get2C44_432060();
    int Get1E31_432100();
    void Set1C68_4329B0(int v);
    void Set_432B30(int index, int v);
    int Get26A4_432B50();
    void Set26A4_432B60(int v);
    void M_432C50(int a1, char* a2);
    int Get352C_432CB0();
    void M_432CC0(char* name);    // 0x432CC0
    void M_432D30();              // 0x432D30
    void M_432B70(char kind, int player); // 0x432B70
    void BroadcastRecvProgress_432BD0();              // 0x432BD0 broadcast receive progress
    int SendGameMessage_4332E0(void* msg, int to); // 0x4332E0 send a game message (to -1 = all)
    void SetSavedPos_433520(int i, int v);  // 0x433520 PlayerOptions.SavedPos
    void MakeSaveName_426F50(char* buf, char* name, int a3); // 0x426F50
    int FileXferMessage_42FDB0(int a1, char* msg, int from, int a4); // 0x42FDB0 file-transfer message dispatch
    void RecvFilePacket_430060(void* msg, int from); // 0x430060 file-transfer data packet
    void RecvFileAnnounce_430B20(char* msg, int from); // 0x430B20 file-transfer announce
    void SendRecvAck_430170(int force);     // 0x430170 send the receive-window ACK
    void WriteRecvBlock_4302F0(void* msg);     // 0x4302F0 write a received block
    int QueueRecvBlock_4308E0(void* msg);      // 0x4308E0 queue a block in the receive window
    void FlushRecvWindow_4309C0();              // 0x4309C0 flush in-order queued blocks
    int HandleFileAck_430F40(char* msg, int from, int a3); // 0x430F40 file-transfer ACK (FILEACK_*)
    int SendFileAnnounce_4312B0(int player, char* name, int kind); // 0x4312B0 FILESEND_ANNOUNCE
    int RecvPercent_431760();               // 0x431760 receive percentage (-1 = none)
    void SendNextFilePacket_4317A0(int player, int a2); // 0x4317A0 send the next file packet
    void TimeoutNoRoute_431CE0();              // 0x431CE0 time out unrouted players
    int M_431D60(char* msg);     // 0x431D60 send message 0x38
    void CloseGameScreens_431DA0(PTRINT a1, int a2, int player); // 0x431DA0 close game screens
    void M_431F50(char* name, int checksum);   // 0x431F50 save the multiplayer game
    void M_42A9F0();              // 0x42A9F0 send the 0x51/0x44 turn messages
    int M_432070(int player);     // 0x432070
    void M_432110(char* name);    // 0x432110
    void M_4321B0();              // 0x4321B0 save the multiplayer game
    void SaveMultiplayerGameHeader_4322F0(char* name, int valid); // 0x4322F0 SaveMultiplayerGameHeader
    int M_4323F0(char* p, int n); // 0x4323F0
    PTRINT FillSaveHeader_432470(S26B0SaveHdr* hdr); // 0x432470 fill the save header
    void SetSaveChecksums_4329C0(int v);         // 0x4329C0 SetSaveChecksums
    void M_4329F0(int a1, char* who);// 0x4329F0 pause (shows `who` on the game screen)
    int IssueSave_432A60(char* name, int a1); // 0x432A60
    int HandleGameMessage_432D70(void* a1, char* msg, int* from, unsigned int size); // 0x432D70 '5' game message
    // Inlined slot search of 0x430F40: slot whose +0x1E44 id matches (0 = none).
    int FindPlayer_430F40(int id)
    {
        if (id != 0)
            for (int i = word_2006; i <= word_2004; ++i)
                if (dpId_1e44[i] == id)
                    return i;
        return 0;
    }
};

// The global 0x664520 holds this object (0x41DF9A: g_comm_handler_664520 = app+0x1B0).
// 0x66451C itself holds the registry object (app+0x1D4, 0x41BB96).
