// Removes an instruction when nothing needs its results, and otherwise only the result that has no use.
#include "tuple.h"
#include "accessors.h"
CHECKED_READ(kind)
// Removes the definition a leaf uses when it has no effect, or else drops just the leaf's destination from it.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char flags;            // 0xb
    tagSYM *home;                  // 0xc
    int field_10[2];
    Tuple *def;                     // 0x18
    int field_1c;
    unsigned long regNumber;        // 0x20
    unsigned long field_24;
};
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
static __forceinline bool HasDef(Tuple *leaf)
{
    return In(leaf->kind, 6) && leaf->sym->def;
}
int SduCheckSafeToRemove(Tuple *, Tuple *);
Tuple *SduRemoveNoEffect(Tuple *, int);
int remove_tmpreg(Tuple *, Tuple *);
extern TupleType g_103f336c;
static __forceinline bool IsKind(unsigned char kind, int wanted)
{
    return kind == wanted;
}
// @ 0x10184c00 forced 0,1,2,11,12,31,3,5,13,14,15,16,17,18,19,20,21,22,23,30/24,25,26,27,28,29,4,6,7,9,8,10; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
Tuple *SduRemoveNoEffectDef(Tuple *leaf)
{
    Tuple *def = leaf->sym->def;
    Tuple *dst = Tuple::FindDstSym(def, leaf->sym);
    if (SduCheckSafeToRemove(def, dst)) {
        Tuple *next;
        for (Tuple *d = def->dst; d; d = next) {
            next = d->next;
            if (d == dst)
                continue;
            if (IsKind(Read_kind(d), 1) && Read_kind(d->sym) == 1)
                continue;
            if (!HasDef(d))
                break;
            Tuple *where;
            Tuple *use = Tuple::FindUseSym(def, d->sym, &where);
            if (use->opcode == 0x577) {
                Tuple::RemoveDst(def, d);
                Tuple::Remove(use, 0);
            } else {
                Tuple *reg = Tuple::FindReg(def->src, d->reg);
                Tuple::ReplaceSrc(use, where, reg);
                Tuple::RemoveDst(def, d);
                Tuple::ReplaceSrc(def, reg, Tuple::MakeTmpVar(reg->type));
            }
        }
        return SduRemoveNoEffect(def, 0);
    }
    if ((unsigned)def->opcode > 0 && (unsigned)def->opcode < 0x4f5 && IsKind(Read_kind(def), 0xc)) {
        unsigned char kind = Read_kind(dst);
        if (!HasDef(dst) || !Tuple::FindReg(def->src, dst->reg)) {
            if (kind == 1 && dst->reg && Read_kind(dst->reg) == kind)
                dst->sym = dst->reg;
            else {
                Tuple *except = Tuple::MakeExcept(0x577, g_103f336c);
                Tuple::AppendSrc(except, dst);
                Tuple::InsertAfter(def, except);
            }
            return def;
        }
    }
    if (IsKind(Read_kind(def), 0xe) || Read_kind(def) == 0x12)
        remove_tmpreg(def, dst);
    else {
        Tuple *tmp = Tuple::MakeTmpVar(dst->type);
        if (remove_tmpreg(def, dst))
            Tuple::AppendDst(def, tmp);
    }
    return def;
}
