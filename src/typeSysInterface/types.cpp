// build: ltcg /Ob1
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
extern char g_1002ab9c[];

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
extern "C" int __cdecl strcmp(const char *, const char *);
#pragma intrinsic(strcmp)
extern "C" __declspec(dllimport) int __cdecl fprintf(struct _iobuf *, const char *, ...);

namespace TypeSystem {

// @ 0x10053890 exact
tagRICHTYPE *GetTypeWithId(unsigned id)
{
    TypeTable *table = typeTable;
    if (table && id && --id < table->size()) {
        tagRICHTYPE *type = (*table)[id];
        __assume(type != 0);                        // invented: gives the size the original's register
        return type;
    }
    return 0;
}

// Kept a call, as in the original, whose callers rely on ecx surviving it.
// @ 0x10133250 exact
__declspec(noinline) char *GetTypeName(tagRICHTYPE *type)
{
    TypeName *name = type->name;
    // Return the null pointer already in the result register.
    if (!name)
        return (char *)name;
    return name->name;
}

// @ 0x10133260 forced 0,1,3,4,2
int TypeIsConflicting(tagRICHTYPE *type)
{
    return conflictingTypeIDs && SbvTestBit(conflictingTypeIDs, type->id);
}

// @ 0x101354c0 exact
int DoTypeOptimizations()
{
    if (builder && builder->field_0)
        return 1;
    return 0;
}

// @ 0x1013b1e0 forced 0,2,3,1; frame align pad
unsigned char AnnotateDetectedOpenTypes(tagBV *types)
{
    if (!fTypesAreClosedByDefault)
        return 0;
    return SbvOrWithChange(closenessExceptions, types);
}

// @ 0x1018e510 exact
int IsAggregateType(tagRICHTYPE *type)
{
    // The original loads the whole word at +4 and masks it; a volatile
    // read keeps the compiler from narrowing that to a byte load.
    unsigned kind = *(volatile unsigned *)((char *)type + 4) & 0xff;
    return kind == 4 || kind == 3 || kind == 9;
}

static __forceinline tagRICHTYPE *SkipModifiers(tagRICHTYPE *type)
{
    while (type->kind == 5)
        type = type->unqualified;
    return type;
}

// @ 0x10190700 forced 0,4,5,1,3,2
int IsScalarType(tagRICHTYPE *type)
{
    if (type->kind == 7)
        return IsScalarType(SkipModifiers(type->underlying));
    return type->kind == 1;
}

// @ 0x100fcdd0 exact
tagRICHTYPE *EnclosingAggregateTypeOfFunction(tagRICHTYPE *type)
{
    tagRICHTYPE *owner = type->function->memberOf;
    if (!owner || !owner->underlying)
        return 0;
    return SkipModifiers(owner->underlying);
}

// @ 0x101ac3b0 forced 0,2,3,1
unsigned char TypeHasVftable(tagRICHTYPE *type)
{
    if (type->kind == 9)
        return 0;
    return type->vftables != 0;
}

}

// @ 0x101e70f0 forced 0,2,3,1; frame align pad
unsigned char __fastcall TypeSystem::AnnotateIfTypeIsKnownOpen(unsigned id)
{
    if (!fTypesAreClosedByDefault)
        return 0;
    return SbvTestAndSetBit(closenessExceptions, id);
}

typedef tagRICHTYPE **TypeCursor;
static __forceinline TypeCursor FirstOf(TypeTable *table) { return *(TypeCursor *)table; }
static __forceinline TypeTable::const_iterator At(TypeCursor p)
{
    TypeTable::const_iterator it;
    *(TypeCursor *)&it = p;
    return it;
}
static __forceinline int IsAggregate(tagRICHTYPE *t) { return t->kind == 3 || t->kind == 4; }

// @ 0x101e7110 forced 0,5,1,2,3,4,6; corder _end$ < _it$
void __fastcall TypeSystem::DumpNamesOfAggregateTypes(struct _iobuf *file)
{
    TypeTable *table = typeTable;
    for (TypeCursor p = FirstOf(table);; ++p) {
        TypeTable::const_iterator end = table->end(), it = At(p);
        if (!(it != end))
            break;
        tagRICHTYPE *t = *p;
        if (IsAggregate(t)) {
            fprintf(file, g_1002ab9c, t->id, GetTypeName(t));
            table = typeTable;  // the original reads the table again after the one call that could have changed it
        }
    }
}

// @ 0x101e7180 forced 0,13,1,2,3,4,5,6,7,8,9,10,11,12,15,14,16,17; prio t77 first
tagRICHTYPE *__fastcall TypeSystem::GetTypeWithVftables(const char *name)
{
    TypeTable *table = typeTable;
    TypeCursor p = FirstOf(table);
    TypeTable::const_iterator end = table->end();
    for (; At(p) != end; ++p) {
        tagRICHTYPE *t = *p;
        if (IsAggregate(t) && t->vftables) {
            const char *typeName = GetTypeName(t);
            if (strcmp(name, typeName) == 0)
                return t;
        }
    }
    return 0;
}
