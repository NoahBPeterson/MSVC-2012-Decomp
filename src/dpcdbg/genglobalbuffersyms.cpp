// build: /GS
// dpcdbg.obj: the debug records of the global buffers and of the other global symbols.
#include <stdio.h>
#include <map>
#include "pool.h"

struct tagSYMBOL { char field_0[4]; unsigned char *name; };
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;                              // +4
    char field_8[0x30];
    unsigned tagKey;                                // +0x38
    char field_3c[0x14];
    unsigned char flags;                            // +0x50
};
struct tagLOCBLK;
struct tagFUNC { char field_0[0x28]; tagLOCBLK *blocks; };
struct tagBV;
struct tagSBVNEXTPOS {
    void *node;
    unsigned bits0;
    unsigned bits1;
};
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagSYM *SymKeyToSym(unsigned long);
struct DPCState { char field_0[0x60]; tagBV *globals; };
extern "C" DPCState *__fastcall sub_102342d0();
struct SYMTYPE;
struct DATASYMHLSL;

// What the module knows of a buffer, by its number.
struct ptrInfo {
    int field_0;
    int field_4;
    int field_8;
    int field_c[6];
};
typedef std::map<unsigned, ptrInfo, std::less<unsigned>,
                 UTCPoolAllocator<0, std::pair<unsigned, ptrInfo> > > BufferMap;

namespace std {
template <>
__declspec(noinline) bool BufferMap::const_iterator::operator==(const BufferMap::const_iterator &other) const
{
    return _Mynode() == other._Mynode();
}
}

extern const char g_1003e66c[];                     // the format of a buffer's name
extern const char g_100222e0[], g_100222f0[], g_10022300[], g_10022310[];

namespace DebugInfoClasses {
class HLSLDbgInfo {
public:
    const DATASYMHLSL *GetGlobalSymInfo(const unsigned char *name);
};
struct DPCDebugSSymbols { char field_0[0x534]; long currentTag; };

class CDPCDbgInfoGenerator {
    void *vtable;
    char field_4[0x10];
    tagFUNC *func;                                  // +0x14
    char field_18[0x28];
    DPCDebugSSymbols *dpcSymbols;                   // +0x40
    unsigned field_44;
    HLSLDbgInfo *hlsl;                              // +0x48
    unsigned field_4c;
    BufferMap *buffers;                             // +0x50
    unsigned bufferCount;                           // +0x54
    void AddSymTagMapping(unsigned, long);
    bool SymTagMappingExists(unsigned);
    void GenerateSymbolRecord(tagSYMBOL *, tagSYM *, tagLOCBLK *, bool, bool);
protected:
    void GenerateSym(unsigned short, const SYMTYPE *);
    void GenGlobalBufferSyms();
};

// @ 0x1023e740 open 86% layout: with frame align on and conv GenerateSym dead=1 (bag 13) the copy of the buffer record and the bit position change stack slots, the first name choice is laid out with its branches the other way round and the last bool argument is zero-extended
void CDPCDbgInfoGenerator::GenGlobalBufferSyms()
{
    for (unsigned i = 1; i <= bufferCount; ++i) {
        BufferMap::const_iterator found = buffers->find(i);
        if (found == buffers->end())
            continue;
        ptrInfo info = found->second;
        const char *kind;
        if (info.field_0)
            kind = info.field_4 ? g_10022310 : g_100222f0;
        else
            kind = info.field_4 ? g_10022300 : g_100222e0;
        char name[1024];
        sprintf_s(name, g_1003e66c, kind, info.field_8);
        const DATASYMHLSL *sym = hlsl->GetGlobalSymInfo(reinterpret_cast<const unsigned char *>(name));
        if (sym) {
            AddSymTagMapping(i, dpcSymbols->currentTag);
            GenerateSym(0, reinterpret_cast<const SYMTYPE *>(sym));
        }
    }
    tagSBVNEXTPOS pos;
    tagBV *globals = sub_102342d0()->globals;
    unsigned long key;
    while ((key = SbvNextEx(globals, &pos)) != (unsigned long)-1) {
        tagSYM *sym = SymKeyToSym(key);
        if ((sym->flags & 8) && !SymTagMappingExists(sym->tagKey))
            GenerateSymbolRecord(sym->symbol, sym, func->blocks, false, sym->symbol->name == 0);
        globals = 0;                                // the next bits of the same vector
    }
}

} // namespace DebugInfoClasses
