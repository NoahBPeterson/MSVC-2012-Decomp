// Looking for immediate operands.
#include "fleet/tuple_s003.h"
#include "context.h"

struct tagSYM {
    char pad[0xc];
    void *field_c;
    char pad2[0x38 - 0x10];
    int field_38;
};

struct NColSymRec {
    int field_0;
    int field_4;
};

struct tagNCOLLIFETIME {
    char pad[0x14];
    NColSymRec *rec;
    char pad2[0x5c - 0x18];
};

struct NColRegEntry {
    char pad[0x30];
    Tuple *field_30;
};

// @ 0x102222b0 exact
Tuple *NColInstrContainsImmed(Tuple *instr, Tuple *a)
{
    for (Tuple *t = instr->src; t; t = t->next) {
        if (t == a)
            continue;
        if (t->kind == 7)
            return t;
        if (t->kind != KIND_REG)
            continue;
        if ((unsigned long)t->block & 0x80)
            continue;
        if (t->field_28 != 0)
            continue;
        tagSYM *sym = (tagSYM *)t->field_24;
        tagSYM *classSym = (tagSYM *)sym->field_c;
        unsigned index = (unsigned)classSym->field_38;
        NColSymRec *rec = tlsContext.candidates[index].rec;
        if (!rec)
            continue;
        if (rec->field_0 != 0)
            continue;
        NColRegEntry *reg = ((NColRegEntry **&)tlsContext.tuples)[rec->field_4];
        Tuple *u = reg->field_30;
        if (!u)
            continue;
        unsigned char kind = u->kind;
        if (kind != 7 && ((1 << kind) & 0x18) == 0)
            continue;
        if (u->next == 0)
            return u;
    }
    return 0;
}
