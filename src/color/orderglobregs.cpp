// OrderGlobregs: walk the global register hash table of one register class and
// order the symbols that are not yet split.
#include <stddef.h>
#include "context.h"

struct tagBV {
    int field_0;                                        // 0x00
    unsigned char field_4;                              // 0x04
};

struct TupleType {
    unsigned bits;                                      // 0x00
};

struct tagSYM {
    char pad_0[4];                                      // 0x00
    TupleType *field_4;                                 // 0x04
    char pad_8[1];                                      // 0x08
    unsigned char flags;                                // 0x09
    char pad_a[0x16];                                   // 0x0a..0x1f
    unsigned globalRegno;                               // 0x20
    tagBV *field_24;                                    // 0x24
    char pad_28[0xc];                                   // 0x28..0x33
    tagSYM *classNext;                                  // 0x34
};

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
            if ((int)RegClass[(sym->field_4->bits >> 12) & 0x1f] == (int)cls) {
                if (sym->field_24->field_0 == 0 && !(sym->flags & 2)) {
                    sym->flags |= 2;
                    if (!pred) {
                        pred = BvAllocPbv(MEMPOOL_9);
                        pred->field_4 = 9;
                    }
                    SbvSetBit(pred, sym->globalRegno);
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
