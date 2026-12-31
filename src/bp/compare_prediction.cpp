#include "symbol.h"
#include "tuple.h"

struct tagBLOCK {
    char field_0[0x20];
    Tuple *end;
};
extern const unsigned char TupCCInverse[];
int BpCmpHeuristicTemplate(tagBLOCK *, int (*)(Tuple *));
int BpOpcodeHeuristicHelper(Tuple *);
int BpPointerHeuristicHelper(Tuple *);
unsigned char BpGetCondCode(Tuple *);

static __forceinline int PredictComparison(tagBLOCK *block, int (*test)(Tuple *))
{
    int prediction = BpCmpHeuristicTemplate(block, test);
    Tuple *branch = block->end->prev;
    if (prediction != -1) {
        unsigned char condition = branch->condition & 0x1f;
        Tuple *compare = branch->src->next->sym->definition;
        if (BpGetCondCode(compare) == TupCCInverse[condition])
            prediction = prediction != 1;
    }
    return prediction;
}

// @ 0x10082ee0 forced 0,3/1,2; speed off; reg branch eax; reg t181 ecx; reg t182 ecx
int BpOpcodeHeuristic(tagBLOCK *block, tagBLOCK *, tagBLOCK *)
{
    return PredictComparison(block, BpOpcodeHeuristicHelper);
}

// @ 0x10082ff0 forced 0,3/1,2; speed off; reg branch eax; reg t181 ecx; reg t182 ecx
int BpPointerHeuristic(tagBLOCK *block, tagBLOCK *, tagBLOCK *)
{
    return PredictComparison(block, BpPointerHeuristicHelper);
}
