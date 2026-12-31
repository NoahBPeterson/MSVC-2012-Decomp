// build: ltcg
// Finding the compare that a block leads to.
#include "block.h"
#include "accessors.h"

class Tuple;

enum { KIND_BRANCH = 0x11, KIND_BLOCK = 0x19 };         // Tuple::kind
enum { TUPLE_IS_INSTR = 1, TUPLE_FLAG_8 = 8 };          // Tuple::flags
enum { OP_JUMP_IF = 0x54d };                            // Tuple::opcode

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x37];
    Tuple *label;                                       // 0x37: of a label's symbol
};
#pragma pack(pop)

class Tuple {
public:
    int field_0;
    Tuple *next;                                        // 0x4
    unsigned opcode;                                    // 0x8
    unsigned char kind;                                 // 0xc
    unsigned char flags;                                // 0xd
    char field_e[0x16];
    union {
        tagSYMBOL *symbol;                              // 0x24: of a label operand
        struct {
            unsigned char field_24;
            unsigned char operation;                    // 0x25: of an instruction
        };
    };
    tagBLOCK *block;                                    // 0x28: of a block tuple
    int field_2c;
    Tuple *label;                                       // 0x30: the operand that names a branch's target
    char field_34[8];
    Tuple *condition;                                   // 0x3c: what a branch tests

    static Tuple *FindNextInstrBB(Tuple *);
    static int HasBranchLabel(Tuple *);
};


CHECKED_READ(kind)
CHECKED_READ(condition)
CHECKED_READ(opcode)
static __forceinline bool IsConditionalOpcode(Tuple *t)
{
    return Read_opcode(t) == OP_JUMP_IF ||
        (t->opcode > 0x5bb && t->opcode < 0x71d && t->opcode != 0x627 && t->opcode != 0x63f && t->opcode != 0x6ae &&
         t->opcode != 0x6af);
}
// A branch that may go two ways: it tests something, or its opcode is a conditional jump.
static __forceinline bool MayFallThrough(Tuple *t) { return Read_condition(t) || IsConditionalOpcode(t); }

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
            t = t->label->symbol->label;
            *block = t->block;
            if (++jumps > 10)
                break;
            continue;
        }
        if (t->opcode == 0x512) {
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
