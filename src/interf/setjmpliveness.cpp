// Scan each block backwards. A complete overwrite kills a symbol, whereas
// any overlap with a live symbol is enough to include it in a setjmp copy.
struct tagBV;
struct tagSYM {
    char pad_0[0xc];
    tagSYM *first;
    tagSYM *next;
    char pad_14[0x10];
    int size;
    int offset;
    char pad_2c[0x10];
    unsigned index;
};
class Tuple {
public:
    char pad_0[4];
    Tuple *next;
    int opcode;
    unsigned char kind, flags;
    char pad_e[0xa];
    Tuple *prev;
    char pad_1c[8];
    tagSYM *sym;
    char pad_28[8];
    Tuple *src;
    Tuple *dst;
    char pad_38[0x10];
    unsigned short intrinsic;
};
static __forceinline unsigned IndexOf(tagSYM *s)
{
    __assume(s != 0);
    return s->index;
}
struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *begin;
    Tuple *end;
    char pad_24[0x28];
    tagBV *live;
};
struct tagBLOCKLIST {
    tagBLOCK *block;
    tagBLOCKLIST *next;
    unsigned nextBit;
};
struct tagSETJMPLIST {
    tagSETJMPLIST *next;
    tagBV *snapshot;
    Tuple *site;
    void *symbols;
    unsigned index;
};
char *__fastcall getmem(unsigned, unsigned);
void __fastcall SbvClrBit(tagBV *, unsigned long);
void __fastcall SbvSetBit(tagBV *, unsigned long);
void __fastcall SbvOr(tagBV *, tagBV *);
tagBV *__fastcall SbvCreateFrom(tagBV *);
unsigned long __fastcall SbvNext(tagBV *);

static __forceinline unsigned char KindOf(Tuple *t) { __assume(t != 0); return t->kind; }
static __forceinline unsigned short IdOf(Tuple *t) { __assume(t != 0); return t->intrinsic; }
// @ 0x101ab500 forced 0,1,2,14,15,16,17,18,27,20,21,22,23,24,11,12,3,7,8,9,13,25,26,29,30,31,32,33,34,35,19,36,37,39,40,41,45,48,49,50,51,47,52,46,53,54,42,43,44,4,5,6,28,10/38,55,56; counts entry=1000 bi@5.0=0:0:0 bi@121.0=0:0:0 fill; speed off; reg _blocks$1 edi
tagSETJMPLIST *__fastcall GetSetjmpLiveness(tagBLOCKLIST *blocks, tagBV *bv, unsigned limit, tagSYM **syms)
{
    tagSETJMPLIST *list = 0;
    for (; blocks; blocks = blocks->next) {
        tagBLOCK *block = blocks->block;
        tagBV *live = block->live;
        unsigned nextBit = blocks->nextBit;
        // The block is read again from the list after each step.
        for (Tuple *t = block->end; t != block->begin; t = t->prev, block = blocks->block) {
            if (!(t->flags & 1))
                continue;
            for (Tuple *d = t->dst; d; d = d->next) {
                if (KindOf(d) == 2 && d->sym->index) {
                    tagSYM *def = d->sym;
                    for (tagSYM *s = def->first; s; s = s->next)
                        if (def->offset <= s->offset && def->offset + def->size >= s->offset + s->size)
                            SbvClrBit(live, s->index);
                }
            }
            for (Tuple *s = t->src; s; s = s->next) {
                if (KindOf(s) == 2) {
                    if (IndexOf(s->sym))
                        SbvSetBit(live, IndexOf(s->sym));
                } else if (KindOf(s) == 6) {
                    SbvOr(live, bv);
                }
            }
            if (KindOf(t) == 14) {
                SbvSetBit(live, --nextBit);
                SbvOr(live, bv);
            } else if (KindOf(t) == 18) {
                if (IdOf(t) == 0xdb || IdOf(t) == 0x11e || IdOf(t) == 0x14c) {
                    tagSETJMPLIST *item = (tagSETJMPLIST *)getmem(8, sizeof(tagSETJMPLIST));
                    item->site = t;
                    item->snapshot = SbvCreateFrom(live);
                    for (unsigned i = SbvNext(live); i != ~0u && i < limit; i = SbvNext(0)) {
                        tagSYM *s = syms[i];
                        for (tagSYM *p = s->first; p; p = p->next)
                            if (s == p || (s->offset < p->offset + p->size && p->offset < s->offset + s->size))
                                SbvSetBit(item->snapshot, p->index);
                    }
                    item->next = list;
                    list = item;
                }
                SbvOr(live, bv);
            }
        }
    }
    return list;
}
