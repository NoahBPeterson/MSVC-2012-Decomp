// build: ltcg
// Expands a block move of a constant size into moves through XMM registers, the rest in smaller pieces.
#include "block_b211.h"

__declspec(noinline) unsigned char Tuple::get_kind()
{
    return kind;
}

// @ 0x10153030 open 90%
Tuple *CgiUnrollXMMBlockIntrin(Tuple *instr, Tuple **const args)
{
    unsigned __int64 size = args[2]->value;
    if (instr->intrinNum == 0x96)
        size *= (unsigned)ElementSize(instr);
    Tuple *to = args[0];
    Tuple *from = args[1];
    if (from->kind != KIND_VAR) {
        from = LoMakeTmpVarReg(g_103fa5e8);
        Tuple::MakeUnary(0x13b, g_103fa5e8, from, args[1], Tuple::InsertBefore, instr);
    }

    // A variable that is used as a whole in a larger type is moved in pieces of that type.
    unsigned piece = 16;
    int covered = 0;
    int offsetCovered = 0;
    if (to->kind == KIND_VAR && to->sym->size == (unsigned)size)
        covered = MscCheckForLargeTypeCoverage(to->sym, &offsetCovered);
    if (from->kind == KIND_VAR && covered == 0 && from->sym->size == (unsigned)size)
        covered = MscCheckForLargeTypeCoverage(from->sym, &offsetCovered);
    if (covered > 0)
        piece = covered;

    int toAlign = CgiGetBlockIntrinArgAlign(to, args[3], 16, 1);
    int fromAlign = CgiGetBlockIntrinArgAlign(from, args[4], 16, 1);
    int fromAligned = fromAlign >= piece;
    int toAligned = toAlign >= piece;
    unsigned srcPas = MscGetSrcPasIndex(instr);
    unsigned dstPas = MscGetDstPasIndex(instr);
    if (to->kind != KIND_VAR) {
        Tuple *address = to;
        to = LoMakeTmpVarReg(g_103fa5e8);
        Tuple::MakeUnary(0x13b, g_103fa5e8, to, address, Tuple::InsertBefore, instr);
    }

    Tuple *result;
    int offset = 0;
    for (; piece >= 1; piece /= 2) {
        TupleType type = piece > 2 && piece != 4 ? TupleType(XmmType, piece) : TupleType(UnsignedType, piece);
        while (size >= piece) {
            Tuple *target;
            if (to->get_kind() == KIND_VAR)
                target = Tuple::MakeSym(SymExtractOpcode[to->sym->storage], type,
                                        SymMakeEquiv(to->sym, type, piece, offset));
            else
                target = Tuple::MakeIndir(0x4fe, type, 0, offset, to, 0, dstPas, 0xff);
            Tuple *source;
            if (from->get_kind() == KIND_VAR)
                source = Tuple::MakeSym(SymExtractOpcode[from->sym->storage], type,
                                        SymMakeEquiv(from->sym, type, piece, offset));
            else
                source = Tuple::MakeIndir(0x4fe, type, 0, offset, from, 0, srcPas, 0xff);
            if (!fromAligned) {
                Tuple *reg = Tuple::MakeReg(0x4fb, type, SymMakeTmpVar(type), 0);
                if (toAligned) {
                    Tuple::MakeUnary(LoUnalignedMoveOpcode(type), type, reg, source, Tuple::InsertBefore, instr);
                    result = Tuple::MakeUnary(LoMoveOpcode(type), type, target, reg, Tuple::InsertBefore, instr);
                } else {
                    Tuple::MakeUnary(LoUnalignedMoveOpcode(type), type, reg, source, Tuple::InsertBefore, instr);
                    result = Tuple::MakeUnary(LoUnalignedMoveOpcode(type), type, target, reg, Tuple::InsertBefore,
                                              instr);
                }
            } else if (toAligned) {
                result = Tuple::MakeUnary(LoMoveOpcode(type), type, target, source, Tuple::InsertBefore, instr);
            } else {
                Tuple *reg = Tuple::MakeReg(0x4fb, type, SymMakeTmpVar(type), 0);
                Tuple::MakeUnary(LoMoveOpcode(type), type, reg, source, Tuple::InsertBefore, instr);
                result = Tuple::MakeUnary(LoUnalignedMoveOpcode(type), type, target, reg, Tuple::InsertBefore, instr);
            }
            size -= piece;
            offset += piece;
        }
    }
    return result;
}
