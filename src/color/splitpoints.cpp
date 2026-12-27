// build: ltcg /Zc:wchar_t-
// Splitting one symbol's live range in the old register allocator: walk its blocks backward, count the registers in
// use, spill where there are too few, and split before each instruction that needs all of them. The rest of the
// splitting code is in splits2.cpp.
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

// The queries below have their matched bodies in bitvect, regasg and color/lists.cpp. RegFindInDstList has its body
// here because the link knows that it only reads memory. For SbvTestBit the original loads everything again after the
// call, so here it is only declared.
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);

__declspec(noinline) Tuple *RegFindInDstList(tagSYM *sym, Tuple *t)
{
    for (Tuple *u = t->dst; u; u = u->next)
        if (u->kind == 1 && u->reg == sym)
            return u;
    return 0;
}

Tuple *RegFindInSrcList(tagSYM *, Tuple *);

// Does a later operand of the list use a part of the same register?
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
static __forceinline bool IsGlobreg(Tuple *opr) { return KindOf(opr) == 1 && opr->reg->kind == 2; }
// The original keeps this byte in a register while it tests it.
static __forceinline unsigned char SplitOf(Tuple *t)
{
    unsigned char split = t->split;
    __assume(split <= 1);
    return split;
}

// @ 0x101ba150 forced reg _from$1 eax; conv ?SpillPseudo@@YIPAUtagSYM@@PAUtagFUNC@@W4GLOBREGLASS_ENUM@@PAVTuple@@PAUtagBV@@@Z dead=3; reg t1920 ecx; corder _net$1$3609<tv1988<_bv$1$3616
tagBV *InsertSplitPoints(tagFUNC *func, tagSYM *sym, GLOBREGLASS_ENUM cls, tagBV *candidates,
                         tagBV *conflicts, tagBV *exclude, int limit)
{
    tagDEFLIST *foldable = 0;
    unsigned long number = sym->number;
    tagBV *result = NewSet();
    tagBV *live = NewSet();
    tagBV *physical = NewSet();
    int pseudos = 0;
    for (tagBLOCK *block = sym->first; ; block = block->next) {
        if (!SbvTestBit(block->live, number))
            continue;
        SbvCopy(live, block->liveOut);
        SbvCopy(physical, block->physOut);
        SbvAnd(live, candidates);
        SbvAnd(physical, tlsState.regs[cls]);
        int pressure = SbvCount(physical);
        int active;
        if (SbvTestBit(live, number)) {
            ++pressure;
            active = 1;
        } else {
            active = 0;
        }

        Tuple *prev;
        for (Tuple *t = block->last; t != block->first; t = prev) {
            prev = t->prev;
            if (!(t->flags & 1))
                continue;
            SetLine(func, t);
            int defs = 0, uses = 0;
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                if (dst->kind == 1) {
                    if (RegClass[dst->type.BaseType()] != cls)
                        continue;
                    tagSYM *reg = dst->reg;
                    switch (reg->kind) {
                    case 1:
                        if (!SbvTestBit(tlsState.regs[cls], NumberOf(RootOf(reg))))
                            break;
                        if (dst->sym->kind == 1) {
                            ++defs;
                        } else if (dst->flags2 & 0x4000) {
                            if (MscIsTupCopy(t, 0) && IsGlobreg(t->src) &&
                                t->src->reg->assigned == reg->root)
                                break;
                            --pressure;
                            ++defs;
                            SbvClrBit(physical, NumberOf(RootOf(reg)));
                        }
                        break;
                    case 2:
                        if (reg->assigned) {
                            if (RegFindInSrcList(reg, t))
                                break;
                            SbvClrBit(live, reg->number);
                            if (MscIsTupCopy(t, 0) && IsGlobreg(t->src) &&
                                t->src->reg->assigned == reg->assigned)
                                break;
                            unsigned long bit = reg->assigned->number;
                            if (SbvTestBit(physical, bit)) {
                                --pressure;
                                SbvClrBit(physical, bit);
                            }
                            ++defs;
                        } else if (reg == sym) {
                            if (!RegFindInSrcList(reg, t)) {
                                unsigned long bit = reg->number;
                                if (!SbvTestBit(live, bit)) {
                                    Tuple *mark = Tuple::MakeExcept(0x577, dst->type);
                                    Tuple::AppendSrc(mark, dst);
                                    mark->src->flags2 &= ~15U;
                                    mark->src->flags2 |= 0x4000;
                                    mark->flags |= 0x10;
                                    Tuple::InsertAfter(t, mark);
                                    dst->prev = 0;
                                } else {
                                    SbvClrBit(live, bit);
                                    --pressure;
                                    active = 0;
                                    ++defs;
                                    unsigned long omit = 0;
                                    if (MscIsTupCopy(t, 0) && IsGlobreg(t->src)) {
                                        tagSYM *from = t->src->reg;
                                        if (from->assigned) {
                                            AddDef(tlsState.copyDefs, t);
                                        } else {
                                            unsigned long fromBit = from->number;
                                            omit = SbvTestBit(conflicts, fromBit) ? 0 : fromBit;
                                            if ((t->src->flags2 & 0x4000) || omit)
                                                SbvSetBit(tlsState.copyRegs, t->src->reg->number);
                                        }
                                    }
                                    SbvOr(conflicts, live);
                                    if (omit)
                                        SbvClrBit(conflicts, omit);
                                    break;
                                }
                            }
                            SbvOr(conflicts, live);
                        } else {
                            unsigned long bit = reg->number;
                            SbvClrBit(live, bit);
                            if (t->opcode != 0x518)
                                ++defs;
                            if (active) {
                                if (MscIsTupCopy(t, 0) && KindOf(t->src) == 1 && t->src->reg == sym &&
                                    !RegFindInDstList(sym, t))
                                    break;
                                SbvSetBit(conflicts, bit);
                            }
                        }
                        break;
                    case 3:
                        if (dst->flags2 & 0x4000) {
                            --pseudos;
                            ++defs;
                        }
                        break;
                    default:
                        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\color.c", 0x128a);
                        __assume(0);
                    }
                } else if (dst->kind == 0xa) {
                    for (unsigned long bit = SbvNext(dst->set); bit != ~0UL; bit = SbvNext(0))
                        if (SbvTestBit(tlsState.regs[cls], bit))
                            ++defs;
                }
            }

            int needed = pressure + pseudos;
            int extra = 0;
            for (Tuple *src = t->src; src; src = src->next) {
                if (KindOf(src) != 1)
                    continue;
                if (RegClass[src->type.BaseType()] != cls)
                    continue;
                tagSYM *reg = src->reg;
                switch (reg->kind) {
                case 1:
                    if (SbvTestBit(tlsState.regs[cls], NumberOf(RootOf(reg))) && src->sym->kind != 1 &&
                        (src->flags2 & 0x4000) && !SbvTestBit(physical, NumberOf(RootOf(reg)))) {
                        ++pressure;
                        ++uses;
                        SbvSetBit(physical, NumberOf(RootOf(reg)));
                    }
                    break;
                case 2:
                    if (reg->assigned) {
                        if (SbvTestBit(live, reg->number))
                            break;
                        SbvSetBit(live, reg->number);
                        unsigned long bit = reg->assigned->number;
                        if (!SbvTestBit(physical, bit)) {
                            ++pressure;
                            ++uses;
                            SbvSetBit(physical, bit);
                        }
                    } else if (reg == sym) {
                        if (!SbvTestBit(live, reg->number)) {
                            SbvSetBit(live, reg->number);
                            ++pressure;
                            ++uses;
                            active = 1;
                            if (MscIsTupCopy(t, 0) && IsGlobreg(t->dst))
                                SbvSetBit(tlsState.copyRegs, t->dst->reg->number);
                        }
                        if (t->dst && IsGlobreg(t->dst) && !(t->dst->reg->flags & 4) &&
                            !t->dst->reg->assigned && t->dst->reg->def == t && !UsedAgain(src))
                            AddDef(foldable, t);
                        if (MscIsTupCopy(t, 0) && !(src->flags2 & 0x4000) && src == t->src &&
                            t->dst->kind == 1 &&
                            ((RegOf(t->dst)->kind == 1 && t->dst->sym->kind == 3) ||
                             (RegOf(t->dst)->kind == 2 && RegOf(t->dst)->assigned)))
                            AddDef(tlsState.copyDefs, t);
                    } else if (!UsedAgain(src)) {
                        if (t->opcode != 0x519 && src->sym->kind != 0xd)
                            ++uses;
                        if (src->flags2 & 0x4000)
                            SbvSetBit(live, reg->number);
                        else
                            ++extra;
                    }
                    break;
                case 3:
                    if (src->flags2 & 0x4000) {
                        ++uses;
                        ++pseudos;
                    }
                    break;
                default:
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\color.c", 0x137d);
                    __assume(0);
                }
            }

            needed += defs > uses ? defs : uses;
            if (needed > limit) {
                int spill = needed - limit;
                pseudos -= spill;
                needed -= spill;
                do {
                    SpillPseudo(func, cls, t, live);
                    prev = t->prev;
                } while (--spill);
            }
            if (needed < limit || (SplitOf(t) & 1))
                continue;

            tagBV *split = NewSet();
            for (Tuple *opr = t->src; opr; opr = opr->next) {
                if (opr->kind != 1 || opr->sym->kind != 0xd || RegClass[opr->type.BaseType()] != cls ||
                    opr->reg == sym || opr->reg->assigned)
                    continue;
                if (!(opr->flags2 & 0x4000))
                    --extra;
                SbvSetBit(split, opr->reg->number);
                opr = GrgChangeRegToImmed(t, opr, opr->sym);
            }
            if (extra > 0) {
                int net = uses - defs;
                if (extra > net) {
                    extra -= net;
                    do {
                        tagSYM *best = 0;
                        for (Tuple *use = t->src; use; use = use->next) {
                            if (use->kind != 1)
                                continue;
                            tagSYM *reg = use->reg;
                            if (reg->kind == 2 && reg != sym && RegClass[use->type.BaseType()] == cls &&
                                !reg->assigned && !(use->flags2 & 0x4000) && (!best || reg->benefit < best->benefit))
                                best = reg;
                        }
                        SbvSetBit(split, best->number);
                    } while (--extra);
                }
            }
            Tuple *point = ColMakeSplitPoint(t, live, exclude, split);
            SbvFree(split);
            if (point) {
                SbvOr(result, point->splitSet);
                block->flags |= 0x40000;
            }
            t->split |= 1;
        }
        if (block == sym->last)
            break;
    }
    SbvFree(live);
    SbvFree(physical);
    if (foldable) {
        tagBV *folded = ProcessFoldableDefs(foldable, sym);
        if (folded) {
            SbvMinus(conflicts, folded);
            SbvMinus(result, folded);
            SbvFree(folded);
        }
        ColFreeDefLists(foldable);
    }
    SbvMinus(conflicts, exclude);
    if (!result->head) {
        SbvFree(result);
        return 0;
    }
    return result;
}
