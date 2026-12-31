// Inverting a conditional branch in the fg DAG.
#include "tuple.h"
extern const long long Opcode_dope[];
unsigned long __fastcall MapOpcode(unsigned long);

int __fastcall FgCheckConditionalInversion(Tuple *, unsigned long *);

// @ 0x10185fc0 forced 0,9,10,11,12,1,2,3,4,8,13,7/5,6
void __fastcall FgInvertConditional(Tuple *t)
{
    Tuple *s = t->next;
    int again = 1;
    if (!s)
        return;
    while (again) {
        unsigned long arg = 0;
        switch (FgCheckConditionalInversion(s, &arg)) {
        case 0:
            s = s->next;
            if (!s)
                return;
            continue;
        case 1:
            again = 0;
            break;
        case 2:
            if (arg)
                s->opcode = MapOpcode(arg);
            break;
        default:
            Tuple::ReverseCBranch(s);
            break;
        }
        if (!again)
            break;
        if ((s->flags & 1) && (Opcode_dope[s->opcode] & 2))
            return;
        s = s->next;
        if (!s)
            return;
    }
}
