// C_vt623C5C — ui panel (vtable 0x623C5C, 61 slots like the base) deriving from
// the TPanel panel base; fields from +0xF8 to +0x120. The ctor 0x4CC540
// installs the vtable and zeroes +0x104..+0x120; 0x4CD0F0 dispatches the
// message ids a1/a2 over the +0xFC view and the six +0x104..+0x118 controls.
#pragma once
#include "ptrint.h"

#include "Function.hpp"
#include "ui/C_vt621F6C.hpp"
#include "ui/C_vt6234C8.hpp"

#include "ui/C_cluster_4AF870.hpp"

class S5D40F0View {               // the +0xFC map view (RGE_View, a panel)
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual int SetRedraw_20(int v);  // panel slot 8
    void SetRect_5D40F0(int a, int b, int c, int d);
    int GetRect_5D4190(int* x0, int* y0, int* x1, int* y1, int sort);
};

class C_vt623C5C : public TPanel {
public:
    PTRINT field_f8;                 // +0xF8
    S5D40F0View* view_fc;         // +0xFC
    TPanel* panel_100;        // +0x100
    C_cluster_4AF870* obj_104;         // +0x104
    C_cluster_4AF870* object_list_btn_108;         // +0x108
    C_cluster_4AF870* obj_10c;         // +0x10C
    C_cluster_4AF870* obj_110;         // +0x110
    C_cluster_4AF870* obj_114;         // +0x114
    C_cluster_4AF870* obj_118;         // +0x118
    C_cluster_4AF870* obj_11c;         // +0x11C
    TRIBE_Dialog_Object_List* dialog_120;       // +0x120 object/terrain list dialog

    int Key_4CCEF0(unsigned key, int a5, int alt, int ctrl, int shift);   // slot +0xBC
    int Notify_4CCBB0(TPanel* who, int code, int id1, int id2);   // slot +0xC4
    void SelectTool_4CD0F0(int a1, int a2);
    void Draw_4CD220();           // slot +0x30
    C_vt623C5C* D_4CCAD0(int flags);   // 0x4CCAD0 scalar deleting dtor
};
