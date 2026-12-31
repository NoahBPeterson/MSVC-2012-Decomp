// Propagate a symbol tag through assignments and their reaching definitions.
#include "symbol.h"
#include "tuple.h"
#include "context.h"
struct tagBV;
struct tagSBV;
struct tagSBVNEXTPOS {
    tagSBV *node;
    unsigned low, high;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[4];
    void *owner;
    char pad_8[0x2c];
    unsigned char kind;
    char pad_35;
    unsigned char flags;
    tagSYM *tag;
    char pad_3b[4];
    unsigned char mode;
};
#pragma pack(pop)
struct SymInfo {
    char pad_0[4];
    tagSYMBOL *symbol;
    char pad_8[8];
    void *next;
};
struct Definition {
    char pad_0[0x10];
    Tuple *tuple;
    char pad_14[4];
};
tagBV *__fastcall SymReachingDefs(tagSYM *, tagBV *);
unsigned long __fastcall SbvNextEx(tagBV *, tagSBVNEXTPOS *);

// The fields are read again for every test: an assertion on the pointer keeps the reads apart.
static __forceinline unsigned char KindOf(tagSYMBOL *s) { __assume(s != 0); return s->kind; }
static __forceinline unsigned char ModeOf(tagSYMBOL *s) { __assume(s != 0); return s->mode; }
static __forceinline void *OwnerOf(tagSYMBOL *s) { __assume(s != 0); return s->owner; }
static __forceinline bool CanTag(tagSYMBOL *s)
{
    return s && KindOf(s) == 1 && (ModeOf(s) & 0xe) == 2 && !OwnerOf(s);
}

// @ 0x10189880 forced 0,1,2,4,6,7,16,17,29,30,31,24,25,26,27,28,35,36,8,9,10,11,12,13,18,19,20,23,5,14,15,21,22,32,33,34,3; frame align pad; counts entry=1000 bi@1.0=0:0:0 bi@61.0=0:0:0 fill; speed off; reg _tag$1 esi; reg _sym$1 edi
void __fastcall TagDefinitions(Tuple *t, tagSYM *tag, tagBV *defs)
{
    while (tag->info_c->symbol->owner) {
        t->symbolTag = (unsigned short)(tag->number_int > 0xffff ? 0xffff : tag->number_int);
        Tuple *src = t->src;
        if (!((1u << src->kind) & 6))
            return;
        tagSYM *sym = src->sym;
        if (sym->info_c->next)
            return;
        tagSYMBOL *s = sym->info_c->symbol;
        if (s && !CanTag(s) && (sym->symbol->flags & 8))
            return;
        if (CanTag(sym->info_c->symbol) && !sym->symbol->tag)
            sym->symbol->tag = tag;
        if (sym->flags & 8) {
            tagBV *reaching = SymReachingDefs(sym, defs);
            Definition *table = ((Definition *&)tlsContext.pasDefinitions);
            tagSBVNEXTPOS pos;
            for (unsigned i = SbvNextEx(reaching, &pos); i != ~0u; i = SbvNextEx(0, &pos)) {
                Tuple *d = table[i].tuple;
                if (!d || (d->symbolTag && d->symbolTag <= (unsigned)tag->number_int))
                    continue;
                if (d->opcode == 0x510)
                    TagDefinitions(d, tag, defs);
                else
                    Tuple::SetSymbolTag(d, tag);
            }
            return;
        }
        if (!sym->def)
            return;
        if (sym->def->opcode != 0x510) {
            Tuple::SetSymbolTag(sym->def, tag);
            return;
        }
        t = sym->def;
    }
}
