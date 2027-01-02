// Which opcodes should not be early-merged.
#include "tuple.h"

// @ 0x101c23f0 exact
int __fastcall FgMdDontEarlyMerge(Tuple *t)
{
    unsigned int op = (unsigned int)t->opcode;
    switch (op) {
    case 0x548:
    case 0x54a:
    case 0x56f:
    case 0x570:
    case 0x571:
    case 0x573:
    case 0x575:
    case 0x576:
    case 0x57e:
        return 1;
    default:
        return 0;
    }
}
