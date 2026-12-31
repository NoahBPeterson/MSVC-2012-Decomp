// Whether a symbol needs a single-successor airlock at the end of a block.
#include "block.h"
#include "tuple.h"
#include "sym.h"


// @ 0x1019dbe0 forced 0,8,9,1,11,12,2,7/3,4,5,6,10
unsigned char __fastcall NColMdRequiresSingleSuccAirlock(tagSYM *sym, tagBLOCK *block)
{
    for (Tuple *t = block->last->prev; ; t = t->prev) {
        unsigned char kind = t->kind;
        if (kind == 0xf || !((1u << kind) & 0xa0000))
            return 0;
        if (t->opcode == 0x550) {
            Tuple *x = t->src;
            if (x && x->kind == KIND_REG) {
                tagSYM *reg = x->reg;
                if (!reg || sym->field_c == reg->field_c)
                    return 1;
            }
        }
    }
}
