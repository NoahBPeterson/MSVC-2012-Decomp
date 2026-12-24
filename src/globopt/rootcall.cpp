// Recognising a call instruction that is the root of an expression.
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(kind)
CHECKED_READ(sym)
CHECKED_READ(field_18)

struct CallSym { char pad_0[8]; unsigned char field_8; char pad_9[2]; unsigned char field_b; char pad_c[0xc]; void *field_18; };

// Nonzero for a register or symbol leaf. The mask is kept in a local, or the test of it becomes a `test`.
static __forceinline int LeafMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int LeafMask2(Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The tuple that defines a leaf's symbol, when it has just one.
static __forceinline Tuple *DefOf(Tuple *leaf) { return (Tuple *)Read_field_18((CallSym *)Read_sym(leaf)); }

// @ 0x101a2780 forced 0,2,3,4,5,6,7,16,17,8,9,10,15,19,20,11,12,1/13,14,18; cse L7#7 off; cse L7#10 off; reg s420 esi; reg s426 ecx; reg t366 ecx
unsigned char __fastcall GoptIsExpressionRootCallInstruction(Tuple *t)
{
    unsigned char found = 0;
    Tuple *dst = t->dst;
    if (!dst)
        return 1;
    if (LeafMask(dst) && ((CallSym *)dst->sym)->field_8 == 3 &&
        !(LeafMask2(dst) && ((CallSym *)dst->sym)->field_18) && (((CallSym *)dst->sym)->field_b & 4)) {
        for (Tuple *leaf = t->src->next; leaf; leaf = leaf->next) {
            if (!LeafMask(leaf) || !DefOf(leaf) || DefOf(leaf)->opcode != 0x524)
                continue;
            Tuple *src = DefOf(leaf)->src;
            if (LeafMask(src) && DefOf(src) && DefOf(src)->kind == 0x12 && DefOf(src)->field_48 == 0xdf) {
                found = 1;
                break;
            }
        }
    }
    return found;
}
