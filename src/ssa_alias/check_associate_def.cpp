// build: ltcg /O2
// Whether a definition covers an operand, or a rho is needed.
#include "decls.h"

// Two callees that write no memory: with their bodies here c2 reads fields again after the calls instead of keeping
// them. The same functions as in src/ssa_alias/ssa_t152.cpp and src/globregs/lists.cpp.
struct GlobregState {
    char field_0[0xdf34];
    tagSYM dummy;                                       // 0xdf34, stands for a register that is not known yet
};
extern __declspec(thread) GlobregState tls_0;
__declspec(noinline) int GrgIsDummyGlobreg(tagSYM *sym)
{
    return sym == &tls_0.dummy;
}
__declspec(noinline) tagSYM *SsaOptUnaliasedScalarSym(Tuple *t)
{
    if (t->kind == 2)
        return t->sym;
    if (t->kind == 1 && t->reg && t->reg->kind == 2 && GrgIsDummyGlobreg(t->reg))
        return t->sym;
    return t->reg ? t->reg : t->sym;
}

// A vector type of at most 16 bytes. Every test reads the type itself: with a barrier here, as in decls.h, c2 would not
// read sym->offset again but keep it in the frame.
static __forceinline bool IsShortVector(tagSYM *sym, unsigned base)
{
    return ((sym->type >> 12) & 0x1f) == base && ((unsigned short)sym->type & 0xfff) <= 0x10;
}

// Whether a partial definition of the symbol defines all of it: a register of at least four bytes.
static __forceinline bool IsWhole(tagSYM *sym)
{
    if (sym->kind != 1)
        return false;
    unsigned base = (sym->type >> 12) & 0x1f;
    if (((1 << base) & 0x1e) && ((unsigned short)sym->type & 0xfff) >= 4)
        return true;
    if (base == 5)
        return true;
    if ((IsShortVector(sym, 12) || IsShortVector(sym, 13) || IsShortVector(sym, 14)) && sym->size == 0x80)
        return true;
    return false;
}

// Whether a whole definition or one of its parts is compared with the operand.
enum Defined { WHOLE, PART };

// Where a symbol that would go up to `end` ends in its base.
template<Defined WHAT> static __forceinline int EndInBase(tagSYM *sym, int end)
{
    int baseEnd = sym->base->size;
    if (end < baseEnd)
        baseEnd = end;
    return baseEnd;
}

// Where the operand's symbol ends in its base. The size of the base is read first. Beside a whole definition the
// original works the end out from the symbol's offset in memory, beside a part from the offset that it holds already.
template<Defined WHAT> static int OperandEnd(tagSYM *sym, int offset);
template<> static __forceinline int OperandEnd<WHOLE>(tagSYM *sym, int)
{
    int baseEnd = sym->base->size;
    int end = sym->offset;
    __assume(end != 0x7fffffff);                       // keeps `end` a variable of its own; no symbol starts there
    end += sym->size;
    if (end < baseEnd)
        baseEnd = end;
    return baseEnd;
}
template<> static __forceinline int OperandEnd<PART>(tagSYM *sym, int offset)
{
    int baseEnd = sym->base->size;
    int end = offset + sym->size;
    if (end < baseEnd)
        baseEnd = end;
    return baseEnd;
}

// `end` is the offset of `defined` and becomes its end.
template<Defined WHAT> static __forceinline bool CoversAt(tagSYM *defined, int end, tagSYM *operand, int offset)
{
    if (end <= offset) {
        end += defined->size;
        if (EndInBase<WHAT>(defined, end) >= OperandEnd<WHAT>(operand, offset))
            return true;
    }
    return defined->number <= 0x20 && defined->number >= 0x11 && defined->base == operand;
}
static __forceinline bool OverlapsAt(tagSYM *a, int aOffset, tagSYM *b, int bOffset)
{
    return a == b || (aOffset < bOffset + b->size && bOffset < aOffset + a->size);
}

// @ 0x1005e290 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,16,17,18,19,20,15,21,22,23,24,25,26,27,28,29,61,30,31,32,33,34,35,36,37,38,40,41,43,44,42,45,46,47,48,49,67,68,56,57,39,50,51,52,53,54,55,59,65,60~,62,63,64~,58/69,70,71,72,66; lines docs/forced/1005e290.txt
tagOPTRENAME *SsaOptCheckAssociateDef(tagOPTRENAME *ren, Tuple *leaf, Tuple *t, tagBLOCK *block, int hash)
{
    tagSYM *sym = UnaliasedScalarSym(leaf);
    tagOPTRENAME *top = ren;
    if (top) {
        do {
            int offset = sym->offset;
            tagSYM *defSym = UnaliasedScalarSym(top->def);
            int defOffset = defSym->offset;
            if (CoversAt<WHOLE>(defSym, defOffset, sym, offset))
                break;
            if (IsWhole(defSym))
                break;
            if (OverlapsAt(defSym, defOffset, sym, offset)) {
                if (t->opcode != 0x52a) {
                    SsaOptInsertRho(leaf, t, ren, block);
                    top = SsaOptTos(hash, leaf);
                    break;
                }
                tagOPTRENAME *part = top->parts;
                if (part) {
                    Tuple *def = part->def;
                    do {
                        tagSYM *partSym = SsaOptUnaliasedScalarSym(def);
                        if (CoversAt<PART>(partSym, partSym->offset, sym, offset))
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
