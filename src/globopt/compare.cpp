// build: ltcg
// Finding the compare that a block leads to.
#include "fesymbol.h"
#include "block.h"
#include "tuple.h"
#include "accessors.h"

enum { KIND_BRANCH = 0x11 };                            // Tuple::kind
enum { TUPLE_FLAG_8 = 8 };                              // Tuple::flags
enum { OP_JUMP_IF = 0x54d };                            // Tuple::opcode

CHECKED_READ(kind)
CHECKED_READ(condSetter)
CHECKED_READ(opcode_u32)
static __forceinline bool IsConditionalOpcode(Tuple *t)
{
    return Read_opcode_u32(t) == OP_JUMP_IF ||
        (t->opcode_u32 > 0x5bb && t->opcode_u32 < 0x71d && t->opcode_u32 != 0x627 && t->opcode_u32 != 0x63f && t->opcode_u32 != 0x6ae &&
         t->opcode_u32 != 0x6af);
}
// A branch that may go two ways: it tests something, or its opcode is a conditional jump.
static __forceinline bool MayFallThrough(Tuple *t) { return Read_condSetter(t) || IsConditionalOpcode(t); }

// Marked in another file; the linker needs to see here which registers it leaves alone.
__declspec(noinline) Tuple *Tuple::FindNextInstrBB(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}

// Follows the code from the start of `*block` over copies, jumps and one compare, which goes to `*compare`. Returns the
// instruction after them, whose block `*block` is then. `count` leaves the counts of the blocks passed.
// @ 0x101c32a0 exact
Tuple *GoptFindNextCompareInstr(tagBLOCK **block, Tuple **compare, __int64 count)
{
    *compare = 0;
    unsigned jumps = 0;
    Tuple *t = (*block)->first;
    for (;;) {
        t = Tuple::FindNextInstrBB(t);
        if (!t) {
            if (count && (*block)->count >= count)
                (*block)->count -= count;
            *block = (*block)->next;
            if (!*block)
                break;
            t = (*block)->first;
            continue;
        }
        if (Read_kind(t) == KIND_BRANCH && !MayFallThrough(t) && Tuple::HasBranchLabel(t) && !(t->flags & TUPLE_FLAG_8)) {
            if (count && (*block)->count >= count)
                (*block)->count -= count;
            t = t->src->symbol->label;
            *block = t->bb;
            if (++jumps > 10)
                break;
            continue;
        }
        if (t->opcode_u32 == 0x512) {
            if (*compare)
                break;
            *compare = t;
            continue;
        }
        if (t->operation != 1 && t->operation != 2 && t->operation != 0x12)
            break;
    }
    return t;
}
