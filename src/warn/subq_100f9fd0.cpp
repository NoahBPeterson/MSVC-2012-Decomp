// @ 0x100f9fd0 forced 0,3,8,13,14,15,16,17,27,28,29,26,6,7,4,5,11,18,19,20,12,35,22,30,1,2/31,38,39,32,33,34,9,10,21,23,24,25,36,37,40,41; counts entry=100000 bi@9.0=0:0:0 bi@73.0=0:0:0 fill; speed off
// WrnHasDefOfAutoSym from warn.obj: does instruction t define (a member
// overlapping) sym s? Per the marks WrnUninitGenKill left in t. Logic from the
// 2005 source of the same name (2012 takes the tuple first, and the catch
// object's sym comes from SSGetBESym).

struct tagSYMBOL;

struct tagSYM {
    char pad_0[0xc];
    void *base;   // 0x0c
    char pad_10[0x14];
    int size;     // 0x24
    int offset;   // 0x28
    char pad_2c[0xc];
    unsigned idx; // 0x38
};
typedef tagSYM SYM;

class Tuple {
public:
    char pad_0[4];
    Tuple *next;        // 0x04
    char pad_8[4];
    unsigned char kind; // 0x0c
    char pad_d[0x17];
    union {
        SYM *sym;       // 0x24
        struct {
            unsigned char f24;
            unsigned char b1d;  // 0x25
            unsigned char f26;
            unsigned char f27;
        };
    };
    char pad_28[8];
    Tuple *src;         // 0x30
    Tuple *dst;         // 0x34
    char pad_38[4];
    void *ehaux;        // 0x3c
};

tagSYM *__fastcall SSGetBESym(tagSYMBOL *obj);

int __fastcall WrnHasDefOfAutoSym(Tuple *t, tagSYM *s)
{
    unsigned char fl = t->b1d;
    Tuple *l;

    if (fl & 8)
        return 1;
    if (fl & 2) {
        for (l = t->src; l != 0; l = l->next) {
            if (l->kind == 3) {
                SYM *m = l->sym;
                if (m->idx != 0 && m->base == s->base) {
                    if (m == s)
                        return 1;
                    if (m->offset < s->size + s->offset && s->offset < m->size + m->offset)
                        return 1;
                    if (m->size == 0 && m->offset <= s->offset)
                        return 1;
                }
            }
        }
    } else if (fl & 4) {
        SYM *m = SSGetBESym(*(tagSYMBOL **)(*(char **)t->ehaux + 0x14));
        if (m->base == s->base) {
            if (m != s) {
                if (m->offset >= s->size + s->offset)
                    return 0;
                if (s->offset >= m->size + m->offset)
                    return 0;
            }
            return 1;
        }
    } else if (fl & 1) {
        for (l = t->dst; l != 0; l = l->next) {
            if (l->kind == 2) {
                SYM *m = l->sym;
                if (m->idx != 0 && m->base == s->base) {
                    if (m == s)
                        return 1;
                    if (m->offset < s->size + s->offset && s->offset < m->size + m->offset)
                        return 1;
                }
            }
        }
    }
    return 0;
}
