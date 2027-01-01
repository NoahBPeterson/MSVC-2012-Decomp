// Writes the debug record of a local static data symbol and marks it as described.
#include <string.h>
#include "fesymbol.h"
struct tagMOD;
struct tagSYMBOL;
struct initil;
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
namespace DebugInfoClasses {
class DebugSSymbols : public DebugSSubsection {
public:
    virtual void db_inlineSiteEnd();
private:
    void db_locsym(tagSYMBOL *, tagSYMBOL *, long);
public:
    static char *__fastcall GetLocalStaticSymName(tagSYMBOL *);
};
}
#pragma intrinsic(strlen)
namespace DebugInfoClasses {
// @ 0x101b3120 forced 0,1,2,3,4,5,8,9,10,11/6,7; frame align on
void DebugSSymbols::db_locsym(tagSYMBOL *sym, tagSYMBOL *target, long type)
{
    char *name = GetLocalStaticSymName(sym);
    unsigned len = strlen(name) + 1;
    bytes.AppendWord(len + 12);
    unsigned short kind = sym->storage == 1 && (sym->flags & 0x1000) ? 0x1112 : 0x110c;
    if ((sym->flags & 0x200000) && (sym->flags & 0x1000000)) {
        bytes.AppendWord(0x111c);
        GenerateReloc(2, target, 0);
        bytes.AppendDWord(sym->field_4d);
    } else {
        bytes.AppendWord(kind);
        bytes.AppendDWord(sym->type_2c);
        GenerateReloc(0, target, 0);
    }
    bytes.AppendDWord(type);
    bytes.AppendWord(0);
    bytes.Append((unsigned char *)name, len);
    if (sym->storage == 1)
        sym->field_41 |= 1;
}
}
