// The value a tuple has throughout a region (globlopt.obj), worked out by copying it to the calculation list and
// propagating the region's copies into it there.
#include "tuple.h"
#include "accessors.h"
#include "context.h"

struct tagBV;
struct tagSYM;
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0, MEMPOOL_GOPT = 9 };



struct SymBase {
    unsigned char field_0[0x10];
    void *definition;               // 0x10
};

struct tagSYM {
    unsigned char field_0[0xc];
    SymBase *base;                  // 0x0c
    unsigned char field_10[8];
    Tuple *definition;              // 0x18
};

struct tagLOOP {
    char field_0[0x10];
    struct LoopRegion *region;      // 0x10
};

struct LoopRegion {
    char field_0[0x50];
    tagBV *available;               // 0x50: the copies available in the region
};

struct AvailBV {
    void *head;
    unsigned char pool;             // 0x04
};

void LoptCalcClear();
Tuple *LoptGenExpression(TupleType type, Tuple *t, Tuple *where, unsigned char flag);
tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvCopy(tagBV *dst, tagBV *src);
void SbvFree(tagBV *bv);
unsigned char GoptCopyPropagation(Tuple *t);
void GoptUpdateAvail(Tuple *t, int remove);
void SymSetSyDef(tagSYM *sym, Tuple *t);
void SymFree(tagSYM *sym);
Tuple *OptInstrExpr(Tuple *t);

// The mask in a local keeps the original's `and` where a test of the expression would be a `test`.
static __forceinline int IsConstant(unsigned char kind)
{
    int mask = (1 << kind) & 0x180;
    if (!mask)
        return 0;
    return mask;
}

CHECKED_READ(sym)

// @ 0x1015afd0 forced 0,11,12,1,2,6,3,5,4,7,9,10,8; frame align pad; order 2 37 < 38; order 5 1 < 2 < 3; reg t334 eax
Tuple *LoptCalcRegionConstantValue(Tuple *t, tagLOOP *loop)
{
    if (IsConstant(t->kind) || t->kind == 3)
        return t;
    Tuple *copy = Tuple::Copy(t, MEMPOOL_DEFAULT);
    LoptCalcClear();
    TupleType type = copy->type;
    Tuple *end = tlsContext.calcList;
    Tuple *value = LoptGenExpression(type, copy, end, 0);
    Tuple::MakeTmpUnary(0x510, type, value, Tuple::InsertBefore, end);

    LoopRegion *region = loop->region;
    tagBV *avail = BvAllocPbv(MEMPOOL_GOPT);
    ((AvailBV *)avail)->pool = MEMPOOL_GOPT;
    SbvCopy(avail, region->available);
    tlsContext.available = avail;
    for (Tuple *p = tlsContext.calcBegin; p != tlsContext.calcList->next; p = p->next) {
        if (p->flags & 1) {
            GoptCopyPropagation(p);
            GoptUpdateAvail(p, 0);
        }
    }
    tlsContext.tls_de44 = 0;
    SbvFree(tlsContext.available);

    Tuple *last = end->prev;
    if (Read_sym(last->dst)->base->definition)
        SymSetSyDef(last->dst->sym, 0);
    else
        last->dst->sym->definition = 0;
    OptInstrExpr(last);
    last = end->prev;
    SymFree(last->dst->sym);
    return Tuple::Copy(last->src, MEMPOOL_DEFAULT);
}
