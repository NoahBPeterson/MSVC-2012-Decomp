// Whether an instruction needs a separate issue resource and so cannot share a cycle with another.
#include "tuple.h"
#include "symtab.h"
#include "context.h"

// @ 0x100e59d0 forced 0,1,2,3,4,5,8,9,6,7
int __fastcall SchmdTupRequiresSeparaterResource(Tuple *t)
{
    if ((((tagGLOBALSTATE *)tlsContext.module)->flags_398 & 0x40) || tlsContext.beforeRegalloc)
        return 0;
    unsigned opcode = t->opcode;
    switch (opcode) {
    case 0x11:
    case 0x200:
    case 0x203:
    case 0x215:
    case 0x216:
        return 1;
    }
    return 0;
}
