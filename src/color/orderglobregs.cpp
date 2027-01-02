// OrderGlobregs: walk the global register hash table of one register class and
// order the symbols that are not yet split.
#include "tuple.h"
#include "symbol.h"
#include "bitvector.h"
#include <stddef.h>
#include "context.h"



struct tagFUNC;

enum GLOBREGLASS_ENUM { GLOBREGLASS_I = 0, GLOBREGLASS_F = 1 };
enum tagMEMPOOL { MEMPOOL_9 = 9 };

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
void __fastcall InsertAdditionalSplitsOne(tagSYM *sym, tagBV *bv);
tagSYM *__fastcall InsertInList(tagSYM *sym, tagSYM *list);

extern const int RegClass[];

// @ 0x101bad50 exact
tagBV *__fastcall OrderGlobregs(tagFUNC *, GLOBREGLASS_ENUM cls, tagBV *pred)
{
    tagSYM *head = 0;
    tagBV *bv = tlsContext.regSet[cls];
    char *ctx = (char *)&tlsContext;
    for (int off = (int)offsetof(CContext, globregs); off < (int)(offsetof(CContext, globregs) + sizeof(tlsContext.globregs)); off += 4) {
        tagSYM *sym = *(tagSYM **)(ctx + off);
        while (sym) {
            if ((int)RegClass[(((TupleType *)sym->field_4)->bits >> 12) & 0x1f] == (int)cls) {
                if (sym->field_24_bv->head == 0 && !(sym->flags & 2)) {
                    sym->flags |= 2;
                    if (!pred) {
                        pred = BvAllocPbv(MEMPOOL_9);
                        pred->pool = 9;
                    }
                    SbvSetBit(pred, sym->regnum);
                    InsertAdditionalSplitsOne(sym, bv);
                }
                head = InsertInList(sym, head);
            }
            sym = sym->classNext;
        }
    }
    tlsContext.uncolored = head;
    return pred;
}
