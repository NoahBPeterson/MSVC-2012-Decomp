// build: /O2
// The end of a block: its definitions get their places in the dominance frontier.
#include "decls.h"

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
        bits = cursor.bits;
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
        word = low;
        base = 0;
    } else {
        word = (unsigned long)(bits >> 32);
        base = 32;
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

// Whether the leaf is the flags register, which is not renamed over the end of a block.
static __forceinline bool IsFlagsReg(Tuple *t)
{
    if (Read_kind(t) != 1)
        return false;
    tagSYM *reg = t->reg;
    return reg && Read_kind(reg) == 1 && reg->base == (tagSYM *)(tls_113f4 + 0x89e4);
}

// @ 0x10169a70 open 91% regalloc: with `frame align pad; reg _node$1 ebx; reg _bits$1 edi; reg t680 ecx; reg t681 ecx; reg t720 ecx; prio _ren$1#3 first; reg _ren$1#3 esi; prio _def$1#1 2; reg _def$1#1 eax; reg _ren$1#2 edi; reg t692 eax; reg t701 eax; reg t736 edx; reg _bits$2#1 esi; reg t704 ecx; corder tv736<_block$1` three things differ besides the block order: the high half of the first inlined scan is in edx and not in esi, and in the second loop the register symbol is loaded into edx where the original has it in ecx and copies it to edx before the flags test
void SsaOptEnd(tagBLOCK *block, int arg, int, SSACLASS cls)
{
    if (!arg)
        return;
    tagSBVNEXTPOS pos;
    if (cls == SSACLASS_ONE) {
        for (unsigned long i = SbvNextEx(tls_11478, &pos); i != ~0UL; i = SbvNextEx(0, &pos)) {
            tagOPTRENAME *ren = tls_11460[i];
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
        for (unsigned long i = FirstBit(tls_11474, pos, node, bits); i != ~0UL; i = NextBit(0, node, bits)) {
            tagOPTRENAME *ren = tls_11464[i];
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
        for (unsigned long i = SbvNextEx(tls_1147c, &pos); i != ~0UL; i = SbvNextEx(0, &pos)) {
            tagOPTRENAME *ren = tls_11468[i];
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
