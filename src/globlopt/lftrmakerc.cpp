// Makes or reinitialises a region-check (RC) tuple for linear function test replacement.
#include "tuple.h"
#include "context.h"

struct tagLOOP;

Tuple *__fastcall LoptMakeIVorRC(TupleType type, unsigned long flags, Tuple *a, Tuple *b);
void __fastcall LoptReInitRC(Tuple *t, tagLOOP *loop);

// @ 0x101a6210 forced 0,2,1
Tuple *__fastcall LoptLftrMakeRC(TupleType type, unsigned long flags, Tuple *a, Tuple *b, tagLOOP *loop)
{
    Tuple *rc = LoptMakeIVorRC(type, flags, a, b);
    if (rc->field_24_ptr != ((void *&)tlsContext.tls_ddd4))
        LoptReInitRC(rc, loop);
    return rc;
}
