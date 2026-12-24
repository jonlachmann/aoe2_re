// dplay.hpp - the parts of Microsoft's DirectPlay 4 and DirectPlay Lobby 3 interfaces the game
// uses, slot by slot as dplay.h and dplobby.h define them. The game gets its objects from
// DirectPlayCreate (0x5ECE4A), DirectPlayLobbyCreateA (0x5ECE44), DirectPlayEnumerateA (0x5ECE50)
// and CoCreateInstance; Source/platform/net.cpp has the native side of those.
// Results are HRESULTs, 32 bits wide. These structs stay inside one process: they hold real
// pointers and are never sent.
#pragma once

struct DPGuid { int a, b, c, d; };

struct DPSESSIONDESC2 {
    unsigned int size;            // +0x00 0x50
    unsigned int flags;           // +0x04
    DPGuid inst;                  // +0x08
    DPGuid app;                   // +0x18
    unsigned int maxPlayers;      // +0x28
    unsigned int curPlayers;      // +0x2C
    char* name;                   // +0x30
    char* password;               // +0x34
    unsigned int reserved1;       // +0x38
    unsigned int reserved2;       // +0x3C
    unsigned int user1;           // +0x40
    unsigned int user2;           // +0x44
    unsigned int user3;           // +0x48
    unsigned int user4;           // +0x4C
};

struct DPNAME {
    unsigned int size;            // +0x00 0x10
    unsigned int flags;           // +0x04
    char* shortName;              // +0x08
    char* longName;               // +0x0C
};

struct DPCAPS {
    unsigned int size;            // +0x00 0x28
    unsigned int flags;           // +0x04 0x40 = guaranteed delivery supported
    unsigned int rest[8];         // +0x08
};

struct DPLCONNECTION {
    unsigned int size;            // +0x00
    unsigned int flags;           // +0x04 2 = create the session
    DPSESSIONDESC2* session;      // +0x08
    DPNAME* player;               // +0x0C
    DPGuid provider;              // +0x10
    void* address;                // +0x20
    unsigned int addressSize;     // +0x24
};

// IUnknown
class IDPUnknown {
public:
    virtual int __stdcall QueryInterface(void* iid, void* out) = 0;     // +0x00
    virtual int __stdcall AddRef() = 0;                                 // +0x04
    virtual int __stdcall Release() = 0;                                // +0x08
};

// IDirectPlay, the first version (IID 0x62E3E8)
class IDirectPlay1 : public IDPUnknown {
public:
    virtual void __stdcall s0c() = 0; virtual void __stdcall s10() = 0; virtual void __stdcall s14() = 0;
    virtual void __stdcall s18() = 0; virtual void __stdcall s1c() = 0; virtual void __stdcall s20() = 0;
    virtual void __stdcall s24() = 0;
    virtual int __stdcall EnableNewPlayers(int enable) = 0;             // +0x28
};

// IDirectPlay4A (IID 0x62E378)
class IDirectPlay4A : public IDPUnknown {
public:
    virtual void __stdcall s0c() = 0;
    virtual int __stdcall Close() = 0;                                  // +0x10
    virtual void __stdcall s14() = 0;
    virtual int __stdcall CreatePlayer(int* id, DPNAME* name, void* event, void* data,
                                       unsigned int size, unsigned int flags) = 0;   // +0x18
    virtual void __stdcall s1c() = 0; virtual void __stdcall s20() = 0;
    virtual int __stdcall DestroyPlayer(int id) = 0;                    // +0x24
    virtual void __stdcall s28() = 0; virtual void __stdcall s2c() = 0;
    virtual int __stdcall EnumPlayers(void* session, void* callback, void* context, int flags) = 0;   // +0x30
    virtual int __stdcall EnumSessions(DPSESSIONDESC2* desc, unsigned int timeout, void* callback,
                                       void* context, unsigned int flags) = 0;       // +0x34
    virtual int __stdcall GetCaps(void* caps, int flags) = 0;           // +0x38
    virtual void __stdcall s3c() = 0; virtual void __stdcall s40() = 0;
    virtual int __stdcall GetMessageCount(int id, unsigned int* count) = 0;          // +0x44
    virtual void __stdcall s48() = 0;
    virtual int __stdcall GetPlayerCaps(int id, void* caps, int flags) = 0;          // +0x4C
    virtual void __stdcall s50() = 0;
    virtual int __stdcall GetPlayerName(int id, void* name, unsigned int* size) = 0; // +0x54
    virtual int __stdcall GetSessionDesc(void* desc, unsigned int* size) = 0;        // +0x58
    virtual void __stdcall s5c() = 0;
    virtual int __stdcall Open(DPSESSIONDESC2* desc, unsigned int flags) = 0;        // +0x60
    virtual int __stdcall Receive(int* from, int* to, unsigned int flags, void* data, unsigned int* size) = 0; // +0x64
    virtual int __stdcall Send(int from, int to, unsigned int flags, void* data, unsigned int size) = 0;       // +0x68
    virtual void __stdcall s6c() = 0; virtual void __stdcall s70() = 0; virtual void __stdcall s74() = 0;
    virtual void __stdcall s78() = 0; virtual void __stdcall s7c() = 0; virtual void __stdcall s80() = 0;
    virtual void __stdcall s84() = 0; virtual void __stdcall s88() = 0; virtual void __stdcall s8c() = 0;
    virtual void __stdcall s90() = 0; virtual void __stdcall s94() = 0;
    virtual int __stdcall InitializeConnection(void* address, unsigned int flags) = 0;   // +0x98
    virtual void __stdcall s9c() = 0; virtual void __stdcall sa0() = 0; virtual void __stdcall sa4() = 0;
    virtual void __stdcall sa8() = 0; virtual void __stdcall sac() = 0; virtual void __stdcall sb0() = 0;
    virtual void __stdcall sb4() = 0; virtual void __stdcall sb8() = 0; virtual void __stdcall sbc() = 0;
    virtual void __stdcall sc0() = 0; virtual void __stdcall sc4() = 0; virtual void __stdcall sc8() = 0;
    virtual int __stdcall CancelMessage(int id, int flags) = 0;         // +0xCC
};

// IDirectPlayLobby2A (IID 0x62E428) and IDirectPlayLobby3A (IID 0x62E448)
class IDirectPlayLobby3A : public IDPUnknown {
public:
    virtual int __stdcall Connect(int flags, void* dp, void* outer) = 0;             // +0x0C
    virtual int __stdcall CreateAddress(void* provider, void* type, void* data, unsigned int size,
                                        void* address, unsigned int* addressSize) = 0;   // +0x10
    virtual void __stdcall s14() = 0; virtual void __stdcall s18() = 0; virtual void __stdcall s1c() = 0;
    virtual int __stdcall GetConnectionSettings(int app, void* data, unsigned int* size) = 0;          // +0x20
    virtual int __stdcall ReceiveLobbyMessage(int flags, int app, unsigned int* msgFlags,
                                              void* data, unsigned int* size) = 0;       // +0x24
    virtual void __stdcall s28() = 0;
    virtual int __stdcall SendLobbyMessage(int flags, int app, void* data, int size) = 0;              // +0x2C
    virtual int __stdcall SetConnectionSettings(int flags, int app, DPLCONNECTION* conn) = 0;          // +0x30
    virtual void __stdcall s34() = 0; virtual void __stdcall s38() = 0; virtual void __stdcall s3c() = 0;
    virtual void __stdcall s40() = 0; virtual void __stdcall s44() = 0;
    virtual int __stdcall WaitForConnectionSettings(int flags) = 0;     // +0x48
};

// The dplayx.dll import thunks.
extern "C" int __stdcall sub_5ECE44(void* provider, IDPUnknown** out, void* outer, void* data, unsigned int size); // DirectPlayLobbyCreateA
extern "C" int __stdcall sub_5ECE4A(void* provider, IDPUnknown** out, void* outer);       // DirectPlayCreate
extern "C" int __stdcall sub_5ECE50(void* callback, void* context);                       // DirectPlayEnumerateA
