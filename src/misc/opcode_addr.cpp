// Builds an address tuple for an opcode.
#include "tuple.h"
struct tagSYM;

enum TyBaseType { TyUnknown6 = 6 };
enum TyFEAlign { TyAlignDefault = 0 };



tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long n, long off);

// @ 0x101aaa30 forced 0,1,5,6,2,3,4; frame align pad; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
Tuple *__fastcall MscOpcodeAddr(Tuple *base, int size, unsigned char flags)
{
    Tuple *op = base->src;
    TupleType type(TyUnknown6, (unsigned short)size);
    if (op->kind <= 2)
        return Tuple::MakeIndir(0x4fe, type, 0, 0, op, 0, 0, flags);
    if (op->kind == 3) {
        TupleType saved;
        saved.bits = type.bits;
        return Tuple::MakeSym(op->opcode_u32, saved, SymMakeEquiv(op->sym, saved, size, 0));
    }
    Tuple *temp = Tuple::MakeTmpUnary(0x510, base->type, op, Tuple::InsertBefore, base);
    return Tuple::MakeIndir(0x4fe, type, 0, 0, temp->dst, 0, 0, flags);
}
