// The own fields of TRIBE_Screen_Select_Scenario, written once: the class and the views of its
// constructor and destructor include this.
    TPanel* title_7e4;        // +0x7E4
    TPanel* select_label_7e8;        // +0x7E8
    TPanel* panel_7ec;        // +0x7EC
    int f_7f0;  // +0x7F0 aka field_7f0
    int f_7f4;  // +0x7F4 aka field_7f4
    int f_7f8;  // +0x7F8 aka field_7f8
    int f_7fc;  // +0x7FC aka field_7fc
    TListPanel* scenario_list_800;         // +0x800 scenario list
    TPanel* scrollbar_804;        // +0x804
    int name_count_808;                // +0x808 count of +0x80C
    void** names_80c;             // +0x80C allocated strings
    void* field_810;              // +0x810
    int list_filled_814;                // +0x814 list filled
    TPanel* panel_818;        // +0x818
    char pad_81c[0x82c - 0x81c];
    TPanel* panel_82c;        // +0x82C
    TPanel* panel_830;        // +0x830
    TPanel* mp_setup_834;        // +0x834 "MP Setup Screen" (when opened from it)
    class TButtonPanel* ok_btn_838;        // +0x838 OK button
    class TButtonPanel* cancel_btn_83c;        // +0x83C cancel button
    class TButtonPanel* help_btn_840;        // +0x840 help button
    int selected_844;                // +0x844 selected line
    TPanel* difficulty_label_848;        // +0x848
    TDropDownPanel* difficulty_drop_84c;        // +0x84C drop-down
    int relookup_850;                // +0x850 look up +0x834 again on the next tick
