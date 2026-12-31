// Building a call instruction and recording its call descriptor.
#include "tuple.h"
#include "context.h"

struct tagCALLDESCR;

struct tagFUNC {
    char pad_0[0xe4];
    unsigned flags;
};

// @ 0x100ebe60 forced frame align pad
Tuple *__fastcall WvmMakeCall(unsigned long opcode, TupleType type, Tuple *src, unsigned char flags,
                              tagCALLDESCR *descr)
{
    tlsContext.func->flags |= 0x4000;
    Tuple *call = Tuple::MakeCall(opcode, type, 0, src, flags, Tuple::InsertBefore, tlsContext.insertPlace);
    call->callDescr = descr;
    return call;
}
