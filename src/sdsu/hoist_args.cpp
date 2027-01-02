// Hoisting the arguments of an SDSU tree out in front of the tree, from sdsu.obj.
// build: ltcg
#include "tuple.h"

// The node a leaf's field_24 points at: the tuple that defines the leaf at 0x18.
struct SpecInfo {
    char field_0[0xb];
    unsigned char flags;                // 0xb: 4 SDMU, 8 not to be hoisted
    char field_c[0xc];
    Tuple *volatile def;                // 0x18: volatile keeps the test as a compare against memory
};

Tuple *SduMoveExpr(Tuple *instr);

#define IS_SPEC_LEAF(s) ((1 << (s)->kind) & 6)

// The body of src/tuple/ops.cpp: SduHoistArgs relies on it leaving edx alone.
__declspec(noinline) int Tuple::IsBeforeTup(Tuple *a, Tuple *b)
{
    return (unsigned short)a->order < (unsigned short)b->order;
}
// For the instruction t ahead of limit: hoist the conversions feeding its tree leaves (opcodes 0x50d and 0x524) into
// temporaries computed in front of them, the trees below first. Returns whether anything was hoisted.
// @ 0x101e4680 forced frame align on
int SduHoistArgs(Tuple *t, Tuple *limit, int move)
{
    int result = 0;
    int hoisted = 0;
    if (t == limit || Tuple::IsBeforeTup(t, limit))
        return 0;
    for (Tuple *s = t->src; s; s = s->next) {
        if (IS_SPEC_LEAF(s)) {
            SpecInfo *info = (SpecInfo *)s->field_24;
            if (info->def)
                result |= SduHoistArgs(info->def, limit, move);
        }
    }
    if (t->kind == 0xe || t->kind == 0x12) {
        for (Tuple *s = t->src; s; s = s->next) {
            if (IS_SPEC_LEAF(s)) {
                Tuple *def = ((SpecInfo *)s->field_24)->def;
                if (def && (def->opcode == 0x50d || def->opcode == 0x524) && Tuple::IsBeforeTup(def, limit)) {
                    if (def->src->kind != 2 || !(((SpecInfo *)def->src->field_24)->flags & 8)) {
                        Tuple *except = Tuple::MakeExcept(0x583, def->type);
                        Tuple *arg = def->src;
                        Tuple::UnlinkSrc(def, arg);
                        Tuple::AppendSrc(except, arg);
                        Tuple *tmp = Tuple::MakeTmpVar(def->type);
                        ((SpecInfo *)tmp->field_24)->flags |= 0xc;
                        Tuple::AppendDst(except, tmp);
                        Tuple::AppendSrc(def, tmp);
                        Tuple::InsertBefore(def, except);
                        hoisted = 1;
                    }
                }
            }
        }
        if (hoisted && t->kind == 0xe) {
            Tuple *dst = t->dst;
            if (dst && IS_SPEC_LEAF(dst) && ((SpecInfo *)dst->field_24)->def) {
                Tuple::ChangeSDSUtoSDMU(t);
                ((SpecInfo *)t->dst->field_24)->flags |= 4;
                if (move)
                    SduMoveExpr(t);
            }
        }
    }
    return hoisted | result;
}
