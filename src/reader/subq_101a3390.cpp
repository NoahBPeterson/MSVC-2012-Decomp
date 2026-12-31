// @ 0x101a3390 forced 0,3,6,8,9,10,11,12,13,14,15,18,7/1,2,4,5,16,17; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; reg _fieldType$1 edi; reg _type$2 esi; reg _bits$1#2 esi; reg _narrow$1 ebx; reg _wide$1 esi; reg t483 ecx; reg t494 eax
// RdrBitAccess (reader.obj): a bit-field read. It shifts and masks the loaded word, and frees the two operands that
// hold the width and the position.
#include "tuple.h"
#include "context.h"
typedef void (*InsertFn)(Tuple *, Tuple *);
enum TyBaseType { TY_NONE };
enum TyFEAlign { ALIGN_0 };


struct tagTUPSTACK {
    tagTUPSTACK *next;                              // 0x00
    Tuple *head;                                    // 0x04
    Tuple *tail;                                    // 0x08
    unsigned short flags;                           // 0x0c
    unsigned short field_e;
    Tuple *freeList;                                // 0x10: the width, and behind it the position
};


extern TupleType g_103ea4bc, g_103ea4cc;

Tuple *RdrTopStackDst(tagTUPSTACK *, int, TupleType);

Tuple *RdrBitAccess(tagTUPSTACK *stack, TupleType type)
{
    TupleType fieldType = type;
    int bits = type.Size() * 8;
    if (tlsContext.managed && type.Size() < 4)
        bits = 32;
    int width = stack->freeList->value32;
    int position = stack->freeList->next->value32;
    stack->flags &= ~4;
    if (tlsContext.managed && type.Size() < 4) {
        Tuple *narrow = RdrTopStackDst(stack, 0, g_103ea4cc);
        TupleType wide;
        wide = TupleType((TyBaseType)type.BaseType(), 4, ALIGN_0);
        stack->tail = Tuple::MakeTmpUnary(0x514, wide, narrow, Tuple::InsertListAfter, stack->tail);
        type = wide;
    }

    Tuple *value = RdrTopStackDst(stack, 0, g_103ea4cc);
    if ((type.bits & 0x1f000) == 0x1000) {          // signed: shift to the top and back
        Tuple *shift = Tuple::MakeTmpBinary(0x530, type, value,
            Tuple::MakeIntConst(g_103ea4bc, bits - position - width), Tuple::InsertListAfter, stack->tail);
        value = shift->dst;
        stack->tail = Tuple::MakeTmpBinary(0x537, type, value,
            Tuple::MakeIntConst(g_103ea4bc, bits - width), Tuple::InsertListAfter, shift);
    } else {
        if (position) {
            stack->freeList->next->prev = 0;
            stack->tail = Tuple::MakeTmpBinary(0x537, type, value, stack->freeList->next,
                Tuple::InsertListAfter, stack->tail);
            value = stack->tail->dst;
        }
        unsigned __int64 mask = 0xffffffffffffffff >> (64 - width);
        stack->tail = Tuple::MakeTmpBinary(0x531, type, value,
            Tuple::MakeIntConst(type, mask), Tuple::InsertListAfter, stack->tail);
    }
    if (!(stack->freeList->next->operandFlags_u8 & 0x40))
        Tuple::Free(stack->freeList->next);
    if (!(stack->freeList->operandFlags_u8 & 0x40))
        Tuple::Free(stack->freeList);
    stack->freeList = 0;
    if (tlsContext.managed && fieldType.Size() < type.Size())
        stack->tail = Tuple::MakeTmpUnary(0x514, fieldType, stack->tail->dst, Tuple::InsertListAfter, stack->tail);
    return value;
}
