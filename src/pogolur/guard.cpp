// Profile-guided loop unrolling: guarding and peeling a loop.
// The structures here have more fields than the ones in pogolur.h.
#include "block.h"
#include "context.h"
#include "loop.h"
#include "tuple.h"
struct tagARC {
    void *next;
    Tuple *tuple;                               // +4
};
struct tagLOOPEND {
    char pad_0[0x1c];
    tagARC *field_1c;                           // +0x1c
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

// @ 0x10213500 forced shrinkwrap off; reg t172 edx; reg t95 ecx; reg t134 ecx; reg t137 eax
void __fastcall PogoLurGuardAndPeel(tagLOOP *loop, int count, Tuple *label)
{
    if (count) {
        tlsContext.tls_108a0 = count;
        tlsContext.tls_1089c = (__int64 *)((tagLOOPEND *)loop->field_14)->field_1c->tuple->displacement;
        PogoPlaceLoopScaleProbes(loop);
        return;
    }
    if (!label) {
        *tlsContext.tls_1089c -= (__int64)tlsContext.tls_108a0 * 100000000;
        PogoPlaceLoopScaleProbes(loop);
    } else {
        tagPROBELABELINFO *info = PogoSetLabelInfo(label, *tlsContext.tls_1089c / 100000000 / tlsContext.tls_108a0 * 100000000);
        *tlsContext.tls_1089c -= tlsContext.tls_108a0 * info->value;
        Tuple *branch = (Tuple *)(unsigned long)label->refs->type;
        tagPROBEINFO *probe = PogoSetBranchInfo(branch, PBT_3, 0);
        probe->count = loop->field_c->count;
        probe->flags |= 0x10;
        PogoLurUpdateLoopBranch(label);
        PogoPlaceScaleProbes(label->prev, branch->next);
    }
    PogoLurUpdateLoopBranch(((tagLOOPEND *)loop->field_14)->field_1c->tuple);
}
