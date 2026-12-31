// Expands the vector intrinsics that this machine has no single instruction for.
// @ 0x10097700 forced 0,1,2,3,4,5,8,9,10,6,7
// build: ltcg
#include "tuple.h"
struct tagSYM;
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
    Tuple *last;
};
struct BlockList {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    BlockList *blocks;
};
extern int g_dummy;
// Stand-in: the link sees that the real test leaves ecx alone.
__declspec(noinline) bool VECT_CgMdTranslationRequired(Tuple *t) { Tuple *s = t->src; t->src = t->dst; t->dst = s; return g_dummy != 0; }
Tuple *VECT_CgTranslateIntrinsic(Tuple *t);
void VECT_CgTranslateToMachineDependent(tagFUNC *func)
{
    Tuple *end = func->blocks->last->last;
    Tuple *next;
    for (Tuple *t = func->blocks->first->first->next; t != end; t = next) {
        next = t->next;
        if (t->isInstr) {
            switch (t->opcode) {
            case 0x50d:
            case 0x510:
                continue;
            case 0x553:
                if (VECT_CgMdTranslationRequired(t))
                    VECT_CgTranslateIntrinsic(t);
                break;
            }
        }
    }
}
