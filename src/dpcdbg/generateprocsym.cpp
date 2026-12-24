// build: /GS
// Writes the procedure record of the shader: its name is the module's GUID.
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned, unsigned long, const wchar_t *, int, char *, int, const char *, int *);
#include <malloc.h>
struct tagSYMBOL {
    char field_0[0x2c];
    unsigned long type;                             // +0x2c
    char field_30[0x40];
    unsigned long debugStart;                       // +0x70
    unsigned long debugEnd;                         // +0x74
};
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
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> EmitIDRefProcSym;
void sub_1023f940(wchar_t *name);                   // the module's GUID as an identifier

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
struct tagFUNC {
    tagSYMBOL *sym;
    char field_4[0x68];
    unsigned long length;                           // +0x6c
};
#pragma pack(push, 1)
struct PROCSYM32 {
    unsigned short reclen;
    unsigned short rectyp;
    unsigned long pParent;
    unsigned long pEnd;
    unsigned long pNext;
    unsigned long len;
    unsigned long DbgStart;
    unsigned long DbgEnd;
    unsigned long typind;
    unsigned long off;
    unsigned short seg;
    unsigned char flags;
    unsigned char name[1];
};
#pragma pack(pop)
class CDPCDbgInfoGenerator {
    void *vtable;
    Symbols *syms;                                  // +4
    char field_8[0xc];
    tagFUNC *func;                                  // +0x14
    char field_18[0x28];
    DPCDebugSSymbols *dpcSymbols;                   // +0x40
public:
    void GenerateProcSym();
};

// @ 0x1023ef00 open 89% regalloc: first whole body; the original keeps this in ebx and zero in edi and spills the symbol, the name and its size, and chooses the record kind with a jump; with counts entry=1000 fill, speed off, reg t243 edi (bag 28) the size and the zero still take other registers
void CDPCDbgInfoGenerator::GenerateProcSym()
{
    tagSYMBOL *sym = func->sym;
    wchar_t guid[40];
    sub_1023f940(guid);
    int size = WideCharToMultiByte(65001, 0, guid, -1, 0, 0, 0, 0);
    char *name = (char *)_alloca(size);
    WideCharToMultiByte(65001, 0, guid, -1, name, size, 0, 0);
    PROCSYM32 record = {};
    int nameSize = size + 1;
    record.reclen = (unsigned short)(nameSize + sizeof(PROCSYM32) - sizeof(record.reclen) - sizeof(record.name));
    record.rectyp = EmitIDRefProcSym.value ? 0x1156 : 0x1155;
    record.pParent = 0;
    record.pEnd = 0;
    record.pNext = 0;
    record.len = func->length;
    record.DbgStart = sym->debugStart;
    record.DbgEnd = sym->debugEnd;
    record.typind = sym->type;
    record.off = 0;
    record.seg = 0;
    record.flags = 0x88;
    syms->section.buffer.Append((const unsigned char *)&record, 0x20);
    syms->section.GenerateReloc(0, sym, 0);
    syms->section.buffer.Append((const unsigned char *)&record.off, 7);
    syms->section.buffer.Append((const unsigned char *)name, nameSize);
    dpcSymbols->UpdateOffset();
}
}
