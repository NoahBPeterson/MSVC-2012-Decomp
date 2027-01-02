// Lowers a block copy or fill of a constant number of bytes to string instructions: one with a repeat count for the
// elements of the wanted type, then single ones of half the size each for the bytes that are left.
#include "expand_memory.h"
// @ 0x1024c630 forced frame align on; conv ?MakeMultiSrc@Tuple@@SIPAV1@KVTupleType@@PAV1@1111P6IX11@Z1@Z dead=5,6,7; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; cse L4#1 off; csplit _nextSource$15171; csplit _count$1$15353; corder _count$1$15353 < _nextSource$15171; prio x first; reg x esi; reg type$2 ecx
Tuple *CgiMakeAlignedStringInstrConstCount(unsigned long opcode, TupleType type, Tuple *target, Tuple *source,
                                           __int64 bytes, Tuple *where, unsigned targetPas, unsigned sourcePas)
{
    Tuple *t = 0;
    unsigned size = SizeOf(type);
    __int64 rest = bytes % (int)type.Bytes();
    Tuple *count = Tuple::MakeIntConst(g_103fa5e8, bytes / size);
    Tuple *operand;
    Tuple *nextTarget;                              // both set only when bytes are left
    Tuple *nextSource;
    switch (opcode) {
    case 0x20c:
        operand = source;
        break;
    case 0x20f: {
        Tuple *x = CgiSetupXVal(type, source, where);
        operand = Tuple::MakeReg(0x4fb, type, SymMakeEquiv(x->sym, type, type.Bytes(), 0), x->reg);
        break;
    }
    default:
        __assume(0);
    }
    if (rest) {
        nextTarget = LoMakeTmpVarReg(g_103fa5e8);
        switch (opcode) {
        case 0x20c:
            nextSource = LoMakeTmpVarReg(g_103fa5e8);
            break;
        case 0x20f:
            nextSource = operand;
            break;
        }
    }
    if (bytes == rest) {
        Tuple::MakeUnary(0x13b, g_103fa5e8, nextTarget, target, Tuple::InsertBefore, where);
        if (opcode == 0x20c)
            Tuple::MakeUnary(0x13b, g_103fa5e8, nextSource, source, Tuple::InsertBefore, where);
    } else {
        t = Tuple::MakeMultiSrc(opcode, type, target, operand, count, 0, 0, Tuple::InsertBefore, where);
        if (opcode == 0x20c) {
            Tuple::AppendSrc(t, Tuple::MakeSymSet(sourcePas));
            if (rest)
                Tuple::PrependDst(t, nextSource);
        }
        Tuple::AppendDst(t, Tuple::MakeSymSet(targetPas));
        if (rest)
            Tuple::PrependDst(t, nextTarget);
    }
    if (rest) {
        switch (opcode) {
        case 0x20c:
            opcode = 0x153;
            break;
        case 0x20f:
            opcode = 0x29c;
            break;
        }
        while ((size >>= 1) >= 1) {
            TupleType part;                         // assigned, not initialised: the loop keeps it in a register
            part = TupleType(TYBT_2, size, TYFEA_DEFAULT);
            while (rest >= size) {
                t = Tuple::MakeMultiSrc(opcode, part, nextTarget, nextSource, 0, 0, 0, Tuple::InsertBefore, where);
                rest -= size;
                switch (opcode) {
                case 0x153:
                    Tuple::AppendSrc(t, Tuple::MakeSymSet(sourcePas));
                    Tuple::AppendDst(t, Tuple::MakeSymSet(targetPas));
                    Tuple::PrependDst(t, nextSource);
                    Tuple::PrependDst(t, nextTarget);
                    break;
                case 0x29c:
                    Tuple::AppendDst(t, Tuple::MakeSymSet(targetPas));
                    Tuple::PrependDst(t, nextTarget);
                    break;
                }
            }
        }
    }
    return t;
}
