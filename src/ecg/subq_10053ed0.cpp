// GetLiveAndDeadCallTargetSet from ecg.obj: adds the virtual call targets of one symbol to the
// live and dead sets and records the calls that can reach them.
// build: ltcg /Ob1 /EHs-c-
#include "pool.h"

struct tagBV;
struct tagCALLGRAPHNODE;
struct tagRICHTYPE;
struct tagSYMBOL;
struct VirtualCall;
struct tagSBV;
struct tagSBVNEXTPOS { unsigned state[3]; };

struct tagBV {
    union { tagSBV *head; tagBV *nextFree; };
    signed char pool;                   // 0x04
};

struct tagSYMBOL {
    char field_0[0x28];
    unsigned long field_28;             // 0x28
    char field_2c[0x20];
    unsigned field_4c_0 : 1;       // 0x4c
    unsigned field_4c_1 : 2;
    unsigned field_4c_3 : 1;
};

namespace std { template <class T, class A> class vector; }

namespace TypeSystem {
struct Vftable;
struct VftableSlot { tagSYMBOL *sym; VftableSlot *next; };
Vftable *VftableAtOffset(tagRICHTYPE *, unsigned long);
void OverriddenOrInheritSet(Vftable *, unsigned long, tagSYMBOL *, tagBV *,
    std::vector<Vftable *, UTCPoolAllocator<8, Vftable *> > *, tagBV *);
}

enum tagMEMPOOL { GraphPool = 8 };
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvFreeList(tagBV *);
void SbvFree(tagBV *);
void SbvSetBit(tagBV *, unsigned long);
unsigned char SbvTestAndSetBit(tagBV *, unsigned long);
unsigned char SbvAnyCommon(tagBV *, tagBV *);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
void AddVirtualCallForClass(unsigned int, tagCALLGRAPHNODE *, tagSYMBOL *, unsigned int, VirtualCall *&);

namespace std {

template <class T> struct _Simple_types { typedef T value_type; };
template <class T> class _String_val { public: typedef T value_type; };
template <class _Myval> class _String_const_iterator {
public:
    bool operator!=(const _String_const_iterator &) const;
protected:
    void *_Ptr;
};
template <class _Myval>
bool _String_const_iterator<_Myval>::operator!=(const _String_const_iterator &_Right) const
{   // the original link kept one body for the vector and the string iterators
    return (_Ptr != _Right._Ptr);
}

template <class T, class A> class vector;

template <class _Vec> class _Vector_iterator
    : public _String_const_iterator<_String_val<_Simple_types<char> > > {
public:
    typedef typename _Vec::value_type value_type;
    typedef value_type *pointer;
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
    T *_Myfirst, *_Mylast, *_Myend;
};

typedef vector<TypeSystem::Vftable *, UTCPoolAllocator<8, TypeSystem::Vftable *> > VftableVector;

}

namespace TypeSystem {
struct Vftable {

    unsigned field_0;
    void *slots;
    VftableSlot *GetSlot(unsigned long);
};
}

// @ 0x10053ed0 forced 0,15,16,1,2,17,18,19,20,3,4,5,6,7,8,9,13,14,21,22,23,24,10,11,12; counts entry=1000 fill; speed off
void __fastcall GetLiveAndDeadCallTargetSet(std::VftableVector &tables,
    tagBV *liveIn, tagBV *deadOut, tagSYMBOL *symbol, tagRICHTYPE *type,
    unsigned long offset, unsigned long slot, tagCALLGRAPHNODE *node, unsigned int site,
    VirtualCall *&vcalls)
{
    tagBV *live = BvAllocPbv(GraphPool);
    live->pool = (signed char)GraphPool;
    tagBV *dead = BvAllocPbv(GraphPool);
    dead->pool = (signed char)GraphPool;
    tagSBVNEXTPOS pos;

    if (!(symbol->field_4c_3) || !(symbol->field_4c_0)) {
        TypeSystem::Vftable *table = TypeSystem::VftableAtOffset(type, offset);
        TypeSystem::OverriddenOrInheritSet(table, slot, symbol, 0, 0, live);
        if (SbvAnyCommon(liveIn, live))
            SbvSetBit(deadOut, symbol->field_28);
        else
            for (unsigned long i = SbvNextEx(live, &pos); i != -1; i = SbvNextEx(0, &pos))
                AddVirtualCallForClass(i, node, symbol, site, vcalls);
        SbvSetBit(dead, symbol->field_28);
    }

    for (std::VftableVector::iterator it = tables.begin(); it != tables.end(); ++it) {
        TypeSystem::Vftable *table = *it;
        TypeSystem::VftableSlot *s = table->GetSlot(slot);
        do {
            tagSYMBOL *sym = s->sym;
            if ((sym->field_4c_3) && (sym->field_4c_0))
                continue;
            if (SbvTestAndSetBit(dead, sym->field_28))
                continue;
            SbvFreeList(live);
            TypeSystem::OverriddenOrInheritSet(table, slot, sym, 0, 0, live);
            if (SbvAnyCommon(liveIn, live))
                SbvSetBit(deadOut, sym->field_28);
            else
                for (unsigned long i = SbvNextEx(live, &pos); i != -1; i = SbvNextEx(0, &pos))
                    AddVirtualCallForClass(i, node, sym, site, vcalls);
        } while ((s = s->next) != 0);
    }

    SbvFree(live);
    SbvFree(dead);
}
