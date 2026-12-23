// RGE_Combat_Object — vtable class 0x61E328 (skeleton: Source/skeleton/game/
// C_vt61E328_61E328.h holds all slots and lifted methods).
// This TU carries the 8 byte-verified methods. Only the virtual slot used by
// 0x436B20 (+0x40) is declared; fields start after the vptr.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

struct S436B20Sub {
public:
    char pad_00[PAD(0x18, 40)];
    PTRINT field_18;
};

class TRIBE_Master_Combat_Object;
// vtable 0x61E328 (was C_vt61E328)
class RGE_Combat_Object {
public:
    virtual void Del_000();
    virtual void Reinit_004();
    virtual void Destroy_08();
    virtual void Draw_00C();
    virtual void DrawShadow_010();
    virtual void DrawObj_014();
    virtual void DrawPost_18();
    virtual void DrawPre_1C();
    virtual void DrawBox_020();
    virtual void Update_24();
    virtual void UpdateDamage_028();
    virtual void Relink_02C();
    virtual void Save_030();
    virtual void Unplace_034();
    virtual void SetLocation_38();
    virtual void SetZ_3C();
    virtual void SetGraphic_040(PTRINT v);
    virtual void SpriteGraphic_044();
    virtual void RemoveSprite_048();
    virtual void SetOwner_4c(class RGE_Player* p); // +0x4C
    virtual void SetHp_050();
    virtual void AddHp_054();
    virtual void MulHp_058();
    virtual void SetType_05C(PTRINT a);     // +0x5C
    virtual void Retype_060();
    virtual void SetState_64();
    virtual void NotifyVis_068();
    virtual void TrackVis_06C();
    virtual void Kill_070();
    virtual void ZeroHp_074();
    virtual void Damage_078(int a1, PTRINT a2, float a3, void* a4, PTRINT a5, int a6); // +0x78
    virtual float Sum_07C(int a1, PTRINT a2, float a3, void* a4, RGE_Combat_Object* a5); // +0x7C
    virtual void Turn_80();
    virtual void IsReloaded_084();
    virtual void SetHeldAttribute_088();
    virtual void SetAttr_8C();
    virtual void OrderHeal_090();
    virtual void Heal_094();
    virtual void CanAffordRepair_098();
    virtual void LeaveBuilding_09C();
    virtual void OrderTask_0A0();
    virtual void TaskType_0A4();
    virtual void MoveTo_0A8();
    virtual void OrderTaskMode1_0AC();
    virtual void StopActions_0B0();
    virtual void slot_045();
    virtual void slot_046();
    virtual void slot_047();
    virtual void SetAngle_0C0();
    virtual void Corpse_C4();
    virtual void TaskMaster_0C8();
    virtual void AddWorker_0CC();
    virtual void Dec_0D0();
    virtual void slot_053();
    virtual void ActionTarget_0D8();
    virtual void CanAttach_DC();
    virtual void Attach_E0();
    virtual void Ungarrison_0E4();
    virtual void Attach_E8();
    virtual void Detach_0EC();
    virtual void Explore_0F0();
    virtual void Unexplore_0F4();
    virtual void Spans_0F8();
    virtual void GetVisibility_0FC();
    virtual void slot_064();
    virtual void slot_065();
    virtual void slot_066();
    virtual float TravelFactor_10C(RGE_Combat_Object* a1); // +0x10C
    virtual void slot_068();
    virtual void Angle_114();
    virtual void GetSpeed_118();
    virtual void GetReloadTime_11C();
    virtual void slot_072();
    virtual void Sum_124();
    virtual float Get_128();  // +0x128
    virtual float Get_12C();  // +0x12C
    virtual void CanStand_130();
    virtual void CanStand_134();
    virtual void TargetId_138();
    virtual void TargetX_13C();
    virtual void TargetY_140();
    virtual void TargetZ_144();
    virtual void slot_082();
    virtual void slot_083();
    virtual void ActionState_150();
    virtual void slot_085();
    virtual void slot_086();
    virtual void IsOther_15C();
    virtual void GetSearchRadius_160();
    virtual void IsIdle_164();
    virtual void Log_168();
    virtual void __cdecl Log_16C(char* text);   // +0x16C (0x4378C0 empty `ret`: cdecl)
    virtual void Notify_170(int a, int b, int c, int d, int e, int f); // +0x170
    virtual void MoveTo_174();
    virtual void UseUnit_178();
    virtual void AttackPoint_17C();
    virtual void Attack_180(PTRINT a, float f, int b);
    virtual void OrderAttack_184();
    virtual void slot_098();
    virtual void OrderHunt_18C();
    virtual void OrderGather_190();
    virtual void OrderConvert_194();
    virtual void OrderRepair_198();
    virtual void OrderBuild_19C();
    virtual void OrderTrade_1A0();
    virtual void OrderExplore_1A4();
    virtual void OrderEnter_1A8();
    virtual void OrderTransportTo_1AC();
    virtual void OrderUnloadAt_1B0();
    virtual void ClearOrders_1B4();
    virtual void SetIdleGraphic_1B8();
    virtual void Path_1BC();
    virtual void Path_1C0();
    virtual void Path_1C4();
    virtual void Path_1C8();
    virtual void Path_1CC();
    virtual void Line_1D0();
    virtual void slot_117();
    virtual void slot_118();
    virtual void Line_1DC();
    virtual void HasAction_1E0();
    virtual void ActionType_1E4();
    virtual void Waypoint_1E8();
    virtual void AddWaypoint_1EC();
    virtual void ResetWaypoints_1F0();
    virtual void ClearWaypoints_1F4();
    virtual void WaypointCount_1F8();
    virtual void CopyPath_1FC();
    virtual void PathDist_200();
    virtual void PathDist_204();
    virtual void PathTo_208();
    virtual void ActionKey_20C();
    virtual void PathTime_210();
    virtual void slot_133();
    virtual void AttachedCount_218();
    virtual void slot_135();
    virtual void slot_136();
    virtual void slot_137();
    virtual void Cost_228();
    virtual void Load_22C();
    virtual void Init_230();
    virtual void Make_234();
    virtual void NewSprite_238();
    virtual void Position_23C();
    virtual void GetPath_240();
    virtual void CurActionType_244();
    virtual void HasActionType_248();
    virtual void slot_147();
    virtual void SetPath_250();
    virtual void SetPending_254();
    virtual void Halt_258();
    virtual void Face_25C();
    virtual void PathPos_260();
    virtual void SetPathPos_264();
    virtual void PathVel_268();
    virtual void SetPathVel_26C();
    virtual void PathZ_270();
    virtual void SetPathZ_274();
    virtual void PathSpeed_278();
    virtual void SetSpeed_27C();
    virtual void Advance_280();
    virtual void SetPos_284();
    virtual void Rotate_288();
    virtual void Moving_28C();
    virtual void Stop_290();
    virtual void Range_294();
    virtual void MoveTime_298();
    virtual void SetWait_29C();
    virtual void slot_168();
    virtual void Follow_2A4();
    virtual void slot_170();
    virtual void Dir_2AC();
    virtual void TurnAngle_2B0();
    virtual void Classify_2B4();
    virtual void Speed_2B8();
    virtual void UpdateSpeed_2BC();
    virtual void Project_2C0();
    virtual void PathFlag_2C4();
    virtual void Forward_2C8();
    virtual void UseCC_2CC();
    virtual void UseC8_2D0();
    virtual void slot_181();
    virtual void slot_182();
    virtual void slot_183();
    virtual void IsVisiblePlayer_2E0();
    virtual void slot_185();
    virtual void Init_2E8();
    virtual void slot_187();
    virtual void Turn_2F0();
    virtual void SyncFacing_2F4();
    virtual void Clear_2F8();
    virtual void Line_2FC();
    virtual void Init_300();
    virtual void SetPath_304();
    virtual void Order_308();
    virtual void Attach_30C();
    virtual void AttachById_310();
    virtual void PrependAction_314();
    virtual void SetAction_318(void* task); // +0x318
    virtual void AppendAction_31C();
    virtual PTRINT MakeTask_320(RGE_Combat_Object* t, float x, float y, float z, int a5); // +0x320
    virtual void NotifyAI_324();
    virtual void Init_328();
    virtual void Make_32C();
    virtual void Area_330(float a1, float a2, float a3, PTRINT a4, PTRINT a5, RGE_Combat_Object* a6); // +0x330

    int id_04;                 // +0x04, object id
    TRIBE_Master_Combat_Object* master_08;               // +0x08, generic pointer to a subobject (TRIBE_Master_Combat_Object)
    class RGE_Player* owner_0c; // +0x0C
    PTRINT sprite_10;                 // +0x10
    char pad_14[PAD(0x1c - 0x14, 16)];
    PTRINT tile_1c;                 // +0x1C
    void* inside_obj_20;               // +0x20
    char pad_24[PAD(0x30 - 0x24, 16)];
    float hp_30;                  // +0x30 hit points (0x4355E0)
    char pad_34[0x38 - 0x34];
    float world_x_38;                   // +0x38
    float world_y_3c;                   // +0x3C
    float world_z_40;               // +0x40 z (x87 in 0x48D400/0x529DB0; unit world_z_40)
    char pad_44[0x48 - 0x44];
    unsigned char object_state_48;       // +0x48
    char pad_49[0x4e - 0x49];
    unsigned char type_4e;       // +0x4E
    char pad_4f[PAD(0x6c - 0x4f, 49)];
    class T435AD0Obj6c* ai_6c; // +0x6C
    char pad_70_2[PAD(0x48, 76)];
    float angle_B8;  // +0xB8
    char pad_BC[PAD(0x60, 120)];
    int f_11c;  // +0x11C
    char pad_120[PAD(0x10, 20)];
    class T4060A0Queue* actions_130; // +0x130
    char pad_134[0x138 - 0x134];
    struct S436D50Spr* sprites_138[9]; // +0x138 attached sprites
    unsigned int vis_15c;         // +0x15C, visibility bit mask
    unsigned char radius_160;     // +0x160
    unsigned char field_161;      // +0x161
    char pad_162[0x164 - 0x162];
    int field_164;                // +0x164
    float reload_timer_168;              // +0x168
    unsigned char field_16c;      // +0x16C
    unsigned char field_16d;      // +0x16D
    unsigned char field_16e;      // +0x16E
    unsigned char field_16f;      // +0x16F
    char pad_170[0x178 - 0x170];
    int field_178;                // +0x178 credited id for kind-0x3C attackers (0x4355E0)
    char pad_17c[PAD(0x1c4 - 0x17c, 96)];
    RGE_Combat_Object* inner_1C4;        // +0x1C4

    void Damage_4355E0(int a1, PTRINT a2, float a3, void* a4, RGE_Combat_Object* a5, int a6); // 0x4355E0 (slot +0x78)
    float Armor_4356F0(int n, struct TMasterAttack* atk, float mult, PTRINT a4, PTRINT a5);    // 0x4356F0
    void OrderAttack_436220(int a, int b);
    int Init_407E80(PTRINT a1, PTRINT a2, int a3, int a4, int a5);
    int Init_434970(PTRINT a1, PTRINT a2, int a3, int a4, int a5);
    void Init_434900(PTRINT a1, PTRINT a2, float a3, float a4, float a5); // 0x434900
    int Init_407E50(PTRINT a1, PTRINT a2, float a3, float a4, float a5);
    void Save_434B20(int fd);     // 0x434B20
    int Load_4349F0(int fd, PTRINT a2); // 0x4349F0
    int Load_407ED0(int fd, PTRINT a2);
    int Attack_436240(PTRINT id, float a2, int a3); // 0x436240 attack
    int MoveTo_4360A0(float x, float y, float z, int a4); // 0x4360A0 move
    int OrderEnter_4367C0(int id, int a2); // 0x4367C0
    int OrderGather_436500(int id, int a2); // 0x436500
    int UseUnit_435EB0(int id, int a2); // 0x435EB0
    void Save_407FD0(PTRINT fd);
    void Attack_435840(short* a, short* b); // 0x435840
    void Armor_435900(short* a, short* b);  // 0x435900
    void StopActions_4088A0();
    void StopActions_434BC0();
    void SetType_408010(PTRINT a);
    void Retype_408990(RGE_Combat_Object* a1);
    void M_52AE50(PTRINT a1, int a2);
    void SetType_434BF0(PTRINT a);
    bool Area_434CB0(float x, float y, float z, PTRINT a4, RGE_Combat_Object* skip, RGE_Combat_Object* a6); // 0x434CB0 area damage
    bool HitTarget_4354E0(RGE_Combat_Object* target, PTRINT a2, float a3, float a4, float a5, float a6);
    void Retype_435DF0(RGE_Combat_Object* a1);
    void Attach_435A50(PTRINT a1, int a2);
    float M_436BA0(RGE_Combat_Object* target);
    int TargetId_436C70();
    float TargetY_436CF0();
    float TargetZ_436D20();
    void M_41A410(RGE_Combat_Object* o);
    void M_435A10(RGE_Combat_Object* o);
    void Notify_435E30(int a1, int a2, int a3, int a4, int a5, int a6);
    int AttackPoint_436370(float a1, float a2, float a3, float a4, int a5, int a6);
    int OrderExplore_436690(int a1, int a2, int a3);
    int OrderUnloadAt_436900(float x, float y, float c, int d);
    int OrderTransportTo_4369F0(int a1, float x, float y, float c);
    int ClearOrders_436AF0();
    float Sum_436B50();
    float Dist_52B460(PTRINT a);
    int InRange_436BE0(PTRINT a, int* out);
    float TargetX_436CC0();
    void SetLocation_48CF00(float a, float b, float c);
    void SetLocation_436D50(float a, float b, float c);
    char GetVisibility_436DD0(class T436DD0Player* p);
    float TravelFactor_434BE0(int unused);
    unsigned char IsReloaded_435810();
    void Range_4359B0(int* a, int* b);
    void Reload_4359E0(int* a, int* b);
    unsigned char M_4088C0();
    unsigned char Update_435AD0();
    int SetIdleGraphic_436B20();
    float GetReloadTime_436B40();
    float GetMaxRange_436C50();
    float GetMinRange_436C60();
    RGE_Combat_Object* D_4347D0(int flags);   // 0x4347D0 scalar deleting dtor
    void ResetReload_435830();
};
