// build: /Oi
#include <string.h>
struct tagSYMBOL;
char *und_name_aux(tagSYMBOL *, int, int);
struct tagFUNC {
    char field_0[0x6c];
    unsigned codeSize;
};
extern __declspec(thread) tagFUNC *tls_dccc;
namespace CPPCollectionClasses {
template<int Pool> class PooledMemoryAllocator;
template<class T, int N, class Alloc> class Array {
public:
    void Append(const T &);
    void Append(const T *const, unsigned);
};
}
namespace DebugInfoClasses {
using namespace CPPCollectionClasses;
template<int N> class SymbolBuffer : public Array<unsigned char, N, PooledMemoryAllocator<0> > {
public:
    void AppendWord(unsigned short);
    void AppendDWord(unsigned long);
};
class DebugSSubsection {
protected:
    unsigned field_0;
    void GenerateReloc(int, tagSYMBOL *, tagSYMBOL *);
};
class DebugHeader { unsigned field_0; };
class DebugSSymbols : public DebugHeader, public DebugSSubsection {
    SymbolBuffer<1024> buffer;
    void db_thunk(tagSYMBOL *);
};

// @ 0x10118a30 forced frame align pad
void DebugSSymbols::db_thunk(tagSYMBOL *sym)
{
    char *name = und_name_aux(sym, 0, 1);
    unsigned length = strlen(name) + 1;
    buffer.AppendWord(length + 23);
    buffer.AppendWord(0x1102);
    buffer.AppendDWord(0);
    buffer.AppendDWord(0);
    buffer.AppendDWord(0);
    GenerateReloc(0, sym, 0);
    buffer.AppendDWord(0);
    buffer.AppendWord(0);
    buffer.AppendWord(tls_dccc->codeSize);
    // The byte argument reuses the aligned symbol parameter slot.
    {
        __declspec(align(4)) unsigned char ordinal = 3;
        buffer.Append(ordinal);
    }
    buffer.Append((const unsigned char *)name, length);
}
}
