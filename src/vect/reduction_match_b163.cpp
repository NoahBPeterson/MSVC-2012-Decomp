// Scalar reductions: is this phi a sum that the loop carries from one iteration to the next?
#include "statements_b163.h"

struct SsaUse { int field_0; Tuple *instr; };
struct SsaUses { unsigned count; int field_4; SsaUse *uses; };
struct FuncInfo { char field_0[0x20]; unsigned flags; };
struct ThreadState { char field_0[0xdcc4]; FuncInfo *func; };
extern __declspec(thread) ThreadState tls_8;
extern __declspec(thread) SsaUses *tls_114cc;

bool __fastcall sub_10177220(tagSYM *sym, Tuple *t);

static __forceinline SsaUses *UsesOf(Tuple *leaf)
{
    __assume(leaf != 0);
    return &tls_114cc[(unsigned)leaf->field_14 >> 2];
}

static __forceinline unsigned KindMask(unsigned char kind, unsigned kinds)
{
    unsigned mask = (1u << kind) & kinds;
    __assume(mask <= kinds);
    return mask;
}

static __forceinline tagBLOCK *StatementOf(Tuple *t) { return (tagBLOCK *)t->field_2c; }

// @ 0x10176f40 open
bool __fastcall sub_10176f40(Tuple *t, Tuple *loop, Tuple **outerOut, Tuple **innerOut, Tuple **sumOut)
{
    Tuple *dst = t->dst;
    if (KindOf(dst) != 2)
        return false;
    if ((t->type.bits & 0x1f000) == 0x5000) {
        ThreadState *state = &tls_8;
        __assume(state != 0);
        if (state->func->flags & 0x1000)
            return false;
    }
    Tuple *outer = 0;
    Tuple *inner = 0;
    int n = 0;
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next) {
        Tuple *def = leaf->prev;
        if (!def)
            return false;
        def = def->prev;
        if (def->opcode != 0x510 && def->opcode != 0x529)
            return false;
        if (StatementOf(def)->loop == loop)
            inner = def;
        else
            outer = def;
        if (++n > 2)
            return false;
    }
    if (inner->opcode != 0x510)
        return false;
    Tuple *src = inner->src;
    if (!SymMask(src) || !DefOf(src->sym))
        return false;
    Tuple *sum = DefOf(src->sym);
    if (sum->opcode != 0x52c && sum->opcode != 0x52d)
        return false;
    if (KindMask(sum->type.BaseType(), 0x1e) && sum->field_14)
        return false;
    Tuple *other = 0;
    Tuple *self = 0;
    for (leaf = sum->src; leaf; leaf = leaf->next) {
        unsigned char kind = leaf->kind;
        if (kind == 2 && leaf->sym->number == dst->sym->number)
            self = leaf;
        if ((KindMask(kind, 6) && leaf->sym->def) || KindMask(kind, 0x180))
            other = leaf;
    }
    if (!self || !other)
        return false;
    for (unsigned i = 0; i < UsesOf(inner->dst)->count; ++i) {
        Tuple *use = UsesOf(inner->dst)->uses[i].instr;
        if (use != t && StatementOf(use)->loop == loop)
            return false;
    }
    for (unsigned i = 0; i < tls_114cc[(unsigned)dst->field_14 >> 2].count; ++i) {
        Tuple *use = tls_114cc[(unsigned)dst->field_14 >> 2].uses[i].instr;
        if (use != sum && StatementOf(use)->loop == loop)
            return false;
    }
    if (!((1 << other->kind) & 0x180) && !(((1 << other->kind) & 6) && other->sym->def))
        return false;
    if (!sub_10177220(self->sym, sum))
        return false;
    if (outerOut)
        *outerOut = outer;
    if (innerOut)
        *innerOut = inner;
    if (sumOut)
        *sumOut = sum;
    return true;
}
