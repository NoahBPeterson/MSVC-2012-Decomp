// Propagate the GC reference property through single-definition uses.
#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind, field_9, flags;
    char field_b[0xd];
    Tuple *definition;
};
extern const TupleType g_103e7364;

// @ 0x100ef530 open 92% regalloc: ebx holds the destination instead of esi and the first set_isGcPtrRef stays hot
int GCSetGCPtrRefonSDSUChainDownwards(Tuple *t)
{
    int changed = 0;
    Tuple *dst = t->dst;
    if (!dst)
        return 0;
    if (dst->kind == KIND_REG && dst->reg && dst->sym->kind == 3 && dst->sym->definition) {
        if (TupleType::EquivType(dst->type, g_103e7364))
            return 0;
        if (!(dst->sym->flags & 0x40)) {
            dst->sym->flags |= 0x40;
            changed = 1;
        }
        if (!(t->flags & 0x80)) {
            t->set_isGcPtrRef(1);
            changed = 1;
        }
        Tuple *use = Tuple::FindUse(t, &t);
        if (use->opcode == 0x50d || use->opcode == 0x510 ||
            use->opcode == 0x512 || use->opcode == 0x513) {
            if (use->src->kind != 6 && use->src->kind != 5) {
                if (!(use->flags & 0x80)) {
                    use->set_isGcPtrRef(1);
                    changed = 1;
                }
                if (GCSetGCPtrRefonSDSUChainDownwards(use) || changed)
                    changed = 1;
            }
        }
    } else if ((((1u << (dst->kind & 31)) & 6) && dst->sym->kind == 3 && !dst->sym->definition) ||
               dst->kind == 2) {
        if (!(dst->sym->flags & 0x40)) {
            dst->sym->flags |= 0x40;
            changed = 1;
        }
    }
    return changed;
}
