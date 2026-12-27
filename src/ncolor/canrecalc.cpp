// Whether a candidate's value can be computed again where it is needed, instead of being kept in memory.
#include "tuple.h"
#include "context.h"

struct SymHome {
    char pad_0[0x38];
    unsigned candidate;                             // 0x38
};
struct tagSYM {
    char pad_0[0xc];
    SymHome *home;                                  // 0xc
};
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;                              // 0x4
};
struct tagNCOLLOAD {
    tagNCOLLOAD *next;
    char pad_4[0x10];
    unsigned position;                              // 0x14
    char pad_18[4];
    unsigned char flags;                            // 0x1c
};
struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad_4[0x1c];
    tagNCOLLOAD *loads;                             // 0x20
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                    // 0x4
    tagNCOLREGION *regions;                         // 0x8
    char pad_c[8];
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    char pad_18[0x44];
};
enum { KIND_MEM = 2, KIND_3 = 3, KIND_4 = 4, KIND_5 = 5, KIND_6 = 6, KIND_7 = 7, LOAD_FLAG_4 = 4 };

static __forceinline int IsConstant(unsigned char kind)
{
    if (kind == KIND_7)
        return 1;
    int mask = (1 << kind) & (1 << KIND_3 | 1 << KIND_4);   // returned by value: `and eax, 0x18` in the caller, not `test`
    if (!mask)                                      // changes no instruction; without it the frame lacks 8 unused bytes
        return 0;
    return mask;
}

unsigned char MscAvoidGlobalRefetching(Tuple *);
int NColSDSULife(tagNCOLLIFETIME *);
int NColCandModifiedInLife(tagNCOLLIFETIME *, tagNCOLLIFETIME *, unsigned, int);
int NColMemOprModifiedInLife(Tuple *, tagNCOLLIFETIME *, tagSYM *);

// `position` is the definition to repeat; 0 means any of them, and then they all have to be the same instruction with
// one constant operand. The instruction may define nothing else and have no side effect. What it reads must not change
// while the candidate lives: registers are other candidates, at most one operand is in memory.
// @ 0x1009ae10 forced 0,10,11,12,14,16,17,18,19,20,21,22,24,25,26,27,28,35,36,37,38,39,40,9,41,42,1,2,3,4,5,6,7,8,29,33,34,23,30,32,15~,31~/13; frame align pad
int NColCanRecalc(tagNCOLLIFETIME *life, unsigned position)
{
    Tuple *def;
    tagNCOLTUPNUMLIST *other;
    if (position == 0) {
        other = life->defs;
        position = other->position;
        def = tlsContext.tuples[position];
        other = other->next;
        if (other) {
            Tuple *src = def->src;
            if (!src || src->next)
                return 0;
            if (!IsConstant(src->kind))
                return 0;
            for (; other; other = other->next)
                if (Tuple::CmpInstrs(def, tlsContext.tuples[other->position]))
                    return 0;
        }
    } else {
        def = tlsContext.tuples[position];
    }
    if (def->dst->next)
        return 0;
    if (Tuple::QuerySideEffectHelper(def, 1) && !NColSDSULife(life))
        return 0;
    if (def->dst->sym != life->sym && life->defs->next)
        return 0;

    Tuple *memory = 0;
    for (Tuple *src = def->src; src; src = src->next) {
        switch (src->kind) {
        case KIND_REG: {
            if (src->reg)
                return 0;
            tagNCOLLIFETIME *candidate = &tlsContext.candidates[src->sym->home->candidate];
            for (tagNCOLREGION *region = candidate->regions; region; region = region->next)
                for (tagNCOLLOAD *load = region->loads; load; load = load->next)
                    if (load->position == position && (load->flags & LOAD_FLAG_4))
                        return 0;
            if (NColCandModifiedInLife(candidate, life, 0, 0))
                return 0;
            break;
        }
        case KIND_MEM:
        case KIND_6:
            if (memory || MscAvoidGlobalRefetching(src))
                return 0;
            memory = src;
            break;
        case KIND_3:
        case KIND_4:
        case KIND_5:
        case KIND_7:
            break;
        default:
            return 0;
        }
    }
    if (memory && NColMemOprModifiedInLife(memory, life, 0))
        return 0;
    return 1;
}
