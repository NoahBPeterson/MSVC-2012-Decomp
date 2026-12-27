// Scalar-replacement hash of a symbol.
#include "context.h"

struct tagHASHENTRY;
struct tagSYM {
    char pad_0[0xc];
    struct Sub *sub;
};
struct Sub {
    char pad_0[0x20];
    unsigned hash;
};
struct tagHASHENTRY {
    void *field_0;
    tagHASHENTRY *field_4;
    tagHASHENTRY *field_8;
};
char *__fastcall getmem(unsigned a, unsigned b);

// @ 0x101b0ba0 exact
void __fastcall LoptAddToScalarReplaceHash(tagSYM *sym, tagHASHENTRY *h)
{
    Sub *s = sym->sub;
    unsigned idx = s->hash & 0x1f;
    tagHASHENTRY *e = (tagHASHENTRY *)getmem(13, 12);
    e->field_0 = s;
    e->field_4 = h;
    e->field_8 = tlsContext.tls_de80[idx];
    tlsContext.tls_de80[idx] = e;
}
