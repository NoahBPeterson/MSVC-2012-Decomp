// The dummy global reference built for a restrict-qualified symbol.
#include "tuple.h"
#include "context.h"

struct tagSYM {
    int field_0;        // the type bits of the reference
    char pad_4[0x7c];
};

struct DefNode {
    DefNode *next;
    Tuple *def;
};

char *getmem(unsigned pool, unsigned size);

// @ 0x100521b0 exact
void __fastcall CreateDummyGlobalRef(tagSYM *sym, Tuple *where)
{
    TupleType ty;
    ty.bits = sym->field_0;
    Tuple *addr = Tuple::MakeIndir(0x504, ty, 0, 0, 0, 0, 0, 0xff);
    Tuple *use = Tuple::MakeUnary(0x510, ty, addr,
        Tuple::MakeSym(0x4fd, ty, sym), Tuple::InsertBefore, where);
    *(unsigned char *)&use->field_24 = 1;
    DefNode *n = (DefNode *)getmem(8, 8);
    n->def = use;
    n->next = (DefNode *)((void *&)tlsContext.tls_ec80);
    ((void *&)tlsContext.tls_ec80) = n;
}
