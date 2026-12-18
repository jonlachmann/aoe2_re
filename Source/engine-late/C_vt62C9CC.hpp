// C_vt62C9CC — vtable class 0x62C9CC (skeleton: Source/skeleton/sim/
// C_vt62C9CC_62C9CC.h holds all slots and lifted methods).
// This TU carries the byte getter at +0x29 (0x5E68D0) and the slot dispatcher
// 0x5E4380. Slot +0x34 needs 13 placeholders; they occupy the implicit vptr so
// field_29 stays at +0x29 after a pad of 0x25 from +0x04.
#pragma once

#include "Function.hpp"

// Subobject at [this+0x34] used by 0x5E3BE0. It dispatches slot +0x08 (index 2)
// with the four outer arguments.
class T5E3BE0Sub {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2(int a, int b, int c, int d);
};

class C_vt62C9CC {
public:
    virtual void Vt_0();
    virtual void Vt_1();
    virtual void Vt_2();
    virtual void Vt_3();
    virtual void Vt_4();
    virtual void Vt_5();
    virtual void Vt_6();
    virtual void Vt_7();
    virtual void Vt_8();
    virtual void Vt_9();
    virtual void Vt_10();
    virtual void Vt_11();
    virtual void Vt_12();
    virtual void Vat_34(int v);

    char pad_04[0x29 - 0x04];
    char game_state_29;                // +0x29
    char pad_2A[0x34 - 0x2A];
    T5E3BE0Sub* map_34;         // +0x34, subobject dispatched by 0x5E3BE0

    char Get_5E68D0();
    void M_5E4380(int arg);
    void M_5E3BE0(int a, int b, int c, int d);
    C_vt62C9CC* D_5C8770(int flags);   // 0x5C8770 scalar deleting dtor
    int Set_5CF950(int x, int y);
    int Get_5CF980(int index);
};

// The real 0x62C9CC class is the derived (tribe) game world: its vtable
// overrides slots of the base world C_vt62D238 (0x62D238) with bodies in the
// 0x5C8xxx..0x5CFxxx sim region (the 0x5E3xxx..0x5EAxxx slots it shares are
// base-world methods). C_vt62C9CC above is an older standalone view of
// base-world slots; the overrides live here, derived from the real base.
#include "C_vt62D238.hpp"

class C_TribeWorld : public C_vt62D238 {
public:
    // +0x1F4..+0x2A3: C_TribeWorld's own fields (the base world C_vt62D238 is 0x1F4 bytes: infer.py size sites)
    class T5C8FF0Obj* obj_1f4;                // +0x1F4 (0x5C8FF0: 0xC-byte object, 0x58F260)
    class T40E8D0* script_1f8;                // +0x1F8 (0x5C9A50)
    class T55A110* script_1fc;                // +0x1FC (0x5C9A50)
    int field_200;                            // +0x200 (0x5C8FF0 init block 0x200..0x295)
    int field_204;                            // +0x204
    int field_208;                            // +0x208
    char field_20c;                           // +0x20C
    char pad_20d[3];
    int field_210;                            // +0x210
    char field_214;                           // +0x214
    char field_215;                           // +0x215
    char field_216;                           // +0x216 (0x5CA7E0: 0xFF)
    char pad_217;
    float rate_218[8];                        // +0x218..+0x234 (rdata 0x62C984.. constants)
    int field_238[9];                         // +0x238..+0x258
    int field_25c[4];                         // +0x25C..+0x268 (2000)
    int file_26c[7];                          // +0x26C..+0x284 (read from the file, 0x5C8FF0)
    char field_288;                           // +0x288
    char field_289;                           // +0x289
    char field_28a;                           // +0x28A
    char flags_28b[9];                        // +0x28B (memset 1)
    char field_294;                           // +0x294
    char field_295;                           // +0x295
    char pad_296[2];
    struct TWorld298 { char pad_00[4]; char flag_4; ~TWorld298(); void Tick_5BFF90(); }* obj_298; // +0x298 (0x4E6480 reads +4; 0x5CE600 calls 0x5BFF90; dtor 0x5BFE70)
    class T5C8FF0Obj29C* obj_29c;             // +0x29C (0x5C8FF0: 0x2C-byte object, 0x591BC0)
    class T5CA7E0Obj2A0* obj_2a0;             // +0x2A0 (0x5CA7E0: 0x10-byte object, 0x499CA0)

    char LoadEntry_5C8D40(int fd, short id, char flag); // slot +0x30
    char Update_5CE600();                                // slot +0xD0
    void LoadMap_5C8E00(int fd, int a2);                 // slot +0x4C
    void LoadSim_5C8E70(int fd, int a2);                 // slot +0x58
    void Load6C_5C8F30(int fd);                          // slot +0x10C
    void Load58_5C8F90(int fd);                          // slot +0x50
    void Load_5C8FF0(int fd, int a2, int a3);            // slot +0x5C
    char Load_5C9210(char* dir, void* a, void* b);       // slot +0xC4
    void InitGaia_5C9710();                              // slot +0x60
    void InitPlayers_5C9900(struct TWorldPlayerSetup* setup); // slot +0x68
    void InitScripts_5C9A50();
    void New29C_5C8B30(int a1);                          // new the 0x2C +0x29C object (0x592110)
    void Checksum_5C9B20(char* name);                    // xor the file's dwords into +0x08
    int SimQuery_5CD1A0(int a1);                         // sim +0x68 0x58E1A0(current player, a1)
    void Cheat_5CD1C0(short player, short code);         // 0x5CD1C0 cheat codes 100..124
    void SendZoneScore_5CD6B0();                         // "send_zone_score_info"
    void GetRate_5CE1C0(unsigned char kind, float* out);
    void RateUp_5CE280(unsigned char kind);
    void RateDown_5CE3F0(unsigned char kind);
    int Step_5CE560(int n, float t, float* t_out, float* step_out);
    int GetLimit_5CE640(unsigned char kind);
    int HasEntry_5CE6E0(int player, int index, unsigned char a, unsigned char b);
    void Save_5CE750(int fd, char* name);               // slot +0x100
    void ClearFootprint_5C9E10(short player, short type, float x, float y, char force);
    void Shutdown_5CA1C0();                              // slot +0xCC
    char LoadGame_5CA230(int fd, int full);              // slot +0xE0
    void WriteStatus_5C88A0(void* f, int full);          // slot +0xB0
    void LoadEntry_5C8A00(short id, short flag, void* src); // slot +0x20
    void LoadMap_5C8A90(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9); // slot +0x28
    void LoadTree_5C8B30(char* name);                    // 0x5C8B30
    char Init_5C8B90(void* f);                           // slot +0x00
    void Load6C_5C8ED0(int a1, int a2);                  // slot +0x110
    void Save_5C9230(int fd);                            // slot +0xF8
    void LoadPlayer_5C9620(int fd, char type, short id); // slot +0x38
    void AddPlayer_5CA090(short id, char civ, char type, int a4, char* name); // slot +0x74
    char Load_5CED00(int a1, int a2);                    // slot +0x80
    char Load_5CEE60(int a1);                            // slot +0x7C
    void SaveExplore_5CF1F0(char* name);
    void Timeout_5CF5D0();                               // slot +0xD4
    int Score_5CF6E0(short id);                          // 0x5CF6E0
    class T5C8FF0Obj29C* Copy29C_5CF620(int id);
    int TeamLeader_5CF750(short id);
    void AutoTeams_5CF810();
    char InitGaia_5C9790();                              // slot +0x64
    char NewGame_5CA7E0(int a1, int a2);                 // slot +0xE8
    char Start_5CC840(int a1, int a2);                   // slot +0xEC
    void Load_5CEFB0(int fd, int a2, int ver);           // slot +0xAC
    void Save_5C92D0(int fd, int a2);                    // slot +0x70
    char Update_5CC990();                                // 0x5CC990 victory countdowns, then 0x5E68E0

    int zone_sent_2a4;                                   // +0x2A4 zone score sent (0x5CD6B0)
};
