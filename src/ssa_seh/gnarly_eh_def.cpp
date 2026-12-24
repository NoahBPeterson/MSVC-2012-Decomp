// build: ltcg
// @ 0x101e4d80 open 99% schedule: with conv ?SsaOptimizeWriteThru@@YIHPAVTuple@@00H@Z dead=1; speed off; counts entry=0 bi@73.0=0:0:0 fill; frame align pad the slots match; the original stores the list back into uses and tests it before the first loop, ours drops that store and jumps to the loop test
// SsaBasedGnarlyEhDefTD from ssa_seh.obj: a definition inside a __try is made write-through when one of its uses
// can be reached through the handler, and the write-through bit is marked on the try regions that need it.
#include "tuple.h"

#pragma pack(push, 1)
struct tagSYM {
    char field_0[9];
    unsigned char flags_9;                          // +9
    unsigned char flags_a;                          // +0xa
    char field_b[0x15];
    unsigned long field_20;                         // +0x20: the write-through bit
};
#pragma pack(pop)

struct tagREGION {
    int field_0;
    int kind;                                       // +4
    Tuple *field_8;
    void *regions;
    tagREGION *parent;                              // +0x10
};

struct tagTUPLELIST {
    Tuple *tup;
    tagTUPLELIST *next;
};

struct tagBV {
    int field_0;
    unsigned char pool;                             // +4
};

enum tagMEMPOOL { MEMPOOL_0 };
enum FPMOperation { FPM_0 };

tagREGION *__fastcall SsaFindContainingSehTry(Tuple *t);
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation op);
int __fastcall SsaOptimizeWriteThru(Tuple *t, Tuple *unused, Tuple *arg, int flag);
int __fastcall RgnIs1DominatedBy2(tagREGION *a, tagREGION *b);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
int __fastcall SsaSehCollectUseFromDef(Tuple *t, tagTUPLELIST **list, tagBV *bv, int *count);
void __fastcall SbvFree(tagBV *bv);
void __fastcall SsaSehMarkWriteThru(unsigned long bit, tagREGION *r);

struct CondVar {
    CondVar *next;
    tagSYM *sym;
};
extern __declspec(thread) CondVar *tls_db4c;

// The body for the link, which sees from it that the search leaves ecx (the symbol) alone.
__declspec(noinline) int __fastcall SymIsEHCondVar(tagSYM *sym)
{
    for (CondVar *item = tls_db4c; item; item = item->next)
        if (item->sym == sym)
            return 1;
    return 0;
}

void __fastcall SsaBasedGnarlyEhDefTD(Tuple *def, Tuple *use, tagBLOCK *b)
{
    tagTUPLELIST *list = 0;
    tagTUPLELIST *uses;
    int count = 0;
    tagREGION *r = SsaFindContainingSehTry(use);
    uses = 0;
    if (r) {
        if (((def->type.bits & 0x1f000) == 0x5000 && !FPMOperationIsAllowed((FPMOperation)0x22))
            || ((def->sym->flags_9 & 2) && (def->sym->flags_a & 0x80))) {
            SsaOptimizeWriteThru(def, use, 0, 1);
        } else {
            tagBV *bv = BvAllocPbv((tagMEMPOOL)8);
            bv->pool = 8;
            count = SsaSehCollectUseFromDef(def, &uses, bv, &count);
            SbvFree(bv);
            list = uses;
            for (uses = list;; uses = uses->next) {
                if (!uses) {
                    def->operandFlags &= ~0x2000;
                    return;
                }
                if (SsaOptimizeWriteThru(def, use, uses->tup, count))
                    break;
            }
        }
        for (tagTUPLELIST *p = list; p; p = p->next) {
            tagREGION *at = (tagREGION *)p->tup->block;
            if (at && at->kind != 2) {
                while (!RgnIs1DominatedBy2(at, r) && r->kind != 2)
                    r = r->parent;
            }
        }
        SsaSehMarkWriteThru(def->sym->field_20, r);
    } else if (!SymIsEHCondVar(def->sym) && !(def->sym->flags_a & 1)) {
        def->operandFlags &= ~0x2000;
    }
}
