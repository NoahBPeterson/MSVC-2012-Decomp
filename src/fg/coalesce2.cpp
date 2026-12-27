// The label fields are packed. The kind comparisons use signed bytes.
#include "tuple.h"
#include "context.h"

#pragma pack(push, 1)
struct LabelInfo {
    char pad_0[0x35];
    signed char kind;
    char pad_36[0x11];
    unsigned short flags;
};
#pragma pack(pop)

// @ 0x100b2e60 forced 0,3,4,8,9,10,11,13,14,12,2,5,1,6,7; speed off; counts entry=10000 fill
int __fastcall FgCantCoalesceLabel(Tuple *t)
{
    LabelInfo *label = (LabelInfo *)t->field_2c;
    // Retain the mask as a value for the profile test on the zero edge.
    unsigned pinned = label->flags & 1;
    if (pinned)
        return 1;
    if (tlsContext.profileMode != (int)pinned && t->field_38)
        return 1;
    signed char kind = label->kind;
    if (kind == 0 || (kind > 4 && (kind == 12 || kind <= 7 || kind == 0x5a)))
        return tlsContext.keepOneSpecialLabel;
    return 0;
}
