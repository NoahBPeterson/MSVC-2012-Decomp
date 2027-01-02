#include "search_types.h"
#include "context.h"

static unsigned IsMemRef(const Tuple *t)
{
    return (1u << t->kind) & 0x60;
}

// @ 0x1019b780 forced 0,4,5,9,6,8,1,3,10,12,11,7,2
void Tuple::AttachInstrMemRefRegs(Tuple *instr)
{
    int found = 0;
    for (Tuple *p = instr->dst; p; p = p->next) {
        if (IsMemRef(p)) {
            p->operandFlags &= ~0x8000;
            found = 1;
        }
    }
    for (Tuple *p = instr->src; p; p = p->next) {
        if (IsMemRef(p)) {
            p->operandFlags &= ~0x8000;
            found = 1;
        }
    }
    if (found)
        AppendSrcInstrMemRefRegs(instr);
}

// @ 0x100994b0 forced 0,1,2,3,6,7,13,8,9,12~,10,11,4,5; frame align pad
void Tuple::RemoveVolatilePASes(Tuple *instr, int sources)
{
    if (!((int &)tlsContext.aliasSym))
        return;
    Tuple *next;
    if (sources) {
        for (Tuple *p = instr->src; p; p = next) {
            next = p->next;
            if (p->kind == 11 && (p->operandFlags & 0x100))
                RemoveSrc(instr, p);
        }
    } else {
        for (Tuple *p = instr->dst; p; p = next) {
            next = p->next;
            if (p->kind == 11 && (p->operandFlags & 0x100))
                RemoveDst(instr, p);
        }
    }
}
