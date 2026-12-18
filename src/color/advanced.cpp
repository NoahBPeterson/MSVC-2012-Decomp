// The harder parts of the old register allocator: splitting, ordering and spilling.
#include "color.h"

int __fastcall CanRecalc(Tuple *t);

// @ 0x101b9010 exact
tagBV *__fastcall HandleCurrUncolorable(tagSYM *sym, GLOBREGLASS_ENUM cls)
{
    tagBV *pbv = tls_115e0[cls];
    sym->flags |= 2;
    tagBV *result = BvAllocPbv((tagMEMPOOL)9);
    ((unsigned char *)result)[4] = 9;
    SbvSetBit(result, sym->globalRegno);
    InsertAdditionalSplitsOne(sym, pbv);
    if (tls_da20 == 0)
        tls_da20 = sym;
    if (!(sym->flags & 8) && CanRecalc((Tuple *)sym->bv40))
        TryToRecalc(sym);
    return result;
}

// @ 0x101baec0 open regalloc: prologue push order and BV register differ.
int __fastcall RestrictToReg(tagSYM *sym)
{
    int cost = CmdLoadCost((tagSYM *)sym->def) + sym->benefit;
    if (cost <= 0)
        return 0;
    int bestCount = 0;
    tagBV *bv = (tagBV *)sym->field_24;
    tagSYM *best = 0;
    for (tagPref *p = sym->prefs; p; p = p->next) {
        if (!SbvTestBit(bv, p->sym->globalRegno))
            continue;
        if (best && p->count <= bestCount)
            continue;
        best = p->sym;
        bestCount = p->count;
    }
    if (!best)
        return 0;
    SbvFreeList((tagBV *)sym->field_24);
    SbvSetBit((tagBV *)sym->field_24, best->globalRegno);
    sym->benefit = 1;
    return 1;
}

// @ 0x101b7520 open regalloc: bv spilled instead of t; extra callee-saved push.
Tuple *__fastcall ColMakeSplitPoint(Tuple *t, tagBV *a, tagBV *b, tagBV *c)
{
    if (a) {
        tagBV *bv = SbvCreateFrom(a);
        for (int pass = 0; pass < 2; pass++) {
            Tuple *p = pass == 0 ? t->dst : t->src;
            do {
                if (p->kind == 1) {
                    tagSYM *s = p->sym;
                    if (s->kind == 2)
                        SbvClrBit(bv, s->globalRegno);
                }
                p = p->next;
            } while (p);
        }
    }
    tagBV *nb = BvAllocPbv((tagMEMPOOL)9);
    ((unsigned char *)nb)[4] = 9;
    if (b) SbvMinus(nb, b);
    if (c) SbvOr(nb, c);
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

// @ 0x101b8e80 open other: airlock removal walk not reconstructed.
void __fastcall ForceNoAirlocks(tagSYM *sym)
{
    tagSYM *p = sym->symList;
    while (p != sym->symListEnd) {
        Tuple *t = (Tuple *)p->interf;
        if (t && t->opcode == 0x518 && t->dst && t->dst->sym == sym &&
            (t->dst->flags2 & 0x20000) && p->interf) {
            Tuple *q = *(Tuple **)((char *)p->interf + 4);
            if (q && q->kind == 0x1a)
                ColMakeSplitPointOne(q, sym->globalRegno);
            *(unsigned *)((char *)p->interf + 0x18) |= 0x40000;
            Tuple::Remove(t, 0);
        }
        p = p->nextList;
    }
}

// @ 0x101b9fd0 open other: benefit-ordered insertion not reconstructed.
tagSYM *__fastcall InsertByBenefit(tagSYM *list, tagSYM *sym)
{
    sym->nextList = 0;
    sym->prevList = 0;
    tagSYM *head = list;
    if (sym->def->kind == 0xd) {
        sym->nextList = head;
        head = sym;
    }
    tagSYM *p = head;
    while (p) {
        if (sym->benefit > p->benefit)
            break;
        p = p->nextList;
    }
    if (!p) {
        sym->prevList = head ? head->prevList : 0;
        if (head) head->nextList = sym;
    } else {
        sym->nextList = p;
        sym->prevList = p->prevList;
        if (p->prevList) p->prevList->nextList = sym;
        p->prevList = sym;
    }
    return head;
}

// @ 0x101bad50 open other: global register ordering walk not reconstructed.
tagBV *__fastcall OrderGlobregs(tagFUNC *, GLOBREGLASS_ENUM cls, tagBV *list)
{
    char *tls = (char *)tls_ca18;
    tagBV *pred = 0;
    tagSYM *head = (tagSYM *)list;
    for (unsigned long off = 0xca18; off < 0xda18; off += 4) {
        tagSYM *sym = *(tagSYM **)(tls + off + 8);
        if (!sym)
            continue;
        if ((int)RegClass[(sym->def->type >> 0xc) & 0x1f] != (int)cls)
            continue;
        if (sym->bv40 && *(int *)sym->bv40)
            continue;
        sym->flags |= 2;
        if (!pred) {
            pred = BvAllocPbv((tagMEMPOOL)9);
            ((unsigned char *)pred)[4] = 9;
        }
        SbvSetBit(pred, sym->globalRegno);
        InsertAdditionalSplitsOne(sym, tls_115e0[cls]);
        head = InsertInList(head, sym);
    }
    tls_da20 = head;
    return pred;
}

// @ 0x101bb490 open other: obvious spill scan not reconstructed.
void __fastcall SpillObvious(tagFUNC *func, GLOBREGLASS_ENUM cls, tagBV *bv, tagBV *bv2)
{
    tagBV *spilled = 0;
    for (;;) {
        unsigned long reg = SbvNext(bv);
        if (reg == (unsigned long)-1)
            break;
        tagSYM *sym = ColGetGlobreg(reg);
        if (sym->field_28 < 2 && sym->benefit > 0 &&
            sym->bv40 && (*(int *)((char *)sym->bv40 + 8) != 0x518)) {
            ColSpill(func, sym);
            if (!spilled) {
                spilled = BvAllocPbv((tagMEMPOOL)9);
                ((unsigned char *)spilled)[4] = 9;
                SbvSetBit(spilled, reg);
            }
        }
    }
    if (spilled) {
        SbvMinus(bv, spilled);
        if (bv2) SbvMinus(bv2, spilled);
        if (tls_ca1c) SbvMinus(tls_ca1c, spilled);
        SbvFree(spilled);
        tls_ca1c = 0;
        CorrectDeadBits(func, cls);
    }
}

// @ 0x101b8890 open other: hard last-use flagging not reconstructed.
void __fastcall FlagAsNotReallyLastUseHard(tagSYM *sym, Tuple *t)
{
    tagSYM *end = t->dst->sym;
    tagSYM *p = sym->symList;
    int a = SbvTestBit(*(tagBV **)((char *)p + 0x50), sym->globalRegno);
    int b = SbvTestBit(*(tagBV **)((char *)p + 0x4c), sym->globalRegno);
    int c = SbvTestBit(*(tagBV **)((char *)p + 0x4c), end->globalRegno);
    (void)c;
    while (p != sym->symListEnd) {
        if (p->interf && (*(int *)p->interf & 1)) {
            Tuple *q = *(Tuple **)((char *)p->interf + 4);
            if (q && q->kind == 1 && (q->flags2 & 0x4000)) {
                if (q->sym == sym) a = 0;
                if (q->sym == end) b = 1;
                if (a && b) q->flags2 |= 0x200;
            }
        }
        p = p->nextList;
    }
}

// @ 0x101b7fb0 open other: interference-component test not reconstructed.
int __fastcall ComponentKilled(tagSYM *sym, Tuple *t, Tuple *, tagSYM *end)
{
    unsigned regno = sym->regno;
    for (tagINTERF *p = end->interf; p; p = p->next) {
        if (!(p->bits & 1))
            continue;
        if (p->field_24 == (int)regno)
            return 1;
        if (ItfPasDirection((Tuple *)p->field_28, (Tuple *)sym) == -1)
            continue;
        if (ItfIsMemberOfPas((tagSYM *)p->field_28, sym->globalRegno))
            return 1;
    }
    return 0;
}

// @ 0x101b6f70 open other: pseudoreg colorability walk not reconstructed.
int __fastcall CanColorPseudoreg(Tuple *t, tagSYM *sym, tagSYM *other)
{
    if (RegFindInDstList(sym, t->dst, 0))
        return 0;
    Tuple *list = sym->def->src;
    for (Tuple *p = list; p; p = p->dst) {
        if ((p->type ^ t->type) & 0xfff)
            return 0;
        if (RegFindInSrcList(p->sym, t->src, 0))
            return 0;
        for (Tuple *r = p->src; r; r = r->src) {
            if (r->kind == 1 && r->sym->regno == other->regno)
                return 0;
            if (r->kind == 0xa && SbvTestBit(r->sym->bv40, other->globalRegno))
                return 0;
        }
    }
    return 1;
}
