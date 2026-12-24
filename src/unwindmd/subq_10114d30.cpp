// build: ltcg
#include <intrin.h>
// Extend the prologue across saves and remove the saved registers from the mask.
#include "tuple.h"

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *head;
};
struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;
    char field_c[0xa0];
    long savedRegs;
};
struct tagSYM {
    char field_0[0x20];
    unsigned number;
};
struct RegisterEntry {
    char field_0[0x2c];
    unsigned index;
    char field_30[0x34];
};
struct RegisterState {
    char field_8[0x113ec];
    RegisterEntry *registers;
};
// Defined here, not extern: the one-file link then has it at offset 0, as the original has.
__declspec(thread) struct {
    char field_0[8];
    RegisterState state;
} tls_0;

// The bit of a register in the saved-register mask; the registers above 16 come after the first 16.
static __forceinline unsigned SavedRegisterBit(Tuple *operand)
{
    unsigned base = operand->reg->number > 16 ? 16 : 0;
    _ReadWriteBarrier();     // emits nothing; the original reads the register and its number again below
    RegisterState *state = &tls_0.state;
    __assume(state != 0);
    return base + state->registers[operand->reg->number].index;
}

// @ 0x10114d30 open 93% regalloc: with layout 0,1,3,4,5,6,7,13,8,9,2/10,11,12, reg k16 edx, reg _func$1 ebx and swap 50 everything is the original's but the place of push 16, pop edx: the original loads it right after FindNextInstr, before the opcode tests, c2 here at its use after them. The constant set before the tests, other loop forms, profile counts and prio of k16 do not move it
void UWExtendProlog(tagFUNC *func)
{
    Tuple *last = 0;
    int ok = 1, seen = 0;
    for (Tuple *t = (*func->blocks)->head; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR)
            ok = 0;
        if (t->opcode == 0x59f)
            seen = ok = 1;
        if (t->opcode == 0x595) {
            last = t;
            break;
        }
    }
    if (ok && !seen && func->savedRegs) {
        for (;;) {
            Tuple *t = Tuple::FindNextInstr(last);
            if (t->opcode != 0x7e && t->opcode != 0x141)
                return;
            func->savedRegs &= ~(1u << SavedRegisterBit(t->src));
            Tuple::MoveAfter(t, last);
        }
    }
}
