// @ 0x10053490 forced 0,3,4,13,14,15,12,1,2~,5,9,6,7,10,16,30,31,28,29,11,8,18,19,20,22,23,24,17,27,21,26,25; counts entry=1000 bi@1.0=0:0:0 bi@33.0=0:0:0 bi@73.0=0:0:0 fill; speed off; frame align pad; reg _m$1 esi; reg _slots$1 eax
// ECGSynthesizeTypeForVirtualFunction from ecg.obj: finds the vftable slot that
// a virtual member function occupies in its class type's virtual function list
// and caches a synthesized pointer-to-member type (kind 7) on the symbol.
#include "pool.h"

struct tagSYMBOL;
struct tagRICHTYPE;

template<int Pool, class T> class UTCPoolAllocator;

struct VFEntry {
    tagSYMBOL *symbol;              // 0
    VFEntry *next;                  // 4
};
struct PtrVector {
    void **first;                   // 0
    void **last;                    // 4
};
struct VFNode {
    char field_0[4];
    PtrVector *entries;             // 4
    char field_8[8];
    PtrVector *slots;               // 0x10
    char field_14[4];
    VFNode *next;                   // 0x18
};
struct tagSYMBOL {
    char field_0[0x28];
    unsigned long id;               // 0x28
    char field_2c[4];
    tagRICHTYPE *type;              // 0x30
};
struct tagRICHTYPE {
    unsigned id;                    // 0
    unsigned char kind;             // 4
    char field_5[0xb];
    tagRICHTYPE *classType;         // 0x10
    char field_14[0xc];
    VFNode *vfList;                 // 0x20
    char field_24[0xc];
};

namespace TypeSystem {
struct VftableSlot { tagSYMBOL *sym; VftableSlot *next; };
struct Vftable { unsigned field_0; void *slots; VftableSlot *GetSlot(unsigned long); };
}

namespace std {

template <class T> struct _Simple_types { typedef T value_type; };
template <class T> class _String_val { public: typedef T value_type; };
template <class _Myval> class _String_const_iterator {
public:
    __declspec(noinline) bool operator==(const _String_const_iterator &_Right) const { return _Ptr == _Right._Ptr; }
    __forceinline bool operator!=(const _String_const_iterator &_Right) const { return !(*this == _Right); }
protected:
    void *_Ptr;
};

template <class T, class A> class vector;

template <class _Vec> class _Vector_iterator
    : public _String_const_iterator<_String_val<_Simple_types<char> > > {
public:
    typedef typename _Vec::value_type value_type;
    typedef value_type *pointer;
    __forceinline _Vector_iterator() { }
    __forceinline _Vector_iterator(pointer _Parg) { _Ptr = _Parg; }
    __forceinline value_type &operator*() const { return *(pointer)_Ptr; }
    __forceinline _Vector_iterator &operator++() { _Ptr = (pointer)_Ptr + 1; return (*this); }
};

template <class T, class A> class vector {
public:
    typedef T value_type;
    typedef _Vector_iterator<vector<T, A> > iterator;
    __forceinline iterator begin() { return (iterator(_Myfirst)); }
    __forceinline iterator end() { return (iterator(_Mylast)); }
    // Only the call is compared. The body lets the compiler see that it does not keep the address it gets.
    __declspec(noinline) void push_back(const T &_Val) {
        *_Mylast++ = _Val;
        const_cast<T &>(_Val) = _Mylast[-1];    // as far as the caller knows, _Val may have changed
    }
    T *_Myfirst, *_Mylast, *_Myend;
};

}

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

namespace TypeSystem {
typedef std::vector<Vftable *, UTCPoolAllocator<0x22, Vftable *> > VftableVector;
typedef std::vector<tagRICHTYPE *, UTCPoolAllocator<0x22, tagRICHTYPE *> > TypeTable;
extern AccessControlled<TypeTable *, ValidateNoWorkerWrite> typeTable;
}

char *getmem(unsigned, unsigned);

struct ModNode {
    unsigned field_0;               // 0
    tagRICHTYPE *classPointer;      // 4: of an entry whose field_0 is 0
    ModNode *next;                  // 8
};
#pragma pack(push, 1)
struct ModList {
    char field_0[9];
    ModNode *list;                  // 9
};
#pragma pack(pop)

static __forceinline bool FindFunction(VFNode *node, tagSYMBOL *function, int &index)
{
    PtrVector *entries = node->entries;
    int count = (int)(entries->last - entries->first);
    for (index = 0; index < count; ++index) {
        VFEntry *e = (VFEntry *)entries->first[index];
        do {
            if (e->symbol == function)
                return true;
            e = e->next;
        } while (e);
    }
    return false;
}

static __forceinline unsigned LastTypeId()
{
    return TypeSystem::typeTable.value->_Mylast - TypeSystem::typeTable.value->_Myfirst;
}

void __fastcall ECGSynthesizeTypeForVirtualFunction(tagSYMBOL *function, tagRICHTYPE *type)
{
    int index = -1;
    VFNode *node;
    for (node = type->vfList; node; node = node->next) {
        if (FindFunction(node, function, index))
            break;
    }

    TypeSystem::VftableVector *slots = (TypeSystem::VftableVector *)node->slots;
    if (!slots)
        return;

    tagSYMBOL *source = 0;
    TypeSystem::VftableVector::iterator it = slots->begin();
    TypeSystem::VftableVector::iterator end = slots->end();
    while (it != end) {
        TypeSystem::VftableSlot *slot = (*it)->GetSlot(index);
        if (slot) {
            for (TypeSystem::VftableSlot *s = slot; s; s = s->next) {
                if (s->sym->type) {
                    source = s->sym;
                    break;
                }
            }
            if (source)
                break;
        }
        ++it;
    }
    if (!source)
        return;

    tagRICHTYPE *base = source->type;
    tagRICHTYPE *newType = (tagRICHTYPE *)getmem(0x22, 0x30);
    TypeSystem::typeTable.value->push_back(newType);
    *newType = *base;
    newType->id = LastTypeId();

    ModNode *prev = 0;
    for (ModNode *m = ((ModList *)base->classType)->list; m; m = m->next) {
        ModNode *copy = (ModNode *)getmem(0x22, 0xc);
        *copy = *m;
        if (!copy->field_0) {
            tagRICHTYPE *pointer = (tagRICHTYPE *)getmem(0x22, 0x30);
            TypeSystem::typeTable.value->push_back(pointer);
            pointer->id = LastTypeId();
            pointer->kind = 7;
            pointer->classType = type;
            copy->classPointer = pointer;
        }
        if (prev)
            prev->next = copy;
        else
            ((ModList *)newType->classType)->list = copy;
        prev = copy;
    }

    function->type = newType;
}
