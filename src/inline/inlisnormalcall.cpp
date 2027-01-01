// Whether a call names its target directly.
#include "fesymbol.h"
#include "symbol.h"
#include "tuple.h"
#include "accessors.h"
#include "context.h"
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    tagSYMBOL *symbol;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagMOD;
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
CHECKED_READ(managed)
void WarnForFailedInline(tagSYMBOL *, Tuple *);
static __forceinline bool IsIntrinsic(tagSYM *sym)
{
    Tuple *volatile &def = sym->def;
    if (!def)
        return false;
    Tuple *made = def;
    return made->kind == 0x12 && made->intrinNum == 0xbb5;
}
// Whether the call goes through a value that intrinsic 0xbb5 made.
static __forceinline bool IsThroughIntrinsic(Tuple *leaf)
{
    if (!leaf)
        return false;
    Tuple *last;
    do {
        last = leaf;
        leaf = leaf->next;
    } while (leaf);
    return In(last->kind, 6) && IsIntrinsic(last->sym);
}
// @ 0x100bc2a0 forced 0,7,8,9,10,23,11,16,22,12,13,14,15,1/2,3,4,5,6,17,18,19,20,21; frame align pad; reg _t$1 ebx; reg _made$1 ecx
int InlIsNormalCall(Tuple *t)
{
    Tuple *target = t->src;
    if (tlsContext.managed && IsThroughIntrinsic(target))
        return 0;
    if (target->kind == 4 && target->symbol->storage == 4 && target->symbol->bits & 0x8000)
        return 1;
    if (target->kind == 2) {
        tagSYMBOL *symbol = target->sym->owner->symbol;
        if (symbol && symbol->storage == 4 && symbol->bits & 0x8000 && symbol->bits & 0x400)
            return 1;
    }
    if (Read_managed(&tlsContext) && target->kind == 4) {
        tagSYMBOL *symbol = target->symbol;
        if (symbol->storage == 4 && !(symbol->bits & 0x8000) && symbol->bits & 0x80000)
            WarnForFailedInline(symbol, t);
    }
    return 0;
}
