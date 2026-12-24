// Expands a block move or fill of a constant size into a loop over general registers.
#include "block_b211.h"

enum { REG_FLAGS = 353 };
#define ADDRESS_TYPE (*(TupleType *)&State()->addressType)
#define MIN(a, b) ((a) < (b) ? (a) : (b))

// The flags that a comparison sets.
static __forceinline Tuple *SetFlags(Tuple *compare)
{
    Tuple *flags = LoMakeTmpVarReg(g_103fa608);
    flags->reg = &State()->registers[REG_FLAGS];
    Tuple::AppendDst(compare, flags);
    flags->sym->definition = compare;
    return flags;
}

// @ 0x101aacb0 open 86%
Tuple *CgiLoopForBlockIntrin(Tuple *instr, Tuple **const args)
{
    int isFill = 0;
    Tuple *source;
    Tuple *from;
    unsigned srcPas;
    unsigned __int64 size;
    int piece;
    unsigned chunk;                                // what one turn of the loop moves
    switch (instr->intrinNum) {
    case 0x96:
        size = ElementSize(instr) * Read_value(args[2]);
        piece = CgiGcpuBlockIntrinBreakAlignOracle(instr, args) ? 8 : ElementSize(instr);
        chunk = piece * 4;
        break;
    case 0x97:
        isFill = 1;
        source = args[1];
        size = ElementSize(instr) * Read_value(args[2]);
        piece = CgiGcpuBlockIntrinBreakAlignOracle(instr, args) ? 8 : ElementSize(instr);
        chunk = piece * 8;
        break;
    case 0xac:
        piece = MIN(CgiGetBlockIntrinArgAlign(args[0], args[3], 8, 0), CgiGetBlockIntrinArgAlign(args[1], args[4], 8, 0));
        if (CgiGcpuBlockIntrinBreakAlignOracle(instr, args))
            piece = 8;
        size = args[2]->value;
        chunk = piece * 4;
        break;
    default:
        isFill = 1;
        source = args[1];
        piece = CgiGetBlockIntrinArgAlign(args[0], args[3], 8, 0);
        if (CgiGcpuBlockIntrinBreakAlignOracle(instr, args))
            piece = 8;
        size = args[2]->value;
        chunk = piece * 8;
        break;
    }
    unsigned __int64 iterations = size / chunk;
    int rest = (int)(size % chunk);
    if (size <= chunk)
        return CgiUnrollBlockIntrin(instr, args);

    unsigned dstPas = MscGetDstPasIndex(instr);
    if (!isFill)
        srcPas = MscGetSrcPasIndex(instr);
    TupleType type(UnsignedType, piece);
    Tuple *to;
    if (isFill) {
        Tuple *fill = source;
        source = LoMakeTmpVarReg(type);
        Tuple::MakeUnary(0x13b, type, source,
                         CgiSetupRepeatedPatternForBlockInit(Tuple::Copy(fill, MEMPOOL_0), type, instr),
                         Tuple::InsertBefore, instr);
        to = LoMakeTmpVarReg(ADDRESS_TYPE);
        Tuple::MakeUnary(0x13b, ADDRESS_TYPE, to, args[0], Tuple::InsertBefore, instr);
    } else {
        to = LoMakeTmpVarReg(ADDRESS_TYPE);
        Tuple::MakeUnary(0x13b, ADDRESS_TYPE, to, args[0], Tuple::InsertBefore, instr);
        from = LoMakeTmpVarReg(ADDRESS_TYPE);
        Tuple::MakeUnary(0x13b, ADDRESS_TYPE, from, args[1], Tuple::InsertBefore, instr);
    }

    Tuple *counter = LoMakeTmpVarReg(g_103fa5e8);
    Tuple::MakeUnary(0x13b, g_103fa5e8, counter, Tuple::MakeIntConst(g_103fa5e8, iterations), Tuple::InsertBefore,
                     instr);
    Tuple *loop = Tuple::MakeLabel(newlabel());
    loop->label->labelFlags |= 4;
    Tuple::InsertBefore(instr, loop);
    unsigned toBias = 0;
    unsigned fromBias = 0;
    for (unsigned offset = 0; offset < chunk; offset += piece) {
        Tuple *target = Tuple::MakeIndir(0x4fe, type, 0, offset - toBias, to, 0, dstPas, 0xff);
        if (!isFill)
            source = Tuple::MakeIndir(0x4fe, type, 0, offset - fromBias, from, 0, srcPas, 0xff);
        Tuple::MakeUnary(0x13b, type, target, source, Tuple::InsertBefore, instr);
        // The pointers advance before the last moves, whose offsets become negative.
        if (offset == piece * 2) {
            toBias = chunk;
            Tuple::MakeBinary(3, g_103fa5e8, to, to, Tuple::MakeIntConst(g_103fa5e8, toBias), Tuple::InsertBefore,
                              instr);
        }
        if (!isFill && offset == piece * 3) {
            fromBias = chunk;
            Tuple::MakeBinary(3, g_103fa5e8, from, from, Tuple::MakeIntConst(g_103fa5e8, fromBias), Tuple::InsertBefore,
                              instr);
        }
    }
    Tuple *decrement = Tuple::MakeUnary(0x75, g_103fa5e8, counter, counter, Tuple::InsertBefore, instr);
    Tuple *flags = SetFlags(decrement);
    Tuple *result = Tuple::MakeBranch(0xff, 2, loop, flags, decrement, Tuple::InsertBefore, instr);

    if (rest) {
        int offset = 0;
        for (; piece >= 1; piece /= 2) {
            TupleType pieceType(UnsignedType, piece);
            while (rest >= piece) {
                Tuple *target = Tuple::MakeIndir(0x4fe, pieceType, 0, offset, to, 0, dstPas, 0xff);
                if (isFill)
                    source = LoForceOprToType(Tuple::Copy(source, MEMPOOL_0), pieceType, instr);
                else
                    source = Tuple::MakeIndir(0x4fe, pieceType, 0, offset, from, 0, srcPas, 0xff);
                result = Tuple::MakeUnary(0x13b, pieceType, target, source, Tuple::InsertBefore, instr);
                rest -= piece;
                offset += piece;
            }
        }
    }
    return result;
}
