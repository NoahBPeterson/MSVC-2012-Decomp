#include "tuple.h"
#include "sym.h"

int __fastcall MdTmpregIsColored(Tuple *t);
int __fastcall cant_replicate(Tuple *t);

// 1 when the operand's defining tuple cannot be copied to another place.
// @ 0x1008cce0 open 95% layout: block order follows the profile; the flag test comes out as test byte [eax+0xb], cl instead of imm 2
int __fastcall cant_replicate(Tuple *t)
{
    if (t->kind == 6)
        t = t->src;
    Tuple *def = t->sym->sdsu.definition;
    if (Tuple::QuerySideEffectHelper(def, 1))
        return 1;
    for (Tuple *p = def->dst; p; p = p->next) {
        if (((1 << p->kind) & 6) && p->sym->sdsu.definition) {
            if (MdTmpregIsColored(p))
                return 1;
        }
    }
    for (Tuple *p = def->src; p; p = p->next) {
        if (((1 << p->kind) & 6) && p->sym->sdsu.definition) {
            if (MdTmpregIsColored(p))
                return 1;
            if (cant_replicate(p))
                return 1;
        } else if (p->kind == 2) {
            if (p->sym->field_4[7] & 2)
                return 1;
        }
    }
    return 0;
}
