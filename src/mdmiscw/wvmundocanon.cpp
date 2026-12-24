// Back from the operators of the global optimizer to those of the MSIL back end.
#include "fleet/mdmiscw_wvm.h"

unsigned long MapOpcode(unsigned long opcode);
void AddrTryToBuildAddr(Tuple *t);

#include "accessors.h"
CHECKED_READ(line)
struct LineState {
    char field_0[0xdcb0];
    unsigned line;                                   // +0xdcb0
    char field_dcb4[0xdcbc - 0xdcb4];
    unsigned lineInFunction;                         // +0xdcbc
};
extern __declspec(thread) LineState tls_0;

// @ 0x101f8f30 open 94% regalloc: the original keeps 0 in edi over the second loop (set again after def used edi) and in eax for the test of def->line; here c2 makes no value of the constant at all and compares with an immediate, so reg/recalc/unspill have nothing to act on. Tried: a zero variable in and outside the loop, shared with Remove's second argument, all copy propagation off, speed, counts, ltcg, Remove's argument dropped (that one is right: conv dead=1)
void WvmUndoCanonAssigns(tagFUNC *func)
{
    for (Tuple *t = func->graph->lastBlock->last; t; t = t->prev) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        Tuple *dst = t->dst;
        if (!dst || !IsSymOrReg(dst) || !IsInteger(dst->type) || ((unsigned short)dst->type.bits & 0xfff) != 8)
            continue;
        unsigned short line = t->line;
        tls_0.lineInFunction = line;
        if (Read_line(t))
            tls_0.line = Read_line(t) + func->firstLine;
        AddrTryToBuildAddr(t);
    }

    Tuple *next;
    for (Tuple *t = func->graph->firstBlock->first; t; t = next) {
        next = t->next;
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        switch (t->opcode) {
        case 0x29e: t->opcode = MapOpcode(OP_SUB); break;
        case 0x288: t->opcode = MapOpcode(0x530); break;
        case 0x13b: t->opcode = MapOpcode(OP_CAST); break;
        case 3: t->opcode = MapOpcode(OP_ADD); break;
        case OP_LEA: break;
        default:
            if (t->opcode != 0 && (unsigned)t->opcode < 0x4f5)
                assert(g_1003b308, 0x127d);
        }
        if (t->opcode != OP_CAST)
            continue;
        Tuple *dst = t->dst;
        if (dst->kind != KIND_SYM)
            continue;
        Tuple *src = t->src;
        if (IsSymOrReg(src) && DefOf(src->sym)) {
            Tuple *def = DefOf(src->sym);
            if (def->next == t && def->kind != 0x12 && def->dst->sym == src->sym) {
                Tuple::ReplaceDstMemOpt(def, def->dst, dst);
                def->dst->type = def->type;
                if (def->line == 0)
                    def->line = t->line;
                Tuple::Remove(t);
            }
        }
    }
}
