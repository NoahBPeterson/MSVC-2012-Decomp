// Aliases prevent single-use copy propagation of reaching definitions.
#include "cse_cprop.h"
#include "context.h"

struct PasWord { unsigned lo, hi; };
struct PasGroup {
    char pad_0[0x38];
    tagGOPTLIST *members;
};

// @ 0x1010da20 forced 0,2,3,4,8,12,13,14,15,16,17,9,10,11~,5,7,1,6
void __fastcall GoptSingleUseCpropAliasRefIndex(unsigned index)
{
    // The remap path reads the PAS limit again for the subtraction.
    if (index >= *(volatile unsigned *)&tlsContext.tls_ec48)
        index = ((PasWord *&)tlsContext.pasMap)[(index - tlsContext.tls_ec48) * 2].lo;
    tagGOPTLIST *node = ((tagGOPTLIST **&)tlsContext.pasLists)[index];
    tagGOPTLIST *group = 0;
    while (node) {
        tagSYM *sym = node->sym;
        if (sym->storage == 0xc) {
            group = node;
            node = ((PasGroup *)sym)->members;
            if (!node) {
                // The group stays set here in the original too: at the end of the list its rest is visited again.
                node = group->next;
                continue;
            }
            sym = node->sym;
        }
        if (sym->isCandidate) {
            for (tagGOPTLIST *def = sym->defs; def; def = def->next)
                def->tuple->cseState = 0xb;
        }
        node = node->next;
        if (!node && group) {
            node = group->next;
            group = 0;
        }
    }
}
