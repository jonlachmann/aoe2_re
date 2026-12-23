// TLocalAddressList — class. Owner header created by the S6 structure pass:
// methods are declared here as their bodies are folded out of TU-local views;
// the fields (and vtable slots) present are the ones those views used, placed at
// their offsets; the rest of the layout and the base class are not modelled yet.
#pragma once
#include "ptrint.h"

#include "Function.hpp"

// One 160-byte address record (ctor 0x423740, empty dtor 0x4237A0).
struct R423670 {
    char name_00[0x20];           // +0x00 dotted address
    char name_20[0x80];           // +0x20 alias
    R423670();
    ~R423670();
    R423670* Init_423740();       // the ctor body: clear both strings
};
// was C_cluster_423670
class TLocalAddressList {
public:
    PTRINT owner_00;                 // +0x00
    char wsa_04[0x194 - 4];       // +0x04 WSADATA
    char host_194[0x214 - 0x194]; // +0x194 local host name
    int wsa_214;                  // +0x214 Winsock started
    unsigned int count_218;       // +0x218 address count
    int count_21c;                // +0x21C alias count
    R423670* recs_220;            // +0x220 eight 160-byte records
    char* Entry(unsigned i) { return (char*)recs_220 + 160 * i; }
    TLocalAddressList* Ctor_423670(PTRINT owner);
    void Reset_423A30();
    char* GetHostName_423810();
    int Resolve_423830(char* out);
    int Resolve_423930(char* out);
    void Dtor_4237B0();
    char* HostName_4238D0(unsigned int i);   // address i: host name (or 0)
    char* Address_423900(unsigned int i);   // address i: dotted address (or 0)
};
