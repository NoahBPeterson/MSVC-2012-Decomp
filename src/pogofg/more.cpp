// More profile-guided flow-graph passes (pogofg.obj).
#include "fleet/pogofg_s048.h"

// @ 0x1020e950 exact
// other: small tuple-kind loop; source outline only.
void __fastcall PogoFgSetSegmentLoc(tagFUNC *func)
{
    int seg = 0;
    Tuple *t = ((tagBLOCK *)func->graph->first)->first;
    for (; t; t = t->next) {
        unsigned char kind = t->kind;
        if (kind == 0x11 || kind == 0x1a)
            *(unsigned char *)&t->field_24 = (unsigned char)seg;
        else if (kind == 0x16 && t->opcode == 0x59f)
            ++seg;
    }
}



void __fastcall PogoFgInitFlowGraph(tagFUNC *func, int flag);
void __fastcall PogoFgScaleCountsPropagation(tagFUNC *func);
void __fastcall PogoFgPrepFinalFG(tagFUNC *func);
tagBLOCK *__fastcall PogoFgGetScaleRegion(tagFUNC *func, tagBLOCK *block, Tuple *tuple, int flag);
int __fastcall PogoFgRemoveSimulatedSEHFlow(tagFUNC *func);
void __fastcall PogoFgScaleCountsProbability(tagFUNC *func);
void __fastcall PogoFgInitIgnoredArcs(tagFUNC *func);
void __fastcall PogoFgQSortBuckets(tagPOGOCOUNTBUCKET *buckets, int low, int high);
// @ 0x1020e0a0 exact
void __fastcall PogoFgRemoveRedundantExceptProbes(tagFUNC *func)
{
    tagBLOCK *b = func->graph->first;
    while (b) {
        int found = 0;
        Tuple *t = (Tuple *)b->first->next;
        Tuple *last = (Tuple *)b->last;
        while (t != last) {
            Tuple *next = t->next;
            if (t->kind == 0xe) {
                PogoCounts *counts = (PogoCounts *)t->field_28;
                if (counts && (counts->flags49 & 1))
                    found = 1;
            }
            if (t->kind == 0x14 && t->opcode == 0x58f && ((int *)t->field_28)[1] == 4 && found)
                Tuple::Unlink(t);
            t = next;
        }
        b = b->next;
    }
}
