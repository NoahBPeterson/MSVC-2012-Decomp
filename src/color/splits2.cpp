// build: ltcg /Zc:wchar_t-
// Splitting live ranges in the old register allocator. Scan instructions backward to
// find pressure peaks, then put additional splits on control-flow boundaries.
enum GLOBREGLASS_ENUM { GLOBREGLASS_I, GLOBREGLASS_F };
enum tagMEMPOOL { MEMPOOL_9 = 9 };
class Tuple;
struct tagBV { void *head; unsigned char pool; };
struct tagBLOCK;
struct tagFUNC {
    char pad[8];
    tagBLOCK **blocks;
    char pad_c[0x3c];
    unsigned baseLine;
};
struct tagARC {
    tagARC *nextSucc, *nextPred;
    tagBLOCK *from, *to;
};
struct tagCOBLOCKLIST {
    tagCOBLOCKLIST *next;
    int field_4;
    tagBLOCK *block;
};
struct tagBLOCK {
    tagBLOCK *next, *prev;
    tagARC *pred, *succ;
    char pad_10[8];
    unsigned flags;                               // 0x18
    Tuple *first, *last;
    char pad_24[0x14];
    int group;                                    // 0x38
    union { int visited; tagBLOCK *workNext; };    // 0x3c
    char pad_40[4];
    tagBV *physOut;                               // 0x44
    tagBV *liveIn;                                // 0x48
    tagBV *liveOut;                               // 0x4c
    tagBV *live;                                  // 0x50
    tagBV *physUsed;                              // 0x54
};
struct tagSYM {
    char pad[8];
    unsigned char kind, flags;
    char pad_a[2];
    tagSYM *root;                                 // 0xc
    int benefit;                                  // 0x10
    tagSYM *assigned;                             // 0x14
    Tuple *field_18;
    int field_1c;
    unsigned long number;                         // 0x20
    char pad_24[8];
    tagBLOCK *first, *last;                        // 0x2c, 0x30
    char pad_34[0xc];
    Tuple *def;                                   // 0x40
    char pad_44[0x18];
    Tuple *useInstr, *use;                        // 0x5c, 0x60
};
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &t) : bits(t.bits) {}
    static bool EquivType(const TupleType &, const TupleType &);
    unsigned short Size() const { return bits & 0xfff; }
    unsigned BaseType() const { return (bits >> 12) & 31; }
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char pad_e[2];
    TupleType type;
    int field_14;
    Tuple *prev;
    unsigned flags2;
    unsigned short line;
    short field_22;
    union { tagSYM *sym; tagBV *set; unsigned char split; };    // 0x24
    union { tagSYM *reg; tagBV *splitSet; };               // 0x28
    int field_2c;
    Tuple *src, *dst;
    static void Free(Tuple *);
    static void Remove(Tuple *, int);
    static Tuple *MakeExcept(unsigned long, TupleType);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
};
struct tagDEFLIST {
    tagDEFLIST *next;
    union { Tuple *instr; tagBV *used; };
};
extern const int RegClass[];
// The thread's state starts at offset 8 of its block. The standalone link shows offsets in the block, so the block is
// laid out here as in the original. The offsets below count from the start of the block.
struct SplitState {
    char pad_8[0xca00];
    tagCOBLOCKLIST *freeBlocks;                   // 0xca08
    char pad_ca0c[0xc];
    int blockCount;                               // 0xca18
    char pad_ca1c[0xda28 - 0xca1c];
    tagBV *copyRegs;                              // 0xda28
    tagDEFLIST *copyDefs;                         // 0xda2c
    char pad_da30[0xdcb0 - 0xda30];
    unsigned absoluteLine;                        // 0xdcb0
    char pad_dcb4[0xdcbc - 0xdcb4];
    unsigned relativeLine;                        // 0xdcbc
    char pad_dcc0[0x115e0 - 0xdcc0];
    tagBV *regs[2];                               // 0x115e0: registers of each class
};
struct ThreadBlock {
    int field_0[2];
    SplitState state;
};
__declspec(thread) ThreadBlock tls_0;
#define tlsState tls_0.state

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvCopy(tagBV *, tagBV *);
void SbvAnd(tagBV *, tagBV *);
unsigned long SbvCount(tagBV *);
void SbvClrBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void SbvOr(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);
void SbvFree(tagBV *);
unsigned long SbvNext(tagBV *);

// The queries below have their matched bodies in bitvect, regasg and color/lists.cpp. They only read memory: the link
// knows it, so the code here keeps an operand's flags in a register over these calls.
struct SparseWord {                                       // a node of a sparse bit vector
    unsigned long firstBit;
    unsigned long bits[2];
    SparseWord *next;
};
extern const unsigned long BIT_masks[][2];

__declspec(noinline) unsigned char SbvTestBit(tagBV *bv, unsigned long bit)
{
    SparseWord *n = (SparseWord *)bv->head;
    while (n && n->firstBit < (bit & ~63))
        n = n->next;
    if (!n || n->firstBit != (bit & ~63))
        return 0;
    return ((n->bits[0] & BIT_masks[bit & 63][0]) | (n->bits[1] & BIT_masks[bit & 63][1])) != 0;
}

__declspec(noinline) Tuple *RegFindInDstList(tagSYM *sym, Tuple *t)
{
    for (Tuple *u = t->dst; u; u = u->next)
        if (u->kind == 1 && u->reg == sym)
            return u;
    return 0;
}

Tuple *RegFindInSrcList(tagSYM *, Tuple *);

// Does a later operand of the list use a part of the same register?
__declspec(noinline) int RegUsedAgain(Tuple *t)
{
    tagSYM *root = t->reg->root;
    while (t = t->next) {
        if (t->kind != 1)
            continue;
        if (t->reg->root != root)
            continue;
        if (t->sym->kind != 1)
            return 1;
    }
    return 0;
}

__declspec(noinline) int UsedAgain(Tuple *t)
{
    tagSYM *sym = t->reg;
    for (t = t->next; t; t = t->next)
        if (t->kind == 1 && t->reg == sym)
            return 1;
    return 0;
}
// As in spillcosts.cpp and rewrite.cpp. The link can drop the unused arguments.
extern const TupleType g_103e7370, g_103e736c, g_103e7368;
static bool CopyOperandType(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) || TupleType::EquivType(type, g_103e7368))
        return true;
    unsigned kind = type.BaseType();
    return kind >= 12 && kind <= 14 && type.Size() <= 16;
}

// Ignores its second argument. Its callers rely on that.
__declspec(noinline) int __fastcall MscIsTupCopy(Tuple *t, int)
{
    switch (t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x32b: case 0x344: case 0x345:
        return 1;
    case 0x151: case 0x33c:
        if (!CopyOperandType(t->src->type) || !CopyOperandType(t->dst->type))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        return t->type.Size() < 16;
    default:
        return 0;
    }
}

__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

int CanColorPseudoreg(Tuple *, tagSYM *, tagSYM *);
void SubsumePseudos(tagFUNC *, tagDEFLIST *);
tagSYM *ColGetGlobreg(unsigned long);
tagDEFLIST *ColGetNewDefList();
void ColFreeDefLists(tagDEFLIST *);
tagSYM *SpillPseudo(tagFUNC *, GLOBREGLASS_ENUM, Tuple *, tagBV *);
Tuple *GrgChangeRegToImmed(Tuple *, Tuple *, tagSYM *);
Tuple *ColMakeSplitPoint(Tuple *, tagBV *, tagBV *, tagBV *);
void assert(const unsigned short *, int);

// ProcessFoldableDefs (0x101bae30, color/misc.cpp) never reads `sym`; the whole-program link knows it, so
// InsertSplitPoints does not load edx for the call.
__declspec(noinline) tagBV *ProcessFoldableDefs(tagDEFLIST *defs, tagSYM *)
{
    if (defs)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\colormd.c", 0x1bd);
    return 0;
}

static __forceinline tagBV *NewSet()
{
    tagBV *bv = BvAllocPbv(MEMPOOL_9);
    bv->pool = 9;
    return bv;
}
static __forceinline void AddDef(tagDEFLIST *&list, Tuple *t)
{
    tagDEFLIST *node = ColGetNewDefList();
    node->next = list;
    node->instr = t;
    list = node;
}

// Fields read through accessors that say something about the value. The compiler does not merge such a read with
// others, and compares it in a register.
static __forceinline unsigned short LineOf(Tuple *t)
{
    __assume(t->flags & 1);
    return t->line;
}
static __forceinline unsigned char KindOf(Tuple *t) { return t->kind; }
static __forceinline Tuple *NextOf(Tuple *t)
{
    __assume(t != 0);
    return t->next;
}
static __forceinline Tuple *PrevOf(Tuple *t)
{
    __assume(t != 0);
    return t->prev;
}
static __forceinline tagBV *SplitSetOf(Tuple *t)
{
    __assume(t->kind == 0x1b);
    return t->splitSet;
}
static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    tlsState.relativeLine = LineOf(t);
    if (LineOf(t))
        tlsState.absoluteLine = LineOf(t) + func->baseLine;
}
static __forceinline tagSYM *RegOf(Tuple *opr)
{
    __assume(opr->kind == 1);
    return opr->reg;
}
static __forceinline tagSYM *RootOf(tagSYM *reg)
{
    __assume(reg->kind == 1);
    return reg->root;
}
static __forceinline unsigned long NumberOf(tagSYM *reg)
{
    __assume(reg->kind == 1);
    return reg->number;
}
static __forceinline bool IsPhysreg(Tuple *opr) { return KindOf(opr) == 1 && opr->reg->kind == 1; }
static __forceinline bool IsGlobreg(Tuple *opr) { return KindOf(opr) == 1 && opr->reg->kind == 2; }
static __forceinline bool IsPseudo(Tuple *opr) { return KindOf(opr) == 1 && opr->reg->kind == 3; }
// Not 0 for the integer types. Returned by value: that keeps the `and`.
static __forceinline int IsIntType(unsigned baseType)
{
    int mask = (1 << baseType) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x101b9240 forced conv ?SpillPseudo@@YIPAUtagSYM@@PAUtagFUNC@@W4GLOBREGLASS_ENUM@@PAVTuple@@PAUtagBV@@@Z dead=3; conv ?SubsumePseudos@@YIXPAUtagFUNC@@PAUtagDEFLIST@@@Z dead=0; reg s1782 eax
tagBV *__fastcall InitialSplitPoints(tagFUNC *func, GLOBREGLASS_ENUM cls, tagBV *candidates, int limit)
{
    tagDEFLIST *copies = 0;
    tagBV *result = NewSet();
    int pseudos = 0, physical = 0;
    tagBV *live = NewSet();
    tagBV *livePseudos = NewSet();

    // The second entry points to the last block. Visit the blocks in reverse layout order.
    for (tagBLOCK *block = func->blocks[1]; block; block = block->prev) {
        SbvCopy(live, block->liveOut);
        SbvAnd(live, candidates);
        for (Tuple *t = block->last; t != block->first; t = t->prev) {
            if (!(t->flags & 1))
                continue;
            SetLine(func, t);
            t->split = 0;
            int defs = 0, uses = 0;

            // Inserting the marker may change the links of the old destination.
            bool redundantLoad = false;
            Tuple *next;
            for (Tuple *dst = t->dst; dst; dst = next) {
                next = dst->next;
                if (dst->kind == 1) {
                    if (RegClass[dst->type.BaseType()] != cls)
                        continue;
                    tagSYM *reg = dst->reg;
                    switch (reg->kind) {
                    case 1:
                        if (!SbvTestBit(tlsState.regs[cls], NumberOf(RootOf(dst->reg))))
                            break;
                        SbvSetBit(block->physUsed, NumberOf(RootOf(dst->reg)));
                        if (dst->sym->kind == 1) {
                            ++defs;
                        } else if (!RegFindInSrcList(dst->reg, t)) {
                            ++defs;
                            --physical;
                            dst->flags2 |= 0x4000;
                        } else {
                            dst->flags2 &= ~0x4000U;
                        }
                        break;
                    case 2: {
                        unsigned long bit = reg->number;
                        if (!SbvTestBit(live, bit)) {
                            Tuple *mark = Tuple::MakeExcept(0x577, dst->type);
                            Tuple::AppendSrc(mark, dst);
                            mark->src->flags2 &= ~15U;
                            mark->src->flags2 |= 0x4000;
                            mark->flags |= 0x10;
                            Tuple::InsertAfter(t, mark);
                            dst->prev = 0;
                        }
                        if (t->opcode == 0x518 && dst->sym->kind == 0xd && SbvTestBit(block->liveIn, bit)) {
                            redundantLoad = true;
                            break;
                        }
                        SbvClrBit(live, bit);
                        if (t->opcode != 0x518) {
                            dst->flags2 &= ~0x20000U;
                            ++defs;
                            if (MscIsTupCopy(t, 0) && IsPseudo(t->src) &&
                                !t->src->next && (IsIntType(t->type.BaseType()) ||
                                t->src->sym->field_18->type.Size() == t->type.Size()) &&
                                !t->dst->next && !SbvTestBit(block->liveIn, bit)) {
                                tagDEFLIST *node = ColGetNewDefList();
                                node->instr = t;
                                node->next = copies;
                                copies = node;
                            }
                        }
                        SbvSetBit(block->live, bit);
                        break;
                    }
                    case 3:
                        dst->flags2 &= ~0x20000U;
                        if (!RegFindInSrcList(reg, t)) {
                            SbvClrBit(livePseudos, reg->number);
                            --pseudos;
                            ++defs;
                            dst->flags2 |= 0x4000;
                        } else {
                            dst->flags2 &= ~0x4000U;
                        }
                        break;
                    default:
                        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\color.c", 0x519);
                        __assume(0);
                    }
                    if (redundantLoad)
                        break;
                } else if (dst->kind == 0xa) {
                    for (unsigned long bit = SbvNext(dst->set); bit != ~0UL; bit = SbvNext(0))
                        if (SbvTestBit(tlsState.regs[cls], bit))
                            ++defs;
                    SbvOr(block->physUsed, dst->set);
                }
            }
            if (redundantLoad) {
                Tuple *dead = t;
                t = dead->next;
                Tuple::Remove(dead, 0);
                continue;
            }

            // Defs and uses need space on opposite sides of this instruction.
            int pressure = physical + pseudos;
            for (Tuple *src = t->src; src; src = src->next) {
                if (src->kind != 1)
                    continue;
                src->flags2 &= ~0x200U;
                src->prev = 0;
                if (RegClass[src->type.BaseType()] != cls)
                    continue;
                tagSYM *reg = src->reg;
                switch (reg->kind) {
                case 1:
                    if (!SbvTestBit(tlsState.regs[cls], NumberOf(RootOf(src->reg))))
                        break;
                    if (src->sym->kind != 1) {
                        Tuple *dst = RegFindInDstList(src->reg, t);
                        if (dst && dst->sym->kind == 3)
                            src->flags2 &= ~0x4000U;
                        else {
                            ++physical;
                            ++uses;
                            src->flags2 |= 0x4000;
                        }
                    } else {
                        SbvSetBit(block->physUsed, NumberOf(RootOf(src->reg)));
                    }
                    break;
                case 2: {
                    src->flags2 &= ~0x20000U;
                    if (UsedAgain(src)) {
                        src->flags2 &= ~0x4000U;
                        break;
                    }
                    unsigned long bit = src->reg->number;
                    if (t->opcode != 0x519 && src->sym->kind != 0xd)
                        ++uses;
                    if (SbvTestBit(live, bit)) {
                        src->flags2 &= ~0x4000U;
                    } else {
                        src->flags2 |= 0x4000;
                        SbvSetBit(live, bit);
                    }
                    if (MscIsTupCopy(t, 0) && src->sym->kind != 0xd && IsPseudo(t->dst) && !t->dst->next &&
                        !t->src->next) {
                        Tuple *use = RegOf(t->dst)->use;
                        if (use->type.Size() <= src->type.Size() && ((use->flags2 & 0x4000) ||
                            ((src->flags2 & 0x4000) && !SbvTestBit(block->liveOut, bit)))) {
                            tagDEFLIST *node = ColGetNewDefList();
                            node->instr = t;
                            node->next = copies;
                            copies = node;
                        }
                    }
                    break;
                }
                case 3:
                    src->flags2 &= ~0x20000U;
                    if (SbvTestBit(livePseudos, reg->number) || RegUsedAgain(src)) {
                        src->flags2 &= ~0x4000U;
                    } else {
                        SbvSetBit(livePseudos, src->reg->number);
                        ++uses;
                        ++pseudos;
                        src->flags2 |= 0x4000;
                    }
                    if (MscIsTupCopy(t, 0) && IsPhysreg(t->dst) &&
                        src == t->src && CanColorPseudoreg(t, src->reg, t->dst->reg->root)) {
                        --pseudos;
                        ++physical;
                    } else {
                        src->reg->useInstr = t;
                        src->reg->use = src;
                    }
                    break;
                default:
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\color.c", 0x638);
                    __assume(0);
                }
            }

            pressure += defs > uses ? defs : uses;
            if (!(t->kind == 0x15 && t->opcode == 0x555) && pressure > limit) {
                int spill = pressure - limit;
                pseudos -= spill;
                pressure -= spill;
                do {
                    tagSYM *reg = SpillPseudo(func, cls, t, livePseudos);
                    SbvClrBit(livePseudos, reg->number);
                } while (--spill);
            }
            if (pressure >= limit) {
                Tuple *point = ColMakeSplitPoint(t, live, 0, 0);
                if (point) {
                    SbvOr(result, point->splitSet);
                    block->flags |= 0x40000;
                }
            }
        }
    }
    SbvFree(live);
    if (copies) {
        SubsumePseudos(func, copies);
        ColFreeDefLists(copies);
    }
    if (!result->head) {
        SbvFree(result);
        return 0;
    }
    for (unsigned long bit = SbvNext(result); bit != ~0UL; bit = SbvNext(0))
        ColGetGlobreg(bit)->flags |= 2;
    return result;
}

void SbvFreeList(tagBV *);
unsigned char SbvAnyCommon(tagBV *, tagBV *);
tagBV *SbvCreateFrom(tagBV *);
Tuple *ColMakeSplitPointOne(Tuple *, unsigned long);
tagCOBLOCKLIST *ColGetNewBlockList();
int BlockSplitsOne(tagSYM *, tagBLOCK *, tagBV *, int, tagBV *);
void BlockSplits(tagBLOCK *, tagSYM *, tagBV *);

static __forceinline void SplitExit(tagBLOCK *block, tagSYM *sym)
{
    if (KindOf(PrevOf(block->last)) == 0x1b)
        SbvSetBit(SplitSetOf(PrevOf(block->last)), sym->number);
    else
        ColMakeSplitPointOne(PrevOf(block->last), sym->number);
    block->flags |= 0x40000;
}

static __forceinline void QueueSuccessor(tagCOBLOCKLIST *&list, tagARC *edge, int group)
{
    tagCOBLOCKLIST *p = ColGetNewBlockList();
    p->block = edge->to;
    p->next = list;
    list = p;
    edge->to->group = group;
}

// @ 0x101b9d50 exact
void __fastcall InsertAdditionalSplitsOne(tagSYM *sym, tagBV *available)
{
    int group = 0;
    tagBV *freeRegs = NewSet();
    for (tagBLOCK *block = sym->first; ; block = block->next) {
        if (!SbvTestBit(block->live, sym->number))
            continue;
        if (!block->visited) {
            block->visited = -1;
            ++group;
            if (!block->group) {
                block->group = group;
                SbvFreeList(freeRegs);
            } else {
                SbvCopy(freeRegs, available);
            }

            tagCOBLOCKLIST *pending = 0;
            tagARC *edge;
            if (BlockSplitsOne(sym, block, freeRegs, 1, available) && SbvTestBit(block->liveOut, sym->number)) {
                for (edge = block->succ; edge; edge = edge->nextSucc)
                    if (edge->to->group)
                        break;
                if (!edge) {
                    for (edge = block->succ; edge; edge = edge->nextSucc)
                        if (SbvTestBit(edge->to->liveIn, sym->number))
                            QueueSuccessor(pending, edge, group);
                } else {
                    SplitExit(block, sym);
                }
            }

            // Process one breadth-first round at a time, recycling the list nodes.
            while (pending) {
                tagCOBLOCKLIST *list = pending;
                pending = 0;
                while (list) {
                    tagBLOCK *next = list->block;
                    tagCOBLOCKLIST *p = list;
                    list = list->next;
                    p->next = tlsState.freeBlocks;
                    tlsState.freeBlocks = p;
                    if (!BlockSplitsOne(sym, next, freeRegs, 0, available) ||
                        !SbvTestBit(next->liveOut, sym->number))
                        continue;
                    for (edge = next->succ; edge; edge = edge->nextSucc)
                        if (edge->to->group && edge->to->group != group)
                            break;
                    if (edge) {
                        SplitExit(next, sym);
                    } else {
                        for (edge = next->succ; edge; edge = edge->nextSucc)
                            if (!edge->to->group && SbvTestBit(edge->to->liveIn, sym->number))
                                QueueSuccessor(pending, edge, group);
                    }
                }
            }
        }
        if (block == sym->last)
            break;
    }
    SbvFree(freeRegs);
    for (tagBLOCK *block = sym->first; ; block = block->next) {
        block->group = 0;
        block->visited = 0;
        if (block == sym->last)
            break;
    }
}

// Read through a pointer to the state (docs/codegen.md, Thread-local state).
static __forceinline int BlockCount()
{
    SplitState *state = &tlsState;
    __assume(state != 0);
    return state->blockCount;
}

static __forceinline void SplitEntry(tagBLOCK *block, tagBV *regs)
{
    if (KindOf(NextOf(block->first)) == 0x1b)
        SbvOr(SplitSetOf(NextOf(block->first)), regs);
    else
        ColMakeSplitPoint(block->first, 0, 0, regs);
}

static __forceinline void SplitExit(tagBLOCK *block, tagBV *regs)
{
    if (KindOf(PrevOf(block->last)) == 0x1b)
        SbvOr(SplitSetOf(PrevOf(block->last)), regs);
    else
        ColMakeSplitPoint(PrevOf(block->last), 0, 0, regs);
}

static __forceinline int GroupOf(tagBLOCK *block)
{
    __assume(block != 0);
    return block->group;
}

// Groups are numbered from one and linked in reverse creation order.
static __forceinline tagDEFLIST *FindGroup(tagDEFLIST *groups, int count, int group)
{
    while (count != group) {
        groups = groups->next;
        --count;
    }
    return groups;
}

// Joins the group of a predecessor or successor, if at least one register then remains free.
static __forceinline bool JoinNeighbour(tagBLOCK *block, tagDEFLIST *groups, int count, tagBV *freeRegs, tagBV *common)
{
    for (tagARC *arc = block->pred; arc; arc = arc->nextPred) {
        int group = arc->from->group;
        if (group) {
            tagDEFLIST *match = FindGroup(groups, count, group);
            SbvCopy(common, freeRegs);
            SbvMinus(common, match->used);
            if (common->head) {
                block->group = group;
                SbvOr(match->used, block->physUsed);
                return true;
            }
        }
    }
    for (tagARC *arc = block->succ; arc; arc = arc->nextSucc) {
        int group = arc->to->group;
        if (group) {
            tagDEFLIST *match = FindGroup(groups, count, group);
            SbvCopy(common, freeRegs);
            SbvMinus(common, match->used);
            if (common->head) {
                block->group = group;
                SbvOr(match->used, block->physUsed);
                return true;
            }
        }
    }
    return false;
}

// @ 0x101b9970 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,21,22,23,24,25,26,27,28,29,20,30,31,32,33,34,35,36,37,38,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,39,40,41,42,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86; corder _regs$1$4324 < _block$1$4335 < _block$1$4345 < _count$1$4330 < _groups$1$4328 < _bv$1$4349
void __fastcall InsertAdditionalSplits(tagFUNC *func, tagBV *regs, tagBV *available)
{
    tagDEFLIST *groups = 0;
    if (SbvCount(regs) < 3 || BlockCount() < 100) {
        for (unsigned long bit = SbvNext(regs); bit != ~0UL; bit = SbvNext(0))
            InsertAdditionalSplitsOne(ColGetGlobreg(bit), available);
        return;
    }

    tagBV *freeRegs = NewSet();
    tagBV *common = NewSet();
    int count = 0;
    tagBLOCK *work = 0;
    for (tagBLOCK *block = func->blocks[0]; block; block = block->next) {
        if (!SbvAnyCommon(block->live, regs))
            continue;
        block->workNext = work;
        work = block;
        SbvCopy(freeRegs, available);
        SbvMinus(freeRegs, block->physUsed);
        if (!freeRegs->head) {
            for (unsigned long bit = SbvNext(regs); bit != ~0UL; bit = SbvNext(0))
                BlockSplits(block, ColGetGlobreg(bit), available);
            continue;
        }

        if (!JoinNeighbour(block, groups, count, freeRegs, common)) {
            tagDEFLIST *node = ColGetNewDefList();
            node->used = SbvCreateFrom(block->physUsed);
            node->next = groups;
            groups = node;
            block->group = ++count;
        }
    }

    for (tagBLOCK *block = work; block; block = block->workNext) {
        int group = block->group;
        if (!group) {
            SplitEntry(block, regs);
            SplitExit(block, regs);
            block->flags |= 0x40000;
            continue;
        }

        // If every edge crosses a group boundary, split once inside this block.
        // Otherwise place the splits at the far ends of just the crossing edges.
        int same = 0, total = 0;
        for (tagARC *arc = block->pred; arc; arc = arc->nextPred) {
            ++total;
            if (GroupOf(arc->from) == group)
                ++same;
        }
        if (same < total) {
            if (!same) {
                SplitEntry(block, regs);
                block->flags |= 0x40000;
            } else {
                for (tagARC *arc = block->pred; arc; arc = arc->nextPred) {
                    if (arc->from->group != group) {
                        SplitExit(arc->from, regs);
                        arc->from->flags |= 0x40000;
                    }
                }
            }
        }
        same = 0;
        total = 0;
        for (tagARC *arc = block->succ; arc; arc = arc->nextSucc) {
            ++total;
            if (GroupOf(arc->to) == group)
                ++same;
        }
        if (same < total) {
            if (!same) {
                SplitExit(block, regs);
                block->flags |= 0x40000;
            } else {
                for (tagARC *arc = block->succ; arc; arc = arc->nextSucc) {
                    if (arc->to->group != group) {
                        SplitEntry(arc->to, regs);
                        arc->to->flags |= 0x40000;
                    }
                }
            }
        }
    }
    tagBLOCK *next;
    for (tagBLOCK *block = work; block; block = next) {
        next = block->workNext;
        block->group = 0;
        block->workNext = 0;
    }
    SbvFree(freeRegs);
    SbvFree(common);
    if (groups)
        ColFreeDefLists(groups);
}
