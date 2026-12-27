// Merging two head blocks in the fg DAG.
#include "context.h"
class Tuple;
struct S4 { char pad[4]; Tuple *field_4; };
class Tuple {
public:
    char pad0[4];
    Tuple *field_4;             // +4
    char pad8[0x1c];
    // ...
    static void __fastcall MoveBefore(Tuple *, Tuple *);
    static void __fastcall RemoveRange(Tuple *, Tuple *);
};
struct tagFGDAGGRAPH {
    char pad38[0x38];
    S4 *field_38;               // +0x38
    unsigned char field_3c;     // +0x3c
};
void __fastcall PogoFgFixMerge(Tuple *, Tuple *, Tuple *, Tuple *, Tuple *);
void __fastcall FgRelocateLabelsForMerge(Tuple *, Tuple *, Tuple *, Tuple *, unsigned long, int);
void __fastcall FgRemoveDeadRelocatedLabels();

// @ 0x101a8480 forced 0,2,4,5,6/1,3
void __fastcall FgDoHeadMerge(tagFGDAGGRAPH *g1, tagFGDAGGRAPH *g2,
                              Tuple *where, Tuple *before, Tuple *where2)
{
    Tuple *last1 = g1->field_38->field_4;
    Tuple *last2 = g2->field_38->field_4;
    CContext *state = (CContext *)&tlsContext;
    __assume(state != 0);                       // the address of a variable; keeps it in a register
    if (state->profileMode == 2)
        PogoFgFixMerge(before->field_4, last2, where, last1, 0);
    if (g2->field_3c & 1) {
        FgRelocateLabelsForMerge(before, last2, where, last1, (unsigned long)-1, 1);
        FgRemoveDeadRelocatedLabels();
    }
    if (where2 != where)
        Tuple::MoveBefore(last1, where2);
    Tuple::MoveBefore(last1, where);
    Tuple::RemoveRange(before->field_4, last2);
}
