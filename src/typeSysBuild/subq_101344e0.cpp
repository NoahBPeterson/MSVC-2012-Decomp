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
        char *data = (char *)(b + 1);
        memset(data, 0, size & ~3u);
        return data;
    }
    pool *b = MEMALLO::GetPool();
    if (0xff8 - size < h->left) {
        char *data = (char *)(b + 1);
        b->next = h->blocks->next;
        h->blocks->next = b;
        h->spareLeft = b->size - size;
        memset(data, 0, b->size & ~3u);
        h->spare = data + size;
        return data;
    }
    char *data = (char *)(b + 1);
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
    default:
        __assume(0);
    }
}

// construct (node/construct.cpp): with its body here the link knows, as the original's did, that it reads the value and
// keeps no address of it.
template<class T> class UTCPoolAllocatorBase {
public:
    __declspec(noinline) void construct(T *const p, const T &value) const
    {
        if (p)
            *p = value;
    }
};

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
            ((UTCPoolAllocatorBase<_Ty> *)this)->construct(_Mylast, _Myfirst[_Idx]);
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

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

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
typedef std::_Hash<std::_Umap_traits<unsigned, std::pair<int, long>, std::_Uhash_compare<unsigned,
    std::hash<unsigned>, std::equal_to<unsigned> >, UTCPoolAllocator<36, std::pair<unsigned, std::pair<int, long> > >,
    false> > VftableHash;
}
// noalias: insert copies the pair and keeps no address of it, so the pair's stack slot is free again after the call.
template<> __declspec(noalias) std::pair<TypeSystem::VftableHash::iterator, bool>
    TypeSystem::VftableHash::insert(TypeSystem::VftableHash::value_type &&);
namespace TypeSystem {

class Builder;
extern AccessControlled<Builder *, ValidateNoWorkerWrite> builder;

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
INIT_TYPE __fastcall ProcessModuleRecord(Builder *theBuilder, tagILMAP *il, Records *records, TypeMap *types, unsigned &missing,
    VftableMap *vftables, tagBV *seen, int inModule, int *counts, tagMOD *module)
{
    return theBuilder->ProcessILRecord(il, records, types, missing, vftables, seen, inModule, counts[0], counts[1],
        counts[2], module);
}

// @ 0x101344e0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,16,95,17,18,19,21,22,23,24,38,39,32,33,34,35,25,69,27,37,28,29,30,31,42,48,49,50,36,51,52,53,43,40,61,62,63,15,54,44,26/73,74,75,76,92,90,91,93,77,78,79,80,81,82,83,84,45,55,56,57,65,58,59,60,68,46,66,67,47,64,85,86,87,88,89,94,70,41,96,71,72,20; lines docs/forced/101344e0.txt
INIT_TYPE Builder::ProcessILRecord(tagILMAP *il, Records *records, TypeMap *types, unsigned &missing,
    VftableMap *vftables, tagBV *seen, int inModule, int &moduleVftables, int &pchVftables, int &indexesRead,
    tagMOD *module)
{
    int kind = ReadChar(il);
    int part;                                   // of case 5: what its number stands for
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
            if (inModule)
                moduleVftables = 1;
            else
                pchVftables = 1;
            vftables->insert(VftableMap::value_type(missing + 0x1000 + records->size(),
                std::pair<int, long>(inModule, offset)));
            ++missing;
            il->next += copy.length;
            break;
        }
        char *memory = GetMemory(38, copy.length);
        char *to = memory;
        for (int i = 0; i < copy.length; i++)
            *to++ = ReadChar(il);
        copy.record = (const TypeRecord *)memory;
        if (records->empty() && record->leaf == 0x1509) {
            tagILMAP *pch = ModGetPchData(module);
            PchHeader header;
            pch->next = pch->base;
            nread(pch, sizeof(header), (char *)&header);
            pch->next = pch->base + header.sizes[2] + header.sizes[0] + header.sizes[3] + header.sizes[1] +
                header.field_40;
            WalkRecordsInPCHIL(pch, records, types, missing, vftables, seen, moduleVftables, pchVftables, indexesRead,
                module, record->count);
            break;
        }
        while (missing) {
            OriginalTR none;
            none.record = 0;
            none.length = copy.length;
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
        part = ReadChar(il);
        if (part != 1) {
            if (part == 3) {
                il->next += (unsigned short)shread(il);
                break;
            }
            assert(FILE_NAME, 0x152);
            __assume(0);
        }
        // The original has this constant's code once, for three cases: `if (0)` takes case 5 past the loop of case 16.
        if (0) {
    case 16:
            while (kind != 17) {
                il->next += 2;
                kind = ReadChar(il);
            }
        }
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
        // through the global builder, not `this`, in the original
        if (!indexesRead || !builder.value->ReadTypeInfo(il, module, records, types, vftables, seen, moduleVftables,
                pchVftables)) {
            DestroyTypes();
            freemem(POOL_39);
            return INIT_FAILED;
        }
        break;
    case 24:
        for (int left = loread(il); left > 0; left--)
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
