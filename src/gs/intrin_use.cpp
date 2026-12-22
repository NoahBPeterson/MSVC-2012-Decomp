#include "tuple.h"
struct tagSYM {
    char field_0[0x18];
    Tuple *def;
};
int GSOptCheckOffsetAndScale(Tuple *, tagSYM **, unsigned __int64 *, unsigned __int64 *);
int MdmGSOptCheckIntrinUseIsSafe(Tuple *);

// @ 0x101aee60 open 93% regalloc: with use in ebx and first in edi the a4 and a7 cases still compare in the opposite order, and the final tests use si directly instead of copying to ax.
int GSOptCheckIntrinUseIsSafe(Tuple *t, Tuple *use, tagSYM **base,
                            unsigned __int64 *offset, unsigned __int64 *scale)
{
    unsigned short op = t->intrinNum;
    switch ((int)op) {
    case 0xa7:
    case 0xa5:
    case 0xdb:
    case 0x34d:
    case 0x34f:
        return 1;
    case 0xa6:
    case 0xa4:
    case 0xac:
    case 0xad:
    case 0x34c:
    case 0x34e:
        break;
    default:
        return MdmGSOptCheckIntrinUseIsSafe(t);
    }
    Tuple *first = t->src;
    int index = 1;
    for (Tuple *p = first; p; p = p->next) {
        if (p == use)
            break;
        ++index;
    }
    if (index != 1)
        return 1;
    if (op == 0xac || op == 0xad) {
        Tuple *third = first->next->next;
        return GSOptCheckOffsetAndScale(third->sym->def->src, base, offset, scale);
    }
    return 0;
}
