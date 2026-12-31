// build: ltcg
// Computes an address into a new register before a copy whose target only addresses memory.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int size;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    Tuple *writer;                  // 0x38
    Tuple *last;
    int writes;                     // 0x40
    int uses;                       // 0x44
    int field_48;
    int field_4c[6];
};
Tuple *LoMakeTmpVarReg(TupleType type);
// The first source of an instruction that shares storage with a symbol.
__declspec(noinline) Tuple *Tuple::FindSrcSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s == sym || (s->first == sym->first && (s->field_28 < sym->size + sym->field_28 && sym->field_28 < s->size + s->field_28)))
                break;
        }
    return leaf;
}

static __forceinline unsigned char Kind(Tuple *t) { __assume(t != 0); return t->kind; }
// @ 0x10080a40 forced 0,1,13,14,2,3,4,5,6,9,10,7,11,12,8; reg _src$1 ecx
int PpExpandAddrMov(Tuple *t)
{
    if (t->opcode != 0x13b)
        return 0;
    Tuple *src = t->src;
    if (src->kind != 3)
        return 0;
    tagSYM *sym = src->sym;
    tagSYM *base = sym->first;
    if (!sym->field_28) {
        src->sym = base;
        return 0;
    }
    if (base->uses < 2)
        return 0;
    Tuple *dst = t->dst;
    if (Kind(dst) != 1)
        return 0;
    tagSYM *target = dst->sym;
    Tuple *use;
    for (Tuple *next = t->next;; next = next->next) {
        if (!(next->flags & 1))
            return 0;
        use = Tuple::FindSrcSym(next, target);
        if (use)
            break;
    }
    if (!(use->bits & 0x80))
        return 0;
    TupleType type = t->type;
    Tuple *reg = LoMakeTmpVarReg(type);
    tagSYM *temp = reg->sym;
    temp->uses = 1;
    temp->writes = 1;
    Tuple *made = Tuple::MakeUnary(0x114, type, dst, Tuple::MakeEa(0x4fe, type, 0, sym->field_28, reg, 0), Tuple::InsertAfter, t);
    temp->last = made;
    temp->writer = t;
    dst->sym->first->writer = made;
    Tuple::ReplaceDst(t, dst, reg);
    src->sym = base;
    return 1;
}
