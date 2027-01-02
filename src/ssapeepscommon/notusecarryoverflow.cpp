// Whether the one user of a flags result can do without the carry and overflow flags.
#include "ssause.h"
#include "tuple.h"
#include "context.h"

unsigned char CCPTupCondcode(Tuple *);
void CCPChangeCC(Tuple *, unsigned char);

// @ 0x10080510 forced 0,2,3,4,5,13,1,8,11,6,10,7,9,12; recalc k1 off; shrinkwrap off
int PpSsaNotUseCarryOverflow(Tuple *, Tuple *flags, int zeroCarry)
{
    unsigned number = flags->ssaBits >> 2;
    if (tlsContext.uses[number].count == 0)
        return 1;
    if (tlsContext.uses[number].count != 1)
        return 0;
    Tuple *use = tlsContext.uses[number].uses->instr;
    unsigned char condition;
    switch (CCPTupCondcode(use)) {
    case 1:
    case 2:
    case 11:
    case 12:
    case 13:
    case 14:
        return 1;
    case 4:
    case 5:
        return zeroCarry;
    case 3:
        condition = 11;
        break;
    case 6:
        condition = 12;
        break;
    case 8:
        condition = 2;
        break;
    case 9:
        condition = 1;
        break;
    default:
        return 0;
    }
    CCPChangeCC(use, condition);
    return 1;
}
