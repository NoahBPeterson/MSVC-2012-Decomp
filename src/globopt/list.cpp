// Small list helpers of the global optimiser.
#include "tuple.h"
#include "context.h"

struct tagGOPTLIST {
    tagGOPTLIST *next;
    void *item;
};
struct tagSYM {
    char field_0[0x20];
    unsigned long number;
    char field_24[0x20];
    tagGOPTLIST *assignments;
    char field_48[0x14];
    tagGOPTLIST *defs;
    tagGOPTLIST *uses;                            // the uses still to visit
};

tagGOPTLIST *GoptListPop(tagGOPTLIST *list, void **item);
struct tagBV;
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);

// @ 0x1015f130 forced 0,1,2,3,7,4,5,6
tagGOPTLIST *GoptListRemove(tagGOPTLIST *list, void *item)
{
    tagGOPTLIST *prev = 0;
    for (tagGOPTLIST *p = list; p; p = p->next) {
        if (p->item == item) {
            if (prev)
                prev->next = p->next;
            else
                list = p->next;
            break;
        }
        prev = p;
    }
    return list;
}

// @ 0x1015d6b0 exact
Tuple *GoptGetDef(tagSYM *sym)
{
    Tuple *def;
    sym->defs = GoptListPop(sym->defs, (void **)&def);
    return def;
}

// @ 0x1019fe60 forced 0,3,4,1,2,5,6
void GoptReplaceUse(tagSYM *sym, Tuple *oldUse, Tuple *newUse)
{
    for (tagGOPTLIST *p = sym->uses; p; p = p->next) {
        if (p->item == oldUse) {
            p->item = newUse;
            break;
        }
    }
}

// @ 0x101a9760 forced 0,3,4,6,7,1,2,5
tagSYM *GoptGetAvailbleAssign(tagSYM *sym, tagBV *available)
{
    for (tagGOPTLIST *p = sym->assignments; p; p = p->next)
        if (SbvTestBit(available, ((tagSYM *)p->item)->number))
            return (tagSYM *)p->item;
    return 0;
}

// @ 0x1015cda0 forced 0,2,1
void GoptGenSym(tagSYM *sym)
{
    if (!tlsContext.inCodeMotion)
        SbvSetBit(tlsContext.available, sym->number);
}

// @ 0x1015e140 exact
Tuple *GoptGetUse(tagSYM *sym)
{
    Tuple *use;
    sym->uses = GoptListPop(sym->uses, (void **)&use);
    return use;
}

// @ 0x101122e0 forced 0,1,4,5,2,3
int GoptSideEffectsInRange(Tuple *from, Tuple *to)
{
    Tuple *end = to->prev->next;
    Tuple *t = from;
    do {
        t = t->next;
        if (t == end)
            return 0;
    } while (!(t->flags & TUPLE_IS_INSTR));
    return 1;
}
