// Conversion of a loop count into a tuple.
#include "tuple.h"
#include "context.h"

struct tagLOOP;
struct tagFUNC;
Tuple *__fastcall LoptMakeLoopCountTemp(tagLOOP *loop, tagFUNC *fn);
Tuple *__fastcall RdrAddCvts(Tuple **a, TupleType b, Tuple **c);

// @ 0x10157670 exact
Tuple *__fastcall LoptConvertLoopCount(tagLOOP *loop, TupleType type, tagFUNC *fn)
{
    LoptMakeLoopCountTemp(loop, fn);
    Tuple *slots[3];
    slots[2] = tlsContext.tls_ddf8;
    slots[1] = tlsContext.initializerPlace->prev;
    RdrAddCvts(&slots[2], type, &slots[1]);
    return slots[2];
}
