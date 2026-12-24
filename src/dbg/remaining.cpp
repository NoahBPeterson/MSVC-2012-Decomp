// Writes the start record of a managed procedure (S_GMANPROC or S_LMANPROC).
// build: /Oi
#include <string.h>
struct tagSYMBOL;
char *und_name_aux(tagSYMBOL *, int, int);
class BottomUpInformation {
public:
    bool get_ipIsNoReturn();
};
struct tagFUNCINFO {
    char field_0[0x50];
    BottomUpInformation bottomUp;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x10];
    unsigned char storage;          // 0x34
    char field_35[6];
    unsigned bits;                  // 0x3b
    char field_3f[0x19];
    tagFUNCINFO *info;              // 0x58
    unsigned field_5c;
    char field_60[0x10];
    unsigned long debugStart;       // 0x70
    unsigned long debugEnd;         // 0x74
};
#pragma pack(pop)
struct tagFUNC {
    tagSYMBOL *sym;
    char field_4[0x68];
    unsigned long codeSize;         // 0x6c
    char field_70[0x74];
    unsigned field_e4 : 16;
    unsigned isThunk : 1;
    unsigned field_e6 : 2;
    unsigned returns : 1;
    unsigned field_e6_4 : 12;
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
    void wmdb_procstart(tagSYMBOL *);
};

static __forceinline bool IsNoReturn(tagSYMBOL *function)
{
    if (function->flags & 0x80)
        return true;
    if (function->storage == 4 && (function->bits & 0x8000)) {
        tagFUNCINFO *info = function->info;
        if (info->bottomUp.get_ipIsNoReturn())
            return true;
    }
    return false;
}

// @ 0x101bf140 forced reg _sym$1 ebx; prio _sym$1 first; reg s12 ecx
void DebugSSymbols::wmdb_procstart(tagSYMBOL *sym)
{
    char *name = und_name_aux(sym, 0, tls_dccc->isThunk);
    unsigned length = strlen(name) + 1;
    buffer.AppendWord(length + 0x27);
    buffer.AppendWord((sym->bits & 0x1e0) == 0xa0 ? 0x112a : 0x112b);
    buffer.AppendDWord(0);
    buffer.AppendDWord(0);
    buffer.AppendDWord(0);
    buffer.AppendDWord(tls_dccc->codeSize);
    buffer.AppendDWord(sym->debugStart);
    buffer.AppendDWord(sym->debugEnd);
    GenerateReloc(2, sym, 0);
    buffer.AppendDWord(0);
    GenerateReloc(0, sym, 0);
    buffer.AppendDWord(0xc);
    buffer.AppendWord(0);
    unsigned char flags = 0;
    tagFUNC *func = tls_dccc;
    if (!func->returns && IsNoReturn(func->sym))
        flags = 8;                  // CV_PFLAG_NEVER
    if (sym->field_5c & 0x800000)
        flags |= 0x40;              // CV_PFLAG_NOINLINE
    {
        __declspec(align(4)) unsigned char byte = flags;
        buffer.Append(byte);
    }
    buffer.AppendWord(0);
    buffer.Append((const unsigned char *)name, length);
}
}
