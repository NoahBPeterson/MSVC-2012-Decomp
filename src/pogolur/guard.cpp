// Profile-guided loop unrolling: guarding and peeling a loop.
// The structures here have more fields than the ones in pogolur.h.
#include "context.h"
class Tuple {
public:
    void *vtable;
    Tuple *next;                                // +4
    char pad_8[0x10 - 8];
    Tuple *branch;                              // +0x10: of a label reference, the branch
    char pad_14[0x18 - 0x14];
    Tuple *prev;                                // +0x18
    char pad_1c[0x30 - 0x1c];
    Tuple *refs;                                // +0x30: of a label, the first reference to it
    char pad_34[4];
    __int64 *value;                             // +0x38
};
struct tagBLOCK {
    char pad_0[0xd0];
    __int64 count;                              // +0xd0
};
struct tagARC {
    void *next;
    Tuple *tuple;                               // +4
};
struct tagLOOPEND {
    char pad_0[0x1c];
    tagARC *field_1c;                           // +0x1c
};
struct tagLOOP {
    char pad_0[0xc];
    tagBLOCK *head;                             // +0xc
    char pad_10[4];
    tagLOOPEND *field_14;                       // +0x14
};
struct tagPROBELABELINFO {
    __int64 value;
};
struct tagPROBEINFO {
    char pad_0[0x16];
    unsigned short flags;                       // +0x16
    char pad_18[0x28 - 0x18];
    __int64 count;                              // +0x28
};
enum POGOBRANCHTYPE { PBT_3 = 3 };

void __fastcall PogoLurUpdateLoopBranch(Tuple *tuple);
void __fastcall PogoPlaceLoopScaleProbes(tagLOOP *loop);
void __fastcall PogoPlaceScaleProbes(Tuple *, Tuple *);
tagPROBELABELINFO *__fastcall PogoSetLabelInfo(Tuple *t, __int64 value);
tagPROBEINFO *__fastcall PogoSetBranchInfo(Tuple *t, POGOBRANCHTYPE type, unsigned int extra);

// @ 0x10213500 forced shrinkwrap off; reg t164 edx; reg t92 ecx; reg t95 ecx; reg t135 eax
void __fastcall PogoLurGuardAndPeel(tagLOOP *loop, int count, Tuple *label)
{
    if (count) {
        tlsContext.tls_108a0 = count;
        tlsContext.tls_1089c = loop->field_14->field_1c->tuple->value;
        PogoPlaceLoopScaleProbes(loop);
        return;
    }
    if (!label) {
        *tlsContext.tls_1089c -= (__int64)tlsContext.tls_108a0 * 100000000;
        PogoPlaceLoopScaleProbes(loop);
    } else {
        tagPROBELABELINFO *info = PogoSetLabelInfo(label, *tlsContext.tls_1089c / 100000000 / tlsContext.tls_108a0 * 100000000);
        *tlsContext.tls_1089c -= tlsContext.tls_108a0 * info->value;
        Tuple *branch = label->refs->branch;
        tagPROBEINFO *probe = PogoSetBranchInfo(branch, PBT_3, 0);
        probe->count = loop->head->count;
        probe->flags |= 0x10;
        PogoLurUpdateLoopBranch(label);
        PogoPlaceScaleProbes(label->prev, branch->next);
    }
    PogoLurUpdateLoopBranch(loop->field_14->field_1c->tuple);
}
