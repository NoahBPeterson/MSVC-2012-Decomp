#include "tuple.h"
#include "context.h"
struct tagFUNC {
    char field_0[0x48];
    unsigned lineBase;
};
struct tagSYM { TupleType type; };
struct SpillRangeNode {
    SpillRangeNode *next;
    tagSYM *reg;
    unsigned store, load;
};
tagSYM *SymMakeTmpVar(TupleType);
void NColMdInsertPhysregStore(Tuple *, tagSYM *, tagSYM *);
void NColMdInsertPhysregLoad(Tuple *, tagSYM *, tagSYM *);

__forceinline void setLine(tagFUNC *func, Tuple *t)
{
    ((unsigned &)tlsContext.line) = t->line;
    if (t->line)
        ((unsigned &)tlsContext.sourceLine) = func->lineBase + t->line;
}

// @ 0x101a0c60 forced 0,6,7/1,2,3,4,5; frame align pad; order 4 4 < 3
void NColInsertPhysregSpills(tagFUNC *func)
{
    for (SpillRangeNode *p = tlsContext.tls_f660; p; p = p->next) {
        tagSYM *reg = p->reg;
        tagSYM *temp = SymMakeTmpVar(reg->type);
        Tuple *store = tlsContext.tuples[p->store];
        setLine(func, store);
        NColMdInsertPhysregStore(store, temp, reg);
        Tuple **instructions = tlsContext.tuples;
        Tuple *load = instructions[p->load];
        setLine(func, load);
        NColMdInsertPhysregLoad(load, temp, reg);
    }
}
