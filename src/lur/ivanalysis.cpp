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

// @ 0x1004ac50 open 78% regalloc: signed bounds and operand checks spill differently
int LurIsIvInstr(Tuple *t, SR_Action action)
{
    unsigned opcode = t->opcode;
    if (action == SR_None) {
        if (opcode == 0x510 || opcode == 0x529 || opcode == 0x516 ||
            opcode == 0x52c || opcode == 0x52d)
            return 1;
        if (opcode != 0x52e)
            return 0;
        return ((1u << (t->src->next->kind & 31)) & 0x180) != 0;
    }
    if (opcode == 0x510 || opcode == 0x529)
        return 1;
    if (opcode != 0x52c && opcode != 0x52d)
        return 0;

    Tuple *src = t->src;
    unsigned mask = 1u << (src->kind & 31);
    if (!(mask & 6) && !(mask & 0x60))
        return 0;
    if (src->kind == KIND_REG && src->reg && src->reg->kind == 1 &&
        (RegAttrib[src->reg->number] & 4))
        return 0;
    if (src->next->kind != 7)
        return 0;
    int width = (t->type.bits & 0xfff) * 8;
    return IntegerValue(src->next) > -width && IntegerValue(src->next) < width;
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

// @ 0x1004ad50 open 90% regalloc: the entry found and its definition swap ebx and edi, and the block is loaded into edi before the first dominance test instead of inside the walk (with both registers forced only that and two frame slots differ)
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
                    do {
                        at = ((DominanceInfo *)at)->parent;
                    } while (!FbvTestBit((tagBV *)block->domBits, at->number));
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
