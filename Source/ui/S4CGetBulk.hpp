// S4CGetBulk — the object reached as `[world+0x41C]+0x6C` (also game->field_24):
// two owned strings at +0x1050/+0x1054 and four inline path buffers at
// +0x156c/+0x164c/+0x172c/+0x180c (proven by the 4CE680..4CE6D0 getters).
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class T4CFB70Obj {                // record object: slot 0 deleting dtor, slot 2 save
public:
    virtual void Delete(int flags);
    virtual void v04();
    virtual void Save(int fd);
};
struct S4CFB70Rec {
    int id_00;
    T4CFB70Obj* obj_04;
    char name_08[0x104];
};

// The scenario information list ("scenario.inf", game +0x20): file name and header records.
class S4CFAC0 {
public:
    char name_00[0x104];          // +0x00
    int field_104;                // +0x104 count
    S4CFB70Rec* recs_108;         // +0x108 0x10C-byte records (0x4CFB00/0x4CFB70)
    void Close_4CFB00();
    void Save_4CFB70();
    char* M_4CFAC0(char* a1);
};

class S4CGetBulk {
public:
    void* vtbl_00;
#include "ui/rge_scenario_fields.inc"

    void SetName_4CE380(char* s);
    void SetName156c_4CE3C0(char* s);
    void SetName164c_4CE400(char* s);
    void SetName172c_4CE440(char* s);
    void SetName180c_4CE480(char* s);
    void SetFile_4CE4E0(int index, char* s, int strip_ext);
    void SetRow_4CE5B0(int index, char* s);
    void SetRowId_4CE5F0(int index, int id);
    char* AiFile_4CE6E0(int index, int build_list);
    char* CityFile_4CE8D0(int index, int build_list);
    char* RulesFile_4CEAF0(int index, int build_list);
    int Type_4CECF0(int player);
    void SetStr_4CF740(char* s, int which);
    void SetStrId_4CF870(int id, int which);
    char* GetStr_4CFA00(int which);
    int GetStrId_4CFA60(int which);
    PTRINT Get_4CE680();
    PTRINT Get_4CE690();
    char* Get_4CE6A0();
    char* Get_4CE6B0();
    char* Get_4CE6C0();
    char* Get_4CE6D0();
    void M_4CF700(char* s);
    void Set_4CE550(int index, int value);
    void Set_4CE570(int index, int value);
    char Get_4CEAE0(int index);
    char Get_4CF6F0();
    void Set_4CE4C0(int index, unsigned char v);
};

// 0x4CE590 indexed setter (body in ui/S4CGetBulk.cpp).
class S4CE590 {
public:
    void* vtbl_00;
#include "ui/rge_scenario_fields.inc"
    void Set_4CE590(int index, int value);
};
