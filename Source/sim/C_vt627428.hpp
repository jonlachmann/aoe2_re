// TRIBE_Building_Object — vtable class 0x627428 (skeleton: Source/skeleton/sim/
// C_vt627428_627428.h holds all slots and lifted methods).
// This TU carries the 10 byte-verified methods. The layout is partial: fields
// at +0x08/+0x24 are generic pointers because two methods address different
// subobjects there; each body casts to its own helper type.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "sim/C_vt627844.hpp"

#include "ui/T49AD80List.hpp"   // folded: AttachList627428, GarList52E420, List537610, S52AE20A, S531B00Node, T53ECA0Group, T583930Units

class S535EC0Sub {
public:
    char pad_00[PAD(0x16, 34)];
    short field_16;
    char pad_18[PAD(0x1fa - 0x18, 598)];
    short field_1fa;             // +0x1FA
};

class RGE_Action_Object;
class RGE_Static_Object;

// engine: TRIBE_Building_Object (type 80; 0x52F480 logs "TribeBuildingObj")
// vtable 0x627428 (was C_vt627428)
class TRIBE_Building_Object : public TRIBE_Combat_Object {
public:
    // Virtual slots this level introduces (Scripts/types/vslots.py --apply; docs/unit_vtable.md)
    virtual void Slot_37C();                                                     // +0x37C 627428 52DA70
    virtual void NotifyAttrs_380();                                                     // +0x380 627428 52DB00 (NotifyAttrs_52DB00: name clashes with a non-virtual body)
    virtual int Init_384(struct Master52D2E0*, class Owner531120*, float, float, float);      // +0x384 627428 52D2E0 (Init_52D2E0: name clashes with a non-virtual body)
    // +0x00..+0x1AB: TRIBE_Combat_Object and its bases.
    char pad_1AC[0x1B4 - 0x1AC];
    char facing_1B4;               // +0x1B4 (0x52F300)
    unsigned char f_1b5;  // +0x1B5 aka f1b5
    char f_1b6[2];  // +0x1B6 aka p1b6
    void* actions_1B8;              // +0x1B8 action list (0x52E380)
    class T406170* action_list_1bc;     // +0x1BC
    PTRINT field_1C0;                // +0x1C0
    TRIBE_Building_Object* host_1c4;        // +0x1C4 host building of an annex (saved as id + 1, resolved after load); footprint blocked
    int* table[4];                // +0x1C8
    char pad_1D8[0x1DC - 0x1D8];
    short* id_1DC;                // +0x1DC
    short carriedCap_1E0;              // +0x1E0 carried-list capacity
    short carriedCount_1E2;              // +0x1E2
    short carriedTotal_1E4;              // +0x1E4 carried total
    char field_1E6;               // +0x1E6
    char pad_1E7;
    class Acts531120* acts_1E8;   // +0x1E8
    unsigned char carriedChanges_1EC;      // +0x1EC carried-list change count
    char field_1ED;              // +0x1ED
    short field_1EE;              // +0x1EE
    int field_1F0;                // +0x1F0
    int field_1F4;                // +0x1F4
    int field_1F8;                // +0x1F8
    int rallySet_1FC;                // +0x1FC rally point set (0x532030)
    float rallyX_200;                   // +0x200 rally x
    float rallyY_204;                   // +0x204 rally y
    char pad_208[0x20C - 0x208];
    int rally_target_20C;                // +0x20C
    short f_210;  // +0x210 aka f210, w210
    char pad_212[0x2];
    PTRINT group_214;                // +0x214 group entry (0x52CF70)
    float build_218;              // +0x218
    char pad_21C;
    char field_21D;               // +0x21D
    char f_21e[2];  // +0x21E aka p21e
    int f_220;  // +0x220 aka f220
    int field_224[6];             // +0x224..+0x238 (0x52D170 clear)
    NPAD(23c, 4)
    int locked_23C;                // +0x23C
    int field_240;                // +0x240
    float field_244;              // +0x244 timer (0x531BF0 fld/fst, 0.5f store)
    char pending_terrain_248;               // +0x248
    unsigned char field_249;      // +0x249
    char pad_24A[0x24C - 0x24A];
    int field_24C;                // +0x24C
    char pad_250[0x251 - 0x250];
    unsigned char field_251;      // +0x251
    char pad_252[0x254 - 0x252];
    int field_254;                // +0x254 (cleared by 0x52DB60)

    int CanAffordRepair_536CA0();
    int GroupIdInv_537090(int a1);
    void AddRate_537290(float* acc, float v);
    void SubRate_5372E0(float* acc, float v);
    void M_52DA70();
    void Kill_52DB60();
    void Relink_52E380();
    int Neighbours_52F030(TRIBE_Building_Object** out);
    void Connect_52F210(int recurse);
    void Delete_52F300();
    short PercentDone_52F7A0();
    void M_531770();
    char FindSpot_532B80(class T532C10Proto* p, float x, float y, float dx, float dy, float* ox, float* oy);
    char SpotFree_532C10(class T532C10Proto* p, float x, float y, float* ox, float* oy);
    bool CanTakeMore_5353E0();
    void Garrison_535440(TRIBE_Building_Object* o, int a2);
    void Ungarrison_535480();
    void Base_434BC0();
    void Base_435A50(TRIBE_Building_Object* o, int a2);
    void DrawFrame_527A10(PTRINT a1, int a2, int a3);
    void DrawFrame2_527A90(PTRINT a1, int a2, int a3);
    int ConverterCount_52CB50();
    int IsLocked_52CB60();
    int Diff_531B00();
    int Get_531F00(int index);
    static bool __stdcall M_535E70(int id);
    char Check_535E90(int a2);
    unsigned char IsOther_535EC0();
    int AddConverter_537D50();
    int RemoveConverter_537D70();
    float GetSpeed_537D90();
    void ZeroHp_537DB0();
    void LeaveBuilding_5306F0(int a1, int a2);
    void UpdateFacet_530AC0();
    void DropCarried_530CA0(short type, short amt);
    void DropCarriedAt_530E00(int index);
    void UpdateGate_531BF0();
    void Scan_531D80(int* ids, int* count, int max, int* allied);
    short CarriedType_530F40(int a1);
    void DropFirstCarried_530FA0();
    void DrainCarried_531050();
    void Reset_52D170();
    void SetState_52DD40(unsigned char st);
    int Load_52D630(int fd, PTRINT a2);
    int Init_52D2E0(struct Master52D2E0* m, class Owner531120* o, float x, float y, float z);
    void Corpse_530770();
    void Cancel_52F320();
    float Cost_531F60(float x, float y, float a3, float a4);
    void StatusCheck_531120();
    void M_532C60(unsigned char v);
    char AddBuildProgress_52F5D0(float amt);
    bool LaunchProjectile_534940(RGE_Static_Object* target, PTRINT a2);
    bool LaunchProjectile_434FB0(RGE_Static_Object* target, PTRINT a2);
    bool sub_534C10(float x, float y, float f3, PTRINT a2, float fa, float fb, float dz, RGE_Static_Object* target);
    void Unfound_52F510();
    int ActionProgress_52F700(short* a, short* b, short* c, char* d, int e);
    int IsVisiblePlayer_531B50(int a1);
    void AddWorker_531F30(int a1, int a2, int a3);
    int M_531380(short* b, short* c);
    int ActionProgress_537B60(short* a, short* b, short* c, int d, int e);
    char MoveTo_537B30(PTRINT target, float x, float y, float z);
    void SetType_533A60(PTRINT a1);
    bool M_537770();
    void RestoreMaster_537C90();
    void Transform_537CD0(int a1);
    void SetGraphic_537710(PTRINT a1);
    void UpdatePileFacet_537150();
    int M_531740();
    void SetLocked_531BC0(int a1);
    char Research_530A20(int tech, int a2);
    void SetType_533A80(class M533A80* t);
    char Repair_536B20(float amount);
    char Repair_536BE0(float amount, class Own536B20* payer, int a3);
    char Repair_52DC20(float amount, class Own536B20* payer, int a3);  // slot +0x370
    char Guard_5377F0(void* target);
    char Alert_538150(unsigned char prio);
    void Resume_538200();
    void Attach_537510(class TRIBE_Building_Object* o);
    void Detach_537590(class TRIBE_Building_Object* o);
    void SetHp_5339E0(float a1, char a2);
    void AddHp_533A00(float a1, char a2);
    void MulHp_533A30(float a1, char a2);
    int GroupId_536FF0(int a1);
    bool M_537790(unsigned char id, void* a2);
    void Order_537880(void* a1, float a2, float a3, float a4, int a5, int a6);
    char HitTarget_534E10(TRIBE_Building_Object* a1, PTRINT a2, float a3, float a4, float a5, float a6);
    float TravelFactor_534700(TRIBE_Building_Object* a1);
    void Attack_534FB0(short* a, short* b);
    void PierceArmor_535020(short* a, short* b);
    void Delete_533FC0();
    float TravelFactor_531400(TRIBE_Building_Object* a1);
    void Attach_530360(TRIBE_Building_Object* a1);
    void Detach_5303E0(TRIBE_Building_Object* a1);
    void M_5306A0();
    int EjectUnit_530460(class RGE_Action_Object* u, float x, float y);
    char Heal_52DBA0(float a1);
    void M_52F840();
    void NotifyAttrs_52DB00();
    char Update_52E420();
    void SetHp_52EFF0(float v, char id);
    void Turn_52F850(int a1);
    void Retype_52F7F0(void* src);
    int Reveal_52EA20(void* p, char area, int a3, int a4);
    void Unreveal_52EA90(void* p, char area, int a3, int a4);
    void M_531550(char terrain);
    void M_531720();
    void Draw_5317D0(PTRINT a1, int a2, int a3, PTRINT a4);
    void Draw_531860(PTRINT a1, int a2, int a3, int a4);
    void Draw_5318E0(PTRINT a1, int a2, int a3);
    bool HasAction_531B20();
    void M_531960();
    int Setup_532FB0(PTRINT a1, PTRINT a2, int a3, int a4, int a5);
    int Init_434970(PTRINT a1, PTRINT a2, int a3, int a4, int a5);
    int Load_533170(int fd, PTRINT a2);  // TRIBE_Combat_Object load (0x532DE0)
    int Load_4349F0(int fd, PTRINT a2);  // 0x4349F0 RGE_Combat_Object load
    class T545050* Make_533510();
    void Save_533570(int fd);
    void Save_434B20(int fd);     // 0x434B20 RGE_Combat_Object save
    int OrderHunt_5354D0(int id, int a2);
    int OrderConvert_535660(int id, int a2);
    int OrderHeal_5357F0(int id, int a2);
    int OrderRepair_535980(int id, int a2);
    int OrderBuild_535B50(int id, int a2);
    int OrderTrade_535CE0(int id, int a2);
    int Task_537DE0(int id, int a2);

    float Sub_48E2D0();
    void AddCarried_530AD0(short type, short amt);
    void M_531470(char terrain);
    void M_537610();
    void M_537690();
    float GatherRate_5371A0();
    void LeaveBuilding_5370E0(int a1, int a2);
    int CopyMaster_537C50();
    float SetLocation_5308A0(float a1, float a2, float a3);
    int UseUnit_5382B0(int id, int a2);
    int CanUse_537330(class Owner531120* p, int type, int a3);
    void Repair_536CE0(TRIBE_Building_Object* t);
    void Work_536E80(TRIBE_Building_Object* t, unsigned char mode);
    int Scan_5362A0(TRIBE_Building_Object* from, int x, int y, float x0, float y0, float x1, float y1,
                    class Map531550* map, TRIBE_Building_Object* last, float* angle, int* count);
    int LineOfSight_536450(TRIBE_Building_Object* from);
    void M_5350A0();
    void MakeAI_535EE0();
    char Splash_536730(float x, float y, float z, PTRINT a4, TRIBE_Building_Object* skip, TRIBE_Building_Object* target);
    void SetState_533B00(unsigned char state);
    void Damage_533FF0(int a1, PTRINT a2, float a3, class Owner531120* a4, class RGE_Combat_Object* a5, int a6);  // TRIBE_Combat_Object slot +0x78
    int OrderAttack_538470(int a1, int a2);
    char Spawn_534770(float x, float y, float z, PTRINT a4);
    char Fire_435170(float x, float y, float z, PTRINT a4);
    void SetOwner_534580(class Owner531120* p);
    void SetOwner_52EDA0(class Owner531120* p);
    void Save_52EAF0(int fd);
    int AttackPoint_538560(float a1, float a2, float a3, float a4, int a5, int a6);
    void NotifyAI_537F70(int kind, RGE_Action_Object* target, float x, float y, float z);
    TRIBE_Building_Object* D_52CB70(int flags);   // 0x52CB70 scalar deleting dtor
    void SetType_52F020(PTRINT a1);
    char FindSpot_532030(class T532C10Proto* p, float* ox, float* oy);
    void Damage_52F8A0(int a1, PTRINT a2, float a3, class Owner531120* a4, class RGE_Combat_Object* a5, int a6);  // slot +0x78
    void SetGraphic_532CC0(PTRINT a1);
};
