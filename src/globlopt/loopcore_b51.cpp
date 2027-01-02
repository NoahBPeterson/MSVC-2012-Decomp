// The loop optimiser: eliminating induction variables, the variable for a loop's count, and the pass over its blocks.
#include "loop.h"
#include "func.h"
#include "block.h"
#include "bitvector.h"
#include "accessors.h"
#include "context.h"

// The type's copy constructor is inline here, as the calls need it.
#define TUPLETYPE_COPY __forceinline
#include "tuple.h"
#include "symbol.h"

struct tagGOPTLIST;

// A value the loop optimiser has hashed.
struct HashedValue {
    int field_0;
    unsigned long opcode;           // 0x04
    TupleType type;                 // 0x08
    Tuple *operands;                // 0x0c
};

struct tagARC {
    int field_0;
    tagARC *next;                // 0x04
    tagBLOCK *block;                // 0x08
};




extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

void SbvAnd(tagBV *to, tagBV *from);
void SbvOr(tagBV *to, tagBV *from);
void SbvMinus(tagBV *to, tagBV *from);
void SbvSetBit(tagBV *bv, unsigned long bit);
void GoptOptimizeBlock(tagBLOCK *block, tagFUNC *func);
unsigned char LoptIsInductionVariable(Tuple *leaf);
unsigned char LoptIsRegionConstant(Tuple *leaf);
void LoptDeadStores(tagLOOP *loop, int);
tagBLOCK *LoptGetLastBlock(tagLOOP *loop);
void LoptNestedInit(tagLOOP *loop, int);
Tuple *LoptGenExpression(TupleType type, Tuple *t, Tuple *where, unsigned char);

enum { OP_ASSIGN = 0x510 };

CHECKED_READ(line)
static __forceinline void SetCurrentLine(tagFUNC *func, Tuple *t)
{
    tlsContext.line = Read_line(t);
    if (Read_line(t))
        tlsContext.sourceLine = Read_line(t) + func->firstLine;
}

static __forceinline TupleType &CountType() { return (TupleType &)tlsContext.tls_de00; }
// Read at every use, also in a loop.
static __forceinline Tuple *LoopCount()
{
    return *(Tuple *volatile *)&tlsContext.tls_ddf8;
}
static __forceinline unsigned short TypeSize(Tuple *t)
{
    unsigned short size = t->type.bits & 0xfff;
    __assume(size <= 0xfff);
    return size;
}
static __forceinline int PointerSize()
{
    int narrow = tlsContext.managed == 0;
    __assume(narrow <= 1);
    return narrow * 4 + 4;
}

// @ 0x1015edb0 forced 0,1,2,3,4,5,14,16,17,18,19,20,21,22,6,13,7,8,9,10,11,12,15; frame align pad; reg t312 eax
void LoptEliminateInductionVariables(tagLOOP *loop, tagFUNC *func)
{
    if (tlsContext.tls_dd8c->head) {
        tlsContext.sharesCse = 0;
        tlsContext.tls_de60 = 1;
        for (tagBLOCK *block = loop->firstBlock; block != loop->lastBlock->next; block = block->next) {
            GoptOptimizeBlock(block, func);
            Tuple *next;
            Tuple *end = block->last;
            for (Tuple *t = block->first->next; t != end; t = next) {
                next = t->next;
                switch (t->opcode) {
                case 0x52c:
                case 0x52d:
                    if (LoptIsInductionVariable(t->src) && LoptIsRegionConstant(t->src->next)
                        && next->opcode == OP_ASSIGN && next->state != 0xe
                        && !Tuple::CmpLeafs(t->dst, next->src) && !Tuple::CmpLeafs(t->next->dst, t->src)) {
                        t->state = 4;
                        t->next->state = 4;
                        next = t->next->next;
                        continue;
                    }
                }
                if (t->state == 4)
                    t->state = 0;
            }
        }
        tlsContext.tls_de60 = 0;
        do {
            tlsContext.tls_de63 = 0;
            LoptDeadStores(loop, 3);
        } while (tlsContext.tls_de63);
    }
}

// @ 0x1015eef0 forced 0,2,3,9,11,12,13,14,15,16,17,18,19,20,21,23,24,25,31,26,30,27,28,29,32,33,34,39,1,10,22,4,5,6,7,8,35,36,37,38
void LoptOptimizeBlocks(tagLOOP *loop, tagFUNC *func, int flags)
{
    tagBLOCK *first = (flags & 1) ? loop->preheader : loop->firstBlock;
    tagBLOCK *last = LoptGetLastBlock(loop);
    if (tlsContext.tls_ddb0->head) {
        for (tagARC *p = loop->firstBlock->predecessors; p; p = p->next)
            SbvOr(p->block->available, tlsContext.tls_ddb0);
        LoptNestedInit(loop->inner, 1);
    }
    if (flags & 4) {
        SbvAnd(first->prev->available, tlsContext.tls_e2a8);
        tlsContext.sharesCse = 1;
    } else {
        tlsContext.tls_de60 = 1;
    }
    tagBLOCK *end = last->next;
    for (tagBLOCK *block = first; block != end; block = block->next) {
        int inside = 0;
        for (tagLOOP *l = block->loop; !inside && l; l = l->parent) {
            if (l == loop)
                inside = 1;
        }
        tlsContext.trackLiveOut = !inside;
        GoptOptimizeBlock(block, func);
        tlsContext.trackLiveOut = 0;
    }
    if (flags & 4)
        tlsContext.sharesCse = 0;
    else
        tlsContext.tls_de60 = 0;
    tagBLOCK *stop = last->next;
    for (tagBLOCK *block = first; block != stop; block = block->next) {
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (t->opcode == OP_ASSIGN) {
                tagSYM *sym = t->indirectSym;
                _ReadWriteBarrier();        // tested in a register, and read again below
                if (sym && LoptIsInductionVariable(t->dst))
                    SbvSetBit(tlsContext.tls_ddb4, t->indirectSym->key);
            }
        }
    }
    if (tlsContext.tls_ddb0->head) {
        for (tagARC *p = loop->firstBlock->predecessors; p; p = p->next)
            SbvMinus(p->block->available, tlsContext.tls_ddb0);
        LoptNestedInit(loop->inner, 0);
    }
}

// @ 0x10157b50 forced 0,8,9,11,12,13,14,1,7,2,3,6,4,5~/10; frame align pad; reg _t$1 edx; reg _preheader$1 ecx; reg _dst$1 ecx; reg t490 ecx; reg t499 ecx
Tuple *LoptMakeLoopCountTemp(tagLOOP *loop, tagFUNC *func)
{
    if (tlsContext.tls_ddf8) {
        tagBLOCK *preheader = loop->preheader;
        Tuple *end = preheader->last;
        for (Tuple *t = preheader->first->next; t != end; t = t->next) {
            if ((t->flags & 1) && t->opcode == OP_ASSIGN) {
                Tuple *dst = t->dst;
                if (dst->kind == 2) {
                    Tuple *found = LoopCount();
                    if (dst->sym == found->sym)
                        return found;
                }
            }
        }
    }
    if (TypeSize(loop->count) < 8 && (int)(*(volatile unsigned short *)&loop->count->type.bits & 0xfff) == PointerSize())
        CountType().sizeBits = PointerSize();

    Tuple *count = Tuple::MakeTmpVar(CountType());
    tagSYM *sym = count->sym;
    sym->gflags |= 1;
    SbvSetBit(tlsContext.tls_dd8c, sym->key);
    SbvSetBit(tlsContext.tls_de14, sym->key);
    tlsContext.initializerPlace = loop->preheader->last;
    SetCurrentLine(func, Tuple::FindNextInstr(loop->landingPad->first));
    Tuple *value = LoptGenExpression(CountType(), loop->count, tlsContext.initializerPlace, 0);
    Tuple::MakeUnary(OP_ASSIGN, CountType(), count, value, Tuple::InsertBefore, tlsContext.initializerPlace);
    tlsContext.tls_ddf8 = Tuple::UseLeaf(count);
    return count;
}

