// Finds or creates the debug section that holds the symbols of a symbol's section.
struct tagSYMBOL;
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
struct tagFUNC;
extern "C" tagSYMBOL *__fastcall DbgGetDebugSSectionForSymbol(tagSYMBOL *, int);
namespace DebugInfoClasses {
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
public:
    __forceinline V7DebugSSectionWriter(tagSYMBOL *sym) : DebugSSectionWriter(sym), lastSubsection(~0u) {}
    __forceinline ~V7DebugSSectionWriter() {}
    void db_signature();
    unsigned long AddSubsection(DebugSSubsection &);
private:
    void PadLastSubsection();
    friend tagSYMBOL *__fastcall ::DbgGetDebugSSectionForSymbol(tagSYMBOL *, int);
public:
    unsigned AppendWriterToDebugList(tagFUNC *);
};
}
struct tagMOD;
struct tagFUNC;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    char field_10[0x10];
    unsigned flags;                 // 0x20
    char field_24[0x10];
    unsigned char storage;          // 0x34
    char field_35[0x16];
    unsigned char selection;        // 0x4b
    char field_4c[0x12];
    tagSYMBOL *associated;          // 0x5e
    unsigned char kind;             // 0x62
    tagSYMBOL *debugSection;        // 0x63
};
#pragma pack(pop)
struct tagMOD { char field_0[0x2e8]; tagSYMBOL *debugSection; };
struct TLSSTATE { char field_0[0x6e4]; int inFunction; };
struct ThreadState {
    int field_0[2];
    TLSSTATE state;                 // 0x8
    char field_6f0[0xdccc - 0x6f0];
    tagFUNC *func;                  // 0xdccc
};
extern __declspec(thread) ThreadState tls_0;
tagSYMBOL *new_assocseg(tagSYMBOL *, tagSYMBOL *, int);
template<int Pool, class T, class A> T *Allocate(A &&a);
// @ 0x100ffae0 forced 0,1,2,3,4,5,6,8,15,7,9,10,11,13,14,12; conv ??_GV7DebugSSectionWriter@DebugInfoClasses@@QAEPAXI@Z dead=1; frame align pad; reg _mod$1 eax; order 2 9 < 7
extern "C" tagSYMBOL *__fastcall DbgGetDebugSSectionForSymbol(tagSYMBOL *sym, int)
{
    tagSYMBOL *seg = sym->storage == 9 ? sym : sym->segment;
    if (((sym->flags & 0x20) || (seg && seg->selection == 7)) && !(sym->flags & 0x20000000)) {
        if (seg->kind == 5)
            seg = seg->associated;
        tagSYMBOL *existing = seg->debugSection;
        if (existing)
            return existing;
        tagMOD *mod = sym->mod;
        tagSYMBOL *section = new_assocseg(seg, mod->debugSection, 5);
        tagSYMBOL *target = section;
        seg->debugSection = section;
        DebugInfoClasses::V7DebugSSectionWriter *writer = Allocate<0, DebugInfoClasses::V7DebugSSectionWriter>(target);
        __assume(writer != 0);
        writer->db_signature();
        TLSSTATE *state = &tls_0.state;
        if (state && state->inFunction)
            writer->AppendWriterToDebugList(tls_0.func);
        else {
            writer->PadLastSubsection();
            writer->EmitSection();
            delete writer;
        }
        return section;
    }
    return sym->mod->debugSection;
}
