#include "symbol.h"

// PointsToAnalysis: address-of propagation and preprocessing passes.
class Tuple;
struct tagSYM;
class PointsToAnalysis {
    void WalkSrcs(tagSYM *, Tuple *, int, int);
    void TrackSym(tagSYM *);
    void WalkSDSU(tagSYM *, Tuple *, int, int);
};

struct tagBV;
void SbvSetBit(tagBV *, unsigned long);
struct callStubInfo {
    char pad[0x8c];
    tagSYM *field_8c;                    // 0x8c
};
callStubInfo *sub_102342d0();
int sub_10234a50(Tuple *);

// Whether the operand names a symbol (kinds 1 and 2).
static __forceinline bool HasSymbol(Tuple *t)
{
    return ((1u << t->kind) & 6) != 0;
}

// Whether one of the operands is the address of a symbol.
static __forceinline int HasAddress(Tuple *operand)
{
    int found = 0;
    for (; operand; operand = operand->next)
        if (operand->kind == 3)
            found = 1;
    return found;
}

// @ 0x10237ac0 forced frame align on; reg _sym$1 edi; prio _target$1 first; prio _p$1 first; prio _sym$1 first; reg _op$1 esi; reg t354 eax; reg _found$1 edx; reg s21 ecx
void PointsToAnalysis::WalkSrcs(tagSYM *target, Tuple *t, int store, int address)
{
    unsigned op = t->opcode_u32;
    if (store) {
        if (HasAddress(t->src)) {
            tagSYM *dest = t->dst->sym;
            TrackSym(dest);
            SbvSetBit(target->stores, dest->key);
            target = dest;
            store = 0;
        }
    }
    if ((op == 0x510 || op == 0x50d) && t->src->kind == 7 && !t->src->integer)
        SbvSetBit(target->pointsTo, sub_102342d0()->field_8c->key);

    for (Tuple *p = t->src; p; p = p->next) {
        if (op == 0x552 && p == t->src)
            continue;
        if (p->kind == 3) {
            SbvSetBit(target->pointsTo, p->sym->base->key);
            address = 1;
        } else if (HasSymbol(p) && sub_10234a50(p)) {
            tagSYM *sym = p->sym;
            if (sym->def) {
                WalkSDSU(target, sym->def, store, address);
            } else {
                if (address && sym->kind != 3 && !(sym->flags_b & 0x20) && op != 0x552)
                    continue;
                if (sym->flags_b & 0x20)
                    address = 1;
                TrackSym(sym);
                if (store)
                    SbvSetBit(target->stores, sym->key);
                else
                    SbvSetBit(target->deps, sym->key);
            }
        }
    }
}
