// build: ltcg /Oy /GS
// One function's symbol and line subsections into its debug section (dbg.obj):
// resets the pool-zero freelist, allocates the section writer for the function's
// symbol, emits either the plain or the optimized-code symbols, then the lines,
// and patches the function's frame position with the emitted sizes.
struct tagSYMBOL;
struct tagFUNC;
struct tagMOD;
enum tagMEMPOOL;

struct tagSYMBOL {
    char field_0[8];
    tagMOD *mod;                    // 0x08
    char field_c[0x70];
    unsigned long framepos;         // 0x7c
};
struct tagFUNC {
    tagSYMBOL *sym;                 // 0
};
struct tagMOD {
    char field_0[0x394];
    unsigned flags;                 // 0x394
};

struct PooledMemoryAllocatorFreelist {
    void *field_0;                  // +0
    void *next;                     // +4
};
extern __declspec(thread) PooledMemoryAllocatorFreelist tls_690;

namespace CPPCollectionClasses {
template<int N> class PooledMemoryAllocator;
template<int N>
class PooledMemoryAllocator {
public:
    static PooledMemoryAllocatorFreelist *GetFreeListInstance(tagMEMPOOL);
};
// The body stays visible so LTCG drops the unused pool argument at the call.
template<int N>
__declspec(noinline) PooledMemoryAllocatorFreelist *PooledMemoryAllocator<N>::GetFreeListInstance(tagMEMPOOL)
{
    return &tls_690;
}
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
using CPPCollectionClasses::Array;
template<int N> class SymbolBuffer : public Array<unsigned char, N, PoolAlloc0> {
public:
    __forceinline ~SymbolBuffer() {}
};
struct Relocation { int kind; unsigned offset; tagSYMBOL *symbol, *target; };
class DebugSSubsection {
public:
    int kind;
    SymbolBuffer<1024> bytes;
    Array<Relocation, 16, PoolAlloc0> relocations;
    DebugSSubsection(int);
    __forceinline ~DebugSSubsection() {}
};
class V7DebugSSectionWriter;
class DebugSSymbols : public DebugSSubsection {
public:
    DebugSSymbols();
    __forceinline ~DebugSSymbols() {}
    virtual void db_inlineSiteEnd();
    void db_entry(tagFUNC *, bool);
    char field_530[8];
};
class DebugSOptimizedCodeSymbols : public DebugSSymbols {
public:
    __forceinline ~DebugSOptimizedCodeSymbols() {}
    virtual void db_inlineSiteEnd();
    void db_entry(tagFUNC *);
};
class V7DebugSSectionWriter {
public:
    unsigned long AddSubsection(DebugSSubsection &);
    unsigned AppendWriterToDebugList(tagFUNC *);
};
struct CV_Line_t { unsigned long offset, flags; };
struct CV_Column_t { unsigned short start, end; };
class DebugSLines : public DebugSSubsection {
    char field_530[12];
    unsigned long file;
    unsigned lineCount, blockSize;
    Array<CV_Line_t, 256, PoolAlloc0> lines;
    Array<CV_Column_t, 256, PoolAlloc0> columns;
    unsigned field_1170, field_1174, field_1178, field_117c;   // the last ones are only known by the size
public:
    DebugSLines();
    ~DebugSLines();
    void db_lines(V7DebugSSectionWriter &, tagFUNC *, unsigned long);
};
}

template<class T, class Policy> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern AccessControlled<int, ValidateNoWorkerWrite> OptCodeDebugOn;
extern AccessControlled<int, ValidateNoWorkerWrite> OptCodeDebugOff;

// The thread's state, laid out so that this file's own link gives the original's offsets.
struct ThreadState {
    char field_0[0xdcf4];
    int field_dcf4;
    char field_dcf8[0xec70 - 0xdcf8];
    int field_ec70;
    char field_ec74[0x123f4 - 0xec74];
    int field_123f4;
};
__declspec(thread) ThreadState tls_0;

extern "C" tagSYMBOL *__fastcall DbgGetDebugSSectionForSymbol(tagSYMBOL *, int);
template<int Pool, class T, class A> T *Allocate(A &&a);

// @ 0x1011d910 forced 0,26,1,12,15,19,21,22,23,24,25,2,16,17,18,13,14,20/3,4,5,6,7,8,9,10,11; frame align on; conv ?db_lines@DebugSLines@DebugInfoClasses@@QAEXAAVV7DebugSSectionWriter@2@PAUtagFUNC@@K@Z dead=3; conv @DbgGetDebugSSectionForSymbol@8 dead=1
extern "C" void __fastcall DbgGenerateDebugInfoForFunc(tagFUNC *f)
{
    PoolAlloc0::GetFreeListInstance((tagMEMPOOL)0)->field_0 = 0;
    PoolAlloc0::GetFreeListInstance((tagMEMPOOL)0)->next = 0;
    tagSYMBOL *e = f->sym;
    if (!(e->mod->flags & 0x1000))
        return;
    tagSYMBOL *section = DbgGetDebugSSectionForSymbol(e, 0);
    DebugInfoClasses::V7DebugSSectionWriter *w =
        Allocate<0, DebugInfoClasses::V7DebugSSectionWriter>(section);
    unsigned long off;
    if (tls_0.field_dcf4 == 0 || OptCodeDebugOn.value == 0 || FWvmSafe.value != 0 ||
        tls_0.field_ec70 != 0 || tls_0.field_123f4 != 0 || OptCodeDebugOff.value != 0) {
        DebugInfoClasses::DebugSSymbols syms;
        syms.db_entry(f, true);
        off = w->AddSubsection(syms);
    } else {
        DebugInfoClasses::DebugSOptimizedCodeSymbols syms;
        syms.db_entry(f);
        off = w->AddSubsection(syms);
    }
    if (off == 0)
        e->framepos = 0;
    else if (e->framepos != 0)
        e->framepos += off;
    DebugInfoClasses::DebugSLines lines;
    lines.db_lines(*w, f, 0);
    off = w->AppendWriterToDebugList(f);
    if (e->framepos != 0)
        e->framepos += off;
}
