// build: ltcg
// Collect parameter comparisons and the instruction costs of their successors.
// The whole-program link knows what some callees do with an address they are given, and the original shows it: the
// store to `sym` moves behind a load, and the two operands that FindUse and FindDef fill share a slot with other
// locals. So the matched bodies of these callees stand here as noinline copies (from src/inline/paramsrc.cpp and
// instrkills.cpp, and src/tuple/queries.cpp, findfirstuse.cpp and def_lookup.cpp). They only count when complete.
struct tagFUNC;
struct tagBV;
struct tagBLOCK;
struct tagSYMBOL;
class Tuple;

#pragma pack(push, 1)
struct LabelInfo {
    char pad[0x37];
    Tuple *label;                              // 0x37
};
struct InlineStats {
    char pad[0xed];
    unsigned short stores;
    unsigned char calls;
};
struct tagPARAMCMP;
typedef tagPARAMCMP CMPARR[];
struct tagPARAMCMP {
    unsigned char condition;
    unsigned char constant : 1;
    unsigned char integral : 1;
    unsigned char backward : 1;
    unsigned char loop : 1;
    unsigned char field_1 : 4;
    unsigned char parameter;
    union { int value; unsigned char other; };
    int field_7;
    int field_b;
    unsigned short takenCost, otherCost;
    unsigned short takenCount, otherCount;
    CMPARR *taken, *fallthrough;
};
struct tagPARAMCMPLIST {
    tagPARAMCMPLIST *next;
    Tuple *label;
    char pad[8];
    tagPARAMCMPLIST *child;
    unsigned short field_14, childCount;
    tagPARAMCMP cmp;                           // 0x18
};
#pragma pack(pop)
struct tagSYM {
    char pad[8];
    unsigned char kind;
    char pad_9[3];
    tagSYM *root;
    char pad_10[8];
    Tuple *def;
    char pad_1c[8];
    int size, offset;                          // 0x24, 0x28
    char pad_2c[0xc];
    unsigned flags;                            // 0x38
};
struct Profile {
    int field_0, kind, id;
    char pad_c[8];
    unsigned char index;
    char pad_15;
    unsigned short flags;
    char pad_18[0xc];
    unsigned marks;
};
struct CaseRange {
    int field_0;
    CaseRange *next;
    char pad[8];
    unsigned low, high;
    Tuple *target;
};
class Tuple {
public:
    Tuple *prev, *next;
    unsigned opcode;
    unsigned char kind, flags, field_e, condition;
    unsigned type;
    char pad_14[0x10];
    union { tagSYM *sym; LabelInfo *labelInfo; };
    union { tagBLOCK *block; Profile *profile; int value; __int64 value64; };
    Tuple *src, *dst;                          // 0x30, 0x34
    int offset;
    union { Tuple *fallback; unsigned char cc; };
    CaseRange *cases;
    static int QueryCallSideEffect(Tuple *);
    static int GetParameterNumber(Tuple *, Tuple *);
    static int GetParameterNumberFromSym(Tuple *, tagSYM *);
    static Tuple *FindUse(Tuple *, Tuple **);
    static Tuple *FindDef(Tuple *, Tuple *, Tuple **);
    static Tuple *FindPrev(Tuple *, unsigned char);
    static Tuple *FindPrevInstr(Tuple *);
    static Tuple *FindDefSym(Tuple *, tagSYM *, Tuple **);
    static Tuple *FindDstSym(Tuple *, tagSYM *);
    static Tuple *FindDefSymBBLimited(Tuple *, tagSYM *, Tuple **, int);
    static int HasFallThrough(Tuple *);

    // The mask goes through a local, and the assertion stands before it: that keeps the original's `and eax, 6`.
    __forceinline int IsKind(unsigned mask) const
    {
        unsigned char k = kind;
        __assume(this != 0);
        int bit = (1 << k) & mask;
        return bit;
    }
    __forceinline int HasSym() const { return IsKind(6); }
};
struct tagBLOCK {
    tagBLOCK *next;
    char pad[0x14];
    unsigned flags;
    Tuple *first, *last;
    char pad_24[0x80];
    tagBV *blocks;
    char pad_a8[0x10];
    int number;
    short field_bc;
    short depth;
};
struct InlineFunc {
    char pad[0x58];
    InlineStats *stats;
};
struct InlineState {
    InlineFunc *func;
    tagSYMBOL *symbol;
    tagBLOCK **entry;
};
struct State {
    char pad[0xdcc4];
    InlineState *inliner;
    char pad_dcc8[0xead8 - 0xdcc8];
    unsigned count;
    char pad_eadc[0xeb4c - 0xeadc];
    unsigned short branchCost;
    short field_eb4e;
    unsigned short selectCost;
    char pad_eb52[0x10734 - 0xeb52];
    int mode;
};
// The start of the thread's block; the state stands 8 bytes in.
struct ThreadBlock {
    int field_0[2];
    State state;
};
__declspec(thread) ThreadBlock tls_0;
extern const unsigned char TupCCInverse[];
#pragma pack(push, 4)
struct tagFBVNEXTPOS {
    void *word;
    unsigned __int64 remaining;
    unsigned index;
    tagBV *vector;
};
#pragma pack(pop)
void FbvSetBit(tagBV *, unsigned long);
unsigned long FbvNextEx(tagBV *, tagFBVNEXTPOS *);
tagBLOCK *FgFindBlock2(int, tagBLOCK *);
tagBLOCK *FgFindBlock(int);
tagSYM *SSGetBESym(tagSYMBOL *);
char *getmem(unsigned, unsigned);
int InlParamBasedSrc(Tuple *, Tuple *, tagSYM **, int *);
int InlParamBasedLeafHelper(Tuple *, Tuple *, tagSYM **, int *);
CMPARR *InlNewParamCmpTable(tagPARAMCMPLIST *, unsigned short);

// The matched body, from src/tuple/queries.cpp: the caller keeps the kind in dl over the call.
__declspec(noinline) Tuple *Tuple::FindPrev(Tuple *t, unsigned char kind)
{
    while ((t = t->prev) != 0 && t->kind != kind)
        ;
    return t;
}

// Whether a value is made of one formal and constants. Neither function keeps the addresses it is given.
__declspec(noinline) int InlParamBasedLeafHelper(Tuple *leaf, Tuple *where, tagSYM **formal, int *isBased)
{
    unsigned char kind = leaf->kind;
    *isBased = 0;
    if ((1 << kind) & 6) {
        tagSYM *sym = leaf->sym;
        if (sym->kind == 5) {
            tagSYM *known = *formal;
            if (known)
                return known == sym;
            *formal = sym;
            *isBased = 1;
            return 1;
        }
        Tuple *def;
        if (leaf->sym->def)
            def = leaf->sym->def;
        else
            def = Tuple::FindDefSymBBLimited(where, sym, 0, 0);
        if (!def)
            return 0;
        switch (def->opcode) {
        case 0x510: case 0x515: case 0x516: {
            int based;
            return InlParamBasedLeafHelper(def->src, def, formal, &based);
        }
        case 0x52c: case 0x52d: case 0x52e: case 0x530: case 0x531: case 0x532: case 0x533: case 0x534: case 0x535:
        case 0x537: {
            int left, right;
            if (!InlParamBasedLeafHelper(def->src, def, formal, &left))
                return 0;
            return InlParamBasedLeafHelper(def->src->next, def, formal, &right) != 0;
        }
        }
        return 0;
    }
    if (kind == 7 || kind == 8)
        return 1;
    return 0;
}

__declspec(noinline) int InlParamBasedSrc(Tuple *a, Tuple *b, tagSYM **symOut, int *out)
{
    int result = 0;
    *symOut = (tagSYM *)result;
    if (InlParamBasedLeafHelper(a, b, symOut, out)) {
        if (*symOut)
            result = 1;
    }
    return result;
}

static __forceinline bool SymsOverlap(tagSYM *a, tagSYM *b)
{
    return a == b || (a->root == b->root && a->offset < b->size + b->offset && b->offset < a->size + a->offset);
}

// The instruction after `t` that reads its destination; `use` gets the operand.
__declspec(noinline) Tuple *Tuple::FindUse(Tuple *t, Tuple **use)
{
    tagSYM *sym = t->dst->sym;
    Tuple *u;
    for (u = t->next; ; u = u->next) {
        if (!u) {
            u = 0;
            break;
        }
        if (u->flags & 1) {
            Tuple *src = u->src;
            if (!src)
                continue;
            do {
                if (((1 << src->kind) & 6) && SymsOverlap(src->sym, sym))
                    break;
                src = src->next;
            } while (src);
            if (src) {
                if (use)
                    *use = src;
                break;
            }
        } else if (((1 << u->kind) & 6) && SymsOverlap(u->sym, sym)) {
            if (use)
                *use = u;
            u = 0;
            break;
        }
    }
    return u;
}

// The search is inline in this copy of FindDef: as a chain of calls the link does not see through it.
__forceinline Tuple *Tuple::FindDstSym(Tuple *t, tagSYM *sym)
{
    for (Tuple *dst = t->dst; dst; dst = dst->next)
        if (((1 << dst->kind) & 6) && SymsOverlap(dst->sym, sym))
            return dst;
    return 0;
}
__forceinline Tuple *Tuple::FindDefSym(Tuple *t, tagSYM *sym, Tuple **out)
{
    for (t = t->prev; t; t = t->prev) {
        if (!(t->flags & 1))
            continue;
        Tuple *dst = FindDstSym(t, sym);
        if (dst) {
            if (out)
                *out = dst;
            return t;
        }
    }
    return 0;
}
__declspec(noinline) Tuple *Tuple::FindDef(Tuple *t, Tuple *leaf, Tuple **out)
{
    return FindDefSym(t, leaf->sym, out);
}

// FgFindBlock2, which the original has inline in the loop.
static __forceinline tagBLOCK *BlockFrom(int number, tagBLOCK *hint)
{
    while (hint && hint->number != number) {
        if (hint->number > number) {
            hint = 0;
            break;
        }
        hint = hint->next;
    }
    if (!hint)
        hint = FgFindBlock(number);
    return hint;
}

// Not in the original's file: with one caller the link would fold the kind into FindPrev.
Tuple *PreviousLabel(Tuple *t)
{
    return Tuple::FindPrev(t, 0x11);
}

static __forceinline tagPARAMCMPLIST *NewComparison()
{
    return (tagPARAMCMPLIST *)getmem(8, sizeof(tagPARAMCMPLIST));
}

// Where the original computes the state's address anew, it is read through this; elsewhere tls_0 directly.
static __forceinline State *ThreadState()
{
    State *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

// Read through a function where the original has the kind in a register before the compare.
static __forceinline unsigned char KindOf(const Tuple *t) { return t->kind; }

// Reads the 64-bit value and its low half apart; the original compares the two low halves.
static __forceinline bool FitsInt(const Tuple *t)
{
    union { __int64 all; int low; } value;
    value.all = t->value64;
    int low = (int)t->value64;
    return value.low == low;
}

// Two returns: the result goes through a variable, and the flags byte is then read once for the next bit.
static __forceinline int IsIntegral(unsigned type)
{
    if ((type & 0x1f000) == 0x1000)
        return 1;
    return 0;
}

static __forceinline int IsFormal(const Tuple *t)
{
    return t->HasSym() && t->sym->kind == 5;
}

// The assertions make c2 read these again at each use, as the original does. BlockOf needs none.
static __forceinline Tuple *DefOf(const tagSYM *sym) { __assume(sym != 0); return sym->def; }
static __forceinline Tuple *NextOf(const Tuple *t) { __assume(t != 0); return t->next; }
static __forceinline tagBLOCK *BlockOf(const Tuple *label) { return label->block; }

// The address a store goes through; `indexed` is set when it is a formal plus a constant.
static __forceinline Tuple *StoreAddress(Tuple *addr, int &indexed)
{
    if (addr && addr->HasSym() && addr->sym->def) {
        Tuple *def = DefOf(addr->sym);
        if (def->opcode == 0x52c && def->src->IsKind(0x1e) && KindOf(def->src->next) == 7) {
            indexed = 1;
            addr = def->src;
        } else {
            addr = 0;
        }
    }
    return addr;
}

static __forceinline void CountStore(Tuple *dst, Tuple *src, Tuple *params)
{
    if (dst->kind != 6)
        return;
    if (!src->IsKind(0x180) && !src->IsKind(0x18) && !IsFormal(src))
        return;
    int indexed = 0;
    Tuple *addr = StoreAddress(dst->src, indexed);
    if (!addr || !addr->IsKind(0x1e) || addr->kind == 4)
        return;
    tagSYM *sym = addr->sym;
    if (sym->kind != 5)
        return;
    if (ThreadState()->inliner->symbol && sym->root == SSGetBESym(ThreadState()->inliner->symbol)->root)
        return;
    if (Tuple::GetParameterNumber(params, addr) == 1)
        tls_0.state.inliner->func->stats->stores += (unsigned short)(indexed + 1);
}

// @ 0x10083ba0 forced 0,1,2,3,4,5,6,7,46,47,48,49,93,97,98,99,100,103,104,105,106,109,110,111,133,134,135,136,137,138,139,140,141,142,144,107,108,112,113,114,115,116,117,118,119,125,126,127,128,129,131,132,8,9,11,12,13,14,94,95,96,147,149,150,151,152,101,102~,10,15,16,17,18,23,24,25,27,29,31,33,36,37,38,40,44,45,148,19,20,21,22,39,50,41,43,120,124,26,146,51,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,78,80,81,82,83,84,86,87,88,89,90,91,34,35,28,42,121,122,123,77,79,130,32,52,85/30,53,54,55,56,57,58,59,92,143,145; frame align on; reg _addr$1 ecx
unsigned InlCollectBlockCmpInfo(tagFUNC *func, tagBLOCK *root, Tuple *params,
                               CMPARR **table, unsigned short *size, unsigned short *total, unsigned *effects)
{
    unsigned cost = 0;
    unsigned comparisons = 0;
    tagPARAMCMPLIST *list = 0;
    tagFBVNEXTPOS pos;
    tagPARAMCMPLIST *entry;                    // a comparison, or the first case of a switch
    FbvSetBit(root->blocks, root->number);
    unsigned long bit = FbvNextEx(root->blocks, &pos);
    if (bit != -1UL) {
        tagBLOCK *block = FgFindBlock2(bit, root);
        for (;;) {
            if (!(block->flags & 1)) {
                block->flags |= 1;
                for (Tuple *t = block->first->next; t != block->last; t = t->next) {
                    if (!(t->flags & 1))
                        continue;
                    // One pass: `break` leaves out the count of calls through a formal.
                    do {
                        if (t->opcode == 0x53d) {
                            tagSYM *sym = 0;
                            int invert;
                            int swapped;
                            Tuple *other;
                            if (t->src->HasSym() && InlParamBasedSrc(t->src, t, &sym, &invert)) {
                                other = t->src->next;
                                swapped = 0;
                            } else {
                                if (!NextOf(t->src)->HasSym() || !InlParamBasedSrc(NextOf(t->src), t, &sym, &invert))
                                    break;
                                other = t->src;
                                swapped = 1;
                            }
                            if (sym->root->flags & 1)
                                break;
                            int literal;
                            if (KindOf(other) == 7 && FitsInt(other)) {
                                literal = 1;
                            } else {
                                if (!IsFormal(other) || (other->sym->root->flags & 1))
                                    break;
                                literal = 0;
                            }
                            int param = Tuple::GetParameterNumberFromSym(params, sym);
                            if (param == -1)
                                break;
                            Tuple *useOperand;
                            Tuple *use = Tuple::FindUse(t, &useOperand);
                            ++comparisons;
                            entry = NewComparison();
                            entry->next = list;
                            entry->cmp.parameter = (unsigned char)param;
                            entry->cmp.integral = IsIntegral(t->type);
                            list = entry;
                            if (literal) {
                                entry->cmp.value = other->value;
                                entry->cmp.constant = 1;
                            } else {
                                entry->cmp.other = (unsigned char)Tuple::GetParameterNumber(params, other);
                            }
                            if (use->kind == 0x10) {
                                entry->cmp.condition = use->cc;
                                entry->cmp.otherCost = entry->cmp.takenCost = ThreadState()->selectCost;
                            } else {
                                entry->cmp.condition = use->condition & 31;
                                entry->label = use->src->labelInfo->label;
                                if (tls_0.state.mode == 1) {
                                    Profile *p = use->profile;
                                    entry->cmp.field_7 = p->id;
                                    entry->cmp.field_b = p->index;
                                    p->flags |= 0x800;
                                }
                                tagBLOCK *target = entry->label->block;
                                if (target->number <= block->number) {
                                    entry->cmp.backward = 1;
                                    entry->cmp.otherCost = entry->cmp.takenCost = tls_0.state.branchCost;
                                } else {
                                    if (block->depth) {
                                        entry->cmp.loop = 1;
                                        if (block->depth > 1)
                                            entry->cmp.backward = 1;
                                    }
                                    unsigned n = InlCollectBlockCmpInfo(func, BlockOf(use->next), params,
                                                                        &entry->cmp.fallthrough, &entry->cmp.otherCount,
                                                                        total, effects);
                                    cost += n;
                                    entry->cmp.otherCost = (unsigned short)(tls_0.state.branchCost + n);
                                    Tuple *prev = Tuple::FindPrevInstr(entry->label);
                                    if (!prev || !Tuple::HasFallThrough(prev)) {
                                        n = InlCollectBlockCmpInfo(func, target, params, &entry->cmp.taken,
                                                                   &entry->cmp.takenCount, total, effects);
                                        entry->cmp.takenCost = (unsigned short)(tls_0.state.branchCost + n);
                                        cost += n;
                                    } else {
                                        entry->cmp.takenCost = 2;
                                    }
                                    if (!invert) {
                                        entry->cmp.otherCost = entry->cmp.takenCost =
                                            entry->cmp.takenCost < entry->cmp.otherCost ? entry->cmp.takenCost
                                                                                        : entry->cmp.otherCost;
                                    }
                                }
                            }
                            if (swapped)
                                entry->cmp.condition = TupCCInverse[entry->cmp.condition];
                        } else if (t->opcode != 0x550) {
                            Tuple *dst = t->dst;
                            if (dst && IsFormal(dst))
                                dst->sym->root->flags |= 1;
                        } else {
                            Tuple *src = t->src;
                            int offset = 0;
                            Profile *profile;
                            if (tls_0.state.mode == 1) {
                                Tuple *p = t;
                                do {
                                    p = Tuple::FindPrev(p, 0x14);
                                } while (p && (p->kind != 0x14 || p->opcode != 0x58f ||
                                               (p->profile->kind != 9 && p->profile->kind != 5)));
                                profile = p->profile;
                                if (profile->kind == 9 && (profile->marks & 1))
                                    break;
                            }
                            if (src->HasSym() && src->sym->kind == 3 && !src->sym->def) {
                                Tuple *defOperand;
                                Tuple *addr = Tuple::FindDef(t, src, &defOperand)->src;
                                if (addr && addr->kind == 5) {
                                    offset = addr->offset;
                                    src = addr->src;
                                }
                            }
                            // One pass again: `break` leaves the switch, not the instruction.
                            do {
                                if (!src || !IsFormal(src))
                                    break;
                                int param = Tuple::GetParameterNumber(params, src);
                                if (param == -1)
                                    break;
                                unsigned casesCost = 0;
                                unsigned fallback = 0;
                                tagPARAMCMPLIST *current;
                                tagPARAMCMPLIST *last = 0;
                                unsigned n;
                                for (CaseRange *range = t->cases; range; range = range->next) {
                                    unsigned value = range->low;
                                    int adjusted = (int)value - offset;
                                    for (;;) {
                                        current = NewComparison();
                                        if (value == range->low) {
                                            n = InlCollectBlockCmpInfo(func, BlockOf(range->target), params,
                                                                       &current->cmp.taken, &current->cmp.takenCount,
                                                                       total, effects);
                                            cost += n;
                                            casesCost += n;
                                        }
                                        current->cmp.constant = 1;
                                        current->cmp.integral = 1;
                                        current->cmp.takenCost = 0;
                                        current->cmp.otherCost = (unsigned short)n;
                                        current->cmp.condition = 1;
                                        current->cmp.parameter = (unsigned char)param;
                                        current->cmp.value = adjusted;
                                        if (last) {
                                            last->childCount = 1;
                                            last->child = current;
                                            ++*total;
                                        } else {
                                            ++comparisons;
                                            entry = current;
                                            current->next = list;
                                            list = current;
                                        }
                                        last = current;
                                        if (value >= range->high)
                                            break;
                                        ++value;
                                        ++adjusted;
                                    }
                                }
                                if (t->fallback && last) {
                                    fallback = InlCollectBlockCmpInfo(func, BlockOf(t->fallback), params,
                                                                      &last->cmp.fallthrough, &last->cmp.otherCount,
                                                                      total, effects);
                                    cost += fallback;
                                    casesCost += fallback;
                                }
                                if (last)
                                    last->cmp.takenCost = (unsigned short)(casesCost - fallback);
                                for (tagPARAMCMPLIST *p = entry; p; p = p->child)
                                    p->cmp.otherCost = (unsigned short)(casesCost - p->cmp.otherCost);
                                if (tls_0.state.mode == 1) {
                                    entry->cmp.field_7 = profile->id;
                                    entry->cmp.field_b = -1;
                                    profile->marks |= 1;
                                }
                            } while (0);
                        }
                        if (t->kind != 0xe || !IsFormal(t->src))
                            break;
                        ++ThreadState()->inliner->func->stats->calls;
                    } while (0);
                    if (!(t->flags & 1))
                        continue;
                    if (t->kind != 0xf || !t->next || KindOf(t->next) != 0x11) {
                        ++ThreadState()->count;
                        ++cost;
                    }
                    if (KindOf(t) == 0x11 || KindOf(t) == 0x13 || (KindOf(t) == 0xe && Tuple::QueryCallSideEffect(t)))
                        *effects = 1;
                    if (*tls_0.state.inliner->entry != root)
                        continue;
                    if (cost >= 450) {
                        *table = 0;
                        *size = 0;
                        tls_0.state.count = 9000;
                        return 0;
                    }
                    Tuple *dst = t->dst, *src = t->src;
                    if (t->opcode == 0x510)
                        CountStore(dst, src, params);
                }
            }
            bit = FbvNextEx(0, &pos);
            if (bit == -1UL)
                break;
            block = BlockFrom(bit, block);
        }
    }
    unsigned short count = (unsigned short)comparisons;
    if (count)
        *table = InlNewParamCmpTable(list, count);
    else
        *table = 0;
    *total += count;
    *size = count;
    return cost;
}
