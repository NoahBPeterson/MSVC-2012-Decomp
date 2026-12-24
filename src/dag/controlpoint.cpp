// Marking a control point in the scheduling DAG (dag.obj).
#include "tuple.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagDAGEDGE;

struct tagDAGNODE {
    tagDAGNODE *forward;                 // 0x00
    tagDAGNODE *backward;                // 0x04
    tagDAGEDGE *predecessors;            // 0x08
    tagDAGEDGE *successors;              // 0x0c
    char fill_10[0xc];                   // 0x10 .. 0x1b
    Tuple *tuple;                        // 0x1c
    char fill_20[4];                     // 0x20 .. 0x23
    unsigned short predCount;            // 0x24
    unsigned short succCount;            // 0x26
    char fill_28[0x18];                  // 0x28 .. 0x3f
    unsigned char flags;                 // 0x40
};

struct tagDAGEDGE {
    tagDAGEDGE *nextSucc;                // 0x00
    tagDAGEDGE *nextPred;                // 0x04
    tagDAGNODE *from;                    // 0x08
    tagDAGNODE *to;                      // 0x0c
    unsigned mode;                       // 0x10
    unsigned short latency;              // 0x14
    unsigned char flags;                 // 0x16
};

struct tagDAGGRAPH {
    char fill_0[0x10];                   // 0x00 .. 0x0f
    unsigned memPool;                    // 0x10
    unsigned nodeSize;                   // 0x14
    unsigned edgeSize;                   // 0x18
    void *freeNodes;                     // 0x1c
    tagDAGEDGE *freeEdges;               // 0x20
};

struct tagDAGSYMLIST {
    void *field_0;                       // 0x00
    void *field_4;                       // 0x04
    tagDAGSYMLIST *next;                 // 0x08
};

struct tagDAGSYMQUEUE {
    tagDAGSYMLIST *head;                 // 0x00
    tagDAGSYMLIST *tail;                 // 0x04
};

typedef void (__fastcall *DagDepFn)(tagDAGNODE *, tagDAGNODE *, tagDAGEDGE *, unsigned);

char *__fastcall getmem(unsigned pool, unsigned size);
tagDAGEDGE *__fastcall DagMakeOrUpdateDep(tagDAGNODE *on, tagDAGNODE *node, unsigned mode);

extern __declspec(thread) tagDAGGRAPH *tls_da30;
extern __declspec(thread) tagDAGNODE *tls_da3c;
extern __declspec(thread) int tls_da4c;
extern __declspec(thread) DagDepFn tls_da54;
extern __declspec(thread) tagDAGSYMLIST *tls_da58;
extern __declspec(thread) tagDAGSYMLIST *tls_da60;
extern __declspec(thread) tagDAGSYMQUEUE tls_da68;
extern __declspec(thread) tagDAGSYMQUEUE tls_da70;
extern __declspec(thread) tagDAGSYMLIST *tls_684;
extern __declspec(thread) tagDAGSYMLIST *tls_688;

static __forceinline void DagMakeDepInline(tagDAGNODE *from, tagDAGNODE *to, unsigned mode)
{
    tagDAGGRAPH *g = tls_da30;
    tagDAGEDGE *e = g->freeEdges;
    // Test for an empty free list first. This keeps the edge in edx without
    // spilling the graph pointer on the allocation path.
    if (!e) {
        e = (tagDAGEDGE *)getmem(g->memPool, g->edgeSize);
    } else {
        g->freeEdges = e->nextSucc;
        e->nextSucc = 0;
        e->nextPred = 0;
    }
    e->from = from;
    e->to = to;
    tagDAGEDGE *s = from->successors;
    if (!s) {
        from->successors = e;
    } else {
        tagDAGEDGE *cur;
        for (cur = s; cur->nextSucc != 0; cur = cur->nextSucc)
            ;
        cur->nextSucc = e;
    }
    tagDAGEDGE *p = to->predecessors;
    if (!p) {
        to->predecessors = e;
    } else {
        tagDAGEDGE *cur;
        for (cur = p; cur->nextPred != 0; cur = cur->nextPred)
            ;
        cur->nextPred = e;
    }
    e->flags &= 0xa0;
    e->mode = mode;
    e->latency = 0;
    from->succCount++;
    to->predCount++;
    tls_da4c++;
    if (tls_da54) {
        _ReadWriteBarrier();
        tls_da54(from, to, e, mode);
    }
}

static __forceinline void FreeQueue(tagDAGSYMQUEUE &q)
{
    tagDAGSYMQUEUE copy = q;
    if (copy.head) {
        copy.tail->next = tls_688;
        tls_688 = copy.head;
    }
    q.tail = 0;
    _ReadWriteBarrier();
    q.head = 0;
}

// @ 0x100e1710 forced 0,2,18,19,1~,20,25,26,27,28,29,31,33,3,5,6,7,11,12,16,21,30,32,4,14,13,15/8,9,10,17,22,23,24
void __fastcall DagMakeControlPoint(tagDAGNODE *node, int flag)
{
    (void)flag;
    for (tagDAGNODE *p = tls_da3c; p; p = p->forward) {
        if (!p->successors && p != node)
            DagMakeDepInline(p, node, 0x80000);
    }
    Tuple *t = node->tuple;
    if (t) {
        unsigned char k = t->kind;
        _ReadWriteBarrier();
        if (k == KIND_LABEL) {
            Tuple *prev = tls_da3c->tuple;
            if (prev) {
                unsigned char pk = prev->kind;
                _ReadWriteBarrier();
                if (pk == KIND_LABEL)
                    DagMakeOrUpdateDep(tls_da3c, node, 0x80000);
            }
        }
    }
    tls_da3c = node;
    node->flags |= 0x20;
    for (tagDAGSYMLIST *p = tls_da58, *next; p; p = next) {
        next = p->next;
        p->next = tls_684;
        tls_684 = p;
    }
    tls_da58 = 0;
    _ReadWriteBarrier();
    for (tagDAGSYMLIST *p = tls_da60, *next; p; p = next) {
        next = p->next;
        p->next = tls_684;
        tls_684 = p;
    }
    tls_da60 = 0;
    _ReadWriteBarrier();
    FreeQueue(tls_da68);
    _ReadWriteBarrier();
    FreeQueue(tls_da70);
}
