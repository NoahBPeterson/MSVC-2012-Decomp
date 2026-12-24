// build: ltcg
// WrnLookforCrossPtrSuccessPath: follow an uninitialised argument through its uses to a
// cross-pointer success path, collecting the blocks of those paths in *out.
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(definition)
CHECKED_READ(dst)
CHECKED_READ(kind)

struct tagBV { char field_0[4]; unsigned char pool; };
enum tagMEMPOOL { POOL_FLOW = 8 };
struct _WPAANALYSIS { tagBV *uninitArgs; };
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;        // 0x34
};
struct tagSYM {
    char field_0[0xc];
    tagSYM *base;             // 0x0c: the symbol this one is a part of
    char field_10[8];
    Tuple *definition;        // 0x18
    char field_1c[8];
    int size, offset;         // 0x24, 0x28
};
// One edge of the flow graph.
struct tagARC {
    tagARC *next;             // 0
    char field_4[8];
    tagBLOCK *block;           // 0xc
};
struct tagBLOCK {
    tagBLOCK *next;            // 0
    char field_4[8];
    tagARC *succs;            // 0xc
    char field_10[0xc];
    Tuple *first, *last;      // 0x1c, 0x20
    char field_24[0xb8 - 0x24];
    unsigned long number;     // 0xb8
};
struct tagBLOCKLIST {
    tagBLOCK *block;           // 0
    tagBLOCKLIST *next;       // 4
    int field_8;              // 8
};
struct tagTUPLELIST {
    Tuple *key;               // 0
    tagTUPLELIST *next;       // 4
};

enum { OP_ASSIGN_ADDR = 0x510 };
#define KIND_BIT(t) (1 << (t)->kind)

tagBLOCK *WarnFindNextHresultConstraint(Tuple *, Tuple *);
char *getmem(unsigned pool, unsigned size);
_WPAANALYSIS *SSGetWpaAnalysis(tagSYMBOL *);
tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvSetBit(tagBV *bv, unsigned long bit);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// The next three have their markers in argument.cpp, stubs.cpp and tuple/findfirstuse.cpp. Their bodies stand here
// too, because the whole-program link learns from them that they do not keep the address of the local they fill in:
// the locals that live after the call then share its stack slot, as in the original.
__declspec(noinline) int WarnIsUninitArgument(Tuple *t, Tuple **out)
{
    if (t->opcode != 0x50d)
        return 0;
    Tuple *call = Tuple::FindUseSym(t, t->dst->sym, 0);
    if (!call || call->kind != 0xe)
        return 0;
    tagSYMBOL *callee = Tuple::GetCallFeSym(call);
    if (!callee || callee->kind != 4)
        return 0;
    _WPAANALYSIS *analysis = SSGetWpaAnalysis(callee);
    if (!analysis)
        return 0;
    unsigned long index = 1;
    for (Tuple *arg = call->src->next; arg; arg = arg->next, ++index) {
        if (arg->sym->definition == t) {
            if (!SbvTestBit(analysis->uninitArgs, index))
                return 0;
            *out = call;
            return 1;
        }
    }
    return 0;
}

static __forceinline int FindMultipleUse(Tuple *t, tagSYM *sym, tagTUPLELIST **list)
{
    int found = 0;
    *list = 0;
    Tuple *start = t->next;
    tagBLOCK *block = Tuple::FindBlock(t);
    tagBV *killed = BvAllocPbv((tagMEMPOOL)8);
    killed->pool = 8;
    tagBV *reached = BvAllocPbv((tagMEMPOOL)8);
    reached->pool = 8;
    SbvSetBit(reached, block->number);
    do {
        unsigned long number = block->number;
        if (!SbvTestBit(killed, number) || SbvTestBit(reached, number)) {
            for (Tuple *tup = block->first->next; tup != block->last; tup = tup->next) {
                if (!tup)
                    break;
                if (start) {
                    if (start != tup)
                        continue;
                    start = 0;
                }
                if (tup->flags & TUPLE_IS_INSTR) {
                    if (Tuple::FindSrcSym(tup, sym)) {
                        Tuple *use = tup;
                        if (tup->opcode == OP_ASSIGN_ADDR) {
                            Tuple *dst = tup->dst;
                            if (!(KIND_BIT(dst) & 6) || !dst->sym->definition)
                                return 0;
                            use = Tuple::FindUse(tup, 0);
                        }
                        if (use) {
                            tagTUPLELIST *entry = (tagTUPLELIST *)getmem(8, 8);
                            entry->next = *list;
                            entry->key = use;
                            *list = entry;
                            found = 1;
                        }
                    }
                    if (Tuple::FindDstSym(tup, sym)) {
                        SbvSetBit(killed, number);
                        break;
                    }
                } else if (KIND_BIT(tup) & 0xffe && KIND_BIT(tup) & 6) {
                    tagSYM *other = tup->sym;
                    if (other == sym
                        || other->base == sym->base && other->offset < sym->size + sym->offset
                            && sym->offset < other->size + other->offset) {
                        SbvSetBit(killed, number);
                        break;
                    }
                }
            }
        }
        bool fromReached = SbvTestBit(reached, number) != 0;
        for (tagARC *succ = block->succs; succ; succ = succ->next)
            SbvSetBit(fromReached ? reached : killed, succ->block->number);
        block = block->next;
    } while (block);
    return found;
}

__declspec(noinline) int WarnFindMultipleUse(Tuple *t, tagSYM *sym, tagTUPLELIST **list)
{
    int found = FindMultipleUse(t, sym, list);
    if (!found)
        *list = 0;
    return found;
}

static __forceinline bool symsOverlap(tagSYM *a, tagSYM *b)
{
    return a == b || (a->base == b->base && a->offset < b->size + b->offset && b->offset < a->size + a->offset);
}

// The instruction after `t` that reads its destination; `use` gets the operand. A leaf between the instructions that
// stands for the same storage ends the search: `use` gets it, the result is 0.
__declspec(noinline) Tuple *Tuple::FindUse(Tuple *t, Tuple **use)
{
    tagSYM *sym = t->dst->sym;
    Tuple *u;
    for (u = t->next; ; u = u->next) {
        // The explicit zero shares the return path with an overlapping leaf.
        if (!u) {
            u = 0;
            break;
        }
        if (u->flags & TUPLE_IS_INSTR) {
            Tuple *src = u->src;
            if (!src)
                continue;
            // Keep the separate empty-list test and end-of-scan retest.
            _ReadWriteBarrier();
            do {
                if (((1 << src->kind) & 6) && symsOverlap(src->sym, sym))
                    break;
                src = src->next;
            } while (src);
            _ReadWriteBarrier();
            if (src) {
                if (use)
                    *use = src;
                break;
            }
        } else if (((1 << u->kind) & 0xffe) && ((1 << u->kind) & 6) && symsOverlap(u->sym, sym)) {
            if (use)
                *use = u;
            u = 0;
            break;
        }
    }
    return u;
}

// Whether the leaf is of one of the kinds in the mask.
static __forceinline unsigned kindMask(Tuple *t, unsigned mask)
{
    unsigned bits = (1u << Read_kind(t)) & mask;
    if (!bits)
        return 0;
    return bits;
}

// @ 0x10104ea0 forced frame align on; counts entry=100000 @5=100000 @6=0 fill; speed off
int __fastcall WrnLookforCrossPtrSuccessPath(Tuple *t, tagBLOCKLIST **out)
{
    Tuple *call;
    *out = 0;
    if (WarnIsUninitArgument(t, &call)) {
        if (!call->dst)
            return 1;
        if (!kindMask(call->dst, 0x1e))
            return 0;
        Tuple *value;
        tagTUPLELIST node, *p;
        {
            Tuple *leaf = 0;
            Tuple *use = Tuple::FindUse(call, &leaf);
            if (!use)
                return 1;
            if (use->opcode == 0x510) {
                leaf = use->dst;
                if (!kindMask(leaf, 0x1e))
                    return 0;
                tagTUPLELIST *uses;
                if (!WarnFindMultipleUse(use, leaf->sym, &uses))
                    return 0;
                value = leaf;
                p = uses;
            } else {
                value = leaf;
                p = &node;
                node.key = use;
                node.next = 0;
            }
        }
        for (; p; p = p->next) {
            Tuple *compare = p->key;
            if (!(compare->flags & TUPLE_IS_INSTR))
                return 0;
            if (compare->opcode == 0x528)
                continue;
            if (compare->opcode != 0x53d)
                return 0;
            Tuple *match = 0;
            for (Tuple *s = compare->src; s; s = s->next) {
                if (!kindMask(s, 0x1e))
                    continue;
                if (!Tuple::CmpLeafs(s, value)) {
                    match = s;
                    break;
                }
                if (kindMask(s, 6) && Read_definition(s->sym) && Read_definition(s->sym)->opcode == 0x510 &&
                    !Tuple::CmpLeafs(Read_dst(Read_definition(s->sym)), value)) {
                    match = s;
                    break;
                }
            }
            tagBLOCK *success = WarnFindNextHresultConstraint(compare, match);
            if (!success)
                return 0;
            tagBLOCKLIST *n = (tagBLOCKLIST *)getmem(8, 0xc);
            n->block = success;
            n->next = *out;
            *out = n;
        }
    }
    return *out != 0;
}
