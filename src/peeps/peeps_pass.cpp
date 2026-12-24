// The late peephole pass over a function's instructions.
#include "peep_types.h"

CHECKED_READ(line)

extern __declspec(thread) int tls_dcb0;         // the current line
extern __declspec(thread) int tls_dcbc;         // the same, counted from the function's first

// @ 0x100805c0 open 96% other: with reg next edi, reg func ebx and speed off only the compares of the switch differ: one more (0x163) here, and 0x13b tested before 0x32 and 0x114 in the original; case orders, split cases and counts of the values tried
void Peeps(tagFUNC *func)
{
    PpGatherInfo(func);

    Tuple *last = func->blocks->last->last;
    Tuple *next;
    for (Tuple *t = func->blocks->first->first->next; t != last; t = next) {
        tls_dcbc = Read_line(t);
        next = t->next;
        Tuple *after = next;
        if (Read_line(t))
            tls_dcb0 = Read_line(t) + func->firstLine;
        if (!(t->flags & 1))
            continue;
        switch (t->opcode) {
        case 0x13b:
        case 0x154:
        case 0x155:
        case 0x159:
        case 0x15a:
            if (!PpAddrFold(t)) {
                PpCreateSegOff(t);
                if (!PpExpandAddrMov(t)) {
                    if (t->type.Size() < 4 && t->src->kind == KIND_CONST)
                        PpLengthenImmeds(t);
                    PpEliminateMoves(t);
                }
            }
            break;
        case 0x114:
            PpAddrFold(t);
            break;
        case 0x32: {
            tagSYM *sym;
            int found;
            if (PpGenBitTest(t, &after))
                next = after;
            else
                next = PpExtraCompare(t, &sym, 1, 0, &found);
            break;
        }
        case 4:
        case 5:
        case 6:
        case 7:
        case 0x164:
        case 0x165:
        case 0x166:
        case 0x167:
        case 0x2d6:
        case 0x2d7:
            PpCommutativePeep(t);
            break;
        case 0x15b:
        case 0x15c:
        case 0x15d:
        case 0x15e:
        case 0x15f:
        case 0x160:
        case 0x161:
        case 0x162:
        case 0x163:
            if (t->opcode > 0x15f && t->opcode <= 0x162)
                next = PpZeroExtendPeep(t);
            break;
        }
    }

    PpOptimizeGlobalAddrs(func);
    PpLocalCSE(func);
}
