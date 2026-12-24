// build: ltcg
// PtInlPropAssertion (ptinl.obj): a compare of a symbol with a constant tells something about the symbol on each side of
// the branch. The assertion is written into the block it holds in.
struct tagBLOCK;
struct tagSYM;

struct tagBV;

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    unsigned opcode;                                // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;
    unsigned char condition;                        // 0x0f
    int field_10[5];
    tagSYM *sym;                                    // 0x24
    int field_28[2];
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;
    int field_3c;

    static Tuple *FindUse(Tuple *, Tuple **);
    static void InsertAfter(Tuple *, Tuple *);
};

struct tagARC {
    tagARC *nextSuccessor;                       // 0x00
    tagARC *nextPredecessor;                     // 0x04
    tagBLOCK *from;                                 // 0x08
    tagBLOCK *to;                                   // 0x0c
};

struct tagBLOCK {
    tagBLOCK *next;                                 // 0x00
    int field_4;
    tagARC *predecessors;                        // 0x08
    tagARC *successors;                          // 0x0c
    int field_10[2];
    unsigned char flags;                            // 0x18
    char field_19[3];
    Tuple *first;                                   // 0x1c
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;                             // 0x08
    char field_9[3];
    tagSYM *base;                                   // 0x0c
    tagSYM *nextEquiv;                              // 0x10
    int field_14;
    Tuple *definition;                              // 0x18
    int field_1c;
    unsigned key;                                   // 0x20
    int size;                                       // 0x24
    int offset;                                     // 0x28
};

extern const unsigned char TupCCReverse[], TupCCInverse[];
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
Tuple *PtInlAssertExpr(Tuple *, Tuple *, unsigned char, tagBLOCK *);

static __forceinline int Overlap(tagSYM *a, tagSYM *b)
{
    return a == b || (a->offset < b->size + b->offset && b->offset < a->size + a->offset);
}

// The bodies of the next two stand in tuple/findfirstuse.cpp and fg/queries.cpp. They are here because the linked caller
// knows that the addresses it passes are not kept: the stack slots of the locals are used again.
__declspec(noinline) Tuple *Tuple::FindUse(Tuple *t, Tuple **use)
{
    tagSYM *sym = t->dst->sym;
    Tuple *u;
    for (u = t->next; u; u = u->next) {
        if (u->flags & 1) {
            Tuple *src;
            for (src = u->src; src; src = src->next)
                if (((1 << src->kind) & 6) && src->sym->base == sym->base && Overlap(src->sym, sym))
                    break;
            if (src) {
                if (use)
                    *use = src;
                break;
            }
        } else if (((1 << u->kind) & 6) && u->sym->base == sym->base && Overlap(u->sym, sym)) {
            if (use)
                *use = u;
            return 0;
        }
    }
    return u;
}

__declspec(noinline) void FgTakenNotTaken(tagBLOCK *block, tagARC **taken, tagARC **notTaken)
{
    tagARC *first = block->successors;
    tagARC *second = first->nextSuccessor;
    *taken = first;
    *notTaken = second;
    if (second->to != block->next) {
        *taken = second;
        *notTaken = first;
    }
}

static __forceinline int KindIn(Tuple *t, int kinds)
{
    unsigned char kind = t->kind;
    __assume(kind < 32);
    if (int mask = (1 << kind) & kinds)
        return mask;
    return 0;
}

static __forceinline int IsConstant(Tuple *t)
{
    return KindIn(t, 0x180) || KindIn(t, 0x18);
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind < 32);
    return kind;
}

static __forceinline int HasOnePredecessor(tagBLOCK *block)
{
    return !(block->flags & 1) && (!block->predecessors || !block->predecessors->nextPredecessor);
}

// @ 0x1017da80 forced 0,2,3,4,5,10,15,16,17,21,22,23,59,29,30,31,45,32,33,34,35,36,53,54,37,38,1,27,28,11,12,13,14,20,39,55,56,40,46,48,43,44~,41,42,51,52,57,58~,47/6,7,8,9,18,19,24,25,26,49,50; counts entry=1000 bi@109.0=0:0:0 fill; speed off; conv ?PtInlAssertExpr@@YIPAVTuple@@PAV1@0EPAUtagBLOCK@@@Z dead=3; reg _sym$1 esi; reg _other$1 edi; frame align pad; prio _operand$1 first; reg _operand$1 ebx; cse L17#11 off; cse L19#5 off; cse L27#3 off; cse L27#6 off; cse L27#9 off; reg _takenBlock$1 edi; reg _notTakenBlock$1 esi; reg t677 esi; cjoin _notTaken _operand$1; cjoin _arcs _known$1; reg _assertion$1 edx
void PtInlPropAssertion(Tuple *compare, tagBV *known, tagBLOCK *block, tagBLOCK *function)
{
    Tuple *use;
    Tuple *branch = Tuple::FindUse(compare, &use);
    if (branch->kind != 0x11)
        return;
    if (branch->field_3c == 0 && branch->opcode != 0x54d
        && (branch->opcode <= 0x5bb || branch->opcode >= 0x71d || branch->opcode == 0x627
            || branch->opcode == 0x63f || branch->opcode == 0x6ae || branch->opcode == 0x6af))
        return;
    if (!block->successors || !block->successors->nextSuccessor)
        return;

    unsigned char condition = branch->condition & 0x1f;
    Tuple *operand = compare->src;
    Tuple *constant = compare->src->next;
    if (!(KindOf(operand) == 2 && !operand->sym->definition && IsConstant(constant))) {
        if (!IsConstant(operand) || KindOf(compare->src->next) != 2)
            return;
        operand = compare->src->next;
        constant = compare->src;
        condition = TupCCReverse[condition];
    }

    tagSYM *sym = operand->sym;
    if (SbvTestBit(known, sym->key))
        return;
    if (sym->kind != 5 && sym->kind != 4 && sym->kind != 3 && sym->kind != 6 && SbvTestBit(known, -2))
        return;
    for (tagSYM *other = sym->base; other; other = other->nextEquiv)
        if (Overlap(sym, other))
            SbvSetBit(known, other->key);

    struct { tagARC *other; tagARC *taken; } arcs;    // the original's frame has an unused word below the taken arc
    tagARC *notTaken;
    FgTakenNotTaken(block, &arcs.taken, &notTaken);
    tagBLOCK *takenBlock = arcs.taken->to;
    tagBLOCK *notTakenBlock = notTaken->to;
    if (HasOnePredecessor(takenBlock)) {
        Tuple *assertion = PtInlAssertExpr(operand, constant, condition, function);
        Tuple::InsertAfter(takenBlock->first->next, assertion);
    }
    if (HasOnePredecessor(notTakenBlock)) {
        Tuple *assertion = PtInlAssertExpr(operand, constant, TupCCInverse[condition], function);
        Tuple *place = notTakenBlock->first;
        if (place->next->kind == 0x1a)
            place = place->next;
        Tuple::InsertAfter(place, assertion);
    }
}
