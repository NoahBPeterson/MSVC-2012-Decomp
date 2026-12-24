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

// The assertion on the reference makes c2 compute the address before it pushes the flags, as the original does
// everywhere but for the union's field list.
template<typename V> __forceinline void VisitField(unsigned long &type, V &v, TIDependencyFlags flags)
{
    __assume(&type != 0);
    v.VisitTI(type, flags);
}

// @ 0x10130b30 forced 0,1,2,3,10,11,12,7,8,9,4,5,6,13,14,20,15,16,17,18,19/21,22,23,24,25,26; speed off; counts entry=1000 v@1=12:30,14:60,16:30,20:75,22:25,24:4,26:4,28:2,30:5,32:121,34:120,36:20,38:20,40:484 fill
template<typename T, typename V>
void WalkDependenciesOfTypeRecord(T *p, V &v)
{
    switch (p->leaf) {
    case 0x1001:
    case 0x1205:
        VisitField(((lfTypeAt2 *)p)->type, v, FLAG_0);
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
        VisitField(((lfTypeAt4 *)p)->type, v, FLAG_2);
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
        VisitField(((lfTypeAt4 *)p)->type, v, FLAG_0);
        break;
    case 0x150e:
        VisitField(((lfTypeAt4 *)p)->type, v, FLAG_0);
        break;
    case 0x1409:
        VisitField(((lfTypeAt4 *)p)->type, v, FLAG_1);
        break;
    case 0x150f:
        VisitField(((lfTypeAt4 *)p)->type, v, FLAG_1);
        break;
    case 0x1510:
        VisitField(((lfTypeAt4 *)p)->type, v, FLAG_1);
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
