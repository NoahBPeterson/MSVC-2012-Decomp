// Writes the debug records of a function's entry: procedure, frame, locals, call sites and separated blocks.
struct tagMOD { char field_0[0x394]; unsigned flags; };
struct tagSYMBOL;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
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
struct tagFUNC;
struct tagMOD;
namespace DebugInfoClasses {
class DebugSSymbols : public DebugSSubsection {
    int field_530, field_534, field_538;
public:
    DebugSSymbols();
    __forceinline ~DebugSSymbols() {}
    virtual void db_inlineSiteEnd();
    virtual void db_inlineSite(struct tagLOCBLK *, void *);
    void db_funcwalk(tagFUNC *);
    void db_entry(tagFUNC *, bool);
protected:
    virtual void db_funcend();
private:
    void db_procstart(tagSYMBOL *);
    void wmdb_procstart(tagSYMBOL *);
    void db_frameproc(tagSYMBOL *);
    void db_framecookie(tagSYMBOL *, long);
    int db_locals(tagSYMBOL *, int);
    void db_sepstart(tagSYMBOL *, tagSYMBOL *, long, long);
    void db_blockend();
};
}
#pragma intrinsic(strlen)
struct tagSEPBLOCK {
    tagSYMBOL *sym;
    int field_4;
    tagSEPBLOCK *next;
    int field_c;
    long size;
};
struct tagFUNC {
    tagSYMBOL *sym;
    char field_4[0x24];
    int field_28;
    char field_2c[0x3c];
    tagSYMBOL *cookie;
    char field_6c[0x78];
    unsigned flags;
    char field_e8[0x10];
    tagSEPBLOCK *sepBlocks;
};
struct ThreadState {
    char field_0[0x850];
    tagMOD *mod;                    // 0x850
    char field_854[0xdbd4 - 0x854];
    int lineBase;                   // 0xdbd4
    char field_dbd8[0xdccc - 0xdbd8];
    tagFUNC *func;                  // 0xdccc
    char field_dcd0[0x123f4 - 0xdcd0];
    int winmd;                      // 0x123f4
};
extern __declspec(thread) ThreadState tls_0;
void assert(const unsigned short *, int);
namespace DebugInfoClasses {
// @ 0x10119210 forced 0,1,2,3,4,5,7,8,9,12,14,15,17,18,20,13,10,11,6/16,19; frame align pad; conv ?db_framecookie@DebugSSymbols@DebugInfoClasses@@AAEXPAUtagSYMBOL@@J@Z dead=2; conv ?db_sepstart@DebugSSymbols@DebugInfoClasses@@AAEXPAUtagSYMBOL@@0JJ@Z dead=3
void DebugSSymbols::db_entry(tagFUNC *func, bool start)
{
    tagSYMBOL *sym = func->sym;
    if (!(sym->mod->flags & 0x1000))
        return;
    if (sym->storage != 4 || (sym->bits >> 5 & 0xf) != 5 && (sym->bits >> 5 & 0xf) != 3) {
        assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\dbg.cpp", 0x385);
        __assume(0);
    }
    if (start) {
        if (tls_0.winmd)
            wmdb_procstart(sym);
        else
            db_procstart(sym);
    }
    db_frameproc(sym);
    if ((((unsigned char *)&tls_0.mod->flags)[2] & 1) && func->cookie && !tls_0.winmd)
        db_framecookie(func->cookie, 0);
    tls_0.lineBase = tls_0.func->field_28;
    unsigned flags = tls_0.func->flags;
    if (!(flags & 0x80000) || !(flags & 0x20000))
        db_locals(sym, 0);
    db_funcwalk(func);
    db_funcend();
    for (tagSEPBLOCK *block = tls_0.func->sepBlocks; block; block = block->next) {
        db_sepstart(block->sym, sym, 0, block->size);
        db_blockend();
    }
}
}
