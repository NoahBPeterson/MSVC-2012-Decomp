// build: ltcg
// Whether an instruction leaves garbage in the high half of its second source.
#include "tuple.h"

// Visibility of the shift test lets the link keep t in ecx across the call.
__declspec(noinline) int SmdOpcodeIsShift(Tuple *t)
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

// @ 0x101430e0 open 94% other: 0,1,2,3,5,7,6,4 leaves two bytes at +34. The LTCG reader misses the conditional tail call to SzoLeafHiZero as an external reference.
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
