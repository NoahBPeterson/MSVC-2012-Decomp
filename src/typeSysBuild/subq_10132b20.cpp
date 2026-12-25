// build: ltcg /Zc:wchar_t-
// TypeSystem::LookupContext::CreateTypes (typeSysBuild.obj): gives every type index of a set its rich type. A first
// pass makes the types empty, one for an index and the index it was merged to; a second pass fills them in.
//
// Under a profile, or c2force's `counts`, c2 inlines only __forceinline functions: so what the original has inline is
// __forceinline here, and what it calls is not.
#include "inline_hash_b269.h"
#include "leaves.h"
#include <intrin.h>

#pragma intrinsic(_BitScanForward)

typedef unsigned __int64 BitWord;
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};
#pragma pack(pop)
struct tagBV;
extern const BitWord BIT_clear_masks[];
// Its matched body (0x100d8c80) keeps no address and writes only the position. The original's link knew that: it is what
// lets the position's three members live in registers and share their stack slots.
__declspec(noalias) unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
unsigned char SbvTestBit(tagBV *, unsigned long);
void assert(const unsigned short *file, int line);
#define FILE_NAME L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\typesysbuild.cpp"

struct tagRICHTYPE {
    unsigned index;
    bool primitive;                             // 4
    int field_8, field_c;
    unsigned field_10;
};

// The map from type index to rich type. The shared header declares _Insert public; in the original it is protected, as
// its mangled name says. So this map has a class of its own here, with what this function needs.
typedef std::_Umap_traits<unsigned, tagRICHTYPE *,
    std::_Uhash_compare<unsigned, std::hash<unsigned>, std::equal_to<unsigned> >,
    UTCPoolAllocator<37, std::pair<unsigned, tagRICHTYPE *> >, false> TypeTraits;
extern std::_Nil g_103fa94e;                    // the library's _Nil_obj

namespace std {
template<class _Mylist> class _List_const_iterator {
public:
    __declspec(noinline) bool operator!=(const _List_const_iterator &other) const       // a call
    {
        return _Ptr != other._Ptr;
    }
    typename _Mylist::_Nodeptr _Ptr;
};
}

template<> class std::_Hash<TypeTraits> : public TypeTraits {
public:
    typedef _List_val<_List_simple_types<value_type> > _Mylist;
    typedef _List_unchecked_iterator<_Mylist> _Unchecked_iterator;
    typedef _List_iterator<_Mylist> iterator;

    pair<iterator, bool> insert(value_type &&);     // a call
    __forceinline pair<iterator, bool> insert_inline(value_type &&value)    // the same, inlined
    {
        return _Insert((value_type &&)value, g_103fa94e);
    }
    __declspec(noinline) iterator lower_bound(const unsigned &key)          // a call
    {
        return lower_bound_inline(key);
    }
    __forceinline iterator lower_bound_inline(const unsigned &key)
    {
        unsigned bucket = _Hashval(key);
        for (_Unchecked_iterator where = _Begin(bucket); !(where == _End(bucket)); ++where)
            if (!_Differ(_Kfn(*where), key))
                return _Differ(key, _Kfn(*where)) ? end() : iterator(where._Ptr, &_List);
        return end();
    }
    __forceinline iterator end() { return iterator(_List._Myhead, &_List); }

protected:
    list<value_type, allocator_type> _List;
    _Hash_vec<_Unchecked_iterator> _Vec;        // two for each bucket: its first element and its last
    unsigned _Mask, _Maxidx;
    float _Max_bucket_size;

    __forceinline _Unchecked_iterator _Begin(unsigned bucket) { return _Vec[2 * bucket]; }
    __forceinline _Unchecked_iterator _Unchecked_end() { return _Unchecked_iterator(_List._Myhead, &_List); }
    __forceinline _Unchecked_iterator _End(unsigned bucket)
    {
        if (_Vec[2 * bucket] == _Unchecked_end())
            return _Unchecked_end();
        _Unchecked_iterator last = _Vec[2 * bucket + 1];
        return ++last;
    }
    __forceinline unsigned _Hashval(const unsigned &key) const
    {
        unsigned bucket = _Uhash_compare<unsigned, hash<unsigned>, equal_to<unsigned> >::operator()(key) & _Mask;
        if (_Maxidx <= bucket)
            bucket -= (_Mask >> 1) + 1;
        return bucket;
    }
    template<class _Valty, class _Nodety>
    pair<iterator, bool> _Insert(_Valty &&, _Nodety);       // a call
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    __forceinline T Get() const { __assume(this != 0); return value; }
    T value;
};
template<int Pool, class T, class Arg> T *Allocate(Arg &&);

// SbvNextEx(0, pos) as the original has it inline: the next member of the set.
static __forceinline unsigned long NextMember(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node || !(pos->node = pos->node->next))
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long word, base;
    if ((unsigned long)pos->remaining) {
        base = 0;
        word = (unsigned long)pos->remaining;
    } else {
        base = 32;
        word = (unsigned long)(pos->remaining >> 32);
    }
    unsigned long bit;
    if (!_BitScanForward(&bit, word))
        return ~0UL;
    bit += base;
    unsigned long member = pos->node->firstBit + bit;
    pos->remaining &= BIT_clear_masks[member & 63];
    return member;
}

namespace TypeSystem {
typedef std::unordered_map<unsigned, tagRICHTYPE *, std::hash<unsigned>, std::equal_to<unsigned>,
    UTCPoolAllocator<37, std::pair<unsigned, tagRICHTYPE *> > > TypeMap;
typedef std::unordered_map<unsigned, unsigned, std::hash<unsigned>, std::equal_to<unsigned>,
    UTCPoolAllocator<37, std::pair<unsigned, unsigned> > > MergeMap;

struct TypeRecord {                             // a CodeView type record of any kind
    unsigned short leaf;
};
enum { LF_ARGLIST = 0x1201, LF_FIELDLIST = 0x1203, LF_BITFIELD = 0x1205, LF_ENUM = 0x1507 };
enum { FirstRecordIndex = 0x1000 };             // the indexes below it are the primitive types
class TRP {
public:
    virtual const TypeRecord *GetRecord(unsigned index, unsigned *length) = 0;
};
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> conflictingTypeIDs;
void AnnotateIfTypeIsKnownOpen(tagRICHTYPE *);

static __forceinline int TypeIsConflicting(tagRICHTYPE *type)
{
    return conflictingTypeIDs.Get() && SbvTestBit(conflictingTypeIDs.Get(), type->index);
}

class LookupContext {
public:
    TypeMap *typeMap;
    MergeMap *mergeMap;
    TRP *trp;
    static AccessControlled<TypeMap *, ValidateNoWorkerWrite> primitiveTI2TypeMap;
    void CreateTypes(tagBV *);
private:
    tagRICHTYPE *CreateEmptyType();
    void FillTypeDetails(unsigned index);

    __forceinline unsigned MergedIndex(const unsigned &index)
    {
        MergeMap::iterator it = mergeMap->lower_bound_keyeq(index);
        return !(it == mergeMap->end()) ? it._Ptr->_Myval.second : index;
    }
    __forceinline tagRICHTYPE *FindType(const unsigned &index)
    {
        TypeMap::iterator it = typeMap->lower_bound_inline(index);
        return !(it == typeMap->end()) ? it._Ptr->_Myval.second : 0;
    }
    __forceinline void Enter(unsigned index, tagRICHTYPE *type)
    {
        typeMap->insert(TypeMap::value_type(index, type));
    }
    void CreatePrimitive(const unsigned &index);
};

// The library's iterator has its != from _List_const_iterator, the shared header's does not derive from that class.
static __forceinline bool Differ(const TypeMap::iterator &left, const TypeMap::iterator &right)
{
    typedef std::_List_const_iterator<TypeMap::_Mylist> const_iterator;
    return (const const_iterator &)left != (const const_iterator &)right;
}

static __forceinline tagRICHTYPE *FindTypeByCall(TypeMap *map, const unsigned &index)
{
    TypeMap::iterator it = map->lower_bound(index);
    return Differ(it, map->end()) ? it._Ptr->_Myval.second : 0;
}

__forceinline void LookupContext::CreatePrimitive(const unsigned &index)
{
    if (primitiveTI2TypeMap.Get()) {
        tagRICHTYPE *known = FindTypeByCall(primitiveTI2TypeMap.Get(), index);
        if (known) {
            Enter(index, known);
            return;
        }
    } else {
        primitiveTI2TypeMap.value = Allocate<37, TypeMap>(200);
    }
    tagRICHTYPE *type = CreateEmptyType();
    Enter(index, type);
    primitiveTI2TypeMap.Get()->insert(TypeMap::value_type(index, type));
    type->primitive = true;
    type->field_10 = index;
}
}

namespace TypeSystem {
// @ 0x10132b20 forced 0,1,2,3,4,5,6,11,12,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,60,36,37,38,39,40,41,42,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,83,84,88,101,89,90,103,91,93,94,95,96,97,98,99,7,14,46,13,45,44,43,114,113,47,48,49,57,58,59,50,51,52,53,115,116,62,61,8,9,10,15,54,55,56,79,86,102,85,87,104,92,108,80,81,82,100,105,106,107,110,109,111,112,117,118,119,121,122,124,123/125,126,127,128,120,129,130,131,132,133,134; lines docs/forced/10132b20.txt
// The arms of the first loop stand in the original's order: it decides the stack slots of the seven inserts' values.
void LookupContext::CreateTypes(tagBV *set)
{
    tagSBVNEXTPOS createPos, fillPos;
    unsigned index;
    for (index = SbvNextEx(set, &createPos); index != ~0u; index = NextMember(&createPos)) {
        unsigned merged = MergedIndex(index);
        tagRICHTYPE *type = FindType(index);
        tagRICHTYPE *mergedType = FindType(merged);
        if (!type) {
            if (!mergedType) {
                if (index < FirstRecordIndex) {
                    if (index != merged) {
                        assert(FILE_NAME, 0xd76);
                        __assume(0);            // it does not return
                    }
                    CreatePrimitive(merged);
                } else {
                    unsigned length;
                    const TypeRecord *record = trp->GetRecord(merged, &length);
                    switch (record->leaf) {
                    case LF_ARGLIST:
                    case LF_FIELDLIST:
                    case LF_BITFIELD:
                        continue;               // these are no types of their own
                    }
                    tagRICHTYPE *created;
                    if (record->leaf == LF_ENUM) {
                        unsigned underlyingType = ((const lfEnum *)record)->underlyingType;
                        created = FindTypeByCall(typeMap, underlyingType);
                    } else
                        created = CreateEmptyType();
                    typeMap->insert_inline(TypeMap::value_type(index, created));
                    if (index != merged)
                        Enter(merged, created);
                }
            } else
                Enter(index, mergedType);
        } else if (!mergedType)
            Enter(merged, type);
    }

    for (index = SbvNextEx(set, &fillPos); index != ~0u; index = NextMember(&fillPos)) {
        tagRICHTYPE *type = FindType(index);
        if (type) {
            unsigned merged = MergedIndex(index);
            if (index == merged && (!type->primitive || TypeIsConflicting(type))) {
                FillTypeDetails(merged);
                AnnotateIfTypeIsKnownOpen(type);
            }
        }
    }
}
}
