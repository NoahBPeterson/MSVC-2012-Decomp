// Instructions that record a failed guard check.
// build: ltcg
#include "fleet/bgi_main.h"

// @ 0x101c9830 open other: the call sequence needs the exact LTCG-dropped arguments of MakeCall and Copy
Tuple *__fastcall WriteCheckFailInstruction(Tuple *instr, unsigned int n, Tuple *b)
{
    return b ? b : instr;
}
