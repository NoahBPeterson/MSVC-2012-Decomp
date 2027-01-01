// Recognise a primary or renamable secondary induction variable.
#include "loop.h"
#include "tuple.h"


struct tagSYM;
int __fastcall SymCmpSym(tagSYM *a, tagSYM *b);
// A secondary induction variable of the loop.
int __fastcall LurCanRenameSecondaryIV(tagSEC *sec);

struct IvInfo {
    char pad_0[0x48];
    Tuple *t;                                       // 0x48: the induction variable's tuple
};

// @ 0x1008a560 forced 0,1,2,3,5,9,6,7,8,4,11,10; reg t194 eax
int __fastcall LurTupIsPrimaryOrRenamableSecondary(Tuple *t, tagLOOP *loop)
{
    if (t->kind == 2) {
        tagSYM *sym = *(tagSYM **)((char *)t + 0x24);
        IvInfo *iv = (IvInfo *)loop->ivs_void;
        // SymCmpSym returns 0 when the two symbols are the same.
        if (iv && iv->t && !SymCmpSym(sym, *(tagSYM **)((char *)iv->t + 0x24)))
            return 1;
        for (tagSEC *p = (tagSEC *)loop->secondary; p; p = p->next) {
            if (LurCanRenameSecondaryIV(p) && !SymCmpSym(sym, *(tagSYM **)((char *)p->iv + 0x24)))
                return 1;
        }
    }
    return 0;
}
