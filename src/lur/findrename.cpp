// Look up a symbol in the per-thread IV rename hash.
#include "tuple.h"
#include "context.h"

struct tagSYM;
int __fastcall SymCmpSym(tagSYM *a, tagSYM *b);

enum SR_Action { SR_NONE = 0, SR_ONE = 1 };

struct RenameEntry {
    tagSYM *sym;                                    // 0x0
    tagSYM *result;                                 // 0x4
    RenameEntry *next;                              // 0x8
    int action;                                     // 0xc
};

// @ 0x1008f5d0 forced 0,5,6,1,2,7,9,8,3,4
tagSYM *__fastcall LurFindInIvRenameHash(tagSYM *sym, SR_Action action)
{
    unsigned h = (*(unsigned *)((char *)sym + 0xc) >> 3) & 0x3f;
    for (RenameEntry *p = ((RenameEntry **)tlsContext.ivRenames)[h]; ; p = p->next) {
        if (!p)
            return 0;
        if ((int)action == p->action && !SymCmpSym(sym, p->sym))
            return p->result;
    }
}
