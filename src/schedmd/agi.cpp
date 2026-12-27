// Address-generation interlocks: which instruction's result an address register waits for.
#include "tuple.h"      // Tuple
#include "sym.h"        // tagSYM
#include "symtab.h"     // tagGLOBALSTATE
#include "context.h"

// The dependence-graph structures, with the field offsets used by 17.00.61030 (dag.cpp has the same shapes).
struct tagDAGNODE;

struct tagDAGEDGE {
    int field_0;
    tagDAGEDGE *next;               // 4
    tagDAGNODE *node;               // 8: the producer
    tagDAGNODE *field_c;            // 0xc: the consumer
};

struct tagDAGNODE {
    char field_0[0x1c];
    Tuple *atom;                    // 0x1c
};

int __fastcall SchAtomAgiStall(tagDAGEDGE *edge, tagSYM *sym);
Tuple *__fastcall SchmdFindIndir(Tuple *t, tagSYM *sym);

// The opcodes at which the flags register is the stalling operand.
static __forceinline int IsFlagsOpcode(int opcode)
{
    return opcode == 0x1fd || opcode == 0x1d4 || opcode == 0x81 || opcode == 0x80;
}

static __forceinline int CheckIndirSym(Tuple *op, tagSYM *sym)
{
    if (op->dst && (tagSYM *)op->dst->field_28 == sym)
        return 1;
    if (op->src && op->src->kind == KIND_REG && (tagSYM *)op->src->field_28 == sym)
        return 1;
    return 0;
}

// The AGI stall of an edge on the symbol `sym`: 1 when the consumer addresses memory through it, else for the one
// register symbol with the flags opcodes. The generic stall model has the atom-level answer.
// @ 0x100e46d0 forced 0,2,6,7,3,4,5,11,14,15,12,13,19,30,31,16,8,9,10,28,29,17,18,20,21,22,23,24,25,26,27,1
int __fastcall SchmdAgiStall(tagDAGEDGE *edge, tagSYM *sym)
{
    if (((tagGLOBALSTATE *)tlsContext.module)->flags_398 & 0x40)
        return SchAtomAgiStall(edge, sym);
    Tuple *consumer = edge->field_c->atom;
    Tuple *op;
    for (op = consumer->src; op; op = op->next) {
        if (op->kind == 6 || op->kind == 5)
            return CheckIndirSym(op, sym);
    }
    for (op = consumer->dst; op; op = op->next) {
        if (op->kind == 6)
            return CheckIndirSym(op, sym);
    }
    Tuple *producer = edge->node->atom;
    __assume(producer != 0);
    if ((unsigned char *)sym == ((unsigned char *&)tlsContext.registers) + 0x1f4) {
        if (!IsFlagsOpcode(producer->opcode) && IsFlagsOpcode(consumer->opcode))
            return 1;
    }
    return 0;
}

// The instruction `a` writes a register that the memory operand of `b` addresses through: the instruction
// SchmdFindIndir finds as the memory access `b` is paired with, when `b` reads nothing else that interferes. The
// register symbol goes to *out.
// @ 0x100e7070 forced 0,1,2,3,4,7,8,21,22,9,10,11,12,13,14,16,17,18,20,15~,19~,5,6
Tuple *__fastcall SchmdFindAGI(Tuple *a, Tuple *b, tagSYM **out)
{
    Tuple *d = a->dst;
    *out = 0;
    for (; d; d = d->next) {
        if (d->kind == 6)
            return 0;
        if (d->kind == KIND_REG) {
            if (((tagSYM *)d->field_28)->field_c == (tagSYM *)(((unsigned char *&)tlsContext.registers) + 0x89e4))
                continue;
            *out = (tagSYM *)d->field_28;
            break;
        }
    }
    if (!*out)
        return 0;
    Tuple *access = SchmdFindIndir(b, *out);
    if (!access)
        return 0;
    Tuple *s = b->src;
    if (s) {
        tagSYM *flags = (tagSYM *)(((unsigned char *&)tlsContext.registers) + 0x89e4);
        for (; s; s = s->next) {
            if (s->kind == KIND_REG && ((tagSYM *)s->field_28)->field_c == flags)
                return 0;
        }
    }
    // Re-read the source here so the earlier null test uses the loop cursor.
    Tuple *first = b->src;
    if (first->kind == KIND_REG && ((tagSYM *)first->field_28)->field_c == *out)
        return 0;
    Tuple *second = first->next;
    if (second->kind == KIND_REG && ((tagSYM *)second->field_28)->field_c == *out) {
        if (second != access->src && second != access->dst)
            return 0;
    }
    return access;
}
