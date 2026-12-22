// Writes the procedure-start record of a function, or a thunk record for a thunk.
#include <string.h>
struct tagMOD;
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
    int field_60[4];
    unsigned long debugStart;       // 0x70
    unsigned long debugEnd;         // 0x74
};
#pragma pack(pop)
namespace CPPCollectionClasses {
template<int N> class PooledMemoryAllocator {};
template<class A> struct GrowableBuffer {
    void *data;
    unsigned length;
    unsigned size;
    unsigned char ownsBuffer;
    void Append(const void *, unsigned, void **);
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
    void AppendWord(unsigned short);
    void AppendDWord(unsigned long);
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
protected:
    virtual void db_funcend();
private:
    void db_procinfo(tagSYMBOL *);
    void db_procstart(tagSYMBOL *);
    void db_thunk(tagSYMBOL *);
};
}
#pragma intrinsic(strlen)
char *__fastcall und_name_aux(tagSYMBOL *, int, int);
namespace DebugInfoClasses {
static __forceinline void PutByte(SymbolBuffer<1024> &buffer, const unsigned char &value)
{
    buffer.GrowableBuffer::Append(&value, 1, 0);
    buffer.count++;
}
static __forceinline void PutWord(SymbolBuffer<1024> &buffer, unsigned short word)
{
    const unsigned char *bytes = (const unsigned char *)&word;
    PutByte(buffer, bytes[0]);
    PutByte(buffer, bytes[1]);
}
static __forceinline void PutDWord(SymbolBuffer<1024> &buffer, unsigned long value)
{
    const unsigned short *words = (const unsigned short *)&value;
    PutWord(buffer, words[0]);
    PutWord(buffer, words[1]);
}
static __forceinline void PutBytes(SymbolBuffer<1024> &buffer, const void *data, unsigned size)
{
    buffer.GrowableBuffer::Append(data, size, 0);
    buffer.count += size;
}
}
namespace DebugInfoClasses {
static __forceinline void AppendDWord(SymbolBuffer<1024> &buffer, unsigned long value)
{
    const unsigned short *words = (const unsigned short *)&value;
    buffer.AppendWord(words[0]);
    buffer.AppendWord(words[1]);
}
}
struct tagMOD { char field_0[0x398]; unsigned char flags; };
struct tagFUNC { char field_0[0x6c]; unsigned long size; char field_70[0x76]; unsigned char flags; };
extern __declspec(thread) tagFUNC *tls_dccc;
extern __declspec(thread) tagMOD *tls_850;
class ValidateNoWorkerWrite;
template<class T, class P> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> EmitIDRefProcSym;
namespace DebugInfoClasses {
// @ 0x1011a1c0 forced 0,1,3,4,5,7,8,10,6,9/2
void DebugSSymbols::db_procstart(tagSYMBOL *sym)
{
    if ((tls_dccc->flags & 1) || ((tls_850->flags & 2) && (sym->bits & 0x20000))) {
        db_thunk(sym);
        return;
    }
    char *name = und_name_aux(sym, 0, 0);
    unsigned len = strlen(name) + 1;
    SymbolBuffer<1024> &buffer = bytes;
    buffer.AppendWord(len + 0x25);
    unsigned kind;
    if ((sym->bits & 0x1e0) == 0xa0)
        kind = EmitIDRefProcSym.value ? 0x1147 : 0x1110;
    else
        kind = EmitIDRefProcSym.value ? 0x1146 : 0x110f;
    buffer.AppendWord(kind);
    buffer.AppendWord(0);
    buffer.AppendWord(0);
    buffer.AppendWord(0);
    buffer.AppendWord(0);
    buffer.AppendWord(0);
    buffer.AppendWord(0);
    AppendDWord(buffer, tls_dccc->size);
    AppendDWord(buffer, sym->debugStart);
    AppendDWord(buffer, sym->debugEnd);
    db_procinfo(sym);
    PutBytes(buffer, name, len);
}
}
