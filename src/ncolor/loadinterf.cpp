// Whether a load interferes with a physical register's live range.
#include "ncolload.h"
#include "ncollifetime.h"
#include "fleet/ncolor_internal_s003.h"
#include "fleet/ncolor_s003.h"
#include "context.h"

struct tagSYM {
    char pad[0xc];
    tagSYM *home;                                   // 0xc
    char pad2[0x28];
    unsigned candidate;                             // 0x38
};

tagNCOLREGION *NColRegionPrior(tagNCOLLIFETIME *, unsigned, unsigned *);
int NColPhysregUseInRange(tagNCOLLIFETIME *, tagSYM *, unsigned, unsigned);

// @ 0x100ca2d0 forced 0,6,7,1,5,9,10,2,3,4,8
int NColPhysregLoadInterf(tagNCOLLIFETIME *life, tagNCOLLOAD *load, unsigned position)
{
    unsigned at = load->position;
    for (Tuple *t = tlsContext.tuples[position]->src; t; t = t->next) {
        if (t->kind == KIND_REG) {
            tagNCOLREGION *prior = NColRegionPrior(&tlsContext.candidates[((tagSYM *)t->field_24)->home->candidate], at, &position);
            if (prior) {
                tagSYM *physreg = prior->reg;
                if (physreg && NColPhysregUseInRange(life, physreg, position, at))
                    return 1;
            }
        }
    }
    return 0;
}
