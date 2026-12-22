// Writes the record of a code label, skipping labels inside the current function that are not marked.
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
protected:
    void GenerateReloc(int, tagSYMBOL *, tagSYMBOL *);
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
    void db_label(tagSYMBOL *);
};
}
#pragma intrinsic(strlen)
char *__fastcall und_name_aux(tagSYMBOL *, int, int);
struct tagFUNC { tagSYMBOL *sym; char field_4[0x68]; unsigned long size; };
extern __declspec(thread) tagFUNC *tls_dccc;
char *__fastcall namestring2(tagSYMBOL *, unsigned char);
namespace DebugInfoClasses {
static __forceinline void AppendByte(SymbolBuffer<1024> &buffer, unsigned char value) { buffer.Append(value); }
// @ 0x10118b00 forced 0,1,5,6,8,9,10,11,2,3,4~/7; frame align pad
void DebugSSymbols::db_label(tagSYMBOL *sym)
{
    unsigned char flags = 0;
    if (sym->field_47[0] & 2)
        flags = 0x10;
    else {
        tagFUNC *func = tls_dccc;
        tagSYMBOL *start = func->sym;
        if (sym->segment == start->segment
            && ((unsigned)sym->offset < (unsigned)start->offset || (unsigned)sym->offset >= start->offset + func->size))
            return;
    }
    char *name = sym->field_35 ? namestring2(sym, 0) : und_name_aux(sym, 0, 1);
    unsigned len = strlen(name) + 1;
    bytes.AppendWord(len + 9);
    bytes.AppendWord(0x1105);
    GenerateReloc(0, sym, 0);
    bytes.AppendDWord(0);
    bytes.AppendWord(0);
    AppendByte(bytes, flags);
    bytes.Append((unsigned char *)name, len);
}
}
