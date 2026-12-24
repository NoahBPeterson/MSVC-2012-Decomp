// Whether an instruction leaves garbage in the high half of its second source.
#include "tuple.h"

// Static, so that the compiler knows without the link that the shift test leaves t in ecx. A linked build does it too,
// but its conditional tail jump to SzoLeafHiZero has no relocation left to check.
static __declspec(noinline) int __fastcall SmdOpcodeIsShift(Tuple *t)
{
    switch (t->opcode) {
    case 0x21a:
    case 0x288:
    case 0x28a:
        return 1;
    }
    return 0;
}
extern int __fastcall SzoLeafHiZero(Tuple *);

// @ 0x101430e0 forced 0,1,2,3,5,7,6,4
int __fastcall SzoInstrSrc2HiGarb(Tuple *t)
{
    if (t->opcode == 0x530 || t->opcode == 0x537 || SmdOpcodeIsShift(t))
        return 0x38;
    if (t->opcode == 0x531) {
        Tuple *src = t->src;
        if (src->kind == 7)
            return SzoLeafHiZero(src);
    }
    return 0;
}
