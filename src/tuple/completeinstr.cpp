// tuple.obj: finishing a new instruction.
#include "tuple.h"
#include "context.h"


// Gives the source's memory-reference registers to the instruction, lets `finish` do the rest, and stamps the
// instruction with the line.
// @ 0x100bcd50 exact
void Tuple::CompleteInstr(Tuple *instr, Tuple *src, void (__fastcall *finish)(Tuple *, Tuple *))
{
    AppendSrcInstrMemRefRegs(src);
    if (finish)
        finish(instr, src);
    src->line = ((unsigned short &)tlsContext.line);
}
