// Scalar reductions: may the sum's source stay in the loop?
#include "statements_b163.h"

extern __declspec(thread) tagBV *tls_f5d0;
unsigned char SbvTestBit(tagBV *, unsigned long);

// Does the value of t come from the symbol and loop invariants only?
// @ 0x10177220 forced 0,2,3,5,6,7,13,14,15,17,18,19,21,22,23,1,8,9,10,11,12,20,16,4; reg t232 edx; reg t234 ecx
bool __fastcall sub_10177220(tagSYM *sym, Tuple *t)
{
    if (t->opcode == 0x512)
        return true;
    if (((1 << t->type.BaseType()) & 0x1e) && t->field_14)
        return false;
    for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
        if (leaf->kind == 2) {
            if (leaf->prev) {
                unsigned ssa = (unsigned)leaf->prev->field_14 >> 2;
                if (ssa && SbvTestBit(tls_f5d0, ssa))
                    continue;
            }
            if (leaf->sym->number != sym->number)
                return false;
        } else if (((1 << leaf->kind) & 6) && leaf->sym->def) {
            if (!sub_10177220(sym, leaf->sym->def))
                return false;
        } else if (!((1 << leaf->kind) & 0x180)) {
            return false;
        }
    }
    return true;
}
