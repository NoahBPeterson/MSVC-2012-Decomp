// build: /O2
// Whether a definition covers an operand, or a rho is needed.
#include "decls.h"

// Where the symbol ends in its base.
static __forceinline int EndOf(tagSYM *sym)
{
    int end = sym->offset + sym->size;
    int baseEnd = sym->base->size;
    return end < baseEnd ? end : baseEnd;
}

// The same three with the offset of the operand's symbol read once, before the loop over the definitions.
static __forceinline int EndOf(tagSYM *sym, int offset)
{
    int baseEnd = sym->base->size;
    int end = offset + sym->size;
    return baseEnd <= end ? baseEnd : end;
}
static __forceinline bool CoversAt(tagSYM *whole, tagSYM *part, int offset)
{
    if (whole->offset <= offset && EndOf(whole) >= EndOf(part, offset))
        return true;
    return whole->number <= 0x20 && whole->number >= 0x11 && whole->base == part;
}
static __forceinline bool OverlapsAt(tagSYM *a, tagSYM *b, int offset)
{
    return a == b || (a->offset < offset + b->size && offset < a->offset + a->size);
}

// @ 0x1005e290 open 88% regalloc: same blocks; the operand's offset is read once, before the loop (that gave 3 points). 0xfff is spilled, the ends of the two symbols sit in other registers. A search over register, spill and priority lines stays far from a proof (about 75 instructions), with a guessed profile (`counts entry=1000 fill`) 93% of the instructions agree
tagOPTRENAME *SsaOptCheckAssociateDef(tagOPTRENAME *ren, Tuple *leaf, Tuple *t, tagBLOCK *block, int hash)
{
    tagSYM *sym = UnaliasedScalarSym(leaf);
    tagOPTRENAME *top = ren;
    if (top) {
        int offset = sym->offset;
        do {
            tagSYM *defSym = UnaliasedScalarSym(top->def);
            if (CoversAt(defSym, sym, offset))
                break;
            if (IsWholeReg(defSym))
                break;
            if (OverlapsAt(defSym, sym, offset)) {
                if (t->opcode != 0x52a) {
                    SsaOptInsertRho(leaf, t, ren, block);
                    top = SsaOptTos(hash, leaf);
                    break;
                }
                tagOPTRENAME *part = top->parts;
                if (part) {
                    Tuple *def = part->def;
                    do {
                        if (CoversAt(SsaOptUnaliasedScalarSym(def), sym, offset))
                            return top->parts;
                        part = part->parts;
                    } while (part);
                }
            }
            top = top->covering;
        } while (top);
        _ReadWriteBarrier();                            // keeps the breaks from skipping the next test
        if (!top && t->opcode != 0x52a) {
            SsaOptInsertRho(leaf, t, ren, ren->block);
            top = SsaOptTos(hash, leaf);
        }
    }
    return top;
}
