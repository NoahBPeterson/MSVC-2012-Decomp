// build: /EHs-c- /GS
// Writes the module's file checksums as a subsection of the debug section.
#include "fesymbol.h"
#include "context.h"
struct tagMOD;
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
namespace CPPCollectionClasses {
template<int N> class PooledMemoryAllocator {};
template<class A> struct GrowableBuffer {
    void *data;
    unsigned length;
    unsigned size;
    unsigned char ownsBuffer;
    __forceinline ~GrowableBuffer()
    {
        if (ownsBuffer && data)
            ((char *)data)[-8] = 0;
    }
};
template<int Bytes, class A> struct Buffer : GrowableBuffer<A> {
    unsigned char storage[Bytes];
    __forceinline ~Buffer() {}
};
template<class T, int N, class A> struct Array : Buffer<N * sizeof(T), A> {
    unsigned count;
    __forceinline ~Array() {}
    void Append(const T &item);
    void Append(const T items[], unsigned n);
};
}
typedef CPPCollectionClasses::PooledMemoryAllocator<0> PoolAlloc0;
namespace DebugInfoClasses {
template<int N> class SymbolBuffer : public CPPCollectionClasses::Array<unsigned char, N, PoolAlloc0> {
public:
    __forceinline ~SymbolBuffer() {}
};
struct Relocation {
    int kind;
    unsigned offset;
    tagSYMBOL *symbol, *target;
};
class DebugSSubsection {
public:
    int kind;
    SymbolBuffer<1024> bytes;
    CPPCollectionClasses::Array<Relocation, 16, PoolAlloc0> relocations;
    __forceinline ~DebugSSubsection() {}
};
}
namespace DebugInfoClasses {
struct DebugSSectionWriter {
    tagSYMBOL *section;
    SymbolBuffer<4096> bytes;
    CPPCollectionClasses::Buffer<1024, PoolAlloc0> relocations;
    unsigned relocationCount;
    DebugSSectionWriter(tagSYMBOL *);
    __forceinline ~DebugSSectionWriter() {}
};
class V7DebugSSectionWriter : public DebugSSectionWriter {
    unsigned lastSubsection;
    V7DebugSSectionWriter *next;
    int field_1434, field_1438;
public:
    __forceinline V7DebugSSectionWriter(tagSYMBOL *sym) : DebugSSectionWriter(sym), lastSubsection(~0u) {}
    __forceinline ~V7DebugSSectionWriter() {}
    void WriteSubsection(int, const void *, unsigned);
};
}
struct tagMOD { char field_0[0x2e8]; tagSYMBOL *debugSection; };
namespace DebugInfoClasses {
class ModFileHash {
    SymbolBuffer<4096> bytes;
public:
    void EmitFileHashes();
};
// @ 0x1018c190 forced 0,3,6/1,2,4,5; spill t260; shrinkwrap off; prio t259 last
void ModFileHash::EmitFileHashes()
{
    V7DebugSSectionWriter writer(tlsContext.module->debugSection);
    writer.WriteSubsection(0xf4, bytes.data, bytes.count);
}
}
