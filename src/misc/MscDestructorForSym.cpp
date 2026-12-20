#include "tuple.h"

struct tagSYM {
    char field_0[0x18];
    Tuple *def;
};
Tuple *__fastcall MscNewLeafForLVO(Tuple *, Tuple *, tagSYM *, tagSYM *, int);

// 1 when sym is initialised by a constructor-style call (opcode 0x50d or 0x524) found through the last flagged tuple's operand.
// @ 0x10193300 open 81% frame: original has ebp frame with 8 unused bytes (whole-program padding), test mem,0 + reload of sym->def, and eax,6, opcode checks ordered 0x50d then 0x524 with shared call block
int MscDestructorForSym(Tuple *list, tagSYM *sym)
{
    Tuple *instr = 0;
    for (Tuple *t = list; t; t = t->next)
        if (t->flags & TUPLE_IS_INSTR)
            instr = t;
    if (!instr || instr->kind != 0xe)
        return 0;
    Tuple *op = instr->src->next;
    if (!op || !((1 << op->kind) & 6))
        return 0;
    Tuple *def = op->sym->def;
    if (!def)
        return 0;
    if (def->opcode != 0x50d && def->opcode != 0x524)
        return 0;
    return MscNewLeafForLVO(def, def->src, sym, 0, 0) != 0;
}
