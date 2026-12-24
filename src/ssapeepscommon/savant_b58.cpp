// build: /O2 /GS
// CleanSSA's walks over the instructions (what each block defines, and the
// rewriting of the uses), and the removal of dead stores. Reconstructed from
// the disassembly of ssapeepscommon.obj.
#include <intrin.h>
#include <malloc.h>
#include "accessors.h"

#pragma intrinsic(_BitScanForward)

struct tagSYM;
struct tagBLOCK;
enum tagMEMPOOL { MEMPOOL_SSA = 8 };

// The 32 registers that CleanSSA tracks, and the flags register.
enum { TRACKED_REGS = 33, REG_COUNT = 0x160 };

// Tuple::kind
enum { KIND_REG = 1, KIND_SYM = 2, KIND_INDIR = 6, KIND_CONST = 7, KIND_REGSET = 0x0a, KIND_PAS = 0x0b, KIND_CALL = 0x14 };

struct TupleType {
    unsigned bits;                  // bits 0..11 the size, 12..16 the base type
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d: 1 for an instruction
    char pad_e[2];                  // 0x0e
    TupleType type;                 // 0x10
    unsigned field_14;              // 0x14: the SSA definition number from bit 2 on
    Tuple *prev;                    // 0x18: of an operand, its instruction
    char pad_1c[0x24 - 0x1c];       // 0x1c
    struct tagBV *regSet;           // 0x24
    union { tagSYM *reg; unsigned pas; };           // 0x28
    union { tagSYM *baseSym; tagBLOCK *block; };    // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int offset;                     // 0x38
};

// A set of symbol numbers: a sorted list of 64-bit words, or a flat array.
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;         // 0x00
    unsigned __int64 bits;          // 0x04
    tagSBV *next;                   // 0x0c
};
struct tagSBVNEXTPOS {
    tagSBV *node;
    unsigned __int64 remaining;
};
#pragma pack(pop)

struct tagBV {
    union {
        unsigned __int64 *words;
        tagSBV *head;
        tagBV *nextFree;
    };
    int pool : 8;
    unsigned bitCount : 24;
};

// An entry of a block's list of predecessors or successors.
struct BlockEdge {
    BlockEdge *next;                // 0x00
    char pad_4[8];                  // 0x04
    tagBLOCK *block;                // 0x0c
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    tagBLOCK *prev;                 // 0x04
    void *preds;                    // 0x08
    BlockEdge *succs;               // 0x0c
    char pad_10[0x1c - 0x10];       // 0x10
    Tuple *first;                   // 0x1c: tuple list head (a sentinel)
    Tuple *last;                    // 0x20: last tuple
    char pad_24[0xb8 - 0x24];       // 0x24
    unsigned number;                // 0xb8
};

CHECKED_READ(kind)
CHECKED_READ(reg)
CHECKED_READ(blocks)
CHECKED_READ(registers)

struct BlockList { tagBLOCK *first; tagBLOCK *last; };
struct tagFUNC { char pad[8]; BlockList *blocks; };

struct tagSYM {
    char pad_0[8];
    unsigned char kind;             // 0x08
    char pad_9[3];
    tagSYM *root;                   // 0x0c: the register that contains this one
    char pad_10[0x10];
    unsigned number;                // 0x20
    char pad_24[4];
    int offset;                     // 0x28
    char pad_2c[0x64 - 0x2c];
};

struct tagTUPLIST { tagTUPLIST *next; Tuple *tuple; };

struct IndirPas { int field_0; int symbol; int field_8; int field_c; };

// The thread's state.
struct ThreadState {
    char pad_0[0x5c8];
    tagBV *freeVectors[47];         // 0x5c8: by memory pool
    char pad_684[0xdc50 - 0x684];
    unsigned blocks;                // 0xdc50: number of blocks
    char pad_dc54[0xec1c - 0xdc54];
    IndirPas *indirPas;             // 0xec1c: of the PAS indexes from firstIndirPas on
    char pad_ec20[0xec48 - 0xec20];
    unsigned firstIndirPas;         // 0xec48
    char pad_ec4c[0x113f4 - 0xec4c];
    tagSYM *registers;              // 0x113f4
    char pad_113f8[0x11cc8 - 0x113f8];
    tagTUPLIST *freeTuples;         // 0x11cc8
    tagBV *trackedRegs;             // 0x11ccc
    Tuple **operands;               // 0x11cd0: a definition's operand
    int trackedIndex[REG_COUNT];    // 0x11cd4: index of a tracked register
    unsigned *made[TRACKED_REGS];   // 0x12254: per block, the definition made in it
    unsigned *atStart[TRACKED_REGS];    // 0x122d8: per block, the one that reaches its start
};
extern __declspec(thread) ThreadState tls_0;

// The same state seen from offset 8, as some of the code does.
struct ThreadState8 {
    char pad_8[0x113f4 - 8];
    tagSYM *registers;              // 0x113f4
    char pad_113f8[0x11ccc - 0x113f8];
    tagBV *trackedRegs;             // 0x11ccc
    Tuple **operands;               // 0x11cd0
    int trackedIndex[REG_COUNT];    // 0x11cd4
    unsigned *made[TRACKED_REGS];   // 0x12254
    unsigned *atStart[TRACKED_REGS];    // 0x122d8
};
extern __declspec(thread) ThreadState8 tls_8;

extern const unsigned long RegAttrib[];
extern const unsigned __int64 BIT_masks[];
extern const unsigned __int64 BIT_clear_masks[];

// The flat bit-vector test, as the compiler's own header inlines it.
static __forceinline unsigned char FbvTestBit(tagBV *bv, unsigned long bit)
{
    if (bv->words[bit >> 6] & BIT_masks[bit & 63])
        return 1;
    return 0;
}

static __forceinline int IsTrackedReg(tagBV *regs, unsigned number)
{
    if (number >= REG_COUNT)
        return 0;
    unsigned char hit = FbvTestBit(regs, number);
    __assume(regs != 0);            // keeps the result apart: the caller tests it again
    return hit;
}

unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);

// SbvNextEx when the caller passes no new vector: the original has this part
// of it inline.
static __forceinline unsigned long SbvNextRest(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long word = (unsigned long)pos->remaining;
    unsigned long base;
    if (word) {
        base = 0;
    } else {
        word = (unsigned long)(pos->remaining >> 32);
        base = 32;
    }
    unsigned long bit;
    if (!_BitScanForward(&bit, word))
        return ~0UL;
    bit = pos->node->firstBit + (bit + base);
    pos->remaining &= BIT_clear_masks[bit & 63];
    return bit;
}

static __forceinline int IsRegister(Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsMemRef(Tuple *t)
{
    int mask = (1 << t->kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsFixedReg(Tuple *t)
{
    return Read_kind(t) == KIND_REG && Read_reg(t) && Read_reg(t)->kind == KIND_REG && (RegAttrib[Read_reg(t)->number] & 4);
}

static __forceinline bool IsReg(Tuple *t)
{
    return Read_kind(t) == KIND_REG && Read_reg(t) && Read_kind(Read_reg(t)) == Read_kind(t);
}

// The original compares with the first of these opcodes before it subtracts it.
static __forceinline bool IsSkipped(Tuple *t)
{
    if (t->opcode < 0x529)
        return false;
    switch (t->opcode) {
    case 0x529:
    case 0x52a:
    case 0x53f:
    case 0x540:
        return true;
    }
    return false;
}

// Whether SSA numbers the operand.
static __forceinline bool HasSsaDef(Tuple *t)
{
    return (IsRegister(t) || IsMemRef(t)) && !IsFixedReg(t) && t->prev;
}

static __forceinline bool HasSsaDefNumber(Tuple *t)
{
    return ((1 << Read_kind(t)) & 0x66) && !IsFixedReg(t) && t->prev;
}

// An instruction after which no register has a known value.
static __forceinline bool ClobbersAll(Tuple *t)
{
    return (t->kind == KIND_CALL && t->opcode != 0x577) || t->opcode == 0x548;
}

void __fastcall CleanSsaMdUpdateSets(Tuple *);

// Record in the tables which definition each block makes of each tracked
// register: its number, or -1 when it has none.
// @ 0x100671c0 open 86% regalloc: whole body, for speed; reg _op$1 esi, reg _block$1 edx and prio _t$1 48 together bring the instruction into ebx and the operand into esi and nearly halve the instructions that differ; the walk of the register set (its position in edx, the state in esi) and the rare blocks at the end still differ
void __fastcall CleanSsaCollectLocalInfo(tagFUNC *func)
{
    for (tagBLOCK *block = func->blocks->first; block; block = block->next) {
        unsigned number = block->number;
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (!(t->flags & 1))
                continue;
            CleanSsaMdUpdateSets(t);
            if (ClobbersAll(t)) {
                for (int i = 0; i < TRACKED_REGS; ++i)
                    tls_0.made[i][number] = ~0u;
                continue;
            }
            for (Tuple *op = t->dst; op; op = op->next) {
                if (HasSsaDef(op)) {
                    ThreadState8 *state = &tls_8;
                    __assume(state != 0);
                    state->operands[op->field_14 >> 2] = op;
                }
                if (IsReg(op) &&
                    IsTrackedReg(tls_0.trackedRegs, op->reg->root->number)) {
                    int index = tls_0.trackedIndex[op->reg->root->number];
                    if (HasSsaDefNumber(op))
                        tls_0.made[index][number] = op->field_14 >> 2;
                    else
                        tls_0.made[index][number] = ~0u;
                } else if (op->kind == KIND_REGSET) {
                    ThreadState8 *state = &tls_8;
                    tagSBVNEXTPOS pos;
                    for (unsigned long reg = SbvNextEx(op->regSet, &pos); reg != ~0UL;
                         reg = SbvNextRest(&pos)) {
                        unsigned root = Read_registers(state)[reg].root->number;
                        if (IsTrackedReg(state->trackedRegs, Read_registers(state)[root].root->number))
                            state->made[state->trackedIndex[root]][number] = ~0u;
                    }
                }
            }
        }
    }
}

int __fastcall CleanSsaMdIsRedundantLoad(Tuple *, tagBLOCK *, unsigned *);
int __fastcall CleanSsaMdSubstConst(Tuple *, tagBLOCK *, Tuple *, unsigned *);
int __fastcall CleanSsaMdSubstMem(Tuple *, tagBLOCK *, Tuple *, unsigned *);

// Rewrite the uses of each block with the definitions that reach them, which
// start as the table's and follow the block's own instructions.
// @ 0x1013ebb0 open 89% regalloc: whole body, for speed and with the stack cookie; the link drops the unused block argument of the three CleanSsaMd calls (conv dead=1); prio _t$1 23 and reg _op$1 edi help most; the third read of the first loop is addressed another way, and the rare blocks stand at the end
void __fastcall CleanSsaOpt(tagFUNC *func)
{
    for (tagBLOCK *block = func->blocks->first; block; block = block->next) {
        unsigned current[TRACKED_REGS];
        for (int i = 0; i < TRACKED_REGS; ++i)
            current[i] = tls_0.atStart[i][block->number];
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (!(t->flags & 1))
                continue;
            if (!IsSkipped(t) && !CleanSsaMdIsRedundantLoad(t, block, current)) {
                for (Tuple *src = t->src; src; src = src->next) {
                    if (src->kind == KIND_CONST) {
                        if (CleanSsaMdSubstConst(t, block, src, current))
                            break;
                    } else if (src->kind == KIND_SYM) {
                        if (CleanSsaMdSubstMem(t, block, src, current))
                            break;
                    }
                }
            }
            if (ClobbersAll(t)) {
                for (int i = 0; i < TRACKED_REGS; ++i)
                    current[i] = ~0u;
                continue;
            }
            for (Tuple *op = t->dst; op; op = op->next) {
                if (IsReg(op) &&
                    IsTrackedReg(tls_0.trackedRegs, op->reg->root->number)) {
                    int index = tls_0.trackedIndex[op->reg->root->number];
                    if (HasSsaDefNumber(op))
                        current[index] = op->field_14 >> 2;
                    else
                        current[index] = ~0u;
                } else if (op->kind == KIND_REGSET) {
                    tagSBVNEXTPOS pos;
                    for (unsigned long reg = SbvNextEx(op->regSet, &pos); reg != ~0UL;
                         reg = SbvNextRest(&pos)) {
                        unsigned root = tls_0.registers[reg].root->number;
                        if (IsTrackedReg(tls_0.trackedRegs, tls_0.registers[root].root->number))
                            current[tls_0.trackedIndex[root]] = ~0u;
                    }
                }
            }
        }
    }
}

tagBV *BvAllocPbv(tagMEMPOOL);
tagSBV *SbvAlloc(tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);
void SbvFreeList(tagBV *);
void SbvFree(tagBV *);
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvCopy(tagBV *, tagBV *);
void SbvOr(tagBV *, tagBV *);
unsigned char SbvCmp(tagBV *, tagBV *);
int __fastcall ItfIsOnlyStackSymPas(unsigned long);
int __fastcall ItfPartialInterf(Tuple *, Tuple *);
int __fastcall PpSsaIsTrackedIndir(Tuple *);
int __fastcall PpSsaDeadStoreWriteToSameMemCanUnkill(Tuple *);
int __fastcall PpSsaIndir1Compatible2(Tuple *, Tuple *);
void __fastcall PpSsaTupRemove(Tuple *);

// The small ones of the bit-vector functions, which the original has inline
// here in one place each.
static __forceinline tagBV *SbvCreate(tagMEMPOOL pool)
{
    tagBV *bv = BvAllocPbv(pool);
    bv->pool = pool;
    return bv;
}

static __forceinline void InlineSbvCopy(tagBV *dst, tagBV *src)
{
    tagSBV *s = src->head;
    tagSBV *p = dst->head;
    tagSBV *prev = p;
    while (s) {
        if (p) {
            prev = p;
            p = p->next;
        } else {
            tagSBV *node = SbvAlloc(dst);
            if (prev) {
                node->next = prev->next;
                prev->next = node;
            } else {
                node->next = dst->head;
                dst->head = node;
            }
            prev = node;
        }
        prev->firstBit = s->firstBit;
        prev->bits = s->bits;
        s = s->next;
    }
    while (p) {
        tagSBV *next = p->next;
        SbvFreeNode(dst, p);
        p = next;
    }
}

static __forceinline tagSBV *SbvGetOrAddNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = SbvAlloc(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

static __forceinline void InlineSbvSetBit(tagBV *bv, unsigned long bit)
{
    SbvGetOrAddNode(bv, bit)->bits |= BIT_masks[bit & 63];
}

static __forceinline void InlineSbvFree(tagBV *bv)
{
    if (bv) {
        SbvFreeList(bv);
        int pool = bv->pool;
        bv->nextFree = tls_0.freeVectors[pool];
        tls_0.freeVectors[pool] = bv;
    }
}

static __forceinline int StartOffset(Tuple *t)
{
    return (t->baseSym ? t->baseSym->offset : 0) + t->offset;
}

static __forceinline int Size(Tuple *t) { return (unsigned short)t->type.bits & 0xfff; }

// Whether `a` covers all of the memory that `b` writes.
static __forceinline bool Covers(Tuple *a, Tuple *b)
{
    int startA = StartOffset(a);
    int startB = StartOffset(b);
    return startA <= startB && startA + Size(a) >= startB + Size(b);
}

// The original reads both of these from memory at each use.
static __forceinline unsigned FirstPas(ThreadState *p) { return *(volatile unsigned *)&p->firstIndirPas; }
static __forceinline IndirPas *Pas(ThreadState *p) { return *(IndirPas *volatile *)&p->indirPas; }
static __forceinline bool SameIndirSymbol(Tuple *a, Tuple *b)
{
    if (Read_kind(a) != KIND_INDIR || Read_kind(b) != KIND_INDIR)
        return false;
    unsigned pasB = b->pas;
    unsigned pasA = a->pas;
    ThreadState *state = &tls_0;
    if (pasA < FirstPas(state) || pasB < FirstPas(state))
        return false;
    pasB -= FirstPas(state);
    pasA -= FirstPas(state);
    if (Pas(state)[pasA].symbol == Pas(state)[pasB].symbol)
        return true;
    return false;
}

// Remove the stores of the list that nothing reads before the memory is
// written again: a backward data flow over the blocks, one bit per store.
// Returns whether it removed any.
// @ 0x100dd320 open 91% layout: whole body, for speed; the original has the two operand scans, SbvAlloc's callers and the unkill test at the end, and other registers for the block and list cursors (prio _first$1 87, prio _list$1 94 and prio _node$1 last help a little)
int __fastcall PpSsaStKillDead(tagFUNC *func, tagTUPLIST *list)
{
    tagTUPLIST *entry;
    for (entry = list; entry; entry = entry->next)
        ;

    tagBV **liveIn = (tagBV **)_alloca(Read_blocks(&tls_0) * sizeof(tagBV *));
    tagBV **used = (tagBV **)_alloca(Read_blocks(&tls_0) * sizeof(tagBV *));
    tagBV **liveOut = (tagBV **)_alloca(Read_blocks(&tls_0) * sizeof(tagBV *));
    for (unsigned n = 0; n < Read_blocks(&tls_0); ++n) {
        liveIn[n] = SbvCreate(MEMPOOL_SSA);
        used[n] = SbvCreate(MEMPOOL_SSA);
        liveOut[n] = SbvCreate(MEMPOOL_SSA);
    }
    tagBV *live = SbvCreate(MEMPOOL_SSA);
    tagBV *atExit = SbvCreate(MEMPOOL_SSA);

    // What is visible outside the function is live where it ends.
    unsigned bit = 0;
    for (entry = list; entry; entry = entry->next, ++bit)
        if (!ItfIsOnlyStackSymPas(entry->tuple->dst->pas))
            SbvSetBit(atExit, bit);

    for (tagBLOCK *block = func->blocks->last; block; block = block->prev) {
        SbvFreeList(live);
        for (Tuple *t = block->last->prev; t != block->first; t = t->prev) {
            if (!(t->flags & 1))
                continue;
            for (Tuple *op = t->dst; op; op = op->next) {
                if (Read_kind(op) == KIND_INDIR && PpSsaIsTrackedIndir(op) &&
                    PpSsaDeadStoreWriteToSameMemCanUnkill(op)) {
                    unsigned i = 0;
                    for (tagTUPLIST *e = list; e; e = e->next, ++i) {
                        Tuple *store = e->tuple->dst;
                        if (PpSsaIndir1Compatible2(op, store) && Covers(op, store))
                            SbvClrBit(live, i);
                    }
                }
            }
            for (Tuple *op = t->src; op; op = op->next) {
                if (op->kind == KIND_INDIR || op->kind == KIND_SYM || op->kind == KIND_PAS) {
                    unsigned i = 0;
                    for (tagTUPLIST *e = list; e; e = e->next, ++i) {
                        Tuple *store = e->tuple->dst;
                        if (ItfPartialInterf(op, store) || SameIndirSymbol(op, store))
                            InlineSbvSetBit(live, i);
                    }
                }
            }
        }
        SbvCopy(used[block->number], live);
    }

    int changed;
    do {
        changed = 0;
        for (tagBLOCK *block = func->blocks->last; block; block = block->prev) {
            BlockEdge *edge = block->succs;
            if (edge) {
                int first = 1;
                for (; edge; edge = edge->next) {
                    tagBV *in = liveIn[edge->block->number];
                    if (first) {
                        SbvCopy(live, in);
                        first = 0;
                    } else {
                        SbvOr(live, in);
                    }
                }
            } else {
                SbvCopy(live, atExit);
            }
            unsigned number = block->number;
            InlineSbvCopy(liveOut[number], live);
            SbvOr(live, used[number]);
            tagBV *in = liveIn[number];
            if (!SbvCmp(live, in)) {
                SbvCopy(in, live);
                changed = 1;
            }
        }
    } while (changed);

    int removed = 0;
    bit = 0;
    while (list) {
        Tuple *t = list->tuple;
        if (!SbvTestBit(liveOut[t->block->number], bit)) {
            PpSsaTupRemove(t);
            removed = 1;
        }
        tagTUPLIST *next = list->next;
        list->next = tls_0.freeTuples;
        tls_0.freeTuples = list;
        list = next;
        ++bit;
    }

    for (unsigned n = 0; n < Read_blocks(&tls_0); ++n) {
        InlineSbvFree(liveIn[n]);
        InlineSbvFree(used[n]);
        InlineSbvFree(liveOut[n]);
    }
    SbvFree(live);
    SbvFree(atExit);
    return removed;
}
