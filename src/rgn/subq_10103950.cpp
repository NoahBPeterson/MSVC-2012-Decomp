// Region propagation over the flow graph (rgn.obj).
// build: /O2
#include "tuple.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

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

// The body of RgnIs1DominatedBy2, which the original has in line but for two calls.
static __forceinline int IsInside(tagREGION *inner, tagREGION *outer)
{
    if (!inner || !outer)
        return 0;
    do {
        if (inner == outer)
            return 1;
        inner = inner->parent;
        if (inner == outer)
            return 1;
    } while (inner);
    return 0;
}

static __forceinline tagREGION *Merge(tagREGION *a, tagREGION *b)
{
    if (!a)
        return b;
    if (IsInside(a, b))
        return b;
    return a;
}

static __forceinline int KindOf(tagREGION *r)
{
    return *(volatile int *)&r->kind;
}

// A handler stands inside its try.
static __forceinline tagREGION *OuterRegion(tagREGION *r)
{
    if (KindOf(r) != RK_TRY && KindOf(r) != RK_FUNCTION && KindOf(r) != RK_7)
        r = r->parent;
    return r->parent;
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

// @ 0x10103950 open 89% layout: the switches and rare paths are placed by the profile; body is complete
void RgnPropagateRegionsThruFlowGraph(tagFUNC *f)
{
    for (tagBLOCK *b = f->graph->first; b; b = b->next) {
        Tuple *end = b->last;
        b->entry = 0;
        b->own = 0;
        b->exit = 0;
        for (Tuple *t = b->first->next; t != end; t = t->next) {
            switch (OpcodeOf(t)) {
            case 0x548:
            case 0x54a:
            case 0x54f:
            case 0x551:
                b->own = t->region;
                b->exit = OuterRegion(t->region);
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
                b->entry = OuterRegion(t->region);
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
                for (GREDGE *e = b->succs; e; e = e->nextSucc)
                    exit = Merge(exit, e->dst->entry);
                for (GREDGE *e = b->preds; e; e = e->nextPred)
                    entry = Merge(entry, e->src->exit);
                if (!entry) {
                    if (!exit)
                        continue;
                    entry = exit;
                }
                if (!exit)
                    exit = entry;
                if (exit != entry || exit != b->exit || entry != b->entry) {
                    changed = 1;
                    if (!IsInside(entry, exit)) {
                        while (!RgnIs1DominatedBy2(exit, entry))
                            entry = entry->parent;
                        exit = entry;
                    } else if (!IsInside(exit, entry)) {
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
        for (Tuple *t = b->first->next; t != b->last; t = t->next) {
            switch (OpcodeOf(t)) {
            case 0xfb:
            case 0x16b:
                continue;
            case 0x590:
                if (KeepsRegion((tagSYMBOL *)t->field_2c) && t->region)
                    continue;
                break;
            case 0x54c:
            case 0x54d:
            case 0x54e:
                _ReadWriteBarrier();
                break;
            }
            if (IsInstruction(t)) {
                tagREGION *r = region;
                if (tls_123f4)
                    r = 0;
                t->region = r;
            }
        }
    }
}
