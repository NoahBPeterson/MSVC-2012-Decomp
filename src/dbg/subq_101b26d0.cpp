// build: /GS
// Emits a module's build-info record into its debug section (dbg.obj).
struct tagMOD;
struct tagSYMBOL;
struct tagLOCBLK;
namespace CodeViewInfo { class BinaryAnnotation; }
extern "C" void __fastcall DbgEmitBuildInfo(tagMOD *mod);

namespace CPPCollectionClasses {
template<int N> class PooledMemoryAllocator {
public:
    static void Reset();
};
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
    friend void __fastcall ::DbgEmitBuildInfo(tagMOD *);
    void PadLastSubsection();
public:
    __forceinline V7DebugSSectionWriter(tagSYMBOL *sym) : DebugSSectionWriter(sym), lastSubsection(~0u) {}
    __forceinline ~V7DebugSSectionWriter() {}
    unsigned long AddSubsection(DebugSSubsection &);
};

class DebugSSymbols : public DebugSSubsection {
    int field_530, field_534, field_538;
public:
    DebugSSymbols();
    __forceinline ~DebugSSymbols() {}
    virtual void db_inlineSite(tagLOCBLK *, CodeViewInfo::BinaryAnnotation *);
    virtual void db_inlineSiteEnd();
    void db_buildinfo(unsigned long id);
protected:
    virtual void db_funcend();
};

}

struct tagMOD {
    char field_0[0x2c0];
    unsigned long field_2c0;
    char field_2c4[0x394 - 0x2c4];
    unsigned flags;                 // 0x394
};

extern "C" void __fastcall DbgEmitBuildInfo(tagMOD *mod);

tagSYMBOL *__fastcall symlook(unsigned long key, tagMOD *mod);

// @ 0x101b26d0 forced 0,1,2,5,8,11,14,6,7/3,4,9,10,12,13; shrinkwrap off
extern "C" void __fastcall DbgEmitBuildInfo(tagMOD *mod)
{
    if ((mod->flags & 0x1000) && mod->field_2c0) {
        PoolAlloc0::Reset();
        DebugInfoClasses::V7DebugSSectionWriter writer(symlook(7, mod));
        DebugInfoClasses::DebugSSymbols symbols;
        symbols.db_buildinfo(mod->field_2c0);
        writer.AddSubsection(symbols);
        writer.PadLastSubsection();
        writer.EmitSection();
    }
}
