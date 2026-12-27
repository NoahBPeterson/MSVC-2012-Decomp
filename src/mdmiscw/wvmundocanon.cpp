// build: /Zc:wchar_t-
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

// The type is read before the operand: a value parameter, and an assertion.
static __forceinline void SetType(Tuple *t, TupleType type) { __assume(t != 0); t->type = type; }
// @ 0x101f8f30 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,40,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,41; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg s576 ecx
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
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x127d);
        }
        if (t->opcode != OP_CAST)
            continue;
        Tuple *dst = t->dst;
        if (dst->kind != KIND_SYM)
            continue;
        Tuple *src = t->src;
        // The first read is plain: an asserted one would leave no zero in a register for the comparison.
        if (IsSymOrReg(src) && src->sym->field_18) {
            Tuple *def = DefOf(src->sym);
            if (def->next == t && def->kind != 0x12 && def->dst->sym == src->sym) {
                Tuple::ReplaceDstMemOpt(def, def->dst, dst);
                SetType(def->dst, def->type);
                if (def->line == 0)
                    def->line = t->line;
                Tuple::Remove(t);
            }
        }
    }
}
