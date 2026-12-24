// rgn: allocate the SEH symbols of a function's region entries.
// @ 0x101b3420 forced 0,18,1,4,11,17,5,6,7,8,10,12,19/2,3,9,13,14,15,16; frame align pad
#include "tuple.h"

extern "C" TupleType g_103f3360;
extern "C" TupleType g_103f3364;
extern "C" TupleType g_103f3368;

struct tagSYM {
    char pad_0[8];
    unsigned char kind;      // 8
    char pad_9[1];
    unsigned char field_a;   // a
};

struct RgnInner {
    char pad_0[0x30];
    void *field_30;          // 0x30
    void *field_34;          // 0x34
};

struct RgnEntry {
    char pad_0[4];
    int kind;                // 4
    Tuple *tuple;            // 8
    char pad_c[0x18];
    RgnInner *inner;         // 0x24
    char pad_28[4];
    unsigned flags2c;        // 0x2c
    unsigned flags30;        // 0x30
};

struct RgnNode {
    RgnEntry *entry;         // 0
    RgnNode *next;           // 4
};

struct tagFUNC {
    char pad_0[0x30];
    RgnNode *list;           // 0x30
};

void __fastcall SymPromoteTmpvar(tagSYM *sym, int value);

void __fastcall RgnAllocateSEHSymbols(tagFUNC *func, int)
{
    for (RgnNode *p = func->list; p; p = p->next) {
        RgnEntry *e = p->entry;
        if (e->kind == 5 && (e->flags30 & 1)) {
            Tuple *t = e->tuple;
            Tuple *tmp = Tuple::MakeTmpVar(g_103f3364);
            SymPromoteTmpvar(tmp->sym, 0);
            tmp->sym->field_a |= 4;
            e->inner->field_30 = tmp->sym;
            Tuple::AppendDst(t, tmp);
            t->type = g_103f3364;
        } else if (e->kind == 6 && (e->flags2c & 3)) {
            Tuple *t = e->tuple;
            Tuple *tmp = Tuple::MakeTmpVar(g_103f3368);
            SymPromoteTmpvar(tmp->sym, 0);
            tmp->sym->field_a |= 4;
            tagSYM *sym = tmp->sym;
            e->inner->field_34 = sym;
            Tuple::AppendDst(t, tmp);
            t->type = g_103f3368;
            if (e->flags2c & 1) {
                Tuple *m1 = Tuple::MakeIndir(0x4fe, g_103f3368, 0, 0, tmp, 0, 0, 0xff);
                Tuple *u1 = Tuple::MakeTmpUnary(0x13b, g_103f3368, m1, Tuple::InsertAfter, t);
                Tuple *m2 = Tuple::MakeIndir(0x4fe, g_103f3360, 0, 0, u1->dst, 0, 0, 0xff);
                Tuple *tmp2;
                if (e->inner->field_30 == 0) {
                    tmp2 = Tuple::MakeTmpVar(g_103f3360);
                    SymPromoteTmpvar(tmp2->sym, 0);
                    tmp2->sym->field_a |= 4;
                    tagSYM *sym2 = tmp2->sym;
                    e->inner->field_30 = sym2;
                } else
                    tmp2 = Tuple::MakeSym(0x4fc, g_103f3360, (tagSYM *)e->inner->field_30);
                Tuple::MakeUnary(0x13b, g_103f3360, tmp2, m2, Tuple::InsertAfter, u1);
            }
        } else if (e->kind == 4 && (e->flags30 & 1)) {
            Tuple *t = e->tuple;
            Tuple *tmp;
            if (e->inner->field_30 == 0) {
                tmp = Tuple::MakeTmpVar(g_103f3360);
                SymPromoteTmpvar(tmp->sym, 0);
                tmp->sym->field_a |= 4;
                e->inner->field_30 = tmp->sym;
            } else
                tmp = Tuple::MakeSym(0x4fc, g_103f3360, (tagSYM *)e->inner->field_30);
            Tuple::AppendDst(t, tmp);
        }
    }
}
