// build: /O2
// The end of a block: its definitions get their places in the dominance frontier.
#include "decls.h"
#include "context.h"

// NextBit's first call: the cursor's own node and bits are read when there is no vector.
static __forceinline unsigned long FirstBitOf(tagBV *bv, const tagSBVNEXTPOS &cursor, tagSBV *&node, BitWord &bits)
{
    if (bv) {
        node = bv->head;
        if (node)
            bits = node->bits;
        else
            bits = 0;
    } else {
        node = cursor.node;
        bits = cursor.remaining;
        if (!bits) {
            if (!node)
                return ~0UL;
            node = node->next;
            if (!node)
                return ~0UL;
            bits = node->bits;
        }
    }
    unsigned long low = (unsigned long)bits;
    unsigned long word, base;
    if (low) {
        base = 0;
        word = low;
    } else {
        base = 32;
        word = (unsigned long)(bits >> 32);
    }
    unsigned long offset;
    if (!_BitScanForward(&offset, word))
        return ~0UL;
    unsigned long pos = offset + base;
    __assume(pos < 64);                                 // keeps the sum apart from the next one
    unsigned long bit = node->firstBit + pos;
    bits &= BIT_clear_masks[bit & 63];
    return bit;
}
static __forceinline unsigned long FirstBit(tagBV *bv, const tagSBVNEXTPOS &cursor, tagSBV *&node, BitWord &bits)
{
    unsigned long bit = FirstBitOf(bv, cursor, node, bits);
    __assume(bit == ~0UL || node != 0);
    return bit;
}

// The later calls: NextBit of decls.h, but with the base set before the word, as the original does in both scans.
static __forceinline unsigned long FollowingBitOf(tagBV *bv, tagSBV *&node, BitWord &bits)
{
    if (bv) {
        node = bv->head;
        if (node)
            bits = node->bits;
        else
            bits = 0;
    } else if (!bits) {
        if (!node)
            return ~0UL;
        node = node->next;
        if (!node)
            return ~0UL;
        bits = node->bits;
    }
    unsigned long low = (unsigned long)bits;
    unsigned long word, base;
    if (low) {
        base = 0;
        word = low;
    } else {
        base = 32;
        word = (unsigned long)(bits >> 32);
    }
    unsigned long offset;
    if (!_BitScanForward(&offset, word))
        return ~0UL;
    unsigned long pos = offset + base;
    __assume(pos < 64);                                 // keeps the sum apart from the next one
    unsigned long bit = node->firstBit + pos;
    bits &= BIT_clear_masks[bit & 63];
    return bit;
}

static __forceinline unsigned long FollowingBit(tagBV *bv, tagSBV *&node, BitWord &bits)
{
    unsigned long bit = FollowingBitOf(bv, node, bits);
    __assume(bit == ~0UL || node != 0);
    return bit;
}

// Whether a register is the flags register or a part of it. The assertion keeps the read of the argument in front of the
// one of the register symbols.
static __forceinline bool IsFlagsSym(tagSYM *reg)
{
    __assume(reg != 0);
    return reg->base == (tagSYM *)(((char *&)tlsContext.registers) + 0x89e4);
}

// Whether the leaf is the flags register, which is not renamed over the end of a block.
static __forceinline bool IsFlagsReg(Tuple *t)
{
    if (Read_kind(t) != 1)
        return false;
    return t->reg && t->reg->kind == 1 && IsFlagsSym(t->reg);
}

// @ 0x10169a70 forced 0,1,2,3,4,36,37,38,43,7,44,9,10,11,12,13,14,15,30,16,17,18,34,19,20,21,22,46,24,25,35,45,26,27,23,29~,5,6,39,40,49,50,51,52,55,59,57,58,41,42,8,28,56/60,61,62,63,53,54,31,32,33,47,48,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78; lines docs/forced/10169a70.txt
void SsaOptEnd(tagBLOCK *block, int arg, int, SSACLASS cls)
{
    if (!arg)
        return;
    tagSBVNEXTPOS pos;
    if (cls == SSACLASS_ONE) {
        for (unsigned long i = SbvNextEx(tlsContext.tls_11478, &pos); i != ~0UL; i = SbvNextEx(0, &pos)) {
            tagOPTRENAME *ren = tlsContext.stacks[i];
            if (ren) {
                if (ren->block == block) {
                    Tuple *def = ren->def;
                    if (!IsFlagsReg(def)) {
                        if (!((1 << def->kind) & 6) || !def->sym->def || (def->kind == 1 && def->reg->kind == 1)) {
                            if (def->kind == 6)
                                SsaInsertVirtualDominanceFrontier(ren, block, 1);
                            else
                                SsaInsertVirtualDominanceFrontier(ren, block, 2);
                        }
                    }
                }
                ren->state = 3;
            }
        }
    } else if (cls == SSACLASS_THREE) {
        tagSBV *node;
        BitWord bits;
        for (unsigned long i = FirstBit(tlsContext.stacksInUse, pos, node, bits); i != ~0UL; i = FollowingBit(0, node, bits)) {
            tagOPTRENAME *ren = tlsContext.killsBySymbol[i];
            Tuple *def = ren->def;
            if (def && def->ssaKind != 1 && ren->block == block) {
                if (!IsFlagsReg(def)) {
                    if (!IsKind(def, 6) || !def->sym->def || (Read_kind(def) == 1 && Read_kind(def->reg) == 1))
                        SsaInsertVirtualDominanceFrontier(ren, block, 4);
                }
            }
            ren->state = 3;
        }
    } else {
        for (unsigned long i = SbvNextEx(tlsContext.indirects, &pos); i != ~0UL; i = SbvNextEx(0, &pos)) {
            tagOPTRENAME *ren = tlsContext.tls_11468[i];
            if (ren) {
                if (ren->block == block) {
                    Tuple *def = ren->def;
                    if (!IsFlagsReg(def)) {
                        if (!((1 << def->kind) & 6) || !def->sym->def || (def->kind == 1 && def->reg->kind == 1))
                            SsaInsertVirtualDominanceFrontier(ren, block, 3);
                    }
                }
                ren->state = 3;
            }
        }
    }
}
