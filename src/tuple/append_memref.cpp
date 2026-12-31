#include "tuple.h"

static __forceinline void AppendOnce(Tuple *instr, Tuple *src)
{
    Tuple *p = instr->src;
    if (!p) {
        instr->src = src;
        return;
    }
    Tuple *last;
    do {
        if (p == src)
            return;
        last = p;
        p = p->next;
    } while (p);
    if (last)
        last->next = src;
}

// @ 0x10141aa0 forced 0,1,2,3,4,6,7,8,9,10,13,15,14,5/11,12
void Tuple::AppendSrcMemRefRegs(Tuple *instr, Tuple *mem)
{
    Tuple *src = mem->src;
    // The leaf mask reloads kind after the immediate check.
    if (src && ((volatile Tuple *)src)->kind != 7) {
        src->operandFlags &= ~0x40;
        unsigned leaf = (1u << src->kind) & 0xffe;
        __assume(leaf <= 0xffe);
        if (leaf)
            src = UseLeaf(src);
        AppendOnce(instr, src);
        unsigned nested = (1u << src->kind) & 0x60;
        __assume(nested <= 0x60);
        if (nested && !(src->operandFlags & 0x8000))
            AppendSrcMemRefRegs(instr, src);
    }
    Tuple *dst = mem->dst;
    if (dst) {
        dst->operandFlags &= ~0x40;
        AppendMemRefReg(instr, dst);
    }
}
