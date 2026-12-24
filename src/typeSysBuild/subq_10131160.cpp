// build: ltcg /EHs-c-
#define _HAS_EXCEPTIONS 0
// @ 0x10131160 open 88% regalloc: whole body, for speed. The original does not merge the tails of the VisitTI arms: under counts entry=1000000 fill, frame align pad, that takes ftail off at L32 L41 L46 L52 L59 L68 L72 L78 L81 L84 L87 (all #1; lines of the body before the pragma, a test of memcmp was split since); then registers, two stack slots too many and the block order are left. fit went from 184 to 141 differences
// TypeSystem::Merger::MergeRecord from typeSysBuild.obj: copies one CodeView type record with its type indices mapped,
// and finds the copy among the merged records or adds it to them; returns its index there.
#include "pool.h"
#include <utility>

extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
extern "C" int __cdecl memcmp(const void *, const void *, unsigned);
#pragma function(memcpy)
#pragma intrinsic(memcmp)
extern "C" unsigned __cdecl _rotl(unsigned, int);
#pragma intrinsic(_rotl)
char *getmem(unsigned pool, unsigned size);

// The parts of <vector>, <list> and <xhash> that this function uses, hand-declared like subq_10130940.cpp and
// subq_1012f870.cpp: under the profile the library's own members stay calls, and the original has some inlined.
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
// The value type, with a constructor that is inlined under a profile too.
template<> struct pair<const unsigned, unsigned> {
    __forceinline pair(const unsigned &_Val1, const unsigned &_Val2) : first(_Val1), second(_Val2) { }
    const unsigned first;
    unsigned second;
};
template<class _Kty> struct hash;
template<class _Kty, class _Hasher, class _Keyeq> class _Uhash_compare {
public:
    __declspec(noinline) bool operator()(const _Kty &_Left, const _Kty &_Right) const   // true while the keys differ
        { return !(_Left == _Right); }
};
template<class _Ty> struct _List_simple_types {
    typedef _Ty value_type;
};
template<class _Ty> struct _List_node {
    _List_node *_Next;
    _List_node *_Prev;
    _Ty _Myval;
};
template<class _Ty> class _List_val {
public:
    typedef typename _Ty::value_type value_type;
    typedef _List_node<value_type> *_Nodeptr;
    _Nodeptr _Myhead;           // the node before begin(), its end()
    unsigned _Mysize;
};
template<class _Mylist> class _List_const_iterator {
public:
    typename _Mylist::_Nodeptr _Ptr;
    __forceinline bool operator==(const _List_const_iterator &_Right) const { return _Ptr == _Right._Ptr; }
    __forceinline bool operator!=(const _List_const_iterator &_Right) const { return !(*this == _Right); }
};
template<class _Mylist> class _List_iterator : public _List_const_iterator<_Mylist> {
public:
    __forceinline _List_iterator() { }
    __forceinline _List_iterator(typename _Mylist::_Nodeptr _Pnode) { _Ptr = _Pnode; }
    __forceinline typename _Mylist::value_type *operator->() const { return &_Ptr->_Myval; }
};
template<class _Kty, class _Ty, class _Tr, class _Alloc, bool _Mfl> class _Umap_traits;
template<class _Traits> class _Hash;
template<class _Kty, class _Ty, class _Tr, class _Alloc, bool _Mfl>
class _Hash<_Umap_traits<_Kty, _Ty, _Tr, _Alloc, _Mfl> > {
public:
    typedef _List_val<_List_simple_types<pair<const _Kty, _Ty> > > _Mylist;
    typedef _List_iterator<_Mylist> iterator;
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    typedef pair<const _Kty, _Ty> value_type;
    _Mylist _List;              // +0
    iterator *_Vec;             // +8: first and last node of each bucket
    iterator *_Veclast;
    iterator *_Vecend;
    unsigned _Mask;             // +14
    unsigned _Maxidx;           // +18
    float _Max_bucket_size;
    __forceinline iterator end() { return iterator(_List._Myhead); }
    __forceinline iterator _Begin(unsigned _Bucket) { return _Vec[2 * _Bucket]; }
    __forceinline iterator _End(unsigned _Bucket)
    {
        if (_Vec[2 * _Bucket] == end())
            return end();
        return iterator(_Vec[2 * _Bucket + 1]._Ptr->_Next);
    }
    __forceinline unsigned _Hashval(const _Kty &_Keyval) const
    {
        const unsigned char *_Bytes = (const unsigned char *)&_Keyval; // FNV-1a; the library's loop over them, unrolled
        unsigned _Num = (0x811c9dc5 ^ _Bytes[0]) * 0x1000193;
        _Num = (_Num ^ _Bytes[1]) * 0x1000193;
        _Num = (_Num ^ _Bytes[2]) * 0x1000193;
        _Num = (_Num ^ _Bytes[3]) * 0x1000193;
        _Num &= _Mask;
        if (_Maxidx <= _Num)
            _Num -= (_Mask >> 1) + 1;
        return _Num;
    }
    __forceinline iterator find(const _Kty &_Keyval)
    {
        unsigned _Bucket = _Hashval(_Keyval);
        for (iterator _Where = _Begin(_Bucket); _Where != _End(_Bucket); _Where._Ptr = _Where._Ptr->_Next)
            if (_Where->first == _Keyval)
                return !_Mfl && _Tr()(_Keyval, _Where->first) ? end() : iterator(_Where._Ptr);
        return end();
    }
    __declspec(noinline) iterator lower_bound(const _Kty &_Keyval) { return find(_Keyval); }    // kept a call
    template<class _Valty, class _Nodety> pair<iterator, bool> _Insert(_Valty &&_Val, _Nodety);
    __forceinline iterator insert(value_type &&_Val) { return _Insert((value_type &&)_Val, _Nil_obj).first; }
};

template<class _Kty, class _Ty, class _Hasher, class _Keyeq, class _Alloc> class unordered_map
    : public _Hash<_Umap_traits<_Kty, _Ty, _Uhash_compare<_Kty, _Hasher, _Keyeq>, _Alloc, false> > { };
template<class _Kty, class _Ty, class _Hasher, class _Keyeq, class _Alloc> class unordered_multimap
    : public _Hash<_Umap_traits<_Kty, _Ty, _Uhash_compare<_Kty, _Hasher, _Keyeq>, _Alloc, true> > { };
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
        if (type >= 0x1000)
            type = mapping->lower_bound(type)->second;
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
        IndexMap::iterator it = merged->find(id);
        if (it != merged->end())
            return it->second;
    }
    int recordSize;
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
        // The original peels the four kinds its profile finds most off the switch.
        int leaf = ((lfEasy *)copy)->leaf;
        if (leaf == 0x1002) {
            lfPointer *pointer = (lfPointer *)copy;
            visitor.MapTI(pointer->type);
            unsigned long tag = pointer->attributes;
            if ((tag & 0xe0) == 0 && (tag & 0x1f) == 4)
                WalkDependenciesOfBaseSymbol(&pointer->symbol, visitor);
        } else if (leaf == 0x1009) {
            lfMFunc *function = (lfMFunc *)copy;
            visitor.VisitTI(function->thisType, FLAG_0);
            visitor.VisitTI(function->returnType, FLAG_0);
            visitor.VisitTI(function->arguments, FLAG_4);
        } else if (leaf == 0x1201) {
            lfArgList *list = (lfArgList *)copy;
            for (unsigned i = 0; i < list->count; ++i)
                visitor.VisitTI(list->items[i], FLAG_0);
        } else if (leaf == 0x1505) {
            lfClass *structure = (lfClass *)copy;
            visitor.VisitTI(structure->fieldList, FLAG_4);
            visitor.VisitTI(structure->derived, FLAG_1);
            visitor.VisitTI(structure->vshape, FLAG_1);
        } else {
            switch (leaf) {
            case 0x1001:
            case 0x1205:
                visitor.VisitTI(((lfTypeAt2 *)copy)->type, FLAG_0);
                break;
            case 0x1008:
                WalkDependenciesOfProcedureRecord((lfProc *)copy, visitor);
                break;
            case 0x1400:
                visitor.VisitTI(((lfTypeAt4 *)copy)->type, FLAG_2);
                break;
            case 0x1401:
            case 0x1402:
                WalkDependenciesOfVirtualBaseClassLeaf((lfVBClass *)copy, visitor);
                break;
            case 0x1409:
                visitor.VisitTI(((lfTypeAt4 *)copy)->type, FLAG_1);
                break;
            case 0x1503:
                WalkDependenciesOfArrayRecord((lfArray *)copy, visitor);
                break;
            case 0x1504: {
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
            default:
                __assume(0);
            }
        }
        int kind = ((lfEasy *)copy)->leaf;
        if (kind < 0x1003 || kind >= 0x1504) {  // the profile's most frequent range has nothing to leave out
            switch (kind) {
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
        }
        visitor.end += size;
    }

    int length = visitor.end - visitor.start;
    unsigned hash = 0;
    for (const char *p = copy, *end = copy + length; p != end; ++p)
        hash = _rotl(hash, 5) ^ *(const unsigned char *)p;
    unsigned found = 0;
    HashMap::iterator it = hashes->find(hash);
    HashMap::iterator end = hashes->end();
    while (it != end && it->first == hash) {
        if ((*records)[it->second - 0x1000].size == length) {
            int difference = memcmp(copy, (*records)[it->second - 0x1000].record, length);
            if (difference == 0)
                found = it->second;
        }
        it._Ptr = it._Ptr->_Next;
        if (found)
            return found;
    }

    void *storage = getmem(0x25, length);
    memcpy(storage, copy, visitor.end - visitor.start);
    unsigned index;
    {
        MergedTR entry;
        entry.record = storage;
        entry.size = visitor.end - visitor.start;
        index = records->size() + 0x1000;
        records->push_back(entry);
    }
    hashes->insert(HashMap::value_type(hash, index));
    return index;
}
#pragma optimize("", on)

struct Caller {
    static unsigned Run(Merger *merger, TRP *trp, unsigned id, IndexMap *map) { return merger->MergeRecord(trp, id, map); }
};
unsigned RunMerger(Merger *merger, TRP *trp, unsigned id, IndexMap *map) { return Caller::Run(merger, trp, id, map); }

} // namespace TypeSystem
