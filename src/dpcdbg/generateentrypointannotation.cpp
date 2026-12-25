// build: /GS
// Writes the annotation that marks the entry point of the shader.
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned, unsigned long, const wchar_t *, int, char *, int, const char *, int *);
#include <malloc.h>
#include <map>
#include "pool.h"
struct tagSYMBOL;
namespace CPPCollectionClasses {
template <int N> class PooledMemoryAllocator;
template <class T, int N, class Alloc> struct Array {
    char *data;
    unsigned size;
    unsigned capacity;
    bool owns;
    T storage[N];
    unsigned count;
    void Append(const T *const, unsigned);
};
}
typedef CPPCollectionClasses::Array<unsigned char, 1024, CPPCollectionClasses::PooledMemoryAllocator<0> > ByteArray;
namespace DebugInfoClasses {
class CDPCDbgInfoGenerator;
class DebugSSubsection {
    int field_0;
public:
    ByteArray buffer;
protected:
    void GenerateReloc(int, tagSYMBOL *, tagSYMBOL *);
    friend class CDPCDbgInfoGenerator;
};
struct Symbols {
    void *vtable;
    DebugSSubsection section;
};
struct DPCDebugSSymbols { void UpdateOffset(); };
typedef std::map<unsigned, long, std::less<unsigned>,
                 UTCPoolAllocator<8, std::pair<unsigned, long> > > SymTagMap;
struct tagFUNC { tagSYMBOL *sym; };
struct AnnotationRecord {
    unsigned short length;
    unsigned short kind;
    unsigned long offset;
    unsigned short segment;
    unsigned short count;
    unsigned char strings[1];
};
class CDPCDbgInfoGenerator {
    void *vtable;
    Symbols *syms;
    char field_8[0xc];
    tagFUNC *func;
    char field_18[0x28];
    DPCDebugSSymbols *dpcSymbols;
    char field_44[8];
    SymTagMap *symTags;
    char field_50[8];
    unsigned long entryPoint;

public:
    void GenerateEntryPointAnnotation();
};
}
extern const wchar_t g_1003ece0[];
namespace DebugInfoClasses {
// @ 0x1023ec10 exact
void CDPCDbgInfoGenerator::GenerateEntryPointAnnotation()
{
    if (entryPoint) {
        int size = WideCharToMultiByte(65001, 0, g_1003ece0, -1, 0, 0, 0, 0);
        char *text = (char *)_alloca(size);
        WideCharToMultiByte(65001, 0, g_1003ece0, -1, text, size, 0, 0);
        int length = size + 1;                      // with the end of the text
        AnnotationRecord record;
        record.length = length + 10;
        record.kind = 0x1019;
        record.offset = entryPoint;
        record.segment = 0;
        record.count = 1;
        syms->section.buffer.Append((const unsigned char *)&record, 4);
        syms->section.GenerateReloc(0, func->sym, 0);
        syms->section.buffer.Append((const unsigned char *)&record.offset, 8);
        syms->section.buffer.Append((const unsigned char *)text, length);
        dpcSymbols->UpdateOffset();
    }
}
}
