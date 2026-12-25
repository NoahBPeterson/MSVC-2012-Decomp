// build: ltcg /EHs-c-
#define _HAS_EXCEPTIONS 0
// @ 0x10131160 forced 0,1,2,3,20,5,6,7,8,9,10,11,12,13,14,15,74,80,81,82,83,84,85,86,4,21,76,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,64,65,66,67,68,69,78,72,73,87,75,63,16,17,18,19,71,70,95,93,92,89,90,79,88,94,22,91,77,23,24,96/97,98,99,100,101,102,103,104; lines docs/forced/10131160.txt
// TypeSystem::Merger::MergeRecord from typeSysBuild.obj: copies one CodeView type record with its type indices mapped,
// and finds the copy among the merged records or adds it to them; returns its index there.
// _Nil_obj is the empty _Nil the insert helper is called with; it has no public name, so it is spelled with the address
// it has in the original.
#define _Nil_obj g_103fa94e
#include "inline_hash_b269.h"

extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
extern "C" int __cdecl memcmp(const void *, const void *, unsigned);
#pragma function(memcpy)
#pragma intrinsic(memcmp)
extern "C" unsigned __cdecl _rotl(unsigned, int);
#pragma intrinsic(_rotl)

namespace std {
template<class _Ty, class _Alloc> class vector {
public:
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    __forceinline unsigned size() const { return _Mylast - _Myfirst; }
    __forceinline _Ty &operator[](unsigned _Pos) { return _Myfirst[_Pos]; }
    void push_back(const _Ty &);
};
typedef _Uhash_compare<unsigned int, hash<unsigned int>, equal_to<unsigned int> > _Index_compare;
typedef UTCPoolAllocator<37, pair<unsigned int, unsigned int> > _Index_alloc;

// The multimap of the merged records. The header's _Hash with _Insert protected, as its public name says it is.
class _Record_traits : public _Umap_traits<unsigned int, unsigned int, _Index_compare, _Index_alloc, true> { };
template<> class _Hash<_Umap_traits<unsigned int, unsigned int, _Index_compare, _Index_alloc, true> >
    : public _Hash<_Record_traits> {
public:
    __forceinline iterator insert(value_type &&_Val)
        { return (_Insert((value_type &&)_Val, _Nil_obj).first); }
protected:
    template<class _Valty, class _Nodety>
    pair<iterator, bool> _Insert(_Valty &&, _Nodety);       // a call
};
template<class _Kty, class _Ty, class _Hasher, class _Keyeq, class _Alloc> class unordered_multimap
    : public _Hash<_Umap_traits<_Kty, _Ty, _Uhash_compare<_Kty, _Hasher, _Keyeq>, _Alloc, true> > { };

// The search in the map of the indices that are merged already: the header's, but the second comparison is a call here.
typedef _Hash<_Umap_traits<unsigned int, unsigned int, _Index_compare, _Index_alloc, false> > _Merged_index_hash;
template<> __forceinline _Merged_index_hash::iterator _Merged_index_hash::lower_bound_inline(const unsigned int &_Keyval)
{
    size_type _Bucket = _Hashval(_Keyval);
    for (_Unchecked_iterator _Where = _Begin(_Bucket); !(_Where == _End(_Bucket)); ++_Where)
        if (!this->_Differ(this->_Kfn(*_Where), _Keyval))
            return ((_Index_compare &)*this)(_Keyval, this->_Kfn(*_Where)) ? end() : _Make_iter(_Where);
    return end();
}
}

struct lfFieldList; struct lfVBClass; struct lfArray; struct lfEnum; struct lfProc;
#pragma pack(push, 1)
struct lfEasy { unsigned short leaf, attributes; };
struct lfTypeAt2 { unsigned short leaf; unsigned long type; };                      // modifier, bit-field
struct lfTypeAt4 { unsigned short leaf, attributes; unsigned long type; };          // base class, member
struct lfUnion { unsigned short leaf, count, properties; unsigned long fieldList; };
struct lfClass { unsigned short leaf, count, properties; unsigned long fieldList, derived, vshape; };
struct lfMFunc { unsigned short leaf; unsigned long returnType, classType, thisType; unsigned short rest[2]; unsigned long arguments; };
struct lfArgList { unsigned short leaf; unsigned long count; unsigned long items[1]; };
struct SYMTYPE { unsigned short length, kind; };
struct lfPointer {
    unsigned short leaf;
    unsigned long type;
    unsigned long attributes;           // +6: kind, mode (from bit 5), flags, size (from bit 13)
    SYMTYPE symbol;                     // +a, or the class of a pointer to member and
    unsigned short memberPointerKind;   // +e
};
#pragma pack(pop)

namespace TypeSystem {

struct MergedTR {
    const void *record;
    int size;
};
struct TypeRecord {
    const lfEasy *record;
    int size;
};
class TRP {
public:
    virtual const lfEasy *GetTypeRecord(unsigned id, int *size) = 0;
    char field_4[0x10];
    TypeRecord **records;       // +14
};
typedef const lfEasy *(__thiscall *RecordGetter)(TRP *, unsigned, int *);

typedef std::unordered_map<unsigned, unsigned, std::hash<unsigned>, std::equal_to<unsigned>,
    UTCPoolAllocator<37, std::pair<unsigned, unsigned> > > IndexMap;
typedef std::unordered_multimap<unsigned, unsigned, std::hash<unsigned>, std::equal_to<unsigned>,
    UTCPoolAllocator<37, std::pair<unsigned, unsigned> > > HashMap;
typedef std::vector<MergedTR, UTCPoolAllocator<37, MergedTR> > MergedRecords;

enum TIDependencyFlags { FLAG_0 = 0, FLAG_1 = 1, FLAG_2 = 2, FLAG_4 = 4 };
class TIMappingVisitor {
public:
    IndexMap *mapping;
    char *start;                // the record being built
    char *end;                  // where it goes on
    void VisitTI(unsigned long &type, TIDependencyFlags flags);
    __forceinline void MapTI(unsigned long &type)       // VisitTI with FLAG_0, where it is inlined
    {
        if (type >= 0x1000) {
            IndexMap::iterator it = mapping->lower_bound(type);
            type = it._Ptr->_Myval.second;
        }
    }
};

template<typename T, typename V> void WalkDependenciesOfEnumRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfArrayRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfVirtualBaseClassLeaf(T *, V &);
template<typename T, typename V> void WalkDependenciesOfProcedureRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfBaseSymbol(T *, V &);
template<typename V> void WalkFieldList(const lfFieldList *, int, TRP *, V &);
}
extern "C" const lfEasy *__cdecl sub_10131d90();     // ILTRP::GetTypeRecord
namespace TypeSystem {

__forceinline const lfEasy *GetTypeRecord(TRP *trp, unsigned id, int *size)
{   // the call that the profile predicts, inlined
    RecordGetter getter = **(RecordGetter **)trp;
    if (getter == (RecordGetter)sub_10131d90) {
        const TypeRecord *table = *trp->records;
        *size = table[id - 0x1000].size;
        return table[id - 0x1000].record;
    }
    return getter(trp, id, size);
}

class Merger {
public:
    MergedRecords *records;     // +0
    void *field_4;
    HashMap *hashes;            // +8: of the merged records, by their contents
    char *buffer;               // +c
private:
    unsigned MergeRecord(TRP *, unsigned, IndexMap *);
    friend struct Caller;
};

#pragma optimize("t", on)     // the original is compiled for speed, as its profile says
unsigned Merger::MergeRecord(TRP *trp, unsigned id, IndexMap *merged)
{
    if (merged) {
        IndexMap::iterator it = merged->lower_bound_inline(id);
        if (!(it == merged->end()))
            return it._Ptr->_Myval.second;
    }
    int recordSize;             // apart from `size`, whose address is never taken
    const lfEasy *record = GetTypeRecord(trp, id, &recordSize);
    int size = recordSize;
    char *copy = buffer;
    TIMappingVisitor visitor;
    visitor.mapping = merged;
    visitor.start = copy;
    visitor.end = copy;
    if (record->leaf == 0x1203) {
        WalkFieldList((const lfFieldList *)record, size, trp, visitor);
    } else if (record->leaf != 0x1510) {
        memcpy(copy, record, size);
        // c2 tests the most frequent leaves in front of each switch, as the profile says. Equal arms are written out, not
        // grouped: grouped, the jump table gets a second one of bytes. With 0x1002 last, c2 does not join the ends of the
        // arms that call VisitTI.
        switch (((lfEasy *)copy)->leaf) {
        case 0x1001:
        case 0x1205:
            visitor.VisitTI(((lfTypeAt2 *)copy)->type, FLAG_0);
            break;
        case 0x1008:
            WalkDependenciesOfProcedureRecord((lfProc *)copy, visitor);
            break;
        case 0x1009: {
            lfMFunc *function = (lfMFunc *)copy;
            visitor.VisitTI(function->thisType, FLAG_0);
            visitor.VisitTI(function->returnType, FLAG_0);
            visitor.VisitTI(function->arguments, FLAG_4);
            break;
        }
        case 0x1201: {
            lfArgList *list = (lfArgList *)copy;
            for (unsigned i = 0; i < list->count; ++i)
                visitor.VisitTI(list->items[i], FLAG_0);
            break;
        }
        case 0x1400:
            visitor.VisitTI(((lfTypeAt4 *)copy)->type, FLAG_2);
            break;
        case 0x1401:
        case 0x1402:
            WalkDependenciesOfVirtualBaseClassLeaf((lfVBClass *)copy, visitor);
            break;
        case 0x1503:
            WalkDependenciesOfArrayRecord((lfArray *)copy, visitor);
            break;
        case 0x1504:
        case 0x1505: {
            lfClass *structure = (lfClass *)copy;
            visitor.VisitTI(structure->fieldList, FLAG_4);
            visitor.VisitTI(structure->derived, FLAG_1);
            visitor.VisitTI(structure->vshape, FLAG_1);
            break;
        }
        case 0x1506:
            visitor.VisitTI(((lfUnion *)copy)->fieldList, FLAG_4);
            break;
        case 0x1507:
            WalkDependenciesOfEnumRecord((lfEnum *)copy, visitor);
            break;
        case 0x1409:
            visitor.VisitTI(((lfTypeAt4 *)copy)->type, FLAG_1);
            break;
        case 0x150d:
            visitor.VisitTI(((lfTypeAt4 *)copy)->type, FLAG_0);
            break;
        case 0x150e:
            visitor.VisitTI(((lfTypeAt4 *)copy)->type, FLAG_0);
            break;
        case 0x150f:
            visitor.VisitTI(((lfTypeAt4 *)copy)->type, FLAG_1);
            break;
        case 0x1510:
            visitor.VisitTI(((lfTypeAt4 *)copy)->type, FLAG_1);
            break;
        case 0x1511:
            visitor.VisitTI(((lfTypeAt4 *)copy)->type, FLAG_1);
            break;
        case 0x1002: {
            lfPointer *pointer = (lfPointer *)copy;
            visitor.MapTI(pointer->type);
            if ((pointer->attributes & 0xe0) == 0 && (pointer->attributes & 0x1f) == 4)
                WalkDependenciesOfBaseSymbol(&pointer->symbol, visitor);
            break;
        }
        default:
            __assume(0);
        }
        switch (((lfEasy *)copy)->leaf) {
        case 0x1002: {
            lfPointer *pointer = (lfPointer *)copy;
            unsigned long attributes = pointer->attributes;
            unsigned mode = (attributes >> 5) & 7;
            if (mode == 2 || mode == 3) {
                pointer->attributes = attributes & ~0x7e000;
                pointer->memberPointerKind = 0;
            }
            break;
        }
        case 0x1504:
        case 0x1505:
            ((lfEasy *)copy)->attributes = 0;
            break;
        case 0x1506:
            ((lfEasy *)copy)->attributes = 0;
            break;
        }
        visitor.end += size;
    }

    int length = visitor.end - visitor.start;
    unsigned hash = 0;
    for (const char *p = copy, *end = copy + length; p != end; ++p)
        hash = _rotl(hash, 5) ^ *(const unsigned char *)p;
    unsigned found = 0;
    HashMap::iterator it = hashes->lower_bound_inline(hash);
    while (!(it == hashes->end()) && it._Ptr->_Myval.first == hash) {
        MergedTR other = (*records)[it._Ptr->_Myval.second - 0x1000];
        if (other.size == length && memcmp(copy, other.record, length) == 0)
            found = it._Ptr->_Myval.second;
        it._Ptr = it._Ptr->_Next;
        if (found)
            return found;
    }

    void *storage = getmem(0x25, length);
    memcpy(storage, copy, visitor.end - visitor.start);
    unsigned index;
    {
        MergedTR entry;
        entry.record = storage;     // the original counts the records between the two stores
        index = records->size() + 0x1000;
        entry.size = visitor.end - visitor.start;
        records->push_back(entry);
    }
    hashes->insert(HashMap::value_type(hash, index));
    return index;
}
#pragma optimize("", on)

// Not in the original: MergeRecord is private and its callers are in other files, and without one the link drops it.
struct Caller {
    static unsigned Run(Merger *merger, TRP *trp, unsigned id, IndexMap *map) { return merger->MergeRecord(trp, id, map); }
};
unsigned RunMerger(Merger *merger, TRP *trp, unsigned id, IndexMap *map) { return Caller::Run(merger, trp, id, map); }

} // namespace TypeSystem
