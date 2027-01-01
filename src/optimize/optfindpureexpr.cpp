// Finds the pure expressions among the operands of an instruction and simplifies each of them.
enum TyBaseType {};
enum TyFEAlign {};
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
static __forceinline int InSigned(signed char kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
#include "symbol.h"
#include "accessors.h"
CHECKED_READ(def)
// Whether the leaf is a temporary that has a single definition.
static __forceinline bool HasDef(Tuple *leaf) { return In(leaf->kind, 6) && Read_def(leaf->sym); }
int OptEndOfPureExpr(Tuple *, Tuple *);
Tuple *OptExpr2(Tuple *, int);
static __forceinline unsigned &FlagsOf(Tuple *leaf) { return (unsigned &)leaf->block; }
static __forceinline void Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}
static __forceinline void DetachInstrMemRefRegs(Tuple *t)
{
    for (Tuple *dst = t->dst; dst; dst = dst->next)
        if (InSigned(dst->kind, 0x60))
            FlagsOf(dst) |= 0x8000;
    Tuple *prev = 0;
    Tuple *next;
    for (Tuple *src = t->src; src; src = next) {
        next = src->next;
        if (InSigned(src->kind, 0x60))
            FlagsOf(src) |= 0x8000;
        if (In(src->kind, 0xffe) && (FlagsOf(src) & 0x80)) {
            prev->next = next;
            src->next = 0;
        } else
            prev = src;
    }
}
// @ 0x100b9170 forced 0,18,1,2,3,7,17,19,20,21,22,23,27,28,29,31,32,34,35,36,24,26,4,6,33,8,12,13,14,15,16,30,5,9,10,11/25
void OptFindPureExpr(Tuple *t)
{
    for (Tuple *src = t->src; src; src = src->next) {
        if (FlagsOf(src) & 0x80)
            continue;
        if (InSigned(src->kind, 6) && Read_def(src->sym)) {
            Tuple *def = Read_def(src->sym);
            if (OptEndOfPureExpr(def, src))
                OptExpr2(def, FlagsOf(src) >> 7 & 1);
            else
                OptFindPureExpr(def);
        } else if (In(src->kind, 0x60)) {
            if (src->dst && HasDef(src->dst))
                OptExpr2(Read_def(src->dst->sym), 1);
            if (src->src && HasDef(src->src))
                OptExpr2(Read_def(src->src->sym), 1);
        }
    }
    Unlink(t);
    DetachInstrMemRefRegs(t);
}
