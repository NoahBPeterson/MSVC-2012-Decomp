// build: ltcg /Ob1
#include "tuple.h"

struct tagPPSSAWORKLIST {
    Tuple *items[100];
    int visited;
    int count;
};

Tuple *PpSsaFindDef(Tuple *use, Tuple **def);
Tuple *PpSsaSimpleHigh32BitsZero(Tuple *t);
int PpSsaWLAddToUnvisitedNoDup(tagPPSSAWORKLIST *wl, Tuple *t);
void PpSsaExtendMov(Tuple *t);

// Same helper as ssapeepscommon/worklist.cpp. The original keeps the cursor in edx across this call.
__declspec(noinline) int PpSsaWLAllVisited(tagPPSSAWORKLIST *list)
{
    return list->visited == list->count;
}

// @ 0x10081a60 open 94% frame: the two worklists begin four bytes higher and the first cursor is reloaded after the all-visited test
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
