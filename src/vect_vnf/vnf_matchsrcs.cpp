// VNF_MatchSrcs (vect_vnf.obj): what the two sources of an instruction are worth to a symbol. The first output
// says that the first source is a constant of the symbol's key or a register leaf that a conversion defines from
// such a leaf; the second the same for the second source; the third that either source is such a register leaf.
#include "symbol.h"
#include "tuple.h"

enum { OPCODE_CONVERT = 0x514 };


// Is the operand a register leaf that a conversion defines from a leaf of the symbol's key?
#include "accessors.h"
CHECKED_READ(def)
static __forceinline bool convertedFromKey(Tuple *operand, int key)
{
    if (((1 << operand->kind) & 6) && Read_def(operand->sym) != 0 && operand->sym->def->opcode == OPCODE_CONVERT &&
        operand->sym->def->src->sym->field_c_int == key)
        return 1;
    return 0;
}

// @ 0x10087340 forced 0,1,3,5,6,7,11,12,16,17,4~,13,2,8,9,10/14,15
void __fastcall VNF_MatchSrcs(Tuple *t, tagSYM *sym, bool *first, bool *second, bool *either)
{
    int key = sym->field_c_int;
    Tuple *s = t->src;
    bool const1 = s->kind == 2 && s->sym->field_c_int == key;
    Tuple *s2 = s->next;
    bool const2 = s2->kind == 2 && s2->sym->field_c_int == key;
    bool conv1 = convertedFromKey(t->src, key);
    bool conv2 = convertedFromKey(s->next, key);
    *first = const1 | conv1;
    *second = const2 | conv2;
    *either = conv1 | conv2;
}
