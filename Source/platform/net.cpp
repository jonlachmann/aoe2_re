// The network seam: everything the game asks of DirectPlay (dplayx.dll), COM and Winsock.
//
// There is no DirectPlay service yet, and the game is told so the way Windows would tell it: no
// service providers, and creating a DirectPlay or lobby object fails. The game's own code
// (game/Com_hand.cpp, tlobbyhandler.cpp) then stays in single player. A DirectPlay over sockets
// goes here: objects with the interfaces of game/dplay.hpp, returned by these functions.
#include <arpa/inet.h>
#include <ifaddrs.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

static const int DPERR_UNAVAILABLE = (int)0x887700dc;
static const int REGDB_E_CLASSNOTREG = (int)0x80040154;

// DirectPlayLobbyCreateA, DirectPlayCreate, DirectPlayEnumerateA
extern "C" int sub_5ECE44(void*, void** out, void*, void*, unsigned) { *out = 0; return DPERR_UNAVAILABLE; }
extern "C" int sub_5ECE4A(void*, void** out, void*) { *out = 0; return DPERR_UNAVAILABLE; }
extern "C" int sub_5ECE50(void*, void*) { return 0; }

extern "C" long CoInitialize(void*) { return 0; }
extern "C" void CoUninitialize() {}
extern "C" long CoCreateInstance(void*, void*, unsigned long, void*, void* out) { *(void**)out = 0; return REGDB_E_CLASSNOTREG; }
extern "C" long CoCreateGuid(void* guid)
{
    unsigned char* g = (unsigned char*)guid;
    arc4random_buf(g, 16);
    g[7] = (g[7] & 0x0f) | 0x40;   // a random (version 4) GUID
    g[8] = (g[8] & 0x3f) | 0x80;
    return 0;
}

// Winsock, used only to list this machine's addresses (game/tlocaladdresslist.cpp).
struct HostEnt { char* name; char** aliases; short type, length; unsigned char** addrs; };   // crt_callees.hpp THostent

int sub_6087E0(int, void*) { return 0; }                                      // WSAStartup
extern "C" int WSACleanup() { return 0; }                                      // WSACleanup
int sub_6087EC(char* name, int size) { return gethostname(name, size); }      // gethostname
HostEnt* sub_6087F2(const char* name)                                         // gethostbyname, of this machine
{
    enum { MOST = 7 };   // the game keeps eight records
    static in_addr found[MOST];
    static unsigned char* list[MOST + 1];
    static char* none[1];
    static HostEnt host;
    int n = 0;
    ifaddrs* all = 0;
    if (getifaddrs(&all) == 0) {
        for (ifaddrs* i = all; i && n < MOST; i = i->ifa_next) {
            if (!i->ifa_addr || i->ifa_addr->sa_family != AF_INET)
                continue;
            found[n] = ((sockaddr_in*)i->ifa_addr)->sin_addr;
            if ((ntohl(found[n].s_addr) >> 24) == 127)
                continue;
            list[n] = (unsigned char*)&found[n];
            n++;
        }
        freeifaddrs(all);
    }
    list[n] = 0;
    host.name = (char*)name;
    host.aliases = none;
    host.type = AF_INET;
    host.length = 4;
    host.addrs = list;
    return n ? &host : 0;
}
