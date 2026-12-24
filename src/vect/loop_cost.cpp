// What one iteration of a loop costs, and all of them.
// build: ltcg
#include "loopinfo.h"

struct tagFUNC;
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// The bounds are read again at each use.
static __forceinline unsigned char BoundKind(Tuple *t)
{
    unsigned char kind = t->kind;
    _ReadWriteBarrier();
    return kind;
}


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

// @ 0x10161e90 forced 0,1,2,3,4,5,7,9,21,23,24,27,28,29,30,31,32,33,35,22,26,25,8,6,10,11,12,13,14,15,16,19,20,18,17,34; frame align on
Tuple *__fastcall sub_10161e90(tagFUNC *, Tuple *loop)
{
    double memory = 0.0;
    double other = 0.0;
    LoopInfo *info = InfoOf(loop);
    for (Tuple *t = info->first; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR && !VECT_IsAddressInstruction(t) && t->opcode != 0x529) {
            unsigned char kind = t->kind;
            if (kind == 0x1f) {
                memory += InfoOf(t)->bodyCost;
                other += InfoOf(t)->cost;
            }
            if (kind == 0xe)
                other += 50.0;
            if (kind == 0x12)
                switch (t->intrinNum) {
                case 13: case 14: case 15: case 16: case 17:
                case 0x32f:
                    other += 2.0;
                    break;
                case 92: case 93:
                case 0xe6:
                    other += 12.0;
                    break;
                default:
                    other += 50.0;
                    break;
                }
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
    if (BoundKind(info->lower) == 7 && BoundKind(info->upper) == 7 && BoundKind(info->stride) == 7) {
        trips = (int)((ValueOf(UpperOf(info)) - ValueOf(LowerOf(info))) / ValueOf(StrideOf(info)));
        if (trips < 0)
            trips = 0;
    }
    volatile double stored = trips;    // the original keeps it in memory
    double count = stored;
    info->bodyCost = memory * count;
    InfoOf(loop)->cost = other * count;
    return InfoOf(loop)->sibling;
}
