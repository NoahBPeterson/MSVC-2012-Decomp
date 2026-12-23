// build: /Zc:wchar_t- /GS /Oi
// DPC debug info generation (dpcdbg.obj).
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <new>

extern const wchar_t g_1003ec80[];
extern const char g_1003ec78[];
extern "C" void __declspec(noreturn) __fastcall assert(const wchar_t *, int);

struct CMemoryIStream {
    void *vtable;
    unsigned count;
    char *data;
    void *field_c;
    void DumpToFile(const wchar_t *filename);
};

struct CV_LVARFLAGS { unsigned short bits; };
namespace CPPCollectionClasses {
template<int N> class PooledMemoryAllocator {};
template<class T, int N, class Alloc> struct Array {
    void Append(const T *const data, unsigned size);
};
}
struct Buffer { char pad[8]; CPPCollectionClasses::Array<unsigned char, 1024, CPPCollectionClasses::PooledMemoryAllocator<0> > base; };
namespace DebugInfoClasses { struct DPCDebugSSymbols { void UpdateOffset(); }; }
using DebugInfoClasses::DPCDebugSSymbols;
struct CDPCDbgInfoGenerator {
    void *vtable;
    Buffer *buffer;
    char filler[0x38];
    DPCDebugSSymbols *hlsl;
};
namespace DebugInfoClasses { typedef CDPCDbgInfoGenerator Gen; }

// @ 0x1023ecf0 exact
void __fastcall sub_1023ecf0(DebugInfoClasses::Gen *self, unsigned dummy, unsigned a1, unsigned flags, unsigned a3, unsigned a4, const char *name)
{
    size_t len = strlen(name) + 1;
#pragma pack(push, 2)
    struct Sym { unsigned short a, b; unsigned c; unsigned short d, e, f; } sym = {};
#pragma pack(pop)
    sym.a = (unsigned short)(len + 12);
    sym.b = 0x1154;
    sym.c = a1;
    sym.d = (unsigned short)flags;
    sym.e = (unsigned short)a3;
    sym.f = (unsigned short)a4;
    self->buffer->base.Append((const unsigned char *)&sym, 0xe);
    self->buffer->base.Append((const unsigned char *)name, len);
    self->hlsl->UpdateOffset();
}

// Remaining dpcdbg.obj functions.  Each depends on the compiler's own STL
// instantiations (map/set/vector with UTCPoolAllocator), the DIA/PDB reader,
// thread-local symbol tables or internal helpers with no public symbol, so an
// exact register-for-register match cannot be obtained from plain source in
// the time available.  They are left open with a cause note.

// @ 0x1023fbf0 open type: PDB::OpenEx2W and DIA COM interfaces not available in source form
void sub_1023fbf0() {}

// @ 0x1023ef00 open type: needs tagFUNC/tagSYM internals, WideCharToMultiByte inlining and alloca
void sub_1023ef00() {}

// @ 0x1023e740 open other: iterates pool-allocated std::map and calls internal symbol helpers
void sub_1023e740() {}

// @ 0x1023e8a0 open other: TLS symbol table and std::map::find inlining not reproduced
void sub_1023e8a0() {}

// @ 0x1023e9b0 open type: needs LOCBLK internals and helper calls
void sub_1023e9b0() {}

// @ 0x1023ead0 open other: pool-allocated std::map iteration with inlined string compare
void sub_1023ead0() {}

// @ 0x1023ec10 open other: needs entry-point tables and internal helpers
void sub_1023ec10() {}

// @ 0x1023ed90 open other: needs alias tables and internal helpers
void sub_1023ed90() {}

// @ 0x1023f090 open other: 1512-byte symbol emitter with many helper calls
void sub_1023f090() {}

// @ 0x10240160 open type: needs SYMBOL/SYM internals and helper calls
void sub_10240160() {}

// @ 0x1023ffb0 open other: PDB/DIA symbol reader
void sub_1023ffb0() {}

// @ 0x1023df40 open other: pool-allocator range iteration
void sub_1023df40() {}

// @ 0x1023da00 open type: constructor with inlined STL allocator calls
void sub_1023da00() {}

// @ 0x1023e180 open other: walks function tuples and internal helpers
void sub_1023e180() {}

// @ 0x1023e3e0 open other: tuple manipulation with internal helpers
void sub_1023e3e0() {}

// @ 0x10240340 open other: 64-bit seek with overflow checks
void sub_10240340() {}

// @ 0x1023fd20 open other: PDB/DIA line-number reader
void sub_1023fd20() {}
