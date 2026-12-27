#include "tuple.h"
#include "context.h"
int FactCmpUseCount(Tuple *, Tuple *);
template<class T> T *MscMergeSort(T *, int (*)(T *, T *), T **);

// @ 0x1016ed30 forced 0,1,2,3,4,5,6,11,7,8,9,12,13,14,15,16,17,10; frame align pad; speed off; conv ??$MscMergeSort@VTuple@@@@YIPAVTuple@@PAV0@P6IH00@ZPAPAV0@@Z dead=2; counts entry=26987 fill L2=26987/58812 L3=58406/406 L4=46565/12247 L10#2=12800/4036 L11=3025/1011 L13#1=2484/541 L13#2=541/0 L13#3=0/0 L10#1=99/1
void FactVarSort(Tuple *expr, unsigned long opcode, unsigned long wrapper)
{
    for (Tuple *src = expr->src; src; src = src->next) {
        Tuple *operand = src->opcode == wrapper ? src->src : src;
        if (operand->opcode == opcode)
            FactVarSort(operand, 0x4f6, wrapper);
    }
    tlsContext.tls_dc44 = wrapper;
    tlsContext.tls_dc40 = opcode;
    unsigned long op = expr->opcode;
    if (op != 0x52e && op != 0x52c) {
        if (op <= 0x530)
            return;
        if (op > 0x533 && (op <= 0x53e || op > 0x540))
            return;
    }
    expr->src = MscMergeSort(expr->src, FactCmpUseCount, (Tuple **)0);
}
