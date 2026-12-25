// build: /Ob1 /EHs-c-
#include "cg.h"
#include <new>

enum tagMEMPOOL { GraphPool = 18 };
struct tagBV;
tagBV *FbvCreate(tagMEMPOOL, unsigned long);
char *getmem(unsigned, unsigned);

inline void *__cdecl operator new[](unsigned size, tagMEMPOOL pool)
{
    return getmem(pool, size);
}

template<int Pool, class T> T *AllocateArray(unsigned count)
{
    return new ((tagMEMPOOL)Pool) T[count];
}
// @ 0x101b23a0 forced frame align pad
template tagCALLGRAPHNODE **AllocateArray<18, tagCALLGRAPHNODE *>(unsigned);

class CallGraph {
    unsigned count;
    tagCALLGRAPHNODE **nodes;
    tagBV *bits;
    unsigned field_c;
public:
    CallGraph(unsigned);
};

// @ 0x101b2360 forced frame align pad
CallGraph::CallGraph(unsigned n) : count(n), field_c(0)
{
    if (n) {
        nodes = AllocateArray<GraphPool, tagCALLGRAPHNODE *>(n + 1);
        bits = FbvCreate(GraphPool, n + 1);
    }
}

template<int Pool, class T, class A> T *Allocate(A arg)
{
    void *storage = getmem(Pool, sizeof(T));
    return storage ? new (storage) T(arg) : 0;
}
// @ 0x101b2330 exact
template CallGraph *Allocate<18, CallGraph, unsigned &>(unsigned &);
