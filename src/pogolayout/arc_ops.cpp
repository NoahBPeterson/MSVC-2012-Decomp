// High-level arc operations.
#include "pogolayout.h"

tagPOGOCOMP *__fastcall PogoLayoutGetComponent(tagCALLGRAPHNODE *node);
void __fastcall PogoLayoutAddComponentArc(tagPOGOCOMP *comp, tagPOGOCOMP *other, __int64 amount);
void __fastcall PogoLayoutSubComponentArc(tagPOGOCOMP *comp, tagPOGOCOMP *other, __int64 amount);

// @ 0x10212090 forced frame align on
void __fastcall PogoLayoutAddArc(tagSYMBOL *from, tagSYMBOL *to, __int64 weight)
{
    if (weight == 0 || from == to)
        return;
    tagCALLGRAPHNODE *a = from->node;
    if (a->field_fc_16 || a->profile->field_68 == -1)
        return;
    tagCALLGRAPHNODE *b = to->node;
    if (b->field_fc_16 || b->profile->field_68 == -1)
        return;
    tagPOGOCOMP *ca = PogoLayoutGetComponent(a);
    tagPOGOCOMP *cb = PogoLayoutGetComponent(b);
    if (weight >= 0)
        PogoLayoutAddComponentArc(ca, cb, weight);
    else
        PogoLayoutSubComponentArc(ca, cb, -weight);
}
