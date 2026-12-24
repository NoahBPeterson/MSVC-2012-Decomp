// build: ltcg
// Expands a block move of a constant size into moves through XMM registers, the rest in smaller pieces.
#include "block_b211.h"

__declspec(noinline) unsigned char Tuple::get_kind()
{
    return kind;
}

// Reads the kind into a register before the compare.
static __forceinline bool IsVariable(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind == KIND_VAR;
}

// Moves one piece through a register.
static __forceinline Tuple *MoveThroughRegister(unsigned long (*load)(TupleType), unsigned long (*store)(TupleType),
                                                TupleType type, Tuple *target, Tuple *source, Tuple *instr)
{
    Tuple *reg = Tuple::MakeReg(0x4fb, type, SymMakeTmpVar(type), 0);
    Tuple::MakeUnary(load(type), type, reg, source, Tuple::InsertBefore, instr);
    return Tuple::MakeUnary(store(type), type, target, reg, Tuple::InsertBefore, instr);
}

// @ 0x10153030 forced 0,2,3,4,5,6,7,8,12,13,15,16,18,19,20,21,22,23,24,25,44,45,26,27,28,30,32,33,37,38,40,41,42,43~,34,35,31,29,14,36,39,9,10,11,17/1; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; frame align pad
Tuple *CgiUnrollXMMBlockIntrin(Tuple *instr, Tuple **const args)
{
    unsigned __int64 size = args[2]->value;
    if (instr->intrinNum - 0x96 == 0)              // the size counts elements; the original subtracts like this
        size *= (unsigned)ElementSize(instr);
    Tuple *to = args[0];
    Tuple *from = args[1];
    if (!IsVariable(from)) {
        from = LoMakeTmpVarReg(g_103fa5e8);
        Tuple::MakeUnary(0x13b, g_103fa5e8, from, args[1], Tuple::InsertBefore, instr);
    }

    // A variable that is used as a whole in a larger type is moved in pieces of that type.
    int offsetCovered = 0;
    unsigned piece = 16;
    int covered = 0;
    if (IsVariable(to) && to->sym->size == (unsigned)size)
        covered = MscCheckForLargeTypeCoverage(to->sym, &offsetCovered);
    if (from->kind == KIND_VAR) {
        tagSYM *variable = from->sym;
        if (covered == 0 && variable->size == (unsigned)size)
            covered = MscCheckForLargeTypeCoverage(variable, &offsetCovered);
    }
    if (covered > 0)
        piece = covered;

    int toAlign = CgiGetBlockIntrinArgAlign(to, args[3], 16, 1);
    int fromAlign = CgiGetBlockIntrinArgAlign(from, args[4], 16, 1);
    int fromAligned = fromAlign >= piece;
    int toAligned = toAlign >= piece;
    unsigned srcPas = MscGetSrcPasIndex(instr);
    unsigned dstPas = MscGetDstPasIndex(instr);
    Tuple *address;
    if (IsVariable(to))
        address = to;
    else {
        address = LoMakeTmpVarReg(g_103fa5e8);
        Tuple::MakeUnary(0x13b, g_103fa5e8, address, to, Tuple::InsertBefore, instr);
    }

    Tuple *result;
    int offset = 0;
    do {
        TupleType type;                            // an XMM register moves 8 and 16 bytes
        if (piece > 2 && piece != 4)
            type = TupleType(XmmType, piece);
        else
            type = TupleType(UnsignedType, piece);
        while (size >= piece) {
            Tuple *target;
            if (address->get_kind() == KIND_VAR)
                target = Tuple::MakeSym(SymExtractOpcode[address->sym->storage], type,
                                        SymMakeEquiv(address->sym, type, piece, offset));
            else
                target = Tuple::MakeIndir(0x4fe, type, 0, offset, address, 0, dstPas, 0xff);
            Tuple *source;
            if (from->get_kind() == KIND_VAR)
                source = Tuple::MakeSym(SymExtractOpcode[from->sym->storage], type,
                                        SymMakeEquiv(from->sym, type, piece, offset));
            else
                source = Tuple::MakeIndir(0x4fe, type, 0, offset, from, 0, srcPas, 0xff);
            if (fromAligned && toAligned)
                result = Tuple::MakeUnary(LoMoveOpcode(type), type, target, source, Tuple::InsertBefore, instr);
            else if (toAligned)
                result = MoveThroughRegister(LoUnalignedMoveOpcode, LoMoveOpcode, type, target, source, instr);
            else if (!fromAligned)
                result = MoveThroughRegister(LoUnalignedMoveOpcode, LoUnalignedMoveOpcode, type, target, source,
                                             instr);
            else
                result = MoveThroughRegister(LoMoveOpcode, LoUnalignedMoveOpcode, type, target, source, instr);
            offset += piece;
            size -= piece;
        }
        piece /= 2;
    } while (piece >= 1);
    return result;
}
