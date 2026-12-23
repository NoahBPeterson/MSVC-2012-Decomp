// Emits the register symbol record of a variable: its type, register and name.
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
#include <string.h>
#pragma intrinsic(strlen)
#pragma pack(push, 1)
struct tagTYPE {
    char field_0[0x20];
    int kind;
};
struct tagSYMBOL {
    char field_0[0x2c];
    unsigned long type;
    char field_30[0x2f];
    tagTYPE *reg;
};
#pragma pack(pop)
char *und_name_aux(tagSYMBOL *, int, int);
extern const unsigned short g_10022368[];
namespace DebugInfoClasses {
class DebugSSymbols {
    void *vtable;
    int field_4;
    SymbolBuffer<1024> buffer;
    void db_regsym(tagSYMBOL *);
};
// @ 0x101beeb0 forced reg _length$1 edi
void DebugSSymbols::db_regsym(tagSYMBOL *sym)
{
    char *name = und_name_aux(sym, 0, 0);
    unsigned length = strlen(name) + 1;
    buffer.AppendWord(length + 8);
    buffer.AppendWord(0x1106);
    buffer.AppendDWord(sym->type);
    buffer.AppendWord(g_10022368[sym->reg->kind]);
    buffer.Append((const unsigned char *)name, length);
}
}
