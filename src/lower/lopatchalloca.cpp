// Lowering: patch the allocation tuples of a function.
#include "fleet/lower_main.h"

extern __declspec(thread) char *tls_113f4;

struct PatchFuncBody { char pad[0x1c]; Tuple *first; };
struct PatchFunc {
    char pad0[8];
    struct { PatchFuncBody *body; } *field_8;
    char pad1[0x98];
    int field_a4;
};

// @ 0x101ab740 forced 0,10,1,9,2,3,4,5,6,7,11/8
void __fastcall LoPatchAlloca(tagFUNC *func)
{
    PatchFunc *f = (PatchFunc *)func;
    for (Tuple *t = f->field_8->body->first; t; t = t->next) {
        if (t->opcode != 0x114)
            continue;
        Tuple *src = t->src;
        if (src->kind != 5 || !src->src || src->src->kind != 1)
            continue;
        if (src->src->reg != (tagSYM *)(void *)(tls_113f4 + 0x1f4))
            continue;
        if (f->field_a4) {
            src->field_38 = f->field_a4;
        } else {
            t->opcode = MapOpcode(0x13b);
            Tuple::ReplaceSrc(t, src, Tuple::MakePhysReg(5, g_103fa7b8));
        }
    }
}
