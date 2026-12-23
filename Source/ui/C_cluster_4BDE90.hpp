// C_cluster_4BDE90 — TRegistry, the registry-key wrapper (the app object's +0x1D4 member,
// also the global 0x66451C): the HKLM / HKCU / read-only HKLM keys at +0x00/+0x04/+0x08 and
// the 255-byte value buffer at +0x10. Structure pass 4 folded the per-entry-point views
// (TRegistry, TRegistry, TRegistry, TRegistry, TRegistry here; T6251Reg, T4EE340Reg, T446EA0Reg,
// T4D6120Reg, T4F0D70Reg, T4302F0Reg in the callers) into this one class.
#pragma once
#include "ptrint.h"

class TRegistry {
public:
    void* hklm_00;                 // +0x00 HKLM key (also the RegCreateKeyExA out pointer = this)
    void* hkcu_04;                 // +0x04 HKCU key
    void* hklmRead_08;             // +0x08 HKLM read-only key
    int disposition_0c;            // +0x0C RegCreateKeyExA disposition
    char value_10[0x100];          // +0x10 value buffer (ReadString returns it)

    TRegistry(const char* key);                                            // 0x4BDE90 open the three keys
    ~TRegistry();                                                          // 0x4BDF10 close them
    int WriteInt_4BDF50(int user, const char* name, PTRINT value);            // 0x4BDF50 REG_DWORD (user: HKCU)
    int WriteString_4BDFB0(int user, const char* name, const char* value, int len);  // 0x4BDFB0 REG_SZ
    char* ReadString_4BE010(int user, const char* name);                   // 0x4BE010 value_10 or 0
    int ReadInt_4BE080(int user, const char* name);                        // 0x4BE080 the DWORD or -1
};
