// The type-information mapping visitor: it renames a type index for each record's dependencies.
// The lf* structures are CodeView type records; their fields are read at the offsets the code uses.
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

enum TIDependencyFlags { FLAG_0 = 0, FLAG_1 = 1, FLAG_2 = 2, FLAG_4 = 4 };

class TIMappingVisitor {
public:
    void VisitTI(unsigned long&, TIDependencyFlags);
    template<typename T, typename V> friend void WalkDependenciesOfClassRecord(T*, V&);
    template<typename T, typename V> friend void WalkDependenciesOfMemberFunctionRecord(T*, V&);
    template<typename T, typename V> friend void WalkDependenciesOfFunctionArgumentList(T*, V&);
    template<typename T, typename V> friend void WalkDependenciesOfBaseSymbol(T*, V&);
    template<typename T, typename V> friend void WalkDependenciesOfPointerRecord(T*, V&);
};

// @ 0x1012fd10 forced 0,1,3/2
template<typename T, typename V>
void WalkDependenciesOfEnumRecord(T *p, V &v)
{
    if (p->leaf == 0x1507 && !p->underlyingType)
        p->underlyingType = 0x74;
    v.VisitTI(p->underlyingType, FLAG_0);
    v.VisitTI(p->fieldList, FLAG_1);
}
template void WalkDependenciesOfEnumRecord(lfEnum *, TIMappingVisitor &);

// @ 0x10130670 exact
template<typename T, typename V>
void WalkDependenciesOfArrayRecord(T *p, V &v)
{
    v.VisitTI(p->elementType, FLAG_0);
    v.VisitTI(p->indexType, FLAG_1);
}
template void WalkDependenciesOfArrayRecord(lfArray *, TIMappingVisitor &);

// @ 0x101ad2f0 exact
template<typename T, typename V>
void WalkDependenciesOfVirtualBaseClassLeaf(T *p, V &v)
{
    v.VisitTI(p->baseType, FLAG_2);
    v.VisitTI(p->vbptrType, FLAG_1);
}
template void WalkDependenciesOfVirtualBaseClassLeaf(lfVBClass *, TIMappingVisitor &);

// @ 0x10130890 exact
template<typename T, typename V>
void WalkDependenciesOfProcedureRecord(T *p, V &v)
{
    v.VisitTI(p->returnType, FLAG_0);
    v.VisitTI(p->argumentList, FLAG_4);
}
template void WalkDependenciesOfProcedureRecord(lfProc *, TIMappingVisitor &);

// @ 0x101e6c00 exact
template<typename T, typename V>
void WalkDependenciesOfClassRecord(T* p, V& v)
{
    v.VisitTI(p->field_6, FLAG_4);
    v.VisitTI(p->field_a, FLAG_1);
    v.VisitTI(p->field_e, FLAG_1);
}
template void WalkDependenciesOfClassRecord<lfClass, TIMappingVisitor>(lfClass*, TIMappingVisitor&);

// @ 0x101e6ce0 exact
template<typename T, typename V>
void WalkDependenciesOfMemberFunctionRecord(T* p, V& v)
{
    v.VisitTI(p->field_a, FLAG_0);
    v.VisitTI(p->field_2, FLAG_0);
    v.VisitTI(p->field_12, FLAG_4);
}
template void WalkDependenciesOfMemberFunctionRecord<lfMFunc, TIMappingVisitor>(lfMFunc*, TIMappingVisitor&);

// @ 0x101e6c70 exact
template<typename T, typename V>
void WalkDependenciesOfFunctionArgumentList(T* p, V& v)
{
    for (unsigned long i = 0; i < p->count; ++i)
        v.VisitTI(p->items[i], FLAG_0);
}
template void WalkDependenciesOfFunctionArgumentList<lfArgList, TIMappingVisitor>(lfArgList*, TIMappingVisitor&);

// @ 0x101e6bd0 exact
template<typename T, typename V>
void WalkDependenciesOfBaseSymbol(T* p, V& v)
{
    if (p->kind != 0x110b)
        v.VisitTI(p->field_4, FLAG_0);
    else
        v.VisitTI(p->field_8, FLAG_0);
}
template void WalkDependenciesOfBaseSymbol<SYMTYPE, TIMappingVisitor>(SYMTYPE*, TIMappingVisitor&);

// @ 0x101e6d40 exact
template<typename T, typename V>
void WalkDependenciesOfPointerRecord(T* p, V& v)
{
    v.VisitTI(p->field_2, FLAG_0);
    unsigned long tag = p->field_6;
    if ((tag & 0xe0) == 0 && (tag & 0x1f) == 4)
        WalkDependenciesOfBaseSymbol(&p->sym, v);
}
template void WalkDependenciesOfPointerRecord<lfPointer, TIMappingVisitor>(lfPointer*, TIMappingVisitor&);

}
