#include "tuple.h"

struct tagSYM {
    char pad[0xc];
    tagSYM *name;
    char field_10[0x18];
    int size;
};

class DPCCodeEmitter {
protected:
    void GenArrayUse(tagSYM *, unsigned, int);
    void GenDoubleUse(Tuple *, int);
};

// @ 0x1022f9c0 forced counts entry=1 fill; speed off
void DPCCodeEmitter::GenDoubleUse(Tuple *t, int isSigned)
{
    tagSYM *sym = (tagSYM *)t->field_24;
    tagSYM *name = sym->name;
    int count = sym->size / 4;
    if (isSigned == 0)
        count++;
    GenArrayUse(name, (unsigned)count, 0);
}
