// build: ltcg /EHs-c-
#define _HAS_EXCEPTIONS 0
// @ 0x101317b0 open 91% regalloc: whole body, for speed. With counts entry=1000000 L11#1=1/10 L41#2=1000/0 fill, frame align pad and the cold arms of the inlined helpers at no executions (counts lines of their own) the frame and nearly every instruction agree; registers, the spills that follow from them and the block order are left. Tried: a hill climb over the counts of every branch, fit from there, the order of declarations in GetOrAddNode and TestAndSetBit
// TypeSystem::TransitiveClosure::ComputeTransitiveClosureCore from typeSysBuild.obj: from the type indices of a set,
// finds every primitive type they reach, by walking the records with a work list.
#include "pool.h"
#include <new>
#include <utility>

// The parts of <vector>, <list> and <xhash> that this function uses, hand-declared like subq_10130940.cpp and
// subq_1012f870.cpp: under the profile the library's own members stay calls, and the original has them inlined.
namespace std {
template<class _Ty, class _Alloc> class vector {
public:
    typedef const _Ty &const_reference;
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    __forceinline vector() : _Myfirst(0), _Mylast(0), _Myend(0) { }
    __forceinline ~vector() { _Tidy(); }
    __forceinline unsigned size() const { return _Mylast - _Myfirst; }
    __forceinline bool empty() const { return _Myfirst == _Mylast; }
    __forceinline _Ty &back() { return *(_Mylast - 1); }
    __forceinline void pop_back() { if (!empty()) --_Mylast; }
    __forceinline void push_back(const _Ty &_Val);
protected:
    __forceinline bool _Inside(const _Ty *_Ptr) const { return _Ptr < _Mylast && _Myfirst <= _Ptr; }
    void _Reserve(unsigned);
    void _Tidy();
};
template<class _Ty> class allocator {
public:
    __declspec(noinline) void construct(_Ty *_Ptr, const _Ty &_Val) { ::new ((void *)_Ptr) _Ty(_Val); }
};
template<class _Ty, class _Alloc> __forceinline void vector<_Ty, _Alloc>::push_back(const _Ty &_Val)
{
    if (_Inside(&_Val)) {
        unsigned _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend)
            _Reserve(1);
        ((allocator<_Ty> *)this)->construct(_Mylast, _Myfirst[_Idx]);
        ++_Mylast;
    } else {
        if (_Mylast == _Myend)
            _Reserve(1);
        _Ty *_Ptr = _Mylast;
        if (_Ptr)
            *_Ptr = _Val;
        ++_Mylast;
    }
}
template<class _Ty, class _Alloc> __declspec(noinline) void vector<_Ty, _Alloc>::_Reserve(unsigned)
{   // the link's clone for the constant 1: the count is never read
    _Ty *p = _Myfirst;
    _Myend = p + 1;
    _Mylast = p;
    _Myfirst = p;
}

template<class _Kty> struct hash;
template<> struct equal_to<unsigned> {
    __declspec(noinline) bool operator()(const unsigned &_Left, const unsigned &_Right) const { return _Left == _Right; }
};
template<class _Kty, class _Hasher, class _Keyeq> class _Uhash_compare;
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
                return !equal_to<_Kty>()(_Keyval, _Where->first) ? end() : iterator(_Where._Ptr);
        return end();
    }
};
}

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
enum tagMEMPOOL { POOL_WPA = 0x26 };
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    signed char pool;
};
struct tagSBVNEXTPOS {
    tagSBV *node;
    unsigned long bits[2];
};

unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
tagSBV *SbvAlloc(tagBV *);

static __forceinline tagBV *NewSet(tagMEMPOOL pool)
{
    tagBV *set = BvAllocPbv(pool);
    set->pool = (signed char)pool;
    return set;
}
static __forceinline tagSBV *GetOrAddNode(tagBV *set, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &set->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = SbvAlloc(set);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}
static __forceinline int TestAndSetBit(tagBV *set, unsigned long bit)
{
    tagSBV *node = GetOrAddNode(set, bit);
    BitWord old = node->bits;
    BitWord mask = BIT_masks[bit & 63];
    node->bits = old | mask;
    return (old & mask) != 0;
}

struct lfFieldList; struct lfVBClass; struct lfArray; struct lfEnum; struct lfProc;
#pragma pack(push, 1)
struct lfEasy { unsigned short leaf; };
struct lfTypeAt2 { unsigned short leaf; unsigned type; };                           // modifier, bit-field
struct lfTypeAt4 { unsigned short leaf, attributes; unsigned type; };               // base class, member
struct lfTypeAt6 { unsigned short leaf, count, properties; unsigned type; };        // class, union
struct lfMFunc { unsigned short leaf; unsigned returnType, classType, thisType; unsigned short rest[2]; unsigned arguments; };
struct lfArgList { unsigned short leaf; unsigned count; unsigned items[1]; };
struct SYMTYPE { unsigned short length, kind; };
struct lfPointer { unsigned short leaf; unsigned type; unsigned long attributes; SYMTYPE symbol; };
#pragma pack(pop)

namespace TypeSystem {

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

class TransitiveClosure;
enum TIDependencyFlags { FLAG_0 = 0, FLAG_1 = 1, FLAG_2 = 2, FLAG_4 = 4 };
class TIDependencyVisitor {
public:
    void VisitTI(unsigned type, TIDependencyFlags flags);
    __forceinline void ClearTI(unsigned) { }        // the mapping visitor stores 0 here
    int size;                   // of the records walked
    TransitiveClosure *closure;
};

template<typename T, typename V> void WalkDependenciesOfEnumRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfArrayRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfVirtualBaseClassLeaf(T *, V &);
template<typename T, typename V> void WalkDependenciesOfProcedureRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfBaseSymbol(T *, V &);
template<typename V> void WalkFieldList(const lfFieldList *, int, TRP *, V &);

typedef std::_Hash<std::_Umap_traits<unsigned, unsigned, std::_Uhash_compare<unsigned, std::hash<unsigned>,
    std::equal_to<unsigned> >, UTCPoolAllocator<38, std::pair<unsigned, unsigned> >, false> > IndexMapHash;
}
namespace std {
template<class _Kty, class _Ty, class _Hasher, class _Keyeq, class _Alloc> class unordered_map
    : public _Hash<_Umap_traits<_Kty, _Ty, _Uhash_compare<_Kty, _Hasher, _Keyeq>, _Alloc, false> > { };
}
extern "C" const lfEasy *__cdecl sub_10131d90();     // ILTRP::GetTypeRecord
namespace TypeSystem {
typedef std::unordered_map<unsigned, unsigned, std::hash<unsigned>, std::equal_to<unsigned>,
    UTCPoolAllocator<38, std::pair<unsigned, unsigned> > > IndexMap;
typedef std::vector<unsigned, UTCPoolAllocator<38, unsigned> > WorkList;

class TransitiveClosure {
public:
    IndexMap *declarations;     // +0: declaration to definition
    TRP *trp;                   // +4
    tagBV *visited;             // +8
    tagBV *primitives;          // +c
    WorkList *workList;         // +10
    int maxSize;                // +14: of the largest record
private:
    void AddToWorkList(unsigned ti);
    __forceinline const lfEasy *GetTypeRecord(unsigned ti, int *size)
    {   // the call that the profile predicts, inlined
        RecordGetter getter = **(RecordGetter **)trp;
        if (getter == (RecordGetter)sub_10131d90) {
            const TypeRecord *table = *trp->records;
            *size = table[ti - 0x1000].size;
            return table[ti - 0x1000].record;
        }
        return getter(trp, ti, size);
    }
    tagBV *ComputeTransitiveClosureCore(tagBV *, IndexMap *, TRP *);
    friend class TIDependencyVisitor;
    friend struct Caller;
};

__forceinline void TIDependencyVisitor::VisitTI(unsigned type, TIDependencyFlags flags)
{
    if (flags != FLAG_1)
        closure->AddToWorkList(type);
}

#pragma optimize("t", on)     // the original is compiled for speed, as its profile says
tagBV *TransitiveClosure::ComputeTransitiveClosureCore(tagBV *types, IndexMap *map, TRP *provider)
{
    declarations = map;
    trp = provider;
    visited = NewSet(POOL_WPA);
    primitives = NewSet(POOL_WPA);
    WorkList list;
    workList = &list;
    maxSize = 0;
    {   // the position's stack slot is used again below
        tagSBVNEXTPOS pos;
        for (unsigned long bit = SbvNextEx(types, &pos); bit != ~0UL; bit = SbvNextEx(0, &pos)) {
            unsigned ti = bit;
            if (ti == 0)
                continue;
            if (ti < 0x1000)
                SbvSetBit(primitives, ti);
            else if (!TestAndSetBit(visited, ti))
                workList->push_back(ti);
        }
    }
    while (workList->size() > 0) {
        unsigned ti = workList->back();
        workList->pop_back();
        if (TestAndSetBit(primitives, ti))
            continue;
        int recordSize;
        const lfEasy *record = GetTypeRecord(ti, &recordSize);
        int size = recordSize;
        TIDependencyVisitor visitor;
        visitor.size = 0;
        visitor.closure = this;
        if (record->leaf == 0x1203) {
            WalkFieldList((const lfFieldList *)record, size, trp, visitor);
        } else if (record->leaf != 0x1510) {
            // The original peels the four kinds its profile finds most off the switch.
            int leaf = record->leaf;
            if (leaf == 0x1002) {
                const lfPointer *pointer = (const lfPointer *)record;
                visitor.VisitTI(pointer->type, FLAG_0);
                unsigned long tag = pointer->attributes;
                if ((tag & 0xe0) == 0 && (tag & 0x1f) == 4)
                    WalkDependenciesOfBaseSymbol(&pointer->symbol, visitor);
            } else if (leaf == 0x1009) {
                const lfMFunc *function = (const lfMFunc *)record;
                visitor.VisitTI(function->thisType, FLAG_0);
                visitor.VisitTI(function->returnType, FLAG_0);
                visitor.VisitTI(function->arguments, FLAG_0);
            } else if (leaf == 0x1201) {
                const lfArgList *list = (const lfArgList *)record;
                for (unsigned i = 0; i < list->count; ++i)
                    visitor.VisitTI(list->items[i], FLAG_0);
            } else if (leaf == 0x1505) {
                visitor.VisitTI(((const lfTypeAt6 *)record)->type, FLAG_0);
            } else {
                switch (leaf) {
                case 0x1001:
                case 0x1205:
                    visitor.VisitTI(((const lfTypeAt2 *)record)->type, FLAG_0);
                    break;
                case 0x1008:
                    WalkDependenciesOfProcedureRecord((const lfProc *)record, visitor);
                    break;
                case 0x1400:
                    visitor.VisitTI(((const lfTypeAt4 *)record)->type, FLAG_0);
                    break;
                case 0x1401:
                case 0x1402:
                    WalkDependenciesOfVirtualBaseClassLeaf((const lfVBClass *)record, visitor);
                    break;
                case 0x1409:
                    visitor.VisitTI(((const lfTypeAt4 *)record)->type, FLAG_1);
                    break;
                case 0x1503:
                    WalkDependenciesOfArrayRecord((const lfArray *)record, visitor);
                    break;
                case 0x1504:
                    visitor.VisitTI(((const lfTypeAt6 *)record)->type, FLAG_0);
                    break;
                case 0x1506:
                    visitor.VisitTI(((const lfTypeAt6 *)record)->type, FLAG_0);
                    break;
                case 0x1507:
                    WalkDependenciesOfEnumRecord((lfEnum *)record, visitor);
                    break;
                case 0x150d:
                    visitor.VisitTI(((const lfTypeAt4 *)record)->type, FLAG_0);
                    break;
                case 0x150e:
                    visitor.VisitTI(((const lfTypeAt4 *)record)->type, FLAG_0);
                    break;
                case 0x150f:
                    visitor.VisitTI(((const lfTypeAt4 *)record)->type, FLAG_1);
                    break;
                case 0x1510:
                    visitor.VisitTI(((const lfTypeAt4 *)record)->type, FLAG_1);
                    break;
                case 0x1511:
                    visitor.ClearTI(((const lfTypeAt4 *)record)->type);
                    break;
                default:
                    __assume(0);
                }
            }
            visitor.size += size;
        }
        if (visitor.size > maxSize)
            maxSize = visitor.size;
        unsigned key = ti;
        IndexMap::iterator it = declarations->find(key);
        if (it != declarations->end() && it->second != ti)
            AddToWorkList(it->second);
    }
    return primitives;
}
#pragma optimize("", on)

struct Caller {
    static tagBV *Run(TransitiveClosure *closure, tagBV *types, IndexMap *map, TRP *trp)
    { return closure->ComputeTransitiveClosureCore(types, map, trp); }
};
tagBV *RunClosure(TransitiveClosure *closure, tagBV *types, IndexMap *map, TRP *trp)
{ return Caller::Run(closure, types, map, trp); }

} // namespace TypeSystem
