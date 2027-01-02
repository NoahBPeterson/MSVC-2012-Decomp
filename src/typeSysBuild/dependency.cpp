// The type-information dependency visitor: it puts a type index on the transitive-closure work list.
#include "tuple.h"
#include "leaves.h"

#pragma pack(push, 1)
struct lfClass { char field_0[6]; unsigned long field_6; unsigned long field_a; unsigned long field_e; };
struct lfMFunc { char field_0[2]; unsigned long field_2; char field_6[4]; unsigned long field_a; char field_e[4]; unsigned long field_12; };
struct lfArgList { char field_0[2]; unsigned long count; unsigned long items[1]; };
struct SYMTYPE { char field_0[2]; unsigned short kind; unsigned long field_4; unsigned long field_8; };
struct lfPointer { char field_0[2]; unsigned long field_2; unsigned long field_6; SYMTYPE sym; };
#pragma pack(pop)

namespace TypeSystem {

class TransitiveClosure {
    template<typename T, typename V> friend void WalkDependenciesOfEnumRecord(T*, V&);
    template<typename T, typename V> friend void WalkDependenciesOfArrayRecord(T*, V&);
    template<typename T, typename V> friend void WalkDependenciesOfVirtualBaseClassLeaf(T*, V&);
    template<typename T, typename V> friend void WalkDependenciesOfProcedureRecord(T*, V&);
    void AddToWorkList(unsigned);
    template<typename T, typename V> friend void WalkDependenciesOfClassRecord(T*, V&);
    template<typename T, typename V> friend void WalkDependenciesOfMemberFunctionRecord(T*, V&);
    template<typename T, typename V> friend void WalkDependenciesOfFunctionArgumentList(T*, V&);
    template<typename T, typename V> friend void WalkDependenciesOfBaseSymbol(T*, V&);
    template<typename T, typename V> friend void WalkDependenciesOfPointerRecord(T*, V&);
};

class TIDependencyVisitor { public: void* field_0; TransitiveClosure* field_4; };

// @ 0x101a5720 forced 0,1,3/2; frame align pad
template<typename T, typename V>
void WalkDependenciesOfEnumRecord(T *p, V &v)
{
    if (p->leaf == 0x1507 && !p->underlyingType)
        p->underlyingType = 0x74; // T_INT4
    v.field_4->AddToWorkList(p->underlyingType);
}
template void WalkDependenciesOfEnumRecord(lfEnum *, TIDependencyVisitor &);

// @ 0x101302c0 forced frame align pad
template<typename T, typename V>
void WalkDependenciesOfArrayRecord(T *p, V &v)
{
    v.field_4->AddToWorkList(p->elementType);
}
template void WalkDependenciesOfArrayRecord(const lfArray *, TIDependencyVisitor &);

// @ 0x101acac0 forced frame align pad
template<typename T, typename V>
void WalkDependenciesOfVirtualBaseClassLeaf(T *p, V &v)
{
    v.field_4->AddToWorkList(p->baseType);
}
template void WalkDependenciesOfVirtualBaseClassLeaf(const lfVBClass *, TIDependencyVisitor &);

// @ 0x101308c0 forced frame align pad
template<typename T, typename V>
void WalkDependenciesOfProcedureRecord(T *p, V &v)
{
    v.field_4->AddToWorkList(p->returnType);
    v.field_4->AddToWorkList(p->argumentList);
}
template void WalkDependenciesOfProcedureRecord(const lfProc *, TIDependencyVisitor &);

// @ 0x101e6bf0 forced frame align pad
template<typename T, typename V>
void WalkDependenciesOfClassRecord(T* p, V& v)
{
    v.field_4->AddToWorkList(p->field_6);
}
template void WalkDependenciesOfClassRecord<lfClass const, TIDependencyVisitor>(lfClass const*, TIDependencyVisitor&);

// @ 0x101e6cb0 forced frame align pad
template<typename T, typename V>
void WalkDependenciesOfMemberFunctionRecord(T* p, V& v)
{
    v.field_4->AddToWorkList(p->field_a);
    v.field_4->AddToWorkList(p->field_2);
    v.field_4->AddToWorkList(p->field_12);
}
template void WalkDependenciesOfMemberFunctionRecord<lfMFunc const, TIDependencyVisitor>(lfMFunc const*, TIDependencyVisitor&);

// @ 0x101e6c30 forced frame align pad
template<typename T, typename V>
void WalkDependenciesOfFunctionArgumentList(T* p, V& v)
{
    for (unsigned long i = 0; i < p->count; ++i)
        v.field_4->AddToWorkList(p->items[i]);
}
template void WalkDependenciesOfFunctionArgumentList<lfArgList const, TIDependencyVisitor>(lfArgList const*, TIDependencyVisitor&);

// @ 0x101e6bb0 forced 0,2,1,3; frame align pad
template<typename T, typename V>
void WalkDependenciesOfBaseSymbol(T* p, V& v)
{
    if (p->kind == 0x110b)
        v.field_4->AddToWorkList(p->field_8);
    else
        v.field_4->AddToWorkList(p->field_4);
}
template void WalkDependenciesOfBaseSymbol<SYMTYPE const, TIDependencyVisitor>(SYMTYPE const*, TIDependencyVisitor&);

// @ 0x101e6d10 forced frame align pad
template<typename T, typename V>
void WalkDependenciesOfPointerRecord(T* p, V& v)
{
    v.field_4->AddToWorkList(p->field_2);
    unsigned long tag = p->field_6;
    if ((tag & 0xe0) == 0 && (tag & 0x1f) == 4)
        WalkDependenciesOfBaseSymbol(&p->sym, v);
}
template void WalkDependenciesOfPointerRecord<lfPointer const, TIDependencyVisitor>(lfPointer const*, TIDependencyVisitor&);

}
