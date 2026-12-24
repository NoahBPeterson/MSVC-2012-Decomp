#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;
};
struct tagPPSSAWORKLIST {
    Tuple *items[100];
    int visited;
    int count;
};

int PpSsaWLAddToUnvisitedNoDup(tagPPSSAWORKLIST *, Tuple *);
int PpSsaWLAllVisited(tagPPSSAWORKLIST *);
Tuple *PpSsaFindDef(Tuple *, Tuple **);

static __forceinline __int64 Immediate(Tuple *t)
{
    return (__int64)(((unsigned __int64)(unsigned)t->field_2c << 32) | (unsigned)t->field_28);
}

// @ 0x1007e8e0 open 89% frame: the accumulated constant and the definition pointer occupy different stack slots
int PpSsaIsIntConst(Tuple *t, __int64 *value)
{
    unsigned char kind = t->kind;
    if (kind == 7) {
        if (value)
            *value = Immediate(t);
        return 1;
    }
    if (kind != KIND_REG || !t->reg || t->reg->kind != 1)
        return 0;

    Tuple *def = t->ud_link;
    Tuple *producer = def && (def->field_14 & 3) == 2 ? def->ud_link : 0;
    if (!producer)
        return 0;
    if (producer->opcode == 0x13b) {
        t = producer->src;
        if (t->kind != 7)
            return 0;
        if (value)
            *value = Immediate(t);
        return 1;
    }
    if (producer->opcode == 0x2b5 && !Tuple::CmpLeafs(producer->src, producer->src->next)) {
        if (value)
            *value = 0;
        return 1;
    }
    if (producer->opcode != 0x529)
        return 0;

    // Traverse each phi once. Every non-phi input must give the same 64-bit value.
    tagPPSSAWORKLIST wl;
    wl.count = 0;
    wl.visited = 0;
    PpSsaWLAddToUnvisitedNoDup(&wl, producer);
    int found = 0;
    __int64 common = 0;
    while (!PpSsaWLAllVisited(&wl)) {
        Tuple *phi = wl.items[wl.visited++];
        for (Tuple *operand = phi->src; operand; operand = operand->next) {
            Tuple *input = PpSsaFindDef(operand, &def);
            if (!input)
                return 0;
            if (input->opcode == 0x529) {
                if (!PpSsaWLAddToUnvisitedNoDup(&wl, input))
                    return 0;
            } else if (input->opcode == 0x2b5 && !Tuple::CmpLeafs(input->src, input->src->next)) {
                if (!found) {
                    common = 0;
                    found = 1;
                }
                if (common != 0)
                    return 0;
            } else {
                if (input->opcode != 0x13b || input->src->kind != 7)
                    return 0;
                if (!found) {
                    common = Immediate(input->src);
                    found = 1;
                }
                if (common != Immediate(input->src))
                    return 0;
            }
        }
    }
    if (!found)
        return 0;
    if (value)
        *value = common;
    return 1;
}
