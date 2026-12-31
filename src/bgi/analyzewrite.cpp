// build: ltcg /Ob1
// Decides how a store is checked: a write check for an indirect store, or a bounds check for a direct one.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
#include "accessors.h"
struct tagFUNC;
struct tagTUPLIST;
struct tagSYMBOL;
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    int field_8;
    tagSYM *base;
    char field_10[0x14];
    unsigned size;
};
struct tagMOD { char field_0[0x398]; unsigned flags; };
CHECKED_READ(module)
int IsRetAssigment(tagFUNC *, Tuple *, Tuple *);
int IsInList(tagTUPLIST *, Tuple *);
void InsertWriteCheck(tagFUNC *, Tuple *, Tuple *);
int IsUnsafeLocal(tagSYM *);
int IsUnsafeGlobal(tagSYM *);
void CheckSymWriteInBounds(tagSYM *, unsigned);
static __forceinline unsigned Level() { return Read_module(&tlsContext)->flags & 0x78000000; }
// A stand-in with the real body, which leaves ecx alone.
__declspec(noinline) int IsTemp(tagSYM *sym)
{
    tagSYMBOL *symbol = sym->base->symbol;
    return !symbol || ((unsigned char *)symbol)[0x35] == 0x26;
}

// @ 0x101c3ef0 forced conv ?IsRetAssigment@@YIHPAUtagFUNC@@PAVTuple@@1@Z dead=0,2
void AnalyzeWrite(tagFUNC *fn, Tuple *t, Tuple *dst, tagTUPLIST *list)
{
    unsigned char kind = dst->kind;
    if (In(kind, 0x60) && kind == 6) {
        if (IsRetAssigment(fn, t, 0))
            return;
        unsigned mode = tlsContext.module->flags >> 27 & 0xf;
        if (mode == 1 || mode == 3 || mode == 5) {
            if (IsInList(0, t))
                return;
        }
        InsertWriteCheck(fn, t, dst);
    } else if (In(dst->kind, 0x1e)) {
        if (Level() == 0x8000000 || Level() == 0x18000000 || Level() == 0x28000000)
            CheckSymWriteInBounds(dst->sym, dst->sym->size);
        else {
            tagSYM *sym = dst->sym;
            if ((IsUnsafeLocal(sym) || IsUnsafeGlobal(sym)) && !IsTemp(sym))
                InsertWriteCheck(fn, t, Tuple::MakeSymSimple(sym));
        }
    }
}
