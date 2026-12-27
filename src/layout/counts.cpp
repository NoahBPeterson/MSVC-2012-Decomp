// Recording the PGO invocation counts on the layout graph.
#include "layout.h"

// @ 0x102130c0 exact
void LayoutRecordInvocationCounts()
{
    tagCALLGRAPHNODE *cg = CGnodes.value;
    if (!cg)
        return;
    do {
        tagINVCOUNTS *iv = cg->counts;
        if (iv->field_4 >= 0 && (iv->field_4 > 0 || iv->field_0 > 0)) {
            tagLOGNODE *n = LogGetComponent(cg);
            tagINVCOUNTS *iv2 = cg->counts;
            *(int *)&n->weight = iv2->field_60;
            *((int *)&n->weight + 1) = iv2->field_64;
            cg->field_bf = 1;
        }
        cg = cg->field_0;
    } while (cg);
}
