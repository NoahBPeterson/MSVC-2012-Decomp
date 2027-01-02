#include "equiv_types.h"
#include "context.h"
enum tagMEMPOOL { MP_HEAP = 0 };
int iltype(TupleType);
tagSYMBOL *newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
void SSSetBESym(tagSYMBOL *, tagSYM *);
void SsrChangeAlignment(tagSYMBOL *, unsigned char);
void ItfAddPasForTmpVar(tagSYM *);

// @ 0x1008f830 forced frame align pad
void SymPromoteTmpvar(tagSYM *sym, int addPas)
{
    tagSYM *base = sym->base;
    long size = base->size;
    tagSYMBOL *name = newname(iltype(sym->type), size, 1, MP_HEAP, 4, 0);
    SSSetBESym(name, base);
    name->flags_42 = (name->flags_42 & ~0x20) | ((base->flags_b << 1) & 0x20);
    SsrChangeAlignment(name, base->alignment - 1);
    for (tagSYM *p = base; p; p = p->nextEquiv) {
        p->storage = 4;
        p->symbol = name;
        SbvSetBit(((SymTable *)tlsContext.symtab)->promoted, p->number);
    }
    if (addPas)
        ItfAddPasForTmpVar(base);
}

// @ 0x10156290 forced 0,1,2,3,4,10,11,12/5,6,7,8,9
unsigned char FeSymIsReadOnly(tagSYMBOL *sym)
{
    tagSYMBOL *seg = sym->segment;
    if (!seg || (seg->attributes_52 && (seg->attributes_52 & 0x80000000)))
        return 0;
    unsigned char kind = seg->segmentKind_4c;
    return kind == 0 || kind == 4 || kind == 0x1b || kind == 0x20 ||
           kind == 0x1f || kind == 5 || kind == 0x23;
}
