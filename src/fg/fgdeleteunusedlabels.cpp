// build: ltcg /O2
// Deletes the labels nobody refers to, and the jump-to-next tuples in front of them.
#include "arc.h"
#include "func.h"
#include "block.h"
#include "tuple.h"
#include "context.h"
#pragma pack(push, 1)
struct LabelSym {
    char field_0[0x37];
    Tuple *target;
    char field_3b[4];
    int refs;
    char field_43[4];
    unsigned short flags;
};
#pragma pack(pop)
struct LabelRef {
    int field_0;
    int field_4;
    char field_8[8];
    Tuple *jump;
};
struct ProbeMarker {
    int field_0;
    int code;
};
// The real 0x100b8a80 (tuple.obj), here so that whole-program code generation sees it keep ecx.
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}
// @ 0x10108be0 forced 0,1,21,22,2,3,4,5,8,18,19,20,6,7/9,10,11,12,13,14,15,16,17; frame align pad; reg t319 esi
void __fastcall FgDeleteUnusedLabels(tagFUNC *func)
{
    Tuple *end = func->graph->last->last;
    Tuple *next;
    for (Tuple *t = func->graph->first->marker->next; t != end; t = next) {
        next = t->next;
        if (t->kind != 0x1a)
            continue;
        LabelRef *ref = (LabelRef *)t->src;
        Tuple *jump;
        if (ref && (jump = ref->jump) != 0 && !ref->field_4 && jump == t->prev && jump->opcode == 0x547) {
            Tuple::Unlink(jump);
            Tuple::Free(jump);
        }
        if (tlsContext.profileMode == 2 && tlsContext.tls_10748) {
            Tuple *prev = Tuple::FindPrevInstr(t);
            if (prev && prev->kind == 0x14 && prev->opcode == 0x58f && ((ProbeMarker *)prev->reg)->code == 0xf)
                continue;
            Tuple *after = Tuple::FindNextInstr(t);
            if (after && after->kind == 0x14 && after->opcode == 0x58f && ((ProbeMarker *)after->reg)->code == 0x10)
                continue;
        }
        LabelSym *label = (LabelSym *)t->field_2c;
        if (!label->refs && !(label->flags & 1))
            Tuple::RemoveLabel(t);
    }
}
