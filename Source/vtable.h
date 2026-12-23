// SET_VTABLE(object, 62C1E0): a constructor or destructor body that stores its class's vtable by
// address. VC6 compiles the literal store the original has. The native build stores the table
// Scripts/native_data.py generates from the exe's: the same slots, each the native function.
#pragma once
#ifdef MATCHED_NATIVE
#define SET_VTABLE(p, va) do { extern void* g_vt_##va[]; *(void***)(p) = g_vt_##va; } while (0)
#else
#define SET_VTABLE(p, va) *(unsigned int*)(p) = 0x##va
#endif
// VDELETE(p): `delete p` for an object whose table is one of the exe's. VC6's slot 0 is the
// deleting destructor, called with 1; clang's delete would look for its own in another slot.
#ifdef MATCHED_NATIVE
#define VDELETE(p) ((p) ? (void)(*(void (***)(void*, int))(p))[0]((p), 1) : (void)0)
#else
#define VDELETE(p) delete (p)
#endif
// VDTOR(X) declares a virtual destructor in a class whose table is one of the exe's, VDEL(p)
// deletes through it: one slot as in VC6, where clang would use two and shift the ones after.
#ifdef MATCHED_NATIVE
#define VDTOR(X) virtual void* VDel_(int flags); ~X()
#define VDEL(p) ((p) ? (void)(p)->VDel_(1) : (void)0)
#else
#define VDTOR(X) virtual ~X()
#define VDEL(p) delete (p)
#endif
// DTOR_VTABLE(this, 62C1E0): first statement of a destructor whose class has its virtual functions
// declared: VC6 emits the store of the vtable itself, the native build needs the exe's table here.
#ifdef MATCHED_NATIVE
#define DTOR_VTABLE(p, va) SET_VTABLE(p, va)
#else
#define DTOR_VTABLE(p, va)
#endif
