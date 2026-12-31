// build: ltcg /Ob1
// The binary and shift operators of the MSIL reader, in a file of their own: the body of TupleType::Init shows the link that Init
// ignores its third argument and keeps no address, which frees the stack slot of `last` for a temporary.
#include "tuple.h"

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
enum TyBaseType { TYBT_INT = 1, TYBT_UINT = 2, TYBT_FLOAT = 5 };
enum TyFEAlign { TYFEA_DEFAULT = 0 };
typedef void (*InsertFn)(Tuple *, Tuple *);

extern TupleType g_103fa1a4;                          // the type of a shift count
TupleType type_aryth(TupleType, TupleType);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);

__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = (unsigned)base << 12 | size;
}

// @ 0x101fa100 exact
Tuple *MSILBinaryOp(Tuple *top, unsigned long opcode, Tuple *where, int isUnsigned, int checkFinite)
{
    Tuple *last;
    Tuple *right = top;
    TupleType rightType = right->type;
    Tuple *left = top->link;
    TupleType leftType = left->type;
    Tuple *below = left->link;
    TupleType type;
    type = type_aryth(leftType, rightType);
    if (isUnsigned)
        type = TupleType(TYBT_UINT, type.Size(), TYFEA_DEFAULT);
    else if (!type.Is(TYBT_FLOAT))
        type = TupleType(TYBT_INT, type.Size(), TYFEA_DEFAULT);
    if (leftType.bits != type.bits) {
        last = where->link;
        RdrAddCvts(&left, type, &last);
    }
    if (rightType.bits != type.bits) {
        last = where->link;
        RdrAddCvts(&right, type, &last);
    }
    Tuple *result = Tuple::MakeTmpBinary(opcode, type, left, right, Tuple::InsertBefore, where)->dst;
    if (type.Is(TYBT_FLOAT))
        result = Tuple::MakeTmpUnary(0x517, type, result, Tuple::InsertBefore, where)->dst;
    if (checkFinite)
        result = Tuple::MakeTmpUnary(0x51c, type, result, Tuple::InsertBefore, where)->dst;
    Tuple *copy = Tuple::Copy(result, MEMPOOL_DEFAULT);
    copy->link = below;
    return copy;
}

// @ 0x10200a00 forced frame align pad
Tuple *MSILShift(Tuple *count, unsigned long opcode, Tuple *where, int isUnsigned)
{
    Tuple *last;
    // The promise lets c2 read the link before it stores `count` for RdrAddCvts to change.
    Tuple *__restrict top = count;
    Tuple *value = top->link;
    if (count->type.bits != g_103fa1a4.bits) {
        last = where->link;
        RdrAddCvts(&count, g_103fa1a4, &last);
    }
    Tuple *operand = value;
    Tuple *below = operand->link;
    TupleType type = value->type;
    if (isUnsigned && (type.bits & 0x1f000) != TYBT_UINT << 12) {
        type = TupleType(TYBT_UINT, type.bits & 0xfff, TYFEA_DEFAULT);
        last = where->link;
        RdrAddCvts(&operand, type, &last);
    }
    Tuple *shift = Tuple::MakeTmpBinary(opcode, type, operand, count, Tuple::InsertBefore, where);
    Tuple *copy = Tuple::Copy(shift->dst, MEMPOOL_DEFAULT);
    copy->link = below;
    return copy;
}
