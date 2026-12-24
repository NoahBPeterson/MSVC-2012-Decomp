// Dependence graph construction and memory-reference checking.
#include "dag.h"

extern __declspec(thread) int tls_index;
char *__fastcall getmem(unsigned pool, unsigned size);

class Tuple {
public:
    int field_0;
    int field_4;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    int field_10;
    int field_14;
    void *field_18;
    void *field_1c;
    void *field_20;
    Tuple *field_24;
    int field_28;
    int field_2c;
    Tuple *field_30;
    Tuple *field_34;
    int field_38;
    int field_3c;
};

struct DepNode;
struct DepEdge {
    DepEdge *field_0;
    DepEdge *next;
    DepNode *node;
    DepNode *on;
    unsigned mode;
    unsigned short field_14;
    unsigned char field_16;
};
struct DepNode {
    int field_0;
    void *field_4;
    DepEdge *pred;
    DepEdge *succ;
    char pad[0x14];
    unsigned short field_24;
    unsigned short field_26;
};
struct DepPool {
    char pad[0x10];
    unsigned pool;
    char pad2[4];
    unsigned size;
    char pad3[4];
    DepEdge *free;
};
typedef void (__fastcall *DepCallback)(DepNode *, DepNode *, DepEdge *, unsigned);
extern __declspec(thread) DepPool *tls_da30;
// Accessing the two TLS fields through the same base puts the edge count
// update before the callback read, as in the original.
struct DependencyState {
    unsigned edgeCount;
    unsigned field_4;
    DepCallback callback;
};
extern __declspec(thread) DependencyState tls_da4c;

// Allocate an edge from the pool and link it into both ends of the graph.
// @ 0x100e4920 forced 0,1,2,3,12,4,5,6,14,7,8,10,15,11,13/9; counts entry=1000 bi@13.0=0:0:0 bi@21.0=0:0:0 fill; speed off; frame align pad
tagDAGEDGE *__fastcall DagMakeDep(tagDAGNODE *node, tagDAGNODE *on, unsigned mode)
{
    DepPool *pool = tls_da30;
    DepEdge *e = pool->free;
    if (e) {
        pool->free = e->field_0;
        e->field_0 = 0;
        e->next = 0;
    } else
        e = (DepEdge *)getmem(pool->pool, pool->size);
    e->node = (DepNode *)node;
    e->on = (DepNode *)on;
    DepEdge *p = ((DepNode *)node)->succ;
    DepEdge *next;
    if (p) {
        while ((next = p->field_0) != 0)
            p = next;
        p->field_0 = e;
    } else
        ((DepNode *)node)->succ = e;
    p = ((DepNode *)on)->pred;
    if (p) {
        while ((next = p->next) != 0)
            p = next;
        p->next = e;
    } else
        ((DepNode *)on)->pred = e;
    e->field_16 &= 0xa0;
    e->mode = mode;
    e->field_14 = 0;
    ((DepNode *)node)->field_26++;
    ((DepNode *)on)->field_24++;
    ++tls_da4c.edgeCount;
    if (tls_da4c.callback)
        tls_da4c.callback((DepNode *)node, (DepNode *)on, e, mode);
    return (tagDAGEDGE *)e;
}

struct tagSYM;
struct tagSYMLIST {
    void *sym;
    tagSYMLIST *next;
    int field_8;
    int field_c;
};
int SchmdPseudoCCDef(Tuple *, Tuple *);
void DagChkSymDefs(tagSYM *, tagDAGNODE *, unsigned, Tuple *);
void DagChkSymRefs(tagSYM *, tagDAGNODE *, unsigned, Tuple *);
void DagChkRegsetDefs(tagSYM *, tagDAGNODE *, unsigned, Tuple *);
void DagChkRegsetRefs(tagSYM *, tagDAGNODE *, unsigned, Tuple *);
void DagChkMemrefDefs(Tuple *, tagDAGNODE *, unsigned, Tuple *);
void DagChkMemrefRefs(Tuple *, tagDAGNODE *, unsigned, Tuple *);
void DagMakeOrUpdateDep(tagDAGNODE *, tagDAGNODE *, int);
int ItfPartialInterf(Tuple *, Tuple *);
int StkIsOverlayedWithAddrTakenSyms();
extern __declspec(thread) int tls_ebdc;
extern __declspec(thread) unsigned char *tls_da70;

// Walk the destination chain of a tuple and add anti-output dependences.
void __fastcall DagMakeAntiOutputDeps(tagDAGNODE *node, Tuple *tuple, Tuple *extra);

void __fastcall DagChkMemrefDefs(Tuple *tuple, tagDAGNODE *node, unsigned mode, Tuple *extra);

extern __declspec(thread) unsigned char *tls_da3c;
extern __declspec(thread) unsigned char *tls_da58;
extern __declspec(thread) unsigned char *tls_da60;
extern __declspec(thread) unsigned char *tls_da68;
extern __declspec(thread) unsigned char *tls_da6c;
extern __declspec(thread) unsigned char *tls_da74;

void __fastcall DagMakeControlPoint(tagDAGNODE *node, int flag);
