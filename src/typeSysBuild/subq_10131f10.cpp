// The dependency visitor's walk over one CodeView type record: dispatches on its leaf kind.
#pragma pack(push, 1)
struct lfEasy { unsigned short leaf; };
struct lfTypeAt2 { unsigned short leaf; unsigned long type; };                             // modifier, bit-field
struct lfTypeAt4 { unsigned short leaf, attributes; unsigned long type; };                 // base class, member, nested type
struct lfTypeAt6 { unsigned short leaf, count, properties; unsigned long fieldList; };     // union
#pragma pack(pop)

struct lfVBClass; struct lfPointer; struct lfArray; struct lfClass; struct lfEnum; struct lfProc; struct lfArgList; struct lfMFunc;

namespace TypeSystem {

class TIDependencyVisitor;
class TransitiveClosure {
    void AddToWorkList(unsigned);
    friend class TIDependencyVisitor;
};
enum TIDependencyFlags { FLAG_0 = 0, FLAG_1 = 1, FLAG_2 = 2, FLAG_4 = 4 };
class TIDependencyVisitor {
public:
    __forceinline void VisitTI(unsigned long type, TIDependencyFlags flags) { if (flags != FLAG_1) field_4->AddToWorkList(type); }
    __forceinline void ClearTI(unsigned long) { }              // the mapping visitor stores 0 here
    void *field_0;
    TransitiveClosure *field_4;
};

template<typename T, typename V> void WalkDependenciesOfEnumRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfArrayRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfVirtualBaseClassLeaf(T *, V &);
template<typename T, typename V> void WalkDependenciesOfProcedureRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfClassRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfMemberFunctionRecord(T *, V &);
template<typename T, typename V> void WalkDependenciesOfFunctionArgumentList(T *, V &);
template<typename T, typename V> void WalkDependenciesOfPointerRecord(T *, V &);

// @ 0x10131f10 forced frame align pad; speed off; counts entry=1000 v@1=12:40,14:200,16:50,20:40,22:20,24:5,26:5,28:3,30:6,32:14,34:14,36:200,38:200,40:203 fill
template<typename T, typename V>
void WalkDependenciesOfTypeRecord(T *p, V &v)
{
    switch (p->leaf) {
    case 0x1001:
    case 0x1205:
        v.VisitTI(((const lfTypeAt2 *)p)->type, FLAG_0);
        break;
    case 0x1002:
        WalkDependenciesOfPointerRecord((const lfPointer *)p, v);
        break;
    case 0x1008:
        WalkDependenciesOfProcedureRecord((const lfProc *)p, v);
        break;
    case 0x1009:
        WalkDependenciesOfMemberFunctionRecord((const lfMFunc *)p, v);
        break;
    case 0x1201:
        WalkDependenciesOfFunctionArgumentList((const lfArgList *)p, v);
        break;
    case 0x1400:
        v.VisitTI(((const lfTypeAt4 *)p)->type, FLAG_2);
        break;
    case 0x1401:
    case 0x1402:
        WalkDependenciesOfVirtualBaseClassLeaf((const lfVBClass *)p, v);
        break;
    case 0x1503:
        WalkDependenciesOfArrayRecord((const lfArray *)p, v);
        break;
    case 0x1504:
        WalkDependenciesOfClassRecord((const lfClass *)p, v);
        break;
    case 0x1505:
        WalkDependenciesOfClassRecord((const lfClass *)p, v);
        break;
    case 0x1506:
        v.VisitTI(((const lfTypeAt6 *)p)->fieldList, FLAG_4);
        break;
    case 0x1507:
        WalkDependenciesOfEnumRecord((lfEnum *)p, v);
        break;
    case 0x150d:
        v.VisitTI(((const lfTypeAt4 *)p)->type, FLAG_0);
        break;
    case 0x150e:
        v.VisitTI(((const lfTypeAt4 *)p)->type, FLAG_0);
        break;
    case 0x1409:
        v.VisitTI(((const lfTypeAt4 *)p)->type, FLAG_1);
        break;
    case 0x150f:
        v.VisitTI(((const lfTypeAt4 *)p)->type, FLAG_1);
        break;
    case 0x1510:
        v.VisitTI(((const lfTypeAt4 *)p)->type, FLAG_1);
        break;
    case 0x1511:
        v.ClearTI(((const lfTypeAt4 *)p)->type);
        break;
    default:
        __assume(0);
    }
}
template void WalkDependenciesOfTypeRecord(const lfEasy *, TIDependencyVisitor &);

}
