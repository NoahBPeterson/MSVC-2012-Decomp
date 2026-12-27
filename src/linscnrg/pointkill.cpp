#include "tuple.h"
#include "context.h"

struct tagSBVNEXTPOS {
    void *node;
    unsigned bits0, bits1;
};
struct tagSYM {
    char pad_0[8];
    unsigned char kind;
    tagSYM *symbol;
    char pad_10[0x10];
    int regId;
    char pad_24[0x40];
};
struct Point {
    unsigned number : 29;
    unsigned flags : 3;
    unsigned char kind : 3;
};
struct tagLSRAINTERVAL {
    tagLSRAINTERVAL *next;
    Point start, end;
    int regId;
};

tagLSRAINTERVAL *__fastcall LsraAllocInterval(tagSYM *);
unsigned long __fastcall SbvNextEx(tagBV *, tagSBVNEXTPOS *);

// Add a single-position kill unless a preceding destination covers the register.
// @ 0x1008fe20 forced 0,12,1,13,14,2,3,4,5,6,11/7,8,9,10
void __fastcall LsraCreatePointKill(tagSYM *sym, Tuple *instruction, Tuple *stop)
{
    tagSYM *reg = sym->symbol;
    for (Tuple *op = instruction->dst; op && op != stop; op = op->next) {
        if (op->kind == KIND_REG && op->reg && op->reg->kind == 1 && op->reg->symbol == reg)
            return;
        if (op->kind == 10) {
            tagSBVNEXTPOS pos;
            unsigned long id = SbvNextEx((tagBV *)op->field_24, &pos);
            // Read the thread register table only for a nonempty set.
            if (id != ~0UL) {
                CContext *state = &tlsContext;
                do {
                    if (state->registers[id].symbol == reg)
                        return;
                    id = SbvNextEx(0, &pos);
                } while (id != ~0UL);
            }
        }
    }

    tagLSRAINTERVAL *kill = LsraAllocInterval(0);
    kill->regId = reg->regId;
    kill->start.number = kill->end.number = instruction->field_2c;
    kill->start.kind = kill->end.kind = 3;
    kill->next = tlsContext.tls_ed30;
    tlsContext.tls_ed30 = kill;
}
