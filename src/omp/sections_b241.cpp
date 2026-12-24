// OpenMP lowering (omp.obj): sections. The runtime hands out section numbers and a switch jumps to each section.
#include "lowering_b241.h"

struct casenode_st {
    casenode_st *next;
    int field_4;
    __int64 low, high;          // +8, +0x10
    Tuple *label;               // +0x18; in the first node the default
    char field_1c[0x2c];
};
Tuple *PogoSwMakeSwitch(casenode_st *, Tuple *, Tuple *);
Tuple *SwGenSwitch(casenode_st *, Tuple *);
extern __declspec(thread) int tls_1073c;

static __forceinline casenode_st *NewCase()
{
    return (casenode_st *)getmem(8, sizeof(casenode_st));
}

// @ 0x101d8bc0 forced frame align on; conv ?MakeTmpCall@Tuple@@SIPAV1@KVTupleType@@PAV1@EP6IX11@Z1@Z dead=0; conv ?PogoSwMakeSwitch@@YIPAVTuple@@PAUcasenode_st@@PAV1@1@Z dead=1; reg _end$1#2 ecx; reg _stop$1 eax
Tuple *OmpDoSections(Tuple *t)
{
    Tuple *first = OmpFindNextInstr(t);
    Tuple *end = OtlGetBlkNestNode(first)->last;
    Tuple *loop = NewLabel();
    Tuple::InsertAfter(t, loop);
    tagSYMBOL *advance = OmpLibHelper(HelperSectionsNext, 0);
    Tuple *call = Tuple::MakeTmpCall(OpCall, g_103e81dc, Tuple::MakeUserAddr(advance), 0, Tuple::InsertAfter, loop);
    Tuple *var = Tuple::MakeTmpVar(g_103e81dc);
    Tuple *number = Tuple::MakeUnary(OpAssign, g_103e81dc, var, call->dst, Tuple::InsertAfter, call);
    Tuple *done = NewLabel();
    Tuple::InsertAfter(end, done);
    casenode_st *last = NewCase();
    casenode_st *cases = last;
    int count = 0;
    last->label = done;
    Tuple *stop = end->prev->next;
    Tuple *volatile kept = stop;    // read from memory at the end of each round, as the original does
    Tuple *next;
    Tuple *p = first->next;
    if (p != stop) {
        do {
            next = p->next;
            if (p->kind == KindPragma) {
                switch (p->opcode) {
                case 0x598:
                    p = next;
                    continue;
                case 0x599:
                    continue;
                case 0x5a9: {
                    Tuple *label = NewLabel();
                    Tuple::Replace(p, label);
                    last = last->next = NewCase();
                    last->low = last->high = count;
                    last->label = label;
                    if (count > 0)
                        Tuple::MakeBranch(OpJump, 0, loop, 0, 0, Tuple::InsertBefore, label);
                    count++;
                    break;
                }
                }
            }
        } while ((p = next) != kept);
    }
    Tuple::MakeBranch(OpJump, 0, loop, 0, 0, Tuple::InsertBefore, end);
    Tuple *init = OmpMakeHelperCall(HelperSectionsInit, Tuple::InsertAfter, t);
    OmpAddIntConstArg(init, g_103e81dc, count);
    SduRemoveNoEffect(t, 1);
    if (tls_1073c)
        PogoSwMakeSwitch(cases, 0, number);
    else
        SwGenSwitch(cases, number);
    return first;
}
