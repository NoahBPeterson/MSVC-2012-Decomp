// build: /GS /EHs-c- /Zc:wchar_t-
// Writing the debug symbols of a symbol walk's symbols (emit.obj).
#include "context.h"
struct tagSYMBOL;
struct tagMOD;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct PooledMemoryAllocatorFreelist;
enum tagMEMPOOL;
extern "C" void __fastcall DbgEmitStringTable(tagMOD *mod);
extern "C" void __fastcall DbgEmitBuildInfo(tagMOD *mod);
extern "C" tagSYMBOL *__fastcall DbgGetDebugSSectionForSymbol(tagSYMBOL *sym, int);
void walk_syms_with_context(int all, void *context, void (*visit)(void *, tagSYMBOL *));
void freemem(tagMEMPOOL pool);
__declspec(noreturn) void assert(const unsigned short *file, int line);
// The functions of this file; none of them has a public name.
void sub_1005ee40(void *context, tagSYMBOL *sym);
void sub_1011d820(tagSYMBOL *sym, void *context);
void sub_100fdf80();

struct PooledMemoryAllocatorFreelist {
    PooledMemoryAllocatorFreelist *first, *next;
};

namespace CPPCollectionClasses {
template<int N> class PooledMemoryAllocator {
public:
    static PooledMemoryAllocatorFreelist *GetFreeListInstance(tagMEMPOOL);
};
// A buffer that starts out in storage of its own and moves to the pool when it grows.
template<class A> struct GrowableBuffer {
    void *data;
    unsigned length;
    unsigned size;
    unsigned char ownsBuffer;
    __forceinline ~GrowableBuffer()
    {
        if (ownsBuffer && data)
            ((char *)data)[-8] = 0;     // PooledMemoryAllocatorFreelist::used
    }
};
template<int Bytes, class A> struct Buffer : GrowableBuffer<A> {
    unsigned char storage[Bytes];
    __forceinline Buffer() 
    {
        this->ownsBuffer = 0;
        this->length = 0;
        this->size = Bytes;
        this->data = storage;
    }
    __forceinline ~Buffer() {}
};
template<class T, int N, class A> struct Array : Buffer<N * sizeof(T), A> {
    unsigned count;
    __forceinline Array() : count(0) {}
    __forceinline ~Array() {}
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
    __forceinline DebugSSubsection(int k) : kind(k) {}
    __forceinline ~DebugSSubsection() {}
};

struct DebugSSectionWriter {
    tagSYMBOL *section;
    SymbolBuffer<4096> bytes;
    CPPCollectionClasses::Buffer<1024, PoolAlloc0> relocations;
    unsigned relocationCount;
    DebugSSectionWriter(tagSYMBOL *);
    __forceinline ~DebugSSectionWriter() {}
    unsigned long EmitSection();
};

class V7DebugSSectionWriter : public DebugSSectionWriter {
    unsigned lastSubsection;
    V7DebugSSectionWriter *next;
    int field_1434;
    friend void ::sub_1005ee40(void *, tagSYMBOL *);
    friend void ::sub_1011d820(tagSYMBOL *, void *);
    friend void ::sub_100fdf80();
    void PadLastSubsection();
public:
    __forceinline V7DebugSSectionWriter(tagSYMBOL *sym) : DebugSSectionWriter(sym), lastSubsection(~0u) {}
    __forceinline ~V7DebugSSectionWriter() {}
    void Reset(tagSYMBOL *);
    unsigned long AddSubsection(DebugSSubsection &);
};

class ModFileHash {
public:
    void EmitFileHashes();
};

class DebugSSymbols : public DebugSSubsection {
    int field_530;
public:
    __forceinline DebugSSymbols(int k) : DebugSSubsection(k) {}
    __forceinline ~DebugSSymbols() {}
    virtual void db_inlineSiteEnd();
    virtual void db_inlineSite(struct tagLOCBLK *, void *);
    void db_symbol(tagSYMBOL *sym, bool);
protected:
    virtual void db_funcend();
};
class DebugSOptimizedCodeSymbols : public DebugSSymbols {
public:
    __forceinline DebugSOptimizedCodeSymbols() : DebugSSymbols(0xf1) {}
    __forceinline ~DebugSOptimizedCodeSymbols() {}
    virtual void db_inlineSiteEnd();
    virtual void db_inlineSite(struct tagLOCBLK *, void *);
protected:
    virtual void db_funcend();
};

}

struct tagMOD {
    tagMOD *next;
    void *context;                  // 0x04
    char field_8[0x380 - 8];
    DebugInfoClasses::ModFileHash *fileHashes;   // 0x380
    char field_384[0x394 - 0x384];
    unsigned flags;                 // 0x394
};
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *next;
    char field_4[4];
    tagMOD *mod;                    // 0x08
    char field_c[0x28];
    unsigned char kind;             // 0x34
    char field_35[0xc];
    unsigned char field_41;
};
#pragma pack(pop)

// The mask in a local keeps the original's `and`.
inline int Bit41(tagSYMBOL *sym)
{
    int bit = sym->field_41 & 1;
    if (!bit)
        return 0;
    return bit;
}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// @ 0x1005ee40 forced 0,2,3,4,19,20,5,13,16,1~,6,8,12,9,10,11/7,14,15,17,18; conv @DbgGetDebugSSectionForSymbol@8 dead=1
void sub_1005ee40(void *context, tagSYMBOL *sym)
{
    unsigned kind = sym->kind;
    if (kind == 1 && Bit41(sym))
        return;
    _ReadWriteBarrier();    // the original compares with 3 although the kind is known to be 1 here
    if (kind == 3)
        return;
    ((PooledMemoryAllocatorFreelist &)tlsContext.freeList690).first = 0;
    ((PooledMemoryAllocatorFreelist &)tlsContext.freeList690).next = 0;
    tlsContext.module = sym->mod;
    if (tlsContext.module && (sym->mod->flags & 0x1000)) {
        DebugInfoClasses::DebugSOptimizedCodeSymbols symbols;
        symbols.db_symbol(sym, false);
        if (symbols.bytes.count) {
            if (!context)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\emit.cpp", 0x3c7);
            DebugInfoClasses::V7DebugSSectionWriter *writer = (DebugInfoClasses::V7DebugSSectionWriter *)context;
            tagSYMBOL *section = DbgGetDebugSSectionForSymbol(sym, 0);
            if (section != writer->section) {
                if (writer->section) {
                    writer->PadLastSubsection();
                    writer->EmitSection();
                }
                writer->Reset(section);
            }
            writer->AddSubsection(symbols);
        }
    }
}
