// What the colouring loop calls in color.obj and hands an argument that is never read: the original's calls leave that
// argument out, so the one-file link has to see the functions. Each does what the original's function does as far as
// its arguments go; SpillObvious and OrderGlobregs stand whole in src/color/, the other two are shortened.
#pragma once
#include "coloring.h"

void __fastcall ColSpill(tagFUNC *func, tagSYM *sym);
void __fastcall CorrectDeadBits(tagFUNC *func);
int __fastcall RestrictToReg(tagSYM *sym);
void __fastcall InsertAdditionalSplitsOne(tagSYM *sym, tagBV *registers);
tagSYM *__fastcall InsertInList(tagSYM *sym, tagSYM *list);
Tuple *__fastcall FindPrevInstrBB(Tuple *t);

// Never called in practice: it asserts.
__declspec(noinline) int __fastcall BetterToDefer(tagSYM *)
{
    assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\colormd.c", 0x1bd);
}

__declspec(noinline) void __fastcall FoldTooCheapDefs(tagFUNC *func, tagBV *)
{
    for (tagBLOCK *block = func->blocks->first; block; block = block->next)
        for (Tuple *t = block->last; t != block->first; t = t->prev)
            if (t->opcode == 0x519 && t->src->reg->def_40)
                FindPrevInstrBB(t);
}

// Spills the values of the class that are used at most once and whose definition is no load.
__declspec(noinline) void __fastcall SpillObvious(tagFUNC *func, GLOBREGLASS_ENUM, tagBV *globregs, tagBV *split)
{
    tagBV *spilled = 0;
    for (unsigned long r = SbvNext(globregs); r != (unsigned long)-1; r = SbvNext(0)) {
        tagSYM *sym = ColGetGlobreg(r);
        if (sym->offset < 2 && sym->benefit_44 > 0 && sym->def_40 && sym->def_40->opcode != 0x518) {
            ColSpill(func, sym);
            if (!spilled) {
                spilled = BvAllocPbv(MEMPOOL_COLOR_BV);
                spilled->pool = MEMPOOL_COLOR_BV;
            }
            SbvSetBit(spilled, r);
        }
    }
    if (spilled) {
        SbvMinus(globregs, spilled);
        if (split)
            SbvMinus(split, spilled);
        SbvFree(spilled);
        tlsContext.newSplits = 0;
        CorrectDeadBits(func);
    }
}

// Puts the class's values on the list of uncolored ones, the highest priority first.
__declspec(noinline) tagBV *__fastcall OrderGlobregs(tagFUNC *, GLOBREGLASS_ENUM cls, tagBV *split)
{
    tagSYM *list = 0;
    tagBV *registers = tlsContext.regSet[cls];
    for (int i = 0; i < 0x400; i++)
        for (tagSYM *sym = tlsContext.globregs[i]; sym; sym = sym->classNext)
            if (RegClass[*(unsigned *)sym->variable >> 12 & 0x1f] == cls) {
                if (!sym->available->head && !(sym->flags & GLOBREG_SPLIT)) {
                    sym->flags |= GLOBREG_SPLIT;
                    if (!split) {
                        split = BvAllocPbv(MEMPOOL_COLOR_BV);
                        split->pool = MEMPOOL_COLOR_BV;
                    }
                    SbvSetBit(split, sym->regno);
                    InsertAdditionalSplitsOne(sym, registers);
                }
                list = InsertInList(sym, list);
            }
    tlsContext.uncolored = list;
    return split;
}

// Puts the value back on the list if it can still be restricted to a register, else spills it.
__declspec(noinline) tagBV *__fastcall SpillOrDefer(tagSYM *sym, tagFUNC *func, GLOBREGLASS_ENUM)
{
    if (!(sym->marks & MARK_AIRLOCK) && RestrictToReg(sym)) {
        sym->nextList = tlsContext.uncolored;
        if (tlsContext.uncolored)
            tlsContext.uncolored->prevList = sym;
        tlsContext.uncolored = sym;
        return 0;
    }
    ColSpill(func, sym);
    return 0;
}
