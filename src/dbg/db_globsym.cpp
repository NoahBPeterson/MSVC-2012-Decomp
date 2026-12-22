// Writes the debug record of a global data symbol with its undecorated name.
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
namespace DebugInfoClasses {
class DebugSSymbols : public DebugSSubsection {
public:
    virtual void db_inlineSiteEnd();
private:
    void db_globsym(tagSYMBOL *, tagSYMBOL *, long);
};
}
#pragma intrinsic(strlen)
char *__fastcall und_name_aux(tagSYMBOL *, int, int);
namespace DebugInfoClasses {
// @ 0x101b1960 forced 0,1,2,3,5,8,4,9/6,7; frame align on; reg _kind$1 ecx
void DebugSSymbols::db_globsym(tagSYMBOL *sym, tagSYMBOL *target, long type)
{
    char *name = und_name_aux(sym, 0, 0);
    unsigned len = strlen(name) + 1;
    bytes.AppendWord(len + 12);
    unsigned short kind = 0x110d;
    if (sym->storage == 1 && (sym->flags & 0x1000))
        kind = 0x1113;
    if ((sym->flags & 0x200000) && (sym->flags & 0x1000000)) {
        bytes.AppendWord(0x111d);
        GenerateReloc(2, target, 0);
        bytes.AppendDWord(0);
    } else {
        bytes.AppendWord(kind);
        bytes.AppendDWord(sym->field_24[2]);
        GenerateReloc(0, target, 0);
    }
    bytes.AppendDWord(type);
    bytes.AppendWord(0);
    bytes.Append((unsigned char *)name, len);
}
}
