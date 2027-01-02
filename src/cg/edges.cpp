// The call graph: finding nodes and edges, and the iterator over them.
#include "cg.h"

struct tagBV;
unsigned char FbvTestBit(tagBV *, unsigned long);

struct CallGraph {
    unsigned count;
    tagCALLGRAPHNODE **nodes;
    tagBV *entryPoints;
    struct EdgeIterator {
        tagCALLGRAPHNODE *node;
        tagCALLGRAPHEDGE *first;                    // +4
        tagCALLGRAPHEDGE *last;                     // +8
        unsigned char flags;                        // +0xc
        void increment();                           // private
        tagCALLGRAPHEDGE *operator*() const;
        void operator++(int);
        void SetLast();
        bool IsNull() const;
        bool operator==(const EdgeIterator &other) const;
        bool operator!=(const EdgeIterator &other) const;
    };
    EdgeIterator endRealCalleeEdge(tagCALLGRAPHNODE *node);
    bool IsValidNode(tagCALLGRAPHNODE *node) const;
    bool IsEntryPoint(tagCALLGRAPHNODE *node) const;
};

// @ 0x10137b70 exact
CallGraph::EdgeIterator CallGraph::endRealCalleeEdge(tagCALLGRAPHNODE *node)
{
    EdgeIterator end;
    end.node = node;
    end.first = end.last = 0;
    end.flags = 2;
    return end;
}

// @ 0x10137d80 exact
bool CallGraph::EdgeIterator::operator!=(const EdgeIterator &other) const
{
    return !(*this == other);
}

// @ 0x10138230 forced 0,1,5,6,2,3,4
bool CallGraph::EdgeIterator::operator==(const EdgeIterator &other) const
{
    if (node != other.node || first != other.first || last != other.last || flags != other.flags)
        return false;
    return true;
}

// @ 0x10138350 forced 0,3,4,1,2; speed on
bool CallGraph::EdgeIterator::IsNull() const
{
    return !first && !last;
}

// @ 0x101382d0 forced 0,1,2,4,3
bool CallGraph::IsValidNode(tagCALLGRAPHNODE *node) const
{
    return node->index > 0 && node->index < count + 1;
}

// @ 0x10138410 exact
bool CallGraph::IsEntryPoint(tagCALLGRAPHNODE *node) const
{
    return bool(FbvTestBit(entryPoints, node->index));
}

// @ 0x101b5ee0 exact
tagCALLGRAPHEDGE *CallGraph::EdgeIterator::operator*() const
{
    return (flags & 0x10) ? last : first;
}

// @ 0x101b6090 exact
tagCALLGRAPHEDGE *CgFindCalleeEdge(tagCALLGRAPHNODE *caller, tagCALLGRAPHNODE *callee)
{
    for (tagCALLGRAPHEDGE *e = caller->callees; e; e = e->nextCallee) {
        if (e->callee == callee)
            return e;
    }
    return 0;
}

// @ 0x101b60b0 exact
tagCALLGRAPHEDGE *CgFindCallerEdge(tagCALLGRAPHNODE *callee, tagCALLGRAPHNODE *caller)
{
    for (tagCALLGRAPHEDGE *e = callee->callers; e; e = e->nextCaller) {
        if (e->caller == caller)
            return e;
    }
    return 0;
}

// @ 0x101b60d0 exact
tagCALLGRAPHNODE *CgFindNode(tagSYMBOL *sym)
{
    for (tagCALLGRAPHNODE *n = CGnodes.value; n; n = n->next) {
        if (n->symbol == sym)
            return n;
    }
    return 0;
}
