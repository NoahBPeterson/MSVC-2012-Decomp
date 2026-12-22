// The operator-equality driver and its per-tuple helpers.
#include "tuple.h"

struct OpeqBody { char pad[0x1c]; Tuple *first; };
struct OpeqFInner { OpeqBody *body; };
struct tagFUNC {
    char pad[8];
    OpeqFInner *field_8;
    char pad2[0x3c];
    int field_48;
};

struct deep_search_info {
    char pad[0x40];
};

extern __declspec(thread) int tls_index;

void __fastcall opeq_tuple(Tuple *t, deep_search_info *dsi);
Tuple *__fastcall OptExpr(Tuple *t);
Tuple *__fastcall ReplaceSrcMemOpt(Tuple *a, Tuple *b, Tuple *c);
void __fastcall Remove(Tuple *t, int how);
unsigned __fastcall MapOpcode(unsigned op);
struct s_realt;
extern s_realt Flzero;
int __fastcall FMcompare(void *, int, void *);

// @ 0x1004dde0 open regalloc: the TLS line setup and the loop use different registers and a different block order here.
void __fastcall Opeq(tagFUNC *f)
{
    for (Tuple *t = f->field_8->body->first; t; t = t->next) {
        unsigned line = t->line;
        int idx = tls_index;
        (void)idx;
        if (line) {
            /* the current line is remembered against the function */
        }
        if (t->opcode == 0x510 || t->opcode == 0x511) {
            Tuple *dst = t->dst;
            if (dst->kind == 1 && dst->reg != 0) {
                Tuple *sym = (Tuple *)dst->sym;
                if (sym->opcode != 3) {
                    deep_search_info dsi;
                    opeq_tuple(t, &dsi);
                }
            } else if (dst->prev) {
                deep_search_info dsi;
                opeq_tuple(t, &dsi);
            }
        }
    }
}

// @ 0x1004cfb0 open other: the compatibility and floating-point tests are scheduled in a different order here.
Tuple *__fastcall opeq_optimize(Tuple *t)
{
    Tuple *src = t->src;
    Tuple *p = src->next;
    Tuple *folded = 0;
    if (((1u << p->kind) & 6) != 0) {
        Tuple *x = (Tuple *)p->sym;
        if (x->prev) {
            folded = OptExpr((Tuple *)x->prev);
            if (folded->opcode == 0x510 && folded->type.IsCompatibleWith(p->type)) {
                ReplaceSrcMemOpt(t, p, folded->src);
                Remove(folded, 0);
                return t;
            }
        }
    }
    if (t->opcode == 0x52c && folded) {
        if (!t->type.IsCompatibleWith(p->type))
            return t;
        if (folded->opcode == 0x516) {
            ReplaceSrcMemOpt(t, p, folded->src);
            Remove(folded, 0);
            t->opcode = MapOpcode(0x52d);
            return t;
        }
        if (folded->opcode == 0x52d) {
            Tuple *c = folded->src;
            if (c->kind == 7 && FMcompare(&c->sym, 1, &Flzero)) {
                ReplaceSrcMemOpt(t, p, c->next);
                Remove(folded, 0);
                t->opcode = MapOpcode(0x52d);
            }
        }
    }
    return t;
}
