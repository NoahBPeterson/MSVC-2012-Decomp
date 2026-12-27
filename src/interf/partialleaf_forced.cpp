// Testing whether a leaf tuple partially interferes with a symbol.
#include "internal.h"
#include "context.h"

int __fastcall ItfSymsPartialInterf(tagSYM *, tagSYM *);
int __fastcall ItfIsMemberOfPas(tagSYM *, unsigned);
int __fastcall ItfStackLocIsMemberOfPas(tagSYM *, unsigned);

// @ 0x101b1ed0 forced 0,10,11,12,9,5,8,6/1,2,3,4,7
int __fastcall ItfPartialInterfSymLeaf(tagSYM *sym, Tuple *t)
{
    switch (t->kind) {
    case 1:
        if (!t->reg || t->reg->byte_8 == 2)
            return ItfSymsPartialInterf(sym, t->sym);
        break;
    case 2:
        return ItfSymsPartialInterf(sym, t->sym);
    case 6: {
        unsigned pas = (unsigned)t->reg;
        if (!((unsigned &)tlsContext.stacked))
            return ItfIsMemberOfPas(sym, pas);
        return ItfStackLocIsMemberOfPas(sym, pas);
    }
    case 11: {
        unsigned pas = (unsigned)t->sym;
        if (!((unsigned &)tlsContext.stacked))
            return ItfIsMemberOfPas(sym, pas);
        return ItfStackLocIsMemberOfPas(sym, pas);
    }
    }
    return 0;
}
