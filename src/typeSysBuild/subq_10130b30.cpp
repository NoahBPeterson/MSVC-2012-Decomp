// The mapping visitor's walk over one CodeView type record: dispatches on its leaf kind.
#pragma pack(push, 1)
struct lfEasy { unsigned short leaf; };
struct lfTypeAt2 { unsigned short leaf; unsigned long type; };                             // modifier, bit-field
struct lfTypeAt4 { unsigned short leaf, attributes; unsigned long type; };                 // base class, member, nested type
struct lfTypeAt6 { unsigned short leaf, count, properties; unsigned long fieldList; };     // union
#pragma pack(pop)

struct lfVBClass; struct lfPointer; struct lfArray; struct lfClass; struct lfEnum; struct lfProc; struct lfArgList; struct lfMFunc;

namespace TypeSystem {

enum TIDependencyFlags { FLAG_0 = 0, FLAG_1 = 1, FLAG_2 = 2, FLAG_4 = 4 };
class TIMappingVisitor { public: void VisitTI(unsigned long &, TIDependencyFlags); };

template<typename T, typename V> void WalkDependenciesOfEnumRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfArrayRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfVirtualBaseClassLeaf(T *, V &);
template<typename T, typename V> void WalkDependenciesOfProcedureRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfClassRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfMemberFunctionRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfFunctionArgumentList(T *, V &);
template<typename T, typename V> void WalkDependenciesOfPointerRecord(T *, V &);

// @ 0x10130b30 open 93% layout: only the order of two tests differs (the original tests 0x1400 before 0x1205, by its profile) and the block order; its `jne` to WalkDependenciesOfMemberFunctionRecord is a conditional tail jump, which the check refuses. One body for each of 0x1504..0x1511 gives the root 0x1503 and the table without a range check.
template<typename T, typename V>
void WalkDependenciesOfTypeRecord(T *p, V &v)
{
    switch (p->leaf) {
    case 0x1001:
    case 0x1205:
        v.VisitTI(((lfTypeAt2 *)p)->type, FLAG_0);
        break;
    case 0x1002:
        WalkDependenciesOfPointerRecord((lfPointer *)p, v);
        break;
    case 0x1008:
        WalkDependenciesOfProcedureRecord((lfProc *)p, v);
        break;
    case 0x1009:
        WalkDependenciesOfMemberFunctionRecord((lfMFunc *)p, v);
        break;
    case 0x1201:
        WalkDependenciesOfFunctionArgumentList((lfArgList *)p, v);
        break;
    case 0x1400:
        v.VisitTI(((lfTypeAt4 *)p)->type, FLAG_2);
        break;
    case 0x1401:
    case 0x1402:
        WalkDependenciesOfVirtualBaseClassLeaf((lfVBClass *)p, v);
        break;
    case 0x1503:
        WalkDependenciesOfArrayRecord((lfArray *)p, v);
        break;
    case 0x1504:
        WalkDependenciesOfClassRecord((lfClass *)p, v);
        break;
    case 0x1505:
        WalkDependenciesOfClassRecord((lfClass *)p, v);
        break;
    case 0x1506:
        v.VisitTI(((lfTypeAt6 *)p)->fieldList, FLAG_4);
        break;
    case 0x1507:
        WalkDependenciesOfEnumRecord((lfEnum *)p, v);
        break;
    case 0x150d:
        v.VisitTI(((lfTypeAt4 *)p)->type, FLAG_0);
        break;
    case 0x150e:
        v.VisitTI(((lfTypeAt4 *)p)->type, FLAG_0);
        break;
    case 0x1409:
        v.VisitTI(((lfTypeAt4 *)p)->type, FLAG_1);
        break;
    case 0x150f:
        v.VisitTI(((lfTypeAt4 *)p)->type, FLAG_1);
        break;
    case 0x1510:
        v.VisitTI(((lfTypeAt4 *)p)->type, FLAG_1);
        break;
    case 0x1511:
        ((lfTypeAt4 *)p)->type = 0;
        break;
    default:
        __assume(0);
    }
}
template void WalkDependenciesOfTypeRecord(lfEasy *, TIMappingVisitor &);

}
