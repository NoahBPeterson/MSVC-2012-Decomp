// build: ltcg /Ob1
#include "tuple.h"

struct tagPPSSAWORKLIST {
    Tuple *items[100];
    int visited;
    int count;
};

Tuple *PpSsaFindDef(Tuple *use, Tuple **def);
Tuple *PpSsaSimpleHigh32BitsZero(Tuple *t);
void PpSsaExtendMov(Tuple *t);

// The work list's own functions (src/ssapeepscommon/worklist.cpp). They are here because the link knows from them which
// registers they leave alone and that they do not keep the list's address.
__declspec(noinline) int PpSsaWLItemIsInList(tagPPSSAWORKLIST *list, Tuple *item)
{
    for (int i = 0; i < list->count; ++i)
        if (list->items[i] == item)
            return 1;
    return 0;
}

__declspec(noinline) int PpSsaWLAddToUnvisitedNoDup(tagPPSSAWORKLIST *list, Tuple *item)
{
    if (!PpSsaWLItemIsInList(list, item)) {
        if (list->count == 100)
            return 0;
        list->items[list->count] = item;
        ++list->count;
    }
    return 1;
}

__declspec(noinline) int PpSsaWLAllVisited(tagPPSSAWORKLIST *list)
{
    return list->visited == list->count;
}

// @ 0x10081a60 forced 0,1,2,5,12,3,4,6,7,8,9,10,11,27,28,29,30,31,32,33,34,15,16,17,20,13,14,26,18,19,21/22,23,24,25; frame align pad; speed off; counts entry=1000 bi@49.0=0:0:0 bi@117.0=0:0:0 fill
int PpSsaHigh32BitsZero(Tuple *t, int extend, int *needsExtension)
{
    if (needsExtension)
        *needsExtension = 0;
    Tuple *operand;
    Tuple *def = PpSsaFindDef(t, &operand);
    if (!def)
        return 0;
    if (def->opcode != 0x529) {
        Tuple *simple = PpSsaSimpleHigh32BitsZero(t);
        if (!simple)
            return 0;
        if (simple->opcode == 0x13b) {
            if (needsExtension)
                *needsExtension = 1;
            if (extend)
                PpSsaExtendMov(simple);
        }
        return 1;
    }

    // Validate every input of the phi graph before changing any of its moves.
    tagPPSSAWORKLIST phis, moves;
    phis.count = 0;
    phis.visited = 0;
    moves.count = 0;
    moves.visited = 0;
    PpSsaWLAddToUnvisitedNoDup(&phis, def);
    while (!PpSsaWLAllVisited(&phis)) {
        Tuple *phi = phis.items[phis.visited++];
        for (Tuple *src = phi->src; src; src = src->next) {
            Tuple *sourceDef = PpSsaFindDef(src, &operand);
            if (!sourceDef)
                return 0;
            if (sourceDef->opcode == 0x529) {
                if (!PpSsaWLAddToUnvisitedNoDup(&phis, sourceDef))
                    return 0;
            } else {
                Tuple *simple = PpSsaSimpleHigh32BitsZero(src);
                if (!simple)
                    return 0;
                if (simple->opcode == 0x13b && !PpSsaWLAddToUnvisitedNoDup(&moves, simple))
                    return 0;
            }
        }
    }
    if (needsExtension)
        *needsExtension = !PpSsaWLAllVisited(&moves);
    if (extend) {
        while (!PpSsaWLAllVisited(&moves)) {
            Tuple *item = moves.items[moves.visited++];
            PpSsaExtendMov(item);
        }
    }
    return 1;
}
