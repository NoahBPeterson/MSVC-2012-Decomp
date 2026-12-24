// The late peephole pass over a function's instructions.
#include "peep_types.h"

CHECKED_READ(line)

extern __declspec(thread) int tls_dcb0;         // the current line
extern __declspec(thread) int tls_dcbc;         // the same, counted from the function's first

// The switch's value counts (v@1) are chosen after the order of its compares in the original: value 2 * n is the n-th case
// value in order, 2 * n + 1 the gap after it.
// @ 0x100805c0 forced 0,1,2,3,4,5,10,11,12,13,14,15,16,17,24,27,6,7,8,9,28,29,30,38,18,34,35,31,32,33,36,37,25,26,19,20,21,22,23,40,41,39; counts entry=1000 v@1=1:30,2:20,9:20,10:20,11:10,12:10,13:10,14:300,18:20,19:10,22:20,23:100,28:1,29:1,30:20,37:10,38:10 fill; speed off; reg next edi; reg func ebx; reg line ecx
void Peeps(tagFUNC *func)
{
    PpGatherInfo(func);

    Tuple *last = func->blocks->last->last;
    Tuple *next;
    for (Tuple *t = func->blocks->first->first->next; t != last; t = next) {
        next = t->next;
        tls_dcbc = Read_line(t);
        unsigned short line = Read_line(t);
        Tuple *after = next;
        if (line)
            tls_dcb0 = line + func->firstLine;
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
        case 0x160:
        case 0x161:
        case 0x162:
            next = PpZeroExtendPeep(t);
            break;
        }
    }

    PpOptimizeGlobalAddrs(func);
    PpLocalCSE(func);
}
