// build: ltcg
// The call graph: finding nodes and edges, and the iterator over them.
#include "cg.h"

struct tagBV;

struct CallGraph {
    unsigned count;
    tagCALLGRAPHNODE **nodes;
    tagBV *entryPoints;
    struct EdgeIterator {
        tagCALLGRAPHNODE *node;
        tagCALLGRAPHEDGE *first;                    // +4
        tagCALLGRAPHEDGE *last;                     // +8
        unsigned char flags;                        // +0xc
    private:
        void increment();
    public:
        void operator++(int);
        void SetLast();
    };
};

// The real ones step the iterator and bring last up to date; the whole-program link sees that increment leaves
// ecx (the iterator) alone, so the second call needs no reload.
__declspec(noinline) void CallGraph::EdgeIterator::increment()
{
    first = first->nextCallee;
}

__declspec(noinline) void CallGraph::EdgeIterator::SetLast()
{
    last = first;
}

// @ 0x101b5ef0 exact
void CallGraph::EdgeIterator::operator++(int)
{
    increment();
    SetLast();
}
