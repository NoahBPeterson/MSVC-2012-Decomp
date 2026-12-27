// build: /Zc:wchar_t- /GS /Oi
// DPC debug info generation (dpcdbg.obj).
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <new>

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
namespace DebugInfoClasses {
class CDPCDbgInfoGenerator {
public:
    void *vtable;
    Buffer *buffer;
    char filler[0x38];
    DPCDebugSSymbols *hlsl;
protected:
    void GenerateGroupSharedLocalSym(unsigned long type, CV_LVARFLAGS flags, unsigned short slot, unsigned short offset,
                                     const char *name);
};
}

// @ 0x1023ecf0 exact
void DebugInfoClasses::CDPCDbgInfoGenerator::GenerateGroupSharedLocalSym(unsigned long type, CV_LVARFLAGS flags,
                                                                         unsigned short slot, unsigned short offset,
                                                                         const char *name)
{
    size_t len = strlen(name) + 1;
#pragma pack(push, 2)
    struct Sym {
        unsigned short length, kind;
        unsigned long type;
        CV_LVARFLAGS flags;
        unsigned short slot, offset;
    } sym = {};
#pragma pack(pop)
    sym.length = (unsigned short)(len + 12);
    sym.kind = 0x1154;
    sym.type = type;
    sym.flags = flags;
    sym.slot = slot;
    sym.offset = offset;
    buffer->base.Append((const unsigned char *)&sym, 0xe);
    buffer->base.Append((const unsigned char *)name, len);
    hlsl->UpdateOffset();
}
