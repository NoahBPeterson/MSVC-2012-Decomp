// Writes the debug record of an attribute slot symbol: its offset, relocation, flags and name.
#include "accessors.h"
CHECKED_READ(flags)
// Emits the attributed slot symbol record of a variable, with a relocation to its slot.
#include <string.h>
#pragma intrinsic(strlen)
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x18];
    long offset;
    char field_1c[4];
    unsigned flags;
    char field_24[0x1b];
    unsigned char field_3f;
    char field_40[0x19];
    tagSYMBOL *slot;
};
#pragma pack(pop)
char *und_name_aux(tagSYMBOL *, int, int);
namespace CPPCollectionClasses {
template<int N> class PooledMemoryAllocator {};
template<class T, int N, class Alloc>
class Array {
public:
    void *data;
    unsigned length;
    unsigned size;
    char storage[N * sizeof(T)];
    unsigned count;
    void Append(const T *const, unsigned);
};
}
namespace DebugInfoClasses {
template<int N>
class SymbolBuffer : public CPPCollectionClasses::Array<unsigned char, N, CPPCollectionClasses::PooledMemoryAllocator<0> > {
public:
    void AppendWord(unsigned short);
    void AppendDWord(unsigned long);
};
}
namespace DebugInfoClasses {
class DebugSSubsection {
    int kind;
protected:
    SymbolBuffer<1024> buffer;
    void GenerateReloc(int, tagSYMBOL *, tagSYMBOL *);
};
static __forceinline int IsAddressTaken(unsigned flags)
{
    int taken = flags >> 13 & 1;
    if (!taken)
        return 0;
    return taken;
}
union SlotAttributes {
    unsigned short value;
    struct {
        unsigned short isParam : 1;
        unsigned short isAddressTaken : 1;
        unsigned short field_2 : 14;
    };
};
class DebugSSymbols : public DebugSSubsection {
    void db_attrSlotSym(tagSYMBOL *);
public:
    virtual void db_inlineSiteEnd();
};
// @ 0x101becc0 exact
void DebugSSymbols::db_attrSlotSym(tagSYMBOL *sym)
{
    char *name = und_name_aux(sym, 0, 1);
    unsigned length = strlen(name);
    ++length;
    buffer.AppendWord(length + 0x12);
    buffer.AppendWord(0x1120);
    buffer.AppendDWord(sym->offset);
    GenerateReloc(2, sym->slot, 0);
    buffer.AppendDWord(0);
    buffer.AppendDWord(0);
    buffer.AppendWord(0);
    SlotAttributes attributes;
    int isParam = (sym->field_3f & 0xe) == 6;
    attributes.value = 0;
    attributes.isParam = isParam;
    attributes.isAddressTaken = IsAddressTaken(Read_flags(sym));
    buffer.AppendWord(attributes.value);
    buffer.Append((const unsigned char *)name, length);
}
}
