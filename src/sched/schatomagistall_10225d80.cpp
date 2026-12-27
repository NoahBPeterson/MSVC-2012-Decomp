#include "sym.h"
#include "context.h"

struct tagDAGEDGE;
struct tagDAGNODE {
    int field_0;
    int field_4;
    tagDAGEDGE *successors;
    tagDAGEDGE *predecessors;
    tagDAGNODE *field_10;
    unsigned short field_14;
    unsigned short field_16;
    int field_18;
    Tuple *atom;
};

struct tagDAGEDGE {
    tagDAGEDGE *field_0;
    tagDAGEDGE *next;
    tagDAGNODE *node;
    tagDAGNODE *field_c;
};

struct RegisterSymbols {
    char field_0[0x840];
    tagSYM *stackPointer;
    char field_844[0xc4];
    tagSYM *field_908;
    char field_90c[0x60];
    tagSYM *field_96c;
};

int __fastcall SchAtomHasImplicitSPUpdate(Tuple *atom);

// @ 0x10225d80 exact
int __fastcall SchAtomAgiStall(tagDAGEDGE *edge, tagSYM *sym)
{
    Tuple *consumer = edge->field_c->atom;
    Tuple *producer = edge->node->atom;
    switch ((unsigned)consumer->opcode) {
    case 0x66:
    case 0x67:
    case 0x13e:
    case 0x151:
    case 0x1c8:
        if (sym->field_4[4] == 1 && ((1 << sym->field_0.BaseType()) & 0x1e)) {
            if (producer->opcode == 0x114)
                return 0;
            if (sym->field_c == ((RegisterSymbols *)tlsContext.registers)->stackPointer && SchAtomHasImplicitSPUpdate(producer))
                return 0;
            return 3;
        }
        break;
    case 0x153:
        if (sym->field_c == ((RegisterSymbols *)tlsContext.registers)->field_908 && producer->opcode != 0x114)
            return 3;
        // Fall through.
    case 0x12f:
    case 0x130:
    case 0x29c:
        if (sym->field_c == ((RegisterSymbols *)tlsContext.registers)->field_96c && producer->opcode != 0x114)
            return 3;
        break;
    }

    int list = 0;
    Tuple *op = consumer->src;
    for (;;) {
        if (!op) {
            if (list++)
                break;
            op = consumer->dst;
            if (!op)
                break;
        }
        if (op->kind == 6 || op->kind == 5) {
            if ((op->src && op->src->kind == KIND_REG && (tagSYM *)op->src->field_28 == sym) ||
                (op->dst && (tagSYM *)op->dst->field_28 == sym)) {
                if (producer->opcode == 0x114)
                    return 0;
                if (sym == ((RegisterSymbols *)tlsContext.registers)->stackPointer && SchAtomHasImplicitSPUpdate(producer))
                    return 0;
                return 3;
            }
        }
        op = op->next;
    }
    if (sym == ((RegisterSymbols *)tlsContext.registers)->stackPointer && SchAtomHasImplicitSPUpdate(consumer) &&
        !SchAtomHasImplicitSPUpdate(producer) && producer->opcode != 0x114)
        return 3;
    return 0;
}
