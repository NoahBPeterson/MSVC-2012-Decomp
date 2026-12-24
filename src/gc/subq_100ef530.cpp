// build: ltcg
// Propagate the GC reference property through single-definition uses.
#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind, field_9, flags;
    char field_b[0xd];
    Tuple *definition;
};
extern const TupleType g_103e7364;

// Its marker is in tupleGetSet/operands.cpp. Here so that the link knows that it leaves ecx alone.
__declspec(noinline) void Tuple::set_isGcPtrRef(unsigned char value)
{
    flags = (flags & 0x7f) | (value << 7);
}
// Invented: a second caller, so the link does not specialize set_isGcPtrRef for one caller. The original has many.
__declspec(noinline) void KeepGcPtrRef(Tuple *t, unsigned char value)
{
    t->set_isGcPtrRef(value);
}
// @ 0x100ef530 forced 0,2,3,4,5,6,8,10,12,13,14,15,30,31,32,16,17,18,20,21,22,9,24,25,27,28,29,23,19,1,7,26/11; reg t eax; reg flags al
int GCSetGCPtrRefonSDSUChainDownwards(Tuple *t)
{
    Tuple *dst = t->dst;
    Tuple *leaf = t;
    int changed = 0;
    if (!dst)
        return 0;
    // volatile: the original reads the kind again for the second test
    if (*(volatile unsigned char *)&dst->kind == KIND_REG && dst->reg && dst->sym->kind == 3 && dst->sym->definition) {
        if (TupleType::EquivType(dst->type, g_103e7364))
            return 0;
        if (!(dst->sym->flags & 0x40)) {
            changed = 1;
            dst->sym->flags |= 0x40;
        }
        Tuple *instr = leaf;
        if (!(instr->flags & 0x80)) {
            changed = 1;
            instr->set_isGcPtrRef(1);
        }
        Tuple *use = Tuple::FindUse(instr, &leaf);
        if (use->opcode == 0x50d || use->opcode == 0x510 ||
            use->opcode == 0x512 || use->opcode == 0x513) {
            if (use->src->kind != 6 && use->src->kind != 5) {
                if (!(use->flags & 0x80)) {
                    changed = 1;
                    use->set_isGcPtrRef(1);
                }
                changed = GCSetGCPtrRefonSDSUChainDownwards(use) || changed;
            }
        }
    } else if ((((1 << dst->kind) & 6) && dst->sym->kind == 3 && !dst->sym->definition) ||
               dst->kind == 2) {
        tagSYM *sym = dst->sym;
        unsigned char flags = sym->flags;
        if (!(flags & 0x40)) {
            changed = 1;
            sym->flags = flags | 0x40;
        }
    }
    return changed;
}
