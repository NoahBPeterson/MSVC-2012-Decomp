// build: ltcg
// Recover the dereference index through a defining expression. A unique
// alias goes through the array-index path. A unique user can be tracked
// the same way as an operand without a defining expression.
#include "tuple.h"
struct tagPASRDLIST;
struct tagPASINFO {
    char pad_0[8];
    tagPASRDLIST *pairs;
    char pad_c[8];
};
struct tagSYM {
    unsigned field_0;
    tagSYMBOL *fe;
    unsigned char kind;
    unsigned char flags;
    char pad_a[14];
    Tuple *def;
    char pad_1c[24];
    tagSYM *next;
    tagPASINFO *info;
    char pad_3c[40];
};
struct IndirState {
    char pad_0[0xec48];
    unsigned count;
    char pad_ec4c[12];
    tagSYM *symbols;
    tagSYM *shared;
};
__declspec(thread) IndirState tls_0;

char *getmem(unsigned, unsigned);
int GetSymsAliased(tagSYM *, tagSYM **, int);
int GetUserVarsAux(tagSYM *, tagBV *, tagSYM **, tagBV **, int *);
unsigned GetDerefIndex(tagSYM *, tagBV *, tagBV *, tagBLOCK *, int, int *);
unsigned SSGetPASIndex(tagSYMBOL *);
void ComputeArrayIndexValue(tagSYM *, unsigned, tagBV *, tagBLOCK *);
void ItfMarkParamDeref(tagSYM *);
void ProcessOprGoingGlobal(Tuple *, tagBV *);
void ItfSetSymNum(tagSYM *, unsigned);
tagPASRDLIST *NewIndexDefsPair(unsigned, tagBV *, tagBLOCK *, tagPASRDLIST *, int);

// The address of the thread block is taken, so a call may change what is in it.
static __forceinline IndirState *State()
{
    return &tls_0;
}

// @ 0x100d3150 forced 0,1,2,26,27,24,29,3,10,11,12,14,15,20,25,16,28,13,4,5,17,18,19,21,23,22,6,7,8,9; order 9 2 < 1
unsigned IndirPasAux(tagSYM *sym, tagBV *bv, unsigned index, tagBLOCK *block, int *out)
{
    tagSYM *marked = sym;       // the symbol itself, or the one user variable behind it
    tagBV *defs = 0;
    if (out)
        *out = 0;
    if (sym->def) {
        tagSYM *alias;
        int aliases = GetSymsAliased(sym, &alias, 1);
        if (aliases) {
            if (aliases == 1) {
                tagSYM *only = alias;
                ComputeArrayIndexValue(sym, SSGetPASIndex(only->fe), bv, block);
                return SSGetPASIndex(only->fe);
            }
            for (Tuple *src = sym->def->src; src; src = src->next)
                ProcessOprGoingGlobal(src, bv);
            return index;
        }
        int count = 0;
        int unique = 0;
        int users = GetUserVarsAux(sym, bv, &alias, &defs, &count);
        if (users != -1 && count == 1)
            unique = 1;
        if (users == 0)
            return index;
        if (users == -1) {
            if (!defs)
                return index;
            tagSYM *fresh = (tagSYM *)getmem(8, sizeof(tagSYM));
            fresh->next = State()->symbols;
            State()->symbols = fresh;
            fresh->info = (tagPASINFO *)getmem(8, sizeof(tagPASINFO));
            fresh->info->pairs = NewIndexDefsPair(State()->count, defs, block, 0, 0);
            ItfSetSymNum(fresh, index);
            if (out)
                *out = 1;
            return State()->count++;
        }
        if (users != 1) {
            if (!tls_0.shared) {
                tls_0.shared = (tagSYM *)getmem(8, sizeof(tagSYM));
                tls_0.shared->next = tls_0.symbols;
                tls_0.symbols = tls_0.shared;
                tls_0.shared->info = (tagPASINFO *)getmem(8, sizeof(tagPASINFO));
            }
            return GetDerefIndex(tls_0.shared, defs, bv, block, unique, out);
        }
        sym = alias;
        marked = sym;
    }
    ItfMarkParamDeref(marked);
    if (sym->flags & 8)
        return GetDerefIndex(sym, defs, bv, block, 0, out);
    return index;
}
