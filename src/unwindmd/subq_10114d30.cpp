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
extern __declspec(thread) RegisterState tls_8;

// The bit of a register in the saved-register mask; the registers above 16 come after the first 16.
static __forceinline unsigned SavedRegisterBit(Tuple *operand)
{
    unsigned base = operand->reg->number > 16 ? 16 : 0;
    RegisterState *state = &tls_8;
    __assume(state != 0);
    return base + state->registers[operand->reg->number].index;
}

// @ 0x10114d30 open 91% regalloc: c2 reads the register and its number once for both uses, and loads the constant 16 after the opcode tests instead of before them (the reads and registers are right once three cse sites, swap 50 and four registers are forced)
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
