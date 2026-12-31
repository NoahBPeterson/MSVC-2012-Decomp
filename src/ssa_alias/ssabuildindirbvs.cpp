// Notes for every block which groups of indirections it reads and which it writes.
#include "tuple.h"
#include "bitvector.h"
#include "context.h"
enum tagMEMPOOL { POOL_NONE };
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct FLOWARC { FLOWARC *next; int field_4[2]; tagBLOCK *block; };
struct tagBLOCK { tagBLOCK *next; tagBLOCK *prev; int field_8; FLOWARC *succs; char field_10[8]; unsigned flags; Tuple *first; Tuple *last; char field_24[0x94]; int number; };
struct BlockList { tagBLOCK *head; tagBLOCK *tail; };
struct tagFUNC { char field_0[8]; BlockList *blocks; };

char *getmem(unsigned, unsigned);
tagBV *BvAllocPbv(tagMEMPOOL);
int SsaDetermineIndirBucket(Tuple *);
int SsaOptLookupIndir(Tuple *, int);
void SbvSetBit(tagBV *, unsigned long);
static __forceinline tagBV *NewSet()
{
    tagBV *bv = BvAllocPbv((tagMEMPOOL)8);
    bv->pool = 8;
    return bv;
}
// @ 0x1017bc80 forced 0,1,2,20,21,3,4,18,19,5,6,7,10,17,8,9~,11,16,12,14,15,13,22; frame align pad
void SsaBuildIndirBvs(tagFUNC *func)
{
    tlsContext.tls_114c0 = (tagBV **)getmem(8, tlsContext.blockCount * sizeof(tagBV *));
    tlsContext.tls_114c4 = (tagBV **)getmem(8, tlsContext.blockCount * sizeof(tagBV *));
    for (unsigned i = 0; i < tlsContext.blockCount; i++) {
        tlsContext.tls_114c0[i] = NewSet();
        tlsContext.tls_114c4[i] = NewSet();
    }
    for (tagBLOCK *block = func->blocks->head; block; block = block->next) {
        if (block->number == -1)
            continue;
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (!(t->flags & 1))
                continue;
            int lists = 0;
            for (Tuple *leaf = t->src; leaf || lists++ == 0 && (leaf = t->dst); leaf = leaf->next)
                if (leaf->kind == 6) {
                    int indir = SsaOptLookupIndir(leaf, SsaDetermineIndirBucket(leaf));
                    if (indir)
                        SbvSetBit((lists == 1 ? tlsContext.tls_114c4 : tlsContext.tls_114c0)[block->number], indir);
                }
        }
    }
}
