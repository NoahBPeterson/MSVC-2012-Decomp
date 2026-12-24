// build: ltcg /GS /Zc:wchar_t-
// TypeSystem::Builder::ProcessILRecord (typeSysBuild.obj): takes one record of a module's IL. Type records are copied
// into the list of records, a precompiled header's IL is walked in turn, and records about anything else are skipped.
#include "inline_hash_b269.h"
#include <string.h>

struct tagMOD;
struct tagBV;
struct tagILMAP {
    const char *next;
    const char *base;
    unsigned length;
};
enum tagMEMPOOL { POOL_39 = 39 };
enum INIT_TYPE { INIT_FAILED = -1 };

long loread(tagILMAP *);
short shread(tagILMAP *);
unsigned long tiread(tagILMAP *);
void nread(tagILMAP *, int count, char *to);
void SbvSetBit(tagBV *, unsigned long);
tagILMAP *ModGetPchData(tagMOD *);
void freemem(tagMEMPOOL);
void assert(const unsigned short *file, int line);
#define FILE_NAME L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\typesysbuild.cpp"

// getmem (memallo/getmem.cpp), which the original has inline here.
struct pool {
    pool *next;
    unsigned size;
};
struct pool_header {
    pool *blocks;
    char *next;
    unsigned left;
    char *spare;
    unsigned spareLeft;
};
class MEMALLO {
public:
    pool_header pools[47];
    static pool *GetPool();
};
struct ThreadBlock {
    char pad_0[8];
    MEMALLO memory;                             // 8
};
__declspec(thread) ThreadBlock tls_block;
void *p2malloc(unsigned size);

static __forceinline char *GetMemory(unsigned pool_number, unsigned size)
{
    MEMALLO *m = &tls_block.memory;
    __assume(m != 0);
    pool_header *h = &m->pools[pool_number];
    size = (size + 7) & ~7u;
    if (size <= h->spareLeft) {
        char *p = h->spare;
        h->spare = p + size;
        h->spareLeft -= size;
        return p;
    }
    if (size <= h->left) {
        char *p = h->next;
        h->next = p + size;
        h->left -= size;
        return p;
    }
    if (size > 0xff8) {
        pool *b = (pool *)p2malloc(size + 8);
        if (h->blocks) {
            b->next = h->blocks->next;
            h->blocks->next = b;
            h->spareLeft = 0;
        } else {
            h->blocks = b;
            b->next = 0;
            h->left = 0;
        }
        b->size = size;
        b++;
        memset(b, 0, size & ~3u);
        return (char *)b;
    }
    pool *b = MEMALLO::GetPool();
    char *data = (char *)(b + 1);
    if (0xff8 - size < h->left) {
        b->next = h->blocks->next;
        h->blocks->next = b;
        h->spareLeft = b->size - size;
        memset(data, 0, b->size & ~3u);
        h->spare = data + size;
        return data;
    }
    b->next = h->blocks;
    h->spareLeft = h->left;
    h->spare = h->next;
    h->blocks = b;
    h->next = data;
    h->left = b->size - size;
    memset(data, 0, b->size & ~3u);
    h->next += size;
    return data;
}

static __forceinline char ReadChar(tagILMAP *il)
{
    char c = *il->next++;
    return c;
}

// Numbers in the IL take one byte, or a marker and then all their bytes.
static __forceinline unsigned short ReadShort(tagILMAP *il)
{
    union {
        unsigned value;
        char bytes[2];
    } number;
    number.value = 0;
    char c = ReadChar(il);
    if (c == -128) {
        number.bytes[0] = ReadChar(il);
        number.bytes[1] = ReadChar(il);
        return (unsigned short)number.value;
    }
    return (unsigned short)(short)c;
}
static __forceinline void SkipNumber(tagILMAP *il, int size)
{
    if (ReadChar(il) == -128)
        il->next += size;
}
static __forceinline void SkipIndex(tagILMAP *il)
{
    if (ReadChar(il) < 0)
        il->next += 2;
}
static __forceinline void SkipConstant(tagILMAP *il)
{
    int type = ReadChar(il);
    int size = ReadChar(il);
    switch (size) {
    case 1:
        il->next++;
        break;
    case 2:
        SkipNumber(il, 2);
        break;
    case 4:
        if (type == 5)                          // floating point: always all the bytes
            il->next += 4;
        else
            SkipNumber(il, 4);
        break;
    case 8:
        if (type == 5)
            il->next += 8;
        else
            SkipNumber(il, 8);
        break;
    }
}

namespace std {
template<class _Ty, class _Alloc> class vector {
public:
    typedef unsigned int size_type;
    __forceinline size_type size() const { return (_Mylast - _Myfirst); }
    __forceinline bool empty() const { return (size() == 0); }
    void push_back(const _Ty &);                // a call
    __forceinline void push_back_inline(const _Ty &_Val)
        {   // insert element at end
        if (_Inside(&_Val))
            {   // push back an element
            size_type _Idx = &_Val - _Myfirst;
            if (_Mylast == _Myend)
                _Reserve(1);
            construct(_Mylast, _Myfirst[_Idx]);
            }
        else
            {   // push back a non-element
            if (_Mylast == _Myend)
                _Reserve(1);
            if (_Mylast)
                *_Mylast = _Val;
            }
        ++_Mylast;
        }
    __forceinline bool _Inside(const _Ty *_Ptr) const
        { return (_Ptr < _Mylast && _Myfirst <= _Ptr); }
    static void __stdcall construct(_Ty *, const _Ty &);
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
protected:
    void _Reserve(size_type);
    };
}

namespace std {
template<> struct pair<int, long> {
    __forceinline pair(int _Val1, long _Val2) : first(_Val1), second(_Val2) {}
    int first;
    long second;
};
}

namespace TypeSystem {
#pragma pack(push, 1)
struct TypeRecord {
    unsigned short leaf;                        // 0x1509: LF_PRECOMP, 0x151d: LF_VFTABLE
    unsigned start;                             // 2
    unsigned count;                             // 6: of LF_PRECOMP
};
#pragma pack(pop)
struct OriginalTR {
    const TypeRecord *record;
    int length;
    OriginalTR() {}
    __forceinline OriginalTR(const OriginalTR &other) : record(other.record), length(other.length) {}
    __forceinline OriginalTR &operator=(const OriginalTR &other)
    {
        record = other.record;                  // one member at a time
        length = other.length;
        return *this;
    }
};
struct PchHeader {                              // starts a precompiled header's IL
    int field_0[10];
    int sizes[5];                               // 28
    int field_3c;
    int field_40;
    int field_44[5];
};
typedef std::vector<OriginalTR, UTCPoolAllocator<38, OriginalTR> > Records;
typedef std::unordered_map<unsigned, unsigned, std::hash<unsigned>, std::equal_to<unsigned>,
    UTCPoolAllocator<35, std::pair<unsigned, unsigned> > > TypeMap;
typedef std::unordered_map<unsigned, std::pair<int, long>, std::hash<unsigned>, std::equal_to<unsigned>,
    UTCPoolAllocator<36, std::pair<unsigned, std::pair<int, long> > > > VftableMap;

class Builder {
public:
    INIT_TYPE ProcessILRecord(tagILMAP *, Records *, TypeMap *, unsigned &, VftableMap *,
                              tagBV *, int, int &, int &, int &, tagMOD *);
    void WalkRecordsInPCHIL(tagILMAP *, Records *, TypeMap *, unsigned &, VftableMap *,
                            tagBV *, int &, int &, int &, tagMOD *, unsigned);
    int ReadTypeInfo(tagILMAP *, tagMOD *, Records *, TypeMap *, VftableMap *, tagBV *, int, int);
    void DestroyTypes();
};

// Not in the DLL: a caller, so that the link does not take inModule for the 0 of the recursive call.
INIT_TYPE __fastcall ProcessModuleRecord(Builder *builder, tagILMAP *il, Records *records, TypeMap *types, unsigned &missing,
    VftableMap *vftables, tagBV *seen, int inModule, int *counts, tagMOD *module)
{
    return builder->ProcessILRecord(il, records, types, missing, vftables, seen, inModule, counts[0], counts[1],
        counts[2], module);
}

// @ 0x101344e0 open 91% frame: whole body. Built for speed under a profile, the peeled `cmp eax, 0xb` included, with frame align on; conv _Reserve dead=1; counts entry=1100 total=100000 fill v@1=2:20,6:20,10:20,12:20,20:20,24:20,26:900,28:20,40:20,42:20,44:20 L12#1=2/98 L12#2=98/2 L13#1=50/50 L22#1=1/99 L113#1=0/1 L113#2=1/0 L25#1=95/5 L25#2=1/0 L35#1=95/5; and counts for the inlined copies: ReadShort L137#1=90/10, GetMemory L135#1=90/10 L141#1=10/90 L147#1=90/10 L149#1=0/1 L165#1=90/10, push_back_inline L131#1=1/0 L140#1=95/5 L142#1=1/99. Most of the hot part then agrees. Left: the original keeps length only in copy.length (frame 0xac, ours 0xbc) and has the code of SkipConstant once for the three cases that use it
INIT_TYPE Builder::ProcessILRecord(tagILMAP *il, Records *records, TypeMap *types, unsigned &missing,
    VftableMap *vftables, tagBV *seen, int inModule, int &moduleVftables, int &pchVftables, int &indexesRead,
    tagMOD *module)
{
    int kind = ReadChar(il);
    switch (kind) {
    case 11: {                                  // a type record
        long offset = il->next - il->base;
        unsigned short length = ReadShort(il);
        const TypeRecord *record = (const TypeRecord *)il->next;
        OriginalTR copy;
        copy.record = 0;
        copy.length = length;
        // The original compares with LF_PRECOMP first, although LF_VFTABLE alone decides here.
        if (record->leaf != 0x1509 && record->leaf == 0x151d) {
            (inModule ? moduleVftables : pchVftables) = 1;
            vftables->insert(VftableMap::value_type(missing + 0x1000 + records->size(),
                std::pair<int, long>(inModule, offset)));
            ++missing;
            il->next += length;
            break;
        }
        char *memory = GetMemory(38, length);
        char *to = memory;
        for (int i = 0; i < length; i++)
            *to++ = ReadChar(il);
        copy.record = (const TypeRecord *)memory;
        if (records->empty() && record->leaf == 0x1509) {
            tagILMAP *pch = ModGetPchData(module);
            PchHeader header;
            pch->next = pch->base;
            nread(pch, sizeof(header), (char *)&header);
            pch->next = pch->base + header.sizes[1] + header.sizes[3] + header.sizes[0] + header.sizes[2] + header.field_40;
            WalkRecordsInPCHIL(pch, records, types, missing, vftables, seen, moduleVftables, pchVftables, indexesRead,
                module, record->count);
            break;
        }
        while (missing) {
            OriginalTR none;
            none.record = 0;
            none.length = length;
            records->push_back(none);
            --missing;
        }
        records->push_back_inline(copy);
        break;
    }
    case -1:
    case 6:
    case 7:
    case 15:
        break;
    case 0:
    case 25:
        il->next++;
        SkipIndex(il);
        SkipNumber(il, 4);
        break;
    case 5:
        SkipNumber(il, 4);
        switch (ReadChar(il)) {
        case 1:
            SkipConstant(il);
            break;
        case 3:
            il->next += (unsigned short)shread(il);
            break;
        default:
            assert(FILE_NAME, 0x152);
            __assume(0);
        }
        break;
    case 16:
        while (kind != 17) {
            il->next += 2;
            kind = ReadChar(il);
        }
        SkipConstant(il);
        break;
    case 1:
        SkipConstant(il);
        break;
    case 2:
    case 18:
    case 20:
        il->next++;
        SkipIndex(il);
        SkipNumber(il, 4);
        il->next++;
        break;
    case 3:
        il->next += (unsigned short)shread(il);
        break;
    case 4:
    case 12:
        il->next++;
        break;
    case 8:
    case 10:
    case 22:
        SkipNumber(il, 4);
        break;
    case 9:
        il->next++;
        SkipIndex(il);
        break;
    case 19: {                                  // a part of the precompiled header's IL
        long offset = loread(il);
        tagILMAP *pch = ModGetPchData(module);
        pch->next = pch->base + offset;
        ProcessILRecord(pch, records, types, missing, vftables, seen, 0, moduleVftables, pchVftables, indexesRead,
            module);
        break;
    }
    case 21:                                    // the end: which types are used
        if (!indexesRead || !ReadTypeInfo(il, module, records, types, vftables, seen, moduleVftables, pchVftables)) {
            DestroyTypes();
            freemem(POOL_39);
            return INIT_FAILED;
        }
        break;
    case 24:
        for (int i = 0, n = loread(il); i < n; i++)
            SbvSetBit(seen, tiread(il));
        indexesRead = 1;
        break;
    default:
        assert(FILE_NAME, 0x20f);
        __assume(0);
    }
    return (INIT_TYPE)kind;
}
}
