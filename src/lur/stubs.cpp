// Remaining lur.obj functions. Each is a placeholder awaiting a byte-exact implementation.
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
#include "tuple.h"
#include "lur.h"
#include "accessors.h"

struct tagFUNC;

// The address that the disambiguator is taking apart: base + offset + the sum of the terms.
struct DisamState {
    tagTERM sum;                                   // 0xf300
    tagTERM terms[16];                             // 0xf328
    int sign;                                      // 0xf5a8: the factor of the subexpression, 0 for none
};
extern __declspec(thread) DisamState tls_f300;
// The same state, reached through the pointer to the thread's data at offset 8.
struct DisamThread {
    char field_0[0xf5a0];
    int sign;                                      // 0xf5a0 (tls_f300.sign)
};
extern __declspec(thread) DisamThread tls_8;

static __forceinline __int64 &ConstValue(Tuple *t) { return *(__int64 *)&t->field_28; }

// Kinds 7 and 8 are the integer constants. The mask is kept in a local for the original's `and` (docs/codegen.md).
static __forceinline int IsConst(Tuple *t)
{
    int mask = (1 << t->kind) & 0x180;
    if (!mask)
        return 0;
    return mask;
}

// The end of the terms. The original computes it anew for the test in front of the loop, inside the loop and after it;
// the `__assume`, true of any address, keeps the compiler from merging the three.
static __forceinline tagTERM *EndOfTerms()
{
    DisamState *state = &tls_f300;
    __assume(state != 0);
    return &state->terms[16];
}

static __forceinline void DropTermIfZero(tagTERM *t)
{
    if (t->multiplier == 0 && t->multiplierSym == 0)
        t->sym = 0;
}

static __forceinline int IsClear(tagTERM *t)
{
    return t->multiplierSym == 0 && t->multiplier == 0 && t->sym == 0 && t->offset == 0 && t->base == 0;
}

// @ 0x101d1e80 exact
int __fastcall DisamParseTerminal(Tuple *t)
{
    DisamState *state = &tls_f300;
    if ((1 << t->kind) & 0x180) {
        if (tls_f300.sign)
            tls_f300.sum.offset += ConstValue(t) * tls_f300.sign;
        else
            tls_f300.sum.offset += ConstValue(t);
        return 1;
    }
    if (t->kind == 2) {
        Tuple *base = state->sum.base;
        if (base) {
            if (tls_f300.sign == 0)
                return 0;
            if (base->sym == t->sym)
                tls_f300.sum.base = 0;
        } else {
            tls_f300.sum.base = Tuple::Copy(t, MEMPOOL_DEFAULT);
        }
        return 1;
    }
    return 0;
}

// @ 0x101d1d30 exact
int __fastcall DisamMultiplierResolution(Tuple *t, tagTERM *term)
{
    if (IsConst(t)) {
        if (tls_f300.sign == -1)
            term->multiplier -= ConstValue(t);
        else
            term->multiplier += ConstValue(t);
        DropTermIfZero(term);
        return 1;
    }
    if (t->kind == 2) {
        DisamThread *state = &tls_8;
        __assume(state != 0);
        if (state->sign) {
            if (term->multiplierSym != t->sym)
                return 0;
            term->multiplierSym = 0;
        } else {
            tagSYM *sym = t->sym;
            __assume(t != 0);  // true, t was read above; it keeps `sym` in a register of its own for the compare
            if (term->multiplierSym != sym)
                return 0;
        }
        DropTermIfZero(term);
        return 1;
    }
    return 0;
}

// @ 0x101d1c90 forced frame align pad
Tuple *__fastcall DisamFinalValue()
{
    for (tagTERM *t = tls_f300.terms; t < EndOfTerms(); ++t)
        if (!IsClear(t))
            return 0;
    if (tls_f300.sum.multiplierSym || tls_f300.sum.multiplier || tls_f300.sum.sym || tls_f300.sum.base)
        return 0;
    if (tls_f300.sum.offset == 0)
        return 0;
    return Tuple::MakeIntConst(*(TupleType *)&g_103e7fc4, tls_f300.sum.offset);
}

// @ 0x101d1dd0 exact
int __fastcall DisamParseMultTerms(Tuple *multiplier, Tuple *t)
{
    tagTERM *term;
    for (term = tls_f300.terms; term < EndOfTerms(); ++term) {
        if (term->sym && t->sym == term->sym)
            break;
    }
    if (term >= EndOfTerms())
        return 0;
    if (term->sym)
        return DisamMultiplierResolution(multiplier, term);
    term->sym = t->sym;
    if (!multiplier)
        term->multiplier = 1;
    else if (IsConst(multiplier))
        term->multiplier = ConstValue(multiplier);
    else if (multiplier->kind == 2)
        term->multiplierSym = multiplier->sym;
    return 1;
}

enum lurClassTag {};
int __fastcall LurDetermineWhileUnrollAmount(tagLOOP *loop, __int64 a, int *b, int *c, int *d);
void __fastcall LurReplaceShiftsByRotates(tagLOOP *loop);
void __fastcall LurCacheUnrollInfo(tagLOOP *loop, lurClassTag tag, int a, int b, __int64 c, __int64 d, __int64 e, int f,
                                   int g, int h);

// @ 0x101d1f80 forced frame align pad
int __fastcall LurClassifyDoWhile(tagLOOP *loop, __int64 a, __int64 b, __int64 c)
{
    int z = 0, y = 0, x = 0;
    int amount = LurDetermineWhileUnrollAmount(loop, a, &x, &y, &z);
    LurReplaceShiftsByRotates(loop);
    if (amount < 2) {
        LurCacheUnrollInfo(loop, (lurClassTag)0x12, 0, amount, c, a, b, x, y, z);
        return 0;
    }
    if (amount == 0 && a == 0)
        return 0;
    LurCacheUnrollInfo(loop, (lurClassTag)3, 0, amount, c, a, b, x, y, z);
    return 1;
}
int __fastcall LurDefPulled(Tuple *t);
// What LurCacheUnrollInfo remembers about a loop with one induction variable (tagLUR in the public names).
struct UnrollRecord {
    char field_0[0x38];
    Tuple *start;                                  // 0x38
    int field_3c;
    Tuple *limit;                                  // 0x40
    Tuple *stride;                                 // 0x44
    Tuple *primary;                                // 0x48: the induction variable
};

// A secondary induction variable (loop + 0x44).
struct tagSEC {
    Tuple *variable;                               // 0x0
    Tuple *stride;                                 // 0x4: a constant
    int field_8[3];
    tagSEC *next;                                  // 0x14
};

struct tagSYM {
    int field_0[2];
    unsigned char kind;                            // 0x8
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *root;                                  // 0xc
    int field_10;
    int field_14;
    void *field_18;                                // 0x18
    int field_1c;
    int field_20;                                  // 0x20: a register symbol's number
    int field_24[8];
    int field_44;                                  // 0x44
};

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

extern const unsigned long RegAttrib[];
int __fastcall LurDominatingCycle(tagLOOP *loop, Tuple *operand, Tuple *copy);
int __fastcall LurSymsEqual(tagSYM *a, tagSYM *b);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);

// Whether an operand is a register or a symbol whose definitions the loop code can follow.
static __forceinline int IsTracked(Tuple *t)
{
    unsigned char kind = t->kind;
    if (NoCodeGenPass.value) {
        if (kind == 1)
            return 1;
        if (kind == 2 && (t->sym->field_44 & 4))
            return 1;
    } else {
        if (kind == 1)
            return 1;
        if (kind == 2) {
            tagSYM *sym = t->sym;
            if (sym->root->field_10 == 0) {
                if (sym->kind == 3 || sym->kind == 4 || sym->kind == 5 || sym->kind == 6) {
                    if (!(sym->field_9 & 2) || !(sym->field_a & 0x80))
                        return 1;
                }
            }
        }
    }
    return 0;
}

// The definitions pulled out of the loop so far (src/lur/lurdefpulled.cpp).
struct LurInvariantEntry {
    Tuple *instr;                                  // 0x0
    int dup;                                       // 0x4: another pulled instruction reads its result
};
struct LurPulledTable {
    LurInvariantEntry entries[64];                 // 0xed70
    int field_200;                                 // 0xef70
    int count;                                     // 0xef74
    Tuple *where;                                  // 0xef78: they are moved in front of this instruction
};
extern __declspec(thread) LurPulledTable tls_ed70;

// Kinds 1 and 2 have a symbol. The mask is kept in a local for the original's `and` (docs/codegen.md).
static __forceinline int HasSym(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x101d2640 exact
__int64 __fastcall LurFixedTripCount(tagLOOP *loop, tagLUR *lur)
{
    UnrollRecord *record = (UnrollRecord *)lur;
    Tuple *limit = record->limit;
    Tuple *start = record->start;
    Tuple *stride = record->stride;
    if (start && start->kind == 7 && limit && limit->kind == 7 && stride && stride->kind == 7) {
        unsigned char condition = loop->latch->field_20->prev->condition & 0x1f;
        __int64 from = ConstValue(start);
        __int64 to = ConstValue(limit);
        __int64 step = ConstValue(stride);
        __int64 trips;
        if (condition == 5)
            trips = (step - from + to) / step;
        else if (condition == 3)
            trips = (to - from) / step;
        else
            trips = 0;
        return trips;
    }
    return 0;
}
// An edge in a block's list of predecessors (block + 8).
struct PredEdge {
    int field_0;
    PredEdge *next;                                // 0x4
    tagBLOCK *from;                                // 0x8
    int field_c[3];
    __int64 count;                                 // 0x18: how often the profile saw it taken
};

// The block in front of the block at loop + 0x10.
static __forceinline tagBLOCK *EntryPredecessor(tagLOOP *loop)
{
    return ((PredEdge *)((tagBLOCK *)loop->field_10)->field_8)->from;
}

CHECKED_READ(field_3c)
CHECKED_READ(nested)

// The same test as in FgTransferLabelRefsNoRemove (src/fg/label_paths.cpp), the other way round.
static __forceinline int IsConditionalBranch(Tuple *t)
{
    if (t->kind != 0x11)
        return 0;
    if (Read_field_3c(t))
        return 1;
    unsigned op = t->opcode;
    if (op == 0x54d)
        return 1;
    if (op <= 0x5bb)
        return 0;
    if (op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af)
        return 0;
    return 1;
}

// The `__assume`, true because the symbol was just read, makes each use read the field again, as the original does.
static __forceinline Tuple *DefinitionOf(tagSYM *sym)
{
    __assume(sym != 0);
    return (Tuple *)sym->field_18;
}

// The `__assume`, true because t is read next, keeps the test of LurHoistOpconvertForOpcmp's loop at its top.
static __forceinline int IsSkippedInstr(Tuple *t)
{
    __assume(t != 0);
    return (t->flags & 1) && t->opcode == 0x52a;
}

void __fastcall LurTryHoistConvert(tagLOOP *loop, Tuple *convert);

// @ 0x101d26d0 forced frame align pad; reg _t$1 ecx
void __fastcall LurHoistOpconvertForOpcmp(tagLOOP *loop, Tuple *convert, Tuple *compare)
{
    if (Read_nested(loop))
        return;
    if ((loop->flags_4c & 2) && (tagBLOCK *)compare->field_2c == loop->latch) {
        Tuple *src = convert->src;
        if (HasSym(src) && DefinitionOf(src->sym))
            return;
        Tuple *t = EntryPredecessor(loop)->field_20->prev;
        while (IsSkippedInstr(t))
            t = t->prev;
        if (IsConditionalBranch(t)) {
            Tuple *found = 0;
            for (Tuple *s = t->prev->src; s; s = s->next) {
                if (HasSym(s) && DefinitionOf(s->sym)) {
                    Tuple *def = DefinitionOf(s->sym);
                    if (def->opcode == 0x514 && Tuple::CmpLeafs(def->src, convert->src) == 0) {
                        if (found)
                            return;
                        found = def;
                    }
                }
            }
            if (!found)
                return;
            LurTryHoistConvert(loop, found);
        }
    }
    LurTryHoistConvert(loop, convert);
}
// @ 0x101d2800 forced shrinkwrap off; reg _sym$1 edx
int __fastcall LurIndirBasePulled(Tuple *t)
{
    t = t->src;
    if (!IsTracked(t))
        return 0;
    Tuple *link = t->ud_link;
    if (!link)
        return 0;
    if (link->ud_link->kind == KIND_SSA_DEF)
        return 1;
    int count = tls_ed70.count;
    for (int i = 0; i < count; i++)
        if ((unsigned)tls_ed70.entries[i].instr->dst->field_14 >> 2 == (unsigned)link->field_14 >> 2)
            return 1;
    return 0;
}
extern __declspec(thread) unsigned tls_114dc;      // the number of the newest definition in the SSA graph

// The low two bits of field_14 say how an operand hangs in the SSA graph; ud_link is the other end.
static __forceinline void LinkDef(Tuple *instr)
{
    ++tls_114dc;
    instr->dst->set_ssa_DefNo(tls_114dc);
    instr->dst->field_14 = instr->dst->field_14 & ~3 | 2;
    instr->dst->ud_link = instr;
}

// @ 0x101d2bb0 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; frame align pad; reg t373 ecx; reg t372 eax; reg t376 ecx; reg t375 eax
Tuple *__fastcall LurInsertPrefetch(Tuple *address, Tuple *where, unsigned pas, int, int)
{
    Tuple *zero = Tuple::MakeIntConst(address->type, 0);
    Tuple *base = Tuple::MakeTmpUnary(0x50d, address->type, address, Tuple::InsertAfter, where);
    base->src->ud_link = address;
    base->src->field_14 &= ~3;
    Tuple *offset = Tuple::MakeTmpUnary(0x50d, address->type, zero, Tuple::InsertAfter, base);
    base->line = 0;
    base->field_2c = where->field_2c;
    LinkDef(base);
    offset->line = 0;
    offset->field_2c = where->field_2c;
    LinkDef(offset);
    Tuple *prefetch = Tuple::MakeIntrinsic(0, *(TupleType *)&g_103e7fc8, 0, base->dst, offset->dst, 0, 0, 0x20b,
                                           Tuple::InsertAfter, offset);
    prefetch->line = 0;
    prefetch->src->ud_link = base->dst;
    prefetch->src->field_14 &= ~3;
    prefetch->src->next->ud_link = offset->dst;
    prefetch->src->next->field_14 &= ~3;
    Tuple::AppendSrc(prefetch, Tuple::MakeSymSet(pas));
    return prefetch;
}
// Kinds 5 and 6 are memory operands. The `__assume`, true because t was just read, makes the compiler shift again after
// the test before this one, as the original does.
static __forceinline int IsMemory(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// The same test in front of a read of the symbol. The `__assume`, true because t was just read, keeps the compiler from
// reusing the first test's result: the original shifts again.
static __forceinline int IsSymKind(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return (1 << kind) & 6;
}

// @ 0x101d2e70 exact
int __fastcall LurLoopTailIsTrivial(tagLOOP *loop)
{
    tagBLOCK *latch = loop->latch;
    UnrollRecord *record = (UnrollRecord *)loop->lur;
    tagSEC *secondaries = (tagSEC *)loop->field_44;
    Tuple *t = latch->field_1c->next;
    Tuple *end = latch->field_20;
    for (; t != end; t = t->next) {
        if (!(t->flags & 1))
            continue;
        switch ((unsigned)t->opcode) {
        case 0x510:
        case 0x52c:
        case 0x52d: {
            Tuple *dst = t->dst;
            if (!HasSym(dst))
                return 0;
            if (IsSymKind(dst) && dst->sym->field_18)
                continue;
            tagSYM *root = dst->sym->root;
            if (record->primary && record->primary->sym->root == root)
                continue;
            tagSEC *sec;
            for (sec = secondaries; sec; sec = sec->next) {
                if (sec->variable->sym->root == root)
                    break;
            }
            if (!sec)
                return 0;
            continue;
        }
        case 0x529:
            continue;
        case 0x53d:
            return 1;
        default:
            return 0;
        }
    }
    return 0;
}
// The table of pulled definitions, reached through the pointer to the thread's data at offset 8.
struct PulledThread {
    char field_0[0xed68];
    LurInvariantEntry pulled[64];                  // 0xed68 (tls_ed70)
};
static __forceinline Tuple *PulledInstr(int i)
{
    PulledThread *state = (PulledThread *)&tls_8;
    __assume(state != 0);
    return state->pulled[i].instr;
}

static __forceinline int PulledCount()
{
    LurPulledTable *table = &tls_ed70;
    __assume(table != 0);
    return table->count;
}
static __forceinline int IsPulledDup(int i)
{
    PulledThread *state = (PulledThread *)&tls_8;
    __assume(state != 0);
    return state->pulled[i].dup;
}

// The loop that a block belongs to.
struct BlockOwner {
    char field_0[0xac];
    tagLOOP *loop;                                 // 0xac
};

int __fastcall LurWorthMoving(Tuple *t);
int __fastcall LurSsaInvariantSrc(tagLOOP *loop, Tuple *t, Tuple *instr, tagBLOCK *block);
int __fastcall SsaInvariantDst(tagLOOP *loop, Tuple *dst, Tuple *instr);
void __fastcall LurPullInvariantInstr(tagLOOP *loop, Tuple *t);
void __fastcall SymPromoteTmpvar(tagSYM *sym, int);
Tuple *__fastcall LurFindSdsuUseInstr(tagBLOCK *block, Tuple *dst, Tuple **instr);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);

static __forceinline int HasInvariantSrcs(tagLOOP *loop, Tuple *t, tagBLOCK *block)
{
    for (Tuple *src = t->src; src; src = src->next)
        if (!LurSsaInvariantSrc(loop, src, t, block))
            return 0;
    return 1;
}

// @ 0x101d2fa0 forced frame align pad
void __fastcall LurOptimizeBlock(tagLOOP *loop, tagBLOCK *block)
{
    if (((BlockOwner *)block)->loop != loop || !FbvTestBit((tagBV *)block->domBits, loop->header->number))
        return;
    tls_ed70.count = 0;
    Tuple *head = block->field_1c;
    Tuple *end = block->field_20;
    Tuple *next;
    for (Tuple *t = head->next; t != end; t = next) {
        next = t->next;
        if (LurWorthMoving(t) && HasInvariantSrcs(loop, t, block)) {
            if (!SsaInvariantDst(loop, t->dst, t))
                break;
            LurPullInvariantInstr(loop, t);
        }
    }
    if (PulledCount() > 0) {
        for (int i = 0; i < tls_ed70.count; i++) {
            if (IsPulledDup(i))
                continue;
            Tuple *dst = PulledInstr(i)->dst;
            if (HasSym(dst) && dst->sym->field_18) {
                Tuple *user = 0;
                Tuple *old = PulledInstr(i)->dst;
                Tuple *instr = PulledInstr(i);
                Tuple *tmp = Tuple::MakeTmpVar(old->type);
                SymPromoteTmpvar(tmp->sym, 1);
                Tuple *use = LurFindSdsuUseInstr(block, old, &user);
                if (old->sym->root->field_10 == 0)
                    old->sym->field_18 = 0;
                else
                    SymSetSyDef(old->sym, 0);
                Tuple::ReplaceSrc(user, use, Tuple::Copy(tmp, MEMPOOL_DEFAULT));
                Tuple::ReplaceDst(instr, old, Tuple::Copy(tmp, MEMPOOL_DEFAULT));
            }
        }
    }
}
// @ 0x101d31a0 exact
__int64 __fastcall LurPogoBasedTripCount(tagLOOP *loop, __int64 *entries)
{
    // The one caller, LurClassifyNests, passes the address of a local, so no edge can overlap it. The original's order
    // of the division's arguments and the store needs the compiler to know that.
    __int64 *__restrict entryCount = entries;
    int edges = 0;
    PredEdge *back;
    PredEdge *entry = 0;
    for (PredEdge *e = (PredEdge *)loop->header->field_8; e; e = e->next) {
        if (e->from->number >= loop->header->number)
            back = e;
        else
            entry = e;
        ++edges;
    }
    if (edges == 2 && entry) {
        __int64 count = entry->count;
        if (count) {
            *entryCount = count;
            return back->count / count + 1;
        }
    }
    return 0;
}
void __fastcall LurPreProcessDoWhile(tagLOOP *loop, tagBLOCK *block) {}
// @ 0x101d3270 forced prio _i$1 first; reg _i$1 ebx; reg t378 eax
void __fastcall LurPullInvariantInstr(tagLOOP *loop, Tuple *t)
{
    if (!loop->header)
        return;
    if (tls_ed70.count >= 64)
        return;
    for (Tuple *src = t->src; src; src = src->next) {
        if (HasSym(src) && src->sym->field_18) {
            for (int i = 0; i < tls_ed70.count; i++) {
                Tuple *dst = PulledInstr(i)->dst;
                if (HasSym(dst) && dst->sym->field_18 && LurSymsEqual(src->sym, dst->sym)) {
                    tls_ed70.entries[i].dup = 1;
                    break;
                }
            }
        }
    }
    tls_ed70.entries[tls_ed70.count].instr = t;
    tls_ed70.entries[tls_ed70.count].dup = 0;
    tls_ed70.count++;
    Tuple::Unlink(t);
    Tuple::InsertBefore(tls_ed70.where, t);
}
// An edge in a block's list of successors (block + 0xc).
struct SuccEdge {
    SuccEdge *next;                                // 0x0
    int field_4[2];
    tagBLOCK *to;                                  // 0xc
};

// @ 0x101d33a0 exact
int __fastcall LurSearchUse(Tuple *def, tagBLOCK *block, tagBV *visited)
{
    if (!SbvTestBit(visited, block->number)) {
        for (Tuple *t = block->field_1c->next; t != block->field_20; t = t->next) {
            if (!(t->flags & 1))
                continue;
            for (Tuple *src = t->src; src; src = src->next) {
                if (!HasSym(src) && !IsMemory(src))
                    continue;
                if (src->kind == 1 && src->reg && src->reg->kind == 1 && (RegAttrib[src->reg->field_20] & 4))
                    continue;
                if (def == src->ud_link)
                    return 1;
            }
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                if (dst->kind == 2 && LurSymsEqual(def->sym, dst->sym))
                    return 0;
            }
        }
        SbvSetBit(visited, block->number);
        for (SuccEdge *e = (SuccEdge *)block->nests; e; e = e->next) {
            if (LurSearchUse(def, e->to, visited))
                return 1;
        }
    }
    return 0;
}

int __fastcall LurBlockDominatesAllExits(tagBLOCK *block, tagLOOP *loop);
int __fastcall LurInvariantDef(tagLOOP *loop, Tuple *t);
int __fastcall LurInvariantLeaf(tagLOOP *loop, Tuple *t, Tuple *skip, int n);

// @ 0x101d3480 forced 0,28,1,2,3,4,5,6,22,23,24,25,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,27,29,26; conv ?LurInvariantLeaf@@YIHPAUtagLOOP@@PAVTuple@@1H@Z dead=3; reg t288 esi
int __fastcall LurSsaInvariantSrc(tagLOOP *loop, Tuple *t, Tuple *instr, tagBLOCK *block)
{
    if (((1 << t->kind) & 0x180) || t->kind == 3)
        return 1;
    if (IsTracked(t) && t->ud_link) {
        Tuple *def = t->ud_link->ud_link;
        if (def->kind == KIND_SSA_DEF || LurDefPulled(def) || LurInvariantDef(loop, def))
            return 1;
    } else if (t->kind == 6) {
        if (LurIndirBasePulled(t) && LurInvariantLeaf(loop, t, instr, 0))
            return LurBlockDominatesAllExits(block, loop) != 0;
    } else if (LurInvariantLeaf(loop, t, instr, 0)) {
        return 1;
    }
    return 0;
}
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x37];
    Tuple *label;                                  // 0x37: a code label's tuple
};
#pragma pack(pop)

int __fastcall LurCanRenameSecondaryIV(tagSEC *sec);

// The line number passes through an int: the original reads it with movzx.
static __forceinline void SetLine(Tuple *t, unsigned line)
{
    t->line = line;
}

// @ 0x101d3f30 forced frame align pad; reg _loop$1#3 ecx; reg s642 ecx
Tuple *__fastcall LurWhileGenFinalValues(tagLOOP *loop, Tuple *branch, Tuple *where, int count)
{
    Tuple *label = Tuple::MakeLabel(newlabel());
    Tuple::InsertBefore(where, label);
    SetLine(label, where->line);
    Tuple::RemoveFromBranchList(((tagSYMBOL *)branch->src->sym)->label, branch);
    int target = label->field_2c;
    branch->src->field_24 = target;
    Tuple::AddToBranchList(label, branch);
    Tuple *last = label;
    UnrollRecord *record = (UnrollRecord *)loop->lur;
    if (record && record->primary) {
        Tuple *iv = record->primary;
        __int64 step = ConstValue(record->stride);
        Tuple *add = Tuple::MakeTmpBinary(0x52c, iv->type, Tuple::Copy(iv, MEMPOOL_DEFAULT),
                                          Tuple::MakeIntConst(iv->type, count * step), Tuple::InsertAfter, last);
        SetLine(add, branch->line);
        Tuple *dst = add->dst;
        last = Tuple::MakeUnary(0x510, dst->type, Tuple::Copy(iv, MEMPOOL_DEFAULT), Tuple::Copy(dst, MEMPOOL_DEFAULT),
                                Tuple::InsertAfter, add);
        SetLine(last, add->line);
    }
    for (tagSEC *sec = (tagSEC *)loop->field_44; sec; sec = sec->next) {
        if (LurCanRenameSecondaryIV(sec)) {
            Tuple *iv = sec->variable;
            __int64 step = ConstValue(sec->stride);
            Tuple *add;
            if (step >= 0)
                add = Tuple::MakeTmpBinary(0x52c, iv->type, Tuple::Copy(iv, MEMPOOL_DEFAULT),
                                           Tuple::MakeIntConst(iv->type, count * step), Tuple::InsertAfter, last);
            else
                add = Tuple::MakeTmpBinary(0x52d, iv->type, Tuple::Copy(iv, MEMPOOL_DEFAULT),
                                           Tuple::MakeIntConst(iv->type, -(count * step)), Tuple::InsertAfter, last);
            SetLine(add, last->line);
            Tuple *dst = add->dst;
            last = Tuple::MakeUnary(0x510, dst->type, Tuple::Copy(iv, MEMPOOL_DEFAULT),
                                    Tuple::Copy(dst, MEMPOOL_DEFAULT), Tuple::InsertAfter, add);
            SetLine(last, add->line);
        }
    }
    Tuple::MakeBranch(0x547, 0, where, 0, 0, Tuple::InsertAfter, last);
    return label;
}
// @ 0x101d4210 forced reg _dst$1 esi; reg _kind$1 bl; reg t247 edx
int __fastcall SsaInvariantDst(tagLOOP *loop, Tuple *dst, Tuple *instr)
{
    if (dst) {
        if (((1 << dst->kind) & 6) && dst->sym->field_18)
            return 1;
        if (IsTracked(dst) && (dst->field_14 & ~3) && instr->opcode == 0x510 && LurDominatingCycle(loop, dst, instr))
            return 1;
    }
    return 0;
}
