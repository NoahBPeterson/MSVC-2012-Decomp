// build: ltcg /Ob1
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

Tuple *PpSsaFindDef(Tuple *, Tuple **);

// The work list's own functions (src/ssapeepscommon/worklist.cpp). They are here because the link knows from them which
// registers they leave alone and that they do not keep the list's address.
__declspec(noinline) int PpSsaWLItemIsInList(tagPPSSAWORKLIST *list, Tuple *item)
{
    for (int i = 0; i < list->count; ++i)
        if (list->items[i] == item)
            return 1;
    return 0;
}

__declspec(noinline) int PpSsaWLAddToUnvisitedNoDup(tagPPSSAWORKLIST *list, Tuple *item)
{
    if (!PpSsaWLItemIsInList(list, item)) {
        if (list->count == 100)
            return 0;
        list->items[list->count] = item;
        ++list->count;
    }
    return 1;
}

__declspec(noinline) int PpSsaWLAllVisited(tagPPSSAWORKLIST *list)
{
    return list->visited == list->count;
}

static __forceinline __int64 Immediate(Tuple *t)
{
    return *(__int64 *)&t->field_28;
}

static __forceinline unsigned char LinkKind(Tuple *t)
{
    unsigned kind = t->field_14 & 3;
    __assume(t != 0);
    return kind;
}

// @ 0x1007e8e0 forced 0,17,1,2,3,4,7,8,9,14,15,11,12,13,18,20,5,16~,6,19,30,31,21,22,23,24,25,26,32,36,43,44,53,46,47,48,33,34,40,41,42,37,38,39,49,54,51,52,45,27,28,29,35,50,10; counts entry=1000000 bi@81.0=0:0:0 bi@85.0=0:0:0 fill; frame align pad; speed off; reg _constant$1 ecx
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
    Tuple *producer = def && LinkKind(def) == 2 ? def->ud_link : 0;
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
    __int64 common;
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
                Tuple *constant = input->src;
                if (!found) {
                    common = Immediate(constant);
                    found = 1;
                }
                if (Immediate(constant) != common)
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
