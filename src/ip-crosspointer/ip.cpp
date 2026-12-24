// The interprocedural cross-pointer analysis: mark the gen blocks of a range.
#include "fleet/tuple_s083.h"

struct tagBV;
struct tagFUNC;
struct tagSYMBOL;
struct _WPAANALYSIS;

void __fastcall SbvSetBit(tagBV *, unsigned long);
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
void __fastcall SbvClrBit(tagBV *, unsigned long);
void __fastcall SbvOr(tagBV *, tagBV *);
unsigned long __fastcall SbvCount(tagBV *);
enum tagMEMPOOL { MEMPOOL_9 = 9 };
tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall SbvFree(tagBV *);
_WPAANALYSIS *__fastcall SSGetWpaAnalysis(tagSYMBOL *);
_WPAANALYSIS *__fastcall CreateWpaAnalysis();
_WPAANALYSIS *__fastcall SSSetWpaAnalysis(tagSYMBOL *, _WPAANALYSIS *);

// A node that carries a set of ranges of instructions.
struct GenRange {
    char pad_00[0x0c];          // 0x00
    GenRange *first;            // 0x0c  the first node of the range list
    GenRange *next;             // 0x10  the next node in that list
    char pad_14[0x10];          // 0x14
    int start;                  // 0x24
    int length;                 // 0x28
    char pad_2c[0x0c];          // 0x2c
    unsigned bit;               // 0x38  the bit to set in the bit vector
};

struct _WPAANALYSIS {
    tagBV *gen;                 // 0x00
};

struct IPNode {
    IPNode *field_0;            // 0x00
    IPNode *field_4;            // 0x04
    IPNode *field_8;            // 0x08
    IPNode *field_c;            // 0x0c
    IPNode *field_10;           // 0x10
    char pad_14[0x08];          // 0x14
    Tuple *field_1c;            // 0x1c
    Tuple *field_20;            // 0x20
    int field_24;               // 0x24
    int field_28;               // 0x28
    int field_2c;               // 0x2c
    tagBV *field_30;            // 0x30
    int field_34;               // 0x34
    int field_38;               // 0x38
};

struct IPOuter {
    IPNode *field_0;            // 0x00
    IPNode *field_4;            // 0x04
};

struct tagFUNC {
    void *field_0;              // 0x00
    char pad_04[4];             // 0x04
    void *field_8;              // 0x08
};

namespace InterProceduralCrossPointer {
void __fastcall MarkGenBlock(Tuple *, tagBV *);
void __fastcall CleanMarkedElements(tagFUNC *);
bool __fastcall MarkArguments(tagFUNC *, tagBV *);
void __fastcall MarkBlocks(tagFUNC *, unsigned long);
}

// @ 0x101cd4d0 forced frame align pad
void InterProceduralCrossPointer::MarkGenBlock(Tuple *t, tagBV *bv)
{
    GenRange *g = (GenRange *)t->field_24;
    if (!g || !g->bit)
        return;
    for (GenRange *p = g->first; p; p = p->next) {
        if (g == p || (g->length < p->start + p->length &&
                       p->length < g->start + g->length))
            SbvSetBit(bv, p->bit);
    }
}

// @ 0x101cd090 exact
void InterProceduralCrossPointer::CleanMarkedElements(tagFUNC *func)
{
    Tuple *t = Tuple::FindNext((Tuple *)((IPOuter *)func->field_8)->field_0->field_1c, 0x17);
    if (t) {
        for (IPNode *n = (IPNode *)t->field_2c; n; n = n->field_4) {
            for (IPNode *m = (IPNode *)((IPNode *)n->field_24)->field_c;
                 m; m = m->field_10)
                m->field_38 = 0;
        }
    }
    for (IPNode *n = ((IPOuter *)func->field_8)->field_4; n; n = n->field_4) {
        SbvFree(n->field_30);
        n->field_30 = 0;
    }
}

// A pool number in the vector's fifth byte.
struct tagBV {
    int field_0;                // 0x00
    unsigned char pool;         // 0x04
};

// A symbol; for an SSA name field_18 is its defining instruction.
#pragma pack(push, 1)
struct CrossSym {
    char pad_00[0x0c];          // 0x00
    GenRange *first;            // 0x0c  the ranges of a local
    char pad_10[8];             // 0x10
    Tuple *def;                 // 0x18
    char pad_1c[0x1b];          // 0x1c
    Tuple *label;               // 0x37  the label tuple of a label
};
#pragma pack(pop)

struct CrossBlock {
    CrossBlock *next;           // 0x00
    CrossBlock *prev;           // 0x04
    struct CrossEdge *preds;    // 0x08
    char pad_0c[0x10];          // 0x0c
    Tuple *first;               // 0x1c
    Tuple *last;                // 0x20
    char pad_24[0x0c];          // 0x24
    tagBV *marks;               // 0x30
};

struct CrossEdge {
    int field_0;                // 0x00
    CrossEdge *next;            // 0x04
    CrossBlock *from;           // 0x08
};

#define SYM(t) ((CrossSym *)(t)->field_24)
#define RANGE(t) ((GenRange *)(t)->field_24)

// The bit of a block that is only reached when the pointer is null.
#define NULL_PATH 0x80000000

static __forceinline bool IsCondBranch(Tuple *t)
{
    return t->kind == 0x11
        && (*(int *)((char *)t + 0x3c) != 0 || t->opcode == 0x54d
            || ((unsigned)t->opcode > 0x5bb && (unsigned)t->opcode < 0x71d && t->opcode != 0x627
                && t->opcode != 0x63f && t->opcode != 0x6ae && t->opcode != 0x6af))
        && !(t->flags & 8);
}

// Reads through a checked pointer: these keep a load of its own for each use.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline Tuple *DefOf(CrossSym *sym)
{
    __assume(sym != 0);
    return sym->def;
}

static __forceinline bool IsTarget(Tuple *branch, CrossBlock *target, CrossBlock *block)
{
    return (branch->condition & 0x1f) == 1 ? target == block : target != block;
}

static __forceinline int RegMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The variable an address comes from: through the definition of a register.
static __forceinline Tuple *BaseOf(Tuple *mem)
{
    Tuple *base = mem->src;
    if (RegMask(base) && DefOf(SYM(base)))
        base = DefOf(SYM(base))->src;
    return base;
}

// @ 0x101cd190 exact
// Walks the blocks in order: which of the marked variables are dereferenced on every path from the entry. A block
// reached only when a variable is null (a compare with 0 before it) does not count.
void InterProceduralCrossPointer::MarkBlocks(tagFUNC *func, unsigned long count)
{
    unsigned long left = count;
    tagBV *sure = BvAllocPbv(MEMPOOL_9);
    sure->pool = MEMPOOL_9;
    tagBV *killed = BvAllocPbv(MEMPOOL_9);
    killed->pool = MEMPOOL_9;
    for (CrossBlock *block = *(CrossBlock **)func->field_8; block; block = block->next) {
        tagBV *marks = BvAllocPbv(MEMPOOL_9);
        marks->pool = MEMPOOL_9;
        block->marks = marks;
        for (CrossEdge *e = block->preds; e; e = e->next) {
            CrossBlock *from = e->from;
            if (from->marks)
                SbvOr(marks, from->marks);
            Tuple *branch = from->last->prev;
            if (IsCondBranch(branch)
                && ((branch->condition & 0x1f) == 1 || (branch->condition & 0x1f) == 2)) {
                Tuple *label = branch->src;
                Tuple *cmp = SYM(label->next)->def;
                if (cmp->opcode == 0x53d) {
                    Tuple *a = cmp->src;
                    Tuple *b = a->next;
                    if (KindOf(b) == 2 && KindOf(a) == 7) {
                        Tuple *swap = a;
                        a = b;
                        b = swap;
                    } else if (KindOf(a) != 2 || KindOf(b) != 7)
                        continue;
                    if (*(__int64 *)&b->field_28 == 0 && RANGE(a)->bit) {
                        CrossBlock *target = (CrossBlock *)SYM(label)->label->field_28;
                        if (IsTarget(branch, target, block))
                            SbvSetBit(marks, NULL_PATH);
                    }
                }
            }
        }
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (!(t->flags & 1))
                continue;
            if (t->opcode == 0x528) {
                if (!SbvTestBit(marks, NULL_PATH)) {
                    for (unsigned long i = 1; i <= count; i++) {
                        if (!SbvTestBit(marks, i) && !SbvTestBit(killed, i))
                            SbvSetBit(sure, i);
                    }
                }
                break;
            }
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                if (KindOf(dst) == 6) {
                    Tuple *base = BaseOf(dst);
                    if (base && KindOf(base) == 2)
                        MarkGenBlock(base, marks);
                }
            }
            for (Tuple *src = t->src; src; src = src->next) {
                if (KindOf(src) == 6) {
                    Tuple *base = src->src;
                    if (base && KindOf(base) == 2) {
                        GenRange *var = RANGE(base);
                        unsigned long bit = var->bit;
                        if (bit && !SbvTestBit(marks, bit)) {
                            SbvSetBit(killed, bit);
                            SbvClrBit(sure, bit);
                            for (GenRange *p = var->first; p; p = p->next) {
                                p->bit = 0;
                                left--;
                            }
                        }
                    }
                }
            }
            if (t->opcode == 0x50d) {
                Tuple *leaf = t->src;
                if (leaf->kind == 2 || leaf->kind == 3)
                    MarkGenBlock(leaf, marks);
            }
        }
        if (!left)
            break;
    }
    if (left && SbvCount(sure))
        MarkArguments(func, sure);
    SbvFree(sure);
    SbvFree(killed);
}
