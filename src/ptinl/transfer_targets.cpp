#include "tuple.h"
#include "symbol.h"
Tuple *PtInlCopyInlineeLabel(Tuple *);

// @ 0x101a51f0 forced 0,1,2,3,7/4,5,6; reg src ecx; reg sym eax; speed off
void PtInlRetargetInlineeTransfer(Tuple *transfer)
{
    if (transfer->kind == 0x11) {
        Tuple *src = transfer->src;
        if (src->kind == 4) {
            tagSYM *sym = src->sym;
            // The label is reloaded after the null test: it is volatile.
            if (*(Tuple *volatile *)&sym->label) {
                Tuple *target = PtInlCopyInlineeLabel(*(Tuple *volatile *)&sym->label);
                Tuple::ReplaceBranchTarget(transfer, target, 0);
            }
        }
    } else {
        Tuple *target = PtInlCopyInlineeLabel(transfer->inlineList);
        Tuple::ReplaceBranchTarget(transfer, target, 0);
        for (Tuple *arm = (Tuple *)transfer->field_40; arm; arm = arm->next) {
            target = PtInlCopyInlineeLabel((Tuple *)arm->field_40);
            Tuple::ReplaceBranchTarget(arm, target, 0);
        }
    }
}
