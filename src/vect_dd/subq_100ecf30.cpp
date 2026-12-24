// @ 0x100ecf30 forced 0,1,2,8,4,9,10,11,12,13,14,15,18,19,20,25,26,16,27,28,29,38,39,40,43,17,21,22,23,24,5,30,31,32,33,6,7,44,3,34,35,41,42,36,37/45,46,47,49,48; speed off; reg _stmt$1 edi; counts entry=1000 bi@49.0=0:0:0 bi@93.0=0:0:0 fill
// Simplify and classify the subscript equations of one statement: sort the
// subscripts, sort and prune each coefficient list, then renumber.

class Tuple;
struct Sym;
struct Subscript;
struct Coefficient;

struct Sym {
    char field_0[0xc];
    int field_c;
};

class Tuple {
public:
    char field_0[0x14];
    int field_14;
    char field_18[0xc];
    Sym *field_24;
};

struct Coefficient {
    Coefficient *next;
    Tuple *iv;
    Coefficient *addend;
    int field_c;
    Coefficient *factor;
    int field_14;
    union {
        int field_18;
        struct { unsigned char b0, b1, b2, b3; };
    };
};

struct Subscript {
    Subscript *next;
    Coefficient *coefficients;
    int field_8;
    int field_c;
    char field_10[0x1c];
    int number;
};

class DataDependence {
    static Subscript *DD_SortSubscriptList(Subscript *);
    static Coefficient *DD_SortCoefficientList(Coefficient *);
    static int DD_SimplifyAndClassifyEquations(Tuple *, Tuple *, int);
};

int __fastcall DataDependence::DD_SimplifyAndClassifyEquations(Tuple *stmt, Tuple *, int)
{
    Subscript *subs = (Subscript *)stmt->field_14;
    for (Subscript *s = subs->next; s; s = s->next)
        if (!s->coefficients)
            return 0;

    Subscript *sorted = DD_SortSubscriptList(subs);
    // A zero field_c and a nonzero number both branch to the failure exit.
    if (!sorted->field_c)
        return 0;
    int *count = &sorted->number;
    if (*count)
        return 0;

    for (Subscript *sub = sorted; sub; sub = sub->next) {
        Coefficient *c = DD_SortCoefficientList(sub->coefficients);
        sub->coefficients = c;
        Coefficient *q = c;
        while (q && q->next) {
            Coefficient *next = q->next;
            if (q->iv && next->iv && q->iv->field_24->field_c == next->iv->field_24->field_c)
                return 0;
            q = next;
        }
        Coefficient *prev = 0;
        while (c) {
            if (!c->factor && !c->field_14 && !c->b3 && !c->b2 &&
                !c->iv && !c->addend && !c->field_c && !c->b1 && !c->b0) {
                if (prev)
                    prev->next = c->next;
                else
                    sub->coefficients = c->next;
            }
            prev = c;
            c = c->next;
        }
    }

    Subscript *p = sorted->next;
    for (Subscript *s = p; s; s = s->next)
        if (!s->coefficients)
            return 0;

    Subscript *array[8];
    int i = 0;
    while (p) {
        array[i++] = p;
        p = p->next;
        if (i >= 8)
            return 0;
    }

    int number = 1;
    Subscript *last = sorted;
    while (--i >= 0) {
        Subscript *cur = array[i];
        cur->number = number++;
        last->next = cur;
        last = cur;
    }
    last->next = 0;
    *count = number;
    return 1;
}
