// Says whether a conversion of a variable can move out of a loop.
#include "tuple.h"
struct tagSYM {
    char field_0[0x18];
    Tuple *def;
    void *hash;
};
static __forceinline int BaseIsNumber(unsigned type) { return 1 << (type >> 12 & 0x1f) & 0x1e; }
static __forceinline int IsSym(unsigned char kind) { return 1 << kind & 6; }
static __forceinline int HasDef(Tuple *t) { return 1 << (signed char)t->kind & 6 && t->sym->def; }
// @ 0x10193a60 forced 0,9,10,1,2,3,4,5,6,7,8
unsigned char LoptIsHoistableConvertCandidate(Tuple *t)
{
    if (t->opcode != 0x514 || !BaseIsNumber(t->type.bits))
        return 0;
    Tuple *src = t->src;
    if (!BaseIsNumber(src->type.bits) || !IsSym(src->kind) || HasDef(src))
        return 0;
    Tuple *dst = t->dst;
    if (!IsSym(dst->kind) || !dst->sym->hash)
        return 0;
    return 1;
}
