// Find the inner loop whose zero-trip test is a given tuple.
#include "tuple.h"
#include "loop.h"

// What a branch jumps to: only the fields read here.
struct BranchTarget {
    char field_0[0x20];
    Tuple *field_20;                                // 0x20: the tuple in front of it is where the test is looked for
};

struct LoopEntryList {
    char field_0[8];
    BranchTarget *target;                           // 0x8
};

struct LoopEntry {
    char field_0[8];
    LoopEntryList *list;                            // 0x8
};


// Looks through the loops directly inside `loop` for one that starts at the target of the branch t and has t in front of
// it, tuples of opcode 0x52a in between left out.
// @ 0x101aa610 forced 0,8,9,1,2,7,11,12,3,5,4,6,10
int __fastcall LurIsZeroTripTestOfAnInnerLoop(Tuple *t, tagLOOP *loop, tagLOOP *&found)
{
    tagLOOP *l = loop->inner;
    found = 0;
    for (; l; l = l->next) {
        if (l->flags_4c & 2) {
            BranchTarget *target = ((LoopEntry *)l->field_10_void)->list->target;
            if (target == (BranchTarget *)t->field_2c) {
                Tuple *test = target->field_20->prev;
                while ((test->flags & TUPLE_IS_INSTR) && test->opcode == 0x52a)
                    test = test->prev;
                if (test->prev == t) {
                    found = l;
                    return 1;
                }
            }
        }
    }
    return 0;
}
