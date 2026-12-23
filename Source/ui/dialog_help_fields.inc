// The own fields of TRIBE_Dialog_Help, written once: the class and the views of its
// constructor and destructor include this.
    int topic_800;                // +0x800 help topic (string id)
    char back_804[0x100];         // +0x804 screen to reactivate on close
    TPanel* child_904;        // +0x904
    TTextPanel* text_908;          // +0x908 message text
    TButtonPanel* ok_90c;            // +0x90C ok button
    TButtonPanel* help_910;         // +0x910 more-help button (WinHelp)
