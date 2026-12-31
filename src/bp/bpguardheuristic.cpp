// Predicts a branch that guards the use of a pointer; it never decides.
#include "tuple.h"
#include "accessors.h"
CHECKED_READ(opcode)
struct tagBLOCK;
struct tagSYM { char field_0[0x18]; Tuple *def; };
struct tagBLOCK { char field_0[0x20]; Tuple *last; };
extern const __int64 Opcode_dope[];
// Whether an instruction is one of the machine's compares.
static __forceinline bool IsMachineCompare(unsigned opcode)
{
    if (opcode == 0x54d)
        return true;
    if (opcode <= 0x5bb)
        return false;
    return opcode < 0x71d && opcode != 0x627 && opcode != 0x63f && opcode != 0x6ae && opcode != 0x6af;
}
static __forceinline bool HasDope(Tuple *def)
{
    unsigned opcode = def->opcode;
    return opcode && opcode < 0x4f5 && Opcode_dope[opcode] & 0x80000000;
}

// @ 0x100831d0 forced 0,1,9,10,11,13,2/3,4,5,6,7,8,12
int BpGuardHeuristic(tagBLOCK *block, tagBLOCK *a, tagBLOCK *b)
{
    Tuple *t = block->last->prev;
    if (t->kind != 0x11 || (t->field_3c == 0 && !IsMachineCompare(t->opcode)) || t->flags & 8)
        return -1;
    if (HasDope(t->src->next->sym->def))
        return -1;
    return -1;
}
