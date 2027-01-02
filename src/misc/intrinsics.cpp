#include "tuple.h"
#include "accesscontrolled.h"

extern AccessControlled<int, ValidateNoWorkerWrite> GenFiber;
int MscOpcodeFaultsIfNot16ByteAligned(unsigned long);
int MscOpcodeFaultsIfNot32ByteAligned(unsigned long);

// @ 0x101a77b0 exact
int MscOpcodeFaultsIfNotAligned(unsigned long opcode, int alignment)
{
    if (alignment >= 16) {
        if (alignment != 16)
            return MscOpcodeFaultsIfNot32ByteAligned(opcode);
        return MscOpcodeFaultsIfNot16ByteAligned(opcode);
    }
    return 0;
}

// @ 0x1013c4e0 forced 0,3,4,1,2
int MscCorObjectAccessIntrin(unsigned short op)
{
    int number = op;
    // Two separate exits: written as one condition, c2 folds both bounds into a single unsigned test.
    do {
        if (number < 0xba5)
            break;
        if (number > 0xba6)
            break;
        return 1;
    } while (0);
    return 0;
}

// @ 0x101a6110 exact
int MscCanCSEIntrin(unsigned short op, Tuple *)
{
    switch (op) {
    case 0x140:
        return !GenFiber.value;
    case 0x17b: // The original still subtracts the second case even though it returns the default.
        return 0;
    default:
        return 0;
    }
}

// @ 0x1014df30 forced 0,1,2,4,3
__int64 our_abs64(__int64 value)
{
    if (value >= 0)
        return value;
    return -value;
}
