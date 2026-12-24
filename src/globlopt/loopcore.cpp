// The loop optimiser's phase drivers and the passes that rewrite induction
// variables in place. The offsets and the order of calls are read off the
// disassembly of 17.00.61030.
#include "loptint.h"
#include "accessors.h"

CHECKED_READ(field_1c)

// @ 0x1015bed0 forced 0,1,2,3,4,5,6,8,7; frame align pad
void LoptTerm(tagLOOP *)
{
    HshRemoveInductionVariables();
    tagSBVNEXTPOS pos;
    unsigned long key;
    for (key = SbvNextEx(tls_dd94, &pos); key != (unsigned long)-1; key = SbvNextEx(0, &pos))
        SymKeyToSym(key)->field_3a &= 0xfff9;
    for (key = SbvNextEx(tls_dd8c, &pos); key != (unsigned long)-1; key = SbvNextEx(0, &pos)) {
        tagSYM *sym = SymKeyToSym(key);
        sym->field_60 = 0;
        sym->field_5c = 0;
    }
    SbvFreeList(tls_dd8c);
    SbvFreeList(tls_dda4);
    SbvFreeList(tls_dd94);
    SbvFreeList(tls_dd98);
    SbvFreeList(tls_ddac);
    SbvFreeList(tls_ddb8);
    SbvFreeList(tls_dd9c);
    SbvFreeList(tls_dda0);
    SbvFreeList(tls_dda8);
    SbvFreeList(tls_ddb0);
    SbvFreeList(tls_ddb4);
    SbvFreeList(tls_ddbc);
    SbvFreeList((tagBV *)tls_dd90);
    GoptListTerm();
    if (tls_ddf8) {
        Tuple::Free((Tuple *)tls_ddf8);
        tls_ddf8 = 0;
    }
    LoptCalcTerm();
    LoptScratchTerm();
    tls_dde0 = 0;
}

// @ 0x1015b9e0 open regalloc: the build keeps the candidate in esi and the increment in ebx with a different spill order; the original reloads the loop and function pointers from the frame between calls
void LoptSubsumeInductionVariables(tagLOOP *loop, tagFUNC *func)
{
    tagBLOCK *block = loop->field_4;
    if (!block)
        return;
    while (!*(void **)((char *)block + 0x30))
        block = (tagBLOCK *)block->field_0;

    tls_ddc0 = 0;
    tls_ddc4 = 0;
    tls_ddc8 = 0;
    tls_ddcc = 0;
    tls_ddd0 = (Tuple *)-1;
    tls_ddd4 = (Tuple *)-1;
    LoptFindCandidates(loop, 5);
    for (Tuple *cand = LoptGetCandidate(); cand; cand = LoptGetCandidate()) {
        void *info = LoptGetSubsumeInfo((Tuple *)cand->dst, loop);
        Tuple *inc = LoptFindIncrementAddSub((tagSYM *)((Tuple *)cand->src)->field_24, loop);
        if (!inc || ((Tuple *)info)->opcode != inc->opcode)
            continue;
        Tuple *a = LoptGetRegionConstantValue((Tuple *)((Tuple *)info)->src, func, loop);
        Tuple *b = LoptGetRegionConstantValue((Tuple *)inc->src, func, loop);
        Tuple *c = LoptGetRegionConstantValue((Tuple *)*(void **)((char *)block + 0x28), func, loop);
        if (UseKind(a) != 7 || UseKind(b) != 7 || UseKind(c) != 7)
            continue;
        __int64 product = allmul((__int64)(unsigned)a->field_28 | ((__int64)a->field_2c << 32),
                                 (__int64)(unsigned)c->field_28 | ((__int64)c->field_2c << 32));
        if ((unsigned)product != (unsigned)b->field_28
            || (unsigned)(product >> 32) != (unsigned)b->field_2c)
            continue;
        Tuple *use = inc->next;
        ReplaceSrc(use, (Tuple *)use->src, cand);
        tls_ddc0 = (tagGOPTLIST *)GoptListRemove(tls_ddc0, inc);
        Remove(inc);
        GoptRehashLexicalHelper(use, 0, 0, 0);
    }
}

// @ 0x1015a9c0 open layout: the original moves the rare FindUse/region-constant path into a cold piece; the build keeps it in line with a different loop rotation
void LoptLinearFunctionTestReplace(tagLOOP *loop, tagFUNC *func)
{
    tls_de54 = ((tagBLOCK *)loop->field_10)->field_20;
    Tuple *after = FindNextInstr(((tagBLOCK *)loop->field_c)->field_1c);
    unsigned short instrNo = after ? (unsigned short)after->line : 0;
    tls_ddc0 = 0;
    tls_ddc4 = 0;
    tls_ddc8 = 0;
    tls_ddcc = 0;
    tls_ddd0 = (Tuple *)-1;
    tls_ddd4 = (Tuple *)-1;
    if (!LoptFindCandidates(loop, 2))
        return;
    Tuple *cand = LoptGetCandidate();
    if (!cand) {
        if (tls_ddd0 != (Tuple *)-1)
            LoptOptimizeLandingPadPhase1(loop, func);
        return;
    }
    Tuple *use = FindUse(cand, (Tuple *)&instrNo);
    if (use->kind == 0x11) {
        tls_dcbc = (unsigned short)cand->line;
        if (cand->line)
            tls_dcb0 = (unsigned short)cand->line + func->field_48;
        LoptLFTRCmp(loop, func, cand);
    } else {
        tls_dcbc = instrNo;
        if (instrNo)
            tls_dcb0 = instrNo + func->field_48;
        Tuple *t = (Tuple *)loop->field_28;
        t = t->next;
        Tuple *a = LoptGenExpression((Tuple *)*(void **)((char *)t + 8), 0, 0, 0);
        Tuple *b = LoptGenExpression((Tuple *)*(void **)((char *)t + 0xc), 0, 0, 0);
        unsigned long op = LoptTranslateOpcode(t->type.bits);
        Tuple *cmp = MakeTmpBinary(op, TupleType(), a, b, InsertBefore, 0);
        Tuple *sym = MakeSym(0x4fc, TupleType(), (tagSYM *)tls_ddd0);
        Tuple *assign = MakeUnary(0x510, TupleType(), sym, InsertBefore, 0);
        tls_ddd0 = (Tuple *)assign->dst;
        LoptOptimizeLandingPadPhase1(loop, func);
    }
}

// @ 0x10157b50 open layout: the original moves the type-tag fixup and the existing-count scan into a cold piece; the build keeps them in line with a different loop rotation
Tuple *LoptMakeLoopCountTemp(tagLOOP *loop, tagFUNC *func)
{
    if (tls_ddf8)
        return (Tuple *)tls_ddf8;
    if (((*(unsigned short *)((char *)loop->field_28 + 0x10)) & 0xfff) >= 8) {
        unsigned long n = tls_123f4 == 0;
        unsigned want = (unsigned)(n * 4 + 4);
        tls_de00 ^= (want ^ (unsigned)tls_de00) & 0xfff;
    }
    TupleType type;
    type.bits = (unsigned)tls_de00;
    Tuple *tmp = MakeTmpVar(type, 0);
    Tuple *sym = (Tuple *)tmp->field_24;
    *(unsigned short *)((char *)sym + 0x3a) |= 1;
    SbvSetBit(tls_dd8c, (unsigned long)sym->line);
    SbvSetBit(tls_de14, (unsigned long)sym->line);
    tls_de54 = ((tagBLOCK *)loop->field_10)->field_20;
    Tuple *instr = FindNextInstr(((tagBLOCK *)loop->field_c)->field_1c);
    tls_dcbc = instr ? (unsigned short)instr->line : 0;
    if (instr && instr->line)
        tls_dcb0 = (unsigned short)instr->line + func->field_48;
    Tuple *expr = LoptGenExpression((Tuple *)loop->field_28, 0, 0, 0);
    Tuple *assign = MakeUnary(0x510, TupleType(), expr, InsertBefore, (Tuple *)tls_de54);
    UseLeaf(tmp);
    tls_ddf8 = assign;
    return tmp;
}
