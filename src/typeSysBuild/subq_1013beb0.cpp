// build: ltcg /GS /Zc:wchar_t-
// TypeSystem::Builder::GetPdb (typeSysBuild.obj): the type records of a PDB file, opened once for each full path.
// The library's list and hash table are declared by hand, with what the original inlines and nothing else: a c2force
// `counts` line keeps c2 from inlining anything but __forceinline functions.
#include "pool.h"
#include <stdlib.h>
#include <string.h>
#include <intrin.h>

struct tagMOD;
namespace TypeSystem { class PdbTRP; }

namespace std {
template <> struct pair<unsigned short *const, TypeSystem::PdbTRP *> {
    __forceinline pair(unsigned short *a, TypeSystem::PdbTRP *b) : first(a), second(b) {}
    unsigned short *const first;
    TypeSystem::PdbTRP *second;
};
template <class T> struct _List_node {
    _List_node *_Next, *_Prev;
    T _Myval;
};
template <class T> struct _List_simple_types {
    typedef _List_node<T> *_Nodeptr;
    typedef T value_type;
};
template <class Types> class _List_val {
public:
    typedef typename Types::_Nodeptr _Nodeptr;
    typedef typename Types::value_type value_type;
};
template <class List> class _List_const_iterator {
public:
    __forceinline _List_const_iterator(typename List::_Nodeptr p) : _Ptr(p) {}
    __declspec(noinline) bool operator!=(const _List_const_iterator &other) const { return _Ptr != other._Ptr; }
    typename List::_Nodeptr _Ptr;
};
template <class List> class _List_iterator : public _List_const_iterator<List> {
public:
    __forceinline _List_iterator(typename List::_Nodeptr p) : _List_const_iterator<List>(p) {}
    __forceinline typename List::value_type *operator->() const { return &_Ptr->_Myval; }
    __forceinline _List_iterator &operator++() { _Ptr = _Ptr->_Next; return *this; }
};
template <class T> struct hash;
template <class T> struct equal_to;
template <class K, class H, class E> class _Uhash_compare;
template <class K, class T, class C, class A, bool M> class _Umap_traits {
public:
    typedef pair<K const, T> value_type;
};
template <class Traits> class _Hash {
public:
    typedef typename Traits::value_type value_type;
    typedef _List_iterator<_List_val<_List_simple_types<value_type> > > iterator;
    __forceinline iterator begin() { return iterator(_Myhead->_Next); }
    __forceinline iterator end() { return iterator(_Myhead); }
    __declspec(noinline) pair<iterator, bool> insert(value_type &&value)
    {
        _List_node<value_type> *node = (_List_node<value_type> *)getmem(37, sizeof(_List_node<value_type>));
        new (&node->_Myval) value_type(value.first, value.second);
        node->_Next = _Myhead;
        _Myhead->_Prev = node;
        return pair<iterator, bool>(iterator(node), true);
    }
    _List_node<value_type> *_Myhead;
};
template <class K, class T, class H, class E, class A> class unordered_map
    : public _Hash<_Umap_traits<K, T, _Uhash_compare<K, H, E>, A, false> > {
public:
    __forceinline explicit unordered_map(int buckets) { _Myhead = (_List_node<value_type> *)getmem(37, buckets); }
};
}

struct _GUID {
    unsigned long Data1;
    unsigned short Data2, Data3;
    unsigned char Data4[8];
};

extern "C" bool operator!=(const _GUID &, const _GUID &);
class PDB {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual unsigned QueryAge() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15() = 0;
    virtual void slot16() = 0;
    virtual void slot17() = 0;
    virtual void slot18() = 0;
    virtual void slot19() = 0;
    virtual void slot20() = 0;
    virtual int QuerySignature2(_GUID *) = 0;
};

namespace TypeSystem {
class TRP;
class PdbTRP {
    char field_0[0x14];
    PDB *pdb;
public:
    static PdbTRP *TryOpen(unsigned short *, _GUID, unsigned);
    int Validate(_GUID, unsigned);
};
typedef std::unordered_map<unsigned short *, PdbTRP *, std::hash<unsigned short *>, std::equal_to<unsigned short *>,
                           UTCPoolAllocator<37, std::pair<unsigned short *, PdbTRP *> > > PdbTable;

class Builder {
public:
    int field_0;        // 0x0
    int field_4;        // 0x4
    PdbTable *pdbs;     // 0x8
    TRP *GetPdb(tagMOD *, unsigned short *, _GUID, unsigned, int);
};
} // namespace TypeSystem

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    __forceinline T Get() const { __assume(this != 0); return value; }
    T value;
};
struct tagFILENAMEMAP;
extern AccessControlled<tagFILENAMEMAP *, ValidateNoWorkerWrite> PdbMap;
struct tagPDBFILELIST {
    tagPDBFILELIST *next;
    unsigned short *name;
};
class rwlock;
extern rwlock *global_symtab_lock;
template <class T, rwlock *&Lock> class LockedAccess {
public:
    __forceinline T Get() const { __assume(this != 0); return value; }
    T value;
};
extern LockedAccess<tagPDBFILELIST *, global_symtab_lock> PdbList;

template <int Pool, class T, class A> __declspec(noinline) T *Allocate(A &&argument)
{
    void *storage = getmem(Pool, sizeof(T));
    return storage ? new (storage) T(argument) : 0;
}

char *getmem(unsigned pool, unsigned size);
unsigned short *sub_1013db70(tagFILENAMEMAP *map, unsigned short *name);     // the mapped name, or the name itself
void *p2malloc(unsigned size);
unsigned short *p2wcsdup(const unsigned short *s);
void WpaNotifyPdbToLinker(tagPDBFILELIST *entry);
#pragma intrinsic(wcscmp, wcslen)

// Finished in pdb_validate.cpp. Its body is here because c2 then orders the arguments of the call as the original does.
__declspec(noinline) int TypeSystem::PdbTRP::Validate(_GUID signature, unsigned age)
{
    _GUID actual;
    if (!pdb->QuerySignature2(&actual))
        return 0;
    _GUID expected = signature;
    if (expected != actual)
        return 0;
    return pdb->QueryAge() >= age;
}

// @ 0x1013beb0 forced 0,14,1,2,12,15,16,17,19,11,13,3,4,5,6,7,8,9,10~,21,18/20; counts entry=1000 fill; speed off; frame align pad
TypeSystem::TRP *TypeSystem::Builder::GetPdb(tagMOD *mod, unsigned short *name, _GUID guid, unsigned age, int flags)
{
    unsigned short path[0x104];
    _GUID signature = guid;
    unsigned short *mapped = sub_1013db70(PdbMap.Get(), name);
    _wfullpath(path, mapped, 0x104);
    if (pdbs == 0)
        pdbs = Allocate<37, PdbTable>(0x11);
    PdbTRP *trp;
    for (PdbTable::iterator it = pdbs->begin(); it != pdbs->end(); ++it) {
        if (wcscmp(it->first, path) == 0) {
            trp = it->second;
            if (!trp->Validate(signature, age)) {
                _ReadWriteBarrier();        // keeps the branch: without it c2 selects 0 or trp with neg/sbb/and
                trp = 0;
            }
            return (TRP *)trp;
        }
    }
    trp = PdbTRP::TryOpen(path, signature, age);
    if (trp) {
        unsigned size = (wcslen(path) + 1) * 2;
        unsigned short *copy = (unsigned short *)getmem(37, size);
        memcpy(copy, path, size);
        pdbs->insert(PdbTable::value_type(copy, trp));
        tagPDBFILELIST *entry = (tagPDBFILELIST *)p2malloc(sizeof(tagPDBFILELIST));
        entry->name = p2wcsdup(path);
        entry->next = 0;
        WpaNotifyPdbToLinker(entry);
        if (PdbList.Get())
            entry->next = PdbList.Get();
        PdbList.value = entry;
    }
    return (TRP *)trp;
}
