// build: /Zc:wchar_t- /GS
// Functions of batch 191.
#include "imeta.h"

struct tagCORSIG {
    unsigned long size;
    unsigned char data[1];
};

int __fastcall sub_101ee7c0(unsigned long);
unsigned long __fastcall IMetaSkipSigModifier(const unsigned char *, unsigned long);
unsigned long __fastcall IMetaSkipSubSignature(const unsigned char *, unsigned long);
unsigned long __fastcall IMetaGetTypeSig(const unsigned char *, unsigned long, tagCORSIG **, int);
int __fastcall IMetaConvertCorElemType(tagCILMETASCOPE *, const unsigned char *, unsigned long,
    unsigned int *, unsigned int *, int *);

// ---------------------------------------------------------------------------
// DbgInitModuleDebugInfo (dbg.obj): build the module's debug sections.
// ---------------------------------------------------------------------------

struct tagSYMBOL;
struct tagMOD;
extern "C" void __fastcall DbgInitModuleDebugInfo(tagMOD *);

namespace CPPCollectionClasses {

template<int N>
class PooledMemoryAllocator {
public:
    static void __fastcall Reset();
};

template<class Alloc>
class StringTable;

// A pool block's header; the payload follows it.
struct PoolHeader {
    void *field_0;                     // +0
    PoolHeader *next;                  // +4
    unsigned char used;                // +8
    unsigned char field_9;
    unsigned short field_a;
    unsigned size;                     // +0xc
};

template <class Alloc>
struct GrowableBuffer {
    void *data;                        // +0
    unsigned length;                   // +4
    unsigned size;                     // +8
    unsigned char ownsBuffer;          // +0xc
    __forceinline ~GrowableBuffer()
    {
        if (ownsBuffer && data)
            ((PoolHeader *)data - 1)->used = 0;
    }
};

template<int Bytes, class Alloc>
class Buffer : public GrowableBuffer<Alloc> {
    unsigned char storage[Bytes];
public:
    __forceinline ~Buffer() {}
};

template<class T, int N, class Alloc>
class Array : public Buffer<N * sizeof(T), Alloc> {
    unsigned count;
public:
    Array() : count(0) {}
    __forceinline ~Array() {}
};

}

namespace DebugInfoClasses {

using CPPCollectionClasses::Array;
using CPPCollectionClasses::Buffer;
using CPPCollectionClasses::GrowableBuffer;
using CPPCollectionClasses::PooledMemoryAllocator;

typedef PooledMemoryAllocator<0> PoolAlloc0;
typedef PooledMemoryAllocator<4> PoolAlloc4;

class ModFileHash;

template<int N>
class SymbolBuffer : public Array<unsigned char, N, PoolAlloc0> {
public:
    void AppendDWord(unsigned long);
};

struct Relocation {
    int kind;
    unsigned offset;
    tagSYMBOL *symbol, *target;
};

class DebugSSubsection {
    int kind;
protected:
    SymbolBuffer<1024> bytes;
    Array<Relocation, 16, PoolAlloc0> relocations;
public:
    DebugSSubsection(int);
    __forceinline ~DebugSSubsection() {}
};

class DebugSSymbols : public DebugSSubsection {
public:
    DebugSSymbols();
    void db_objname(tagMOD *);
    void db_compile3(tagMOD *);
    void db_envblock(tagMOD *);
    virtual void db_inlineSiteEnd();
    char field_530[0xc];
    __forceinline ~DebugSSymbols() {}
};

struct DebugSSectionWriter {
    tagSYMBOL *section;                // +0
    SymbolBuffer<4096> bytes;          // +4
    Buffer<1024, PoolAlloc0> relocations;   // +0x1018
    unsigned relocationCount;          // +0x1428
    __forceinline DebugSSectionWriter(tagSYMBOL *);
    unsigned long EmitSection();
    __forceinline ~DebugSSectionWriter() {}
};

class V7DebugSSectionWriter : public DebugSSectionWriter {
    unsigned long lastSubsection;      // +0x142c
    V7DebugSSectionWriter *next;       // +0x1430
    unsigned long field_1434;          // +0x1434
public:
    __forceinline V7DebugSSectionWriter(tagSYMBOL *sym)
        : DebugSSectionWriter(sym), lastSubsection(~0u) {}
    __forceinline ~V7DebugSSectionWriter() {}
    void db_signature();
    unsigned long AddSubsection(DebugSSubsection &);
private:
    void PadLastSubsection();
    friend void __fastcall ::DbgInitModuleDebugInfo(tagMOD *);
};

}

template<int Pool, class T>
T *__fastcall Allocate();

extern "C" void __fastcall DbgEmitAllFileNames();

// The module record, as far as the debug-section setup reads it.
struct tagMOD {
    char field_0[0x2e8];
    tagSYMBOL *field_2e8;               // +0x2e8
    char field_2ec[0x37c - 0x2ec];
    void *field_37c;                    // +0x37c
    void *field_380;                    // +0x380
    char field_384[0x394 - 0x384];
    unsigned long flags_394;           // +0x394
};

// @ 0x100ff920 open 91% frame: the original's frame is 4 bytes larger (an alignment pad) and its block order is the profiled one; db_envblock's argument is pushed from ecx there.
void __fastcall DbgInitModuleDebugInfo(tagMOD *mod)
{
    CPPCollectionClasses::PooledMemoryAllocator<0>::Reset();
    mod->field_37c = Allocate<5, CPPCollectionClasses::StringTable<CPPCollectionClasses::PooledMemoryAllocator<4> > >();
    mod->field_380 = Allocate<5, DebugInfoClasses::ModFileHash>();
    DebugInfoClasses::V7DebugSSectionWriter writer(mod->field_2e8);
    DebugInfoClasses::DebugSSymbols symbols;
    symbols.db_objname(mod);
    symbols.db_compile3(mod);
    if (mod->flags_394 & 0x1000) {
        symbols.db_envblock(mod);
        DbgEmitAllFileNames();
    }
    writer.db_signature();
    writer.AddSubsection(symbols);
    writer.PadLastSubsection();
    writer.EmitSection();
}
