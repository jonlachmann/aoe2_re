// RGE_Static_Object — vtable class 0x627094 (skeleton: Source/skeleton/sim/
// C_vt627094_627094.h holds all slots and lifted methods). The static world
// object, root of the unit chain: size 0xA4 (ctor 0x526890, `new` 0xA4 at
// 0x47927B); +0x08 master (unit type), +0x0c owning player, +0x10 graphic,
// +0x18 sprite, +0x48 state byte (virtual slot +0x64 sets it).
// Derived: RGE_Action_Object (action unit, via 0x61DA40/0x621A28), TRIBE_Combat_Object,
// TRIBE_Building_Object. The 186 virtual slots carry one dispatch name each: where a
// derived unit body overrides the slot and is called through RGE_Action_Object*, the
// slot uses the unit's name (e.g. SetLocation_48CF00, Get_48E2D0); this class's
// own bodies for those slots are non-virtual address-named methods
// (SetLocation_529E50, Kill_52A990, ...). Field spellings used by derived
// bodies are kept as anonymous-union aliases at the same offset.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

class RGE_Static_Object;
class RGE_Action_Object;
class Vector3;
struct Point3i;
struct T48CF00Tile;
class T61CE24AI;

class T51FF10 {
public:
    void Play_51FF10(int a, int b, int c, int d, int e);
};

struct T627094Tile {
    char pad_00[4];
    unsigned char field_04;       // +0x04 shape type
    char pad_05;
    unsigned char field_06;       // +0x06 elevation
    char pad_07[0x0f - 7];
    unsigned char field_0f;       // +0x0f
    char pad_10[PAD(0x1c - 0x10, 24)];
};

struct T627094Map {
    char pad_00[PAD(8, 16)];
    int field_08;                 // +0x08 width
    int field_0c;                 // +0x0c height
    char pad_10[PAD(0x8e8c - 0x10, 36864)];
    T627094Tile** field_8e8c;     // +0x8e8c rows
    char pad_8e90[0x8e98 - 0x8e90];
    float field_8e98;             // +0x8e98
    float field_8e9c;             // +0x8e9c
    char pad_8ea0[0x8eb2 - 0x8ea0];
    short field_8eb2;             // +0x8eb2
    short field_8eb4;             // +0x8eb4
    char pad_8eb6[PAD(0x8eec - 0x8eb6, 90)];
    class T627094Sounds* field_8eec; // +0x8eec
    void ToScreen_482270(short* sx, short* sy, float x, float y, float z, short a, short b);
    void Fill_47C740(PTRINT x0, PTRINT y0, PTRINT x1, PTRINT y1, int a);
};

class RGE_Player;
#include "engine-late/C_vt62D238.hpp"   // folded: TB5World, T627094Proto

struct T627094DamageGfx {
    PTRINT field_00;              // +0x00 graphic
    unsigned char field_04;       // +0x04 hp percent
    unsigned char field_05;       // +0x05 apply mode
    char pad_06[2];
};

// engine: RGE_Master_Static_Object (the +0x08 master; +0x10 id indexes the owner's +0x74 master table)
#include "ui/C_vt621200.hpp"   // folded: T627094Unit, TObType

#include "sim/C_cluster_525610.hpp"   // folded: T627094Target

class T627094Sprite {
public:
    virtual void s00();
    virtual short Frame_04(PTRINT g);                                               // +0x04 (0x52AE00)
    virtual void s02();
    virtual void Draw(short a, short b, short c, short d, short e, PTRINT f, PTRINT g); // +0x0c
    virtual void Draw10(short f, short x, short y, class RGE_Color_Table* c, PTRINT a1);         // +0x10
    virtual void Draw14(short f, short x, short y, class RGE_Color_Table* c, PTRINT a1, int a4); // +0x14
    virtual void s06();
    virtual void Set_1C(PTRINT g, int v);                                           // +0x1c (0x52ADE0)
    virtual void SetFacing(short facing, int x, int y);                          // +0x20
    T627094Sprite(RGE_Static_Object* o); // 0x41A420
    void Clear_41A690();
    void Load_41A480(int fd, class RGE_Sprite** sprites); // 0x41A480
    void Add_41A760(PTRINT g, int a, int b, int c, short d);
    void Remove_41A820(PTRINT g);
    void* list_04;                               // +0x04
    void* owner_08;                              // +0x08
};
struct T627094Hit { char pad_00[4]; int field_04; };
#include "game/C_vt61E15C.hpp"   // folded: T627094Color

class T627094Vis {
public:
    int Explore_5DDD40(int x, int y, int r, int d, int me, int id, void* p);
    int ExploreRect_5DE120(int x0, int y0, int x1, int y1, int me, int id, void* p);
    void* Spans_5DDD00(int r, int square);                    // 0x5DDD00 span table
    void Unexplore_5DE000(int x, int y, int r, int d, int me, int id, void* p);
    void UnexploreRect_5DE320(int x0, int y0, int x1, int y1, int me, int id, void* p);
};

class RGE_Static_Object;
class T627094ObjList { public: void Add_49A260(RGE_Static_Object* o); };
#include "ui/C_vt622368.hpp"   // folded: T627094Owner
class T627094Gfx;                // master view (sim/C_vt627094.cpp)
class T627094Cells;
class T627094Notify;

// engine: RGE_Static_Object ("stat_obj::draw_frame_3d_square_*" asserts in 0x5283B0/0x528570; save 0x529B90 field order)
// vtable 0x627094 (was C_vt627094)
class RGE_Static_Object {
public:
    virtual void Del(int flags);                                               // +0x000 0x526900 (unit 0x407D30)
    virtual void Reinit_407E50(PTRINT a1, PTRINT a2, float a3, float a4, float a5);             // +0x004 0x526B00 (unit 0x407E50)
    virtual void Destroy_526CA0();                                             // +0x008 0x526CA0 (unit 0x407E30)
    virtual void Draw_0C(int, short, short, int);                                // +0x00C 627094 5276E0 627428 5317D0
    virtual void DrawShadow_10(int, short, short, int);                          // +0x010 627094 5278A0 627428 531860
    virtual void DrawObj_14(int, short, short);                                  // +0x014 627094 527940 627428 5318E0
    virtual void DrawPost_18(PTRINT a1, short x, short y);                        // +0x018 0x527A10
    virtual void DrawPre_1C(PTRINT a1, short x, short y);                         // +0x01C 0x527A90
    virtual void DrawBox_20(PTRINT, short, short);                                  // +0x020 627094 5294D0
    virtual unsigned char Update_4088C0();                                     // +0x024 0x529640 (unit 0x4088C0)
    virtual void UpdateDamage_28();                                                        // +0x028 0x529870
    virtual void Relink_407FB0();                                                   // +0x02C 0x529AF0 (unit 0x407FB0)
    virtual void Save_407FD0(void* a1);                                           // +0x030 0x529B90 (unit 0x407FD0)
    virtual void Unplace_34();                                                   // +0x034 0x529DB0
    virtual float SetLocation_48CF00(float x, float y, float z);               // +0x038 0x529E50 (unit 0x48CF00)
    virtual float SetZ_52A340(float z);                                        // +0x03C 0x52A340 (unit 0x48D400)
    virtual void SetGraphic_52A380(PTRINT g);                                     // +0x040 0x52A380 (unit 0x48CAE0)
    virtual void SpriteGraphic_44(int, int);                                     // +0x044 627094 52A410
    virtual void RemoveSprite_52A440(PTRINT v);                                              // +0x048 0x52A440
    virtual void ChangeOwner_408960(RGE_Player* a1);                                             // +0x04C 0x52A460 (unit 0x408960)
    virtual void SetHp_50(float, unsigned char);                                 // +0x050 627094 52A5A0 627844 5339E0 627428 52EFF0
    virtual void AddHp_54(float, unsigned char);                                 // +0x054 627094 52A680 627844 533A00
    virtual void MulHp_58(float, unsigned char);                                 // +0x058 627094 52A710 627844 533A30
    virtual void SetType_408010(RGE_Master_Static_Object* a1);                                             // +0x05C 0x52A7A0 (unit 0x408010)
    virtual void Retype_408990(PTRINT a1);                                             // +0x060 0x52A8B0 (unit 0x408990)
    virtual void SetState_52AC50(unsigned char s);                             // +0x064 0x52AC50
    virtual void NotifyVis_68();                                                        // +0x068 0x52AA10
    virtual void TrackVis_6C();                                                        // +0x06C 0x52AB60
    virtual void Kill_408030();                                                   // +0x070 0x52A990 (unit 0x408030)
    virtual void ZeroHp_74();                                                   // +0x074 0x52A9E0
    virtual void Damage_78(int, struct T52B2C0Pair*, float, PTRINT, PTRINT, int);             // +0x078 627094 52B220 61E328 4355E0 627844 533FF0 627428 52F8A0
    virtual float Sum_7C(int n, struct T52B2C0Pair* p, float scale, PTRINT a4, PTRINT a5); // +0x07C 0x52B2C0
    virtual void Turn_48E940(int steps);                                       // +0x080 0x52B300 (unit 0x48E940)
    virtual bool IsReloaded_407B30();                                                   // +0x084 0x407B30
    virtual void SetHeldAttribute_52B330(short a, float b);                          // +0x088 0x52B330
    virtual void SetAttr_52B350(float v, char add, char clamp);                // +0x08C 0x52B350
    virtual int OrderHeal_090(PTRINT, int);                                              // +0x090 627844 5357F0 (Task_5357F0: name clashes with a non-virtual body)
    virtual char Heal_94(float);                                                 // +0x094 627094 52B3A0 627844 536B20 627428 52DBA0
    virtual int CanAffordRepair_407B40();                                                    // +0x098 0x407B40
    virtual void LeaveBuilding_09C(int, int);                                             // +0x09C 627094 408050 627844 5370E0 627428 5306F0 (LeaveBuilding_5370E0: name clashes with a non-virtual body)
    virtual void OrderTask_408060(void* a1, float a2, float a3, float a4);             // +0x0A0 0x41A030 (unit 0x408060)
    virtual int TaskType_4080A0(void* a1, float a2, float a3, float a4, float* a5);   // +0x0A4 0x41A040 (unit 0x4080A0)
    virtual char MoveTo_408200(RGE_Action_Object* target, float x, float y, float z);      // +0x0A8 0x41A050 (unit 0x408200)
    virtual void OrderTaskMode1_408330(void* a1, float a2, float a3, float a4);             // +0x0AC 0x41A030 (unit 0x408330)
    virtual void StopActions_4088A0();                                                   // +0x0B0 0x4237A0 (unit 0x4088A0)
    virtual void M_408650(PTRINT unused);                                         // +0x0B4 0x407C50 (unit 0x408650)
    virtual void Wrap_408660();                                                // +0x0B8 0x4237A0 (unit 0x408660)
    virtual void Wrap_408670();                                                // +0x0BC 0x4237A0 (unit 0x408670)
    virtual void SetAngle_48D470(float a);                                            // +0x0C0 0x408650 (unit 0x48D470)
    virtual PTRINT Corpse_529AB0();                                               // +0x0C4 0x529AB0 (unit 0x48CB20)
    virtual void* TaskMaster_408680(void* a1, float a2, float a3, float a4);            // +0x0C8 0x41A060 (unit 0x408680)
    virtual void AddWorker_CC(RGE_Static_Object* worker, short actionType, int a3);                                    // +0x0CC 627094 52B400 61DA40 41A3F0 627428 531F30
    virtual char Dec_41A410(RGE_Static_Object* worker);                                       // +0x0D0 0x52B420 (unit 0x41A410)
    virtual unsigned char M_48CB90();                                          // +0x0D4 0x547EE0 (unit 0x48CB90)
    virtual RGE_Static_Object* ActionTarget_408A90();                                                    // +0x0D8 0x407B40 (unit 0x408A90)
    virtual char CanAttach_DC();                                               // +0x0DC 0x52AE20
    virtual void Attach_E0(RGE_Static_Object* o, int a);                              // +0x0E0 0x52AE50
    virtual void Ungarrison_52AF30();                                                   // +0x0E4 0x52AF30
    virtual void Attach_E8(RGE_Static_Object* o);                                     // +0x0E8 0x52AF50
    virtual void Detach_EC(RGE_Static_Object*);                                         // +0x0EC 627094 52AF90 627844 537590 627428 5303E0
    virtual void Explore_F0(RGE_Player* o, int a, int b, int c);                    // +0x0F0 0x52AFE0
    virtual void Unexplore_F4(RGE_Player* o, int a, int b, int c);                    // +0x0F4 0x52B110
    virtual void * Spans_F8();                                                   // +0x0F8 627094 52AFB0
    virtual void GetVisibility_407B50(void* a1);                                           // +0x0FC 0x407B50
    virtual int M_407B80(int unused);                                          // +0x100 0x407B80
    virtual char Get_52BC80();                                                 // +0x104 0x52BC80
    virtual void SetByte_52BC90(unsigned char v);                              // +0x108 0x52BC90
    virtual float TravelFactor_407B90(int unused);                                      // +0x10C 0x407B90
    virtual float Get_407C70();                                                // +0x110 0x474800 (unit 0x407C70)
    virtual float Angle_407C80();                                                // +0x114 0x474800 (unit 0x407C80)
    virtual float GetSpeed_48E2D0();                                                // +0x118 0x474800 (unit 0x48E2D0)
    virtual float GetReloadTime_474800();                                                // +0x11C 0x474800
    virtual float Get_4747F0(PTRINT unused);                                      // +0x120 0x4747F0
    virtual float Sum_436B50();                                                  // +0x124 61E328 436B50
    virtual float GetMaxRange_128();                                                  // +0x128 0x474800
    virtual float GetMinRange_12C();                                                    // +0x12C 61E328 436C60
    virtual int CanStand_48D680(float x, float y, int* ids, int n);            // +0x130 0x407C10 (unit 0x48D680)
    virtual int CanStand_48D580(float x, float y);                             // +0x134 0x407C00 (unit 0x48D580)
    virtual int TargetId_407BA0();                                                    // +0x138 0x407BA0
    virtual float TargetX_407BB0();                                                // +0x13C 0x407BB0
    virtual float TargetY_140();                                                    // +0x140 61E328 436CF0
    virtual float TargetZ_144();                                                    // +0x144 61E328 436D20
    virtual void SetByte_48E330(unsigned char v);                              // +0x148 0x407C50 (unit 0x48E330)
    virtual unsigned char M_48E300();                                          // +0x14C 0x407B30 (unit 0x48E300)
    virtual unsigned char ActionState_408B90();                                          // +0x150 0x407B30 (unit 0x408B90)
    virtual bool M_407BC0(int unused);                                         // +0x154 0x407BC0
    virtual bool M_407BD0(int unused);                                         // +0x158 0x407BD0
    virtual bool IsOther_407BE0();                                                   // +0x15C 0x407BE0
    virtual float GetSearchRadius_408BC0();                                                // +0x160 0x52C610 (unit 0x408BC0)
    virtual bool IsIdle_408A00();                                                   // +0x164 0x407B30 (unit 0x408A00)
    virtual void Log_168(char *, ...);                                           // +0x168 627094 52BCA0
    virtual void __cdecl Log_16C(char* text);                                  // +0x16C 0x4378C0 (empty `ret`: cdecl, the caller pops)
    virtual void Notify_407BF0(int a, int b, int c, int d, int e, int f);           // +0x170 0x407BF0
    virtual int MoveTo_4360A0(float, float, float, int);                         // +0x174 61E328 4360A0
    virtual int UseUnit_178(PTRINT, int);                                              // +0x178 61E328 435EB0 627844 5382B0 (UseUnit_5382B0: name clashes with a non-virtual body)
    virtual int AttackPoint_407C30(float a, float b, float c, float d, int e, int f);            // +0x17C 0x407C30
    virtual int Attack_436240(PTRINT, float, int);                                    // +0x180 61E328 436240
    virtual int OrderAttack_184(PTRINT a1, int a2);                                         // +0x184 (base 0x407C00: return 0) 61E328 436220 627844 538470
    virtual void Slot_188();                                                   // +0x188 0x407C00
    virtual int OrderHunt_18C(PTRINT, int);                                              // +0x18C 627844 5354D0 (Task_5354D0: name clashes with a non-virtual body)
    virtual int OrderGather_190(PTRINT, int);                                              // +0x190 61E328 436500
    virtual int OrderConvert_194(PTRINT, int);                                              // +0x194 627844 535660 (Task_535660: name clashes with a non-virtual body)
    virtual int OrderRepair_198(PTRINT, int);                                              // +0x198 627844 535980 (Task_535980: name clashes with a non-virtual body)
    virtual int OrderBuild_19C(PTRINT, int);                                              // +0x19C 627844 535B50 (Task_535B50: name clashes with a non-virtual body)
    virtual int OrderTrade_1A0(PTRINT, int);                                              // +0x1A0 627844 535CE0 (Task_535CE0: name clashes with a non-virtual body)
    virtual int OrderExplore_1A4(int, int, int);                                         // +0x1A4 61E328 436690
    virtual int OrderEnter_1A8(int, int);                                              // +0x1A8 61E328 4367C0
    virtual int OrderTransportTo_1AC(int, float, float, float);                              // +0x1AC 61E328 4369F0
    virtual int OrderUnloadAt_1B0(float, float, float, int);                              // +0x1B0 61E328 436900
    virtual int ClearOrders_1B4();                                                      // +0x1B4 61E328 436AF0
    virtual int SetIdleGraphic_1B8();                                                      // +0x1B8 61E328 436B20
    virtual int Path_48D820(PTRINT id, float a2, PTRINT a3, int a4, int a5, char a6);   // +0x1BC 0x407C30 (unit 0x48D820)
    virtual int Path_48D790(Point3i pos, float a4, int a5, PTRINT a6, int a7, int a8, int a9); // +0x1C0 0x41A070 (unit 0x48D790)
    virtual int Path_48D8D0(int id, float a2, float* out);                       // +0x1C4 0x407C20 (unit 0x48D8D0)
    virtual int Path_48DA30(int id, float a2, PTRINT a3, int a4, int a5, void* a6); // +0x1C8 0x407C30 (unit 0x48DA30)
    virtual int Path_48DC00(Point3i pos, float a4, PTRINT a5, PTRINT a6, int a7, int a8, int a9, int a10, int a11, void* a12); // +0x1CC 0x41A080 (unit 0x48DC00)
    virtual int Line_48DCD0(int a1, float* x, float* y, void* pts);            // +0x1D0 0x407C10 (unit 0x48DCD0)
    virtual void slot_117();                                                   // +0x1D4 0x407C30
    virtual void slot_118();                                                   // +0x1D8 0x407C40
    virtual int Line_48E120(int* from, int* to, int* out, int a4, int a5, int a6); // +0x1DC 0x407C30 (unit 0x48E120)
    virtual bool HasAction_4089C0();                                                   // +0x1E0 0x407B30 (unit 0x4089C0)
    virtual int ActionType_4089E0();                                                    // +0x1E4 0x407BA0 (unit 0x4089E0)
    virtual PTRINT Waypoint_48E340(int index);                                         // +0x1E8 0x407B80 (unit 0x48E340)
    virtual int AddWaypoint_48E370(float x, float y, float z);                      // +0x1EC 0x407C20 (unit 0x48E370)
    virtual void ResetWaypoints_407C90();                                                 // +0x1F0 0x4237A0 (unit 0x407C90)
    virtual void ClearWaypoints_48E4C0();                                               // +0x1F4 0x4237A0 (unit 0x48E4C0)
    virtual int WaypointCount_407CA0();                                                  // +0x1F8 0x407B40 (unit 0x407CA0)
    virtual void* CopyPath_48E5C0(int* out);                                   // +0x1FC 0x407B80 (unit 0x48E5C0)
    virtual float PathDist_48E710(Vector3 pos);                  // +0x200 0x41A090 (unit 0x48E710)
    virtual float PathDist_48E6A0();                                           // +0x204 0x474810 (unit 0x48E6A0)
    virtual void* PathTo_48E790(int* pt, float a2, PTRINT a3);                      // +0x208 0x407C20 (unit 0x48E790)
    virtual int ActionKey_408BD0();                                                    // +0x20C 0x409A10 (unit 0x408BD0)
    virtual int PathTime_48E9F0();                                             // +0x210 0x409A10 (unit 0x48E9F0)
    virtual void M_407C50(int unused);                                         // +0x214 0x407C50
    virtual PTRINT AttachedCount_52C6A0();                                                  // +0x218 0x52C6A0
    virtual int AddConverter_21C();                                                      // +0x21C 627844 537D50 (Tick_537D50: name clashes with a non-virtual body)
    virtual int RemoveConverter_220();                                                      // +0x220 627844 537D70 (Pop_537D70: name clashes with a non-virtual body)
    virtual int ConverterCount_224();                                                      // +0x224 627844 52CB50
    virtual float Get_41A0A0(float a, float b, float c, float d);                      // +0x228 0x41A0A0
    virtual int Load_407ED0(int fd, PTRINT a2);                                   // +0x22C 0x526FD0 (unit 0x407ED0)
    virtual int Init_230(int, int, int, int, int);                               // +0x230 627094 526E10
    virtual void* Make_5274A0();                                               // +0x234 0x5274A0
    virtual T627094Sprite* NewSprite_238();                                    // +0x238 0x527500
    virtual Vector3 Position_407CB0();                                           // +0x23C 0x52C430 (unit 0x407CB0)
    virtual PTRINT GetPath_407CE0();                                                  // +0x240 0x407B40 (unit 0x407CE0)
    virtual int CurActionType_408C00();                                                    // +0x244 0x407BA0 (unit 0x408C00)
    virtual int HasActionType_408C20(int a1);                                              // +0x248 0x407B80 (unit 0x408C20)
    virtual void slot_147();                                                   // +0x24C 0x407C40
    virtual int SetPath_48EEB0(void* pts, int a2, float a3, int mode);           // +0x250 0x407C10 (unit 0x48EEB0)
    virtual int SetPending_48EFC0(void* pts, int a2, float a3, int mode);        // +0x254 0x407C10 (unit 0x48EFC0)
    virtual void Halt_48F170();                                                // +0x258 0x4237A0 (unit 0x48F170)
    virtual void Face_48F190(Vector3* dir, Vector3* up);                       // +0x25C 0x52C470 (unit 0x48F190)
    virtual Vector3 PathPos_48F230();                                          // +0x260 0x41A110 (unit 0x48F230)
    virtual void SetPathPos_48F2A0(Vector3* v);                                // +0x264 0x407C50 (unit 0x48F2A0)
    virtual Vector3 PathVel_48F350();                                          // +0x268 0x41A110 (unit 0x48F350)
    virtual void SetPathVel_48F3C0(Vector3* v);                                // +0x26C 0x407C50 (unit 0x48F3C0)
    virtual float PathZ_48F470();                                                  // +0x270 0x474800 (unit 0x48F470)
    virtual void SetPathZ_48F490(float a);                                     // +0x274 0x407C50 (unit 0x48F490)
    virtual float PathSpeed_48F520();                                                  // +0x278 0x474800 (unit 0x48F520)
    virtual void SetSpeed_48F540(float speed);                                 // +0x27C 0x407C50 (unit 0x48F540)
    virtual void Advance_48F5D0(float t);                                      // +0x280 0x407C50 (unit 0x48F5D0)
    virtual void SetPos_48F660(Vector3* p);                                    // +0x284 0x407C50 (unit 0x48F660)
    virtual void Rotate_48F6A0(float angle);                                   // +0x288 0x407C50 (unit 0x48F6A0)
    virtual int Moving_48F7F0();                                               // +0x28C 0x407B40 (unit 0x48F7F0)
    virtual void Stop_48F830();                                                // +0x290 0x4237A0 (unit 0x48F830)
    virtual float Range_48F860(float a1, float a2, float a3, int a4);          // +0x294 0x41A0A0 (unit 0x48F860)
    virtual int MoveTime_407CF0();                                                  // +0x298 0x407B40 (unit 0x407CF0)
    virtual void SetWait_48F950(float t);                                      // +0x29C 0x407C50 (unit 0x48F950)
    virtual int GetId_48F970();                                                  // +0x2A0 0x41A0B0 (unit 0x48F970)
    virtual int Follow_2A4();                                                      // +0x2A4 621A28 48F980 (Follow_48F980: name clashes with a non-virtual body)
    virtual double Get_4919A0(int unused);                                     // +0x2A8 0x4747F0 (unit 0x4919A0)
    virtual int Dir_4919E0(Vector3* a, Vector3* b, Vector3* out);              // +0x2AC 0x407C20 (unit 0x4919E0)
    virtual float TurnAngle_491AA0(Vector3* a, Vector3* b, float scale, int* clamped); // +0x2B0 0x41A0A0 (unit 0x491AA0)
    virtual int Classify_491B50(Vector3* a, Vector3* b, Vector3* c);           // +0x2B4 0x41A0C0 (unit 0x491B50)
    virtual float Speed_491CA0();                                              // +0x2B8 0x474800 (unit 0x491CA0)
    virtual int UpdateSpeed_491CF0(Vector3* target, int atEnd, int mode);      // +0x2BC 0x407C20 (unit 0x491CF0)
    virtual Vector3 Project_492040(Vector3* dir, float t);                     // +0x2C0 0x41A0D0 (unit 0x492040)
    virtual int PathFlag_492180();                                             // +0x2C4 0x407B40 (unit 0x492180)
    virtual Vector3 Forward_407D00();                                           // +0x2C8 0x41A110 (unit 0x407D00)
    virtual int UseCC_4921B0();                                                // +0x2CC 0x407B40 (unit 0x4921B0)
    virtual int UseC8_4921D0();                                                // +0x2D0 0x407B40 (unit 0x4921D0)
    virtual int M_4921F0();                                                    // +0x2D4 0x407B40 (unit 0x4921F0)
    virtual int IsLocked_2D8();                                                      // +0x2D8 627428 52CB60
    virtual void SetLocked_2DC(int);                                                  // +0x2DC 627428 531BC0
    virtual int IsVisiblePlayer_2E0(int);                                                   // +0x2E0 627428 531B50 (IsVisiblePlayer_531B50: name clashes with a non-virtual body)
    virtual int M_407C60(int unused);                                          // +0x2E4 0x407C60

    int id_04;                 // +0x04
    RGE_Master_Static_Object* master_08;        // +0x08 master (unit type)
    union {
        RGE_Player* owner_0c;   // +0x0c owning player
        PTRINT owner_int_0c;             //       (RGE_Action_Object spelling)
        class Owner531120* owner_0C; //    (TRIBE_Building_Object bodies' typed view)
    };
    RGE_Sprite* sprite_10;      // +0x10 graphic
    RGE_Sprite* old_sprite_14;      // +0x14 previous graphic
    T627094Sprite* sprite_list_18;      // +0x18
    union {
        T627094Tile* tile_1c;    // +0x1c current map tile
        struct T48CF00Tile* unit_tile_1c;
    };
    RGE_Static_Object* inside_obj_20;         // +0x20 container object
    class T49AD80List* objects_24;  // +0x24 attached objects (0x49AD80 list)
    union {
        struct {
            short screen_x_offset_28;       // +0x28
            short screen_y_offset_2a;       // +0x2a
        };
        int screen_offset_28i;            // +0x28 as one int (0x4079B0)
    };
    short shadow_x_offset_2c;               // +0x2c
    short shadow_y_offset_2e;               // +0x2e
    float hp_30;               // +0x30
    unsigned char curr_damage_percent_34;       // +0x34
    unsigned char facet_35;   // +0x35
    unsigned char selected_36;       // +0x36
    unsigned char sel_group_37;       // +0x37
    float world_x_38;               // +0x38
    union {
        float world_y_3c;           // +0x3c
        float world_y_alias_3c;
    };
    float world_z_40;               // +0x40
    float attribute_amount_held_44;           // +0x44
    union {
        unsigned char object_state_48;   // +0x48
        unsigned char state_48;
    };
    unsigned char sleep_flag_49;       // +0x49
    unsigned char dopple_flag_4a;       // +0x4a
    char goto_sleep_flag_4b;                // +0x4b
    union {
        short attribute_type_held_4c;           // +0x4c
        unsigned short attribute_type_u_4c;
    };
    union {
        unsigned char type_4e;   // +0x4e
        char byte_4e;
    };
    unsigned char worker_num_4f;       // +0x4F
    struct TObNode* outline_shape_50;     // +0x50 obstruction node chain / outline shape (0x527B60, 0x49B660, 0x49EAE0)
    struct TObNode* node2_54;             // +0x54 second obstruction node chain (0x49C1D0)
    PTRINT owner_node_58;                 // +0x58
    int* id_list_5c;                // +0x5c owned buffer (operator delete)
    int id_list_count_60;                 // +0x60
    int id_list_cap_64;                 // +0x64
    unsigned char field_68;       // +0x68
    char pad_69[0x6c - 0x69];
    union {
        class T627094Del* ai_6c; // +0x6c
        class T61CE24AI* unit_ai_6c;  //       unit AI (RGE_Action_Object)
        PTRINT ai_int_6c;              //       raw store by the 0x627428 bodies (0x535EE0)
    };
    int sound_id_70;                 // +0x70 sound id (-1 none)
    unsigned char field_74;       // +0x74
    unsigned char field_75;       // +0x75
    unsigned char field_76;       // +0x76
    char pad_77;
    int group_id_78;                 // +0x78 linked object id (-1 none)
    unsigned char field_7c;       // +0x7c
    char pad_7d[0x80 - 0x7d];
    char field_80[0xa4 - 0x80];   // +0x80 (object size 0xA4)

    void SetSleep_52C190(unsigned char v);  // 0x52C190 sleep flag (+0x49), owner list re-registration (body in sim/C_vt627428.cpp)

    void NotifyVis_52AA10();
    void TrackVis_52AB60();
    void Kill_52A990();                // 0x52A990 slot +0x70 body (dispatch name Kill_408030)
    void Log_52BCA0(char* fmt, ...);   // vtable +0x168 (variadic)
    char Sound_52BEA0();
    int HasGroup_52C040();
    void GiveMode2Attrs_527620();
    void TakeMode2Attrs_527680();
    void Set_52C130();
    T627094Sprite* NewSprite_527500();
    char Sound_52BDB0(int a, int b);
    int Init_526E10(RGE_Master_Static_Object* u, RGE_Player* o, float x, float y, float z);
    void Reinit_526B00(RGE_Master_Static_Object* u, RGE_Player* o, float x, float y, float z); // vtable slot
    void InitCarried_527560();
    void GiveAttrs_5275B0();
    void Draw_5276E0(PTRINT area, short x, short y, PTRINT d);
    void DrawOutline_527AE0(PTRINT area, short x, short y);
    void DrawSel_527B60(PTRINT area, short x, short y); // selection box, hp bar, id digits
    void DrawFrameBack_5283B0(class TDrawArea* area, short x, short y); // stat_obj::draw_frame_3d_square_back
    void DrawFrameFront_528570(class TDrawArea* area, short x, short y); // stat_obj::draw_frame_3d_square_front
    void DrawFrame3DBack_5287F0(class TDrawArea* area, short x, short y); // back corner ticks of the 3D box
    void DrawFrame3D_528BB0(class TDrawArea* area, short x, short y); // 3D footprint box outline
    void DrawBox_5294D0(PTRINT area, short x, short y); // selection frame + hp bar (vtable slot)
    char Update_529640();
    void UpdateDamage_529870();
    void Set_52C120();
    float SetLocation_529E50(float x, float y, float z);
    void Detach_52AF90(RGE_Static_Object* o);
    int Explore_52AFE0(RGE_Player* o, char area, int r, int d);
    void Unexplore_52B110(RGE_Player* o, char area, int r, int d);
    void AddWorker_52B400(int a, int b, int c);
    float Dist_52B460(RGE_Static_Object* o);
    float Dist_52B480(RGE_Static_Object* o, float x, float y);
    float Dist_52B510(float x, float y, float z);
    void SetFacing_52C200(unsigned char facing);
    void SetType_52A7A0(RGE_Master_Static_Object* t);  // 0x52A7A0 change type
    int IsMode_52C620(int mode);  // 0x52C620 movement-mode test (unit calls it)
    int Load_526FD0(int fd, RGE_Player* o);
    void Reid_527430();
    bool M_52AD50();
    int Box_52AD70(short* x0, short* y0, short* x1, short* y1);
    char Hit_52B590(int ox, int oy, short x, short y, short r);
    char HitRect_52B670(short ox, short oy, short l, short t, short r, short b);
    void SetPos_52B820(float x, float y, float z);
    char Scatter_52B840(int zone);
    char Place_52B9C0(int zone, float* px, float* py, class T52B9C0Type* tt, class RGE_Static_Object* t,
                      float ox, float oy, float w, float h);
    struct T52BDA0Pos* GetAI_52BDA0();
    void Draw_5278A0(PTRINT a1, short x, short y, int a4);  // vtable +0x10
    void Draw_527940(PTRINT a1, short x, short y);  // vtable +0x14
    char Heal_52B3A0(float v);          // vtable +0x94 add hit points
    void Unplace_529DB0();              // vtable +0x34 take off the map
    void ChangeOwner_52A460(RGE_Player* o);  // vtable +0x4c
    void SetHp_52A5A0(float v, unsigned char mode);  // vtable +0x50
    void Retype_52A8B0(RGE_Master_Static_Object* t); // vtable +0x60 switch type keeping the hp fraction
    void Attach_52AE50(RGE_Static_Object* o, char force);   // vtable +0xe0
    void AddHp_52A680(float v, unsigned char mode);  // vtable +0x54
    void MulHp_52A710(float v, unsigned char mode);  // vtable +0x58
    void Damage_52B220(int n, struct T52B2C0Pair* p, float scale, PTRINT a4, PTRINT a5, int a6); // vtable +0x78
    char SoundPos_52C240(int* x, int* y);      // 0x52C240 hit-sound position
    void Save_529B90(PTRINT fd);           // 0x529B90 save
    void Relink_529AF0();                    // vtable +0x2c post-load relink
    void SpriteGraphic_52A410(PTRINT g, int a);        // vtable +0x44 sprite 0x41A760
    void ZeroHp_52A9E0();                    // vtable +0x74
    void Attach_52AF50(RGE_Static_Object* o);  // vtable +0xe8
    void* Spans_52AFB0();               // vtable +0xf8
    float Sum_52B2C0(int n, struct T52B2C0Pair* p, float scale, PTRINT a4, PTRINT a5); // vtable +0x7c
    void Turn_52B300(int d);            // vtable +0x80
    void Tick_52B420(int a);            // vtable +0xd0
    char M_52BE30(char z, int zone);
    int Sound_52BF20(int a, int b);
    int Sound_52BFB0(struct ZonePt p, PTRINT c, int d, int f, int g);
    void Push_52C080(int v);
    RGE_Static_Object* D_526900(int flags);   // 0x526900 scalar deleting dtor
    PTRINT Get_529B60(__int16 a2);
    PTRINT GetObject_529B40(PTRINT v);           // 0x529B40 object id -> pointer (world +0x8C table)
    void Call_52ADE0(int v);       // 0x52ADE0 sprite +0x1C with the +0x10 graphic
    short M_52AE00();              // 0x52AE00 sprite +0x04 frame of the +0x10 graphic
};
