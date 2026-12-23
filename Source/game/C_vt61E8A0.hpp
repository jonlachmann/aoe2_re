// RGE_Command — vtable class 0x61E8A0. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the fields (and vtable slots) present are the ones those views used, placed at
// their offsets; the rest of the layout and the base class are not modelled yet.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class TCmdComm;   // game/C_vt61E8A0.cpp
class RGE_Game_World;   // game/C_vt61E8A0.cpp
struct TCmd02;   // game/C_vt61E8A0.cpp
struct TCmdObj;   // game/C_vt61E8A0.cpp
struct TCmdOrder;   // game/C_vt61E8A0.cpp
struct TCmdPlayerSet;   // game/C_vt61E8A0.cpp
struct TCmdPoint;   // game/C_vt61E8A0.cpp

struct TCmdBatchEntry {           // 0x28 bytes, queued unit order
    unsigned char kind_00;        // +0x00
    unsigned char count_01;       // +0x01 units in the order
    unsigned char b02;            // +0x02 submit flag
    unsigned char b03;            // +0x03
    int unit_04;                  // +0x04
    short w08;                    // +0x08
    unsigned char b0a;            // +0x0A
    char pad_0b;
    int i0c;                      // +0x0C
    unsigned char b10;            // +0x10
    char pad_11[3];
    float f14;                    // +0x14
    float f18;                    // +0x18
    float f1c;                    // +0x1C
    float f20;                    // +0x20
    unsigned char b24;            // +0x24
    unsigned char b25;            // +0x25
    char pad_26[2];
};
// engine: the RGE command handler (world +0x68): DoCommand_43A750 dispatches the
// command byte with the AoK recorded-game numbering (0x00 order, 0x01 stop, 0x03 move,
// 0x0B resign, 0x10 waypoint, 0x12 stance, 0x13 guard, 0x14 follow, 0x15 patrol,
// 0x17 formation, 0x1B save); the SendXxx methods build those packets.
// vtable 0x61E8A0 (was C_vt61E8A0)
class RGE_Command {
public:
    virtual void V_00();
    virtual void V_04();
    virtual void V_08();
    virtual void Handle_0C(PTRINT cmd);  // 0x43A750
    RGE_Game_World* world_04;          // +0x04
    unsigned char* last_08;       // +0x08 last command sent
    int last_size_0c;             // +0x0C
    int last_time_10;             // +0x10
    int target_14;                // +0x14 last targeted object id
    int target_18;                // +0x18 its secondary id
    unsigned long time_1c;        // +0x1C last re-target time
    unsigned long time_20;        // +0x20 last target time
    unsigned long time_24;        // +0x24 last repeated-order re-target time
    short w_28;                   // +0x28 (saved, 2 bytes)
    char pad_2a[2];
    int i_2c;                     // +0x2C (saved; read from version 11.39)
    int a_30[40];                 // +0x30
    unsigned char b_d0[9];        // +0xD0 per player
    char pad_d9[3];
    int a_dc[9][40];              // +0xDC per player
    TCmdBatchEntry batch_67c[(0x25bc - 0x67c) / 0x28]; // +0x67C
    int batch_count_25bc;         // +0x25BC
    TCmdComm* comm_25c0;          // +0x25C0

    bool Same_43D310(unsigned char* cmd);
    bool Same_43D3B0(unsigned char* cmd);
    bool Same_43D400(unsigned char* cmd);
    bool IsRepeat_43D450(unsigned char* cmd, int size);
    int Submit_43D4A0(unsigned char* cmd, int size, int flag);
    void Flush_43DAD0();
    void* Get_43A700(int id);
    void Target_43E480(int id, int id2, float x, float y);
    void Target_43E710(int* ids, int count, int a3, float x, float y);
    void Exec_43BDF0(TCmdBatchEntry* cmd);
    void Group_43B200(TCmd02* cmd);
    void DoMove_43B4A0(struct TCmd03* cmd);
    void Poll_43A720();
    void DoStop_43B150(unsigned char* cmd);
    void DoAddAttribute_43BCA0(unsigned char* cmd);
    void Cmd_43BF40(struct TCmdOrder* cmd);
    void Cmd_43C410(unsigned char* cmd);
    void DoResign_43C050(unsigned char* cmd);
    int Remember_43A580(TCmdObj** units, short n, unsigned char* count);
    void SendOrder_43D500(TCmdObj** units, short n, TCmdObj* target, int a4, int a5);
    void SendMove_43D830(TCmdObj** units, short n, TCmdObj* target, int a4, int a5);
    void SendWaypoint_43DCF0(TCmdObj** units, short n, unsigned char a3, unsigned char a4);
    void Cmd_43C160(unsigned char* cmd);
    int* Ids_43A660(unsigned char p, unsigned char* count, unsigned char* base, int off);
    void DoStance_43C6E0(unsigned char* cmd);
    void DoGuard_43C7E0(unsigned char* cmd);
    void DoFollow_43C8C0(unsigned char* cmd);
    void Cmd_43CE30(struct TCmdPoint* cmd);
    void DoFormation_43CEC0(unsigned char* cmd);
    void Save_43A450(int fd);
    void Load_43A4E0(int fd);
    void Cmd02_43D7B0(int flag, int* ids, int count, int a4, int a5, float a6, float a7);
    void Cmd_43D180(unsigned char* cmd);
    void Cmd_43D1C0(unsigned char* cmd);
    void Cmd_43D1F0(unsigned char* cmd);
    void Cmd_43D210(struct TCmdPlayerSet* cmd);
    void Cmd_43D2A0(unsigned char* cmd);
    void Cmd_43D2D0(unsigned char* cmd);
    void SendStop_43D620(TCmdObj** units, short n);
    void Send02_43D6D0(TCmdObj** units, short n, TCmdObj* target, float a4, float a5);
    void Send04_43D950(short a1, short a2, int a3, int a4, int a5);
    void SendAddAttribute_43D9A0(int a1, unsigned char a2, int a3);
    void Send07_43D9E0(int a1, unsigned char a2, unsigned char a3, float a4);
    void Cmd_43BC60(unsigned char* cmd);
    void Cmd_43BD10(unsigned char* cmd);
    void SendResign_43DC40(int a1, unsigned char a2, unsigned char a3);
    void Send0C_43DC80(int a1, int a2, unsigned char* pts, int n);
    void Send1F_43DDF0(int* ids, short n, short m, unsigned char* a, unsigned char* b, int flag);
    void SendStance_43DEC0(TCmdObj** units, short n, unsigned char a3);
    void SendGuard_43DF60(TCmdObj** units, short n, TCmdObj* target);
    void SendFollow_43E010(TCmdObj** units, short n, TCmdObj* target);
    void SendPatrol_43E0C0(TCmdObj** units, short n, unsigned char k, int* a, int* b);
    void Send16_43E1A0(TCmdObj** units, short n, int a3, int a4);
    void SendFormation_43E240(TCmdObj** units, short n, unsigned char a3, int a4);
    void Send18_43E2E0(unsigned char a1, int a2);
    void Send19_43E320(unsigned char a1, int a2, int a3);
    void Send1A_43E360(unsigned char a1, int a2);
    void Send1C_43E3A0(unsigned char a1, int a2, int a3, int a4, int a5, int a6,
                       unsigned char a7);
    void Send1D_43E400(unsigned char a1, int a2);
    void Send1E_43E440(unsigned char a1, int a2, int a3);
    void Queue_43DA20(unsigned char flag, unsigned char a2, int unit, int a4, int a5,
                      unsigned char a6, float f14, float f18, float f1c, float f20,
                      unsigned char a11, unsigned char a12, unsigned char a13);
    RGE_Command* D_43A3D0(int flags);   // 0x43A3D0 scalar deleting dtor (slot 0)
    RGE_Command* Init_43A380(RGE_Game_World* world, TCmdComm* comm); // 0x43A380 ctor body
    void Dtor_43A3F0();                // 0x43A3F0 dtor body
    PTRINT Init_43A420();                 // 0x43A420 clear +0x28/+0x2C/+0xD0
    void ResetBatch_43A440();          // 0x43A440 batch_count_25bc = 0
    void DoCommand_43A750(unsigned char* cmd);  // 0x43A750 (slot +0x0C)
    void DoOrder_43AB50(unsigned char* cmd);    // 0x43AB50
    void DoWaypoint_43C1A0(unsigned char* cmd);     // 0x43C1A0
    void DoPatrol_43C9B0(unsigned char* cmd);     // 0x43C9B0
};
