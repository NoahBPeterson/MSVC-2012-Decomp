// interf.obj: copy a symbol's debug tag onto the tuples that define it.
#include "tuple.h"

struct tagSBVNEXTPOS { int fields[3]; };
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagBV *__fastcall SymReachingDefs(tagSYM *sym, tagBV *bv);

#pragma pack(push, 1)
// What this function reads of a symbol (the layout the rest of the file casts tagSYM to).
struct Sym {
    int field_0;
    Sym *field_4;
    unsigned char field_8;
    unsigned char flags;                // bit 3: has reaching definitions
    unsigned short field_a;
    Sym *field_c;
    int field_10;
    int field_14;
    Tuple *definition;
    int field_1c;
    int field_20;                       // the tag number
    unsigned char field_24[0x10];
    unsigned char kind;
    unsigned char field_35;
    unsigned char flags36;
    Sym *link;                          // at 0x37, not aligned
    unsigned char field_3b[4];
    unsigned char flags3f;
};
#pragma pack(pop)

struct DefEntry {                       // 0x18 bytes
    int field_0[4];
    Tuple *tuple;
    int field_14;
};
extern __declspec(thread) DefEntry *tls_ec28;

static inline bool IsPlain(Sym *r)
{
    return r && r->kind == 1 && (r->flags3f & 0xe) == 2 && !r->field_4;
}

// @ 0x10189880 open 91% regalloc: the original keeps 0xffff in ebx and zero in edx (hoisted before the tail-call loop) and has an unused 4-byte stack slot (frame pad); ours keeps zero in ebx, 0xffff as an immediate, frame 0xc
void __fastcall TagDefinitions(Tuple *t, tagSYM *symbol, tagBV *bv)
{
    Sym *sym = (Sym *)symbol;
    if (!sym->field_c->field_4->field_4)
        return;
    int tag = sym->field_20;
    if (tag > 0xffff)
        tag = 0xffff;
    t->symbolTag = tag;
    if (!((1 << t->src->kind) & 6))
        return;
    Sym *s = (Sym *)t->src->sym;
    if (s->field_c->field_10)
        return;
    Sym *r = s->field_c->field_4;
    if (r && !IsPlain(r) && (s->field_4->flags36 & 8))
        return;
    if (IsPlain(r)) {
        if (!s->field_4->link)
            s->field_4->link = sym;
    }
    if (s->flags & 8) {
        tagSBVNEXTPOS pos;
        tagBV *defs = SymReachingDefs((tagSYM *)s, bv);
        DefEntry *table = tls_ec28;
        for (unsigned long i; (i = SbvNextEx(defs, &pos)) != -1; defs = 0) {
            Tuple *d = table[i].tuple;
            if (d && (d->symbolTag == 0 || d->symbolTag > (unsigned)sym->field_20)) {
                if (d->opcode == 0x510)
                    TagDefinitions(d, symbol, bv);
                else
                    Tuple::SetSymbolTag(d, symbol);
            }
        }
    } else {
        Tuple *d = s->definition;
        if (d) {
            if (d->opcode == 0x510)
                TagDefinitions(d, symbol, bv);
            else
                Tuple::SetSymbolTag(d, symbol);
        }
    }
}
