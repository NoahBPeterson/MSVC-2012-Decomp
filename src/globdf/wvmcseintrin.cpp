// globdf.obj: giving the results of the WVM intrinsics 0xba5..0xba7 a single definition each, and moving or copying the
// tree that computes one to where it is used.
// build: ltcg
#include "tuple.h"

// What this function reads of a symbol.
struct tagSYM {
    TupleType type;                                 // 0x00
    char field_4[0x14];                             // 0x04
    Tuple *definition;                              // 0x18
    char field_1c[0x40];                            // 0x1c
    Tuple *intrinDef;                               // 0x5c the intrinsic that sets the symbol
    unsigned short intrinMoved : 1;                 // 0x60 its tree already stands at a use
    unsigned short intrinVaries : 1;                //      set by different instructions: leave it alone
};

struct tagINTR_INFO {
    unsigned __int64 flags;                         // 0x40: can be shared
    char field_8[0x10];
};
extern const tagINTR_INFO Intrin_attrs[];

int MscWantToCSEIntrin(Tuple *t);
template <class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> GenFiber;

// The body of a callee, so that the link knows here too that it reads one argument and leaves edx alone. Its own file is
// misc/intrinsics.cpp.
__declspec(noinline) int MscCanCSEIntrin(unsigned short op, Tuple *)
{
    switch (op) {
    case 0x140:
        return !GenFiber.value;
    case 0x17b:
        return 0;
    default:
        return 0;
    }
}
void SduMoveTreeBefore(Tuple *where, Tuple *t);
Tuple *SduReplicateDeftree(Tuple *t, Tuple *user, Tuple **first, Tuple **last);

// Reading the kind before the assertion keeps its load in front of the load of the symbol, as in the original.
static __forceinline int IsSymRef(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    __assume(leaf != 0);
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The instructions from `first` to `last`, both included.
// @ 0x101c2c80 forced frame align pad
void sub_101c2c80(Tuple *first, Tuple *last)
{
    Tuple *end = last->next;
    Tuple *nextInstr;
    for (Tuple *t = first; t != end; t = nextInstr) {
        nextInstr = t->next;
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;

        if (t->opcode == 0x553) {
            unsigned intrin = t->intrinNum;
            if (((Intrin_attrs[intrin].flags & 0x40) || MscCanCSEIntrin(intrin, t)) && MscWantToCSEIntrin(t)
                && intrin >= 0xba5 && intrin <= 0xba7) {
                Tuple *dst = t->dst;
                tagSYM *sym = dst->sym;
                if (!IsSymRef(dst) || !sym->definition) {
                    if (!sym->intrinVaries) {
                        sym->intrinMoved = 0;
                        sym->intrinDef = t;
                    } else {
                        Tuple *tmp = Tuple::MakeTmpReg(dst->type);
                        Tuple::MakeUnary(0x510, tmp->type, t->dst, tmp, Tuple::InsertAfter, t);
                        Tuple::ReplaceDst(t, t->dst, tmp);
                        tmp->sym->definition = t;
                    }
                }
            }
        }

        Tuple *nextSrc;
        for (Tuple *src = t->src; src; src = nextSrc) {
            nextSrc = src->next;
            if (!IsSymRef(src))
                continue;
            tagSYM *sym = src->sym;
            Tuple *def = sym->intrinDef;
            if (!def || sym->intrinVaries)
                continue;

            Tuple *value;
            if (!sym->intrinMoved) {
                Tuple *before = t->prev;
                value = Tuple::MakeTmpReg(def->dst->type);
                Tuple::ReplaceDst(def, def->dst, value);
                value->sym->definition = def;
                SduMoveTreeBefore(t, def);
                sym->intrinMoved = 1;
                sub_101c2c80(before->next, t->prev);
            } else {
                Tuple *copyFirst;
                Tuple *copyLast;
                value = SduReplicateDeftree(def->dst, 0, &copyFirst, &copyLast);
                Tuple::InsertListAfter(t->prev, copyFirst, 0);
                sub_101c2c80(copyFirst, copyLast);
            }
            Tuple::ReplaceSrc(t, src, value);
        }
    }
}
