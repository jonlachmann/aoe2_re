// guest_ptr.hpp — GPTR(T): a pointer field of a guest-layout object.
//
// Under VC6 it is a plain T* (codegen unchanged). Under the native matched
// build (MATCHED_NATIVE, 64-bit host) it stays 4 bytes so the fields after it
// keep their guest offsets; reads go through ADDR(). Use it for pointer fields
// of objects the native host builds with the guest layout (raw-offset ctors).
#pragma once
#include "ptrint.h"

#ifdef MATCHED_NATIVE
#include "matched_mem.h"

template <class T>
struct GuestPtr32 {
    UPTRINT va;
    T* get() const { return (T*)ADDR(va); }
    T* operator->() const { return get(); }
    operator T*() const { return get(); }
    // Null store (`p = 0;`) in bodies that build natively.
    GuestPtr32& operator=(int null_va) { va = (unsigned int)null_va; return *this; }
};
#define GPTR(T) GuestPtr32<T>
#else
#define GPTR(T) T*
#endif
