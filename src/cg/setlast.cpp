// build: ltcg
// cg.obj: stepping an iterator over a node's edges, and where such a range of edges ends.

struct tagCALLGRAPHNODE;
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
struct tagCALLGRAPHNODE {
    tagCALLGRAPHEDGE *callees;                                              // +0x00: when it stands for a caller
    char field_4[8];
    tagCALLGRAPHEDGE *list_c;                                               // +0x0c
    tagCALLGRAPHEDGE *list_10;                                              // +0x10: when it stands for a callee
    char field_14[0x9f];
    unsigned char field_b3;                                                 // // 0xb3: bit 3 set for a symbol id, not a node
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
// it leaves the range, as long as the range has an end.
// @ 0x10138300 open 90% frame: the original reserves 0x14 bytes of frame for the 13-byte copy, this build 0x10;
// it also keeps the test of the second edge and the marking in blocks of their own, at the end
void CallGraph::EdgeIterator::SetLast()
{
    flags &= ~8;
    if (first == 0 && last == 0)
        return;
    EdgeIterator next = *this;
    next.increment();
    if (next.IsNull() && last != 0)
        flags |= 8;
}

// Steps over the edges that lead to no node of the graph (a virtual edge: the callee is a symbol id): the
// iterator then stands on the first real edge, or takes the range of edges that stands in for the symbol.
// @ 0x101383a0 open 93% layout: the original keeps the second loop and the two blocks that take a range of
// edges in the cold section; this build has them all in one piece, so the order cannot be proven
void CallGraph::EdgeIterator::Advance()
{
    unsigned char f = flags;
    if (f & 1) {
        while (first) {
            tagCALLGRAPHEDGE *edge = first;
            if (!(edge->callee->field_b3 & 8))
                return;
            if (edge->callee->list_10) {
                flags = f | 0x10;
                last = edge->callee->list_10;
                return;
            }
            first = edge->callerNext;
        }
    } else {
        while (first) {
            tagCALLGRAPHEDGE *edge = first;
            if (!(edge->caller->field_b3 & 8))
                return;
            if (edge->caller->list_c) {
                flags = f | 0x10;
                last = edge->caller->list_c;
                return;
            }
            first = edge->calleeNext;
        }
    }
}
