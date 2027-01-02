// SSA alias analysis: rename stack maintenance, use lists and hash tables.
// The compiler's per-thread SSA state lives at fixed offsets in the thread block.
#include "func.h"
#include "tuple.h"
#include "context.h"

extern char *__fastcall getmem(unsigned fixed, unsigned size);
extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned n);

int SsaCmpTupleTrees(Tuple *a, Tuple *b);

struct HshEntry { HshEntry *field_0; int field_4; Tuple *field_8; };

// @ 0x1017b750 forced 0,1,2,3,4,5,6,8,11,10,7,9; counts entry=1000 fill; speed off
int SsaOptHshConst(Tuple *t)
{
    unsigned bucket = t->kind == 7 ? (unsigned)t->field_28 % 0xd3 : (unsigned)t->field_24 % 0xd3;
    for (HshEntry *e = ((HshEntry **)((void **&)tlsContext.tls_11494))[bucket]; e; e = e->field_0) {
        Tuple *cand = e->field_8;
        if ((cand->kind == 7 || cand->kind == 8) && SsaCmpTupleTrees(t, cand))
            return e->field_4;
    }
    HshEntry *n = (HshEntry *)getmem(0x17, 0xc);
    ++tlsContext.tls_114a4;
    n->field_4 = tlsContext.tls_114a4;
    n->field_8 = t;
    n->field_0 = ((HshEntry **)((void **&)tlsContext.tls_11494))[bucket];
    ((HshEntry **)((void **&)tlsContext.tls_11494))[bucket] = n;
    return tlsContext.tls_114a4;
}

// @ 0x101ae450 forced 0,2,1; reg _total$1 eax; order 0 12 < 8; order 0 10 < 13; order 0 11 < 13; order 0 12 < 13
void SsaRealloc(int extra, int which)
{
    int old = tlsContext.tls_114a8;
    void *oldArray = ((void *&)tlsContext.definitionHash);
    int total = old + extra;
    tlsContext.tls_114a8 = total;
    tlsContext.nameCount += extra;
    ((void *&)tlsContext.definitionHash) = getmem(0x17, total * 4);
    memcpy(((void *&)tlsContext.definitionHash), oldArray, old * 4);
    if (which) {
        void *oldArray2 = ((void *&)tlsContext.renames);
        ((void *&)tlsContext.renames) = getmem(0x18, tlsContext.tls_114a8 * 4);
        memcpy(((void *&)tlsContext.renames), oldArray2, old * 4);
    }
}

