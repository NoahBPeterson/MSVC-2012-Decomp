// Marking the use count of the source of a tree of tuples.
#include "tuple.h"
#include "context.h"

extern const unsigned long RegAttrib[];            // ?RegAttrib@@3QBKB

struct SrcInfo {
    char pad_0[8];
    unsigned char byte8;                           // +8
    char pad_9[0x20 - 9];
    int reg;                                       // +0x20, an index into RegAttrib
};

struct tagVALTABLEENTRY {
    int field_0;
    int count;                                     // +4
    char pad_8[4];
};

struct tagTUPLIST;

static __forceinline int RegMaskOf(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int MemMaskOf(unsigned char kind)
{
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x101a7fd0 forced 0,2,3,4,5,6,7,8,1; cse L7#1 off; cse L3#1 off; cse L3#2 off
void __fastcall LgoMarkTreeRecurseSrc(Tuple *a, Tuple *b, tagTUPLIST **list)
{
    unsigned char kind = b->kind;
    if (!RegMaskOf(kind) && !MemMaskOf(kind))
        return;
    if (kind == 1) {
        SrcInfo *info = (SrcInfo *)b->reg;
        if (info && info->byte8 == kind && (RegAttrib[info->reg] & 4))
            return;
    }
    unsigned idx = (unsigned)b->field_14 >> 2;
    if (idx) {
        CContext *state = &tlsContext;
        __assume(state != 0);
        tagVALTABLEENTRY *entries = state->tls_ed0c; // a local of its own: it decides base and index of the address
        --entries[idx].count;
    }
}
