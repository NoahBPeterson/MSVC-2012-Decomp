#include "tuple.h"
struct tagFUNC {
    char field_0[0x48];
    unsigned lineBase;
};
struct tagSYM { TupleType type; };
struct PhysregSpill {
    PhysregSpill *next;
    tagSYM *reg;
    unsigned store, load;
};
extern __declspec(thread) PhysregSpill *tls_f660;
extern __declspec(thread) Tuple **tls_f654;
extern __declspec(thread) unsigned tls_dcbc, tls_dcb0;
tagSYM *SymMakeTmpVar(TupleType);
void NColMdInsertPhysregStore(Tuple *, tagSYM *, tagSYM *);
void NColMdInsertPhysregLoad(Tuple *, tagSYM *, tagSYM *);

__forceinline void setLine(tagFUNC *func, Tuple *t)
{
    tls_dcbc = t->line;
    if (t->line)
        tls_dcb0 = func->lineBase + t->line;
}

// @ 0x101a0c60 forced 0,6,7/1,2,3,4,5; frame align pad; order 4 4 < 3
void NColInsertPhysregSpills(tagFUNC *func)
{
    for (PhysregSpill *p = tls_f660; p; p = p->next) {
        tagSYM *reg = p->reg;
        tagSYM *temp = SymMakeTmpVar(reg->type);
        Tuple *store = tls_f654[p->store];
        setLine(func, store);
        NColMdInsertPhysregStore(store, temp, reg);
        Tuple **instructions = tls_f654;
        Tuple *load = instructions[p->load];
        setLine(func, load);
        NColMdInsertPhysregLoad(load, temp, reg);
    }
}
