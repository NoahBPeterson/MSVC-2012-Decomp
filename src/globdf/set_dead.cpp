#include "tuple.h"
#include "context.h"
struct tagSYM {
    char field_0[0xc];
    tagSYM *root, *next;
    int field_14;
    void *field_18;
    int field_1c;
    unsigned long bitIndex;
    int size, offset;
    char field_2c[0xc];
    unsigned char live, dead;
};
unsigned char GdfIsSymLive(tagSYM *, tagBV *);
void SbvClrBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);

static __forceinline bool covers(tagSYM *sym, tagSYM *part)
{
    return sym->offset <= part->offset && sym->offset + sym->size >= part->offset + part->size;
}

// @ 0x101a2d20 forced 0,3,4,9,5,6,7,8,10,17,1,2,11/12,13,14,15,16; frame align pad; speed off
void GdfSetSymDead(Tuple *t, tagBV *live, tagBV *dead)
{
    tagSYM *sym = t->sym;
    if (!GdfIsSymLive(sym, live)) {
        CContext *state = &tlsContext;
        __assume(state != 0);
        if (!state->tls_dd84)
            t->operandFlags |= 0x4000;
    }
    if (!sym->field_18) {
        for (tagSYM *part = sym->root; part; part = part->next) {
            if (covers(sym, part)) {
                unsigned long bit = part->bitIndex;
                SbvClrBit(live, bit);
                SbvSetBit(dead, bit);
            }
        }
    } else {
        for (tagSYM *part = sym->root; part; part = part->next) {
            if (covers(sym, part)) {
                part->live = 0;
                part->dead = 1;
            }
        }
    }
}
