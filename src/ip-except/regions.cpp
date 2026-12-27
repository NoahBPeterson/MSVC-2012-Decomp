// build: /Ob1 /EHs-c-
// Exception regions and the visitors that propagate thrown-type information.
#include "exception_solver.h"
#include <new>
struct tagBV;
struct tagCALLGRAPHNODE {
    char field_0[0x8c];
    unsigned long index : 31;
};
struct CatchFlags {
    char field_0[0x18];
    unsigned char flags;
};
struct CatchInfo {
    char field_0[0x3c];
    CatchFlags *handler;
};
// The last one of a list. The linker keeps one copy for all types.
template<class T> T *MscListGetTail(T *list)
{
    T *tail = 0;
    for (; list; list = list->next)
        tail = list;
    return tail;
}
char *getmem(unsigned, unsigned);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvOr(tagBV *dst, tagBV *src);
void SbvSetBit(tagBV *bv, unsigned long bit);

namespace InterProceduralExceptionOptimization {

class CppEHRegionNode {
public:
    CppEHRegionNode *next;
    CppEHRegionNode *firstCatch;
    int field_8;
    CppEHRegionNode *tryRegion;
    CppEHRegionNode *nextCatch;
    CppEHRegionNode *firstChild;
    CppEHRegionNode *parent;
    union {
        tagBV *callees;
        CatchInfo *catchInfo;
    };
    unsigned field_20;
    tagBV *cumulativeThrownTypes;
    tagBV *inFlightThrowInfoSymbols;
    unsigned short regionNumber;
    unsigned short field_2e;
    union {
        unsigned regionFlags;
        struct {
            unsigned pool : 8;
            unsigned kind : 4;
        };
    };
    unsigned char field_34 : 2;
    unsigned char unknownCumulative : 1;
    unsigned char unknownInFlight : 1;
    unsigned char field_34_4 : 1;
    unsigned char : 1;
    unsigned char field_34_6 : 1;
    unsigned char dead : 1;

    enum Kind { Root = 1, Try, Catch };
    CppEHRegionNode(Kind, CppEHRegionNode *, unsigned);
    void AppendChildRegion(CppEHRegionNode *);
    tagBV *GetInFlightThrowInfoSymbols();
    bool Calls(tagCALLGRAPHNODE *);
    bool IsRoot() const;
    bool IsTry() const;
    bool IsCatch() const;
    void SetIsDead(bool value);
    bool SetHasUnknownInFlightThrownTypes();
    bool GetHasUnknownInFlightThrownTypes();
    bool SetHasUnknownCumulativeThrownTypes(bool value);
    bool GetChildCumulativeThrownTypes(tagBV *types);
    void SetTryRegion(CppEHRegionNode *region);
};

// @ 0x1013a2c0 forced 0,2,3,5,4,1; prio outer first; reg outer ecx
CppEHRegionNode::CppEHRegionNode(Kind k, CppEHRegionNode *outer, unsigned number)
{
    kind = k;
    regionNumber = (unsigned short)number;
    parent = outer;
    field_34 = unknownCumulative = field_34_4 = field_34_6 = 0;
    if (k == Catch)
        dead = 1;
    else
        dead = 0;
    if (outer)
        outer->AppendChildRegion(this);
}

// @ 0x1013a310 forced 0,1,3,2
void CppEHRegionNode::AppendChildRegion(CppEHRegionNode *child)
{
    child->next = 0;
    CppEHRegionNode *tail = MscListGetTail(firstChild);
    if (tail)
        tail->next = child;
    else
        firstChild = child;
}

// @ 0x10138b80 forced 0,1,3,2,4; counts entry=1000 bi@5.0=0:0:0 fill; speed off
tagBV *CppEHRegionNode::GetInFlightThrowInfoSymbols()
{
    CppEHRegionNode *node = this;
    while (!node->IsCatch() && !node->IsRoot())
        node = node->parent;
    return node->inFlightThrowInfoSymbols;
}

// @ 0x10138bf0 forced 0,2,3,1
bool CppEHRegionNode::Calls(tagCALLGRAPHNODE *node)
{
    if (!callees)
        return false;
    return static_cast<bool>(SbvTestBit(callees, node->index));
}

// @ 0x10138bd0 exact
bool CppEHRegionNode::IsRoot() const
{
    return (regionFlags & 0xf00) == 0x100;
}

// @ 0x1013a380 exact
bool CppEHRegionNode::IsTry() const
{
    return (regionFlags & 0xf00) == 0x200;
}

// @ 0x10138bb0 exact
bool CppEHRegionNode::IsCatch() const
{
    return (regionFlags & 0xf00) == 0x300;
}

// This specialization only clears the flag; the argument is unused.
// @ 0x10139f90 exact
void CppEHRegionNode::SetIsDead(bool)
{
    dead = 0;
}

// @ 0x10139d60 exact
bool CppEHRegionNode::SetHasUnknownInFlightThrownTypes()
{
    bool wasUnknown = unknownInFlight;
    unknownInFlight = 1;
    return !wasUnknown;
}

// @ 0x10138b50 forced 0,1,3,2,4; counts entry=1000 bi@5.0=0:0:0 fill; speed off
bool CppEHRegionNode::GetHasUnknownInFlightThrownTypes()
{
    CppEHRegionNode *node = this;
    while (!node->IsCatch() && !node->IsRoot())
        node = node->parent;
    return node->unknownInFlight;
}

// @ 0x101389c0 exact
bool CppEHRegionNode::SetHasUnknownCumulativeThrownTypes(bool value)
{
    bool wasUnknown = unknownCumulative;
    unknownCumulative = value;
    return !wasUnknown;
}

// @ 0x101389f0 forced 0,5,6,8,9,1,2,4,7,3
bool CppEHRegionNode::GetChildCumulativeThrownTypes(tagBV *types)
{
    for (CppEHRegionNode *child = firstChild; child; child = child->next) {
        if (child->unknownCumulative)
            return true;
        if (child->cumulativeThrownTypes)
            SbvOr(types, child->cumulativeThrownTypes);
    }
    return false;
}

// @ 0x1013a340 forced 0,6,7,1,2,4,5,3
void CppEHRegionNode::SetTryRegion(CppEHRegionNode *region)
{
    nextCatch = 0;
    tryRegion = region;
    CppEHRegionNode *tail = region->firstCatch;
    while (tail && tail->nextCatch)
        tail = tail->nextCatch;
    if (tail)
        tail->nextCatch = this;
    else
        region->firstCatch = this;
}

// @ 0x10138840 exact
void PropagateThrownTypesVisitor::VisitRoot(CppEHRegionNode *node)
{
    VisitNodeHelperWithChange(node);
}

// The linker keeps one copy of this and of VisitRoot.
void PropagateThrownTypesVisitor::VisitCatch(CppEHRegionNode *node)
{
    VisitNodeHelperWithChange(node);
}

// @ 0x10138850 exact
void PropagateThrownTypesVisitor::VisitNodeHelperWithChange(CppEHRegionNode *node)
{
    if (VisitNodeHelper(node))
        changed = 1;
}

// @ 0x10138ac0 exact
void PropagateInFlightThrownTypesVisitor::VisitTry(CppEHRegionNode *node)
{
    VisitNodeHelper(node);
}

// The linker keeps one copy of these two and VisitTry.
void PropagateInFlightThrownTypesVisitor::VisitRoot(CppEHRegionNode *node)
{
    VisitNodeHelper(node);
}
void PropagateInFlightThrownTypesVisitor::VisitCatch(CppEHRegionNode *node)
{
    VisitNodeHelper(node);
}

// @ 0x10139cf0 forced 0,2,1
void CollectDeadCatchesVisitor::VisitCatch(CppEHRegionNode *node)
{
    if (node->dead)
        SbvSetBit(deadCatches, node->regionNumber);
}

// @ 0x1013a570 exact
void DeleteDeadCatchesVisitor::VisitCatch(CppEHRegionNode *node)
{
    if (SbvTestBit(deadCatches, node->regionNumber))
        node->catchInfo->handler->flags |= 2;
}

// @ 0x10138770 exact
bool ThrownExceptionSolver::InitializeBottomUp(tagCALLGRAPHNODE *)
{
    return true;
}

}

using InterProceduralExceptionOptimization::CppEHRegionNode;
using InterProceduralExceptionOptimization::ThrownExceptionSolver;
typedef CppEHRegionNode::Kind RegionKind;

template<int Pool, class T, class A, class B, class C>
T *Allocate(A a, B b, C c)
{
    void *p = getmem(Pool, sizeof(T));
    return p ? new (p) T(a, b, c) : 0;
}

// @ 0x10139ff0 forced 0,1,3,2
template CppEHRegionNode *Allocate<8, CppEHRegionNode, RegionKind &, CppEHRegionNode *&, unsigned &>(
    RegionKind &, CppEHRegionNode *&, unsigned &);
// @ 0x1013a280 forced 0,1,3,2
template CppEHRegionNode *Allocate<44, CppEHRegionNode, RegionKind &, CppEHRegionNode *&, unsigned &>(
    RegionKind &, CppEHRegionNode *&, unsigned &);

template<int Pool, class T> T *Allocate()
{
    void *p = getmem(Pool, sizeof(T));
    return p ? new (p) T() : 0;
}
// @ 0x1013be10 forced frame align pad
template ThrownExceptionSolver *Allocate<44, ThrownExceptionSolver>();

namespace InterProceduralExceptionOptimization {
template<int Pool>
CppEHRegionNode *AllocateNodeFunction(RegionKind kind, CppEHRegionNode *parent, unsigned number)
{
    CppEHRegionNode *node = Allocate<Pool, CppEHRegionNode, RegionKind &, CppEHRegionNode *&, unsigned &>(
        kind, parent, number);
    node->pool = Pool;
    return node;
}
// @ 0x10139fc0 exact
template CppEHRegionNode *AllocateNodeFunction<8>(RegionKind, CppEHRegionNode *, unsigned);
// @ 0x1013a250 exact
template CppEHRegionNode *AllocateNodeFunction<44>(RegionKind, CppEHRegionNode *, unsigned);
}
