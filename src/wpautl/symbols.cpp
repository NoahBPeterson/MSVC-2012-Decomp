// build: /Ob1
#include "symbol.h"
#include "tuple.h"

struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;
    unsigned char field_35;
    unsigned char flags;
    char field_37[8];
    unsigned char functionFlags;
};

struct SymbolInfo {
    int field_0;
    tagSYMBOL *symbol;
    char field_8[8];
    int field_10;
};


class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
enum WPA_PHASE;
int WpaEntryMightBeTrackable(tagSYMBOL *);
int WpaSymIsSafe(tagSYM *);
int WpaSymCanBeRestrict(tagSYM *);
unsigned SSSetIsWpaNoRestrict(tagSYMBOL *, unsigned);
unsigned SSSetIsWpaNoConst(tagSYMBOL *, unsigned);

// @ 0x10109fe0 exact
int WpaEntryIsTrackable(tagSYMBOL *entry)
{
    if (Ltcg.value)
        return WpaEntryMightBeTrackable(entry);
    return 0;
}

// @ 0x100ceb20 exact
void WpaSetSymNoRestrict(tagSYM *sym, WPA_PHASE)
{
    tagSYMBOL *symbol = sym->info_c->symbol;
    if (symbol->kind == 1)
        SSSetIsWpaNoRestrict(symbol, 1);
}

// @ 0x101a8510 forced conv ?SSSetIsWpaNoConst@@YIIPAUtagSYMBOL@@I@Z dead=1
void WpaSetSymIsNotGlobConst(tagSYM *sym)
{
    tagSYMBOL *symbol = sym->info_c->symbol;
    if (symbol && symbol->kind == 1)
        SSSetIsWpaNoConst(symbol, 1);
}

// @ 0x100d06e0 forced 0,1,3,4,2
int WpaSymIsGlobal(tagSYM *sym)
{
    tagSYMBOL *symbol = sym->info_c->symbol;
    return symbol && (symbol->flags & 0x20);
}

// @ 0x101acc70 exact
int WpaSsrIsCtor(tagSYMBOL *symbol)
{
    return symbol && symbol->kind == 4 && (symbol->functionFlags & 1);
}

// @ 0x100ce7c0 exact
int WpaSymIsUnaliasedScalar(tagSYM *sym)
{
    return WpaSymIsSafe(sym) && !sym->info_c->field_10;
}

// @ 0x10101be0 forced 0,3,4,1,2
int WpaTupCanConsiderRestrictSym(Tuple *t)
{
    return t->kind == 2 && WpaSymCanBeRestrict(t->sym);
}

// @ 0x10101bc0 forced 0,3,4,1,2
int WpaTupCanBeRestrictSym(Tuple *t)
{
    return WpaTupCanConsiderRestrictSym(t) && !(t->operandFlags & 0x100);
}
