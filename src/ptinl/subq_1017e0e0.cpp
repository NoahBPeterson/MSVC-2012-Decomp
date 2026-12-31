// @ 0x1017e0e0 forced 0,2,3,4,5,6,7/1; reg _tmp ebx; prio _ent$1 last; prio _tmp$1 first
// A fresh block in front of an entry block of the remainder, collecting the arcs coming from the
// cut (ptinl.obj). Reconstructed from the 2005 source (ptinl.c, PtInlNewEntryBlock) and the 2012
// disassembly; the fields it reads are only named here.
#include "block.h"
#include "tuple.h"
#include "bitvector.h"
#include "context.h"

enum tagMEMPOOL { MEMPOOL_9 = 9 };


struct tagBLOCKLIST;
struct tagFUNC;

struct tagARC {
    tagARC *nextOutgoing;                         // 0x00
    tagARC *nextIncoming;                         // 0x04
    tagBLOCK *source;                             // 0x08
    tagBLOCK *sink;                               // 0x0c
};


struct tagFUNC {
    char field_0[0x48];
    int baseLine;                                 // 0x48
};

struct tagBLOCKLIST {
    tagBLOCK *block;                              // 0x00
};

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

tagBLOCK *__fastcall FgSplitArc(tagFUNC *, tagBLOCK *, Tuple *);
tagBLOCK *__fastcall FgSplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
tagARC *__fastcall FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
tagBV *__fastcall SbvCreateFrom(tagBV *bv);
void __fastcall SbvOr(tagBV *a, tagBV *b);
void __fastcall SbvAnd(tagBV *a, tagBV *b);
void __fastcall SbvFree(tagBV *bv);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void PtInlRedirect(tagFUNC *, tagARC *, tagBLOCK *);

tagBLOCK *__fastcall PtInlNewEntryBlock(tagFUNC *f, tagBLOCKLIST *el)
{
    tagBLOCK *ent = el->block;
    tagBLOCK *nb;
    tagBV *tmp;
    tagARC *e;
    tagARC *nx;
    tagBLOCK *src;

    unsigned short line = ent->first->line;
    __assume(ent != 0);                 // keeps the line in a register of its own before the store
    tlsContext.line = line;
    Tuple *t = ent->first;
    unsigned short start = t->line;
    __assume(t != 0);                   // keeps the load and the test two instructions
    if (start != 0) {
        _ReadWriteBarrier();            // the line is loaded again
        tlsContext.sourceLine = f->baseLine + t->line;
    }

    nb = FgSplitBlock(f, ent->prev, ent->first);
    nb->field_48 = SbvCreateFrom(ent->field_48);
    SbvOr(nb->field_48, ent->field_40);
    tmp = BvAllocPbv(MEMPOOL_9);
    tmp->pool = 9;
    for (e = ent->incoming; e != 0; e = nx) {
        src = e->source;
        nx = e->nextIncoming;
        if (src->flags & 1) {
            PtInlRedirect(f, e, nb);
            SbvOr(tmp, src->field_3c);
            SbvOr(tmp, src->field_44);
        }
    }
    SbvAnd(nb->field_48, tmp);
    SbvFree(tmp);
    FgAddArc(f, nb, ent);
    return nb;
}
