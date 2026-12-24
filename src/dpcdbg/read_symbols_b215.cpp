// build: ltcg /EHs-c-
// dpcdbg.obj: reading the symbols of a shader's variables from its PDB.
#include "containers_b215.h"

class CompareUTFStrings {
public:
    bool operator()(const unsigned char *a, const unsigned char *b);
};

// CodeView symbol records, one behind the other: each begins with the length of what follows the length.
struct SYMTYPE {
    unsigned short reclen;
    unsigned short rectyp;
};
enum { S_LOCAL = 0x113e, S_DEFRANGE_HLSL = 0x1150, S_GDATA_HLSL = 0x1151, S_LDATA_HLSL = 0x1152 };
#pragma pack(push, 1)
struct LOCALSYM {
    unsigned short reclen;
    unsigned short rectyp;
    unsigned long typind;
    unsigned short flags;
    unsigned char name[0];                          // +0xa
};
struct DEFRANGESYMHLSL {
    unsigned short reclen;
    unsigned short rectyp;
    char field_4[0xc];
    unsigned short section;                         // +0x10
};
struct DATASYMHLSL {
    unsigned short reclen;
    unsigned short rectyp;
    unsigned long typind;                           // +4
    char field_8[0xc];
    unsigned char name[0];                          // +0x14
};
#pragma pack(pop)

typedef std::vector<const DEFRANGESYMHLSL *, UTCPoolAllocator<8, const DEFRANGESYMHLSL *> > DefRangeVec;
struct LocalSymInfo {
    const LOCALSYM *symbol;
    DefRangeVec ranges;                             // +4
    __forceinline LocalSymInfo() {}
    __forceinline ~LocalSymInfo() {}
};

namespace std {
// Its constructor is called, its destructor expanded in place.
template <> struct pair<const unsigned char *, LocalSymInfo> {
    const unsigned char *first;
    LocalSymInfo second;
    template <class C, class D> pair(C &&a, D &&b, void ** = 0);
    __forceinline ~pair() {}
};
}

typedef std::pair<const unsigned char *, LocalSymInfo> LocalSymPair;
typedef std::pair<const unsigned char *, const DATASYMHLSL *> GlobalSymPair;
typedef std::map<const unsigned char *, LocalSymInfo, CompareUTFStrings, UTCPoolAllocator<8, LocalSymPair> > LocalSymMap;
typedef std::map<const unsigned char *, const DATASYMHLSL *, CompareUTFStrings,
                 UTCPoolAllocator<8, GlobalSymPair> > GlobalSymMap;

struct GSI {
    virtual unsigned long QueryInterfaceVersion();
    virtual unsigned long QueryImplementationVersion();
    virtual unsigned char *NextSym(unsigned char *sym);
};
struct Mod {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5();
    virtual void f6(); virtual void f7(); virtual void f8();
    virtual int QuerySymbols(unsigned char *buffer, long *size);
};
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void *, unsigned, const void *, unsigned);

static __forceinline SYMTYPE *NextRecord(void *sym)
{
    return (SYMTYPE *)((unsigned char *)sym + ((SYMTYPE *)sym)->reclen + sizeof(unsigned short));
}

namespace DebugInfoClasses {
class HLSLDbgInfo {
    char field_0[0x1c];
    unsigned char *symbols;                         // +0x1c: the module's own symbols
    LocalSymMap *locals;                            // +0x20
    GlobalSymMap *globals;                          // +0x24
    bool ReadSymbolInfo(Mod *mod, GSI *gsi);
};

// @ 0x1023ffb0 forced counts entry=0 bi@93.0=0:0:0 fill; conv ??$?0AAY0A@EAAULocalSymInfo@@@?$pair@PBEULocalSymInfo@@@std@@QAE@AAY0A@EAAULocalSymInfo@@PAPAX@Z dead=3; speed off; frame align pad
bool HLSLDbgInfo::ReadSymbolInfo(Mod *mod, GSI *gsi)
{
    long size = 0;
    if (!mod->QuerySymbols(0, &size))
        return false;
    if (size) {
        symbols = (unsigned char *)getmem(8, size * 2);
        mod->QuerySymbols(symbols, &size);
        SYMTYPE *end = (SYMTYPE *)(symbols + size);
        SYMTYPE *sym = (SYMTYPE *)(symbols + sizeof(unsigned long));     // behind the signature
        while (sym < end) {
            unsigned kind = sym->rectyp;
            if (kind == S_LOCAL) {
                LocalSymInfo info;
                info.symbol = (LOCALSYM *)sym;
                SYMTYPE *next = NextRecord(sym);
                while (next->rectyp == S_DEFRANGE_HLSL) {
                    ((DEFRANGESYMHLSL *)next)->section = 0;
                    info.ranges.push_back((const DEFRANGESYMHLSL *)next);
                    next = NextRecord(next);
                }
                locals->insert(LocalSymPair(((LOCALSYM *)sym)->name, info));
                sym = next;
            } else if (kind == S_GDATA_HLSL || kind == S_LDATA_HLSL) {
                DATASYMHLSL *data = (DATASYMHLSL *)sym;
                data->typind = 0;
                globals->insert(GlobalSymPair(data->name, data));
                sym = NextRecord(sym);
            } else {
                sym = NextRecord(sym);
            }
        }
        unsigned char *global = 0;
        while ((global = gsi->NextSym(global)) != 0) {
            unsigned kind = ((SYMTYPE *)global)->rectyp;
            if (kind == S_GDATA_HLSL || kind == S_LDATA_HLSL) {
                unsigned length = ((SYMTYPE *)global)->reclen + sizeof(unsigned short);
                DATASYMHLSL *data = (DATASYMHLSL *)getmem(8, length);
                memcpy_s(data, length, global, length);
                data->typind = 0;
                globals->insert(GlobalSymPair(data->name, data));
            }
        }
    }
    return true;
}
}
