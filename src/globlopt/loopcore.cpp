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
