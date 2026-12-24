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

static __forceinline Tuple *FindSrc(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next)
        if (((1 << leaf->kind) & 6) && SharesStorage(leaf->sym, sym))
            break;
    return leaf;
}

// @ 0x100621d0 open 76%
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
                return t;
            }
        }
    }
    return 0;
}
