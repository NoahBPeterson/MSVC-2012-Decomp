// build: ltcg /Ob1
#include "callgraph.h"
struct tagCALLGRAPHEDGE;
struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *nextCallee, *nextCaller;
    tagCALLGRAPHNODE *caller, *callee;
};
class CallGraph {
public:
#pragma pack(push, 1)
    struct EdgeIterator {
        tagCALLGRAPHNODE *node;
        tagCALLGRAPHEDGE *first, *last;
        unsigned char flags;
        EdgeIterator() : node(0), first(0), last(0), flags(0) {}
        void Advance();
        bool IsNull() const;
        void SetLast();
    };
#pragma pack(pop)
    EdgeIterator beginRealCallerEdge(tagCALLGRAPHNODE *);
    EdgeIterator beginRealCalleeEdge(tagCALLGRAPHNODE *);
};

// Keep both helpers visible so LTCG can reuse the iterator in ecx.
bool CallGraph::EdgeIterator::IsNull() const
{
    return !first && !last;
}

void CallGraph::EdgeIterator::Advance()
{
    if (flags & 1) {
        while (first && (first->caller->flags_b3 & 8)) {
            if (first->caller->callers) {
                flags |= 0x10;
                last = first->caller->callers;
                return;
            }
            first = first->nextCaller;
        }
    } else {
        while (first && (first->callee->flags_b3 & 8)) {
            if (first->callee->callees) {
                flags |= 0x10;
                last = first->callee->callees;
                return;
            }
            first = first->nextCallee;
        }
    }
}

// @ 0x10137b90 forced prio node first; reg node eax
CallGraph::EdgeIterator CallGraph::beginRealCalleeEdge(tagCALLGRAPHNODE *node)
{
    EdgeIterator it;
    it.first = node->callees;
    it.node = node;
    it.flags = 2;
    it.Advance();
    if (!it.IsNull())
        it.flags |= 4;
    it.SetLast();
    return it;
}

// @ 0x10137f50 forced prio node first; reg node eax
CallGraph::EdgeIterator CallGraph::beginRealCallerEdge(tagCALLGRAPHNODE *node)
{
    EdgeIterator it;
    it.first = node->callers;
    it.node = node;
    it.flags = 1;
    it.Advance();
    if (!it.IsNull())
        it.flags |= 4;
    it.SetLast();
    return it;
}
