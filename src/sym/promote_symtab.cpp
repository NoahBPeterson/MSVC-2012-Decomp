// Promotion of a temporary variable into a given symbol table (sym.obj); the
// SymPromoteTmpvar of promote.cpp with the table passed in.
#include "equiv_types.h"
#include "context.h"
struct tagSYMTAB;
enum tagMEMPOOL { MP_HEAP = 0 };
int iltype(TupleType);
tagSYMBOL *newnametab(tagSYMTAB *, unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long, unsigned char);
void SSSetBESym(tagSYMBOL *, tagSYM *);
void SsrChangeAlignment(tagSYMBOL *, unsigned char);

// @ 0x101e6aa0 exact
void SymPromoteTmpvarInSymtab(tagSYM *sym, tagSYMTAB *tab)
{
    tagSYM *base = sym->base;
    tagSYMBOL *name = newnametab(tab, iltype(sym->type), base->size, 1, MP_HEAP, 4, 0, 0);
    SSSetBESym(name, base);
    name->flags_42 = (name->flags_42 & ~0x20) | ((base->flags_b << 1) & 0x20);
    SsrChangeAlignment(name, base->alignment - 1);
    for (tagSYM *p = base; p; p = p->nextEquiv) {
        p->storage = 4;
        p->symbol = name;
        SbvSetBit(((SymTable *)tlsContext.symtab)->promoted, p->number);
    }
}
