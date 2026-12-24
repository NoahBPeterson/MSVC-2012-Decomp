// build: ltcg
#define _HAS_EXCEPTIONS 0
// @ 0x101303b0 forced 0,1,2,5,45,46,47,40,41,43,15,6,10,11,12,23,24,25,7,16,17,18,19,20,35,13,14,42,48,3,4,8,9,26,27,21,22,31,32,33,34,38,39,29,30,37,28,36/44; counts entry=1000 L22#1=1000/0 fill; speed off
// TypeSystem::LookupContext::ProcessFieldList from typeSysBuild.obj: walks the subrecords of a CodeView field list, and
// of the lists it goes on in, and adds the base classes and the data members to the type.
// The Append functions are the bodies of their own files: the whole-program build sees that they do not read `this`.
#include "pool.h"
#include <utility>

// The parts of <list>, <xhash> and <unordered_map> that a lookup uses, hand-declared like subq_1012f870.cpp: under the
// profile the library's own find, end and operator-> stay calls, and the original has them inlined.
namespace std {
template<class _Kty> struct hash;
template<class _Ty> struct equal_to;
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
    _Mylist _List;              // +0
    _Nodeptr (*_Vec)[2];        // +8: first and last node of each bucket
    _Nodeptr (*_Veclast)[2];
    _Nodeptr (*_Vecend)[2];
    unsigned _Mask;             // +14
    unsigned _Maxidx;           // +18
    __declspec(noinline) iterator lower_bound(const _Kty &_Keyval)
    {   // with its body: the build sees that it does not keep the key's address
        unsigned _H = 0x811c9dc5;
        for (unsigned _I = 0; _I < sizeof(_Keyval); ++_I)
            _H = 0x1000193 * (_H ^ ((const unsigned char *)&_Keyval)[_I]);
        unsigned _Bucket = _H & _Mask;
        if (_Maxidx <= _Bucket)
            _Bucket -= (_Mask >> 1) + 1;
        _Nodeptr _Last = _Vec[_Bucket][0] == _List._Myhead ? _List._Myhead : _Vec[_Bucket][1]->_Next;
        for (_Nodeptr _Where = _Vec[_Bucket][0]; _Where != _Last; _Where = _Where->_Next)
            if (_Where->_Myval.first == _Keyval)
                return iterator(_Where);
        return end();
    }
    __forceinline iterator find(const _Kty &_Keyval) { return lower_bound(_Keyval); }
    __forceinline iterator end() { return iterator(_List._Myhead); }
};
}

struct TypeList;
struct tagRICHTYPE {
    char field_0[0x10];
    TypeList *bases;            // +10
    TypeList *derived;          // +14
    TypeList *fields;           // +18
};
struct TypeList {
    tagRICHTYPE *type;
    TypeList *next;
};
struct lfEasy {
    unsigned short leaf;        // +0
    unsigned short access : 2, property : 3, rest : 11;     // +2
    unsigned index;             // +4
};
char *getmem(unsigned pool, unsigned size);
extern "C" unsigned __cdecl strlen(const char *);
#pragma intrinsic(strlen)

namespace TypeSystem {

class TRReader {
public:
    const char *start;
    const char *end;
    const char *cursor;
    __forceinline int IsAtEndOfFile() { return cursor >= end; }
    void SkipString();
    void SkipPadding();
    unsigned __int64 ReadUnsigned();
    __forceinline const lfEasy *Record() { return (const lfEasy *)cursor; }
};

class TRP {
public:
    virtual const lfEasy *GetTypeRecord(unsigned id, int *size) = 0;
};

typedef std::_Hash<std::_Umap_traits<unsigned, tagRICHTYPE *, std::_Uhash_compare<unsigned, std::hash<unsigned>,
    std::equal_to<unsigned> >, UTCPoolAllocator<37, std::pair<unsigned, tagRICHTYPE *> >, false> > TypeMap;

class LookupContext {
public:
    TypeMap *typeMap;           // +0
    unsigned field_4;
    TRP *trp;                   // +8
private:
    __forceinline tagRICHTYPE *LookUpType(const unsigned &id)
    {
        TypeMap *types = typeMap;
        TypeMap::iterator it = types->find(id);
        return it != types->end() ? it->second : 0;
    }
    __forceinline void AddBaseClass(tagRICHTYPE *type, const unsigned &id);
    void ProcessFieldList(unsigned id, tagRICHTYPE *type);
    void AppendField(tagRICHTYPE *type, tagRICHTYPE *item);
    void AppendBaseType(tagRICHTYPE *type, tagRICHTYPE *base);
    void AppendDerivedType(tagRICHTYPE *type, tagRICHTYPE *item);
};

__declspec(noinline) unsigned __int64 TRReader::ReadUnsigned()
{
    const char *p = cursor;
    unsigned short leaf = *(const unsigned short *)p;
    int value = leaf;
    if (leaf < 0x8000) {
        cursor = p + 2;
        return value;
    }
    switch (leaf) {
    case 0x8000:
        cursor = p + 3;
        return p[2];
    case 0x8001:
        cursor = p + 4;
        return *(const short *)(p + 2);
    case 0x8002:
        cursor = p + 4;
        return (int)*(const unsigned short *)(p + 2);
    case 0x8003:
        cursor = p + 6;
        return *(const int *)(p + 2);
    case 0x8004:
        cursor = p + 6;
        return *(const unsigned *)(p + 2);
    case 0x8009:
        cursor = p + 10;
        return *(const __int64 *)(p + 2);
    case 0x800a:
        cursor = p + 10;
        return *(const unsigned __int64 *)(p + 2);
    default:
        __assume(0);
    }
}

__declspec(noinline) void TRReader::SkipString()
{
    cursor += strlen(cursor) + 1;
}

__declspec(noinline) void TRReader::SkipPadding()
{
    if (!IsAtEndOfFile()) {
        unsigned char leaf = *cursor;
        if (leaf >= 0xf0 && leaf <= 0xff)
            cursor += leaf - 0xf0;
    }
}

__declspec(noinline) int Type1DerivesType2(tagRICHTYPE *t1, tagRICHTYPE *t2, int shallow)
{
    for (TypeList *b = t1->bases; b; b = b->next) {
        if (b->type == t2)
            return 1;
        if (!shallow && Type1DerivesType2(b->type, t2, 0))
            return 1;
    }
    return 0;
}

__declspec(noinline) void LookupContext::AppendField(tagRICHTYPE *type, tagRICHTYPE *item)
{
    TypeList *entry = (TypeList *)getmem(0x22, sizeof(TypeList));
    entry->type = item;
    entry->next = 0;
    TypeList *last = type->fields;
    if (last) {
        while (last->next)
            last = last->next;
        last->next = entry;
    } else {
        type->fields = entry;
    }
}

__declspec(noinline) void LookupContext::AppendBaseType(tagRICHTYPE *type, tagRICHTYPE *item)
{
    TypeList *entry = (TypeList *)getmem(0x22, sizeof(TypeList));
    entry->type = item;
    entry->next = 0;
    TypeList *last = type->bases;
    if (last) {
        while (last->next)
            last = last->next;
        last->next = entry;
    } else {
        type->bases = entry;
    }
}

__declspec(noinline) void LookupContext::AppendDerivedType(tagRICHTYPE *type, tagRICHTYPE *item)
{
    TypeList *entry = (TypeList *)getmem(0x22, sizeof(TypeList));
    entry->type = item;
    entry->next = 0;
    TypeList *last = type->derived;
    if (last) {
        while (last->next)
            last = last->next;
        last->next = entry;
    } else {
        type->derived = entry;
    }
}

__forceinline void LookupContext::AddBaseClass(tagRICHTYPE *type, const unsigned &id)
{
    tagRICHTYPE *base = LookUpType(id);
    if (!Type1DerivesType2(base, type, 1) && !Type1DerivesType2(type, base, 1)) {
        AppendBaseType(type, base);
        AppendDerivedType(base, type);
    }
}

void LookupContext::ProcessFieldList(unsigned id, tagRICHTYPE *type)
{
    if (!id)
        return;
    int size;
    TRReader reader;
    reader.start = (const char *)trp->GetTypeRecord(id, &size);
    reader.end = reader.start + size;
    reader.cursor = reader.start + 2;
    while (!reader.IsAtEndOfFile()) {
        int leaf = reader.Record()->leaf;
        if (leaf <= 0x150d) {
            if (leaf != 0x150d) {
                if (leaf != 0x1400) {
                    if (leaf <= 0x1402) { // virtual base class, direct (0x1401) or not
                        unsigned base = reader.Record()->index;
                        if (reader.Record()->leaf == 0x1401)
                            AddBaseClass(type, base);
                        reader.cursor += 12;
                        reader.ReadUnsigned();
                        reader.ReadUnsigned();
                    } else {
                        if (leaf == 0x1404) // index into the next field list
                            ProcessFieldList(reader.Record()->index, type);
                        reader.cursor += 8; // nothing more in 0x1409, vfunctable
                    }
                } else { // base class
                    unsigned base = reader.Record()->index;
                    AddBaseClass(type, base);
                    reader.cursor += 8;
                    reader.ReadUnsigned();
                }
            } else { // data member
                const lfEasy *record = reader.Record();
                reader.cursor += 8;
                reader.ReadUnsigned();
                reader.SkipString();
                unsigned member = record->index;
                if (member >= 0x1000) {
                    int memberSize;
                    if (trp->GetTypeRecord(member, &memberSize)->leaf != 0x1205) // no bit fields
                        AppendField(type, LookUpType(member));
                }
            }
        } else { // records that end in a name
            switch (leaf) {
            case 0x150e: // static member
                reader.cursor += 8;
                reader.SkipString();
                break;
            case 0x150f: // method
                reader.cursor += 8;
                reader.SkipString();
                break;
            case 0x1510: // nested type
                reader.cursor += 8;
                reader.SkipString();
                break;
            default: { // one method
                const lfEasy *record = reader.Record();
                const char *name = reader.cursor + 8;
                reader.cursor = name;
                if (record->property == 6 || record->property == 4) // introducing virtual: a table offset
                    reader.cursor = name + 4;
                reader.SkipString();
                break;
            }
            }
        }
        reader.SkipPadding();
    }
}

} // namespace TypeSystem
