// build: ltcg
// LurAddressExpressionOfOperandIsLinear (lur.obj): whether the address an operand holds is linear in the loop.
#include "symbol.h"
#include "lur.h"

// The compiler's globals are wrapped so their names match the public symbol table.
class ValidateNoWorkerWrite {};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;


int __fastcall LurAddressExpressionIsLinear(tagLOOP *loop, Tuple *t, __int64 *q);

// The real body (stillinloop.cpp). The whole-program link sees that it leaves ecx alone, so the caller keeps `loop` there.
__declspec(noinline) int __fastcall LurStillInLoop(tagLOOP *loop, Tuple *t)
{
    if (((volatile Tuple *)t)->kind == KIND_SSA_DEF)
        return 0;
    while (t->kind != KIND_SSA_REF)
        t = t->prev;
    BlockNest *nest = (BlockNest *)t->field_28;
    if (!nest || nest->owner != loop)
        return 0;
    return 1;
}

// As in targets.cpp, but this copy tests the symbol kinds in the order 4, 5, 3, 6.
// Whether an operand is a register or a symbol whose definitions the loop code can follow.
static __forceinline int IsTracked(Tuple *t)
{
    unsigned char kind = t->kind;
    if (!NoCodeGenPass.value) {
        if (kind == 1)
            return 1;
        if (kind == 2) {
            tagSYM *sym = t->sym;
            if (sym->base->field_10 == 0) {
                if (sym->kind == 4 || sym->kind == 5 || sym->kind == 3 || sym->kind == 6) {
                    if (!(sym->flags & 2) || !(sym->field_a & 0x80))
                        return 1;
                }
            }
        }
    } else {
        if (kind == 1)
            return 1;
        if (kind == 2 && (t->sym->flags_44 & 4))
            return 1;
    }
    return 0;
}

// @ 0x100896a0 forced 0,1,2,3,4,8~,10,14,15,16,17,6,7,18,19,5,9~/11,12,13~
int __fastcall LurAddressExpressionOfOperandIsLinear(tagLOOP *loop, Tuple *t, __int64 *q)
{
    if (IsTracked(t)) {
        Tuple *def = t->ud_link;
        if (def) {
            def = def->ud_link;
            if (def && LurStillInLoop(loop, def))
                return LurAddressExpressionIsLinear(loop, def, q);
        }
    }
    *q = 0;
    return 1;
}
