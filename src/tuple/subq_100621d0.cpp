// build: /O2
// Tuple::FindUseSym (tuple.obj): the first operand of t's list that shares
// storage with a symbol; *out gets the matching leaf. Same shape as the
// matched FindSrcSym.
struct tagSYM;
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    char field_e[10];
    Tuple *prev;
    int type;
    char field_20[4];
    tagSYM *sym;
    char field_28[8];
    Tuple *src;
    Tuple *dst;
    static Tuple *FindSrcSym(Tuple *t, tagSYM *sym);
    static Tuple *FindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
};
struct tagSYM {
    char field_0[0xc];
    void *base;
    char field_10[0x14];
    int size;
    int offset;
};

static __forceinline int SharesStorage(tagSYM *s, tagSYM *sym)
{
    return s == sym || (s->base == sym->base && s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset);
}

// Read through an assertion: the original loads the offset again for the second comparison (docs/codegen.md).
static __forceinline int OffsetOf(tagSYM *s)
{
    int offset = s->offset;
    __assume(s != 0);
    return offset;
}

static __forceinline Tuple *FindSrc(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s == sym)
                break;
            if (s->base == sym->base) {
                int offset = sym->offset;
                if (OffsetOf(s) < sym->size + offset && offset < s->size + OffsetOf(s))
                    break;
            }
        }
    return leaf;
}

// @ 0x100621d0 forced 0,1,2,3,4,10,20,21,22,26,5,8,9,11,18,19,25,12,6,7/13,14,15,16,17,23,24; reg _sym$1 edi
Tuple *__fastcall Tuple::FindUseSym(Tuple *t, tagSYM *sym, Tuple **out)
{
    for (t = t->next; t; t = t->next) {
        if (t->flags & 1) {
            Tuple *leaf = FindSrc(t, sym);
            if (leaf) {
                if (out)
                    *out = leaf;
                return t;
            }
        } else if ((1 << t->kind) & 0xffe) {
            if (((1 << t->kind) & 6) && SharesStorage(t->sym, sym)) {
                if (out)
                    *out = t;
                return 0;                           // 0 in the original too, although *out is set
            }
        }
    }
    return 0;
}
