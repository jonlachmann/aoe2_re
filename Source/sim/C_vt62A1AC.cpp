#include "C_vt62A1AC.hpp"
#include "C_cluster_411D20.hpp"

#ifndef MATCHED_NATIVE
class C_vt62A1AC_585DE0 : public C_cluster_411D20 {
public:
    C_vt62A1AC_585DE0(int a, int b);
    virtual void vslot_00();
};

// 0x585DE0 — C_vt62A1AC constructor: 30-entry type table.
MATCH_FUNC(0x585DE0)
C_vt62A1AC_585DE0::C_vt62A1AC_585DE0(int a, int b) : C_cluster_411D20(a, b)
{
    count_164 = 0x1e;
    types_160 = new int[0x1e];
    if (types_160) {
        types_160[0] = 3;
        types_160[1] = 0;
        types_160[2] = 4;
        types_160[3] = 0x1a;
        types_160[4] = 0x18;
        types_160[5] = 6;
        types_160[6] = 0x19;
        types_160[7] = 0x11;
        types_160[8] = 0xa;
        types_160[9] = 0xc;
        types_160[10] = 0x23;
        types_160[11] = 0x17;
        types_160[12] = 0x24;
        types_160[13] = 0x1c;
        types_160[14] = 0x12;
        types_160[15] = 0xd;
        types_160[16] = 0x2c;
        types_160[17] = 0x2e;
        types_160[18] = 0x2b;
        types_160[19] = 0x2d;
        types_160[20] = 0x2f;
        types_160[21] = 0x32;
        types_160[22] = 0x33;
        types_160[23] = 0x36;
        types_160[24] = 0x37;
        types_160[25] = 0x38;
        types_160[26] = 0x39;
        types_160[27] = 0x13;
        types_160[28] = 0x34;
        types_160[29] = 0x2a;
    }
    f169 = 1;
    period_13c = 0x1f4;
}
#endif

// Slot view of the 0x62A1AC expert for the bodies below (unit at +0x04,
// current task at +0x28).
#ifndef MATCHED_NATIVE
struct Info62A1AC { char pad_00[0x9c]; int f9c; int Active_48F970(); };
class Unit62A1AC {
public:
    virtual void u00(); virtual void u04(); virtual void u08(); virtual void u0c();
    virtual void u10(); virtual void u14(); virtual void u18(); virtual void u1c();
    virtual void u20(); virtual void u24(); virtual void u28(); virtual void u2c();
    virtual void u30(); virtual void u34(); virtual void u38(); virtual void u3c();
    virtual void u40(); virtual void u44(); virtual void u48(); virtual void u4c();
    virtual void u50(); virtual void u54(); virtual void u58(); virtual void u5c();
    virtual void u60(); virtual void u64(); virtual void u68(); virtual void u6c();
    virtual void u70(); virtual void u74(); virtual void u78(); virtual void u7c();
    virtual void u80(); virtual void u84(); virtual void u88(); virtual void u8c();
    virtual void u90(); virtual void u94(); virtual void u98(); virtual void u9c();
    virtual void ua0(); virtual void ua4(); virtual void ua8(); virtual void uac();
    virtual void ub0(); virtual void ub4(); virtual void ub8(); virtual void ubc();
    virtual void uc0(); virtual void uc4(); virtual void uc8(); virtual void ucc();
    virtual void ud0(); virtual void ud4(); virtual void ud8(); virtual void udc();
    virtual void ue0(); virtual void ue4(); virtual void ue8(); virtual void uec();
    virtual void uf0(); virtual void uf4(); virtual void uf8(); virtual void ufc();
    virtual void u100(); virtual void u104(); virtual void u108(); virtual void u10c();
    virtual void u110(); virtual void u114(); virtual void u118(); virtual void u11c();
    virtual void u120(); virtual void u124();
    virtual float Range_128(int a);   // +0x128
    char pad_04[0xc - 4];
    Info62A1AC* info_c;           // +0x0C
};
struct Obj62A1AC { char pad_00[4]; int id_4; };
class C_vt62A1AC_V {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64();
    virtual int V_68(int id, int a2);         // +0x68
    virtual void v6c(); virtual void v70(); virtual void v74(); virtual void v78();
    virtual void v7c(); virtual void v80(); virtual void v84(); virtual void v88();
    virtual void v8c();
    virtual int V_90(int id, float r);        // +0x90
    virtual void v94(); virtual void v98(); virtual void v9c(); virtual void va0();
    virtual void va4(); virtual void va8(); virtual void vac(); virtual void vb0();
    virtual void vb4(); virtual void vb8(); virtual void vbc();
    virtual int V_C0(int id, int a);          // +0xC0

    Unit62A1AC* unit_04;          // +0x04
    char pad_08[0x28 - 8];
    int task_28;                  // +0x28

    int Order_586000(int id, int a2);
    int Handles_586300(Obj62A1AC* o);
    int Update_5869D0();
    int Base_418930();
};

// 0x586000 — slot 22: order object id. Already tracked (slot +0xC0): slot
// +0x68; else, idle and the player active: slot +0x90 with the unit's range.
// WIP: one register pair — the original loads a2 into edx and the unit's
// vptr into eax for the +0x128 call (ours the reverse). Tried a2/unit/range
// locals, branch shapes, permute.py.
WIP_FUNC(0x586000)
int C_vt62A1AC_V::Order_586000(int id, int a2)
{
    if (!V_C0(id, 0)) {
        if (task_28 == -1 && unit_04->info_c->Active_48F970())
            return V_90(id, unit_04->Range_128(a2));
        return 0;
    }
    return V_68(id, a2);
}
#endif

MATCH_FUNC(0x586070)
int C_vt62A1AC::M_586070(int v)
{
    return v == 0x2c0 || v == 0x2bf;
}

#ifndef MATCHED_NATIVE
// 0x586300 — slot 19: whether the player's +0x9C flag is set and the object
// passes slot +0xC0.
MATCH_FUNC(0x586300)
int C_vt62A1AC_V::Handles_586300(Obj62A1AC* o)
{
    if (unit_04->info_c->f9c && o)
        return V_C0(o->id_4, 0);
    return 0;
}

// 0x5869D0 — slot 55: 9 while on task 0x2DB or the player is active, else
// the base update 0x418930.
MATCH_FUNC(0x5869D0)
int C_vt62A1AC_V::Update_5869D0()
{
    if (task_28 == 0x2db || unit_04->info_c->Active_48F970())
        return 9;
    return Base_418930();
}
#endif

// 0x588C00 — slot 20: unit classes this expert keeps (all but 2-4, 0x13-0x15,
// 0x1B, 0x27, 0x31).
MATCH_FUNC(0x588C00)
int C_vt62A1AC::Keeps_588C00(int cls)
{
    if (cls == 3 || cls == 0x1b || cls == 0x27 || cls == 0x31 || cls == 4 || cls == 0x15
        || cls == 2 || cls == 0x13 || cls == 0x14)
        return 0;
    return 1;
}
