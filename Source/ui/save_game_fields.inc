// The own fields of TRIBE_Screen_Save_Game, written once: the class and the views of its
// constructor and destructor include this.
    TPanel* title_7e4;        // +0x7E4
    class TEditPanel* name_edit_7e8;        // +0x7E8
    TListPanel* list_7ec;          // +0x7EC file list
    TPanel* panel_7f0;        // +0x7F0
    class TButtonPanel* ok_btn_7f4;        // +0x7F4
    class TButtonPanel* cancel_btn_7f8;        // +0x7F8
    class TButtonPanel* delete_btn_7fc;        // +0x7FC
    char name_800[0xa08 - 0x800]; // +0x800 chosen file name
    int is_scenario_a08;                // +0xA08 0: saved games, else scenarios
    int field_a0c;                // +0xA0C
    int field_a10;                // +0xA10
    int field_a14;                // +0xA14 (+0xA10 == 2)
