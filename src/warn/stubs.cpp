// Warning passes (warn.obj): the search for uses of a symbol after an instruction, and the recursive use search.
// The declarations are written out here, as far as these functions use them.
#include "func.h"
#include "bitvector.h"
#include "context.h"
#include "fesymbol.h"
#include "symbol.h"
#include "tuple.h"
#include "block.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "accessors.h"
enum tagMEMPOOL { };

// Whether the symbol was recorded for the run-time checks.
static __forceinline int IsRecorded(tagSYMBOL *symbol)
{
    int recorded = symbol->field_3f_5;
    __assume(recorded < 2);
    return recorded;
}

class Tuple;

// One edge of the flow graph.
struct tagBLOCKLIST {
    tagBLOCKLIST *next;                                 // 0x00
    char pad_4[8];
    struct tagBLOCK *block;                             // 0x0c
    unsigned flags;                                     // 0x10
};

struct tagTUPLELIST {
    Tuple *tup;                                         // 0x00
    tagTUPLELIST *next;                                 // 0x04
};

enum { OP_ASSIGN_ADDR = 0x510 };

#define KIND_BIT(t) (1 << (t)->kind)

char *getmem(unsigned pool, unsigned size);
tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvSetBit(tagBV *bv, unsigned long bit);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);

// The walk of WarnFindMultipleUse; a use it cannot follow ends it with 0.
static __forceinline int FindMultipleUse(Tuple *t, tagSYM *sym, tagTUPLELIST **list)
{
    int found = 0;
    *list = 0;
    Tuple *start = t->next;
    tagBLOCK *block = Tuple::FindBlock(t);
    tagBV *killed = BvAllocPbv((tagMEMPOOL)8);
    killed->pool = 8;
    tagBV *reached = BvAllocPbv((tagMEMPOOL)8);
    reached->pool = 8;
    SbvSetBit(reached, block->number_u);
    do {
        unsigned long number = block->number_u;
        if (!SbvTestBit(killed, number) || SbvTestBit(reached, number)) {
            for (Tuple *tup = block->first->next; tup != block->last; tup = tup->next) {
                if (!tup)
                    break;
                if (start) {
                    if (start != tup)
                        continue;
                    start = 0;
                }
                if (tup->flags & TUPLE_IS_INSTR) {
                    if (Tuple::FindSrcSym(tup, sym)) {
                        Tuple *use = tup;
                        if (tup->opcode == OP_ASSIGN_ADDR) {
                            Tuple *dst = tup->dst;
                            if (!(KIND_BIT(dst) & 6) || !dst->sym->field_18)
                                return 0;
                            use = Tuple::FindUse(tup, 0);
                        }
                        if (use) {
                            tagTUPLELIST *entry = (tagTUPLELIST *)getmem(8, 8);
                            entry->next = *list;
                            entry->tup = use;
                            *list = entry;
                            found = 1;
                        }
                    }
                    if (Tuple::FindDstSym(tup, sym)) {
                        SbvSetBit(killed, number);
                        break;
                    }
                } else if (KIND_BIT(tup) & 0xffe && KIND_BIT(tup) & 6) {
                    tagSYM *other = tup->sym;
                    if (other == sym
                        || other->base == sym->base && other->offset < sym->size + sym->offset
                            && sym->offset < other->size + other->offset) {
                        SbvSetBit(killed, number);
                        break;
                    }
                }
            }
        }
        bool fromReached = SbvTestBit(reached, number) != 0;
        for (tagBLOCKLIST *succ = (tagBLOCKLIST *)block->succs; succ; succ = succ->next)
            if (!fromReached)
                SbvSetBit(killed, succ->block->number_u);
            else
                SbvSetBit(reached, succ->block->number_u);
        block = block->next;
    } while (block);
    return found;
}

// @ 0x101ec340 forced reg t418 eax; frame align pad; order 0 5 < 1 < 4
int WarnFindMultipleUse(Tuple *t, tagSYM *sym, tagTUPLELIST **list)
{
    int found = FindMultipleUse(t, sym, list);
    _ReadWriteBarrier();
    if (!found)
        *list = 0;
    return found;
}

struct CALLTARGET {
    char pad_0[0x14];
    tagSYMBOL *symbol;                                  // 0x14
};
struct CALLTARGETS {
    CALLTARGET *first;                                  // 0x00
};


int ApparentlyLegalUseBeforeDef(Tuple *t, Tuple *use);
void RtcUninitAddSym(tagSYM *sym);
tagSYM *SSGetBESym(tagSYMBOL *symbol);
unsigned short *und_namew(tagSYMBOL *symbol, int);
void __cdecl warning(unsigned level, int number, ...);

CHECKED_READ(line)
CHECKED_READ(uses)
CHECKED_READ(sets)
CHECKED_READ(sym)
CHECKED_READ(offset)
CHECKED_READ(prev)

static __forceinline bool Overlaps(tagSYM *a, tagSYM *b)
{
    return a->base == b->base
        && (a == b || a->offset < b->size + b->offset && b->offset < a->size + a->offset);
}

// The symbol an index stands for. The assertion on the reference makes no code; it keeps each read of the table's address a
// read of its own, as in the original.
static __forceinline tagSYM *AutoSym(unsigned long index)
{
    tagSYM **&syms = tlsContext.syms;
    __assume(&syms != 0);
    return syms[index];
}

// The same for a symbol's offset, which the original reads again for the second compare below.
static __forceinline int OffsetOf(tagSYM *sym)
{
    int &offset = sym->offset;
    __assume(&offset != 0);
    return offset;
}

// The byte ranges of Overlaps, for a symbol and an index. The original has the end of the symbol before it looks the other
// one up.
static __forceinline bool SharesBytes(tagSYM *sym, unsigned long index)
{
    if (OffsetOf(sym) >= AutoSym(index)->size + Read_offset(AutoSym(index)))
        return false;
    int end = sym->size + sym->offset;
    if (AutoSym(index)->offset >= end)
        return false;
    return true;
}

enum { OP_CATCH_BEGIN = 0x5a3, OP_CATCH_END = 0x5a4, OP_CATCH_CALL = 0x5ae };

// Whether some path from the start of this block uses the symbol before anything assigns it.
// @ 0x101ebf70 forced frame align on
int RecursivelyFindUseWithoutDef(tagFUNC *func, tagBLOCK *block, unsigned long index)
{
    int level = 0;
    block->flags |= 2;
    for (Tuple *t = block->first->next; t != block->last; t = t->next) {
        if (t->opcode == OP_CATCH_BEGIN)
            level++;
        else if (t->opcode == OP_CATCH_END)
            level--;
        else if (t->opcode == OP_CATCH_CALL) {
            if (t->field_28)
                level++;
            else
                level--;
        }
        if (level > 0)
            continue;
        if (!(t->flags & TUPLE_IS_INSTR) || !(Read_uses(t) || Read_sets(t)))
            continue;
        ((unsigned &)tlsContext.line) = Read_line(t);
        if (Read_line(t))
            ((unsigned long &)tlsContext.sourceLine) = Read_line(t) + func->firstLine;
        if (Read_uses(t) || Read_sets(t) && (Read_sets(t) & 2)) {
            for (Tuple *src = t->src; src; src = src->next) {
                if ((src->kind == 2 || src->kind == 3 && !(Read_sets(t) & 2)) && Read_sym(src)->index_38) {
                    if (Read_sym(src)->index_38 != index)
                        continue;
                    unsigned long base = tlsContext.syms[index]->base->index_38;
                    if (!ApparentlyLegalUseBeforeDef(t, src)) {
                        if (tlsContext.uninitChecks) {
                            RtcUninitAddSym(tlsContext.syms[index]);
                            if (tlsContext.syms[base]->base->symbol->field_3f_5)
                                return 1;
                        }
                        warning(4, 0x2bd, und_namew(tlsContext.syms[base]->symbol, 1));
                        tagSYMBOL *symbol = tlsContext.syms[base]->symbol;
                        if (symbol->storageClass_3b == 3 || symbol->storageClass_3b == 4 || symbol->storageClass_3b == 0xc)
                            warning(4, 0x2bf, und_namew(symbol, 1));
                    }
                    return 1;
                }
                if (src->kind == 3) {
                    tagSYM *sym = src->sym;
                    if (!sym->index_38)
                        continue;
                    if (tlsContext.uninitChecks && IsRecorded(sym->base->symbol))
                        return 1;
                    if (sym->base == AutoSym(index)->base && (sym == AutoSym(index) || SharesBytes(sym, index))
                        && t->opcode != 0x52b)
                        return 0;
                }
            }
        }
        unsigned char sets = Read_sets(t);
        if (sets) {
            tagSYM *sym = tlsContext.syms[index];
            if (sets & 8)
                return 0;
            if (sets & 4) {
                if (Overlaps(SSGetBESym(((CALLTARGETS *)t->callDescr)->first->symbol), sym))
                    return 0;
            } else if (sets & 1) {
                for (Tuple *dst = t->dst; dst; dst = dst->next)
                    if (dst->kind == 2 && dst->sym->index_38 && Overlaps(dst->sym, sym))
                        return 0;
            }
        }
    }
    for (;;) {
        tagBLOCK *best = 0;
        int lowest = 100000;
        for (tagBLOCKLIST *succ = (tagBLOCKLIST *)block->succs; succ; succ = succ->next) {
            tagBLOCK *to = succ->block;
            int number = to->number_u;
            if (number == -1)
                continue;
            if (block->last && Read_prev(block->last) && Read_prev(block->last)->opcode == 0x54e)
                continue;
            if (!(to->flags & 2) && (succ->flags & 1) && number < lowest) {
                lowest = number;
                best = to;
            }
        }
        if (!best)
            return 0;
        if (RecursivelyFindUseWithoutDef(func, best, index) == 1)
            return 1;
    }
}
