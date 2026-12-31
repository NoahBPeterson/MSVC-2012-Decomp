// Compare instruction tuples, with a separate branch-label equivalence
// rule when the ordinary source comparison fails.
#include "block.h"
#include "tuple.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

bool __fastcall FgMdMatchSimpleInstrs(Tuple *, Tuple *);
unsigned char __fastcall FgPragmasMatch(Tuple *, Tuple *);

#pragma pack(push, 1)
struct LabelSymbol {
    char pad_0[0x37];
    tagBLOCK *block;
};
#pragma pack(pop)


struct InstructionData {
    char pad_0[8];
    unsigned field_8;
    unsigned field_c;
};

struct ExtendedCall {
    char pad_0[0x48];
    unsigned field_48;
};

static __forceinline unsigned char equivalentOperands(Tuple *a, Tuple *b)
{
    unsigned short types = (unsigned short)(a->type.bits ^ b->type.bits);
    if (types & 0xfff)
        return 0;
    if (!Tuple::LeafListsAreEquivalent(a->dst, b->dst))
        return 0;
    if (!Tuple::LeafListsAreEquivalent(a->src, b->src))
        return 0;
    _ReadWriteBarrier();
    return 1;
}

// @ 0x100b53a0 forced 0,1,2,38,47,48,3,5,6,7,37,8,9,10,11,15,16,17,18,19,20,45,12,13,14,22,23,24,25,26,28,29,30,31,32,33,34,35,36,39,40,41,42,43,44~,46,27/4,21; reg t457 cl
unsigned char __fastcall FgMdInstrsMatch(Tuple *a, Tuple *b)
{
    unsigned char kind = a->kind;
    if (kind == KIND_LABEL)
        return 0;
    unsigned char other = b->kind;
    _ReadWriteBarrier();
    if (other == KIND_LABEL || a->opcode != b->opcode)
        return 0;
    if (kind == 0x16)
        return FgPragmasMatch(a, b);
    if (kind < 0xc)
        return 0;
    if (kind <= 0xd)
        return equivalentOperands(a, b);
    if (kind == 0xe) {
        if (!Tuple::LeafListsAreEquivalent(a->src, b->src))
            return 0;
        if (!Tuple::LeafListsAreEquivalent(a->dst, b->dst))
            return 0;
        if (((ExtendedCall *)a)->field_48 != ((ExtendedCall *)b)->field_48)
            return 0;
        if ((unsigned)a->opcode > 0 && (unsigned)a->opcode < 0x4f5 &&
            (unsigned)b->opcode > 0 && (unsigned)b->opcode < 0x4f5)
            return 1;
        return (unsigned char)a->field_40 == (unsigned char)b->field_40;
    }
    if (kind == 0x11) {
        if (!((b->condition ^ a->condition) & 0x1f) &&
            Tuple::LeafListsAreEquivalent(a->src, b->src))
            return 1;
        tagBLOCK *left = Tuple::HasBranchLabel(a) ? ((LabelSymbol *)a->src->sym)->block : 0;
        tagBLOCK *right = Tuple::HasBranchLabel(b) ? ((LabelSymbol *)b->src->sym)->block : 0;
        if (((b->condition ^ a->condition) & 0x1f) || !left || !right)
            return 0;
        if (left->prev != right && right->prev != left)
            return 0;
        if (!Tuple::LeafListsAreEquivalent(a->src->next, b->src->next))
            return 0;
        _ReadWriteBarrier();
        return 1;
    }
    if (kind == 0xf)
        return equivalentOperands(a, b);
    if (kind == 0x14) {
        switch (a->opcode) {
        case 0x577:
            return FgMdMatchSimpleInstrs(a, b);
        case 0x580:
            return 1;
        case 0x581: {
            InstructionData *x = (InstructionData *)a->field_3c;
            InstructionData *y = (InstructionData *)b->field_3c;
            return x->field_8 == y->field_8 && x->field_c == y->field_c;
        }
        }
    }
    return 0;
}
