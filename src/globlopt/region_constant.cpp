// The value a tuple has throughout a region (globlopt.obj), worked out by copying it to the calculation list and
// propagating the region's copies into it there.
#include "accessors.h"

struct tagBV;
struct tagSYM;
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0, MEMPOOL_GOPT = 9 };

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    // TupleType arguments are copy-constructed into their stack slots.
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d: 1 an instruction
    unsigned char field_e[2];
    TupleType type;                 // 0x10
    unsigned field_14;
    Tuple *prev;                    // 0x18
    unsigned char field_1c[8];
    tagSYM *sym;                    // 0x24
    unsigned char field_28[8];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                               void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static void InsertBefore(Tuple *where, Tuple *t);
};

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

extern __declspec(thread) Tuple *tls_dde4;      // the calculation list: its first block tuple
extern __declspec(thread) Tuple *tls_dde8;      // and its last
extern __declspec(thread) tagBV *tls_de08;      // the copies available at the instruction
extern __declspec(thread) int tls_de44;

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
    Tuple *end = tls_dde8;
    Tuple *value = LoptGenExpression(type, copy, end, 0);
    Tuple::MakeTmpUnary(0x510, type, value, Tuple::InsertBefore, end);

    LoopRegion *region = loop->region;
    tagBV *avail = BvAllocPbv(MEMPOOL_GOPT);
    ((AvailBV *)avail)->pool = MEMPOOL_GOPT;
    SbvCopy(avail, region->available);
    tls_de08 = avail;
    for (Tuple *p = tls_dde4; p != tls_dde8->next; p = p->next) {
        if (p->flags & 1) {
            GoptCopyPropagation(p);
            GoptUpdateAvail(p, 0);
        }
    }
    tls_de44 = 0;
    SbvFree(tls_de08);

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
