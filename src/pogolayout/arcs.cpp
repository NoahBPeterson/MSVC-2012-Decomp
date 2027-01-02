// The arc pool and the arc/component graph of the profile-guided layout pass.
#include <string.h>
#pragma intrinsic(memset)
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "pogolayout.h"
#include "pool.h"
#include "access.h"

extern AccessControlled<tagCOMPARC *, ValidateNoWorkerWrite> g_103fa224;     // head of the free-arc list

// Take an arc from the free list, or allocate one and clear it.
// @ 0x10212060 forced shrinkwrap off
template <class T>
T *__fastcall MscListNew(int, T **freeList)
{
    T *p = 0;
    if (freeList)
        p = *freeList;
    if (p) {
        *freeList = p->next[0];
        memset(p, 0, sizeof(T));
    } else {
        p = (T *)getmem(0x14, 0x20);
    }
    return p;
}

template tagCOMPARC *__fastcall MscListNew<tagCOMPARC>(int, tagCOMPARC **);

// @ 0x10212250 exact
tagCOMPARC *__fastcall PogoLayoutAllocArc(tagPOGOCOMP *a, tagPOGOCOMP *b, __int64 weight)
{
    tagCOMPARC *arc = MscListNew<tagCOMPARC>((int)a, &g_103fa224.value);
    arc->comp[0] = a;
    arc->comp[1] = b;
    *(int *)&arc->weight_lo = *(int *)&weight;
    arc->weight_hi = *((int *)&weight + 1);
    return arc;
}

// The component of a call-graph node, created on demand.
// @ 0x10212630 exact
tagPOGOCOMP *__fastcall PogoLayoutGetComponent(tagCALLGRAPHNODE *node)
{
    if (node->field_fc_16 || (node->profile->field_68 == -1))
        return 0;
    tagPOGOCOMP *comp = node->profile->comp;
    if (comp)
        return comp;
    comp = (tagPOGOCOMP *)getmem(5, 0x1c);
    comp->field_0 = (tagPOGOCOMP *)node;
    node->profile->comp = comp;
    _ReadWriteBarrier();                                // keeps pop esi after the comp store
    return comp;
}

