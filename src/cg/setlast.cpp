// build: ltcg
// cg.obj: stepping an iterator over a node's edges, and where such a range of edges ends.
#include "callgraph.h"

struct tagCALLGRAPHEDGE;

class CallGraph {
public:
    // An iterator over the edges of a node: the node, the edge it stands on, the last edge of the range it
    // covers, and flags: 2 says the edges are followed as callees, 0x10 that the iterator stands on the
    // last edge of the range.
#pragma pack(push, 1)
    class EdgeIterator {
        tagCALLGRAPHNODE *node;                   // 0x00
        tagCALLGRAPHEDGE *first;                  // 0x04
        tagCALLGRAPHEDGE *last;                   // 0x08
        unsigned char flags;                      // 0x0c
        void increment();
    public:
        void Advance();
        void SetLast();
        bool IsNull() const;
    };
#pragma pack(pop)
};

// An edge of the call graph: its place in the list of the caller's callees and in that of the callee's callers,
// the node it leads to, and the call sites that made it.
#pragma pack(push, 1)
struct tagCALLGRAPHEDGE {
    union { tagCALLGRAPHEDGE *calleeNext; tagCALLGRAPHEDGE *next; };      // +0
    tagCALLGRAPHEDGE *callerNext;                                           // +4
    tagCALLGRAPHNODE *callee;                                               // +0x08: for an edge to a callee
    tagCALLGRAPHNODE *caller;                                               // +0x0c: for an edge to a caller
    void *callSites;                                                        // +0x10
};
#pragma pack(pop)

// Steps to the next edge of the range; on the last one, to the edge after the range.
// @ 0x10138370 forced 0,6,7,9,10,8,11/1,2,3,4,5
void CallGraph::EdgeIterator::increment()
{
    flags &= ~4;
    if (flags & 0x10) {
        last = (flags & 2) ? last->calleeNext : last->callerNext;
        if (!last)
            flags &= ~0x10;
    }
    if (flags & 0x10)
        return;
    first = (flags & 2) ? first->calleeNext : first->callerNext;
    Advance();
}

// For an iterator that stands on an edge: marks it (flag 8) as the last of its range when stepping on from
// it leaves the range.
// The local is 4 bytes larger than the 13-byte copy put into it (its slot is [ebp-0x14], where a plain EdgeIterator gets
// [ebp-0x10]). What the original has after the copy is not known: nothing reads or writes it.
// @ 0x10138300 forced 0,2,4,1,3
void CallGraph::EdgeIterator::SetLast()
{
    flags &= ~8;
    if (first == 0 && last == 0)
        return;
    struct {
        EdgeIterator edge;
        int field_d;
    } next;
    next.edge = *this;
    next.edge.increment();
    if (next.edge.IsNull())
        flags |= 8;
}

// Steps over the edges that lead to no node of the graph (a virtual edge: the callee is a symbol id): the
// iterator then stands on the first real edge, or takes the range of edges that stands in for the symbol.
// @ 0x101383a0 forced 0,1,2,14,7,8,3,4,5/6,9,10,11,12,13
// pointer in esi and the node in eax, as in the original; only the profiled block order differs now
void CallGraph::EdgeIterator::Advance()
{
    unsigned char f = flags;
    if (f & 1) {
        while (first) {
            if (!(first->callee->field_b3 & 8))
                return;
            if (first->callee->list_10) {
                flags = f | 0x10;
                last = first->callee->list_10;
                return;
            }
            first = first->callerNext;
        }
    } else {
        while (first) {
            if (!(first->caller->field_b3 & 8))
                return;
            if (first->caller->list_c) {
                flags = f | 0x10;
                last = first->caller->list_c;
                return;
            }
            first = first->calleeNext;
        }
    }
}
