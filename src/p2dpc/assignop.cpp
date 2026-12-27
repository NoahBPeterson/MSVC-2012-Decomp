#include "fleet/p2dpc_s016.h"


// @ 0x1022d3e0 forced frame align pad
int DPCCodeEmitter::GenAssignmentOperator(Tuple *t)
{
    text.Append("=");
    int r = GenDstOprReinterpreter(t);
    if (r)
        text.Append("(");
    return r;
}
