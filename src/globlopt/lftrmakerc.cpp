// Makes or reinitialises a region-check (RC) tuple for linear function test replacement.
#include "context.h"
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
};

struct tagLOOP;
class Tuple {
public:
    char pad_00[0x24];
    void *block;
};

Tuple *__fastcall LoptMakeIVorRC(TupleType type, unsigned long flags, Tuple *a, Tuple *b);
void __fastcall LoptReInitRC(Tuple *t, tagLOOP *loop);

// @ 0x101a6210 forced 0,2,1
Tuple *__fastcall LoptLftrMakeRC(TupleType type, unsigned long flags, Tuple *a, Tuple *b, tagLOOP *loop)
{
    Tuple *rc = LoptMakeIVorRC(type, flags, a, b);
    if (rc->block != ((void *&)tlsContext.tls_ddd4))
        LoptReInitRC(rc, loop);
    return rc;
}
