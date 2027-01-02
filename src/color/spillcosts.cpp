// build: ltcg /Zc:wchar_t-
// What each value costs in memory and how early it is coloured, one block after the other.
#include "coloring.h"
#include "callees.h"
static __forceinline CContext *State() { CContext *s = &tlsContext; __assume(s != 0); return s; }

extern const TupleType g_103e7370, g_103e736c, g_103e7368;

tagSYM *__fastcall UnlinkFromList(tagSYM *list, tagSYM *sym);
unsigned __fastcall PogoFgScaleCount(__int64 count);

static bool __fastcall CopyOperandType(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) || TupleType::EquivType(type, g_103e7368))
        return true;
    unsigned kind = type.Base();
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

enum { OP_LEA_LIKE = 0x114, OP_LOAD = 0x518, OP_STORE = 0x519 };
enum { OPND_REG = 1, OPND_INDIR = 5, OPND_CALL_KILLS = 0xa };
enum {
    OPND_SUBREG = 0xf,                                  // the operand is only a part of the register
    OPND_LAST_USE = 0x4000,                             // for a source: the last use; for a destination: all of it
    OPND_NOT_REALLY_LAST = 0x200,
    OPND_AIRLOCK = 0x20000
};

// The second test is folded away. It is why the original has the kind in al (`mov al, [op+0xc] / cmp al, 1`).
static __forceinline bool IsReg(Tuple *op)
{
    unsigned char k = op->kind;
    return k == OPND_REG || k == OPND_REG;
}

static __forceinline bool IsGlobreg(Tuple *op)
{
    return IsReg(op) && op->reg->kind == SYM_GLOBREG;
}

static __forceinline bool IsCandidate(tagSYM *sym)
{
    unsigned char f = sym->flags;
    return (f & GLOBREG_CANDIDATE) != 0;
}

// Four fields read through a pointer to them that is used twice. The compiler does not share such a read with others of
// the same field, and the original does not share these (docs/codegen.md, Thread-local state, has the same for `tls_8`).
static __forceinline Tuple *SrcOf(Tuple *t)
{
    Tuple **field = &t->src;
    return *field ? *field : 0;
}

static __forceinline tagSYM *RegOf(Tuple *op)
{
    tagSYM **field = &op->reg;
    return *field ? *field : 0;
}

static void CountStore(tagSYM *sym)
{
    unsigned char &count = sym->storeCount;
    count++;
}

static __forceinline unsigned long *PogoBitOf(tagSYM *variable)
{
    unsigned long **field = (unsigned long **)&variable->defs_38;
    return *field ? *field : 0;
}

static __forceinline Tuple *IndexOf(Tuple *op)
{
    Tuple **field = &op->src;                           // the operand's index shares its place with an instruction's src
    return *field ? *field : 0;
}

// Volatile so that it is loaded before the compare (`mov al, [eax+0x24] / cmp [edi+0x24], al`), not compared in memory.
static __forceinline unsigned char ConditionOf(Tuple *t)
{
    return *(volatile unsigned char *)&t->field_24_byte;
}

static __forceinline tagSYM *IndexRegOf(Tuple *op)
{
    Tuple *index = IndexOf(op);
    return index->reg ? index->reg : 0;
}

// For every block that one of the values is live in, walk its instructions and
//  * subtract from a value's benefit what its loads and stores cost, times the weight of the block;
//  * add to its priority: the number of values referenced in the block (a value that is only live through the block
//    loses that number instead);
//  * take from its available registers those that are live where it is live, and
//  * note as preferences the registers it is copied from and to.
// The weight of a block is 1 when compiling for size, else 2 to its loop depth or the profile's count.
// @ 0x101bbb10 forced prio t1850 last; reg src edx
void __fastcall Spillcosts(tagFUNC *func, GLOBREGLASS_ENUM cls, tagBV *globregs)
{
    tagBLOCK *prev = 0;
    tagSYM *live;                                       // the uncoloured values live here
    tagBV *liveIn = BvAllocPbv(MEMPOOL_COLOR_BV);
    liveIn->pool = MEMPOOL_COLOR_BV;
    tagBV *physLive = BvAllocPbv(MEMPOOL_COLOR_BV);
    physLive->pool = MEMPOOL_COLOR_BV;

    for (tagBLOCK *block = *func->blocks_block; block; block = block->next) {
        if (!SbvAnyCommon(block->touched, globregs))
            continue;

        if (!prev || !BlockIsPred(block, prev) || !SbvCmp(block->liveIn, prev->liveOut)) {
            live = 0;
            SbvCopy(liveIn, block->liveIn);
            SbvAnd(liveIn, globregs);
            for (unsigned long r = SbvNext(liveIn); r != (unsigned long)-1; r = SbvNext(0)) {
                tagSYM *sym = ColGetGlobreg(r);
                sym->nextList = live;
                live = sym;
            }
        }
        prev = block;
        SbvCopy(physLive, block->physIn);
        for (tagSYM *s = live; s; s = s->nextList) {
            if (!s->firstBlock)
                s->firstBlock = block;
            s->lastBlock = block;
        }

        tagSYM *referenced = 0;                         // values used here and not live any more, or coloured
        tagBV *others = BvAllocPbv(MEMPOOL_COLOR_BV);   // values of this class that are not candidates
        others->pool = MEMPOOL_COLOR_BV;
        int weight;
        if (State()->favorSpeed) {
            if (tlsContext.profileMode == 2)
                weight = PogoFgScaleCount(block->count);
            else
                weight = 1 << (unsigned char)block->loopDepth;
        } else {
            weight = 1;
        }

        for (Tuple *t = block->first; t != block->last; t = t->next) {
            if (!(t->flags & 1))
                continue;

            for (Tuple *op = t->src; op; op = op->next) {
                if (!IsReg(op) || RegClass[op->type.BaseType()] != cls)
                    continue;
                tagSYM *sym = op->reg->base;
                if (sym->kind == SYM_GLOBREG) {
                    if (sym->phys) {
                        if (!(sym->marks & MARK_IN_REF_LIST)) {
                            sym->marks |= MARK_IN_REF_LIST;
                            sym->nextList = referenced;
                            referenced = sym;
                        }
                        if ((op->flags2 & OPND_LAST_USE) && !(op->flags2 & OPND_NOT_REALLY_LAST))
                            SbvClrBit(physLive, sym->phys->regno);
                        if (MscIsTupCopy(t, 0) && IsGlobreg(t->dst))
                            AddPref(t->dst->reg, sym->phys);
                        if (t->opcode == OP_LEA_LIKE && IsGlobreg(t->dst))
                            AddPref(t->dst->reg, sym->phys);
                    } else if (IsCandidate(sym)) {
                        if (t->opcode != OP_STORE)
                            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\colormd.c", 0xbb);
                        // The profile's set of the block, if there is one, says which variables are really stored in it.
                        PogoBlockSets *sets;
                        if (!tlsContext.favorSpeed || !(sets = (PogoBlockSets *)block->loop_int) || !PogoBitOf(op->sym) ||
                            SbvTestBit(sets->stored, *PogoBitOf(op->sym))) {
                            sym->benefit_44 -= CmdStoreCost(op->sym) * weight;
                            sym->flags |= GLOBREG_HAS_REFS;
                        }
                        CountStore(sym);
                        sym->marks |= MARK_REFERENCED;
                        if ((op->flags2 & OPND_LAST_USE) && !(op->flags2 & OPND_SUBREG)) {
                            Tuple *def = RegFindInDstList(sym, t);
                            if (!def || !(def->flags2 & OPND_SUBREG)) {
                                live = UnlinkFromList(live, sym);
                                sym->marks |= MARK_IN_REF_LIST;
                                sym->nextList = referenced;
                                referenced = sym;
                            }
                        }
                    } else {
                        SbvSetBit(others, sym->regno);
                    }
                } else if (sym->kind == SYM_PHYSREG) {
                    if (SbvTestBit(tlsContext.regSet[cls], sym->regno)) {
                        if (op->sym->kind == SYM_KIND_3) {
                            if ((op->flags2 & OPND_LAST_USE) && !(op->flags2 & OPND_NOT_REALLY_LAST))
                                SbvClrBit(physLive, sym->regno);
                        } else {
                            for (tagSYM *s = live; s; s = s->nextList)
                                SbvClrBit(s->available, sym->regno);
                        }
                        if (MscIsTupCopy(t, 0) && IsGlobreg(t->dst))
                            AddPref(t->dst->reg, sym);
                    }
                }
            }

            for (Tuple *op = t->dst; op; op = op->next) {
                if (op->kind == OPND_REG) {
                    if (RegClass[op->type.BaseType()] != cls)
                        continue;
                    tagSYM *sym = op->reg->base;
                    Tuple *src;
                    tagSYM *from;                       // the value copied to the register
                    if (sym->kind == SYM_GLOBREG) {
                        if (sym->phys) {
                            if (!(sym->marks & MARK_IN_REF_LIST)) {
                                sym->marks |= MARK_IN_REF_LIST;
                                sym->nextList = referenced;
                                referenced = sym;
                            }
                            unsigned long regno = sym->phys->regno;
                            SbvSetBit(physLive, regno);
                            if (t->opcode == OP_LEA_LIKE) {
                                Tuple *mem = t->src;
                                if (mem->kind == OPND_INDIR && IndexOf(mem) && IndexOf(mem)->reg->kind == SYM_GLOBREG)
                                    AddPref(IndexRegOf(mem), sym->phys);
                            }
                            if (MscIsTupCopy(t, 0) && IsGlobreg(t->src) && (t->src->reg->flags & GLOBREG_CANDIDATE)) {
                                from = RegOf(t->src);
                                AddPref(from, sym->phys);
                                for (tagSYM *s = live; s; s = s->nextList)
                                    if (s != from)
                                        SbvClrBit(s->available, regno);
                            } else {
                                for (tagSYM *s = live; s; s = s->nextList)
                                    SbvClrBit(s->available, regno);
                            }
                        } else if (IsCandidate(sym)) {
                            if (t->opcode != OP_LOAD)
                                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\colormd.c", 0xbb);
                            sym->benefit_44 -= CmdLoadCost(op->sym) * weight;
                            sym->flags |= GLOBREG_HAS_REFS;
                            if (op->flags2 & OPND_AIRLOCK)
                                sym->marks |= MARK_AIRLOCK;
                            if (!(sym->flags & GLOBREG_NO_RECALC)) {
                                if (op->prev && !UsesNonGlobregRegs(t)) {
                                    if (sym->def_40 && (sym->def_40->opcode != t->opcode || Tuple::CmpInstrs(sym->def_40, t) ||
                                                     t->field_24_byte != ConditionOf(sym->def_40)))
                                        sym->flags |= GLOBREG_NO_RECALC;
                                } else {
                                    sym->flags |= GLOBREG_NO_RECALC;
                                }
                            }
                            sym->def_40 = t;
                            SbvMinus(sym->available, physLive);
                            if (!sym->firstBlock)
                                sym->firstBlock = block;
                            sym->lastBlock = block;
                            sym->marks |= MARK_REFERENCED;
                            if (!(op->flags2 & OPND_SUBREG)) {
                                if (sym->marks & MARK_IN_REF_LIST) {
                                    sym->marks &= ~MARK_IN_REF_LIST;
                                    referenced = UnlinkFromList(referenced, sym);
                                }
                                sym->nextList = live;
                                live = sym;
                            }
                        } else {
                            SbvSetBit(others, sym->regno);
                        }
                    } else if (sym->kind == SYM_PHYSREG) {
                        if (SbvTestBit(tlsContext.regSet[cls], sym->regno)) {
                            if (MscIsTupCopy(t, 0) && IsGlobreg(src = t->src) && (src->reg->flags & GLOBREG_CANDIDATE) &&
                                ((src->flags2 & OPND_LAST_USE) || src->sym->base == src->sym ||
                                 NoOverlappingEnregisterableSyms(src->sym))) {
                                from = SrcOf(t)->reg;
                                AddPref(from, sym);
                                for (tagSYM *s = live; s; s = s->nextList)
                                    if (s != from)
                                        SbvClrBit(s->available, sym->regno);
                            } else {
                                for (tagSYM *s = live; s; s = s->nextList)
                                    SbvClrBit(s->available, sym->regno);
                            }
                            if (op->sym->kind == SYM_KIND_3 && (op->flags2 & OPND_LAST_USE))
                                SbvSetBit(physLive, sym->regno);
                        }
                    }
                } else if (op->kind == OPND_CALL_KILLS) {
                    for (tagSYM *s = live; s; s = s->nextList)
                        SbvMinus(s->available, op->killed);
                }
            }
        }

        int count = SbvCount(others);
        SbvFree(others);
        tagSYM *s;
        for (s = referenced; s; s = s->nextList)
            count++;
        for (s = live; s; s = s->nextList)
            if (s->marks & MARK_REFERENCED)
                count++;
        count *= weight;

        for (s = referenced; s; s = s->nextList) {
            if (!s->phys) {
                int blockWeight = s->weight;
                s->weight = 0;
                s->priority += blockWeight * count;
                s->marks &= ~MARK_REFERENCED;
            }
            s->marks &= ~MARK_IN_REF_LIST;
        }
        for (s = live; s; s = s->nextList) {
            if (s->marks & MARK_REFERENCED) {
                s->marks &= ~MARK_REFERENCED;
                s->priority += s->weight * count;
                s->weight = 0;
            } else if (tlsContext.profileMode == 2) {
                s->priority -= weight;
            } else {
                s->priority -= count;
            }
        }
    }

    SbvFree(liveIn);
    SbvFree(physLive);
}
