// build: ltcg /Ob1
// Clears field_24 on every aggregate type in TypeSystem::typeTable.

struct tagRICHTYPE {
    unsigned id;
    unsigned kind : 8;
    unsigned : 24;
    char field_8[0x1c];
    int field_24; // 0x24
};

class ValidateNoWorkerWrite {};

template <int Pool, class T> class UTCPoolAllocator {
public:
    typedef T value_type;
};

// The library's vector, with only what is used here; as in types.cpp its iterator comparison stays a call.
namespace std {
template <class T> struct _Simple_types { typedef T value_type; };
template <class Tr> class _Vector_val : public Tr {};
template <class Myval> class _Vector_const_iterator {
    typename Myval::value_type *_Myptr;
public:
    bool operator!=(const _Vector_const_iterator &) const; // external, as in the original
};
template <class T, class A> class vector {
    T *_Myfirst, *_Mylast, *_Myend;
public:
    typedef _Vector_const_iterator<_Vector_val<_Simple_types<T> > > const_iterator;
    __forceinline const_iterator end() const { const_iterator it; *(T **)&it = _Mylast; return it; }
};
}

template <class T, class V> class AccessControlled {
    T ptr;
public:
    T operator->() const { return ptr; }
    operator T() const { return ptr; }
};

namespace TypeSystem {
typedef std::vector<tagRICHTYPE *, UTCPoolAllocator<34, tagRICHTYPE *> > TypeTable;
extern AccessControlled<TypeTable *, ValidateNoWorkerWrite> typeTable;

typedef tagRICHTYPE **TypeCursor;
static __forceinline TypeCursor FirstOf(TypeTable *table) { return *(TypeCursor *)table; }
static __forceinline TypeTable::const_iterator At(TypeCursor p)
{
    TypeTable::const_iterator it;
    *(TypeCursor *)&it = p;
    return it;
}

// Matched in types.cpp. Its body is here because the caller below relies on ecx surviving the call.
__declspec(noinline) int IsAggregateType(tagRICHTYPE *type)
{
    unsigned kind = *(volatile unsigned *)((char *)type + 4) & 0xff;
    return kind == 4 || kind == 3 || kind == 9;
}

// @ 0x1018e380 forced 0,4,1,3,2,5; corder _end$ < _it$
void ClearAggregateTypeExtensions()
{
    TypeTable *table = typeTable;
    for (TypeCursor p = FirstOf(table);; ++p) {
        TypeTable::const_iterator end = table->end(), it = At(p);
        if (!(it != end))
            break;
        tagRICHTYPE *type = *p;
        if (IsAggregateType(type)) {
            type->field_24 = 0;
            table = typeTable; // read again after the store, which could have changed it
        }
    }
}
} // namespace TypeSystem
