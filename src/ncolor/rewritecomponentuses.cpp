// Rewrite the register operands of an instruction and repair references at its position.
#include "tuple.h"
#include "context.h"
struct tagSYM {
    char pad_0[0xc];
    tagSYM *home;
    char pad_10[0x28];
    unsigned candidate;
};
struct Ref {
    Ref *next;
    Tuple *where;
    char pad_8[0xc];
    unsigned position;
    int field_18;
    unsigned flags;
};
struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad_4[0x1c];
    Ref *uses;
    char pad_24[0x14];
    unsigned flags;
};
struct tagNCOLLIFETIME {
    char pad_0[8];
    tagNCOLREGION *regions;
    char pad_c[0x50];
};
tagSYM *NColGetPhysregAssignedAtAppear(unsigned, tagNCOLLIFETIME *);
tagSYM *NColMdGetSubreg(Tuple *, tagSYM *, tagSYM *);
Tuple *NColFindFirstComponentUse(tagSYM *, unsigned);
void NColMoveComponentDef(tagSYM *, Tuple *, Tuple *);

// @ 0x100c6830 forced 0,1,2,3,5,6,7,8,9,10,11,14,15,4,12,13,16,17,19,22,18/20,21,23; conv ?NColMdGetSubreg@@YIPAUtagSYM@@PAVTuple@@PAU1@1@Z dead=1; speed off; reg _t$1#2 ecx; counts entry=1000 bi@21.0=0:0:0 bi@49.0=0:0:0 fill
void NColRewriteComponentUses(Tuple *t, unsigned position)
{
    for (Tuple *op = t->src; op; op = op->next) {
        if (op->kind != KIND_REG)
            continue;
        tagSYM *sym = op->sym->home;
        tagNCOLLIFETIME *life = &tlsContext.candidates[sym->candidate];
        tagSYM *reg = NColGetPhysregAssignedAtAppear(position, life);
        op->reg = NColMdGetSubreg(op, sym, reg);
        for (tagNCOLREGION *r = life->regions; r; r = r->next) {
            for (Ref *ref = r->uses; ref; ref = ref->next) {
                if (ref->position != position || (ref->flags & 1))
                    continue;
                if (r->flags & 4) {
                    NColMoveComponentDef(sym, NColFindFirstComponentUse(sym, position), tlsContext.tuples[position]);
                } else {
                    Tuple *q = ref->where;
                    // t becomes the place of a reference that has none yet or stands behind t in its block
                    if (!q)
                        ref->where = t;
                    else
                        while (q->kind != KIND_BLOCK) {
                            if (q == t) {
                                ref->where = t;
                                break;
                            }
                            q = q->prev;
                        }
                }
            }
        }
    }
}
