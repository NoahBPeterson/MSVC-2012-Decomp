// tuple.obj: forget the rename-temporary link on the symbols of a tuple's two operand lists.
// Local views of the types: only the members this function reads are named.
struct tagSYM {
    char field_0[8];
    unsigned char field_8;
    char field_9[3];
    struct tagSYMTAB *field_c;
    char field_10[8];
    int field_18;
};

struct tagSYMTAB {
    char field_0[0x2c];
    int field_2c;
};

struct Operand {
    char field_0[4];
    Operand *next;
    char field_8[4];
    unsigned char kind;
    char field_d[0x17];
    tagSYM *sym;
    tagSYM *sym2;
};

class Tuple {
public:
    char field_0[0x30];
    Operand *list_30;
    Operand *list_34;

    static void ClearRenameTmpSyms(Tuple *t);
};

// @ 0x1004b5f0 layout
void Tuple::ClearRenameTmpSyms(Tuple *t)
{
    int pass = 0;
    Operand *p = t->list_34;
    for (;;) {
        if (!p) {
            if (pass++ != 0)
                return;
            p = t->list_30;
            if (!p)
                return;
        }
        if ((1 << p->kind) & 6) {
            tagSYM *s = p->sym;
            if (s->field_18 != 0) {
                s->field_c->field_2c = 0;
                if (p->kind == 1) {
                    tagSYM *s2 = p->sym2;
                    if (s2->field_8 == 3 && s2->field_18 != 0 && s2 != p->sym)
                        s2->field_c->field_2c = 0;
                }
            }
        }
        p = p->next;
    }
}
