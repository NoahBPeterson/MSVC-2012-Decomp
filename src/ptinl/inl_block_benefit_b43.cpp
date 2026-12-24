// build: ltcg
// Benefit of an inlinee's parameters (ptinl.obj).
#include "tuple.h"

struct tagSYMBOL;

struct tagSYM {
    TupleType type;                                 // 0x00
    tagSYMBOL *symbol;                              // 0x04
    unsigned char kind;                             // 0x08
    char field_9[3];
    tagSYM *base;                                   // 0x0c
    tagSYM *next;                                   // 0x10
    int field_14;                                   // 0x14
    int field_18;                                   // 0x18
    int field_1c;                                   // 0x1c
    unsigned field_20;                              // 0x20
    int field_24;                                   // 0x24
    int field_28;                                   // 0x28
    char field_2c[0x14];
    void *field_40;                                 // 0x40
};

struct tagBV;

struct InlFlagged {
    char field_0[0x18];
    unsigned field_18;                              // 0x18
};

struct InlBlockNode {
    char field_0[4];
    InlBlockNode *next;                             // 0x04
    InlFlagged *field_8;                            // 0x08
};

struct tagBLOCK {
    char field_0[8];
    InlBlockNode *field_8;                          // 0x08
    char field_c[0xc];
    unsigned field_18;                              // 0x18
    Tuple *marker;                                  // 0x1c
    Tuple *last;                                    // 0x20
};

int __fastcall InlParamBasedSrc(Tuple *leaf, Tuple *t, tagSYM **sym, int *out);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
int __fastcall PtInlIsConstantExpr(Tuple *t);

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// The real body: the caller relies on the register it leaves alone.
__declspec(noinline) unsigned long Tuple::get_opcode()
{
    return opcode;
}

// Read again for each test.
static __forceinline unsigned FlagsOf(InlFlagged *block)
{
    _ReadWriteBarrier();
    return block->field_18;
}

static __forceinline unsigned long OpcodeOf(Tuple *t)
{
    _ReadWriteBarrier();
    return t->get_opcode();
}

// Whether the kind is in a set of them.
static __forceinline int KindIs(unsigned char kind, unsigned kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsParameterLike(unsigned char kind)
{
    return kind == 4 || kind == 3 || kind == 5 || kind == 6;
}

// @ 0x10180fb0 forced 0,7,58,8,57,9,10,16,17,18,19,20,21,22,24,29,30,31,32,33,35,36,37,55,56,59,1,2,3,4,5,6,25,38,42,43,44,45,46,47,48,49,50,51,52,54,23~,11,12,13,14,15,39,40,41,53,34/26,27,28; frame align on; reg _t$1 esi; reg _state$1 edi; slot _block$1 -20; slot _sym -24; cse L23#1 off; cse L23#2 off; cse L27#1 off; cse L27#2 off
void __fastcall PtInlProcessInlBlockForBenefit(tagBLOCK *block, tagBV *bv1, tagBV *bv2, Tuple *tuple, int *const counts)
{
    tagSYM *sym;            // one variable for all three uses: its address is taken
    block->field_18 |= 4;
    for (InlBlockNode *node = block->field_8; node; node = node->next) {
        InlFlagged *next = node->field_8;
        if ((FlagsOf(next) & 1) && !(FlagsOf(next) & 4))
            PtInlProcessInlBlockForBenefit((tagBLOCK *)next, bv1, bv2, tuple, counts);
    }
    for (Tuple *t = block->marker->next; t != block->last; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        int state = 0;
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
            unsigned char kind = leaf->kind;
            if (kind == 3) {
                sym = leaf->sym;
                if (IsParameterLike(sym->kind))
                    SbvSetBit(bv2, sym->base->field_20);
                continue;
            }
            if (t->opcode == 0x53d || OpcodeOf(t) == 0x50d || OpcodeOf(t) == 0x524)
                continue;
            if (KindIs(kind, 0x180) || KindIs(kind, 0x18))
                continue;
            int out;
            if (KindIs(kind, 6) && (state == 0 || (leaf->operandFlags & 0x80)) &&
                InlParamBasedSrc(leaf, t, &sym, &out) && !SbvTestBit(bv1, sym->field_20)) {
                int param = Tuple::GetParameterNumberFromSym(tuple, sym);
                if (state == 0)
                    state = param;
                else {
                    // Odd, but needed: the second assignment keeps the address in a register of its own
                    // (dec, lea, inc [eax]), where `counts[param - 1]++` gives a single inc.
                    int index = param - 1;
                    int *count = &counts[index];
                    if (!count)
                        count = &counts[index];
                    ++*count;
                }
            } else {
                state = -1;
            }
        }
        if (state != 0 && state != -1)
            counts[state - 1]++;
        for (Tuple *dst = t->dst; dst; dst = dst->next) {
            if (dst->kind != 2)
                continue;
            tagSYM *written = dst->sym;
            sym = written;
            if (!IsParameterLike(written->kind))
                continue;
            if (written->field_18 || PtInlIsConstantExpr(t))
                continue;
            if (written->type.BaseType() == 6 || written->type.BaseType() == 7) {
                SbvSetBit(bv2, written->base->field_20);
                continue;
            }
            for (tagSYM *b = written->base; b; b = b->next) {
                if (written->field_28 <= b->field_28 &&
                    written->field_24 + written->field_28 >= b->field_24 + b->field_28)
                    SbvSetBit(bv1, b->field_20);
            }
        }
    }
}
