// build: ltcg /EHs-c-
#define _HAS_EXCEPTIONS 0
// @ 0x10130c40 open 89% regalloc: whole body, for speed. With counts entry=1000000 fill and frame align on the frame size and nearly every instruction agree; left are registers, the list size (the original loads it, adds 1 and stores it, ours increments memory) and the block order. Not tried yet: counts for the cold arms of the inlined hash members
// TypeSystem::Merger::MergeTypes from typeSysBuild.obj: merges the type records of a set of indices into the common
// ones, notes which declarations now have a definition, and has the types of the merged records created.
#include "pool.h"
#include <intrin.h>
#include <utility>
#pragma intrinsic(_BitScanForward)

// The parts of <vector>, <list> and <xhash> that this function uses, hand-declared like subq_10130940.cpp and
// subq_1012f870.cpp: under the profile the library's own members stay calls, and the original has some inlined.
namespace std {
_CRTIMP2_PURE __declspec(noreturn) void __cdecl _Xlength_error(const char *);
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
template<> struct equal_to<unsigned> {
    __declspec(noinline) bool operator()(const unsigned &_Left, const unsigned &_Right) const { return _Left == _Right; }
};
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
    __declspec(noinline) bool operator==(const _List_const_iterator &_Right) const { return _Ptr == _Right._Ptr; }
    __declspec(noinline) bool operator!=(const _List_const_iterator &_Right) const { return !(*this == _Right); }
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
        if (_Vec[2 * _Bucket]._Ptr == _List._Myhead)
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
        for (iterator _Where = _Begin(_Bucket); _Where._Ptr != _End(_Bucket)._Ptr; _Where._Ptr = _Where._Ptr->_Next)
            if (_Where->first == _Keyval)
                return !equal_to<_Kty>()(_Keyval, _Where->first) ? end() : iterator(_Where._Ptr);
        return end();
    }
    __declspec(noinline) iterator lower_bound(const _Kty &_Keyval) { return find(_Keyval); }    // kept a call
    __forceinline void insert(const _Kty &_Keyval, const _Ty &_Mapped)
    {   // insert the pair unless its key is there
        value_type _Val(_Keyval, _Mapped);
        unsigned _Bucket = _Hashval(_Keyval);
        iterator _Where = _End(_Bucket);
        for (; _Where._Ptr != _Begin(_Bucket)._Ptr; ) {
            _Where._Ptr = _Where._Ptr->_Prev;
            if (_Keyval == _Where->first) {
                if (!_Tr()(_Where->first, _Val.first))
                    return;
                _Where._Ptr = _Where._Ptr->_Next;
                break;
            }
        }
        _Nodeptr _First = _List._Myhead->_Next;
        _Nodeptr _Pnode = (_Nodeptr)getmem(37, sizeof(*_Pnode));
        _Nodeptr _Prev = _First->_Prev;
        if (&_Pnode->_Next)
            _Pnode->_Next = _First;
        if (&_Pnode->_Prev)
            _Pnode->_Prev = _Prev;
        value_type *_Value = &_Pnode->_Myval;
        if (_Value) {
            const_cast<_Kty &>(_Value->first) = _Val.first;
            _Value->second = _Val.second;
        }
        unsigned _Size = _List._Mysize;
        if (0x0ffffffe - _Size < 1)
            _Xlength_error("list<T> too long");
        _List._Mysize = _Size + 1;
        _First->_Prev = _Pnode;
        _Pnode->_Prev->_Next = _Pnode;
        iterator _Plist = _List._Myhead->_Next;
        _Nodeptr _Next = _Plist._Ptr->_Next;
        if (_Where._Ptr != _Next) {     // move the element into place
            _Plist._Ptr->_Prev->_Next = _Next;
            _Next->_Prev->_Next = _Where._Ptr;
            _Where._Ptr->_Prev->_Next = _Plist._Ptr;
            _Nodeptr _Last = _Where._Ptr->_Prev;
            _Where._Ptr->_Prev = _Next->_Prev;
            _Next->_Prev = _Plist._Ptr->_Prev;
            _Plist._Ptr->_Prev = _Last;
        }
        _Insert_bucket(_Plist, _Where, _Bucket);
        _Check_size();
    }
    __forceinline void _Insert_bucket(iterator _Plist, iterator _Where, unsigned _Bucket)
    {
        if (_Vec[2 * _Bucket]._Ptr == _List._Myhead) {
            _Vec[2 * _Bucket] = _Plist;
            _Vec[2 * _Bucket + 1] = _Plist;
        } else if (_Vec[2 * _Bucket]._Ptr == _Where._Ptr) {
            _Vec[2 * _Bucket] = _Plist;
        } else {
            iterator &_Last = _Vec[2 * _Bucket + 1];
            _Last._Ptr = _Last._Ptr->_Next;
            if (_Last != _Plist)
                _Vec[2 * _Bucket + 1] = _Vec[2 * _Bucket + 1]._Ptr->_Prev;
        }
    }
    __forceinline float load_factor() const { return (float)_List._Mysize / (float)_Maxidx; }
    __forceinline void _Check_size()
    {
        if (_Max_bucket_size < load_factor()) {
            unsigned _Newsize = _Maxidx;
            if (_Newsize < 512)
                _Newsize *= 8;
            else if (_Newsize < 0x1fffffff)
                _Newsize *= 2;
            _Init(_Newsize);
            _Reinsert();
        }
    }
    void _Init(unsigned);
    void _Reinsert();
};

template<class _Kty, class _Ty, class _Hasher, class _Keyeq, class _Alloc> class unordered_map
    : public _Hash<_Umap_traits<_Kty, _Ty, _Uhash_compare<_Kty, _Hasher, _Keyeq>, _Alloc, false> > { };
}

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];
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
    unsigned long low, high;    // bits not returned yet
};
struct tagMOD;

unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagBV *BvAllocPbv(tagMEMPOOL);
tagSBV *SbvAlloc(tagBV *);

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
static __forceinline unsigned long NextBit(tagSBVNEXTPOS *pos)
{   // SbvNextEx(0, pos), inlined
    if (!(pos->low | pos->high)) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->low = ((unsigned long *)&pos->node->bits)[0];
        pos->high = ((unsigned long *)&pos->node->bits)[1];
    }
    unsigned long low = pos->low, high = pos->high;
    unsigned long base, word;
    if (low) {
        base = 0;
        word = low;
    } else {
        base = 32;
        word = high;
    }
    unsigned long offset;
    if (!_BitScanForward(&offset, word))
        return ~0UL;
    offset += base;
    unsigned long bit = pos->node->firstBit + offset;
    pos->low = low & ((const unsigned long *)&BIT_clear_masks[bit & 63])[0];
    pos->high = high & ((const unsigned long *)&BIT_clear_masks[bit & 63])[1];
    return bit;
}

namespace TypeSystem {

struct MergedDec2Def {
    unsigned declaration;       // merged index
    unsigned definition;        // the module's index, and later the merged one
};
struct MergedTR;
struct OriginalTR;
typedef std::unordered_map<unsigned, unsigned, std::hash<unsigned>, std::equal_to<unsigned>,
    UTCPoolAllocator<37, std::pair<unsigned, unsigned> > > IndexMap;
typedef std::unordered_map<unsigned, unsigned, std::hash<unsigned>, std::equal_to<unsigned>,
    UTCPoolAllocator<38, std::pair<unsigned, unsigned> > > DeclarationMap;
typedef std::vector<MergedDec2Def, UTCPoolAllocator<38, MergedDec2Def> > MergedDeclarations;
typedef std::vector<MergedTR, UTCPoolAllocator<37, MergedTR> > MergedRecords;

class TRP {
public:
    void *vftable;
    IndexMap *merged;           // +4: to the merged indices, for its module
};
class MergedTRP : public TRP {
public:
    static MergedTRP *New(MergedRecords *);
};
class LookupContext {
public:
    static LookupContext *New(MergedDeclarations *, TRP *, tagMOD *);
    void CreateTypes(tagBV *);
private:
    void MergeDeclarationToDefinitionMap(MergedDeclarations *, tagMOD *, tagBV *);
    friend class Merger;
};

class Merger {
public:
    MergedRecords *records;     // +0
    LookupContext *context;     // +4
    void *hashes;               // +8
    char *buffer;               // +c: for a record being mapped
    unsigned bufferSize;        // +10
    void MergeTypes(tagBV *, unsigned, DeclarationMap *, TRP *, tagMOD *);
private:
    unsigned MergeRecord(TRP *, unsigned, IndexMap *);
};

} // namespace TypeSystem
template<int Pool, class T> T *Allocate();
template<int Pool, class T, class A> T *Allocate(A &&);

namespace TypeSystem {

// Stand-ins: the whole-program build sees that neither reads the module.
__declspec(noinline) LookupContext *LookupContext::New(MergedDeclarations *declarations, TRP *trp, tagMOD *)
{
    LookupContext *context = (LookupContext *)getmem(37, 16);
    ((void **)context)[1] = declarations;
    ((void **)context)[2] = trp;
    return context;
}
__declspec(noinline) void LookupContext::MergeDeclarationToDefinitionMap(MergedDeclarations *declarations, tagMOD *, tagBV *created)
{
    ((void **)this)[1] = declarations;
    ((void **)this)[2] = created;
    CreateTypes(created);
}

#pragma optimize("t", on)     // the original is compiled for speed, as its profile says
void Merger::MergeTypes(tagBV *types, unsigned maxSize, DeclarationMap *definitions, TRP *trp, tagMOD *mod)
{
    unsigned size = maxSize + 4;
    if (size > bufferSize) {
        size = (size + 0xffff) & ~0xffff;
        buffer = getmem(0x25, size);
        bufferSize = size;
    }
    tagBV *created = BvAllocPbv(POOL_WPA);
    created->pool = POOL_WPA;
    if (!trp->merged)
        trp->merged = Allocate<37, IndexMap>(17);
    IndexMap *merged = trp->merged;
    MergedDeclarations *declarations = Allocate<38, MergedDeclarations>();

    tagSBVNEXTPOS pos;
    for (unsigned index = SbvNextEx(types, &pos); index != ~0U; index = NextBit(&pos)) {
        unsigned id = index;
        unsigned to = id;
        if (index >= 0x1000) {
            to = MergeRecord(trp, id, merged);
            if (!to)
                continue;
        }
        merged->insert(id, to);
        tagSBV *node = GetOrAddNode(created, to);
        node->bits |= BIT_masks[to & 63];
        DeclarationMap::iterator it = definitions->find(id);
        if (it._Ptr != definitions->end()._Ptr && it->second != id) {
            MergedDec2Def entry;
            entry.declaration = to;
            entry.definition = it->second;
            declarations->push_back(entry);
        }
    }
    for (unsigned i = 0; i < declarations->size(); ++i) {
        MergedDec2Def entry = (*declarations)[i];
        entry.definition = merged->lower_bound(entry.definition)->second;
        (*declarations)[i] = entry;
    }
    if (context) {
        context->MergeDeclarationToDefinitionMap(declarations, mod, created);
        context->CreateTypes(created);
    } else {
        context = LookupContext::New(declarations, MergedTRP::New(records), mod);
        context->CreateTypes(created);
    }
}
#pragma optimize("", on)

} // namespace TypeSystem
