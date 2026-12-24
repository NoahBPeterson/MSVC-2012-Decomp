// @ 0x1017e0e0 forced 0,2,3,4,5,6,7/1; reg _tmp ebx; prio _ent$1 last; prio _tmp$1 first
// A fresh block in front of an entry block of the remainder, collecting the arcs coming from the
// cut (ptinl.obj). Reconstructed from the 2005 source (ptinl.c, PtInlNewEntryBlock) and the 2012
// disassembly; the fields it reads are only named here.

struct tagBV {
    int field_0;                                  // 0x00
    unsigned char pool;                           // 0x04
};

enum tagMEMPOOL { MEMPOOL_9 = 9 };

class Tuple {
public:
    char pad_00[0x20];
    unsigned short line;                          // 0x20
};

struct tagBLOCK;
struct tagBLOCKLIST;
struct tagFUNC;

struct tagARC {
    tagARC *nextOutgoing;                         // 0x00
    tagARC *nextIncoming;                         // 0x04
    tagBLOCK *source;                             // 0x08
    tagBLOCK *sink;                               // 0x0c
};

struct tagBLOCK {
    tagBLOCK *next;                               // 0x00
    tagBLOCK *prev;                               // 0x04
    tagARC *incoming;                             // 0x08
    tagARC *outgoing;                             // 0x0c
    char field_10[8];
    unsigned flags;                               // 0x18
    Tuple *first;                                 // 0x1c
    Tuple *last;                                  // 0x20
    char field_24[0x18];
    tagBV *bv_3c;                                 // 0x3c
    tagBV *bv_40;                                 // 0x40
    tagBV *bv_44;                                 // 0x44
    tagBV *bv_48;                                 // 0x48
};

struct tagFUNC {
    char field_0[0x48];
    int baseLine;                                 // 0x48
};

struct tagBLOCKLIST {
    tagBLOCK *block;                              // 0x00
};

extern __declspec(thread) int tls_dcb0;           // the source line of the instructions made next
extern __declspec(thread) int tls_dcbc;           // the same, counted from the function's first line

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
    tls_dcbc = line;
    Tuple *t = ent->first;
    unsigned short start = t->line;
    __assume(t != 0);                   // keeps the load and the test two instructions
    if (start != 0) {
        _ReadWriteBarrier();            // the line is loaded again
        tls_dcb0 = f->baseLine + t->line;
    }

    nb = FgSplitBlock(f, ent->prev, ent->first);
    nb->bv_48 = SbvCreateFrom(ent->bv_48);
    SbvOr(nb->bv_48, ent->bv_40);
    tmp = BvAllocPbv(MEMPOOL_9);
    tmp->pool = 9;
    for (e = ent->incoming; e != 0; e = nx) {
        src = e->source;
        nx = e->nextIncoming;
        if (src->flags & 1) {
            PtInlRedirect(f, e, nb);
            SbvOr(tmp, src->bv_3c);
            SbvOr(tmp, src->bv_44);
        }
    }
    SbvAnd(nb->bv_48, tmp);
    SbvFree(tmp);
    FgAddArc(f, nb, ent);
    return nb;
}
