// The own fields of TRIBE_Screen_Options, written once: the class and the views of its
// constructor and destructor include this.
    int mode_7e4;                // +0x7E4 mode (1: return to the 0x64E3BC screen)
    unsigned char waitingForKey_7e8;      // +0x7E8 caret blink enabled
    char pad_7E9[0x3];
    TPanel *title_7ec;  // +0x7EC aka field_7ec
    TPanel *info_7f0;  // +0x7F0 aka field_7f0
    TPanel *panel_7f4;  // +0x7F4 aka field_7f4
    TPanel *panel_7f8;  // +0x7F8 aka field_7f8
    TPanel *btn_7fc[5];  // +0x7FC aka field_7fc
    TPanel *panel_810;  // +0x810 aka field_810
    TPanel *panel_814;  // +0x814 aka field_814
    TPanel *group_lbl_818;  // +0x818 aka field_818
    TListPanel* groupList_81c;         // +0x81C hotkey list
    TPanel *group_bar_820;  // +0x820 aka field_820
    TPanel *key_lbl_824;  // +0x824 aka field_824
    TListPanel* keyList_828;        // +0x828 hotkey key list (a text panel with the caret)
    TPanel* key_bar_82c;          // +0x82C
    TPanel* reactivatePanel_830;        // +0x830 panel re-activated after a rebind
    unsigned char rebinding_834;      // +0x834 rebinding
    char pad_835[0x838 - 0x835];
    int group_838;                // +0x838 selected hotkey group
    THotkeyTable* hotkeys_83c;   // +0x83C hotkey table (0x53B9E0, 0x472EF0)
    int caretOn_840;                // +0x840 caret visible
    unsigned lastBlink_844;           // +0x844 last blink time
    unsigned blinkInterval_848;           // +0x848 blink interval
