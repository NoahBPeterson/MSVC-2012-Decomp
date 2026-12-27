// build: /O2
// The compiler's type-system interface.
#include "fleet/tuple_s084.h"
#include "type_builder.h"

struct tagBV;
struct tagRICHTYPE;
namespace TypeSystem { struct Vftable; }
struct TypeName {
    int field_0;
    char *name;
};
#pragma pack(push, 1)
struct FunctionTypeInfo {
    unsigned char field_0;
    tagRICHTYPE *memberOf;
};
#pragma pack(pop)
struct tagRICHTYPE {
    unsigned id;
    unsigned kind : 8;
    unsigned : 24;
    TypeName *name;
    int field_c;
    union {
        tagRICHTYPE *underlying;
        FunctionTypeInfo *function;
    };
    tagRICHTYPE *unqualified;
    int field_18[2];
    TypeSystem::Vftable *vftables;
};
struct _iobuf;
class ValidateNoWorkerWrite {};

unsigned char SbvTestBit(tagBV *, unsigned long);
unsigned char SbvOrWithChange(tagBV *, tagBV *);
extern unsigned char __fastcall SbvTestAndSetBit(tagBV *, unsigned long);

template <int Pool, class T> class UTCPoolAllocator {
public:
    typedef T value_type;
};

namespace std {
template <class T> struct _Simple_types { typedef T value_type; };
template <class Tr> class _Vector_val : public Tr {
public:
    typename Tr::value_type *_Myfirst, *_Mylast, *_Myend;
};
template <class Myval> class _Vector_const_iterator {
    typename Myval::value_type *_Myptr;
public:
    bool operator!=(const _Vector_const_iterator &) const;   // external, as in the original
    __forceinline typename Myval::value_type operator*() const { return *_Myptr; }
    __forceinline _Vector_const_iterator &operator++() { ++_Myptr; return *this; }
};
template <class T, class A> class vector {
    T *_Myfirst, *_Mylast, *_Myend;
public:
    typedef _Vector_const_iterator<_Vector_val<_Simple_types<T> > > const_iterator;
    unsigned size() const { return _Mylast - _Myfirst; }
    T operator[](unsigned index) const { return _Myfirst[index]; }
    __forceinline const_iterator begin() const { const_iterator it; *(T **)&it = _Myfirst; return it; }
    __forceinline const_iterator end() const { const_iterator it; *(T **)&it = _Mylast; return it; }
};
}

typedef std::vector<tagRICHTYPE *, UTCPoolAllocator<0x22, tagRICHTYPE *> > TypeTable;

template <class T, class V> class AccessControlled {
    T ptr;
public:
    T operator->() const { return ptr; }
    operator T() const { return ptr; }
};

namespace TypeSystem {
    struct Vftable {
        char field_0[0x14];
        unsigned long offset;
        Vftable *next;
    };
    extern AccessControlled<Builder *, ValidateNoWorkerWrite> builder;
    extern AccessControlled<int, ValidateNoWorkerWrite> fTypesAreClosedByDefault;
    extern AccessControlled<tagBV *, ValidateNoWorkerWrite> closenessExceptions;
    extern AccessControlled<tagBV *, ValidateNoWorkerWrite> conflictingTypeIDs;
    extern AccessControlled<TypeTable *, ValidateNoWorkerWrite> typeTable;
    unsigned char __fastcall AnnotateIfTypeIsKnownOpen(unsigned);
    void __fastcall DumpNamesOfAggregateTypes(struct _iobuf *);
    tagRICHTYPE *__fastcall GetTypeWithVftables(const char *);
}
int fprintf(struct _iobuf *, const char *, ...);

namespace TypeSystem {


// @ 0x10134390 forced 0,3,1,5,2,4; speed off
Vftable *__fastcall VftableAtOffset(tagRICHTYPE *type, unsigned long offset)
{
    for (Vftable *table = type->vftables; table; table = table->next) {
        if (offset == table->offset)
            return table;
    }
    return 0;
}

}
