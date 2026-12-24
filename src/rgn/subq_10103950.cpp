// Region propagation over the flow graph (rgn.obj).
// build: /O2
#include "tuple.h"

enum REGIONKIND { RK_FUNCTION = 2, RK_TRY, RK_EXCEPT, RK_FINALLY, RK_FILTER, RK_7, RK_CATCH };

struct tagREGION {
    int id;                 // 0x00
    int kind;               // 0x04
    Tuple *start;           // 0x08
    void *children;         // 0x0c
    tagREGION *parent;      // 0x10
    char field_14[0x14];
    tagREGION *partner;     // 0x28: of a try, its handler
};
struct tagBLOCK;
struct GREDGE {
    GREDGE *nextSucc;       // 0x00
    GREDGE *nextPred;       // 0x04
    tagBLOCK *src;          // 0x08
    tagBLOCK *dst;          // 0x0c
};
struct tagBLOCK {
    tagBLOCK *next;         // 0x00
    tagBLOCK *prev;         // 0x04
    GREDGE *preds;          // 0x08
    GREDGE *succs;          // 0x0c
    char field_10[0xc];
    Tuple *first;           // 0x1c
    Tuple *last;            // 0x20
    tagREGION *entry;       // 0x24: the region control comes in with
    tagREGION *own;         // 0x28: the region a tuple of the block names
    tagREGION *exit;        // 0x2c: the region control leaves for
};
struct FLOWGRAPH {
    tagBLOCK *first;        // 0x00
    tagBLOCK *last;         // 0x04
};
struct tagFUNC {
    char field_0[8];
    FLOWGRAPH *graph;       // 0x08
    char field_c[0x20];
    tagREGION *root;        // 0x2c
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x47];
    unsigned short field_47 : 3;
    unsigned short keepsRegion : 1;     // 0x47, bit 3
};
#pragma pack(pop)
extern __declspec(thread) int tls_123f4;    // while it is set, a tuple goes into no region
int __fastcall RgnIs1DominatedBy2(tagREGION *, tagREGION *);

// The body of RgnIs1DominatedBy2, which the original has in line but for two calls. A macro, so that every copy can have
// its own counts when the profile is forced. It uses the caller's `walk`.
#define IS_INSIDE(result, inner, outer)     \
    result = 0;                             \
    walk = inner;                           \
    if (walk && (outer)) {                  \
        do {                                \
            if (walk == (outer)) {          \
                result = 1;                 \
                break;                      \
            }                               \
            walk = walk->parent;            \
            if (walk == (outer)) {          \
                result = 1;                 \
                break;                      \
            }                               \
        } while (walk);                     \
    }

static __forceinline int KindOf(tagREGION *r)
{
    return *(volatile int *)&r->kind;
}

static __forceinline unsigned IsInstruction(Tuple *t)
{
    unsigned mask = (1 << t->kind) & 0xaffff000;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned KeepsRegion(tagSYMBOL *s)
{
    unsigned v = s->keepsRegion;
    __assume(s != 0);
    return v;
}

static __forceinline unsigned OpcodeOf(Tuple *t)
{
    __assume(t != 0);
    return t->opcode;
}

// @ 0x10103950 forced 0,1,2,3,4,5,6,54,55,56,57,58,59,60,61,71,72,73,74,75,76,62,63,64,65,66,67,68,69,70,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,77,78,79,80,81,82,86,87,89,83,84,85,91,35,36,52,53,90,88,47,44,45,46,51,30,38,39,48,49,31,32,33,34,40,41,42,43,37/92,93,94,95,50,96,97,98,99,100,101,102,103,104,109,110,105,106,107,108,111,112,113,114; counts entry=1000 fill L2=1/100 L7=1/50 L16#1=1/1 L16#2=1/1 L16#3=1/1 L26=1/10 L32=1/10 L40#1=1/0 L37=1/3 L48=1/3 L67=3/1 L71=100/1 L72=10/1 L74=10/1 L77=1/3 L79=100/1 L83#1=1/100 L83#2=1/20 L83#3=0/1 L84=1/100 L88=1/1 L90=100/1 L94#1=1/100 L94#2=1/20 L94#3=0/1 L95=1/100 L99=100/1 L100=1/1 L104=100/1 L106#1=1/100 L106#2=1/100 L106#3=100/1 L109#1=0/1 L109#2=0/1 L109#3=0/1 L110=1/0 L115#1=0/1 L115#2=0/1 L115#3=0/1 L116=1/0 L125=1/1 L127=1/100 L129=1/1 L131=100/1 L133=1/50 L139#1=1/0 L149=1/100 L151=1000/1 vflags@1=2 v@1=1:900000,2:100,4:100,6:100,8:100,10:300,12:100,14:100,16:100,18:100,20:100,22:100,24:100,26:100,28:100,30:300,32:200 vflags@2=1 v@2=1:1000,2:1000,3:500000,4:1000,5:1000,6:300,8:300,10:300,11:1000,12:100,13:400000 bi@213.0=0:0:0 bi@245.0=0:0:0; reg _b$1 esi; reg _b$1#2 esi; reg _b$1#3 esi; reg _exit$1 edi; reg _entry$1 ebx; ftail L43 off; ftail L51 off; prio _t$1 last; reg _t$1 ecx; prio _tuple$1 first; reg _tuple$1 eax; reg _end$1 edx
void RgnPropagateRegionsThruFlowGraph(tagFUNC *f)
{
    for (tagBLOCK *b = f->graph->first; b; b = b->next) {
        Tuple *end = b->last;
        b->entry = 0;
        b->own = 0;
        b->exit = 0;
        for (Tuple *t = b->first->next; t != end; t = t->next) {
            tagREGION *handler;     // a handler stands inside its try
            switch (OpcodeOf(t)) {
            case 0x548:
            case 0x54a:
            case 0x54f:
            case 0x551:
                b->own = t->region;
                handler = t->region;
                if (KindOf(handler) != RK_TRY && KindOf(handler) != RK_FUNCTION && KindOf(handler) != RK_7)
                    handler = handler->parent;
                b->exit = handler->parent;
                break;
            case 0x549:
                b->own = t->region;
                b->exit = t->region->partner;
                break;
            case 0x54c:
            case 0x54e:
                if (t->region)
                    b->own = t->region;
                b->exit = f->root;
                break;
            case 0x54d:
            case 0x581:
                if (t->region)
                    b->own = t->region;
                break;
            case 0x56d:
            case 0x57d:
                if (!b->own)
                    b->own = t->region;
                handler = t->region;
                if (KindOf(handler) != RK_TRY && KindOf(handler) != RK_FUNCTION && KindOf(handler) != RK_7)
                    handler = handler->parent;
                b->entry = handler->parent;
                break;
            case 0x56f:
            case 0x571:
            case 0x573:
            case 0x57e:
                if (!b->own)
                    b->own = t->region;
                b->entry = t->region->parent;
                break;
            case 0x597:
                b->own = f->root;
                break;
            case 0x5a6:
                b->own = (tagREGION *)t->field_28;
                b->entry = ((tagREGION *)t->field_28)->parent;
                break;
            }
        }
    }
    f->graph->first->entry = f->root;

    int changed;
    do {
        changed = 0;
        for (tagBLOCK *b = f->graph->last; b; b = b->prev) {
            tagREGION *own = b->own;
            tagREGION *entry = b->entry;
            tagREGION *exit = b->exit;
            if (own) {
                if (!entry)
                    b->entry = own;
                if (!exit)
                    b->exit = own;
            } else {
                for (GREDGE *e = b->succs; e; e = e->nextSucc) {
                    tagREGION *next = e->dst->entry;
                    if (!exit) {
                        exit = next;
                    } else {
                        int inside; tagREGION *walk;
                        IS_INSIDE(inside, exit, next)
                        if (inside)
                            exit = next;
                    }
                }
                for (GREDGE *e = b->preds; e; e = e->nextPred) {
                    tagREGION *next = e->src->exit;
                    if (!entry) {
                        entry = next;
                    } else {
                        int inside; tagREGION *walk;
                        IS_INSIDE(inside, entry, next)
                        if (inside)
                            entry = next;
                    }
                }
                if (!entry) {
                    if (!exit)
                        continue;
                    entry = exit;
                }
                if (!exit)
                    exit = entry;
                if (exit != entry || exit != b->exit || entry != b->entry) {
                    changed = 1;
                    int inside; tagREGION *walk;
                    IS_INSIDE(inside, entry, exit)
                    if (!inside) {
                        while (!RgnIs1DominatedBy2(exit, entry))
                            entry = entry->parent;
                        exit = entry;
                    } else {
                        IS_INSIDE(inside, exit, entry)
                        if (!inside)
                            while (!RgnIs1DominatedBy2(entry, exit))
                                exit = exit->parent;
                    }
                    b->entry = exit;
                    b->exit = exit;
                }
            }
        }
    } while (changed);

    for (tagBLOCK *b = f->graph->last; b; b = b->prev) {
        tagREGION *region = b->own;
        if (!region)
            region = b->entry;
        if (!region)
            region = f->root;
        for (Tuple *tuple = b->first->next; tuple != b->last; tuple = tuple->next) {
            switch (OpcodeOf(tuple)) {
            case 0xfb:
            case 0x16b:
                continue;
            case 0x590:
                if (KeepsRegion((tagSYMBOL *)tuple->field_2c) && tuple->region)
                    continue;
                break;
            case 0x54c:
            case 0x54d:
            case 0x54e:
                if (!tuple->region)     // needed for the bytes: the original compares these cases, but does nothing for them
                    __assume(0);
                break;
            }
            if (IsInstruction(tuple)) {
                tagREGION *r = region;
                if (tls_123f4)
                    r = 0;
                tuple->region = r;
            }
        }
    }
}
