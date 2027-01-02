// build: ltcg /Ob1
#include "pogolayout.h"

// LTCG sees that both unlink calls preserve the arc argument in ecx.
void PogoLayoutUnlinkArcFromComp(tagCOMPARC *arc, CARC_ENUM which)
{
    tagPOGOCOMP *first = arc->comp[0], *second = arc->comp[1];
    tagCOMPARC *next = arc->next[which], *prev = arc->prev[which];
    arc->next[which] = arc->prev[which] = 0;
    if (prev) {
        if (prev->comp[0] == first || prev->comp[0] == second)
            prev->next[0] = next;
        else
            prev->next[1] = next;
    } else {
        arc->comp[which]->arcs = next;
    }
    if (next) {
        if (next->comp[0] == first || next->comp[0] == second)
            next->prev[0] = prev;
        else
            next->prev[1] = prev;
    }
}

void PogoLayoutUnlinkArc(tagCOMPARC *arc)
{
    PogoLayoutUnlinkArcFromComp(arc, CARC_FIRST);
    PogoLayoutUnlinkArcFromComp(arc, CARC_SECOND);
}

// @ 0x10218b90 exact
void __fastcall PogoPrepDeleteLayoutArcs(tagCALLGRAPHNODE *node)
{
    tagPOGOCOMP *comp = node->profile->comp;
    if (!comp)
        return;
    tagCOMPARC *arc = comp->arcs;
    while (arc) {
        tagCOMPARC *next = arc->next[CARC_SECOND];
        PogoLayoutUnlinkArc(arc);
        PogoLayoutFreeArc(arc);
        arc = next;
    }
}
