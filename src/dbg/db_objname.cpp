// build: /GS
// Writes the object-name record with the module's full path in UTF-8.
#include "fesymbol.h"
#include <string.h>
struct tagMOD;
struct initil;
#pragma pack(push, 1)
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
};
}
struct tagMOD;
namespace DebugInfoClasses {
class DebugSSymbols : public DebugSSubsection {
    int field_530, field_534, field_538;
public:
    DebugSSymbols();
    __forceinline ~DebugSSymbols() {}
    virtual void db_inlineSiteEnd();
    virtual void db_inlineSite(struct tagLOCBLK *, void *);
    void db_objname(tagMOD *);
protected:
    virtual void db_funcend();
};
}
#pragma intrinsic(strlen)
struct tagMOD { char field_0[8]; const wchar_t *name; char field_c[0x338]; unsigned long signature; };
class ValidateNoWorkerWrite;
template<class T, class P> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Self_build;
extern "C" __declspec(dllimport) wchar_t *__cdecl _wfullpath(wchar_t *, const wchar_t *, unsigned);
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned, unsigned long, const wchar_t *, int, char *, int, const char *, int *);
void assert(const unsigned short *, int);
namespace DebugInfoClasses {
// @ 0x100fe960 forced 0,1,2,5,6,7/3,4; frame align pad
void DebugSSymbols::db_objname(tagMOD *mod)
{
    char name[0x30a];
    wchar_t full[0x104];
    if (Self_build.value)
        WideCharToMultiByte(0xfde9, 0, mod->name, -1, name, sizeof(name), 0, 0);
    else if (_wfullpath(full, mod->name, 0x104))
        WideCharToMultiByte(0xfde9, 0, full, -1, name, sizeof(name), 0, 0);
    else {
        assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\dbg.cpp", 0xd3f);
        WideCharToMultiByte(0xfde9, 0, mod->name, -1, name, sizeof(name), 0, 0);
    }
    unsigned len = strlen(name) + 1;
    bytes.AppendWord(len + 6);
    bytes.AppendWord(0x1101);
    bytes.AppendDWord(mod->signature);
    bytes.Append((unsigned char *)name, len);
}
}
