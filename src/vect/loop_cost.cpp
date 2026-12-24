// What one iteration of a loop costs, and all of them.
// build: ltcg
#include "loopinfo.h"

struct tagFUNC;

__declspec(noinline) bool __fastcall VECT_IsMemoryOperation(Tuple *t)
{
    if (t->opcode == 0x512)
        return true;
    if (t->opcode == 0x510 && t->dst->kind == 6)
        return true;
    return false;
}

__declspec(noinline) bool __fastcall VECT_IsAddressInstruction(Tuple *t)
{
    if (VECT_IsMemoryOperation(t))
        return false;
    if (t->field_14)
        return true;
    return false;
}

static __forceinline double IntrinsicCost(int number)
{
    switch (number) {
    case 13: case 14: case 15: case 16: case 17:
    case 0x32f:
        return 2.0;
    case 92: case 93:
    case 0xe6:
        return 12.0;
    default:
        return 50.0;
    }
}

// @ 0x10161e90 open
Tuple *__fastcall sub_10161e90(tagFUNC *, Tuple *loop)
{
    double memory = 0.0;
    double other = 0.0;
    LoopInfo *info = InfoOf(loop);
    for (Tuple *t = info->first; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR && !VECT_IsAddressInstruction(t) && t->opcode != 0x529) {
            if (KindOf(t) == 0x1f) {
                memory += InfoOf(t)->bodyCost;
                other += InfoOf(t)->cost;
            }
            if (KindOf(t) == 0xe)
                other += 50.0;
            if (KindOf(t) == 0x12)
                other += IntrinsicCost(t->intrinNum);
            if (VECT_IsMemoryOperation(t))
                memory += 1.0;
            else {
                other += 1.0;
                if (t->opcode == 0x52e || t->opcode == 0x534)
                    other += 4.0;
            }
        }
    }
    int trips = 10;
    if (KindOf(info->lower) == 7 && KindOf(info->upper) == 7 && KindOf(info->stride) == 7) {
        trips = (int)((info->upper->value - info->lower->value) /
                      info->stride->value);
        if (trips < 0)
            trips = 0;
    }
    double count = trips;
    info->bodyCost = memory * count;
    InfoOf(loop)->cost = other * count;
    return InfoOf(loop)->sibling;
}
