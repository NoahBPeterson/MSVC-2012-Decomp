// Encoding costs of operands, and the frame offset that setjmp saves.
#include "tuple.h"
#include "context.h"
struct tagFUNC;
struct tagSYM {
    char field_0[8];
    unsigned char storage;              // +0x08
    char field_9[0x5b];
};



struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                       // +0x1c
};
struct tagGRAPH {
    tagBLOCK *entry;
};
struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;                    // +0x08
    char field_c[0xb8 - 0xc];
    long frameOffset;                   // +0xb8
};

// @ 0x10253610 exact
unsigned MdmOprEncodeCost(Tuple *t)
{
    if (t->kind == 2 || t->kind == 3) {
        unsigned char storage = t->sym->storage;
        if (storage == 3 || storage == 4 || storage == 5 || storage == 6)
            return 2;
        return 3;
    }
    if (!t->dst && t->opcode != 0x500) {
        if (t->displacement) {
            if (t->displacement >= -0x80 && t->displacement <= 0x7f)
                return 1;
            return 4;
        }
        return 0;
    }
    if (!t->indirectSym) {
        if (!t->displacement)
            return 1;
        if (t->displacement >= -0x80 && t->displacement <= 0x7f)
            return 2;
        return 5;
    }
    return t->opcode == 0x500 ? 2 : 5;
}

// @ 0x10253690 exact
void MdmPatchSetJmps(tagFUNC *func)
{
    for (Tuple *t = Tuple::FindNextOpcode(func->graph->entry->first, 0x18); t; t = Tuple::FindNextOpcode(t, 0x18)) {
        if (t->field_41 & 0x10) {
            // The register table, reached through the address of the thread's state, which the assumption keeps in a
            // register of its own (docs/codegen.md, "Thread-local state").
            CContext *state = &tlsContext;
            __assume(state != 0);
            Tuple *reg = Tuple::FindReg(t->src, state->registers + 3);
            TupleType type = reg->type;
            Tuple::MakeUnary(0x114, type, reg, Tuple::MakeEa(0x4fe, type, 0, -func->frameOffset, reg, 0),
                             Tuple::InsertBefore, t);
        }
    }
}
