// build: ltcg /EHs-c- /GS
// dpcdbg.obj: the debug record of a variable of a shader.
#include "containers_b215.h"

extern "C" __declspec(dllimport) int __cdecl strcpy_s(char *, unsigned, const char *);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char *, unsigned, const char *);
extern "C" unsigned __cdecl strlen(const char *);
#pragma intrinsic(strlen)

namespace std {
template <class E> struct char_traits;
// What of basic_string<char> is needed here.
template <class E> struct _String_val {
    enum { BUF_SIZE = 16 };
    union _Bxty { E _Buf[BUF_SIZE]; E *_Ptr; char _Alias[BUF_SIZE]; } _Bx;
    unsigned _Mysize;                               // +0x10
    unsigned _Myres;                                // +0x14
};
template <class E, class Traits, class Alloc> class basic_string : public _String_val<E> {
public:
    basic_string(const E *text);
    __forceinline ~basic_string() { _Tidy(true, 0); }
    basic_string &append(const E *text);
    __forceinline const E *c_str() const { return this->_Myres >= this->BUF_SIZE ? this->_Bx._Ptr : this->_Bx._Buf; }
    void _Tidy(bool built, unsigned newSize);
};
typedef basic_string<char, char_traits<char>, allocator<char> > string;
}

struct InlineSite {
    char field_0[0xc];
    unsigned index;                                 // +0xc: from 1
};
struct tagLOCBLK {
    char field_0[0x10];
    InlineSite *site;                               // +0x10
};
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;                             // +0x34
    char field_35[0xa];
    unsigned char field_3f_0 : 1;
    unsigned char storage : 3;
    __forceinline unsigned GetKind() { unsigned value = kind; __assume(value < 64); return value; }
    __forceinline unsigned GetStorage() { unsigned value = storage; __assume(value < 7); return value; }
};
struct SymInfo {
    char field_0[0x20];
    unsigned flags;                                 // +0x20
};
struct tagSYM {
    unsigned type;
    SymInfo *info;                                  // +4
    char field_8[4];
    tagSYM *base;                                   // +0xc
    char field_10[0x28];
    unsigned tag;                                   // +0x38
    char field_3c[0x14];
    unsigned char flags;                            // +0x50
};
enum { SYM_KIND_1 = 1, SYM_STORAGE_3 = 3, SYM_SPLIT = 5, SYM_GROUP_SHARED = 8 };
char *und_name_aux(tagSYMBOL *symbol, int, int);
const char *SymName(tagSYM *sym);
// Its body is in p2dpc/analyze.cpp; here it tells the link which registers the call leaves alone.
extern "C" __declspec(noinline) int __fastcall sub_102348a0(tagSYM *sym)
{
    SymInfo *info = sym->base->info;
    if (info)
        return info->flags & 0x10000000;
    return 0;
}

struct CV_LVARFLAGS {
    unsigned short fIsParam : 1;
    unsigned short fAddrTaken : 1;
    unsigned short fCompGenx : 1;
    unsigned short fIsAggregate : 1;
    unsigned short fIsAggregated : 1;
    unsigned short fIsAliased : 1;
    unsigned short fIsAlias : 1;
    unsigned short fIsRetValue : 1;
    unsigned short fIsOptimizedOut : 1;
    unsigned short unused : 7;
};
enum { S_LOCAL = 0x113e, S_DEFRANGE_HLSL = 0x1150, S_DEFRANGE_1157 = 0x1157 };
#pragma pack(push, 1)
struct LOCALSYM {
    unsigned short reclen;
    unsigned short rectyp;
    unsigned long typind;
    CV_LVARFLAGS flags;                             // +8
};
#pragma pack(pop)
struct DEFRANGESYMHLSL;
struct DATASYMHLSL {
    unsigned short reclen;
    unsigned short rectyp;
    unsigned long typind;
    char field_8[2];
    unsigned short dataslot;                        // +0xa
    unsigned short dataoff;                         // +0xc
};
typedef std::vector<const DEFRANGESYMHLSL *, UTCPoolAllocator<8, const DEFRANGESYMHLSL *> > DefRangeVec;
struct LocalSymInfo {
    const LOCALSYM *symbol;
    DefRangeVec ranges;                             // +4
};

namespace DebugInfoClasses {

class DebugSSymbols {
public:
    static char *__fastcall GetLocalStaticSymName(tagSYMBOL *symbol);
};
class DPCDebugSSymbols {
public:
    char field_0[0x534];
    long currentTag;                                // +0x534
};
class HLSLDbgInfo {
public:
    const DATASYMHLSL *GetGlobalSymInfo(const unsigned char *name);
    const LocalSymInfo *GetLocalSymInfo(const unsigned char *name);
};
struct BytecodeRange {
    unsigned long first;
    unsigned long last;
};

class CDPCDbgInfoGenerator {
    char field_0[0x40];
    DPCDebugSSymbols *dpcSymbols;                   // +0x40
    char field_44[4];
    HLSLDbgInfo *hlsl;                              // +0x48
    char field_4c[0x18];
    BytecodeRange **inlineRanges;                   // +0x64: of the inline sites

    void GenerateSymbolRecord(tagSYMBOL *symbol, tagSYM *sym, tagLOCBLK *block, bool inlined, bool groupShared);
    unsigned long GetCrossScopeTI(tagSYMBOL *symbol, tagLOCBLK *block);
    const char *GetSymName(tagSYM *sym);
    void AddSymTagMapping(unsigned tag, long record);
    bool SymTagMappingExists(unsigned tag);
    static const DefRangeVec *__fastcall FilterDefRangesByBytecodeAddrRange(const DefRangeVec &ranges, unsigned long first,
                                                                            unsigned long last);
protected:
    void GenerateLocalSym(unsigned short kind, unsigned long type, CV_LVARFLAGS flags, const char *name);
    void GenerateGroupSharedLocalSym(unsigned long type, CV_LVARFLAGS flags, unsigned short slot, unsigned short offset,
                                     const char *name);
    void GenerateDefrangeSym(unsigned short kind, const DEFRANGESYMHLSL *range);
};

static __forceinline bool IsGroupShared(tagSYM *sym)
{
    return sym == sym->base && (sym->flags & SYM_GROUP_SHARED);
}

// @ 0x1023f090 forced conv ?GenerateLocalSym@CDPCDbgInfoGenerator@DebugInfoClasses@@IAEXGKUCV_LVARFLAGS@@PBD@Z dead=1; conv ?append@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBD@Z dead=1; frame align pad; reg t762 esi; reg t746 esi; reg _range$1#1 eax; reg t766 edx; prio t763 last; reg _range$2 eax; reg t747 edx; reg t764 eax; reg _range$1#2 eax; reg t763 edx; reg _value$1#1 ecx; reg t765 esi
void CDPCDbgInfoGenerator::GenerateSymbolRecord(tagSYMBOL *symbol, tagSYM *sym, tagLOCBLK *block, bool inlined,
                                                bool groupShared)
{
    if (!symbol)
        return;
    if (groupShared && (!sym || !IsGroupShared(sym)))
        return;

    unsigned long type = GetCrossScopeTI(symbol, block);
    CV_LVARFLAGS flags = { symbol->GetKind() == SYM_KIND_1 && symbol->GetStorage() == SYM_STORAGE_3 };
    unsigned i = 0;         // set to 0 this early in the original

    char buffer[256];
    const char *name;
    if (!groupShared) {
        name = und_name_aux(symbol, 0, 1);
    } else {
        strcpy_s(buffer, sizeof(buffer), "__");
        const char *own = SymName(sym->base);
        if (strlen(own) >= sizeof(buffer) - 2 || strcat_s(buffer, sizeof(buffer), own))
            strcat_s(buffer, sizeof(buffer), "$T");
        name = buffer;
    }

    if (!sym) {
        flags.fIsOptimizedOut = 1;
        GenerateLocalSym(S_LOCAL, type, flags, name);
        return;
    }

    const char *shaderName = GetSymName(sym);
    if (sub_102348a0(sym)) {
        const char *staticName = DebugSSymbols::GetLocalStaticSymName(symbol);
        const DATASYMHLSL *data = hlsl->GetGlobalSymInfo((const unsigned char *)shaderName);
        if (!data) {
            flags.fIsOptimizedOut = 1;
            GenerateGroupSharedLocalSym(type, flags, 0, 0, staticName);
        } else {
            if (IsGroupShared(sym))
                AddSymTagMapping(sym->tag, dpcSymbols->currentTag);
            GenerateGroupSharedLocalSym(type, flags, data->dataslot, data->dataoff, staticName);
        }
        return;
    }

    const LocalSymInfo *info = hlsl->GetLocalSymInfo((const unsigned char *)shaderName);
    if (!info) {
        if (!groupShared) {
            flags.fIsOptimizedOut = 1;
            GenerateLocalSym(S_LOCAL, type, flags, name);
        }
        return;
    }
    flags.fIsAggregate = info->symbol->flags.fIsAggregate;

    if (!(sym->flags & SYM_SPLIT)) {
        bool shared = IsGroupShared(sym);
        bool filter = inlined && block->site && (!shared || SymTagMappingExists(sym->tag));
        const DefRangeVec *ranges = &info->ranges;
        if (filter) {
            unsigned index = block->site->index;
            const BytecodeRange *range = inlineRanges[index - 1];
            ranges = FilterDefRangesByBytecodeAddrRange(*ranges, range->first, range->last);
        }
        if (ranges->size() == 0)
            flags.fIsOptimizedOut = 1;
        if (groupShared && flags.fIsOptimizedOut)
            return;
        if (!flags.fIsOptimizedOut && shared)
            AddSymTagMapping(sym->tag, dpcSymbols->currentTag);
        GenerateLocalSym(S_LOCAL, type, flags, name);
        for (; i < ranges->size(); ++i)
            GenerateDefrangeSym(S_DEFRANGE_HLSL, (*ranges)[i]);
    } else {
        // A pointer: the shader has a second variable for its tag.
        std::string tagName(shaderName);
        tagName.append("_tag");
        const LocalSymInfo *tagInfo = hlsl->GetLocalSymInfo((const unsigned char *)tagName.c_str());
        if (!tagInfo) {
            if (!groupShared) {
                flags.fIsOptimizedOut = 1;
                GenerateLocalSym(S_LOCAL, type, flags, name);
            }
            return;
        }
        flags.fIsAggregate = 1;
        bool shared = IsGroupShared(sym);
        bool filter = inlined && block->site && (!shared || SymTagMappingExists(sym->tag));
        const DefRangeVec *valueRanges = &info->ranges;
        const DefRangeVec *tagRanges = &tagInfo->ranges;
        if (filter) {
            unsigned index = block->site->index;
            const BytecodeRange *range = inlineRanges[index - 1];
            valueRanges = FilterDefRangesByBytecodeAddrRange(*valueRanges, range->first, range->last);
            index = block->site->index;
            range = inlineRanges[index - 1];
            tagRanges = FilterDefRangesByBytecodeAddrRange(*tagRanges, range->first, range->last);
        }
        if (valueRanges->size() == 0 && tagRanges->size() == 0)
            flags.fIsOptimizedOut = 1;
        if (groupShared && flags.fIsOptimizedOut)
            return;
        if (!flags.fIsOptimizedOut && shared)
            AddSymTagMapping(sym->tag, dpcSymbols->currentTag);
        GenerateLocalSym(S_LOCAL, type, flags, name);
        for (unsigned j = 0; j < valueRanges->size(); ++j)
            GenerateDefrangeSym(S_DEFRANGE_HLSL, (*valueRanges)[j]);
        for (unsigned k = 0; k < tagRanges->size(); ++k)
            GenerateDefrangeSym(S_DEFRANGE_1157, (*tagRanges)[k]);
    }
}

} // namespace DebugInfoClasses
