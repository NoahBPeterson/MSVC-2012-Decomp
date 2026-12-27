// Label and tuple-motion helpers in lowerw.obj.
#include "tuple.h"
#include "context.h"

void __fastcall WvmMoveTuple(Tuple *t);

// The object t->field_2c points at is a label/loop descriptor. The original reads its
// unaligned fields directly, so the descriptor is packed.
#pragma pack(push, 1)
struct LoLabelInfo {
    char pad0[0x35];
    unsigned char kind_35;
    char pad36[0x3f - 0x36];
    int field_3f;
    char pad43[0x47 - 0x43];
    unsigned char flags_47;
};
#pragma pack(pop)

// @ 0x100eb280 exact
void __fastcall WvmLoLabel(Tuple *t)
{
    LoLabelInfo *info = (LoLabelInfo *)t->field_2c;
    if (!(info->flags_47 & 1)) {
        WvmMoveTuple(t);
        return;
    }
    if (info->kind_35 == 0x56 && !info->field_3f)
        return;
    WvmMoveTuple(t);
}

// @ 0x100ebe30 exact
void __fastcall WvmMoveTuple(Tuple *t)
{
    Tuple::Unlink(t);
    Tuple::InsertBefore(tlsContext.insertPlace, t);
}

// @ 0x101b1680 exact
void __fastcall WvmLoMoveOpcode(tagFUNC *func, Tuple *t)
{
    (void)func;
    Tuple::Unlink(t);
    Tuple::InsertBefore(tlsContext.insertPlace, t);
}
