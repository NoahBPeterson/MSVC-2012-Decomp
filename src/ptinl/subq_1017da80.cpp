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

static __forceinline int HasOnePredecessor(tagBLOCK *block)
{
    return !(block->flags & 1) && (!block->predecessors || !block->predecessors->nextPredecessor);
}

// @ 0x1017da80 open 84% other: the original reads sym->kind from memory for each of its four tests and source->next again for the swapped operands; volatile reads give that, but then the slots of use, taken and notTaken are no longer shared. The rest is registers (conv PtInlAssertExpr dead 3, known edi, sym esi, operand ebx) and block order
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
    Tuple *source = compare->src;
    Tuple *operand = source;
    Tuple *constant = source->next;
    if (!(operand->kind == 2 && !operand->sym->definition && IsConstant(constant))) {
        if (!IsConstant(operand) || source->next->kind != 2)
            return;
        operand = source->next;
        constant = source;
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

    tagARC *taken, *notTaken;
    FgTakenNotTaken(block, &taken, &notTaken);
    tagBLOCK *takenBlock = taken->to;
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
