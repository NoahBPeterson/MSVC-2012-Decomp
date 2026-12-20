// tuple.obj: after a copy gets a symbol tag, hand the tag on to the assignments around it.
// Local views of the types: only the members this function reads are named.
struct tagSYM {
    unsigned field_0;
    tagSYM *field_4;
    int field_8;
    tagSYM *field_c;
    int field_10;
    char field_14[0x20];
    unsigned char field_34;
    unsigned char field_35;
    unsigned char field_36;
    char field_37[8];
    unsigned char field_3f;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    char field_e[0x0a];
    Tuple *prev;
    char field_1c[8];
    tagSYM *sym;
    char field_28[8];
    Tuple *src;

    static void SetSymbolTag(Tuple *, tagSYM *);
    static Tuple *SetSymbolTagAcrossAssignsInBlock(Tuple *t, tagSYM *sym);
};

int __fastcall MscIsTupCopy(Tuple *t, int);
Tuple *__fastcall ReassociateSymbolTagSearchBackward(Tuple *from, tagSYM *a, tagSYM *b);

// @ 0x10189800 open 97% layout: the original puts the MscIsTupCopy call and the return of 0 after the ret (profile block order), and calls MscIsTupCopy with no second argument (whole-program link); the rest matches
Tuple *Tuple::SetSymbolTagAcrossAssignsInBlock(Tuple *t, tagSYM *sym)
{
    if (!(t->flags & 1))
        return 0;
    SetSymbolTag(t, sym);
    if (t->opcode == 0x510 || MscIsTupCopy(t, 0)) {
        Tuple *src = t->src;
        if (!((1 << src->kind) & 6))
            return t;
        tagSYM *s = src->sym;
        tagSYM *type = s->field_c;
        if (type->field_10 != 0)
            return t;
        tagSYM *first = type->field_4;
        if (first) {
            if (!(first->field_34 == 1 && (first->field_3f & 0xe) == 2 && first->field_4 == 0)) {
                if (s->field_4->field_36 & 8)
                    return t;
            }
        }
        return ReassociateSymbolTagSearchBackward(t->prev, s, sym);
    }
    return t;
}
