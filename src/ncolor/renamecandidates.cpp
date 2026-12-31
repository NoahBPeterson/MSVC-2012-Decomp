// build: ltcg
// Replace legal dead-store candidates on both operand lists. Keep the next
// links before each edit since the tuple routines splice the current entry out.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct RenamePair {
    tagSYM *original;
    tagSYM *preferred;
    tagSYM *alternate;
};
struct tagSYM {
    char pad_0[8];
    unsigned char storage;
    char pad_9[0x38-9];
    RenamePair *rename;
};
struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;
    Tuple *last;
};
struct BlockList { tagBLOCK *first; tagBLOCK *last; };
struct tagFUNC { char pad_0[8]; BlockList *blocks; };

// The list of duplicate-spill groups that NColDetectDuplicateSpills builds (walked in dds_t041.cpp too).
struct tagNCOLDDSSYM {
    tagSYM *first;                                  // the symbol it was built for
    int field_4;
    int field_8;
    tagNCOLDDSSYM *next;
};

// Its own body (tuple/list_edits.cpp): the link drops the argument that it does not read.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// Its own body, so that the link knows that it leaves ecx alone.
__declspec(noinline) int NColDdsStillLegal(tagSYM *sym)
{
    for (tagNCOLDDSSYM *d = tlsContext.groups; d != &(*(tagNCOLDDSSYM *)tlsContext.tls_f6bc); d = d->next)
        if (d->first == sym)
            return 1;
    return 0;
}

extern const unsigned long SymExtractOpcode[];

static __forceinline void RenameOperands(Tuple *t, Tuple *op, bool src)
{
    while (op) {
        Tuple *next = op->next;
        if (op->kind == 2 && NColDdsStillLegal(op->sym)) {
            RenamePair *pair = op->sym->rename;
            tagSYM *sym = pair->preferred ? pair->preferred : pair->alternate;
            Tuple *replacement = Tuple::MakeSym(SymExtractOpcode[sym->storage], op->type, sym);
            if (src)
                Tuple::ReplaceSrcMemOpt(t, op, replacement);
            else
                Tuple::ReplaceDstMemOpt(t, op, replacement);
        }
        op = next;
    }
}

// @ 0x1017b000 forced 0,1,2,3,6,7,12,13,14,19,20,21,8,9,10,11,4,5,15/16,17,18; frame align pad
void NColDdsRenameCandidates(tagFUNC *func)
{
    Tuple *stop = func->blocks->last->last;
    Tuple *next;
    for (Tuple *t = func->blocks->first->first->next; t != stop; t = next) {
        next = t->next;
        if (!(t->flags & 1))
            continue;
        if (t->dst && t->dst->kind == 2 && NColDdsStillLegal(t->dst->sym)) {
            Tuple::Remove(t, 0);
            continue;
        }
        RenameOperands(t, t->src, true);
        RenameOperands(t, t->dst, false);
    }
}
