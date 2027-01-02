// interf.obj: create a dummy global definition for a symbol.
#include "internal.h"
#include "context.h"

char *getmem(unsigned pool, unsigned size);

struct DummyNode { void *head; Tuple *def; };

// @ 0x10052120 exact
void __fastcall CreateDummyGlobalDef(tagSYM *sym, Tuple *t)
{
    TupleType type;
    type.bits = (unsigned)sym->type.bits;
    Tuple *indir = Tuple::MakeIndir(0x504, type, 0, 0, 0, 0, 0, 0xff);
    Tuple *unary = Tuple::MakeUnary(0x510, type, Tuple::MakeSym(0x4fd, type, sym),
                                    indir, Tuple::InsertAfter, t);
    reinterpret_cast<unsigned char *>(&unary->field_24)[1] = 1;  // byte 0x25 of the definition
    DummyNode *node = (DummyNode *)getmem(8, sizeof(DummyNode));
    node->def = unary;
    node->head = ((void *&)tlsContext.tls_ec80);
    ((void *&)tlsContext.tls_ec80) = node;
}
