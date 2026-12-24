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

// @ 0x10114d30 open 90% layout: save loop stays hot and c2 folds the second operand register load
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
            unsigned base = t->src->reg->number > 16 ? 16 : 0;
            unsigned bit = base + tls_8.registers[t->src->reg->number].index;
            func->savedRegs &= ~(1u << (bit & 31));
            Tuple::MoveAfter(t, last);
        }
    }
}
