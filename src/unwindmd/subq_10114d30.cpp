// build: ltcg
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
    // volatile: the original reads the register and its number a second time for the index
    tagSYM *volatile &reg = operand->reg;
    unsigned base = operand->reg->number > 16 ? 16 : 0;
    RegisterState *state = &tls_0.state;
    __assume(state != 0);
    unsigned number = reg->number;
    return base + state->registers[number].index;
}

// @ 0x10114d30 forced 0,1,3,4,5,6,7,13,8,9,2/10,11,12
void UWExtendProlog(tagFUNC *func)
{
    Tuple *last = 0;
    int ok = 1, seen = 0;
    for (Tuple *t = (*func->blocks)->head; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR)
            ok = 0;
        if (t->opcode == 0x59f)
            ok = seen = 1;
        if (t->opcode == 0x595) {
            last = t;
            break;
        }
    }
    if (ok && !seen && func->savedRegs) {
        Tuple *t = Tuple::FindNextInstr(last);
        while (t->opcode == 0x7e || t->opcode == 0x141) {
            func->savedRegs &= ~(1u << SavedRegisterBit(t->src));
            Tuple::MoveAfter(t, last);
            t = Tuple::FindNextInstr(last);
        }
    }
}
