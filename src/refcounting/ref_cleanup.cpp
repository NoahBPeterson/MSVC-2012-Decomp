// build: ltcg
#include "ref_analysis.h"

class RefCounting {
    static void RemoveEHFromRefInstr(tagFUNC *, Tuple *);
public:
    static void SummarizeAndCleanupRefInstr(Tuple *);
    Tuple *RemoveRefInstr(tagFUNC *, Tuple *);
};
class RefCountingOpt : public RefCounting {
    Tuple *ChangeRefToAssign(tagFUNC *, Tuple *);
};
void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);

// The linked caller need not preserve this across the SSA updates.
__declspec(noinline) Tuple *RefCounting::RemoveRefInstr(tagFUNC *func, Tuple *instr)
{
    RemoveEHFromRefInstr(func, instr);
    Tuple *next = instr->next;
    Tuple::Remove(instr, 0);
    return next;
}

// Unlink preserves ECX for the call to Free.
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}

// @ 0x1008d680 exact
Tuple *RefCountingOpt::ChangeRefToAssign(tagFUNC *func, Tuple *instr)
{
    SsaRemoveAllUses(instr);
    Tuple *dst = instr->dst;
    Tuple *src = instr->src;
    Tuple::UnlinkDst(instr, dst);
    Tuple::UnlinkSrc(instr, src);
    Tuple *assign = Tuple::MakeUnary(0x510, instr->type, dst, src, Tuple::InsertBefore, instr);
    dst->prev = assign;
    assign->field_2c = instr->field_2c;
    SsaAddAllUses(assign);
    assign->rangeNumber = instr->rangeNumber;
    RemoveRefInstr(func, instr);
    return assign;
}

// @ 0x10103d70 forced 0,1,2,6,7,9,10,11,13,3,5,12,14,8,4
void RefCounting::SummarizeAndCleanupRefInstr(Tuple *instr)
{
    Tuple *after = instr;
    Tuple *next;
    for (Tuple *t = instr->inlineList; t; t = next) {
        next = t->next;
        if (t->kind == KIND_BLOCK) {
            if (t == instr->inlineList)
                instr->inlineList = next;
            Tuple::Unlink(t);
            Tuple::Free(t);
        } else {
            t->flags |= 2;
            if (t->opcode == 0x54e || t->opcode == 0x54d)
                after = Tuple::MakeBranch(0x54d, 0, t->src->sym->target, 0, 0, Tuple::InsertAfter, after);
        }
    }
    if (instr->opcode == 0x521 || instr->opcode == 0x522) {
        Tuple::AppendDstSymSet(instr, 1);
        Tuple::AppendSrcSymSet(instr, 1);
    }
}
