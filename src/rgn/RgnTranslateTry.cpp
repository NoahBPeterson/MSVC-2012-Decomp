// Translates a try region: collects the catch regions of its handler info.
#include "handlers.h"

char *getmem(unsigned, unsigned);

#pragma pack(1)
struct UnalignedTuplePtr { char pad[0x37]; Tuple *ptr; };
#pragma pack()
struct CatchNode {
    CatchNode *next;
    char field_4[0xc];
    Tuple *tuple;
};
struct TryInfo {
    char field_0[0x10];
    int field_10, field_14, field_18;
    int field_1c;
    CatchNode *catches;
};
// the three words the translation copies sit inside tagREGION::field_34 (0x38..0x43)
struct TryCopy {
    char pad[0x38];
    int field_38, field_3c, field_40;
};

// @ 0x101a3690 open 96% layout: same instructions; original has the catch loop top-tested with the 0x581 skip moved out of line and ebx/esi/edi pushed up front (profile block order)
void __fastcall RgnTranslateTry(tagREGION *region)
{
    if (region->tryKind == 2) {
        TryInfo *info = (TryInfo *)region->start->inlineList;
        int count = 0;
        region->flags &= ~4u;
        for (CatchNode *c = info->catches; c; c = c->next)
            count++;
        region->catches = (tagREGION **)getmem(0, count * 4);
        region->catchCount = count;
        ((TryCopy *)region)->field_38 = info->field_10;
        ((TryCopy *)region)->field_3c = info->field_14;
        ((TryCopy *)region)->field_40 = info->field_18;
        int i = 0;
        CatchNode *n = info->catches;
        while (n) {
            Tuple *t = Tuple::FindNextInstr(((UnalignedTuplePtr *)n->tuple)->ptr);
            if (t->opcode == 0x581)
                t = t->next;
            tagREGION *r = Tuple::GetRegion(t);
            region->catches[i] = r;
            r->tryKind = i;
            n = n->next;
            i++;
        }
    }
}
