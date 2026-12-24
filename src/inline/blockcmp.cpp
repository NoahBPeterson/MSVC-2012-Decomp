// Collect parameter comparisons and the instruction costs of their successors.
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
    char pad_1c[0x1c];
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
    void *vtable;
    Tuple *next;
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
    static int HasFallThrough(Tuple *);

    // The mask is kept in a local and returned by value: that keeps the original's `and eax, 6`.
    __forceinline int IsKind(unsigned mask) const
    {
        unsigned char k = kind;
        __assume(this != 0);
        int bit = (1 << k) & mask;
        if (!bit)
            return 0;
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
extern __declspec(thread) State tls_8;
extern const unsigned char TupCCInverse[];
struct tagFBVNEXTPOS { unsigned field_0, field_4; };
void FbvSetBit(tagBV *, unsigned long);
unsigned long FbvNextEx(tagBV *, tagFBVNEXTPOS *);
tagBLOCK *FgFindBlock2(int, tagBLOCK *);
tagBLOCK *FgFindBlock(int);
tagSYM *SSGetBESym(tagSYMBOL *);
char *getmem(unsigned, unsigned);
int InlParamBasedSrc(Tuple *, Tuple *, tagSYM **, int *);
CMPARR *InlNewParamCmpTable(tagPARAMCMPLIST *, unsigned short);

static __forceinline tagPARAMCMPLIST *NewComparison()
{
    return (tagPARAMCMPLIST *)getmem(8, sizeof(tagPARAMCMPLIST));
}

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
static __forceinline State *ThreadState()
{
    State *state = &tls_8;
    __assume(state != 0);
    return state;
}

// The assertion between the read and its use keeps the kind in a register.
static __forceinline unsigned char KindOf(const Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// Reads the 64-bit value and its low half apart; the original compares the two low halves.
static __forceinline bool FitsInt(const Tuple *t)
{
    union { __int64 all; int low; } value;
    value.all = t->value64;
    int low = (int)t->value64;
    return value.low == low;
}

static __forceinline int IsFormal(const Tuple *t)
{
    return t->HasSym() && t->sym->kind == 5;
}

// These are read again at each use, as the original does.
static __forceinline Tuple *DefOf(const tagSYM *sym) { __assume(sym != 0); return sym->def; }
static __forceinline tagSYMBOL *SymbolOf(const InlineState *inliner) { __assume(inliner != 0); return inliner->symbol; }

// The address a store goes through; `indexed` is set when it is a formal plus a constant.
static __forceinline Tuple *StoreAddress(Tuple *addr, int &indexed)
{
    if (addr && addr->HasSym() && DefOf(addr->sym)) {
        Tuple *def = DefOf(addr->sym);
        if (def->opcode != 0x52c || !def->src->IsKind(0x1e) || KindOf(def->src->next) != 7)
            return 0;
        indexed = 1;
        return def->src;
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
    if (SymbolOf(tls_8.inliner) && SSGetBESym(SymbolOf(tls_8.inliner))->root == sym->root)
        return;
    if (Tuple::GetParameterNumber(params, addr) == 1)
        tls_8.inliner->func->stats->stores += (unsigned short)(indexed + 1);
}

// @ 0x10083ba0 open 90% frame: the original has an 8-aligned frame (frame align on), which changes registers and slots throughout; with it and register lines 280 instructions still differ, and the block order; the original writes the constant 1 out again at more places. It compares a register with itself for the literal, which only a 64-bit read gives, and it reads def and symbol again after their tests (the accessors). The logic agrees branch by branch. With frame align on and 21 register and priority lines the count of differing instructions (both sides) falls from 300 to 178; fit finds nothing. The measured counts (65 of 97 branches mapped by c2count.py) make c2 compile it for speed, which the original is not, and give nothing with speed off; as in GetInlineCandidates (0x100bba70) they would have to be mapped by hand, with a line for each helper
unsigned InlCollectBlockCmpInfo(tagFUNC *func, tagBLOCK *root, Tuple *params,
                               CMPARR **table, unsigned short *size, unsigned short *total, unsigned *effects)
{
    unsigned cost = 0;
    unsigned comparisons = 0;
    tagPARAMCMPLIST *list = 0;
    tagFBVNEXTPOS pos;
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
                                if (!t->src->next->HasSym() || !InlParamBasedSrc(t->src->next, t, &sym, &invert))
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
                            Tuple *operand;
                            Tuple *use = Tuple::FindUse(t, &operand);
                            ++comparisons;
                            tagPARAMCMPLIST *entry = NewComparison();
                            entry->next = list;
                            entry->cmp.parameter = (unsigned char)param;
                            entry->cmp.integral = !((t->type & 0x1f000) - 0x1000);
                            list = entry;
                            if (literal) {
                                entry->cmp.constant = 1;
                                entry->cmp.value = other->value;
                            } else {
                                entry->cmp.other = (unsigned char)Tuple::GetParameterNumber(params, other);
                            }
                            if (use->kind == 0x10) {
                                entry->cmp.condition = use->cc;
                                entry->cmp.takenCost = entry->cmp.otherCost = ThreadState()->selectCost;
                            } else {
                                entry->cmp.condition = use->condition & 31;
                                entry->label = use->src->labelInfo->label;
                                if (tls_8.mode == 1) {
                                    Profile *p = use->profile;
                                    entry->cmp.field_7 = p->id;
                                    entry->cmp.field_b = p->index;
                                    p->flags |= 0x800;
                                }
                                tagBLOCK *target = entry->label->block;
                                if (target->number <= block->number) {
                                    entry->cmp.backward = 1;
                                    entry->cmp.takenCost = entry->cmp.otherCost = tls_8.branchCost;
                                } else {
                                    if (block->depth) {
                                        entry->cmp.loop = 1;
                                        if (block->depth > 1)
                                            entry->cmp.backward = 1;
                                    }
                                    unsigned n = InlCollectBlockCmpInfo(func, use->next->block, params,
                                                                        &entry->cmp.fallthrough, &entry->cmp.otherCount,
                                                                        total, effects);
                                    cost += n;
                                    entry->cmp.otherCost = (unsigned short)(tls_8.branchCost + n);
                                    Tuple *prev = Tuple::FindPrevInstr(entry->label);
                                    if (!prev || !Tuple::HasFallThrough(prev)) {
                                        n = InlCollectBlockCmpInfo(func, target, params, &entry->cmp.taken,
                                                                   &entry->cmp.takenCount, total, effects);
                                        cost += n;
                                        entry->cmp.takenCost = (unsigned short)(tls_8.branchCost + n);
                                    } else {
                                        entry->cmp.takenCost = 2;
                                    }
                                    if (!invert) {
                                        _ReadWriteBarrier();
                                        entry->cmp.takenCost = entry->cmp.otherCost =
                                            entry->cmp.takenCost < entry->cmp.otherCost ? entry->cmp.takenCost
                                                                                        : entry->cmp.otherCost;
                                    }
                                }
                            }
                            if (swapped)
                                entry->cmp.condition = TupCCInverse[entry->cmp.condition];
                        } else if (t->opcode == 0x550) {
                            Tuple *src = t->src;
                            int offset = 0;
                            Profile *profile;
                            if (tls_8.mode == 1) {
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
                                Tuple *operand;
                                Tuple *addr = Tuple::FindDef(t, src, &operand)->src;
                                if (addr && addr->kind == 5) {
                                    offset = addr->offset;
                                    src = addr->src;
                                }
                            }
                            if (src && IsFormal(src)) {
                                int param = Tuple::GetParameterNumber(params, src);
                                if (param != -1) {
                                    unsigned casesCost = 0;
                                    unsigned fallback = 0;
                                    tagPARAMCMPLIST *head = 0;
                                    tagPARAMCMPLIST *last = 0;
                                    unsigned n;
                                    for (CaseRange *range = t->cases; range; range = range->next) {
                                        unsigned value = range->low;
                                        int adjusted = (int)value - offset;
                                        for (;;) {
                                            tagPARAMCMPLIST *entry = NewComparison();
                                            if (value == range->low) {
                                                n = InlCollectBlockCmpInfo(func, range->target->block, params,
                                                                           &entry->cmp.taken, &entry->cmp.takenCount,
                                                                           total, effects);
                                                cost += n;
                                                casesCost += n;
                                            }
                                            entry->cmp.constant = 1;
                                            entry->cmp.integral = 1;
                                            entry->cmp.takenCost = 0;
                                            entry->cmp.otherCost = (unsigned short)n;
                                            entry->cmp.condition = 1;
                                            entry->cmp.parameter = (unsigned char)param;
                                            entry->cmp.value = adjusted;
                                            if (last) {
                                                last->childCount = 1;
                                                last->child = entry;
                                                ++*total;
                                            } else {
                                                ++comparisons;
                                                head = entry;
                                                entry->next = list;
                                                list = entry;
                                            }
                                            last = entry;
                                            if (value >= range->high)
                                                break;
                                            ++value;
                                            ++adjusted;
                                        }
                                    }
                                    if (t->fallback && last) {
                                        fallback = InlCollectBlockCmpInfo(func, t->fallback->block, params,
                                                                          &last->cmp.fallthrough, &last->cmp.otherCount,
                                                                          total, effects);
                                        cost += fallback;
                                        casesCost += fallback;
                                    }
                                    if (last)
                                        last->cmp.takenCost = (unsigned short)(casesCost - fallback);
                                    for (tagPARAMCMPLIST *p = head; p; p = p->child)
                                        p->cmp.otherCost = (unsigned short)(casesCost - p->cmp.otherCost);
                                    if (tls_8.mode == 1) {
                                        head->cmp.field_b = -1;
                                        head->cmp.field_7 = profile->id;
                                        profile->marks |= 1;
                                    }
                                }
                            }
                        } else {
                            Tuple *dst = t->dst;
                            if (dst && IsFormal(dst))
                                dst->sym->root->flags |= 1;
                        }
                        if (t->kind == 0xe && IsFormal(t->src))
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
                    if (*tls_8.inliner->entry != root)
                        continue;
                    if (cost >= 450) {
                        *table = 0;
                        *size = 0;
                        tls_8.count = 9000;
                        return 0;
                    }
                    if (t->opcode == 0x510)
                        CountStore(t->dst, t->src, params);
                }
            }
            bit = FbvNextEx(0, &pos);
            if (bit == -1UL)
                break;
            while (block) {
                if (block->number == (int)bit)
                    break;
                if (block->number > (int)bit) {
                    block = 0;
                    break;
                }
                block = block->next;
            }
            if (!block)
                block = FgFindBlock(bit);
        }
    }
    unsigned short count = (unsigned short)comparisons;
    *table = count ? InlNewParamCmpTable(list, count) : 0;
    *total += count;
    *size = count;
    return cost;
}
