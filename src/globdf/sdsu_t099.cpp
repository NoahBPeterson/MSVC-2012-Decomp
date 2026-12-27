// Per-symbol reset and backward block walk for single-definition/single-use analysis.
#include "tuple.h"
#include "context.h"

struct tagSYM {
    char pad_0[8];
    unsigned char kind;
    char pad_9[0x2f];
    unsigned char field_38, field_39;      // cleared together, but two fields: one word store would need a register
    unsigned short flags;
    char pad_3c[0x20];
    Tuple *candidate;
    unsigned field_60;
};
struct SymbolPage {
    SymbolPage *next;
    tagSYM *end;
    int field_8;
    tagSYM symbols[1];
};
struct tagBESYMTAB {
    char pad_0[0x10];
    SymbolPage *pages;
};

struct tagSBV {
    unsigned firstBit, low, high;
    tagSBV *next;
};
struct tagBV {
    tagSBV *head;
    signed char pool;
};

struct tagBLOCK {
    tagBLOCK *next, *prev;
    char pad_8[0x14];
    Tuple *marker, *last;
    char pad_24[0xc];
    tagBV *liveOut;
};

enum tagMEMPOOL { SdsuPool = 9 };
tagBV *BvAllocPbv(tagMEMPOOL);
tagSBV *SbvAddNode(tagBV *, tagSBV *);
void SbvFreeNode(tagBV *, tagSBV *);
void SbvFree(tagBV *);
void GdfInstrSdsu(Tuple *, tagBV *, tagBV *, tagBV *, Tuple **);
void GdfSDSUInterf(tagFUNC *);

static __forceinline tagBV *WorkVector()
{
    tagBV *v = BvAllocPbv(SdsuPool);
    v->pool = SdsuPool;
    return v;
}

static __forceinline void CopyLiveOut(tagBV *dst, tagBV *src)
{
    tagSBV *in = src->head;
    tagSBV *out = dst->head;
    tagSBV *prev = out;
    while (in) {
        if (out) {
            prev = out;
            out = out->next;
        } else {
            prev = SbvAddNode(dst, prev);
        }
        prev->firstBit = in->firstBit;
        prev->low = in->low;
        prev->high = in->high;
        in = in->next;
    }
    while (out) {
        tagSBV *next = out->next;
        SbvFreeNode(dst, out);
        out = next;
    }
}

static __forceinline void ClearWorkVector(tagBV *v)
{
    if (v->head) {
        int pool = v->pool;
        if (tlsContext.firstFreeNode[pool])
            tlsContext.lastFreeNode[pool]->next = v->head;
        else
            tlsContext.firstFreeNode[pool] = v->head;
        for (tagSBV *p = v->head; p; p = p->next) {
            if (!p->next) {
                tlsContext.lastFreeNode[pool] = p;
                break;
            }
        }
        v->head = 0;
    }
}

// @ 0x100db9a0 forced 0,6,7,1,5,2,3,4,8,9,10,11,12,14,15,16,20,21,22,24,25,26,27,28,29,30,31,32,33,34,36,37,38,39,40,13,17,18,19,23/35; conv ?GdfInstrSdsu@@YIXPAVTuple@@PAUtagBV@@11PAPAV1@@Z dead=4; reg _v$1#7 ecx
void GdfBuildSdsu(tagFUNC *func, tagBLOCK *first, tagBLOCK *last)
{
    for (SymbolPage *page = tlsContext.symtab->pages; page; page = page->next) {
        tagSYM *sym = page->symbols;
        for (; sym < page->end; ++sym) {
            if (sym->kind != 0x10) {
                sym->candidate = 0;
                sym->field_60 = 0;
                sym->field_38 = 0;
                sym->field_39 = 0;
                sym->flags &= ~0x200;
            }
        }
    }
    tlsContext.tls_dd84 = 0;
    tagBV *live = WorkVector();
    tagBV *kill = WorkVector();
    tagBV *local = WorkVector();
    tagBLOCK *stop = first->prev;
    for (tagBLOCK *block = last; block != stop; block = block->prev) {
        CopyLiveOut(live, block->liveOut);
        ClearWorkVector(local);
        Tuple *prev;
        for (Tuple *t = block->last->prev; t != block->marker; t = prev) {
            prev = t->prev;
            if (!(t->flags & TUPLE_IS_INSTR) || (t->kind == 0x15 && t->opcode == 0x555))
                continue;
            // The fifth argument is unused by this build of GdfInstrSdsu.
            GdfInstrSdsu(t, live, kill, local, 0);
        }
    }
    GdfSDSUInterf(func);
    SbvFree(live);
    SbvFree(kill);
    SbvFree(local);
    tlsContext.line = 0;
}
