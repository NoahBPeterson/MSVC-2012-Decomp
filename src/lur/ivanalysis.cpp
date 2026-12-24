// Induction-variable recognition, lookup and binary-tuple generation.
#include "lur.h"

enum SR_Action { SR_None = 0 };

struct tagSYM {
    char pad_0[8];
    unsigned char kind;
    char pad_9[0xf];
    Tuple *definition;
    int field_1c;
    unsigned number;
};

extern const unsigned long RegAttrib[];

static __forceinline __int64 IntegerValue(Tuple *t)
{
    return (__int64)(((unsigned __int64)(unsigned)t->field_2c << 32) | (unsigned)t->field_28);
}

// As an inline function the range test is one subtraction and one compare; written in place it is two compares.
static __forceinline bool IsShift(unsigned opcode)
{
    return opcode > 0x52b && opcode <= 0x52d;
}

// Each test keeps the result of its kind mask, as the original does (docs/codegen.md, "Loops and conditions").
static __forceinline int KindMask(unsigned char kind, int mask)
{
    int bits = (1 << kind) & mask;
    if (!bits)
        return 0;
    return bits;
}

struct IntegerOperand {
    char pad_0[0x28];
    __int64 value;
};

// The original reads the operand again for each of the three tests. The volatile reads keep them apart.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = *(volatile unsigned char *)&t->kind;
    return kind;
}

static __forceinline __int64 LowerBoundValue(Tuple *t)
{
    return *(volatile __int64 *)&((IntegerOperand *)t)->value;
}

static __forceinline bool FitsInBits(Tuple *src, int size)
{
    return LowerBoundValue(src->next) > size * -8 && ((IntegerOperand *)src->next)->value < size * 8;
}

// @ 0x1004ac50 forced 0,1,2,3,4,5,27,28,6,11,7,8,9,10,12,14,15,16,18,19,20,21,22,23,24,26,13,25/17; cse L22#5 off; cse L22#4 off; reg t258 edi
int LurIsIvInstr(Tuple *t, SR_Action action)
{
    unsigned opcode = t->opcode;
    if (action == SR_None) {
        if (opcode == 0x510 || opcode == 0x529 || opcode == 0x516)
            return 1;
        if (opcode > 0x52b) {
            if (opcode <= 0x52d)
                return 1;
            if (opcode == 0x52e)
                return ((1 << t->src->next->kind) & 0x180) != 0;
        }
        return 0;
    }
    if (opcode == 0x510 || opcode == 0x529)
        return 1;
    if (!IsShift(opcode))
        return 0;

    Tuple *src = t->src;
    return (KindMask(src->kind, 6) || KindMask(src->kind, 0x60)) &&
        !(src->kind == KIND_REG && src->reg && src->reg->kind == 1 && (RegAttrib[src->reg->number] & 4)) &&
        KindOf(src->next) == 7 && FitsInBits(src, (unsigned short)t->type.bits & 0xfff);
}

struct IvEntry {
    Tuple *value;
    unsigned key;
    SR_Action action;
    int field_c;
    IvEntry *next;
};

struct IvState {
    char pad_0[0xf0dc];
    IvEntry *bucket[64];
    char pad_f1dc[0x100];
    tagBV *uses;
};
extern __declspec(thread) IvState tls_0;

struct DominanceInfo {
    char pad_0[0x74];
    tagBLOCK *parent;
};

unsigned char SbvTestBit(tagBV *, unsigned long);
Tuple *LurFindIvWidenInsertionPoint(tagBLOCK *);
void LurSduMoveTreeBefore(Tuple *, Tuple *, tagBLOCK *);

// @ 0x1004ad50 forced 0,1,2,3,6,7,8,14,15,16,4,5,9,10,11,12,13; reg _found$1 ebx; reg _def$1 edi
Tuple *LurFindInIvHash(Tuple *t, tagBLOCK *block, int widen, SR_Action action)
{
    unsigned key = (unsigned)t->field_14 >> 2;
    for (IvEntry *entry = tls_0.bucket[key & 63]; entry; entry = entry->next) {
        if (key == entry->key && action == entry->action) {
            Tuple *found = entry->value;
            if (widen && found->prev) {
                Tuple *def = found->prev;
                tagBLOCK *at = (tagBLOCK *)def->field_2c;
                if (SbvTestBit(tls_0.uses, (unsigned)def->dst->field_14 >> 2) &&
                    !FbvTestBit((tagBV *)block->domBits, at->number)) {
                    // Volatile: the original loads the block from its stack slot again before the walk.
                    tagBLOCK *home = *(tagBLOCK *volatile *)&block;
                    do {
                        at = ((DominanceInfo *)at)->parent;
                    } while (!FbvTestBit((tagBV *)home->domBits, at->number));
                    Tuple *header = Tuple::FindPrev(t->prev, KIND_BLOCK);
                    unsigned char inside = FbvTestBit((tagBV *)block->domBits,
                                                      ((tagBLOCK *)header->field_28)->number);
                    Tuple *tree = found->prev;
                    if (!inside)
                        return 0;
                    LurSduMoveTreeBefore(LurFindIvWidenInsertionPoint(at)->next, tree, at);
                }
            }
            return found;
        }
    }
    return 0;
}

// The full-width comparison results reproduce the integer class test on both constants.
static __forceinline int IsInteger(TupleType type)
{
    return type.BaseType() == 1;
}

static __forceinline __int64 WideValue(const Tuple *t)
{
    return *(const __int64 *)&t->field_28;
}

// @ 0x1008ac50 forced 0,2,3,6,7,9,10,14,4,5,1,11,12,13,8; frame align pad; copyprop L7#24 off; copyprop L9#24 off
Tuple *LurGenBinary(unsigned long opcode, Tuple *dst, Tuple *left, Tuple *right, Tuple *where)
{
    TupleType type;
    if (dst)
        type = dst->type;
    else
        type = right->type;
    if (left->kind == 7 && IsInteger(left->type) != IsInteger(type))
        left = Tuple::MakeIntConst(type, WideValue(left));
    if (right->kind == 7 && IsInteger(right->type) != IsInteger(type))
        right = Tuple::MakeIntConst(type, WideValue(right));
    if (!dst)
        return Tuple::MakeTmpBinary(opcode, type, left, right, Tuple::InsertBefore, where);
    Tuple *t = Tuple::MakeBinary(opcode, type, dst, left, right, Tuple::InsertBefore, where);
    if (dst->kind == KIND_REG && dst->sym->kind == 3)
        dst->sym->definition = t;
    return t;
}
