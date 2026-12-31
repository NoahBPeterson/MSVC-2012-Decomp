// Making goto branches.
#include "tuple.h"
#include "context.h"

// @ 0x10048440 forced frame align pad
Tuple *__fastcall FgMakeGoto(Tuple *a, Tuple *b)
{
    unsigned long opcode = 0x103 + (tlsContext.managed ? 0x444 : 0);
    return Tuple::MakeBranch(opcode, 0, a, nullptr, nullptr, Tuple::InsertBefore, b);
}
