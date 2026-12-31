// Appends the function's dummy parameters as fresh user variables to the parameter list.
#include "tuple.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMBOL {
    int field_0;
    const char *name;
};
enum tagMEMPOOL { POOL_0 };
struct tagFUNC {
    char field_0[0x90];
    int dummyParams;
};
tagSYMBOL *newname(unsigned int, long, unsigned short, tagMEMPOOL, int, unsigned long);
long datalloc(tagSYMBOL *);
tagSYM *SymMakeUserVar(tagSYMBOL *);
extern TupleType g_103fa808;
static __forceinline unsigned &LeafFlags(Tuple *t)
{
    return *(unsigned *)&t->block;
}
// @ 0x1008fb20 forced 0,1,2,3,5,6,4
void MdmAddDummyParams(tagFUNC *func, Tuple *params, Tuple *last)
{
    int count = func->dummyParams;
    while (count) {
        count--;
        tagSYMBOL *sym = newname(1, 8, 3, POOL_0, 4, 0);
        sym->name = "";
        datalloc(sym);
        Tuple *var = Tuple::MakeSym(0x4fc, g_103fa808, SymMakeUserVar(sym));
        if (last)
            last->next = var;
        else
            params->field_2c = (int)var;
        LeafFlags(var) |= 0x40;
        last = var;
    }
}
