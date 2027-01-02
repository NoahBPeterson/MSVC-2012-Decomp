// A definition of a restrict-qualified user variable.
#include "tuple.h"
#include "symbol.h"
#include "context.h"

char *getmem(unsigned pool, unsigned size);
tagSYM *GetDerefSym(tagSYM *sym, long a);

struct DefNode {
    DefNode *next;
    Tuple *def;
};

// @ 0x101a2570 exact
void CreateRestrictUserVarDef(tagSYM *sym, Tuple *where)
{
    if (sym->field_38_p) {
        TupleType type;
        type.bits = sym->type.bits;
        tagSYM *deref = GetDerefSym(sym, (long)where);
        Tuple *addr = Tuple::MakeDataAddr(0x4fd, deref);
        Tuple *use = Tuple::MakeUnary(0x510, type, Tuple::MakeSym(0x4fd, type, sym), addr, Tuple::InsertAfter, where);
        *((unsigned char *)&use->field_24 + 1) = 1;
        DefNode *n = (DefNode *)getmem(8, 8);
        n->def = use;
        n->next = (DefNode *)((void *&)tlsContext.tls_ec80);
        ((void *&)tlsContext.tls_ec80) = n;
    }
}
