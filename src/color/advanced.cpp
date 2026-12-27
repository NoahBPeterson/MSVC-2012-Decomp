// The harder parts of the old register allocator: splitting, ordering and spilling.
#include "color.h"
#include "context.h"

// The sparse bit vector's first word is null exactly when no bit is set.
struct tagBV {
    void *head;                                         // 0x00  0: no bit is set
    unsigned char pool;                                 // 0x04
};

int __fastcall CanRecalc(Tuple *t);

// @ 0x101b9010 exact
tagBV *__fastcall HandleCurrUncolorable(tagSYM *sym, GLOBREGLASS_ENUM cls)
{
    tagBV *pbv = tlsContext.regSet[cls];
    sym->flags |= 2;
    tagBV *result = BvAllocPbv((tagMEMPOOL)9);
    ((unsigned char *)result)[4] = 9;
    SbvSetBit(result, sym->globalRegno);
    InsertAdditionalSplitsOne(sym, pbv);
    if (tlsContext.uncolored == 0)
        tlsContext.uncolored = sym;
    if (!(sym->flags & 8) && CanRecalc((Tuple *)sym->bv40))
        TryToRecalc(sym);
    return result;
}

// @ 0x101b7520 exact
Tuple *__fastcall ColMakeSplitPoint(Tuple *t, tagBV *a, tagBV *b, tagBV *c)
{
    tagBV *nb;
    if (a) {
        nb = SbvCreateFrom(a);
        for (int pass = 0; pass < 2; pass++) {
            Tuple *p = pass == 0 ? t->dst : t->src;
            while (p) {
                if (p->kind == 1) {
                    tagSYM *s = p->sym;
                    if (s->kind == 2)
                        SbvClrBit(nb, s->globalRegno);
                }
                p = p->next;
            }
        }
    } else {
        nb = BvAllocPbv((tagMEMPOOL)9);
        nb->pool = 9;
    }
    if (b) SbvMinus(nb, b);
    if (c) SbvOr(nb, c);
    if (nb->head == 0) {
        SbvFree(nb);
        return 0;
    }
    Tuple *split = Tuple::MakeSplit(nb);
    Tuple::InsertAfter(t, split);
    return split;
}

// A split point that splits one global register number out of `t`: a bit vector for a single symbol (the byte at +4
// is the number of symbols it may hold) with that one bit set, made into a split tuple and inserted after `t`.
// @ 0x101b75d0 exact
Tuple *__fastcall ColMakeSplitPointOne(Tuple *t, unsigned long reg)
{
    tagBV *bv = BvAllocPbv((tagMEMPOOL)9);
    ((unsigned char *)bv)[4] = 9;
    SbvSetBit(bv, reg);
    Tuple *split = Tuple::MakeSplit(bv);
    Tuple::InsertAfter(t, split);
    return split;
}

struct AirlockBlock;
struct AirlockEdge {
    AirlockEdge *next;
    char pad_4[8];
    AirlockBlock *block;
};

struct AirlockBlock {
    AirlockBlock *next;
    char pad_4[8];
    AirlockEdge *edges;
    char pad_10[8];
    unsigned flags;
    Tuple *first;
    Tuple *last;
    char pad_24[0x24];
    tagBV *live;
};

// @ 0x101b8e80 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg t ebx
void __fastcall ForceNoAirlocks(tagSYM *sym)
{
    AirlockBlock *block = (AirlockBlock *)sym->symList;
    for (;;) {
        for (Tuple *t = block->first, *next; t != block->last; t = next) {
            next = t->next;
            if (t->opcode == 0x518 && t->dst->sym == sym && (t->dst->flags2 & 0x20000)) {
                AirlockEdge *edge = block->edges;
                if (!edge)
                    continue;
                unsigned reg = sym->globalRegno;
                while (edge) {
                    if (SbvTestBit(edge->block->live, reg)) {
                        Tuple *where = edge->block->first;
                        if (where->next->kind == 0x1a)
                            where = where->next;
                        ColMakeSplitPointOne(where, reg);
                        edge->block->flags |= 0x40000;
                        Tuple::Remove(t, 0);
                        break;
                    }
                    edge = edge->next;
                }
            }
        }
        if (block == (AirlockBlock *)sym->symListEnd)
            break;
        block = block->next;
    }
}

// @ 0x101b9fd0 exact
tagSYM *__fastcall InsertByBenefit(tagSYM *list, tagSYM *sym)
{
    int start;
    sym->nextList = 0;
    sym->prevList = 0;
    if (((tagSYM *)sym->def)->kind == 0xd) {
        tagSYM *prev;
        for (prev = list; prev->nextList; prev = prev->nextList)
            ;
        prev->nextList = sym;
        sym->prevList = prev;
        start = prev->start;
    } else {
        tagSYM *cur = list;
        while (!(cur->flags & 0x40)) {
            if (!cur->nextList)
                break;
            cur = cur->nextList;
        }
        if (!(cur->flags & 0x40)) {
            cur->nextList = sym;
            sym->prevList = cur;
            start = cur->start;
        } else if ((sym->benefit <= cur->benefit || ((tagSYM *)cur->def)->kind == 0xd) && cur == list) {
            sym->nextList = list;
            start = list->start;
            list->prevList = sym;
            list = sym;
        } else {
            while (sym->benefit > cur->benefit && ((tagSYM *)cur->def)->kind != 0xd) {
                if (!cur->nextList)
                    break;
                cur = cur->nextList;
            }
            if (cur->benefit < sym->benefit && ((tagSYM *)cur->def)->kind != 0xd) {
                cur->nextList = sym;
                sym->prevList = cur;
            } else {
                sym->nextList = cur;
                sym->prevList = cur->prevList;
                cur->prevList->nextList = sym;
                cur->prevList = sym;
            }
            start = cur->start;
        }
    }
    sym->start = start;
    return list;
}

// @ 0x101bb490 forced conv ?CorrectDeadBits@@YIXPAUtagFUNC@@W4GLOBREGLASS_ENUM@@@Z dead=1
void __fastcall SpillObvious(tagFUNC *func, GLOBREGLASS_ENUM cls, tagBV *bv, tagBV *split)
{
    tagBV *spilled = 0;
    for (unsigned long reg = SbvNext(bv); reg != (unsigned long)-1; reg = SbvNext(0)) {
        tagSYM *sym = ColGetGlobreg(reg);
        if (sym->field_28 >= 2)
            continue;
        // Nonpositive benefit spills even if there is no defining tuple.
        if (sym->benefit > 0) {
            Tuple *def = (Tuple *)sym->bv40;
            if (!def || def->opcode == 0x518)
                continue;
        }
        ColSpill(func, sym);
        if (!spilled) {
            spilled = BvAllocPbv((tagMEMPOOL)9);
            spilled->pool = 9;
        }
        SbvSetBit(spilled, reg);
    }
    if (spilled) {
        SbvMinus(bv, spilled);
        if (split) {
            SbvMinus(split, spilled);
        } else if (tlsContext.newSplits) {
            // Without an explicit set, remove only the spills from pending splits.
            SbvMinus(tlsContext.newSplits, spilled);
            if (!tlsContext.newSplits->head) {
                SbvFree(tlsContext.newSplits);
                tlsContext.newSplits = 0;
            }
        }
        SbvFree(spilled);
        CorrectDeadBits(func, cls);
    }
}

// A block as FlagAsNotReallyLastUseHard walks it.
struct LiveBlock {
    LiveBlock *next;                                    // 0x00
    char pad_4[0x18];
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
    char pad_24[0x28];
    tagBV *liveOut;                                     // 0x4c  global registers live at the end
    tagBV *touched;                                     // 0x50  global registers live anywhere in the block
};

// Walks the blocks of the live range in order, and each block backwards. A last use of `sym` or of the copy's destination is not really the
// last one where the other of the two is still live.
// @ 0x101b8890 exact
void __fastcall FlagAsNotReallyLastUseHard(tagSYM *sym, Tuple *t)
{
    tagSYM *other = t->dst->sym;
    for (LiveBlock *block = (LiveBlock *)sym->symList;; block = block->next) {
        if (!SbvTestBit(block->touched, sym->globalRegno))
            continue;
        int symLive = SbvTestBit(block->liveOut, sym->globalRegno);
        int otherLive = SbvTestBit(block->liveOut, other->globalRegno);
        for (Tuple *p = block->last; p != block->first; p = p->prev) {
            if (p->flags & 1) {
                for (Tuple *d = p->dst; d; d = d->next) {
                    if (d->kind == 1) {
                        if (d->sym == sym)
                            symLive = 0;
                        else if (d->sym == other)
                            otherLive = 0;
                    }
                }
                for (Tuple *u = p->src; u; u = u->next) {
                    if (u->kind == 1 && (u->flags2 & 0x4000)) {
                        if (u->sym == sym) {
                            symLive = 1;
                            if (otherLive)
                                u->flags2 |= 0x200;
                        } else if (u->sym == other) {
                            otherLive = 1;
                            if (symLive)
                                u->flags2 |= 0x200;
                        }
                    }
                }
            }
        }
        if (block == (LiveBlock *)sym->symListEnd)
            break;
    }
}

// @ 0x101b7fb0 exact
int __fastcall ComponentKilled(tagSYM *sym, Tuple *t, Tuple *from, tagSYM *end)
{
    int alive = 1;
    Tuple *p = from;
    if (t == p)
        return 0;
    tagSYM *cls = (tagSYM *)sym->interf;
    for (p = p->prev; p != t; p = p->prev) {
        if (p->flags & 1) {
            if (alive) {
                for (Tuple *q = p->dst; q; q = q->next) {
                    switch (q->kind) {
                    case 1:
                        if (q->sym == end) {
                            alive = 0;
                            break;
                        }
                        // A register operand for another symbol falls through to the range test.
                    case 2: {
                        tagSYM *other = (tagSYM *)q->field_24;
                        if (cls == (tagSYM *)other->interf) {
                            if (sym == other)
                                return 1;
                            if (sym->field_28 >= other->field_24 + other->field_28)
                                break;
                            if (other->field_28 >= sym->field_24 + sym->field_28)
                                break;
                            return 1;
                        }
                        break;
                    }
                    case 6:
                        if (ItfIsMemberOfPas(cls, (unsigned long)q->sym))
                            return 1;
                        break;
                    case 11:
                        if (ItfPasDirection(p, q) != -1 &&
                            ItfIsMemberOfPas(cls, q->field_24))
                            return 1;
                        break;
                    }
                }
            } else {
                for (Tuple *r = p->src; r; r = r->next)
                    if (r->kind == 1 && r->sym == end)
                        alive = 1;
            }
        } else if (p->kind == 0x19 && p->sym) {
            alive = SbvTestBit(*(tagBV **)((char *)p->sym->def + 0x4c), end->globalRegno);
        }
    }
    return 0;
}
